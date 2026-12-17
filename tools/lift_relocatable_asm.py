#!/usr/bin/env python3
"""Phase 1 lifter: convert stock TK5 1.20 app.bin + Phase 0 census into
100% relocatable symbolic q32s assembly under asm/reloc/.

Inputs:
  - Local decrypted stock 1.20 app.bin (SHA-256 428bf51f...)
  - Phase 0 census JSONs under census/
  - linker/rom_symbols.ld
  - JieLi q32s toolchain (clang, ld, objdump)

Outputs (under asm/reloc/):
  - 00_startup.S        (.text.startup: _start, _ota_reboot_trampoline)
  - 10_text1_*.S        (.text1 split cleanly into chunks in stock order)
  - 20_rodata.S         (.rodata sub-regions with symbolized pointers/labels)
  - 30_text2_*.S        (.text2 split cleanly into chunks in stock order)
  - 40_data.S           (.data initial RAM image with symbolized pointers)
  - 50_data_code.S      (.data_code + 20-byte D2AC footer)
  - 60_bss_syms.S       (.bss1 / .bss2 / RAM global symbol definitions)
  - manifest.json       (exact link order & symbol metadata)

Every intra-app.bin call, goto, conditional branch, jump table (tbb/tbh),
6-byte address load, and flash/RAM pointer table entry is emitted symbolically
so ld -m elf32q32s can freely relocate code and data while reproducing stock
app.bin byte-for-byte when linked in stock order.
"""
from __future__ import annotations

import argparse
import bisect
import hashlib
import json
import re
import struct
import subprocess
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BASE = 0x01E00120
APP_SIZE = 291632
APP_END = BASE + APP_SIZE
STOCK_APP_SHA256 = "428bf51fa54bcf15f3beabe10f2111f17740ff6c47a4c82a318368d7565f7a56"

# Section boundaries (LMA / VMA)
STARTUP_LMA, STARTUP_END = 0x1E00120, 0x1E0025C
TEXT1_LMA, TEXT1_END = 0x1E0025C, 0x1E35DAA
RODATA_LMA, RODATA_END = 0x1E35DAC, 0x1E3A5F8
TEXT2_LMA, TEXT2_END = 0x1E3A5F8, 0x1E44B1A
DATA_LMA, DATA_VMA, DATA_LEN = 0x1E44B1C, 0x00000840, 0x0F60
DCODE_LMA, DCODE_VMA, DCODE_CODE_LEN = 0x1E45A7C, 0x02005640, 0x19C0
DCODE_FOOTER_LMA, DCODE_FOOTER_VMA, DCODE_FOOTER_LEN = 0x1E4743C, 0x02007000, 0x14

INSN_RE = re.compile(r"^\s*([0-9a-fA-F]+):\s+((?:[0-9a-fA-F]{2}\s+)+)\t(.*)$")
ANNOT_RE = re.compile(r"\s*<[^<>]+:\s*[0-9a-fA-F]+\s*>\s*$")
REG_IMM_RE = re.compile(r"^(r\d+|sp|ssp|usp|reti)\s*=\s*(\d+)$")
BRANCH_RE = re.compile(r"^(.*\b(?:call|goto))\s+(-?\d+)$")

# Verified RAM-pointer offsets inside .rodata (excluding numeric constants/UUIDs/ASCII)
RODATA_RAM_PTR_VAS = {
    # lp_target_table low-RAM .data_code function pointers (VMA - 0x02000000)
    0x1E35F50, 0x1E35F54, 0x1E35F60, 0x1E35F68, 0x1E35F6C,
    # task/queue table in .rodata (name_ptr, bss_ptr, 0x10, bss_ptr2)
    0x1E38044, 0x1E3804C, 0x1E38054, 0x1E3805C, 0x1E38064,
    0x1E3806C, 0x1E38074, 0x1E3807C, 0x1E38084, 0x1E3808C,
    # device/driver struct RAM pointers
    0x1E38644, 0x1E38648, 0x1E38950, 0x1E38954,
    0x1E38978, 0x1E3897C, 0x1E389A0, 0x1E389A4,
    # .data string/cfg pointer tables
    0x1E38C60, 0x1E38C64, 0x1E38C68,
    0x1E38C80, 0x1E38C84, 0x1E38C88,
}

# Verified RAM-pointer VMAs inside .data (0x0840..0x17A0)
DATA_RAM_PTR_VMAS = {
    0x08C4, 0x099C,
    0x0A40, 0x0A44, 0x0A6C, 0x0A70, 0x0A78, 0x0A7C,  # LIST_HEAD_INIT self-ptrs
    0x0AD0, 0x0B58, 0x0B60, 0x0B68,
    0x0C90, 0x0C98, 0x0C9C, 0x0CA0,
}

# Explicit _start linker symbol overrides by instruction VA
START_SYM_OVERRIDES = {
    0x1E00120: "__boot_sp",
    0x1E00126: "__boot_sp",
    0x1E00132: "__bss1_start",
    0x1E00138: "__bss1_zero_size",
    0x1E00150: "__bss2_start",
    0x1E00156: "__bss2_zero_size",
    0x1E0016C: "__data_vma_start",
    0x1E00172: "__data_lma_start",
    0x1E00178: "__data_size",
    0x1E00192: "__data_code_ram_start",
    0x1E00198: "__data_code_lma_start",
    0x1E0019E: "__data_code_copy_size",
    0x1E00254: "rom_main_entry",
}


def parse_rom_symbols(ld_path: Path) -> dict[int, str]:
    out: dict[int, str] = {}
    for line in ld_path.read_text(encoding="utf-8").splitlines():
        m = re.match(r"^\s*PROVIDE\(([A-Za-z0-9_]+)\s*=\s*(0x[0-9a-fA-F]+)\);", line)
        if not m:
            continue
        sym, addr = m.group(1), int(m.group(2), 16)
        # Prefer rom_* aliases over __stub_* for readability
        if addr not in out or sym.startswith("rom_"):
            out[addr] = sym
    return out


def disasm_section(tc_bin: Path, blob: bytes, vma: int) -> dict[int, tuple[bytes, str]]:
    with tempfile.TemporaryDirectory() as td:
        td_p = Path(td)
        lines = [".section .text", ".globl _s", "_s:"]
        for i in range(0, len(blob), 32):
            lines.append(".byte " + ",".join(f"0x{b:02x}" for b in blob[i : i + 32]))
        (td_p / "s.s").write_text("\n".join(lines) + "\n", encoding="utf-8")
        subprocess.check_call(
            [str(tc_bin / "clang"), "-target", "q32s", "-integrated-as", "-c", str(td_p / "s.s"), "-o", str(td_p / "s.o")]
        )
        subprocess.check_call(
            [str(tc_bin / "ld"), "-m", "elf32q32s", "-Ttext", hex(vma), "-e", "_s", str(td_p / "s.o"), "-o", str(td_p / "s.elf")]
        )
        out = subprocess.check_output([str(tc_bin / "objdump"), "-d", str(td_p / "s.elf")], text=True)
    insns: dict[int, tuple[bytes, str]] = {}
    for line in out.splitlines():
        m = INSN_RE.match(line)
        if not m:
            continue
        va = int(m.group(1), 16)
        raw = bytes.fromhex(m.group(2).strip())
        mnem = ANNOT_RE.sub("", m.group(3).strip()).strip()
        insns[va] = (raw, mnem)
    return insns


def is_flash_va(v: int) -> bool:
    return BASE <= v <= APP_END


def is_dcode_exec_va(v: int) -> bool:
    return DCODE_VMA <= v <= (DCODE_VMA + DCODE_CODE_LEN + DCODE_FOOTER_LEN)


def is_app_ram_va(v: int) -> bool:
    return 0x0840 <= v < 0xFC00


def probe_exact_encodings(tc_bin: Path, mnems: list[tuple[int, bytes, str]]) -> set[int]:
    """Return set of VAs where clang's assembled bytes differ from stock bytes for non-relocatable insns."""
    with tempfile.TemporaryDirectory() as td:
        td_p = Path(td)
        lines = [".section .text"] + [mn for _, _, mn in mnems]
        (td_p / "p.s").write_text("\n".join(lines) + "\n", encoding="utf-8")
        subprocess.check_call(
            [str(tc_bin / "clang"), "-target", "q32s", "-integrated-as", "-c", str(td_p / "p.s"), "-o", str(td_p / "p.o")]
        )
        out = subprocess.check_output([str(tc_bin / "objdump"), "-d", str(td_p / "p.o")], text=True)
    re_raws: list[bytes] = []
    for line in out.splitlines():
        m = INSN_RE.match(line)
        if m:
            re_raws.append(bytes.fromhex(m.group(2).strip()))
    assert len(re_raws) == len(mnems), f"count mismatch {len(re_raws)} != {len(mnems)}"
    mismatch_vas: set[int] = set()
    for (va, orig_raw, _), new_raw in zip(mnems, re_raws):
        if orig_raw != new_raw:
            mismatch_vas.add(va)
    return mismatch_vas


def emit_raw_bytes(blob: bytes) -> list[str]:
    out = []
    for i in range(0, len(blob), 16):
        chunk = blob[i : i + 16]
        out.append("    .byte " + ", ".join(f"0x{b:02x}" for b in chunk))
    return out


def emit_exact_insn_bytes(raw: bytes, mnem: str) -> str:
    if len(raw) == 2:
        val = struct.unpack("<H", raw)[0]
        return f"    .short 0x{val:04x} /* exact-enc: {mnem} */"
    if len(raw) == 4:
        w0, w1 = struct.unpack("<HH", raw)
        return f"    .short 0x{w0:04x}, 0x{w1:04x} /* exact-enc: {mnem} */"
    return "    .byte " + ", ".join(f"0x{b:02x}" for b in raw) + f" /* exact-enc: {mnem} */"


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--app-bin", type=Path, required=True, help="decrypted stock 1.20 app.bin")
    ap.add_argument("--q32s-bin", type=Path, required=True, help="path to q32s/bin directory")
    ap.add_argument("--out-dir", type=Path, default=ROOT / "asm" / "reloc")
    ap.add_argument("--text1-chunks", type=int, default=8)
    ap.add_argument("--text2-chunks", type=int, default=2)
    args = ap.parse_args()

    stock = args.app_bin.read_bytes()
    sha = hashlib.sha256(stock).hexdigest()
    if len(stock) != APP_SIZE or sha != STOCK_APP_SHA256:
        raise SystemExit(f"stock app.bin mismatch: len={len(stock)} sha={sha}")

    regions_doc = json.loads((ROOT / "census" / "app_regions.json").read_text(encoding="utf-8"))
    funcs_doc = json.loads((ROOT / "census" / "functions.json").read_text(encoding="utf-8"))
    regions = regions_doc["regions"]
    funcs = funcs_doc["functions"]
    rom_syms = parse_rom_symbols(ROOT / "linker" / "rom_symbols.ld")

    # Canonical unique symbol for every function
    func_sym_by_va: dict[int, str] = {}
    func_info_by_va: dict[int, dict] = {}
    name_counts: dict[str, int] = {}
    for f in funcs:
        name_counts[f["name"]] = name_counts.get(f["name"], 0) + 1
    for f in funcs:
        va = int(f["va"], 16)
        if va == 0x1E00120:
            sym = "_start"
        elif va == 0x1E001D0:
            sym = "_ota_reboot_trampoline"
        else:
            sym = f"fn_{va:08x}"
        func_sym_by_va[va] = sym
        func_info_by_va[va] = f

    # Disassemble all 4 executable sections
    print("Disassembling executable sections with q32s objdump...")
    dis_startup = disasm_section(args.q32s_bin, stock[STARTUP_LMA - BASE : STARTUP_END - BASE], STARTUP_LMA)
    dis_text1 = disasm_section(args.q32s_bin, stock[TEXT1_LMA - BASE : TEXT1_END - BASE], TEXT1_LMA)
    dis_text2 = disasm_section(args.q32s_bin, stock[TEXT2_LMA - BASE : TEXT2_END - BASE], TEXT2_LMA)
    dis_dcode = disasm_section(args.q32s_bin, stock[DCODE_LMA - BASE : DCODE_LMA - BASE + DCODE_CODE_LEN], DCODE_VMA)
    dis_by_sec = {
        "text.startup": dis_startup,
        "text1": dis_text1,
        "text2": dis_text2,
        "data_code": dis_dcode,
    }

    # Build region index by section
    by_sec: dict[str, list[dict]] = {}
    for r in regions:
        by_sec.setdefault(r["section"], []).append(r)

    # Pass 1: collect all needed labels & symbol references across ALL sections
    # Global labels needed in code (mid-function targets / alt entries / code data ptrs)
    needed_code_globals: set[int] = set()
    # Local intra-function labels needed per function (fn_va -> set[target_va])
    needed_local_labels: dict[int, set[int]] = {}
    # Labels needed inside .rodata, embedded_rodata, .data, .bss
    needed_rodata_labels: set[int] = set()
    needed_embed_labels: set[int] = set()
    needed_ram_labels: set[int] = set()
    # Track exact-encoding non-relocatable instructions to check with clang
    non_reloc_check: list[tuple[int, bytes, str]] = []

    # Map every code region to its owning function VA (if any)
    fn_spans_by_sec: dict[str, list[tuple[int, int, int]]] = {}
    for f in funcs:
        s = int(f["va"], 16)
        e = int(f["end_va"], 16)
        fn_spans_by_sec.setdefault(f["section"], []).append((s, e, s))
    for k in fn_spans_by_sec:
        fn_spans_by_sec[k].sort()

    def owning_fn(sec: str, va: int) -> int | None:
        spans = fn_spans_by_sec.get(sec, [])
        lo, hi = 0, len(spans) - 1
        while lo <= hi:
            mid = (lo + hi) // 2
            s, e, fva = spans[mid]
            if s <= va < e:
                return fva
            if va < s:
                hi = mid - 1
            else:
                lo = mid + 1
        return None

    # Helper to classify an address reference
    def register_addr_ref(v: int) -> None:
        if v in func_sym_by_va or v in rom_syms or v in (0, 0x02000000):
            return
        if RODATA_LMA <= v <= RODATA_END:
            needed_rodata_labels.add(v)
        elif is_app_ram_va(v):
            needed_ram_labels.add(v)
        elif is_flash_va(v) or is_dcode_exec_va(v):
            # Could be embedded_rodata, mid-function code, or section boundary
            needed_embed_labels.add(v)
            needed_code_globals.add(v)

    def reg_vma_span(reg: dict) -> tuple[int, int]:
        v0 = int(reg["vma"], 16)
        size = int(reg["lma_end"], 16) - int(reg["lma"], 16)
        return v0, v0 + size

    # Scan all code regions & jump tables
    jtbl_entries_by_va: dict[int, list[int]] = {}
    for sec in ("text.startup", "text1", "text2", "data_code"):
        dis = dis_by_sec[sec]
        for reg in by_sec.get(sec, []):
            v0, v1 = reg_vma_span(reg)
            kind = reg["kind"]
            if kind in ("jump_table_tbb", "jump_table_tbh"):
                lma0 = int(reg["lma"], 16)
                lma1 = int(reg["lma_end"], 16)
                blob = stock[lma0 - BASE : lma1 - BASE]
                fva = owning_fn(sec, v0 - 2) or owning_fn(sec, v0)
                targets = []
                if kind == "jump_table_tbb":
                    # Check if last byte is 0x00 alignment pad when odd? Use exact entries from blob
                    for b in blob:
                        tgt = v0 + 2 * b
                        targets.append(tgt)
                else:
                    for i in range(0, len(blob) - 1, 2):
                        w = struct.unpack_from("<H", blob, i)[0]
                        tgt = v0 + 2 * w
                        targets.append(tgt)
                jtbl_entries_by_va[v0] = targets
                for tgt in targets:
                    if fva is not None and owning_fn(sec, tgt) == fva:
                        needed_local_labels.setdefault(fva, set()).add(tgt)
                    else:
                        needed_code_globals.add(tgt)
                continue
            if kind != "code":
                continue
            va = v0
            while va < v1:
                raw, mnem = dis[va]
                fva = owning_fn(sec, va)
                mb = BRANCH_RE.match(mnem)
                if mb:
                    rel = int(mb.group(2))
                    tgt = va + len(raw) + rel
                    if tgt in rom_syms or tgt == 0x02000000:
                        pass
                    elif fva is not None and owning_fn(sec, tgt) == fva and tgt not in func_sym_by_va:
                        needed_local_labels.setdefault(fva, set()).add(tgt)
                    elif tgt in func_sym_by_va:
                        pass
                    else:
                        needed_code_globals.add(tgt)
                else:
                    mi = REG_IMM_RE.match(mnem)
                    if va in START_SYM_OVERRIDES:
                        pass
                    elif mi and len(raw) == 6 and raw[1] == 0xFF:
                        imm = int(mi.group(2))
                        if imm == 0 or is_flash_va(imm) or is_dcode_exec_va(imm) or is_app_ram_va(imm) or imm in rom_syms:
                            register_addr_ref(imm)
                        else:
                            non_reloc_check.append((va, raw, mnem))
                    else:
                        non_reloc_check.append((va, raw, mnem))
                va += len(raw)

    # Scan .rodata, embedded_rodata, .data, data_code_footer for 32-bit pointers
    rodata_ptrs: dict[int, int] = {}
    for off in range(0, RODATA_END - RODATA_LMA - 3, 4):
        va = RODATA_LMA + off
        v = struct.unpack_from("<I", stock, va - BASE)[0]
        if is_flash_va(v) or is_dcode_exec_va(v) or v in rom_syms:
            rodata_ptrs[va] = v
            register_addr_ref(v)
        elif va in RODATA_RAM_PTR_VAS:
            rodata_ptrs[va] = v
            if 0x5640 <= v < 0x7000:
                # Low-RAM alias of .data_code function
                dcode_vma = v + 0x02000000
                register_addr_ref(dcode_vma)
            else:
                needed_ram_labels.add(v)

    embed_ptrs: dict[int, int] = {}
    for reg in regions:
        if reg["kind"] != "embedded_rodata":
            continue
        lma0, lma1 = int(reg["lma"], 16), int(reg["lma_end"], 16)
        v0 = int(reg["vma"], 16)
        for off in range(0, (lma1 - lma0) - 3, 4):
            va = v0 + off
            v = struct.unpack_from("<I", stock, lma0 - BASE + off)[0]
            if is_flash_va(v) or is_dcode_exec_va(v) or v in rom_syms:
                embed_ptrs[va] = v
                register_addr_ref(v)
            elif reg["name"] == "rodata_sensor_ops_ptrs" and 0x0840 <= v < 0x17A0:
                embed_ptrs[va] = v
                needed_ram_labels.add(v)

    data_ptrs: dict[int, int] = {}
    for off in range(0, DATA_LEN - 3, 4):
        vma = DATA_VMA + off
        v = struct.unpack_from("<I", stock, DATA_LMA - BASE + off)[0]
        if is_flash_va(v) or is_dcode_exec_va(v) or v in rom_syms:
            data_ptrs[vma] = v
            register_addr_ref(v)
        elif vma in DATA_RAM_PTR_VMAS:
            data_ptrs[vma] = v
            needed_ram_labels.add(v)

    footer_ptrs: dict[int, int] = {}
    for off in range(0, DCODE_FOOTER_LEN - 3, 4):
        vma = DCODE_FOOTER_VMA + off
        v = struct.unpack_from("<I", stock, DCODE_FOOTER_LMA - BASE + off)[0]
        if is_flash_va(v) or is_dcode_exec_va(v) or v in rom_syms:
            footer_ptrs[vma] = v
            register_addr_ref(v)

    # Probe non-relocatable instructions once so exact-encoding variants are known upfront
    print(f"Probing {len(non_reloc_check)} non-relocatable instructions for exact encoding...")
    exact_enc_vas = probe_exact_encodings(args.q32s_bin, non_reloc_check)
    print(f"  exact-encoding ALU variants preserved verbatim: {len(exact_enc_vas)}")

    # Build symbol lookup table for all target VAs
    # Map embedded_rodata spans so we know which needed_embed_labels belong there
    embed_spans = [
        (*reg_vma_span(r), r["name"])
        for r in regions
        if r["kind"] == "embedded_rodata"
    ]

    def in_embed(v: int) -> bool:
        return any(s <= v < e for s, e, _ in embed_spans)

    # Map .data_code low-RAM aliases (0x5640..0x7020) directly to exec-VMA symbols
    def dcode_ram_expr(v: int) -> str:
        exec_vma = v + 0x02000000
        return f"({sym_for_target(exec_vma)} - 0x02000000)"

    # Register exec-VMA targets for any 0x5640..0x7020 RAM references
    for v in list(needed_ram_labels):
        if 0x5640 <= v < 0x7020:
            register_addr_ref(v + 0x02000000)

    # Known 24-byte embedded BLE UUID/descriptor table at 0x1e31b2e..0x1e31b46
    RAW_DATA_FUNC_VAS = {0x1E31B2E, 0x1E31B3A}

    def sym_for_target(v: int) -> str:
        if v == 0:
            return "__weak_undef_0"
        if v == 0x02000000:
            return "__weak_undef_call_02000000"
        if v in rom_syms:
            return rom_syms[v]
        if v in func_sym_by_va:
            return func_sym_by_va[v]
        if v == RODATA_LMA:
            return "__rodata_start"
        if v == RODATA_END:
            return "__rodata_end"
        if v == TEXT1_END:
            return "__text1_end"
        if v == TEXT2_END:
            return "__text2_end"
        if v == DATA_LMA:
            return "__data_lma_start"
        if v == DCODE_LMA:
            return "__data_code_lma_start"
        if v == APP_END:
            return "__app_flash_end"
        if RODATA_LMA < v < RODATA_END:
            return f"ro_{v:08x}"
        if is_app_ram_va(v):
            return f"g_ram_{v:04x}"
        if in_embed(v):
            return f"emb_{v:08x}"
        if is_flash_va(v) or is_dcode_exec_va(v):
            return f"L_code_{v:08x}"
        raise ValueError(f"Unclassified symbol target {v:#x}")

    # Emit helpers
    args.out_dir.mkdir(parents=True, exist_ok=True)
    for old in args.out_dir.glob("*.S"):
        old.unlink()

    manifest_files: list[str] = []

    def emit_code_region_lines(sec: str, reg: dict, dis: dict[int, tuple[bytes, str]]) -> list[str]:
        v0, v1 = reg_vma_span(reg)
        lma0 = int(reg["lma"], 16)
        lma1 = int(reg["lma_end"], 16)
        kind = reg["kind"]
        out: list[str] = []

        if kind == "padding":
            if v0 in needed_code_globals:
                out.append(f".globl L_code_{v0:08x}")
                out.append(f"L_code_{v0:08x}:")
            out.extend(emit_raw_bytes(stock[lma0 - BASE : lma1 - BASE]))
            return out

        if kind == "embedded_rodata":
            blob = stock[lma0 - BASE : lma1 - BASE]
            out.append(f"/* embedded_rodata: {reg['name']} (0x{v0:08x}..0x{v1:08x}) */")
            pos = 0
            n = len(blob)
            while pos < n:
                va = v0 + pos
                if va in needed_embed_labels:
                    out.append(f".globl emb_{va:08x}")
                    out.append(f"emb_{va:08x}:")
                if va in embed_ptrs and pos + 4 <= n:
                    tgt = embed_ptrs[va]
                    out.append(f"    .long {sym_for_target(tgt)}")
                    pos += 4
                else:
                    # Collect run until next label or pointer
                    run_end = pos + 1
                    while run_end < n:
                        nva = v0 + run_end
                        if nva in needed_embed_labels or nva in embed_ptrs:
                            break
                        run_end += 1
                    out.extend(emit_raw_bytes(blob[pos:run_end]))
                    pos = run_end
            return out

        if kind in ("jump_table_tbb", "jump_table_tbh"):
            blob = stock[lma0 - BASE : lma1 - BASE]
            jlbl = f".Ljtbl_{v0:08x}"
            fva = owning_fn(sec, v0 - 2) or owning_fn(sec, v0)
            local_set = needed_local_labels.get(fva, set()) if fva is not None else set()
            if v0 in needed_code_globals:
                out.append(f".globl L_code_{v0:08x}")
                out.append(f"L_code_{v0:08x}:")
            out.append(f"{jlbl}:")
            if kind == "jump_table_tbb":
                # Note: if tbb table has odd entries + trailing 0x00 align byte, detect pad byte
                # A trailing 0x00 byte whose target (v0) points back at the table itself is alignment padding!
                entries = list(blob)
                has_pad = len(entries) >= 2 and (len(entries) % 2 == 0) and entries[-1] == 0
                if has_pad:
                    # Only treat trailing 0x00 as pad if v0 is NOT a valid instruction
                    if v0 not in dis or (v0 in jtbl_entries_by_va):
                        pass
                for idx, b in enumerate(entries):
                    tgt = v0 + 2 * b
                    if idx == len(entries) - 1 and b == 0 and tgt == v0:
                        out.append("    .byte 0x00 /* tbb align pad */")
                    else:
                        tlbl = f".L_{tgt:08x}" if tgt in local_set else sym_for_target(tgt)
                        out.append(f"    .byte ({tlbl} - {jlbl}) / 2")
            else:
                for i in range(0, len(blob) - 1, 2):
                    w = struct.unpack_from("<H", blob, i)[0]
                    tgt = v0 + 2 * w
                    tlbl = f".L_{tgt:08x}" if tgt in local_set else sym_for_target(tgt)
                    out.append(f"    .short ({tlbl} - {jlbl}) / 2")
                if len(blob) % 2:
                    out.append(f"    .byte 0x{blob[-1]:02x}")
            return out

        assert kind == "code", kind
        if v0 == 0x1E31B2E:
            sym = func_sym_by_va[v0]
            out.append(f"\n/* embedded BLE/GATT descriptor table @ 0x{v0:08x}..0x{v1:08x} */")
            out.append(f".globl {sym}")
            out.append(f"{sym}:")
            out.extend(emit_raw_bytes(stock[lma0 - BASE : lma1 - BASE]))
            return out
        va = v0
        if v0 == 0x1E31B3A:
            sym = func_sym_by_va[v0]
            out.append(f"\n/* embedded BLE/GATT descriptor tail @ 0x{v0:08x}..0x01e31b46 */")
            out.append(f".globl {sym}")
            out.append(f"{sym}:")
            out.extend(emit_raw_bytes(stock[lma0 - BASE : 0x1E31B46 - BASE]))
            va = 0x1E31B46
        while va < v1:
            raw, mnem = dis[va]
            fva = owning_fn(sec, va)
            local_set = needed_local_labels.get(fva, set()) if fva is not None else set()
            if va in func_sym_by_va:
                sym = func_sym_by_va[va]
                finfo = func_info_by_va[va]
                out.append(f"\n/* {finfo['name']} ({finfo['domain']}, {finfo['owner']}) @ 0x{va:08x} */")
                out.append(f".globl {sym}")
                out.append(f".type {sym}, @function")
                out.append(f"{sym}:")
                # Emit unique domain alias if distinct from canonical name
                dname = finfo["name"]
                if dname != sym and name_counts.get(dname, 0) == 1 and not dname.startswith("sub_"):
                    out.append(f".globl {dname}")
                    out.append(f".set {dname}, {sym}")
            if va in needed_code_globals and va not in func_sym_by_va:
                out.append(f".globl L_code_{va:08x}")
                out.append(f"L_code_{va:08x}:")
            if va in local_set:
                out.append(f".L_{va:08x}:")

            # Emit instruction
            mb = BRANCH_RE.match(mnem)
            if mb:
                prefix, rel_s = mb.group(1), mb.group(2)
                tgt = va + len(raw) + int(rel_s)
                if fva is not None and tgt in local_set and tgt not in func_sym_by_va:
                    tlbl = f".L_{tgt:08x}"
                else:
                    tlbl = sym_for_target(tgt)
                out.append(f"    {prefix} {tlbl}")
            elif va in START_SYM_OVERRIDES:
                mi = REG_IMM_RE.match(mnem)
                assert mi, mnem
                out.append(f"    {mi.group(1)} = {START_SYM_OVERRIDES[va]}")
            elif va in exact_enc_vas:
                out.append(emit_exact_insn_bytes(raw, mnem))
            else:
                mi = REG_IMM_RE.match(mnem)
                if mi and len(raw) == 6 and raw[1] == 0xFF:
                    imm = int(mi.group(2))
                    if 0x5640 <= imm < 0x7020:
                        out.append(f"    {mi.group(1)} = {dcode_ram_expr(imm)}")
                    elif imm == 0 or is_flash_va(imm) or is_dcode_exec_va(imm) or is_app_ram_va(imm) or imm in rom_syms:
                        out.append(f"    {mi.group(1)} = {sym_for_target(imm)}")
                    else:
                        out.append(f"    {mnem}")
                else:
                    out.append(f"    {mnem}")
            va += len(raw)
        return out

    # Clean stale .S files in out_dir before emitting fresh TU files
    for stale in args.out_dir.glob("*.S"):
        stale.unlink()

    # 1. Emit 00_startup.S
    lines = [
        "/* Phase 1 relocatable .text.startup (_start + _ota_reboot_trampoline) */",
        '.section .text.startup, "ax", @progbits',
    ]
    for reg in by_sec["text.startup"]:
        lines.extend(emit_code_region_lines("text.startup", reg, dis_startup))
    (args.out_dir / "00_startup.S").write_text("\n".join(lines) + "\n", encoding="utf-8")
    manifest_files.append("00_startup.S")

    # Helper to partition code/jtbl/embedded groups along exact OEM TU section boundaries
    # so 2-byte near branches stay within one .section and 4-byte near branches cross a
    # .section boundary — preserving 100% stock byte-exactness with 100% symbolic branches.
    def emit_tu_partitioned_section(
        sec: str,
        prefix: str,
        dis: dict[int, tuple[bytes, str]],
        regs_override: list[dict] | None = None,
    ) -> None:
        regs = by_sec[sec] if regs_override is None else regs_override
        groups: list[list[dict]] = []
        cur_group: list[dict] = []
        cur_fn: int | None = None
        for r in regs:
            v0 = int(r["vma"], 16)
            fva = (
                owning_fn(sec, v0)
                if r["kind"] == "code"
                else (owning_fn(sec, v0 - 2) if r["kind"].startswith("jump_table") else None)
            )
            if fva is not None and fva == cur_fn and cur_group:
                cur_group.append(r)
            else:
                if cur_group:
                    groups.append(cur_group)
                cur_group = [r]
                cur_fn = fva
        if cur_group:
            groups.append(cur_group)

        # Map VA -> group index for exact OEM TU cut solving (code regions only!)
        g_spans = [(int(g[0]["vma"], 16), reg_vma_span(g[-1])[1]) for g in groups]
        g_starts = [s for s, _ in g_spans]
        code_spans = [
            reg_vma_span(r) for grp in groups for r in grp if r["kind"] == "code"
        ]
        code_starts = [s for s, _ in code_spans]

        def is_code_va(va: int) -> bool:
            i = bisect.bisect_right(code_starts, va) - 1
            return 0 <= i < len(code_spans) and code_spans[i][0] <= va < code_spans[i][1]

        def grp_idx(va: int) -> int:
            i = bisect.bisect_right(g_starts, va) - 1
            if 0 <= i < len(g_spans) and g_spans[i][0] <= va < g_spans[i][1]:
                return i
            return -1

        forbidden: set[int] = set()
        diff_pairs: list[tuple[int, int]] = []
        for va, (raw, mnem) in dis.items():
            if not is_code_va(va):
                continue
            m = BRANCH_RE.match(mnem)
            if not m:
                continue
            op = m.group(1).strip()
            if op not in ("call", "goto"):
                continue
            tgt = va + len(raw) + int(m.group(2))
            delta_short = tgt - (va + 2)
            if not (-2048 <= delta_short <= 2046):
                continue
            gi = grp_idx(va)
            gj = grp_idx(tgt)
            if gi < 0 or gj < 0 or gi == gj:
                continue
            a, b = (gi, gj) if gi < gj else (gj, gi)
            if len(raw) == 2:
                for k in range(a, b):
                    forbidden.add(k)
            elif len(raw) == 4:
                diff_pairs.append((a, b))

        cuts: set[int] = set()
        for a, b in sorted(diff_pairs, key=lambda x: x[1]):
            if any(a <= c < b for c in cuts):
                continue
            allowed = [k for k in range(a, b) if k not in forbidden]
            if not allowed:
                raise RuntimeError(f"TU boundary conflict in {sec} between groups {a}..{b}")
            cuts.add(allowed[-1])

        bounds = [0] + sorted(c + 1 for c in cuts) + [len(groups)]
        for tu_idx in range(len(bounds) - 1):
            g0, g1 = bounds[tu_idx], bounds[tu_idx + 1]
            fname = f"{prefix}_tu{tu_idx:02d}.S"
            out = [
                f"/* Phase 1 relocatable {sec} TU {tu_idx:02d} */",
                f'.section .{sec}.tu_{tu_idx:02d}, "ax", @progbits',
            ]
            for grp in groups[g0:g1]:
                first_v0 = int(grp[0]["vma"], 16)
                fn_sym = func_sym_by_va.get(first_v0)
                if fn_sym:
                    out.append(f"#ifndef REPLACE_{fn_sym}")
                for r in grp:
                    out.extend(emit_code_region_lines(sec, r, dis))
                if fn_sym:
                    out.append(f"#endif /* REPLACE_{fn_sym} */")
            (args.out_dir / fname).write_text("\n".join(out) + "\n", encoding="utf-8")
            manifest_files.append(fname)

    # 2. Emit .text1 TUs
    emit_tu_partitioned_section("text1", "10_text1", dis_text1)

    # 3. Emit 20_rodata.S
    ro_sec_map = {
        "rodata_vfs_sdfile_ops": ".rodata.vfs_sdfile_ops",
        "rodata_initcall_tables": ".rodata.initcall_tables",
        "rodata_device_and_event_tables": ".rodata.device_and_event_tables",
        "rodata_lp_target_table": ".rodata.lp_target_table",
        "rodata_const_nibbles": ".rodata.const_nibbles",
        "rodata_string_pool": ".rodata.string_pool",
        "rodata_dsp_gatt_and_sdk_tables": ".rodata.dsp_gatt_and_sdk_tables",
    }
    ro_lines = ["/* Phase 1 relocatable .rodata (all 7 sub-regions, symbolized pointers & labels) */"]
    for reg in by_sec["rodata"]:
        v0, v1 = reg_vma_span(reg)
        sec_nm = ro_sec_map[reg["name"]]
        ro_lines.append(f'\n.section {sec_nm}, "a", @progbits')
        ro_lines.append(f".globl {reg['name']}")
        ro_lines.append(f"{reg['name']}:")
        blob = stock[v0 - BASE : v1 - BASE]
        pos = 0
        n = len(blob)
        while pos < n:
            va = v0 + pos
            if va in needed_rodata_labels:
                ro_lines.append(f".globl ro_{va:08x}")
                ro_lines.append(f"ro_{va:08x}:")
            if va in rodata_ptrs and pos + 4 <= n:
                tgt = rodata_ptrs[va]
                if va in RODATA_RAM_PTR_VAS and 0x5640 <= tgt < 0x7000:
                    dcode_sym = sym_for_target(tgt + 0x02000000)
                    ro_lines.append(f"    .long {dcode_sym} - 0x02000000")
                else:
                    ro_lines.append(f"    .long {sym_for_target(tgt)}")
                pos += 4
            else:
                run_end = pos + 1
                while run_end < n:
                    nva = v0 + run_end
                    if nva in needed_rodata_labels or nva in rodata_ptrs:
                        break
                    run_end += 1
                ro_lines.extend(emit_raw_bytes(blob[pos:run_end]))
                pos = run_end
    (args.out_dir / "20_rodata.S").write_text("\n".join(ro_lines) + "\n", encoding="utf-8")
    manifest_files.append("20_rodata.S")

    # 4. Emit .text2 TUs
    emit_tu_partitioned_section("text2", "30_text2", dis_text2)

    # 5. Emit 40_data.S (.data VMA 0x0840..0x17A0)
    data_lines = [
        "/* Phase 1 relocatable .data (initialized RAM globals, VMA 0x0840..0x17A0) */",
        '.section .data.stock, "aw", @progbits',
    ]
    data_blob = stock[DATA_LMA - BASE : DATA_LMA - BASE + DATA_LEN]
    pos = 0
    while pos < DATA_LEN:
        vma = DATA_VMA + pos
        if vma in needed_ram_labels:
            data_lines.append(f".globl g_ram_{vma:04x}")
            data_lines.append(f"g_ram_{vma:04x}:")
        if vma in data_ptrs and pos + 4 <= DATA_LEN:
            tgt = data_ptrs[vma]
            data_lines.append(f"    .long {sym_for_target(tgt)}")
            pos += 4
        else:
            run_end = pos + 1
            while run_end < DATA_LEN:
                nvma = DATA_VMA + run_end
                if nvma in needed_ram_labels or nvma in data_ptrs:
                    break
                run_end += 1
            data_lines.extend(emit_raw_bytes(data_blob[pos:run_end]))
            pos = run_end
    (args.out_dir / "40_data.S").write_text("\n".join(data_lines) + "\n", encoding="utf-8")
    manifest_files.append("40_data.S")

    # 6. Emit .data_code TUs + 51_data_code_footer.S
    dcode_code_regs = [r for r in by_sec["data_code"] if r["kind"] != "data_code_footer"]
    emit_tu_partitioned_section("data_code", "50_data_code", dis_dcode, regs_override=dcode_code_regs)
    dc_lines = [
        "/* Phase 1 relocatable .data_code_footer (20-byte D2AC footer @ VMA 0x02007000) */",
        '.section .data_code_footer, "a", @progbits',
        ".globl __data_code_footer",
        "__data_code_footer:",
    ]
    foot_blob = stock[DCODE_FOOTER_LMA - BASE : DCODE_FOOTER_LMA - BASE + DCODE_FOOTER_LEN]
    for off in range(0, DCODE_FOOTER_LEN, 4):
        vma = DCODE_FOOTER_VMA + off
        if vma in footer_ptrs:
            dc_lines.append(f"    .long {sym_for_target(footer_ptrs[vma])}")
        else:
            val = struct.unpack_from("<I", foot_blob, off)[0]
            dc_lines.append(f"    .long 0x{val:08x}")
    (args.out_dir / "51_data_code_footer.S").write_text("\n".join(dc_lines) + "\n", encoding="utf-8")
    manifest_files.append("51_data_code_footer.S")

    # 7. Emit 60_bss_syms.S (all RAM global symbols outside .data: .bss1, .bss2, stack/heap)
    bss_lines = [
        "/* Phase 1 RAM global symbol definitions (.bss1 0x1FC0..0x5640, .bss2 0x7020..0xBB00, stack/heap) */",
    ]
    bss1_addrs = sorted(a for a in needed_ram_labels if 0x1FC0 <= a < 0x5640)
    bss2_addrs = sorted(a for a in needed_ram_labels if 0x7020 <= a < 0xBB00)
    other_ram_addrs = sorted(a for a in needed_ram_labels if not (0x0840 <= a < 0x17A0) and not (0x1FC0 <= a < 0x5640) and not (0x7020 <= a < 0xBB00))

    bss_lines.append('\n.section .bss1.stock, "aw", @nobits')
    cur = 0x1FC0
    for a in bss1_addrs:
        if a > cur:
            bss_lines.append(f"    .space {a - cur}")
        bss_lines.append(f".globl g_ram_{a:04x}")
        bss_lines.append(f"g_ram_{a:04x}:")
        cur = a
    if cur < 0x5640:
        bss_lines.append(f"    .space {0x5640 - cur}")

    bss_lines.append('\n.section .bss2.stock, "aw", @nobits')
    cur = 0x7020
    for a in bss2_addrs:
        if a > cur:
            bss_lines.append(f"    .space {a - cur}")
        bss_lines.append(f".globl g_ram_{a:04x}")
        bss_lines.append(f"g_ram_{a:04x}:")
        cur = a
    if cur < 0xBB00:
        bss_lines.append(f"    .space {0xBB00 - cur}")

    if other_ram_addrs:
        bss_lines.append("\n/* Fixed stack/heap RAM addresses */")
        for a in other_ram_addrs:
            if 0x5640 <= a < 0x7020:
                continue
            bss_lines.append(f".globl g_ram_{a:04x}")
            bss_lines.append(f".set g_ram_{a:04x}, 0x{a:04x}")

    (args.out_dir / "60_bss_syms.S").write_text("\n".join(bss_lines) + "\n", encoding="utf-8")
    manifest_files.append("60_bss_syms.S")

    manifest = {
        "schema_version": 1,
        "stock_app_sha256": STOCK_APP_SHA256,
        "stock_app_size": APP_SIZE,
        "files": manifest_files,
        "stats": {
            "functions": len(funcs),
            "rodata_pointers": len(rodata_ptrs),
            "embed_pointers": len(embed_ptrs),
            "data_pointers": len(data_ptrs),
            "footer_pointers": len(footer_ptrs),
            "ram_symbols": len(needed_ram_labels),
            "exact_enc_alu_insns": len(exact_enc_vas),
        },
    }
    (args.out_dir / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"Wrote {len(manifest_files)} relocatable assembly files + manifest.json to {args.out_dir}")
    print("Stats:", manifest["stats"])
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
