"""Phase 2 Layer 2: cross-build warning cleanliness, ROM/MMIO/RAM invariants, and hybrid link gate."""
from __future__ import annotations

import json
import re
import shutil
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


def _find_host_cc() -> str:
    for cc in ("gcc", "clang"):
        if shutil.which(cc):
            return cc
    pytest.skip("No host C compiler (gcc/clang) found")
    raise AssertionError("unreachable")


@pytest.fixture(scope="module")
def q32s_bin() -> Path:
    from build_app_elf import resolve_q32s_bin

    return resolve_q32s_bin(None)


def test_all_headers_compile_clean_on_q32s_and_host(q32s_bin: Path, tmp_path: Path) -> None:
    """Every header in include/ac632n/ and include/tk5/ must compile with -Wall -Wextra -Werror
    under both q32s freestanding clang and host C11 compiler."""
    headers = sorted((ROOT / "include" / "ac632n").glob("*.h")) + sorted(
        (ROOT / "include" / "tk5").glob("*.h")
    )
    assert len(headers) >= 10, f"expected >=10 headers under include/, got {len(headers)}"

    probe = tmp_path / "hdr_probe.c"
    lines = [f'#include "{h.relative_to(ROOT / "include").as_posix()}"' for h in headers]
    lines.append("int tk5_hdr_probe_sentinel(void) { return 0; }")
    probe.write_text("\n".join(lines) + "\n", encoding="utf-8")

    # 1. Cross-compile with q32s clang
    subprocess.check_call(
        [
            str(q32s_bin / "clang"),
            "-target",
            "q32s",
            "-std=c11",
            "-ffreestanding",
            "-fno-builtin",
            "-Wall",
            "-Wextra",
            "-Werror",
            "-I",
            str(ROOT / "include"),
            "-fsyntax-only",
            str(probe),
        ]
    )

    # 2. Host C11 compile check
    host_cc = _find_host_cc()
    subprocess.check_call(
        [
            host_cc,
            "-std=c11",
            "-DTK5_HOST_TEST=1",
            "-Wall",
            "-Wextra",
            "-Werror",
            "-I",
            str(ROOT / "include"),
            "-fsyntax-only",
            str(probe),
        ]
    )


def test_rom_api_header_declares_all_referenced_rom_stubs() -> None:
    """Every referenced runtime mask-ROM stub in linker/rom_symbols.ld must be declared in rom_api.h."""
    ld_text = (ROOT / "linker" / "rom_symbols.ld").read_text(encoding="utf-8")
    hdr_text = (ROOT / "include" / "ac632n" / "rom_api.h").read_text(encoding="utf-8")

    # Referenced section sits before "Unreferenced BD19 mask-ROM vectors"
    ref_part = ld_text.split("Unreferenced BD19 mask-ROM vectors")[0]
    rom_syms = sorted(set(re.findall(r"PROVIDE\((rom_[A-Za-z0-9_]+)\s*=", ref_part)))
    assert len(rom_syms) >= 46, f"expected >=46 referenced ROM symbols, got {len(rom_syms)}"

    missing = [s for s in rom_syms if not re.search(rf"\b{re.escape(s)}\b", hdr_text)]
    assert not missing, f"rom_api.h missing referenced ROM declarations: {missing}"


def test_mmio_header_covers_all_census_addresses() -> None:
    """Every unique MMIO address in census/mmio_map.json must appear in include/ac632n/mmio.h."""
    mmio = json.loads((ROOT / "census" / "mmio_map.json").read_text(encoding="utf-8"))
    hdr_text = (ROOT / "include" / "ac632n" / "mmio.h").read_text(encoding="utf-8").lower()

    addrs = [
        int(reg["addr"], 16)
        for page in mmio["pages"]
        for reg in page["registers"]
    ]
    assert len(addrs) == mmio["total_unique_addrs"]

    missing = []
    for addr in addrs:
        hex_short = f"0x{addr:x}"
        hex_pad6 = f"0x{addr:06x}"
        hex_pad8 = f"0x{addr:08x}"
        if hex_short not in hdr_text and hex_pad6 not in hdr_text and hex_pad8 not in hdr_text:
            missing.append(hex_pad6)
    assert not missing, f"mmio.h missing {len(missing)} census MMIO addresses: {missing[:15]}"


def test_compiled_c_modules_cross_build_and_link_invariants(
    q32s_bin: Path, tip_ufw: Path, tmp_path: Path
) -> None:
    """Phase 2 Layer 2 gate: tip REPLACE TUs compile+link within flash/RAM and pack a CRC-valid UFW.

    Host-only modules (settime/delay/…) stay in discover_c_sources for inventory but are not
    linked here — tip policy keeps them out until they gain stock REPLACE leaves
    (full discover already overflows MAX_APP_SIZE after Phase 3 tip growth).
    """
    pytest.importorskip("crcmod")
    from build_app_elf import build_app, discover_c_sources, get_elf_symbols
    from dress_rehearsal_ufw import MAX_APP_SIZE, extract_flash, patch_flash, validate_appfs_dir_crcs
    from sfc_flash import SFC_BASE, SFC_KEY, decrypt_flash
    from ufw_cdn_shape import parse_ufw, seal_ufw

    discovered = discover_c_sources()
    assert len(discovered) >= 7, f"expected >=7 compiled Phase 2 C modules, got {discovered}"

    # Same explicit tip set as scripts/ci_build_release_ufw.py --from-reloc.
    tip_names = {
        "midsleep_userlog.c",
        "crc16.c",
        "frame.c",
        "deviceinfo.c",
        "fuel_lut.c",
        "userlog_geom.c",
        "vfs.c",
        "device.c",
        "heap_cbuf.c",
        "lowpower.c",
        "btctrler_task.c",
        "bt_rf.c",
        "clock.c",
        "update.c",
        "sys_timer.c",
        "os_ram_code.c",
        "ram_sfc_pmu.c",
        "gatt_server.c",
        "sm.c",
        "btstack_pool_sm.c",
        "btstack_task.c",
        "btstack_ble_gap.c",
        "btstack_hci.c",
        "btstack_l2cap.c",
        "btstack_rfcomm.c",
        "hci_task.c",
        "ble_bb_fifo.c",
        "ble_bb_ctrl.c",
        "ble_bb_isr.c",
        "ll_pdu.c",
        "ll_conn.c",
        "ll_hci_task.c",
        "ble_crypto.c",
        "ble_glue.c",
        "board_adc_pwr.c",
        "board_sys.c",
        "board_hal_pmu.c",
        "userlog_fs.c",
        "rcsp_ota.c",
        "ycbt_cmd_sys.c",
        "ycbt_adv_meas.c",
        "ycbt_rtc_sched.c",
        "ycbt_misc_task.c",
        "ycbt_history_tx.c",
        "ycbt_rx_cmd.c",
        "imu_sc7a2x.c",
        "ppg_hal_drv.c",
        "algo_core.c",
        "hrm_algo_pre.c",
        "hrm_algo_core.c",
        "hrm_filter.c",
        "hrv_fft.c",
        "spo2_algo_core.c",
        "spo2_algo_mid.c",
        "spo2_algo_tail.c",
        "sleep_fsm.c",
    }
    c_srcs = [p for p in discovered if p.name in tip_names]
    assert {p.name for p in c_srcs} == tip_names, f"tip REPLACE set missing: {c_srcs}"

    out_bin = tmp_path / "phase2_app.bin"
    out_elf = tmp_path / "phase2_app.elf"
    info = build_app(
        q32s_bin=q32s_bin,
        out_bin=out_bin,
        out_elf=out_elf,
        c_sources=c_srcs,
        c_flags=["-std=c11", "-Werror"],
        defines=[
            "CONFIG_TK5_MIDSLEEP_USERLOG=1",
            "CONFIG_TK5_FW_MINOR=23",
            "CONFIG_TK5_FW_MAJOR=1",
        ],
    )

    assert 0 < info["size"] <= MAX_APP_SIZE
    assert info["entry"] == "0x1e00120"

    # Verify ELF RAM/flash bounds and zero unresolved symbols
    syms = get_elf_symbols(q32s_bin, out_elf)
    assert syms["__data_vma_start"] == 0x0840
    assert syms["__data_vma_end"] <= 0x1FB0
    assert syms["__bss1_start"] == 0x1FC0
    assert syms["__bss1_end"] <= 0x5640
    assert syms["__data_code_vma_start"] == 0x02005640
    assert syms["__bss2_start"] == 0x7020
    assert syms["__bss2_end"] <= 0xFC00

    # Verify zero undefined symbols in linked ELF
    undef = subprocess.check_output(
        [str(q32s_bin / "nm"), "-u", str(out_elf)], text=True
    ).strip()
    assert undef == "", f"unexpected undefined symbols in ELF:\n{undef}"

    # Verify dynamic UFW packing + app-FS directory CRC round-trip
    parsed = parse_ufw(tip_ufw)
    flash = extract_flash(tip_ufw)
    dec = decrypt_flash(flash, baseaddr=SFC_BASE, key=SFC_KEY)
    flash_new = patch_flash(flash, dec, out_bin.read_bytes())
    sealed = seal_ufw(parsed, flash_new)
    ufw_out = tmp_path / "phase2.ufw"
    ufw_out.write_bytes(sealed)

    reparsed = parse_ufw(ufw_out)
    type0 = next(e for e in reparsed["entries"] if e["type"] == 0)
    dec_new = decrypt_flash(type0["data"], baseaddr=SFC_BASE, key=SFC_KEY)
    meta = validate_appfs_dir_crcs(dec_new)
    assert meta["app"]["length"] == info["size"]
