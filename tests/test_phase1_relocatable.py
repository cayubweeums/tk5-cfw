"""Phase 1 tests: reproducible q32s link, stock SHA-256 identity, VA relocation, and hybrid C swap."""
from __future__ import annotations

import subprocess
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[1]
TOOLS = ROOT / "tools"
JL_FW = TOOLS / "jl-misctools" / "firmware"
for _p in (str(TOOLS), str(JL_FW)):
    if _p not in sys.path:
        sys.path.insert(0, _p)


@pytest.fixture(scope="module")
def q32s_bin() -> Path:
    from build_app_elf import resolve_q32s_bin

    return resolve_q32s_bin(None)


def test_relocatable_asm_stock_order_matches_stock_sha256(
    q32s_bin: Path, tmp_path: Path
) -> None:
    """Phase 1 Exit Gate 1: linking asm/reloc/*.S in stock order reproduces stock app.bin byte-for-byte."""
    from build_app_elf import STOCK_APP_SHA256, STOCK_APP_SIZE, build_app

    out_bin = tmp_path / "stock_app.bin"
    info = build_app(q32s_bin=q32s_bin, out_bin=out_bin)
    assert info["size"] == STOCK_APP_SIZE
    assert info["sha256"] == STOCK_APP_SHA256
    assert info["stock_match"] is True
    assert info["entry"] == "0x1e00120"
    assert info["text1_start"] == "0x1e0025c"
    assert info["rodata_start"] == "0x1e35dac"
    assert info["text2_start"] == "0x1e3a5f8"
    assert info["data_lma_start"] == "0x1e44b1c"
    assert info["data_code_lma_start"] == "0x1e45a7c"


def test_relocatable_asm_shifted_va_links_and_packs_valid_ufw(
    q32s_bin: Path, tip_ufw: Path, tmp_path: Path
) -> None:
    """Phase 1 Exit Gate 2 (host/CI): inserting a +16B shift moves every downstream section VA
    cleanly and seals into a CRC-valid CDN-shaped UFW with relocated cfg_tool.bin + trailing chain.
    """
    pytest.importorskip("crcmod")
    from build_app_elf import STOCK_APP_SIZE, build_app
    from dress_rehearsal_ufw import extract_flash, patch_flash, validate_appfs_dir_crcs
    from sfc_flash import SFC_BASE, SFC_KEY, decrypt_flash
    from ufw_cdn_shape import parse_ufw, seal_ufw

    out_bin = tmp_path / "shifted16_app.bin"
    info = build_app(q32s_bin=q32s_bin, out_bin=out_bin, pad_shift=16)
    assert info["size"] == STOCK_APP_SIZE + 16
    assert info["stock_match"] is False
    assert info["entry"] == "0x1e00120"
    assert info["text1_start"] == "0x1e0026c"
    assert info["rodata_start"] == "0x1e35dbc"
    assert info["text2_start"] == "0x1e3a608"
    assert info["data_lma_start"] == "0x1e44b2c"
    assert info["data_code_lma_start"] == "0x1e45a8c"

    parsed = parse_ufw(tip_ufw)
    flash = extract_flash(tip_ufw)
    dec = decrypt_flash(flash, baseaddr=SFC_BASE, key=SFC_KEY)
    flash_new = patch_flash(flash, dec, out_bin.read_bytes())
    sealed = seal_ufw(parsed, flash_new)

    ufw_out = tmp_path / "shifted16.ufw"
    ufw_out.write_bytes(sealed)
    reparsed = parse_ufw(ufw_out)
    type0 = next(e for e in reparsed["entries"] if e["type"] == 0)
    dec_new = decrypt_flash(type0["data"], baseaddr=SFC_BASE, key=SFC_KEY)
    meta = validate_appfs_dir_crcs(dec_new)
    assert meta["app"]["length"] == STOCK_APP_SIZE + 16


def test_hybrid_c_function_replacement_links_cleanly(
    q32s_bin: Path, tmp_path: Path
) -> None:
    """Compiling a C function with clang -target q32s replaces its asm/reloc symbol and relinks."""
    from build_app_elf import build_app

    c_file = tmp_path / "replace_fn.c"
    c_file.write_text(
        "#include <stdint.h>\n"
        "uint32_t fn_01e0025c(uint32_t x) { return x ^ 0x55AA55AAu; }\n",
        encoding="utf-8",
    )
    out_bin = tmp_path / "hybrid_app.bin"
    info = build_app(q32s_bin=q32s_bin, out_bin=out_bin, c_sources=[c_file])
    assert info["replaced_syms"] == ["fn_01e0025c"]
    assert info["size"] > 0
    assert info["entry"] == "0x1e00120"


def test_linker_script_rejects_flash_overflow(
    q32s_bin: Path, tmp_path: Path
) -> None:
    """Linker script ASSERT(__app_flash_size <= 293600) must reject images exceeding MAX_APP_SIZE."""
    from build_app_elf import build_app

    out_bin = tmp_path / "overflow_app.bin"
    with pytest.raises(subprocess.CalledProcessError):
        build_app(q32s_bin=q32s_bin, out_bin=out_bin, pad_shift=2048)
