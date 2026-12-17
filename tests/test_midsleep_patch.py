"""Anti-brick and anti-regression checks for the mid-sleep USERLOG patch."""
from __future__ import annotations

import hashlib
import json
import struct
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[1]
TOOLS = ROOT / "tools"
JL_FW = TOOLS / "jl-misctools" / "firmware"
for p in (str(TOOLS), str(JL_FW)):
    if p not in sys.path:
        sys.path.insert(0, p)

from patch_intent_midsleep import (  # noqa: E402
    BASE,
    BUMP_MINOR,
    CAVE_LEN,
    FMT_BYTES,
    FMT_VA,
    HOOK_CALL_VA,
    INTENT_APP_SHA256,
    STOCK_APP_SHA256,
    VA_MINOR,
    WRAP_TEXT,
    WRAP_VA,
    clear_intent_caves,
)

POISON_LO = 0x1E22A78
POISON_HI = 0x1E23B2E
DEAD_GS_SLEEP_CHECK_VA = 0x1E049A4
DEAD_GS_SLEEP_CHECK_STOCK = bytes.fromhex("bff3fcfb")


def test_hook_site_is_active_and_outside_poison() -> None:
    """Hook must target FUN_01e1179c+0x1C, never poison band or dead 0x1E049A4."""
    assert HOOK_CALL_VA == 0x1E117B8
    assert HOOK_CALL_VA != DEAD_GS_SLEEP_CHECK_VA
    assert not (POISON_LO <= HOOK_CALL_VA <= POISON_HI)
    assert not (POISON_LO <= WRAP_VA <= POISON_HI)
    assert len(WRAP_TEXT) <= CAVE_LEN


def test_wrapper_has_zero_ram_writes_to_0x4380() -> None:
    """Regression guard: 0x4380 is a live 32-pointer table (FUN_01e09842)."""
    # Old buggy wrapper used r8+2020 (0x07e4 -> 0x4380) byte load/store opcodes.
    assert bytes.fromhex("e487") not in WRAP_TEXT
    assert bytes.fromhex("8043") not in WRAP_TEXT


def test_rebuilt_ufw_decrypts_to_exact_intent_patch(tip_ufw_legacy_cave: Path) -> None:
    """Decrypt cave-intent UFW and verify every changed byte vs stock 1.20."""
    pytest.importorskip("crcmod")
    from dress_rehearsal_ufw import extract_flash
    from sfc_flash import SFC_BASE, SFC_KEY, decrypt_flash, extract_app
    from stitch_from_asm import stitch

    tip_ufw = tip_ufw_legacy_cave
    flash = extract_flash(tip_ufw)
    decrypted = decrypt_flash(flash, baseaddr=SFC_BASE, key=SFC_KEY)
    app = extract_app(decrypted)
    assert hashlib.sha256(app).hexdigest() == INTENT_APP_SHA256

    # Re-stitch stock from asm/ and prove exact stock baseline + minimal delta.
    units = json.loads((ROOT / "q32s-out/matching/units.json").read_text(encoding="utf-8"))
    stitched, rep = stitch(app, units, ROOT / "asm")
    assert rep["missing_n"] == 0 and rep["size_mism_n"] == 0
    stock = bytearray(stitched)
    clear_intent_caves(stock)
    assert hashlib.sha256(stock).hexdigest() == STOCK_APP_SHA256

    # Dead 0x1E049A4 branch must remain untouched stock.
    old_off = DEAD_GS_SLEEP_CHECK_VA - BASE
    assert app[old_off : old_off + 4] == DEAD_GS_SLEEP_CHECK_STOCK

    # Active hook at 0x1E117B8 must decode forward long-call to WRAP_VA.
    h_off = HOOK_CALL_VA - BASE
    op0, op1, lo, hi = app[h_off : h_off + 4]
    assert op0 in (0x80, 0x81) and op1 == 0xF3
    half = ((op0 & 1) << 16) | (lo | (hi << 8))
    assert HOOK_CALL_VA + 4 + half * 2 == WRAP_VA

    # deviceInfo minor must encode 1.23 (0x7171).
    m_off = VA_MINOR - BASE
    assert app[m_off : m_off + 2] == BUMP_MINOR

    # Format string literal intact.
    f_off = FMT_VA - BASE
    assert app[f_off : f_off + len(FMT_BYTES)] == FMT_BYTES

    # Zero changed bytes outside the 4 intentional regions (and zero in poison).
    allowed = (
        set(range(VA_MINOR - BASE, VA_MINOR - BASE + 2))
        | set(range(HOOK_CALL_VA - BASE, HOOK_CALL_VA - BASE + 4))
        | set(range(WRAP_VA - BASE, WRAP_VA - BASE + len(WRAP_TEXT)))
        | set(range(FMT_VA - BASE, FMT_VA - BASE + len(FMT_BYTES)))
    )
    diffs = {i for i in range(len(stock)) if stock[i] != app[i]}
    assert diffs <= allowed
    for i in diffs:
        va = BASE + i
        assert not (POISON_LO <= va <= POISON_HI), f"poison VA touched: {va:#x}"


def test_rebuilt_ufw_appfs_dir_crcs_and_e5_sample_window(tip_ufw_legacy_cave: Path) -> None:
    """Anti-brick / anti-status-9: 0x2020 + 0x2000 app-FS CRCs must match app.bin."""
    tip_ufw = tip_ufw_legacy_cave
    pytest.importorskip("crcmod")
    from dress_rehearsal_ufw import (
        APPFS_DIR_OFF,
        APP_DIR_OFF,
        APP_OFF,
        APP_SIZE,
        extract_flash,
        refresh_appfs_crcs,
    )
    from jltech.crc import jl_crc16
    from sfc_flash import SFC_BASE, SFC_KEY, decrypt_flash
    from ufw_cdn_shape import parse_ufw

    parsed = parse_ufw(tip_ufw)
    type0 = next(e for e in parsed["entries"] if e["type"] == 0)
    assert type0["offset"] + APPFS_DIR_OFF == 9216

    flash = extract_flash(tip_ufw)
    dec = decrypt_flash(flash, baseaddr=SFC_BASE, key=SFC_KEY)
    app = dec[APP_OFF : APP_OFF + APP_SIZE]

    # app.bin directory entry at 0x2020 must match current app.bin CRC (not stale 1.20/1.22).
    app_hcrc, app_dcrc, app_addr, app_len = struct.unpack_from("<HHII", dec, APP_DIR_OFF)
    assert APPFS_DIR_OFF + app_addr == APP_OFF
    assert app_len == APP_SIZE
    assert app_dcrc == jl_crc16(app)
    assert app_hcrc == jl_crc16(dec[APP_DIR_OFF + 2 : APP_DIR_OFF + 32])
    assert app_dcrc not in (0x619E, 0x47EC)

    # app_area_head at 0x2000 (UFW@9216) must match current app-FS CRC.
    head_hcrc, head_dcrc, _, head_len = struct.unpack_from("<HHII", dec, APPFS_DIR_OFF)
    assert head_dcrc == jl_crc16(dec[APP_DIR_OFF : APPFS_DIR_OFF + head_len])
    assert head_hcrc == jl_crc16(dec[APPFS_DIR_OFF + 2 : APPFS_DIR_OFF + 32])
    assert head_dcrc not in (0xD6AE, 0xB7D3)

    # Encrypted UFW@9216 header bytes must differ from both stock 1.20 and CFW 1.22.
    raw = tip_ufw.read_bytes()
    assert raw[9216:9220] not in (bytes.fromhex("c15ec22f"), bytes.fromhex("6f2fbf4e"))

    # refresh_appfs_crcs must be idempotent on an already-valid flash image.
    again = bytearray(dec)
    refresh_appfs_crcs(again)
    assert bytes(again) == dec
