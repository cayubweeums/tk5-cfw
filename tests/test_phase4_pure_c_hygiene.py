"""Phase 4 exit-gate verification: 100% pure-C build + repo hygiene invariants."""
from __future__ import annotations

import re
import subprocess
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[1]
TOOLS = ROOT / "tools"
if str(TOOLS) not in sys.path:
    sys.path.insert(0, str(TOOLS))

from build_app_elf import (  # noqa: E402
    APP_BASE,
    STOCK_APP_SIZE,
    build_app,
    discover_data_c_sources,
    discover_firmware_c_sources,
    get_elf_symbols,
    resolve_q32s_bin,
)

MAX_APP_SIZE = 293600


def _q32s_bin() -> Path:
    try:
        return resolve_q32s_bin(None)
    except SystemExit as exc:
        pytest.skip(str(exc))
    raise AssertionError("unreachable")


def test_phase4_pure_c_cfw_and_stock120_builds(tmp_path: Path) -> None:
    """Both CFW (1.23) and Stock-1.20 parity configs build 100% from C + minimal crt0.S."""
    tc = _q32s_bin()
    fw_c = discover_firmware_c_sources()
    data_c = discover_data_c_sources()
    assert len(fw_c) == 56
    assert len(data_c) == 5

    cfw_bin = tmp_path / "cfw.bin"
    cfw_elf = tmp_path / "cfw.elf"
    cfw = build_app(
        q32s_bin=tc,
        out_bin=cfw_bin,
        out_elf=cfw_elf,
        c_sources=fw_c,
        c_flags=["-std=c11", "-Werror"],
        defines=[
            "CONFIG_TK5_MIDSLEEP_USERLOG=1",
            "CONFIG_TK5_FW_MINOR=23",
            "CONFIG_TK5_FW_MAJOR=1",
        ],
        pure_c=True,
    )
    assert cfw["compiled_c_files"] == len(fw_c) + len(data_c)
    assert cfw["size"] <= MAX_APP_SIZE
    assert cfw["size"] < STOCK_APP_SIZE
    assert cfw["entry"] == hex(APP_BASE)

    # Zero undefined symbols
    undef = subprocess.check_output([str(tc / "nm"), "-u", str(cfw_elf)], text=True).strip()
    assert undef == "", f"Undefined symbols in pure-C CFW ELF:\n{undef}"

    # ROM-pinned RAM invariants + D2AC data_code footer intact
    syms = get_elf_symbols(tc, cfw_elf)
    assert syms["__data_vma_start"] == 0x00000840
    assert syms["__data_vma_end"] == 0x000017A0
    assert syms["__bss1_start"] == 0x00001FC0
    assert syms["__bss1_end"] == 0x00005640
    assert syms["__data_code_vma_start"] == 0x02005640
    assert syms["__bss2_start"] == 0x00007020
    assert syms["__bss2_end"] == 0x0000BB00
    assert "__data_code_footer" in syms
    assert b"D2AC" in cfw_bin.read_bytes()[-64:]

    # Stock-1.20 parity build
    stock_bin = tmp_path / "stock120.bin"
    stock_elf = tmp_path / "stock120.elf"
    stock = build_app(
        q32s_bin=tc,
        out_bin=stock_bin,
        out_elf=stock_elf,
        c_sources=fw_c,
        c_flags=["-std=c11", "-Werror"],
        defines=[
            "CONFIG_TK5_MIDSLEEP_USERLOG=0",
            "CONFIG_TK5_FW_MINOR=20",
            "CONFIG_TK5_FW_MAJOR=1",
        ],
        pure_c=True,
    )
    assert stock["compiled_c_files"] == len(fw_c) + len(data_c)
    assert stock["size"] <= MAX_APP_SIZE
    assert stock["sha256"] != cfw["sha256"]
    undef_s = subprocess.check_output([str(tc / "nm"), "-u", str(stock_elf)], text=True).strip()
    assert undef_s == ""


def test_phase4_pure_c_shifted_va_relocation(tmp_path: Path) -> None:
    """Pure-C build relocates cleanly under --pad-shift 16 while pinning RAM addresses."""
    tc = _q32s_bin()
    fw_c = discover_firmware_c_sources()
    base = build_app(
        q32s_bin=tc,
        out_bin=tmp_path / "base.bin",
        out_elf=tmp_path / "base.elf",
        c_sources=fw_c,
        c_flags=["-std=c11", "-Werror"],
        defines=["CONFIG_TK5_MIDSLEEP_USERLOG=1", "CONFIG_TK5_FW_MINOR=23"],
        pure_c=True,
    )
    shifted = build_app(
        q32s_bin=tc,
        out_bin=tmp_path / "shift16.bin",
        out_elf=tmp_path / "shift16.elf",
        pad_shift=16,
        c_sources=fw_c,
        c_flags=["-std=c11", "-Werror"],
        defines=["CONFIG_TK5_MIDSLEEP_USERLOG=1", "CONFIG_TK5_FW_MINOR=23"],
        pure_c=True,
    )
    assert int(shifted["text1_start"], 16) == int(base["text1_start"], 16) + 16
    assert int(shifted["rodata_start"], 16) == int(base["rodata_start"], 16) + 16
    assert int(shifted["data_lma_start"], 16) == int(base["data_lma_start"], 16) + 16
    assert shifted["size"] == base["size"] + 16

    s_syms = get_elf_symbols(tc, tmp_path / "shift16.elf")
    assert s_syms["__data_vma_start"] == 0x00000840
    assert s_syms["__bss1_start"] == 0x00001FC0
    assert s_syms["__bss2_start"] == 0x00007020
    assert s_syms["__data_code_vma_start"] == 0x02005640


def test_phase4_repo_hygiene_zero_legacy_scaffolding() -> None:
    """Enforce Phase 4 hygiene: 0 .byte C wrappers, 0 FUN_01e in src/include, 0 Gate A scaffolding."""
    # 1. No legacy Gate A scaffolding
    assert not list((ROOT / "asm").glob("*.s")), "legacy asm/*.s wrappers still present"
    assert not (ROOT / "tools" / "stitch_from_asm.py").exists()
    assert not (ROOT / "src" / "stubs").exists()
    assert not (ROOT / "src" / "link").exists()
    assert not list((ROOT / "src").rglob("*_fw.c"))
    assert not list((ROOT / "q32s-out").rglob("*.c"))

    # 2. Zero .byte assembly directives in any C file under src/
    byte_dir_re = re.compile(r'["\s]\.byte\s+0x')
    for cfile in (ROOT / "src").rglob("*.c"):
        text = cfile.read_text(encoding="utf-8")
        assert not byte_dir_re.search(text), f"Raw .byte directive found in {cfile}"

    # 3. Zero FUN_01eXXXXX symbols/mentions anywhere in src/ or include/
    fun_re = re.compile(r"\bFUN_01e[0-9a-fA-F]{5}\b")
    for base_dir in (ROOT / "src", ROOT / "include"):
        for path in base_dir.rglob("*"):
            if path.is_file() and path.suffix in (".c", ".h", ".S", ".md"):
                text = path.read_text(encoding="utf-8")
                m = fun_re.search(text)
                assert m is None, f"Legacy {m.group(0)} found in {path}"
