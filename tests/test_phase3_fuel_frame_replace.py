"""Phase 3: stock-ABI REPLACE for fuel LUT (fn_01e0774a) and frame TX (fn_01e0f07c)."""
from __future__ import annotations

import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[1]
TOOLS = ROOT / "tools"
JL_FW = TOOLS / "jl-misctools" / "firmware"
for _p in (str(TOOLS), str(JL_FW)):
    if _p not in sys.path:
        sys.path.insert(0, _p)

FUEL_C = ROOT / "src" / "power" / "fuel_lut.c"
ADC_C = ROOT / "src" / "sensors" / "adc.c"
FRAME_C = ROOT / "src" / "ycbt" / "frame.c"
CRC16_C = ROOT / "src" / "ycbt" / "crc16.c"


@pytest.fixture(scope="module")
def q32s_bin() -> Path:
    from build_app_elf import resolve_q32s_bin

    return resolve_q32s_bin(None)


def test_fuel_pct_stock_abi_replace_links_and_packs_ufw(
    q32s_bin: Path, tip_ufw: Path, tmp_path: Path
) -> None:
    pytest.importorskip("crcmod")
    from build_app_elf import build_app
    from dress_rehearsal_ufw import MAX_APP_SIZE, extract_flash, patch_flash, validate_appfs_dir_crcs
    from sfc_flash import SFC_BASE, SFC_KEY, decrypt_flash
    from ufw_cdn_shape import parse_ufw, seal_ufw

    assert FUEL_C.is_file(), f"missing {FUEL_C}"

    out_bin = tmp_path / "phase3_fuel_app.bin"
    info = build_app(
        q32s_bin=q32s_bin,
        out_bin=out_bin,
        c_sources=[FUEL_C, ADC_C],
        c_flags=["-std=c11", "-Werror"],
    )

    replaced = set(info["replaced_syms"])
    assert "fn_01e0774a" in replaced, f"missing fn_01e0774a in {info['replaced_syms']}"
    assert "fn_01e075ea" in replaced, f"missing fn_01e075ea in {info['replaced_syms']}"
    assert "fn_01e0779a" in replaced, f"missing fn_01e0779a in {info['replaced_syms']}"
    assert "fn_01e09590" in replaced, f"missing fn_01e09590 in {info['replaced_syms']}"
    assert "tk5_charge_flag" in replaced, f"missing tk5_charge_flag in {info['replaced_syms']}"
    assert "fn_01e00abc" in replaced, f"missing fn_01e00abc in {info['replaced_syms']}"
    assert "tk5_pwr_word_mirror_00abc" in replaced, (
        f"missing tk5_pwr_word_mirror_00abc in {info['replaced_syms']}"
    )
    assert "fn_01e0f01c" in replaced, f"missing fn_01e0f01c in {info['replaced_syms']}"
    assert "fn_01e0f068" in replaced, f"missing fn_01e0f068 in {info['replaced_syms']}"
    assert "fn_01e44612" in replaced, f"missing fn_01e44612 in {info['replaced_syms']}"
    assert "tk5_fuel_u8_quot_loop_4612" in replaced, (
        f"missing tk5_fuel_u8_quot_loop_4612 in {info['replaced_syms']}"
    )
    assert "fn_01e41a9a" in replaced, f"missing fn_01e41a9a in {info['replaced_syms']}"
    assert "fn_01e42710" in replaced, f"missing fn_01e42710 in {info['replaced_syms']}"
    assert "fn_01e2cd1e" in replaced, f"missing fn_01e2cd1e in {info['replaced_syms']}"
    assert "tk5_delay_slot_store_cd1e" in replaced, (
        f"missing tk5_delay_slot_store_cd1e in {info['replaced_syms']}"
    )
    assert "fn_01e31ba0" in replaced, f"missing fn_01e31ba0 in {info['replaced_syms']}"
    assert "fn_01e1584c" in replaced, f"missing fn_01e1584c in {info['replaced_syms']}"
    assert "fn_01e2d414" in replaced, f"missing fn_01e2d414 in {info['replaced_syms']}"
    assert "tk5_obj_half_probe_arm" in replaced, (
        f"missing tk5_obj_half_probe_arm in {info['replaced_syms']}"
    )
    assert "fn_01e069b4" in replaced, f"missing fn_01e069b4 in {info['replaced_syms']}"
    assert "fn_01e0f898" in replaced, f"missing fn_01e0f898 in {info['replaced_syms']}"
    assert "tk5_live_store_u32" in replaced, (
        f"missing tk5_live_store_u32 in {info['replaced_syms']}"
    )
    assert "fn_01e0f8a8" in replaced, f"missing fn_01e0f8a8 in {info['replaced_syms']}"
    assert "tk5_live_store_u16" in replaced, (
        f"missing tk5_live_store_u16 in {info['replaced_syms']}"
    )
    assert "fn_01e05d82" in replaced, f"missing fn_01e05d82 in {info['replaced_syms']}"
    assert "tk5_led_ready_05d82" in replaced, (
        f"missing tk5_led_ready_05d82 in {info['replaced_syms']}"
    )
    assert "fn_01e09c84" in replaced, f"missing fn_01e09c84 in {info['replaced_syms']}"
    assert "tk5_settime_slot_bump" in replaced, (
        f"missing tk5_settime_slot_bump in {info['replaced_syms']}"
    )
    assert "fn_01e04d88" in replaced, f"missing fn_01e04d88 in {info['replaced_syms']}"
    assert "tk5_led_clear_bytes_04d88" in replaced, (
        f"missing tk5_led_clear_bytes_04d88 in {info['replaced_syms']}"
    )
    assert "fn_01e0cbfa" in replaced, f"missing fn_01e0cbfa in {info['replaced_syms']}"
    assert "fn_01e03782" in replaced, f"missing fn_01e03782 in {info['replaced_syms']}"
    assert "tk5_delay_mode_probe_5a02" in replaced, (
        f"missing tk5_delay_mode_probe_5a02 in {info['replaced_syms']}"
    )
    assert "fn_01e0387a" in replaced, f"missing fn_01e0387a in {info['replaced_syms']}"
    assert "tk5_adv_call_0387a" in replaced, (
        f"missing tk5_adv_call_0387a in {info['replaced_syms']}"
    )
    assert "fn_01e158ce" in replaced, f"missing fn_01e158ce in {info['replaced_syms']}"
    assert "tk5_led_slot7020_arm_158ce" in replaced, (
        f"missing tk5_led_slot7020_arm_158ce in {info['replaced_syms']}"
    )
    assert "fn_01e0684c" in replaced, f"missing fn_01e0684c in {info['replaced_syms']}"
    assert "tk5_meas_call_0684c" in replaced, (
        f"missing tk5_meas_call_0684c in {info['replaced_syms']}"
    )
    assert "fn_01e04396" in replaced, f"missing fn_01e04396 in {info['replaced_syms']}"
    assert "tk5_load_u32" in replaced, f"missing tk5_load_u32 in {info['replaced_syms']}"
    assert "fn_01e11dc8" in replaced, f"missing fn_01e11dc8 in {info['replaced_syms']}"
    assert "tk5_meas_half_probe_11dc8" in replaced, (
        f"missing tk5_meas_half_probe_11dc8 in {info['replaced_syms']}"
    )
    assert "fn_01e16690" in replaced, f"missing fn_01e16690 in {info['replaced_syms']}"
    assert "tk5_algo_pack3_16690" in replaced, (
        f"missing tk5_algo_pack3_16690 in {info['replaced_syms']}"
    )
    assert "fn_01e182dc" in replaced, f"missing fn_01e182dc in {info['replaced_syms']}"
    assert "tk5_algo_obj_clear_fields_182dc" in replaced, (
        f"missing tk5_algo_obj_clear_fields_182dc in {info['replaced_syms']}"
    )
    assert "fn_01e24bf8" in replaced, f"missing fn_01e24bf8 in {info['replaced_syms']}"
    assert "tk5_wear_obj_fields_init_24bf8" in replaced, (
        f"missing tk5_wear_obj_fields_init_24bf8 in {info['replaced_syms']}"
    )
    assert "fn_01e3ca18" in replaced, f"missing fn_01e3ca18 in {info['replaced_syms']}"
    assert "tk5_algo_slot_cb_3ca18" in replaced, (
        f"missing tk5_algo_slot_cb_3ca18 in {info['replaced_syms']}"
    )
    assert "fn_01e3caf6" in replaced, f"missing fn_01e3caf6 in {info['replaced_syms']}"
    assert "tk5_algo_byte_bump_caf6" in replaced, (
        f"missing tk5_algo_byte_bump_caf6 in {info['replaced_syms']}"
    )
    assert "fn_01e3c904" in replaced, f"missing fn_01e3c904 in {info['replaced_syms']}"
    assert "tk5_algo_table1148_half_pack_emit" in replaced, (
        f"missing tk5_algo_table1148_half_pack_emit in {info['replaced_syms']}"
    )
    assert "fn_01e2c2ec" in replaced, f"missing fn_01e2c2ec in {info['replaced_syms']}"
    assert "tk5_bt_list_unlink_c2ec" in replaced, (
        f"missing tk5_bt_list_unlink_c2ec in {info['replaced_syms']}"
    )
    assert "fn_01e33b9c" in replaced, f"missing fn_01e33b9c in {info['replaced_syms']}"
    assert "tk5_algo_obj_span_ge_33b9c" in replaced, (
        f"missing tk5_algo_obj_span_ge_33b9c in {info['replaced_syms']}"
    )
    assert "fn_01e40b34" in replaced, f"missing fn_01e40b34 in {info['replaced_syms']}"
    assert "tk5_algo_obj_method_mid" in replaced, (
        f"missing tk5_algo_obj_method_mid in {info['replaced_syms']}"
    )
    assert "fn_01e153a0" in replaced, f"missing fn_01e153a0 in {info['replaced_syms']}"
    assert "tk5_history_rev_copy_153a0" in replaced, (
        f"missing tk5_history_rev_copy_153a0 in {info['replaced_syms']}"
    )
    assert "fn_01e21bbc" in replaced, f"missing fn_01e21bbc in {info['replaced_syms']}"
    assert "tk5_wear_obj_word184_load" in replaced, (
        f"missing tk5_wear_obj_word184_load in {info['replaced_syms']}"
    )
    assert "fn_01e05e86" in replaced, f"missing fn_01e05e86 in {info['replaced_syms']}"
    assert "tk5_adv_fill_bounds10_05e86" in replaced, (
        f"missing tk5_adv_fill_bounds10_05e86 in {info['replaced_syms']}"
    )
    assert "fn_01e1024c" in replaced, f"missing fn_01e1024c in {info['replaced_syms']}"
    assert "tk5_history_be_pack_1024c" in replaced, (
        f"missing tk5_history_be_pack_1024c in {info['replaced_syms']}"
    )
    assert "fn_01e00cc8" in replaced, f"missing fn_01e00cc8 in {info['replaced_syms']}"
    assert "tk5_boot_half_store_00cc8" in replaced, (
        f"missing tk5_boot_half_store_00cc8 in {info['replaced_syms']}"
    )
    assert "fn_01e15e8c" in replaced, f"missing fn_01e15e8c in {info['replaced_syms']}"
    assert "tk5_wear_obj_byte228_probe" in replaced, (
        f"missing tk5_wear_obj_byte228_probe in {info['replaced_syms']}"
    )
    assert "fn_01e33b00" in replaced, f"missing fn_01e33b00 in {info['replaced_syms']}"
    assert "tk5_algo_slot_fill256" in replaced, (
        f"missing tk5_algo_slot_fill256 in {info['replaced_syms']}"
    )
    assert "fn_01e0a33e" in replaced, f"missing fn_01e0a33e in {info['replaced_syms']}"
    assert "tk5_settime_slot_store_a33e" in replaced, (
        f"missing tk5_settime_slot_store_a33e in {info['replaced_syms']}"
    )
    assert "fn_01e09204" in replaced, f"missing fn_01e09204 in {info['replaced_syms']}"
    assert "tk5_settime_half_fill_9204" in replaced, (
        f"missing tk5_settime_half_fill_9204 in {info['replaced_syms']}"
    )
    assert "fn_01e3a5f8" in replaced, f"missing fn_01e3a5f8 in {info['replaced_syms']}"
    assert "tk5_algo_half1148_add_c904" in replaced, (
        f"missing tk5_algo_half1148_add_c904 in {info['replaced_syms']}"
    )
    assert "fn_01e35576" in replaced, f"missing fn_01e35576 in {info['replaced_syms']}"
    assert "fn_01e44926" in replaced, f"missing fn_01e44926 in {info['replaced_syms']}"
    assert "fn_01e068be" in replaced, f"missing fn_01e068be in {info['replaced_syms']}"
    assert "tk5_meas_bit_scan_68be" in replaced, (
        f"missing tk5_meas_bit_scan_68be in {info['replaced_syms']}"
    )
    assert "fn_01e08106" in replaced, f"missing fn_01e08106 in {info['replaced_syms']}"
    assert "tk5_bphr_evta_probe" in replaced, (
        f"missing tk5_bphr_evta_probe in {info['replaced_syms']}"
    )
    assert "fn_01e00b8e" in replaced, f"missing fn_01e00b8e in {info['replaced_syms']}"
    assert "fn_01e01d62" in replaced, f"missing fn_01e01d62 in {info['replaced_syms']}"
    assert "fn_01e01d64" in replaced, f"missing fn_01e01d64 in {info['replaced_syms']}"
    assert "fn_01e01d66" in replaced, f"missing fn_01e01d66 in {info['replaced_syms']}"
    for sym in (
        "fn_01e01d90",
        "fn_01e01d92",
        "fn_01e0362a",
        "fn_01e0c4fe",
        "fn_01e0e4f6",
        "fn_01e11df8",
        "fn_01e11dfa",
        "fn_01e122a4",
        "fn_01e123d2",
        "fn_01e123d4",
        "fn_01e26cc0",
        "fn_01e2f570",
        "fn_01e2f604",
        "fn_01e33922",
        "fn_01e33b7e",
        "fn_01e3cd18",
        "fn_01e40dd4",
        "fn_01e426f6",
        "fn_01e00434",
        "fn_01e00b76",
        "fn_01e00b7a",
        "fn_01e015ba",
        "fn_01e015ca",
        "fn_01e07c58",
        "fn_01e07c5c",
        "fn_01e092dc",
        "fn_01e092e0",
        "fn_01e095d2",
        "fn_01e0cbde",
        "fn_01e0cbe2",
        "fn_01e0e4c0",
        "fn_01e0e4c4",
        "fn_01e12ae0",
        "fn_01e12b4c",
        "fn_01e12fb6",
        "fn_01e21f7e",
        "fn_01e2f53a",
        "fn_01e3426e",
        "fn_01e42c90",
        "fn_01e2f532",
        "fn_01e3531c",
        "fn_01e3ccf6",
        "fn_01e3cd2c",
        "fn_01e00d30",
        "fn_01e2f40e",
        "fn_01e410ba",
        "fn_01e42706",
        "fn_01e41ab2",
        "fn_01e41abe",
        "fn_01e2a7dc",
        "fn_01e34540",
        "fn_01e0c4ee",
        "fn_01e0a56e",
        "fn_01e015ce",
        "fn_01e185b8",
        "fn_01e092b8",
        "fn_01e13e62",
        "fn_01e02f82",
        "fn_01e13e56",
        "fn_01e0443a",
        "fn_01e069a8",
        "fn_01e092e4",
    ):
        assert sym in replaced, f"missing {sym} in {info['replaced_syms']}"

    assert info["size"] > 0
    assert info["entry"] == "0x1e00120"
    assert info["size"] <= MAX_APP_SIZE

    parsed = parse_ufw(tip_ufw)
    flash = extract_flash(tip_ufw)
    dec = decrypt_flash(flash, baseaddr=SFC_BASE, key=SFC_KEY)
    flash_new = patch_flash(flash, dec, out_bin.read_bytes())
    sealed = seal_ufw(parsed, flash_new)

    ufw_out = tmp_path / "phase3_fuel.ufw"
    ufw_out.write_bytes(sealed)
    reparsed = parse_ufw(ufw_out)
    type0 = next(e for e in reparsed["entries"] if e["type"] == 0)
    dec_new = decrypt_flash(type0["data"], baseaddr=SFC_BASE, key=SFC_KEY)
    meta = validate_appfs_dir_crcs(dec_new)
    assert meta["app"]["length"] == info["size"]


def test_frame_tx_stock_abi_replace_links_and_packs_ufw(
    q32s_bin: Path, tip_ufw: Path, tmp_path: Path
) -> None:
    """frame.c REPLACE needs crc16.c for tk5_ycbt_crc16_append used by encode helpers."""
    pytest.importorskip("crcmod")
    from build_app_elf import build_app
    from dress_rehearsal_ufw import MAX_APP_SIZE, extract_flash, patch_flash, validate_appfs_dir_crcs
    from sfc_flash import SFC_BASE, SFC_KEY, decrypt_flash
    from ufw_cdn_shape import parse_ufw, seal_ufw

    assert FRAME_C.is_file(), f"missing {FRAME_C}"
    assert CRC16_C.is_file(), f"missing {CRC16_C}"

    out_bin = tmp_path / "phase3_frame_app.bin"
    info = build_app(
        q32s_bin=q32s_bin,
        out_bin=out_bin,
        c_sources=[FRAME_C, CRC16_C],
        c_flags=["-std=c11", "-Werror"],
    )

    replaced = set(info["replaced_syms"])
    assert "fn_01e0f07c" in replaced, f"missing fn_01e0f07c in {info['replaced_syms']}"
    assert "fn_01e092f0" in replaced
    assert "fn_01e09324" in replaced
    assert info["size"] > 0
    assert info["entry"] == "0x1e00120"
    assert info["size"] <= MAX_APP_SIZE

    parsed = parse_ufw(tip_ufw)
    flash = extract_flash(tip_ufw)
    dec = decrypt_flash(flash, baseaddr=SFC_BASE, key=SFC_KEY)
    flash_new = patch_flash(flash, dec, out_bin.read_bytes())
    sealed = seal_ufw(parsed, flash_new)

    ufw_out = tmp_path / "phase3_frame.ufw"
    ufw_out.write_bytes(sealed)
    reparsed = parse_ufw(ufw_out)
    type0 = next(e for e in reparsed["entries"] if e["type"] == 0)
    dec_new = decrypt_flash(type0["data"], baseaddr=SFC_BASE, key=SFC_KEY)
    meta = validate_appfs_dir_crcs(dec_new)
    assert meta["app"]["length"] == info["size"]
