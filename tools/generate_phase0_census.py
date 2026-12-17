#!/usr/bin/env python3
"""Generate Phase 0 binary census & ABI discovery artifacts for stock TK5 app.bin.

Requires a local stock 1.20 app.bin, the JieLi q32s toolchain (clang/ld/objdump),
and BD19 rom.lst from fw-AC63_BT_SDK. Outputs deterministic, repo-safe JSON and
linker scripts with zero vendor binaries or host-specific paths.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import re
import struct
import subprocess
import tempfile
from collections import Counter, defaultdict
from pathlib import Path

BASE = 0x1E00120
APP_SIZE = 291632
APP_END = BASE + APP_SIZE  # 0x1E47450
STOCK_APP_SHA256 = "428bf51fa54bcf15f3beabe10f2111f17740ff6c47a4c82a318368d7565f7a56"

# Top-level section boundaries proven directly from crt0 (_start @ 0x1E00120)
STARTUP_START, STARTUP_END = 0x1E00120, 0x1E0025C
TEXT1_START, TEXT1_END = 0x1E0025C, 0x1E35DAA
TEXT1_PAD_END = 0x1E35DAC
RODATA_START, RODATA_END = 0x1E35DAC, 0x1E3A5F8
TEXT2_START, TEXT2_END = 0x1E3A5F8, 0x1E44B1A
TEXT2_PAD_END = 0x1E44B1C
DATA1_LMA, DATA1_VMA, DATA1_LEN = 0x1E44B1C, 0x0840, 0x0F60  # -> 0x1E45A7C
DATA2_LMA, DATA2_RAM, DATA2_LEN = 0x1E45A7C, 0x5640, 0x19D4  # -> 0x1E47450
DATA2_EXEC = 0x02005640
DATA2_CODE_LEN = 0x19C0  # 0x02005640..0x02007000 executable code
DATA2_TAIL_LEN = 0x14    # 0x02007000..0x02007014 metadata footer ("D2AC")

# Verified embedded non-code .rodata islands inside .text1 and .text2
EMBED_RODATA = [
    (0x1E2BEC8, 0x1E2BFC4, "rodata_bt_and_crc16_tbl", "text1", "jieli_sdk_ble"),
    (0x1E2F888, 0x1E2F8FC, "rodata_ble_lut", "text1", "jieli_sdk_ble"),
    (0x1E32238, 0x1E3225C, "rodata_sensor_ops_ptrs", "text1", "jieli_sdk_system"),
    (0x1E3C9F0, 0x1E3CA18, "rodata_btctrler_ptr_tbl_1", "text2", "jieli_sdk_btctrler"),
    (0x1E3CD9C, 0x1E3CDB4, "rodata_btctrler_ptr_tbl_2", "text2", "jieli_sdk_btctrler"),
    (0x1E3F970, 0x1E3FA00, "rodata_btctrler_chan_tbl", "text2", "jieli_sdk_btctrler"),
    (0x1E41A62, 0x1E41A7C, "rodata_btctrler_cfg_tbl", "text2", "jieli_sdk_btctrler"),
    (0x1E422E4, 0x1E425F4, "rodata_crypto_sbox_tbl", "text2", "jieli_sdk_crypto"),
    (0x1E42D10, 0x1E42E7E, "rodata_update_strings_tbl", "text2", "jieli_sdk_ota"),
]

# Verified .rodata sub-regions (0x1E35DAC..0x1E3A5F8, 18,508 B)
RODATA_SUBREGIONS = [
    (0x1E35DAC, 0x1E35E24, "rodata_vfs_sdfile_ops", "linker_table", "jieli_sdk_system"),
    (0x1E35E24, 0x1E35E60, "rodata_initcall_tables", "linker_table", "jieli_sdk_system"),
    (0x1E35E60, 0x1E35EBC, "rodata_device_and_event_tables", "linker_table", "jieli_sdk_system"),
    (0x1E35EBC, 0x1E35F90, "rodata_lp_target_table", "linker_table", "jieli_sdk_system"),
    (0x1E35F90, 0x1E35F9C, "rodata_const_nibbles", "const_data", "tk5_oem"),
    (0x1E35F9C, 0x1E38030, "rodata_string_pool", "strings", "mixed_oem_sdk"),
    (0x1E38030, 0x1E3A5F8, "rodata_dsp_gatt_and_sdk_tables", "const_data", "mixed_oem_sdk"),
]

INSN_RE = re.compile(r"^\s*([0-9a-fA-F]+):\s+((?:[0-9a-fA-F]{2}\s+)+)\t(.*)$")
REL_BRANCH_RE = re.compile(r"\b(call|goto)\s+(-?\d+)")


def disasm_blob(tc_bin: Path, blob: bytes, vma: int) -> list[tuple[int, bytes, str]]:
    with tempfile.TemporaryDirectory() as td:
        td_p = Path(td)
        lines = [".section .text", ".globl _s", "_s:"]
        for i in range(0, len(blob), 32):
            lines.append(".byte " + ",".join(f"0x{b:02x}" for b in blob[i : i + 32]))
        (td_p / "s.s").write_text("\n".join(lines) + "\n")
        subprocess.check_call(
            [str(tc_bin / "clang"), "-target", "q32s", "-integrated-as", "-c", str(td_p / "s.s"), "-o", str(td_p / "s.o")]
        )
        subprocess.check_call(
            [str(tc_bin / "ld"), "-m", "elf32q32s", "-Ttext", hex(vma), "-e", "_s", str(td_p / "s.o"), "-o", str(td_p / "s.elf")]
        )
        out = subprocess.check_output([str(tc_bin / "objdump"), "-d", str(td_p / "s.elf")], text=True)
    insns: list[tuple[int, bytes, str]] = []
    for line in out.splitlines():
        m = INSN_RE.match(line)
        if not m:
            continue
        insns.append((int(m.group(1), 16), bytes.fromhex(m.group(2).strip()), m.group(3).strip()))
    return insns


def parse_rom_lst(rom_lst_path: Path) -> tuple[dict[int, str], dict[str, tuple[int, list[str]]]]:
    text = rom_lst_path.read_text(errors="replace")
    rom_funcs: dict[str, tuple[int, list[str]]] = {}
    cur_name: str | None = None
    cur_addr: int | None = None
    cur_lines: list[str] = []
    for line in text.splitlines():
        m_sym = re.match(r"^([A-Za-z_.$][A-Za-z0-9_.$]*):\s*$", line)
        if m_sym:
            if cur_name and cur_addr is not None:
                rom_funcs[cur_name] = (cur_addr, cur_lines)
            cur_name = m_sym.group(1)
            cur_addr = None
            cur_lines = []
            continue
        m_ins = re.match(r"^\s*([0-9a-fA-F]+):\s+", line)
        if m_ins and cur_name:
            if cur_addr is None:
                cur_addr = int(m_ins.group(1), 16)
            cur_lines.append(line)
    if cur_name and cur_addr is not None:
        rom_funcs[cur_name] = (cur_addr, cur_lines)
    by_off = {addr: name for name, (addr, _) in rom_funcs.items()}
    return by_off, rom_funcs


def find_jump_tables(
    insns: list[tuple[int, bytes, str]],
    blob: bytes,
    blob_base: int,
    va_lo: int,
    va_hi: int,
    embed_ranges: list[tuple[int, int]],
) -> list[dict]:
    def in_embed(va: int) -> bool:
        return any(a <= va < b for a, b in embed_ranges)

    tables: list[dict] = []
    skip_until = va_lo
    for i, (va, _raw, asm) in enumerate(insns):
        if va < va_lo or va >= va_hi or va < skip_until or in_embed(va):
            continue
        is_tbb = bool(re.match(r"^tbb\s+\[r\d+\]$", asm))
        is_tbh = bool(re.match(r"^tbh\s+\[r\d+\]$", asm))
        if not (is_tbb or is_tbh):
            continue
        n_cases: int | None = None
        for b in range(i - 1, max(-1, i - 14), -1):
            pva, _praw, pasm = insns[b]
            if pva < skip_until:
                break
            m = re.search(r"if[s]?\s*\(r\d+\s*(>|>=)\s*(\d+)\)\s*goto", pasm)
            if m:
                op, val = m.group(1), int(m.group(2))
                n_cases = val + 1 if op == ">" else val
                break
        tbase = va + 2
        off = tbase - blob_base
        if is_tbb:
            if n_cases is not None and 2 <= n_cases <= 256:
                tbytes = (n_cases + 1) & ~1
                entries = list(blob[off : off + n_cases])
            else:
                min_tgt = 10**9
                entries = []
                k = 0
                while tbase + k < min_tgt and k < 256:
                    e = blob[off + k]
                    if e == 0:
                        break
                    tgt = tbase + 2 * e
                    if tgt < min_tgt:
                        min_tgt = tgt
                    entries.append(e)
                    k += 1
                n_cases = len(entries)
                tbytes = (n_cases + 1) & ~1
        else:
            if n_cases is not None and 2 <= n_cases <= 512:
                tbytes = n_cases * 2
                entries = [struct.unpack_from("<H", blob, off + 2 * k)[0] for k in range(n_cases)]
            else:
                min_tgt = 10**9
                entries = []
                k = 0
                while tbase + 2 * k < min_tgt and k < 512:
                    e = struct.unpack_from("<H", blob, off + 2 * k)[0]
                    if e == 0:
                        break
                    tgt = tbase + 2 * e
                    if tgt < min_tgt:
                        min_tgt = tgt
                    entries.append(e)
                    k += 1
                n_cases = len(entries)
                tbytes = n_cases * 2
        targets = [tbase + 2 * e for e in entries]
        assert targets and min(targets) == tbase + tbytes, f"Jump table end mismatch at {hex(va)}"
        tables.append(
            {
                "insn_va": va,
                "kind": "tbb" if is_tbb else "tbh",
                "table_va": tbase,
                "end_va": tbase + tbytes,
                "size": tbytes,
                "cases": n_cases,
                "targets": targets,
            }
        )
        skip_until = tbase + tbytes
    return tables


def is_uncond_end(asm: str) -> bool:
    return (
        asm in ("rts", "rti", "pc = [sp++]")
        or bool(re.match(r"^\{pc\b.*\}\s*=\s*\[sp\+\+\]$", asm))
        or bool(re.match(r"^goto\s+", asm))
    )


def is_prologue(asm: str) -> bool:
    return asm == "[--sp] = rets" or bool(re.match(r"^\[--sp\]\s*=\s*\{rets\b", asm))


def subtract_ranges(lo: int, hi: int, excludes: list[tuple[int, int]]) -> list[tuple[int, int]]:
    segs = [(lo, hi)]
    for ex_a, ex_b in sorted(excludes):
        nxt = []
        for s_a, s_b in segs:
            if ex_b <= s_a or ex_a >= s_b:
                nxt.append((s_a, s_b))
            else:
                if s_a < ex_a:
                    nxt.append((s_a, ex_a))
                if ex_b < s_b:
                    nxt.append((ex_b, s_b))
        segs = nxt
    return segs


def classify_domain(va: int, section: str, src_file: str | None) -> tuple[str, str]:
    if section == "text.startup":
        return "crt0", "sdk_startup"
    if section == "data_code":
        return "jieli_data_code", "jieli_sdk"
    if section == "text2":
        if va < 0x1E422E4:
            return "jieli_sdk_btctrler", "jieli_sdk"
        if va < 0x1E42D10:
            return "jieli_sdk_crypto", "jieli_sdk"
        if va < 0x1E44380:
            return "jieli_sdk_ota", "jieli_sdk"
        return "jieli_sdk_clock_power", "jieli_sdk"
    # text1: use verified src/ycbt hint when available, else linker band
    if src_file:
        stem = src_file.removesuffix("_fw.c")
        if stem in ("fatfs", "btctrler", "advt", "ble_gatt"):
            if va >= 0x1E2BEC8:
                return "jieli_sdk_ble", "jieli_sdk"
        if va < 0x1E28000:
            return f"tk5_{stem}", "tk5_oem"
    if va < 0x1E04000:
        return "tk5_board_power_ota", "tk5_oem"
    if va < 0x1E08000:
        return "tk5_ycbt_userlog_fs", "tk5_oem"
    if va < 0x1E0C000:
        return "tk5_ppg_measure_time", "tk5_oem"
    if va < 0x1E14000:
        return "tk5_ycbt_history_live", "tk5_oem"
    if va < 0x1E18000:
        return "tk5_tasks_ble_glue", "tk5_oem"
    if va < 0x1E20000:
        return "tk5_algo_hrm_hrv", "tk5_oem"
    if va < 0x1E28000:
        return "tk5_imu_sleep_spo2", "tk5_oem"
    if va < 0x1E2BEC8:
        return "libgcc_softfloat_dsp", "jieli_sdk"
    if va < 0x1E3225C:
        return "jieli_sdk_btstack_fatfs", "jieli_sdk"
    return "jieli_sdk_system_vfs", "jieli_sdk"


def load_named_src_map(repo_root: Path) -> dict[int, tuple[str, str]]:
    out: dict[int, tuple[str, str]] = {}
    ycbt_dir = repo_root / "src/ycbt"
    if not ycbt_dir.exists():
        return out
    for p in sorted(ycbt_dir.glob("*.c")):
        txt = p.read_text(errors="replace")
        for m in re.finditer(
            r"(0x0?1[eE][0-9a-fA-F]{5}|FUN_01[eE][0-9a-fA-F]{5}).{0,260}?\b(tk5_[a-zA-Z0-9_]+)\s*\(",
            txt,
            re.S,
        ):
            raw_va, fn = m.group(1), m.group(2)
            va = int(raw_va[4:], 16) if raw_va.startswith("FUN_") else int(raw_va, 16)
            if va >= BASE and va not in out:
                out[va] = (fn, p.name)
    return out


def load_named_ram_notes(repo_root: Path) -> dict[int, str]:
    notes: dict[int, str] = {}
    p = repo_root / "src/stubs/NAMED-RAM.md"
    if not p.exists():
        return notes
    for line in p.read_text(errors="replace").splitlines():
        if not line.startswith("|") or "`0x" not in line:
            continue
        cols = [c.strip() for c in line.split("|")[1:-1]]
        if len(cols) < 3:
            continue
        for m in re.finditer(r"0x([0-9a-fA-F]+)", cols[0]):
            addr = int(m.group(1), 16)
            if addr < 0x10000:
                notes[addr] = f"{cols[1]} — {cols[2]}".strip(" —")
    return notes


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--app-bin", type=Path, required=True, help="Path to stock 1.20 app.bin")
    ap.add_argument("--q32s-bin", type=Path, required=True, help="Path to JieLi q32s bin/ directory")
    ap.add_argument("--rom-lst", type=Path, required=True, help="Path to BD19 rom.lst")
    ap.add_argument("--repo-root", type=Path, default=Path(__file__).resolve().parents[1])
    args = ap.parse_args()

    repo = args.repo_root.resolve()
    app = args.app_bin.read_bytes()
    sha = hashlib.sha256(app).hexdigest()
    assert len(app) == APP_SIZE, f"Expected {APP_SIZE} B app.bin, got {len(app)}"
    assert sha == STOCK_APP_SHA256, f"Expected stock 1.20 app.bin sha256 {STOCK_APP_SHA256}, got {sha}"

    rom_by_off, rom_funcs = parse_rom_lst(args.rom_lst)
    app_insns = disasm_blob(args.q32s_bin, app, BASE)
    d2_blob = app[DATA2_LMA - BASE : DATA2_LMA - BASE + DATA2_LEN]
    d2_insns = disasm_blob(args.q32s_bin, d2_blob, DATA2_EXEC)

    embed_ranges = [(a, b) for a, b, _, _, _ in EMBED_RODATA]
    jt1 = find_jump_tables(app_insns, app, BASE, STARTUP_START, TEXT1_END, embed_ranges)
    jt2 = find_jump_tables(app_insns, app, BASE, TEXT2_START, TEXT2_END, embed_ranges)
    jtd2 = find_jump_tables(d2_insns, d2_blob, DATA2_EXEC, DATA2_EXEC, DATA2_EXEC + DATA2_CODE_LEN, [])
    all_jts = jt1 + jt2 + jtd2
    jt_ranges = [(t["table_va"], t["end_va"]) for t in all_jts]

    def is_noncode(va: int) -> bool:
        return any(a <= va < b for a, b in jt_ranges) or any(a <= va < b for a, b in embed_ranges)

    all_code_spans = [
        ("text.startup", app_insns, STARTUP_START, STARTUP_END),
        ("text1", app_insns, TEXT1_START, TEXT1_END),
        ("text2", app_insns, TEXT2_START, TEXT2_END),
        ("data_code", d2_insns, DATA2_EXEC, DATA2_EXEC + DATA2_CODE_LEN),
    ]

    valid_insn_va = {
        va
        for _, insns, lo, hi in all_code_spans
        for va, _raw, _asm in insns
        if lo <= va < hi and not is_noncode(va)
    }

    call_tgts: Counter[int] = Counter()
    ptr_code_tgts: Counter[int] = Counter()
    rom_refs: dict[int, Counter[str]] = defaultdict(Counter)
    weak_undef_calls: list[dict] = []

    def in_any_code(va: int) -> bool:
        if is_noncode(va):
            return False
        return (
            (STARTUP_START <= va < TEXT1_END)
            or (TEXT2_START <= va < TEXT2_END)
            or (DATA2_EXEC <= va < DATA2_EXEC + DATA2_CODE_LEN)
        )

    # Scan calls, gotos, and ROM references
    for rname, insns, lo, hi in all_code_spans:
        for va, raw, asm in insns:
            if not (lo <= va < hi) or is_noncode(va):
                continue
            m = REL_BRANCH_RE.search(asm)
            if m:
                op, rel = m.group(1), int(m.group(2))
                tgt = va + len(raw) + rel
                if in_any_code(tgt):
                    if op == "call":
                        call_tgts[tgt] += 1
                elif 0x02100000 <= tgt < 0x02110000:
                    off = tgt - 0x02000000
                    assert off in rom_by_off, f"Unmapped ROM target {hex(tgt)} from {hex(va)}"
                    rom_refs[tgt][f"{rname}:{op}"] += 1
                elif tgt == 0x02000000 and op == "call":
                    weak_undef_calls.append({"caller_va": f"0x{va:07x}", "target": "0x02000000", "note": "guarded by if (r12 == 0) where r12 = 0 (undefined weak hook)"})
                else:
                    raise AssertionError(f"Unexpected external target {hex(tgt)} from {hex(va)}: {asm}")
            if len(raw) == 6 and (raw[0] & 0xF0) in (0xC0, 0xE0) and raw[1] == 0xFF:
                val = struct.unpack_from("<I", raw, 2)[0]
                if val == 0x00106060:
                    rom_refs[val][f"{rname}:reti_imm32"] += 1

    # Pointer tables into code
    ptr_scan_ranges = [
        (RODATA_START, RODATA_END),
        (DATA1_LMA, DATA1_LMA + DATA1_LEN),
        (DATA2_LMA + DATA2_CODE_LEN, DATA2_LMA + DATA2_LEN),
    ] + embed_ranges
    for a, b in ptr_scan_ranges:
        for va in range((a + 3) & ~3, b - 3, 4):
            val = struct.unpack_from("<I", app, va - BASE)[0]
            if val in valid_insn_va:
                ptr_code_tgts[val] += 1

    # Recover canonical non-overlapping functions across all code spans
    jt_by_base = {t["table_va"]: (t["end_va"], t["targets"]) for t in all_jts}
    known_entries = set(call_tgts) | set(ptr_code_tgts) | {STARTUP_START, 0x1E001D0}
    named_src = load_named_src_map(repo)

    raw_funcs: list[dict] = []
    for rname, insns, lo, hi in all_code_spans:
        sub_segs = subtract_ranges(lo, hi, embed_ranges if rname != "data_code" else [])
        for seg_lo, seg_hi in sub_segs:
            seq = []
            for va, raw, asm in insns:
                if va < seg_lo or va >= seg_hi or is_noncode(va):
                    continue
                jt_end, jt_tgts = jt_by_base.get(va + len(raw), (va + len(raw), []))
                seq.append((va, len(raw), asm, jt_end, jt_tgts))
            if not seq:
                continue

            cur_start = seq[0][0]
            max_reach = cur_start
            prev_ended = False
            cur_alts: list[int] = []

            def flush_fn(end_idx: int) -> None:
                k = end_idx
                while k > 0 and seq[k][2] == "nop" and seq[k][0] > cur_start:
                    k -= 1
                f_end = seq[k][3]
                raw_funcs.append(
                    {
                        "start": cur_start,
                        "end": f_end,
                        "section": rname,
                        "alt_entries": list(cur_alts),
                    }
                )

            for i, (va, ln, asm, _end_va, jt_tgts) in enumerate(seq):
                if prev_ended and va >= max_reach and asm == "nop" and va not in known_entries:
                    continue
                split_now = False
                if i > 0 and prev_ended and va >= max_reach:
                    split_now = True
                elif i > 0 and prev_ended and (va in call_tgts or is_prologue(asm)):
                    # Clean split for contiguous thunk veneers (e.g. 0x1e27408..0x1e2741c)
                    split_now = True
                if split_now:
                    flush_fn(i - 1)
                    cur_start = va
                    max_reach = va
                    prev_ended = False
                    cur_alts = []
                elif i > 0 and va in call_tgts:
                    cur_alts.append(va)

                for tgt in jt_tgts:
                    if seg_lo <= tgt < seg_hi and tgt > max_reach:
                        max_reach = tgt
                m = REL_BRANCH_RE.search(asm)
                if m:
                    op, rel = m.group(1), int(m.group(2))
                    tgt = va + ln + rel
                    if op == "goto" and seg_lo <= tgt < seg_hi:
                        is_cond = asm.startswith("if")
                        if is_cond or (tgt not in known_entries and abs(tgt - va) < 2048):
                            if tgt > max_reach:
                                max_reach = tgt
                prev_ended = is_uncond_end(asm)
            flush_fn(len(seq) - 1)

    # Enrich functions & sort by LMA
    jt_by_fn: dict[int, list[str]] = defaultdict(list)
    for t in all_jts:
        for fn in raw_funcs:
            if fn["start"] <= t["insn_va"] < fn["end"]:
                jt_by_fn[fn["start"]].append(f"0x{t['table_va']:07x}")
                break

    functions_out: list[dict] = []
    for fn in raw_funcs:
        s, e, sec = fn["start"], fn["end"], fn["section"]
        lma = (DATA2_LMA + (s - DATA2_EXEC)) if sec == "data_code" else s
        src_hint = named_src.get(s)
        domain, owner = classify_domain(s, sec, src_hint[1] if src_hint else None)
        if s == STARTUP_START:
            name = "_start"
        elif s == 0x1E001D0:
            name = "_ota_reboot_trampoline"
        elif src_hint:
            name = src_hint[0]
        else:
            name = f"sub_{s:08x}"
        functions_out.append(
            {
                "va": f"0x{s:08x}",
                "end_va": f"0x{e:08x}",
                "lma": f"0x{lma:07x}",
                "size": e - s,
                "section": sec,
                "domain": domain,
                "owner": owner,
                "name": name,
                "src_draft": src_hint[1] if src_hint else None,
                "call_refs": call_tgts[s],
                "ptr_refs": ptr_code_tgts[s],
                "jump_tables": jt_by_fn.get(s, []),
                "alt_entries": [f"0x{a:08x}" for a in fn["alt_entries"]],
            }
        )
    functions_out.sort(key=lambda x: int(x["lma"], 16))

    # Build exact 100%-coverage, zero-gap, zero-overlap LMA region map of 0x1E00120..0x1E47450!
    # Every byte in app.bin belongs to exactly one entry in `regions`!
    regions: list[dict] = []

    def add_region(lma_s: int, lma_e: int, vma_s: int, kind: str, section: str, name: str, owner: str) -> None:
        if lma_e <= lma_s:
            return
        regions.append(
            {
                "lma": f"0x{lma_s:07x}",
                "lma_end": f"0x{lma_e:07x}",
                "vma": f"0x{vma_s:08x}",
                "size": lma_e - lma_s,
                "kind": kind,
                "section": section,
                "name": name,
                "owner": owner,
            }
        )

    # Collect all non-padding owned blocks in LMA order:
    # 1. Functions (with their jump tables split out cleanly so jump tables are explicitly typed!)
    owned_spans: list[tuple[int, int, int, str, str, str, str]] = []
    # Add jump tables first
    for t in all_jts:
        if t["table_va"] >= DATA2_EXEC:
            lma_s = DATA2_LMA + (t["table_va"] - DATA2_EXEC)
            sec = "data_code"
            owner = "jieli_sdk"
        else:
            lma_s = t["table_va"]
            sec = "text1" if lma_s < TEXT1_END else "text2"
            owner = "tk5_oem" if lma_s < 0x1E28000 else "jieli_sdk"
        owned_spans.append((lma_s, lma_s + t["size"], t["table_va"], f"jump_table_{t['kind']}", sec, f"jtbl_{t['table_va']:08x}", owner))

    jt_lma_intervals = [(a, b) for a, b, *_ in owned_spans]
    for fn in functions_out:
        lma_s = int(fn["lma"], 16)
        lma_e = lma_s + fn["size"]
        vma_base = int(fn["va"], 16)
        # Subtract any jump tables contained inside this function so spans stay strictly disjoint!
        parts = subtract_ranges(lma_s, lma_e, jt_lma_intervals)
        for idx_p, (pa, pb) in enumerate(parts):
            vma_p = vma_base + (pa - lma_s)
            pname = fn["name"] if len(parts) == 1 else f"{fn['name']}_part{idx_p}"
            owned_spans.append((pa, pb, vma_p, "code", fn["section"], pname, fn["owner"]))

    # 2. Embedded .rodata islands inside .text1 / .text2
    for a, b, nm, sec, dom in EMBED_RODATA:
        owned_spans.append((a, b, a, "embedded_rodata", sec, nm, "jieli_sdk"))

    # 3. Primary .rodata sub-regions
    for a, b, nm, kind, dom in RODATA_SUBREGIONS:
        owned_spans.append((a, b, a, f"rodata_{kind}", "rodata", nm, dom))

    # 4. .data (LMA 0x1E44B1C..0x1E45A7C -> RAM VMA 0x0840..0x17A0)
    owned_spans.append((DATA1_LMA, DATA1_LMA + DATA1_LEN, DATA1_VMA, "data", "data", "ram_initialized_data", "mixed_oem_sdk"))

    # 5. .data_code metadata footer (LMA 0x1E4743C..0x1E47450 -> VMA 0x02007000..0x02007014)
    owned_spans.append(
        (DATA2_LMA + DATA2_CODE_LEN, DATA2_LMA + DATA2_LEN, DATA2_EXEC + DATA2_CODE_LEN, "data_code_footer", "data_code", "d2ac_metadata_footer", "jieli_sdk")
    )

    owned_spans.sort(key=lambda x: x[0])

    # Verify zero overlaps among owned_spans and fill exact alignment padding gaps (asserting every gap is 0x00 nop padding!)
    cursor = BASE
    for lma_s, lma_e, vma_s, kind, sec, nm, owner in owned_spans:
        assert lma_s >= cursor, f"Overlap at LMA {hex(lma_s)} < cursor {hex(cursor)} ({nm})"
        if lma_s > cursor:
            pad_bytes = app[cursor - BASE : lma_s - BASE]
            assert all(b == 0x00 for b in pad_bytes), (
                f"Non-zero gap {hex(cursor)}..{hex(lma_s)} ({len(pad_bytes)} B): {pad_bytes.hex()}"
            )
            pad_sec = "data_code" if cursor >= DATA2_LMA else ("text2" if cursor >= TEXT2_START else "text1")
            pad_vma = (DATA2_EXEC + (cursor - DATA2_LMA)) if cursor >= DATA2_LMA else cursor
            add_region(cursor, lma_s, pad_vma, "padding", pad_sec, f"pad_{cursor:07x}", "alignment")
        add_region(lma_s, lma_e, vma_s, kind, sec, nm, owner)
        cursor = lma_e
    assert cursor == APP_END, f"Final cursor {hex(cursor)} != APP_END {hex(APP_END)}"

    # Reconcile ALL 1,349 entries in q32s-out/matching/units.json & all 54 overlaps!
    units_path = repo / "q32s-out/matching/units.json"
    units = json.loads(units_path.read_text())
    fn_by_va = {int(f["va"], 16): f for f in functions_out}
    fn_intervals = [(int(f["va"], 16), int(f["end_va"], 16), f) for f in functions_out]
    alt_to_parent = {
        int(a, 16): f
        for f in functions_out
        for a in f["alt_entries"]
    }

    units_sorted = sorted(
        (
            int(u["stock_va"]) if isinstance(u["stock_va"], int) else int(u["stock_va"], 0),
            int(u["stock_size"]),
            u["id"],
            u.get("kind", "unknown"),
        )
        for u in units
    )
    overlap_pairs = []
    for i in range(len(units_sorted) - 1):
        a_va, a_sz, a_id, _ = units_sorted[i]
        b_va, b_sz, b_id, _ = units_sorted[i + 1]
        if a_va + a_sz > b_va:
            overlap_pairs.append(
                {
                    "first_id": a_id,
                    "first_va": f"0x{a_va:07x}",
                    "first_size": a_sz,
                    "second_id": b_id,
                    "second_va": f"0x{b_va:07x}",
                    "second_size": b_sz,
                    "overlap_bytes": (a_va + a_sz) - b_va,
                }
            )

    reconciled = []
    rec_counts: Counter[str] = Counter()
    for va, sz, uid, ukind in units_sorted:
        if RODATA_START <= va < RODATA_END:
            status = "rodata_false_positive"
            parent = None
            note = "Inside .rodata (0x1E35DAC..0x1E3A5F8), not executable code"
        elif any(a <= va < b for a, b in embed_ranges) or any(a <= va < b for a, b in jt_ranges):
            status = "inside_embedded_data_or_jtbl"
            parent = None
            note = "Inside jump table or embedded .rodata island"
        elif va in fn_by_va:
            status = "canonical_match"
            parent = fn_by_va[va]["va"]
            note = f"Matches canonical function {fn_by_va[va]['name']} ({fn_by_va[va]['size']} B vs legacy {sz} B)"
        elif va in alt_to_parent:
            status = "alternate_entry"
            parent = alt_to_parent[va]["va"]
            note = f"Fallthrough secondary entry inside {alt_to_parent[va]['name']}"
        else:
            enc = next((f for s, e, f in fn_intervals if s <= va < e), None)
            assert enc is not None, f"Unreconciled unit {uid} @ {hex(va)}"
            status = "merged_into_parent"
            parent = enc["va"]
            note = f"Mid-function split / switch block inside {enc['name']} ({enc['va']}..{enc['end_va']})"
        rec_counts[status] += 1
        reconciled.append(
            {
                "legacy_id": uid,
                "legacy_va": f"0x{va:07x}",
                "legacy_size": sz,
                "legacy_kind": ukind,
                "status": status,
                "canonical_va": parent,
                "note": note,
            }
        )

    # Trace runtime mask-ROM RAM symbols from rom.lst
    visited_rom: set[str] = set()
    q_rom = [rom_by_off[t - 0x02000000] for t in rom_refs if t >= 0x02100000]
    rom_ram_syms: dict[int, str] = {}
    while q_rom:
        fn = q_rom.pop()
        if fn in visited_rom or fn not in rom_funcs:
            continue
        visited_rom.add(fn)
        for l in rom_funcs[fn][1]:
            for m in re.finditer(r"<([A-Za-z_.$][A-Za-z0-9_.$]*)\s*:\s*([0-9a-fA-F]+)\s*>", l):
                sym, addr_hex = m.group(1), m.group(2)
                addr = int(addr_hex, 16)
                if sym in rom_funcs and sym not in visited_rom:
                    q_rom.append(sym)
                elif 0xFC00 <= addr < 0x10000 and "+" not in sym:
                    rom_ram_syms[addr] = sym

    # Dereference-filtered RAM & MMIO catalog across all clean code
    ram_derefs: dict[int, list[str]] = defaultdict(list)
    mmio_derefs: dict[int, list[str]] = defaultdict(list)

    def reg_is_derefed(insns: list[tuple[int, bytes, str]], idx: int, reg: str) -> bool:
        for j in range(idx + 1, min(len(insns), idx + 12)):
            a = insns[j][2]
            if f"[{reg} " in a or f"[{reg}+" in a or f"[{reg}]" in a or f"[{reg}++" in a:
                return True
            if re.match(rf"^{reg}\s*=", a) and f"{reg} +" not in a:
                break
            if re.match(r"^(call|goto|rts|rti)\b", a):
                # Passing r0..r3 into a call (like memcpy/memset/mutex) is also a valid pointer use for RAM
                return reg in ("r0", "r1", "r2", "r3")
        return False

    for rname, insns, lo, hi in all_code_spans:
        for idx, (va, raw, asm) in enumerate(insns):
            if not (lo <= va < hi) or is_noncode(va):
                continue
            val = None
            reg = None
            if len(raw) == 6 and (raw[0] & 0xF0) == 0xC0 and raw[1] == 0xFF:
                val = struct.unpack_from("<I", raw, 2)[0]
                reg = f"r{raw[0] & 0xF}"
            elif len(raw) == 4 and (raw[0] & 0xF0) == 0x00 and raw[1] == 0xFB:
                sv = struct.unpack_from("<h", raw, 2)[0]
                if 0x0800 <= sv < 0x8000:
                    val = sv
                    reg = f"r{raw[0] & 0xF}"
            if val is None or reg is None:
                continue
            if 0x0800 <= val < 0x10000:
                if reg_is_derefed(insns, idx, reg):
                    ram_derefs[val].append(f"0x{va:07x}")
            elif 0x1A0000 <= val < 0x1F4000:
                if reg_is_derefed(insns, idx, reg):
                    mmio_derefs[val].append(f"0x{va:07x}")

    named_ram_notes = load_named_ram_notes(repo)

    ram_segments = [
        {"start": "0x0000", "end": "0x0800", "size": 0x0800, "name": "rom_low_vectors_scratch", "ownership": "rom_pinned", "relocatable": False, "evidence": "Hardware vectors & mask-ROM cold-boot scratch"},
        {"start": "0x0800", "end": "0x0840", "size": 0x0040, "name": "uboot_boot_info", "ownership": "rom_pinned", "relocatable": False, "evidence": "Written by _start -> sub_01e35c70 from uboot r0 handoff struct"},
        {"start": "0x0840", "end": "0x17A0", "size": 0x0F60, "name": "app_data", "ownership": "app_relocatable", "relocatable": True, "evidence": "_start copies 3,936 B from LMA 0x1E44B1C; zero runtime ROM refs"},
        {"start": "0x17A0", "end": "0x1FC0", "size": 0x0820, "name": "app_boot_stack", "ownership": "app_relocatable", "relocatable": True, "evidence": "_start sets sp = ssp = 0x1FB0 (top of 2,064 B boot stack)"},
        {"start": "0x1FC0", "end": "0x5640", "size": 0x3680, "name": "app_bss1", "ownership": "app_relocatable", "relocatable": True, "evidence": "_start zeroes 0x1FC0..0x5630 (13,936 B) + 16 B align pad; zero runtime ROM refs"},
        {"start": "0x5640", "end": "0x7020", "size": 0x19E0, "name": "app_data_code", "ownership": "app_relocatable", "relocatable": True, "evidence": "_start copies 6,612 B from LMA 0x1E45A7C (exec alias 0x02005640..0x02007014) + 12 B align pad"},
        {"start": "0x7020", "end": "0xBB00", "size": 0x4AE0, "name": "app_bss2", "ownership": "app_relocatable", "relocatable": True, "evidence": "_start zeroes 0x7020..0xBB00 (19,168 B); zero runtime ROM refs"},
        {"start": "0xBB00", "end": "0xFC00", "size": 0x4100, "name": "app_heap_vmm_bt_pool", "ownership": "app_relocatable", "relocatable": True, "evidence": "Dynamic pmalloc/vmm/FreeRTOS heap & BT pool between _bss2_end and ROM work area"},
        {"start": "0xFC00", "end": "0x10000", "size": 0x0400, "name": "rom_runtime_sram", "ownership": "rom_pinned", "relocatable": False, "evidence": "Mask-ROM FreeRTOS/vmm/pmalloc/IRQ runtime globals proven from BD19 rom.lst (the_debug_isr_stack..v_mems) + clock @ 0xFC04"},
    ]

    def seg_for_ram(addr: int) -> str:
        for seg in ram_segments:
            if int(str(seg["start"]), 16) <= addr < int(str(seg["end"]), 16):
                return str(seg["name"])
        return "unknown"

    ram_slots = []
    for addr in sorted(ram_derefs):
        refs = ram_derefs[addr]
        ram_slots.append(
            {
                "addr": f"0x{addr:04x}",
                "segment": seg_for_ram(addr),
                "refs": len(refs),
                "sample_callers": refs[:5],
                "rom_symbol": rom_ram_syms.get(addr),
                "note": named_ram_notes.get(addr),
            }
        )

    # Group MMIO by 256 B peripheral page
    mmio_pages: dict[int, list[dict]] = defaultdict(list)
    for addr in sorted(mmio_derefs):
        refs = mmio_derefs[addr]
        mmio_pages[addr & 0xFFFF00].append(
            {
                "addr": f"0x{addr:06x}",
                "refs": len(refs),
                "sample_callers": refs[:5],
            }
        )
    mmio_out = {
        "total_unique_addrs": len(mmio_derefs),
        "total_refs": sum(len(v) for v in mmio_derefs.values()),
        "pages": [
            {
                "page": f"0x{page:06x}",
                "reg_count": len(regs),
                "total_refs": sum(r["refs"] for r in regs),
                "registers": regs,
            }
            for page, regs in sorted(mmio_pages.items())
        ],
    }

    # Write outputs under census/ and linker/
    census_dir = repo / "census"
    linker_dir = repo / "linker"
    census_dir.mkdir(parents=True, exist_ok=True)
    linker_dir.mkdir(parents=True, exist_ok=True)

    kind_bytes: Counter[str] = Counter()
    owner_bytes: Counter[str] = Counter()
    for r in regions:
        kind_bytes[r["kind"]] += r["size"]
        owner_bytes[r["owner"]] += r["size"]

    app_regions_doc = {
        "schema_version": 1,
        "stock_app_sha256": STOCK_APP_SHA256,
        "base_va": f"0x{BASE:07x}",
        "end_va": f"0x{APP_END:07x}",
        "total_bytes": APP_SIZE,
        "accounted_bytes": sum(r["size"] for r in regions),
        "sections": [
            {"name": "text.startup", "lma": f"0x{STARTUP_START:07x}", "lma_end": f"0x{STARTUP_END:07x}", "vma": f"0x{STARTUP_START:08x}", "size": STARTUP_END - STARTUP_START},
            {"name": "text1", "lma": f"0x{TEXT1_START:07x}", "lma_end": f"0x{TEXT1_END:07x}", "vma": f"0x{TEXT1_START:08x}", "size": TEXT1_END - TEXT1_START},
            {"name": "pad_text1", "lma": f"0x{TEXT1_END:07x}", "lma_end": f"0x{TEXT1_PAD_END:07x}", "vma": f"0x{TEXT1_END:08x}", "size": TEXT1_PAD_END - TEXT1_END},
            {"name": "rodata", "lma": f"0x{RODATA_START:07x}", "lma_end": f"0x{RODATA_END:07x}", "vma": f"0x{RODATA_START:08x}", "size": RODATA_END - RODATA_START},
            {"name": "text2", "lma": f"0x{TEXT2_START:07x}", "lma_end": f"0x{TEXT2_END:07x}", "vma": f"0x{TEXT2_START:08x}", "size": TEXT2_END - TEXT2_START},
            {"name": "pad_text2", "lma": f"0x{TEXT2_END:07x}", "lma_end": f"0x{TEXT2_PAD_END:07x}", "vma": f"0x{TEXT2_END:08x}", "size": TEXT2_PAD_END - TEXT2_END},
            {"name": "data", "lma": f"0x{DATA1_LMA:07x}", "lma_end": f"0x{DATA1_LMA + DATA1_LEN:07x}", "vma": f"0x{DATA1_VMA:08x}", "size": DATA1_LEN},
            {"name": "data_code", "lma": f"0x{DATA2_LMA:07x}", "lma_end": f"0x{DATA2_LMA + DATA2_CODE_LEN:07x}", "vma": f"0x{DATA2_EXEC:08x}", "size": DATA2_CODE_LEN},
            {"name": "data_code_footer", "lma": f"0x{DATA2_LMA + DATA2_CODE_LEN:07x}", "lma_end": f"0x{DATA2_LMA + DATA2_LEN:07x}", "vma": f"0x{DATA2_EXEC + DATA2_CODE_LEN:08x}", "size": DATA2_TAIL_LEN},
        ],
        "summary_by_kind_bytes": dict(sorted(kind_bytes.items())),
        "summary_by_owner_bytes": dict(sorted(owner_bytes.items())),
        "jump_table_count": len(all_jts),
        "embedded_rodata_count": len(EMBED_RODATA),
        "weak_undef_calls": weak_undef_calls,
        "regions": regions,
    }
    (census_dir / "app_regions.json").write_text(json.dumps(app_regions_doc, indent=2) + "\n")

    fn_by_section = Counter(f["section"] for f in functions_out)
    fn_by_owner = Counter(f["owner"] for f in functions_out)
    functions_doc = {
        "schema_version": 1,
        "stock_app_sha256": STOCK_APP_SHA256,
        "total_functions": len(functions_out),
        "counts_by_section": dict(sorted(fn_by_section.items())),
        "counts_by_owner": dict(sorted(fn_by_owner.items())),
        "named_non_sub_count": sum(1 for f in functions_out if not f["name"].startswith("sub_")),
        "functions": functions_out,
    }
    (census_dir / "functions.json").write_text(json.dumps(functions_doc, indent=2) + "\n")

    recon_doc = {
        "schema_version": 1,
        "legacy_units_total": len(units),
        "legacy_overlap_pairs_total": len(overlap_pairs),
        "summary_by_status": dict(sorted(rec_counts.items())),
        "legacy_overlap_pairs": overlap_pairs,
        "reconciliation": reconciled,
    }
    (census_dir / "units_reconciliation.json").write_text(json.dumps(recon_doc, indent=2) + "\n")

    ram_doc = {
        "schema_version": 1,
        "sram_total_bytes": 0x10000,
        "segments": ram_segments,
        "rom_runtime_symbols": [
            {"addr": f"0x{a:04x}", "name": nm}
            for a, nm in sorted(rom_ram_syms.items())
        ],
        "app_dereferenced_slots_count": len(ram_slots),
        "app_dereferenced_slots": ram_slots,
    }
    (census_dir / "ram_map.json").write_text(json.dumps(ram_doc, indent=2) + "\n")

    (census_dir / "mmio_map.json").write_text(json.dumps(mmio_out, indent=2) + "\n")

    # Generate linker/rom_symbols.ld with all 154 BD19 __stub_* vectors + rom_main_entry
    used_rom_set = {t for t in rom_refs if t >= 0x02100000}
    stubs = sorted((off, nm) for off, nm in rom_by_off.items() if nm.startswith("__stub_"))
    ld_lines = [
        "/* AC632N (BD19) silicon mask-ROM ABI bindings for ld -m elf32q32s.",
        " * Generated by tools/generate_phase0_census.py from BD19 rom.lst.",
        " * Mask ROM lives in silicon (0x02100000..0x02106FFC, low alias 0x00100000);",
        " * these symbols are bound externally and never linked into app.bin.",
        " */",
        "",
        "/* Mask-ROM cold/OTA reboot entry used by _ota_reboot_trampoline (0x1E001D0) */",
        "PROVIDE(rom_main_entry = 0x00106060);",
        "",
        f"/* Referenced runtime mask-ROM stubs ({len(used_rom_set)} / {len(stubs)} BD19 vectors) */",
    ]
    for off, nm in stubs:
        va = 0x02000000 + off
        if va in used_rom_set:
            short = nm.removeprefix("__stub_")
            refs_s = ", ".join(f"{k}={v}" for k, v in sorted(rom_refs[va].items()))
            ld_lines.append(f"PROVIDE({nm} = 0x{va:08x}); /* {short}: {refs_s} */")
            ld_lines.append(f"PROVIDE(rom_{short} = 0x{va:08x});")
    ld_lines += ["", f"/* Unreferenced BD19 mask-ROM vectors ({len(stubs) - len(used_rom_set)} available) */"]
    for off, nm in stubs:
        va = 0x02000000 + off
        if va not in used_rom_set:
            ld_lines.append(f"PROVIDE({nm} = 0x{va:08x});")
    (linker_dir / "rom_symbols.ld").write_text("\n".join(ld_lines) + "\n")

    print("Phase 0 census generated:")
    print(f"  app_regions.json : {app_regions_doc['accounted_bytes']}/{APP_SIZE} B ({len(regions)} regions, {len(all_jts)} jump tables, {len(EMBED_RODATA)} embedded rodata)")
    print(f"  functions.json   : {len(functions_out)} canonical functions ({dict(fn_by_section)})")
    print(f"  reconciliation   : {len(units)} legacy units, {len(overlap_pairs)} overlaps -> {dict(rec_counts)}")
    print(f"  ram_map.json     : {len(ram_segments)} segments, {len(rom_ram_syms)} ROM runtime syms, {len(ram_slots)} dereferenced app slots")
    print(f"  mmio_map.json    : {mmio_out['total_unique_addrs']} registers across {len(mmio_out['pages'])} pages")
    print(f"  rom_symbols.ld   : {len(used_rom_set)} referenced + {len(stubs) - len(used_rom_set)} available BD19 ROM stubs")


if __name__ == "__main__":
    main()
