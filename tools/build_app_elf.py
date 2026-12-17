#!/usr/bin/env python3
"""Build relocatable TK5 app.elf and flat app.bin using JieLi q32s clang + ld.

Supports:
  - Stock-order identity build (--require-stock-sha): proves symbolic asm/reloc/*.S
    reproduces stock 1.20 app.bin byte-for-byte (SHA-256 428bf51f...).
  - Shifted-VA relocation build (--pad-shift N): inserts N bytes of NOPs right after
    .text.startup so every downstream .text1/.rodata/.text2/.data LMA/.data_code LMA
    shifts by +N bytes, proving full link-time relocatability.
  - Hybrid C + asm builds (--c-src ...): compiles C translation units with
    `clang -target q32s`, auto-detects defined function symbols, suppresses matching
    assembly definitions via -DREPLACE_<sym>=1, and links everything into app.bin.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import struct
import subprocess
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
APP_BASE = 0x01E00120
STOCK_APP_SHA256 = "428bf51fa54bcf15f3beabe10f2111f17740ff6c47a4c82a318368d7565f7a56"
STOCK_APP_SIZE = 291632


def resolve_q32s_bin(explicit: Path | None) -> Path:
    if explicit is not None:
        return explicit
    env = os.environ.get("TK5_Q32S_BIN")
    if env:
        p = Path(env)
        if (p / "clang").is_file() and (p / "ld").is_file():
            return p
    default = Path.home() / ".cache" / "tk5-cfw" / "jieli-toolchain" / "prefix" / "q32s" / "bin"
    if (default / "clang").is_file() and (default / "ld").is_file():
        return default
    raise SystemExit("q32s toolchain not found; run tools/fetch_q32s_toolchain.py or pass --q32s-bin")


def extract_flat_app_bin(tc_bin: Path, elf_path: Path, out_bin: Path) -> bytes:
    """Extract contiguous flash load image from ELF32 PT_LOAD segments by LMA (p_paddr)."""
    _ = tc_bin
    elf = elf_path.read_bytes()
    if elf[:4] != b"\x7fELF" or elf[4] != 1 or elf[5] != 1:
        raise ValueError("expected 32-bit little-endian ELF")
    e_phoff = struct.unpack_from("<I", elf, 28)[0]
    e_phentsize, e_phnum = struct.unpack_from("<HH", elf, 42)
    segs: list[tuple[int, bytes]] = []
    max_end = 0
    for i in range(e_phnum):
        off = e_phoff + i * e_phentsize
        p_type, p_offset, _p_vaddr, p_paddr, p_filesz, _p_memsz, _p_flags, _p_align = (
            struct.unpack_from("<IIIIIIII", elf, off)
        )
        if p_type != 1 or p_filesz == 0:  # PT_LOAD with file data
            continue
        if p_paddr < APP_BASE:
            raise ValueError(f"PT_LOAD p_paddr {p_paddr:#x} below APP_BASE {APP_BASE:#x}")
        rel = p_paddr - APP_BASE
        segs.append((rel, elf[p_offset : p_offset + p_filesz]))
        max_end = max(max_end, rel + p_filesz)
    out = bytearray(max_end)
    for rel, data in segs:
        out[rel : rel + len(data)] = data
    blob = bytes(out)
    out_bin.write_bytes(blob)
    return blob


def defined_global_symbols(tc_bin: Path, obj_paths: list[Path]) -> set[str]:
    syms: set[str] = set()
    for obj in obj_paths:
        out = subprocess.check_output([str(tc_bin / "nm"), "-g", "--defined-only", str(obj)], text=True)
        for line in out.splitlines():
            parts = line.split()
            if len(parts) >= 3 and parts[1] in ("T", "D", "R", "B", "W"):
                syms.add(parts[2])
    return syms


def get_elf_symbols(tc_bin: Path, elf_path: Path) -> dict[str, int]:
    out = subprocess.check_output([str(tc_bin / "nm"), str(elf_path)], text=True)
    syms: dict[str, int] = {}
    for line in out.splitlines():
        m = re.match(r"^([0-9a-fA-F]+)\s+[A-Za-z]\s+(\S+)$", line.strip())
        if m:
            syms[m.group(2)] = int(m.group(1), 16)
    return syms


def discover_c_sources(src_root: Path = ROOT / "src") -> list[Path]:
    """Return active compiled C translation units under src/ (excluding legacy *_fw.c / NON_MATCHING drafts)."""
    out: list[Path] = []
    for sub in ("boot", "board", "ycbt", "ble", "ota", "sensors", "sleep", "power", "storage", "sdk"):
        d = src_root / sub
        if not d.is_dir():
            continue
        for p in sorted(d.glob("*.c")):
            if p.name.endswith("_fw.c"):
                continue
            head = p.read_text(encoding="utf-8", errors="ignore")[:128].lstrip()
            if head.startswith("/* NON_MATCHING"):
                continue
            out.append(p)
    return out


# Canonical 65 firmware C code translation units (100% of 1,932 functions plus
# the 9 host-tested pure-logic modules linked and called directly by firmware).
# Host-client/diagnostic utility TUs (getdevicelog.c, advt.c, history.c, i2c.c,
# led.c, algo_reg.c) remain host-test-only so unused strings never consume flash.
FIRMWARE_C_RELPATHS: tuple[str, ...] = (
    "src/ycbt/midsleep_userlog.c",
    "src/ycbt/crc16.c",
    "src/ycbt/frame.c",
    "src/ycbt/deviceinfo.c",
    "src/ycbt/settime.c",
    "src/power/fuel_lut.c",
    "src/power/delay.c",
    "src/storage/userlog_geom.c",
    "src/sensors/adc.c",
    "src/sensors/measure.c",
    "src/sensors/wear.c",
    "src/sensors/live.c",
    "src/sensors/hrmon.c",
    "src/sleep/sleep_form.c",
    "src/ota/rcsp_auth_core.c",
    "src/sdk/vfs.c",
    "src/sdk/device.c",
    "src/sdk/heap_cbuf.c",
    "src/sdk/lowpower.c",
    "src/ble/btctrler_task.c",
    "src/ble/bt_rf.c",
    "src/sdk/clock.c",
    "src/ota/update.c",
    "src/sdk/sys_timer.c",
    "src/sdk/os_ram_code.c",
    "src/sdk/ram_sfc_pmu.c",
    "src/ble/gatt_server.c",
    "src/ble/sm.c",
    "src/ble/btstack_pool_sm.c",
    "src/ble/btstack_task.c",
    "src/ble/btstack_ble_gap.c",
    "src/ble/btstack_hci.c",
    "src/ble/btstack_l2cap.c",
    "src/ble/btstack_rfcomm.c",
    "src/ble/hci_task.c",
    "src/ble/ble_bb_fifo.c",
    "src/ble/ble_bb_ctrl.c",
    "src/ble/ble_bb_isr.c",
    "src/ble/ll_pdu.c",
    "src/ble/ll_conn.c",
    "src/ble/ll_hci_task.c",
    "src/ble/ble_crypto.c",
    "src/ble/ble_glue.c",
    "src/board/board_adc_pwr.c",
    "src/board/board_sys.c",
    "src/board/board_hal_pmu.c",
    "src/storage/userlog_fs.c",
    "src/ota/rcsp_ota.c",
    "src/ycbt/ycbt_cmd_sys.c",
    "src/ycbt/ycbt_adv_meas.c",
    "src/ycbt/ycbt_rtc_sched.c",
    "src/ycbt/ycbt_misc_task.c",
    "src/ycbt/ycbt_history_tx.c",
    "src/ycbt/ycbt_rx_cmd.c",
    "src/sensors/imu_sc7a2x.c",
    "src/sensors/ppg_hal_drv.c",
    "src/sensors/algo_core.c",
    "src/sensors/hrm_algo_pre.c",
    "src/sensors/hrm_algo_core.c",
    "src/sensors/hrm_filter.c",
    "src/sensors/hrv_fft.c",
    "src/sensors/spo2_algo_core.c",
    "src/sensors/spo2_algo_mid.c",
    "src/sensors/spo2_algo_tail.c",
    "src/sleep/sleep_fsm.c",
)


def discover_firmware_c_sources(root: Path = ROOT) -> list[Path]:
    """Return the canonical 56 firmware C translation units (1,932/1,932 functions)."""
    return [root / rel for rel in FIRMWARE_C_RELPATHS]


DEFAULT_PROFILES_PATH = ROOT / "config" / "cfw_profiles.json"


def load_cfw_profile(name: str, path: Path = DEFAULT_PROFILES_PATH) -> dict:
    """Load a named CFW build profile from config/cfw_profiles.json."""
    doc = json.loads(path.read_text(encoding="utf-8"))
    profiles = doc.get("profiles") or {}
    if name not in profiles:
        avail = ", ".join(sorted(profiles))
        raise ValueError(f"Unknown CFW profile {name!r}; available: {avail}")
    return profiles[name]


def list_cfw_profiles(path: Path = DEFAULT_PROFILES_PATH) -> dict[str, dict]:
    doc = json.loads(path.read_text(encoding="utf-8"))
    return dict(doc.get("profiles") or {})


def discover_data_c_sources(src_root: Path = ROOT / "src") -> list[Path]:
    """Return C data/table translation units under src/data/ (used in --pure-c mode)."""
    d = src_root / "data"
    if not d.is_dir():
        return []
    return sorted(d.glob("*.c"))


def _obj_text_bytes(tc_bin: Path, obj_paths: list[Path]) -> int:
    """Sum .text* byte sizes across compiled C object files via nm/objdump -h."""
    total = 0
    for obj in obj_paths:
        out = subprocess.check_output([str(tc_bin / "objdump"), "-h", str(obj)], text=True)
        for line in out.splitlines():
            parts = line.split()
            # objdump -h columns: Idx Name Size VMA LMA File off Algn
            if len(parts) >= 3 and parts[0].isdigit() and parts[1].startswith(".text"):
                total += int(parts[2], 16)
    return total


def build_app(
    *,
    q32s_bin: Path,
    reloc_dir: Path = ROOT / "asm" / "reloc",
    out_bin: Path,
    out_elf: Path | None = None,
    pad_shift: int = 0,
    c_sources: list[Path] | None = None,
    c_flags: list[str] | None = None,
    include_dirs: list[Path] | None = None,
    defines: list[str] | None = None,
    pure_c: bool = False,
    crt0_asm: Path = ROOT / "src" / "boot" / "crt0.S",
    linker_script: Path = ROOT / "linker" / "ac632n_app.ld",
    rom_symbols: Path = ROOT / "linker" / "rom_symbols.ld",
) -> dict:
    if pure_c and c_sources is None:
        c_sources = discover_firmware_c_sources()
    else:
        c_sources = list(c_sources or [])
    if pure_c:
        asm_files = [crt0_asm]
        seen = {p.resolve() for p in c_sources}
        for p in discover_data_c_sources():
            if p.resolve() not in seen:
                c_sources.append(p)
                seen.add(p.resolve())
    else:
        manifest = json.loads((reloc_dir / "manifest.json").read_text(encoding="utf-8"))
        asm_files = [reloc_dir / f for f in manifest["files"]]
    include_dirs = list(include_dirs or [ROOT / "include"])
    defines = list(defines or [])

    with tempfile.TemporaryDirectory() as td:
        td_p = Path(td)
        c_objs: list[Path] = []
        if c_sources:
            base_cflags = [
                str(q32s_bin / "clang"),
                "-target",
                "q32s",
                "-Os",
                "-ffreestanding",
                "-fno-builtin",
                "-Wall",
                "-Wextra",
            ]
            for inc in include_dirs:
                base_cflags.extend(["-I", str(inc)])
            for d in defines:
                base_cflags.append(f"-D{d}")
            if c_flags:
                base_cflags.extend(c_flags)

            def compile_c(idx_src: tuple[int, Path]) -> Path:
                idx, src = idx_src
                obj = td_p / f"c_{idx:03d}_{src.stem}.o"
                subprocess.check_call(base_cflags + ["-c", str(src), "-o", str(obj)])
                return obj

            with ThreadPoolExecutor(max_workers=min(8, len(c_sources))) as ex:
                c_objs = list(ex.map(compile_c, enumerate(c_sources)))

        replaced_syms = defined_global_symbols(q32s_bin, c_objs) if c_objs else set()
        compiled_c_text_bytes = _obj_text_bytes(q32s_bin, c_objs) if c_objs else 0
        replace_defs = [f"-DREPLACE_{s}=1" for s in sorted(replaced_syms)]

        def compile_asm(idx_src: tuple[int, Path]) -> Path:
            idx, src = idx_src
            obj = td_p / f"asm_{idx:03d}_{src.stem}.o"
            asm_defs = list(replace_defs)
            for d in defines:
                asm_defs.append(f"-D{d}")
            cmd = [
                str(q32s_bin / "clang"),
                "-target",
                "q32s",
                "-integrated-as",
                "-x",
                "assembler-with-cpp",
                *asm_defs,
                "-c",
                str(src),
                "-o",
                str(obj),
            ]
            subprocess.check_call(cmd)
            return obj

        with ThreadPoolExecutor(max_workers=min(8, len(asm_files))) as ex:
            asm_objs = list(ex.map(compile_asm, enumerate(asm_files)))

        extra_objs: list[Path] = []
        if pad_shift > 0:
            if pad_shift % 4 != 0:
                raise ValueError("--pad-shift must be a multiple of 4 bytes")
            pad_s = td_p / "pad_shift.S"
            pad_o = td_p / "pad_shift.o"
            # q32s 2-byte NOP is 0x0000 (`nop`)
            pad_s.write_text(
                '.section .text.pad_shift, "ax", @progbits\n'
                f"    .fill {pad_shift // 2}, 2, 0x0000\n",
                encoding="utf-8",
            )
            subprocess.check_call(
                [str(q32s_bin / "clang"), "-target", "q32s", "-integrated-as", "-c", str(pad_s), "-o", str(pad_o)]
            )
            extra_objs.append(pad_o)

        elf = out_elf if out_elf is not None else (td_p / "app.elf")
        elf.parent.mkdir(parents=True, exist_ok=True)
        ld_cmd = [
            str(q32s_bin / "ld"),
            "-m",
            "elf32q32s",
            "-T",
            str(rom_symbols),
            "-T",
            str(linker_script),
            *[str(o) for o in asm_objs],
            *[str(o) for o in extra_objs],
            *[str(o) for o in c_objs],
            "-o",
            str(elf),
        ]
        subprocess.check_call(ld_cmd)

        out_bin.parent.mkdir(parents=True, exist_ok=True)
        blob = extract_flat_app_bin(q32s_bin, elf, out_bin)
        syms = get_elf_symbols(q32s_bin, elf)

    sha = hashlib.sha256(blob).hexdigest()
    return {
        "out_bin": str(out_bin),
        "size": len(blob),
        "sha256": sha,
        "stock_match": sha == STOCK_APP_SHA256 and len(blob) == STOCK_APP_SIZE,
        "pad_shift": pad_shift,
        "replaced_syms": sorted(replaced_syms),
        "compiled_c_files": len(c_sources),
        "compiled_c_text_bytes": compiled_c_text_bytes,
        "entry": hex(syms.get("_start", 0)),
        "text1_start": hex(syms.get("__text1_start", 0)),
        "rodata_start": hex(syms.get("__rodata_start", 0)),
        "text2_start": hex(syms.get("__text2_start", 0)),
        "data_lma_start": hex(syms.get("__data_lma_start", 0)),
        "data_code_lma_start": hex(syms.get("__data_code_lma_start", 0)),
        "app_flash_size": syms.get("__app_flash_size", 0),
    }


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--q32s-bin", type=Path, default=None)
    ap.add_argument("--reloc-dir", type=Path, default=ROOT / "asm" / "reloc")
    ap.add_argument("--out", type=Path, default=None, help="output flat app.bin path")
    ap.add_argument("--out-elf", type=Path, default=None, help="optional output ELF path")
    ap.add_argument("--pad-shift", type=int, default=0, help="insert N bytes after .text.startup")
    ap.add_argument("--c-src", type=Path, action="append", default=[])
    ap.add_argument(
        "--profile",
        default=None,
        help="named build profile from config/cfw_profiles.json (e.g. cfw-midsleep, stock-1.20)",
    )
    ap.add_argument(
        "--profiles-file",
        type=Path,
        default=DEFAULT_PROFILES_PATH,
        help="path to cfw_profiles.json",
    )
    ap.add_argument(
        "--list-profiles",
        action="store_true",
        help="list available CFW build profiles and exit",
    )
    ap.add_argument(
        "--with-c-tree",
        action="store_true",
        help="compile and link all active C modules discovered under src/",
    )
    ap.add_argument(
        "--pure-c",
        action="store_true",
        help="build entirely from src/ C sources + minimal src/boot/crt0.S (zero asm/reloc/*.S)",
    )
    ap.add_argument("--werror", action="store_true", help="pass -Werror to clang for C sources")
    ap.add_argument("-D", dest="defines", action="append", default=[])
    ap.add_argument("--require-stock-sha", action="store_true")
    args = ap.parse_args()

    if args.list_profiles:
        print(json.dumps(list_cfw_profiles(args.profiles_file), indent=2))
        return 0
    if args.out is None:
        ap.error("--out is required unless --list-profiles is set")

    defines = list(args.defines)
    c_flags = ["-std=c11"] + (["-Werror"] if args.werror else [])
    pure_c = args.pure_c
    if args.profile:
        prof = load_cfw_profile(args.profile, args.profiles_file)
        if prof.get("pure_c", True):
            pure_c = True
        for fl in prof.get("c_flags") or []:
            if fl not in c_flags:
                c_flags.append(fl)
        prof_defs = [f"{k}={v}" for k, v in (prof.get("defines") or {}).items()]
        # Explicit CLI -D overrides profile defaults.
        defines = prof_defs + defines

    tc_bin = resolve_q32s_bin(args.q32s_bin)
    c_sources = list(args.c_src)
    if pure_c or args.with_c_tree:
        seen = {p.resolve() for p in c_sources}
        for p in discover_firmware_c_sources():
            if p.resolve() not in seen:
                c_sources.append(p)
                seen.add(p.resolve())
    info = build_app(
        q32s_bin=tc_bin,
        reloc_dir=args.reloc_dir,
        out_bin=args.out,
        out_elf=args.out_elf,
        pad_shift=args.pad_shift,
        c_sources=c_sources,
        c_flags=c_flags,
        defines=defines,
        pure_c=pure_c,
    )
    print(json.dumps(info, indent=2))
    if args.require_stock_sha and not info["stock_match"]:
        print("FAIL: built app.bin does not match stock SHA-256")
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
