"""Dynamic-size app.bin UFW packing & toolchain fetch verification tests."""
from __future__ import annotations

import os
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


def _load_template(tip_ufw: Path) -> tuple[dict, bytes, bytes, dict]:
    from dress_rehearsal_ufw import extract_flash, validate_appfs_dir_crcs
    from sfc_flash import SFC_BASE, SFC_KEY, decrypt_flash
    from ufw_cdn_shape import parse_ufw

    parsed = parse_ufw(tip_ufw)
    flash = extract_flash(tip_ufw)
    dec = decrypt_flash(flash, baseaddr=SFC_BASE, key=SFC_KEY)
    meta = validate_appfs_dir_crcs(dec)
    return parsed, flash, dec, meta


def test_sfc_crypt_matches_xor_keystream(tip_ufw: Path) -> None:
    """sfc_crypt must be byte-identical to XOR keystream on decrypted flash."""
    pytest.importorskip("crcmod")
    from sfc_flash import SFC_BASE, SFC_KEY, sfc_crypt

    _, flash, dec, _ = _load_template(tip_ufw)
    re_enc = sfc_crypt(dec, baseaddr=SFC_BASE, key=SFC_KEY)
    assert re_enc == flash

    keystream = bytes(a ^ b for a, b in zip(flash, dec))
    assert bytes(d ^ k for d, k in zip(dec, keystream)) == re_enc


def test_exact_stock_size_is_byte_identical_to_template(stock_size_ufw: Path) -> None:
    """Exact stock-size app.bin (291,632 B) must reseal byte-identically to template."""
    pytest.importorskip("crcmod")
    from dress_rehearsal_ufw import APP_OFF, APP_SIZE, patch_flash, validate_appfs_dir_crcs
    from sfc_flash import SFC_BASE, SFC_KEY, decrypt_flash
    from ufw_cdn_shape import seal_ufw

    parsed, flash, dec, _ = _load_template(stock_size_ufw)
    app = dec[APP_OFF : APP_OFF + APP_SIZE]
    assert len(app) == APP_SIZE

    flash_new = patch_flash(flash, dec, app)
    assert flash_new == flash

    sealed = seal_ufw(parsed, flash_new)
    assert sealed == parsed["raw"]

    dec_new = decrypt_flash(flash_new, baseaddr=SFC_BASE, key=SFC_KEY)
    info = validate_appfs_dir_crcs(dec_new)
    assert info["app"]["length"] == APP_SIZE


@pytest.mark.parametrize(
    "delta",
    [
        -64,
        -512,
        +5,     # unaligned length -> exercises 16B cfg_tool alignment + 0xFF pad
        +16,
        +1024,
        "max",  # exact MAX_APP_SIZE (+1968 B over stock)
    ],
)
def test_dynamic_app_resize_round_trip(
    tip_ufw: Path, tmp_path: Path, delta: int | str
) -> None:
    """Shrinking and growing app.bin must relocate cfg_tool.bin + trailing SDFILE chain
    (EXT_RESERVED, p11_code.bin), update all directory CRCs, and reseal a valid UFW.
    """
    pytest.importorskip("crcmod")
    from dress_rehearsal_ufw import (
        APPFS_DIR_OFF,
        APP_OFF,
        APP_SIZE,
        CFG_ALIGN,
        FLASH_SIZE,
        FLASH_TAIL_OFF,
        MAX_APP_SIZE,
        patch_flash,
        validate_appfs_dir_crcs,
    )
    from jltech.crc import jl_crc16
    from sfc_flash import SFC_BASE, SFC_KEY, decrypt_flash
    from ufw_cdn_shape import parse_ufw, seal_ufw

    parsed, flash, dec, orig_meta = _load_template(tip_ufw)
    orig_app = dec[APP_OFF : APP_OFF + APP_SIZE]
    orig_cfg = dec[
        orig_meta["cfg_tool"]["offset"] : orig_meta["cfg_tool"]["offset"]
        + orig_meta["cfg_tool"]["length"]
    ]
    orig_trailing_start = orig_meta["app_area_head"]["end"]
    orig_trailing_end = (
        orig_meta["trailing"][-1]["offset"] + orig_meta["trailing"][-1]["length"]
    )
    orig_trailing_bytes = dec[orig_trailing_start:orig_trailing_end]

    if delta == "max":
        target_size = MAX_APP_SIZE
    else:
        target_size = APP_SIZE + delta

    if target_size < APP_SIZE:
        app_new = orig_app[:target_size]
    else:
        extra = target_size - APP_SIZE
        # Non-trivial pattern so CRC changes are genuinely exercised.
        pad_pattern = bytes((i * 37 + 13) & 0xFF for i in range(extra))
        app_new = orig_app + pad_pattern
    assert len(app_new) == target_size

    flash_new = patch_flash(flash, dec, app_new)
    assert len(flash_new) == FLASH_SIZE
    assert flash_new[:APPFS_DIR_OFF] == flash[:APPFS_DIR_OFF]
    assert flash_new[FLASH_TAIL_OFF:] == flash[FLASH_TAIL_OFF:]

    # Seal into UFW, write to disk, and re-parse to validate UFW header + list + entry CRCs.
    sealed = seal_ufw(parsed, flash_new)
    out_ufw = tmp_path / f"dynamic_{target_size}.ufw"
    out_ufw.write_bytes(sealed)
    reparsed = parse_ufw(out_ufw)
    type0 = next(e for e in reparsed["entries"] if e["type"] == 0)
    assert type0["size"] == FLASH_SIZE
    assert type0["data"] == flash_new
    assert type0["crc"] == jl_crc16(flash_new)

    # Decrypt round-trip and independently validate all app-FS + trailing SDFILE CRCs.
    dec_new = decrypt_flash(type0["data"], baseaddr=SFC_BASE, key=SFC_KEY)
    meta = validate_appfs_dir_crcs(dec_new)

    # app.bin exact bytes & directory metadata
    assert meta["app"]["offset"] == APP_OFF
    assert meta["app"]["length"] == target_size
    assert dec_new[APP_OFF : APP_OFF + target_size] == app_new

    # cfg_tool.bin aligned to 16B and byte-preserved at relocated offset
    app_end = APP_OFF + target_size
    expected_cfg_off = (app_end + CFG_ALIGN - 1) & ~(CFG_ALIGN - 1)
    assert expected_cfg_off % CFG_ALIGN == 0
    assert meta["cfg_tool"]["offset"] == expected_cfg_off
    assert meta["cfg_tool"]["rel_addr"] == expected_cfg_off - APPFS_DIR_OFF
    assert meta["cfg_tool"]["length"] == len(orig_cfg)
    assert dec_new[expected_cfg_off : expected_cfg_off + len(orig_cfg)] == orig_cfg
    assert dec_new[app_end:expected_cfg_off] == b"\xff" * (expected_cfg_off - app_end)

    # app_area_head length matches cfg_rel + cfg_len
    expected_head_len = meta["cfg_tool"]["rel_addr"] + len(orig_cfg)
    assert meta["app_area_head"]["length"] == expected_head_len
    assert meta["app_area_head"]["end"] == expected_cfg_off + len(orig_cfg)

    # Trailing SDFILE chain (EXT_RESERVED + p11_code.bin) preserved & valid at relocated offset
    assert [t["name"] for t in meta["trailing"]] == [
        t["name"] for t in orig_meta["trailing"]
    ]
    new_chain_start = meta["app_area_head"]["end"]
    new_chain_end = meta["trailing"][-1]["offset"] + meta["trailing"][-1]["length"]
    assert new_chain_start == meta["trailing"][0]["offset"]
    assert dec_new[new_chain_start:new_chain_end] == orig_trailing_bytes
    assert new_chain_end <= FLASH_TAIL_OFF

    # Unused tail in raw flash is erased 0xFF (matching stock flash.bin)
    assert flash_new[new_chain_end:FLASH_TAIL_OFF] == b"\xff" * (
        FLASH_TAIL_OFF - new_chain_end
    )


@pytest.mark.parametrize(
    "overflow_size",
    [
        "max_plus_1",
        "plus_4096",   # exceeds 0x4AFF8 once EXT_RESERVED (256B) + p11_code.bin (4128B) are preserved
        "plus_8192",
    ],
)
def test_dynamic_app_overflow_raises(tip_ufw: Path, overflow_size: str) -> None:
    """Overflowing the flash partition (or colliding with cfg_tool/EXT_RESERVED/p11_code/trailer)
    must fail loudly with ValueError.
    """
    pytest.importorskip("crcmod")
    from dress_rehearsal_ufw import APP_OFF, APP_SIZE, MAX_APP_SIZE, patch_flash

    _, flash, dec, _ = _load_template(tip_ufw)
    orig_app = dec[APP_OFF : APP_OFF + APP_SIZE]

    if overflow_size == "max_plus_1":
        size = MAX_APP_SIZE + 1
    elif overflow_size == "plus_4096":
        size = APP_SIZE + 4096
    else:
        size = APP_SIZE + 8192

    oversized = orig_app + b"\x00" * (size - APP_SIZE)
    with pytest.raises((ValueError, SystemExit)):
        patch_flash(flash, dec, oversized)


def test_validate_appfs_dir_crcs_detects_corruption(tip_ufw: Path) -> None:
    """validate_appfs_dir_crcs must reject single-bit corruption in dir[0], dir[1], dir[2], or app."""
    pytest.importorskip("crcmod")
    from dress_rehearsal_ufw import (
        APPFS_DIR_OFF,
        APP_DIR_OFF,
        APP_OFF,
        CFG_DIR_OFF,
        validate_appfs_dir_crcs,
    )

    _, _, dec, _ = _load_template(tip_ufw)
    for off in (APPFS_DIR_OFF + 4, APP_DIR_OFF + 4, CFG_DIR_OFF + 4, APP_OFF + 128):
        corrupted = bytearray(dec)
        corrupted[off] ^= 0x01
        with pytest.raises(ValueError):
            validate_appfs_dir_crcs(corrupted)


def test_fetch_q32s_toolchain_resolves_cached_bin() -> None:
    """tools/fetch_q32s_toolchain.py --offline --print-bin resolves the cached q32s/bin."""
    from fetch_q32s_toolchain import REQUIRED_TOOLS, TOOLCHAIN_SHA256

    assert len(TOOLCHAIN_SHA256) == 64
    proc = subprocess.run(
        [sys.executable, str(TOOLS / "fetch_q32s_toolchain.py"), "--offline", "--print-bin"],
        capture_output=True,
        text=True,
        check=True,
        env={k: v for k, v in os.environ.items() if k != "TK5_Q32S_BIN"},
    )
    bin_dir = Path(proc.stdout.strip())
    assert bin_dir.is_dir()
    for tool in REQUIRED_TOOLS:
        assert (bin_dir / tool).is_file()
