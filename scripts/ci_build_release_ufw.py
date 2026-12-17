#!/usr/bin/env python3
"""CI/desk: rebuild mid_sleep tip UFW from tip template + relocatable C wrap.

Default flow (no flash):
  1) resolve tip-shaped template UFW
  2) SFC-decrypt type-0 flash (base 0x2000 / key 0x2F1B)
  3) build app.bin via tools/build_app_elf.py (asm/reloc + Phase 3 REPLACE C)
  4) reseal via dress_rehearsal keystream into template → dist/tk5-cfw-{ver}.ufw

Legacy cave path remains behind --legacy-cave-intent (stitch + patch_intent).
Proves tip rebuild when output sha == TIP_UFW_SHA256.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import sys
import tempfile
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "jl-misctools" / "firmware"))

from dress_rehearsal_ufw import APP_OFF, extract_flash, patch_flash  # noqa: E402
from patch_intent_midsleep import (  # noqa: E402
    INTENT_APP_SHA256,
    STOCK_APP_SHA256,
    clear_intent_caves,
    patch_app,
)
from sfc_flash import SFC_BASE, SFC_KEY, decrypt_flash, extract_app  # noqa: E402
from stitch_from_asm import stitch  # noqa: E402
from ufw_cdn_shape import parse_ufw, seal_ufw  # noqa: E402

TIP_UFW_SHA256 = (
    "00feab55dfba48b9fce2b6b6d2f042d03e68062c851be400c684b701542fe743"
)
TIP_UFW_SIZE = 534784


def sha256(b: bytes) -> str:
    return hashlib.sha256(b).hexdigest()


def resolve_template(explicit: Path | None) -> Path:
    if explicit is not None:
        if not explicit.is_file():
            raise SystemExit(f"--template missing: {explicit}")
        return explicit

    env = os.environ.get("TK5_UFW_TEMPLATE")
    if env:
        p = Path(env)
        if p.is_file():
            return p
        raise SystemExit(f"TK5_UFW_TEMPLATE missing: {p}")

    # Prefer local tip assets (same bytes as published tip).
    for name in ("tk5-cfw-1.22.ufw", "tk5-cfw-1.22.1.ufw"):
        local = ROOT / "dist" / name
        if local.is_file():
            return local

    # Download from firmware.json tip ufw_url (or v1.22).
    index_path = ROOT / "firmware.json"
    url = None
    if index_path.is_file():
        index = json.loads(index_path.read_text(encoding="utf-8"))
        releases = index.get("releases") or []
        for want in ("1.22", "1.22.1"):
            hit = next((r for r in releases if r.get("version") == want), None)
            if hit and hit.get("ufw_url"):
                url = hit["ufw_url"]
                break
        if url is None and releases:
            url = releases[0].get("ufw_url")
    if not url:
        raise SystemExit("no template: pass --template or place dist/tk5-cfw-*.ufw")

    dest = Path(tempfile.gettempdir()) / f"tk5-cfw-template-{Path(url).name}"
    if not dest.is_file():
        print(f"download {url} → {dest}")
        urllib.request.urlretrieve(url, dest)  # noqa: S310 — release asset URL from firmware.json
    return dest


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--version", default=None, help="output version tag (default: VERSION)")
    ap.add_argument("--template", type=Path, default=None)
    ap.add_argument("--out", type=Path, default=None)
    ap.add_argument(
        "--units", type=Path, default=ROOT / "q32s-out/matching/units.json"
    )
    ap.add_argument("--asm", type=Path, default=ROOT / "asm")
    ap.add_argument(
        "--app-bin",
        type=Path,
        default=None,
        help="pack a prebuilt/compiled app.bin directly (supports dynamic size)",
    )
    ap.add_argument(
        "--from-reloc",
        action="store_true",
        default=True,
        help=(
            "build app.bin from asm/reloc + Phase 3 C mid-sleep wrap "
            "(default; CONFIG_TK5_MIDSLEEP_USERLOG=1, CONFIG_TK5_FW_MINOR=23)"
        ),
    )
    ap.add_argument(
        "--legacy-cave-intent",
        action="store_true",
        help="use stitch + patch_intent_midsleep cave path instead of --from-reloc",
    )
    ap.add_argument(
        "--require-tip-match",
        action="store_true",
        help="exit 1 unless rebuilt UFW sha == TIP_UFW_SHA256",
    )
    args = ap.parse_args()
    if args.legacy_cave_intent:
        args.from_reloc = False
    if args.from_reloc and args.app_bin is not None:
        raise SystemExit("--from-reloc and --app-bin are mutually exclusive")
    if args.legacy_cave_intent and args.app_bin is not None:
        raise SystemExit("--legacy-cave-intent and --app-bin are mutually exclusive")

    ver = args.version
    if ver is None:
        ver = (ROOT / "VERSION").read_text(encoding="utf-8").strip()
    out = args.out or (ROOT / "dist" / f"tk5-cfw-{ver}.ufw")

    template = resolve_template(args.template)
    tmpl_sha = sha256(template.read_bytes())
    print(f"template={template} sha256={tmpl_sha}")

    flash = extract_flash(template)
    decrypted = decrypt_flash(flash, baseaddr=SFC_BASE, key=SFC_KEY)

    if args.app_bin is not None:
        intent_b = args.app_bin.read_bytes()
        print(f"app_bin={args.app_bin} size={len(intent_b)} sha256={sha256(intent_b)}")
    elif args.from_reloc:
        from build_app_elf import build_app, resolve_q32s_bin

        q32s_bin = resolve_q32s_bin(None)
        reloc_app = out.parent / f"tk5-cfw-{ver}-reloc-app.bin"
        # Mid-sleep wrap + stock-ABI REPLACE leaves already proven under MAX_APP_SIZE.
        tip_c = [
            ROOT / "src" / "ycbt" / "midsleep_userlog.c",
            ROOT / "src" / "ycbt" / "crc16.c",
            ROOT / "src" / "ycbt" / "frame.c",
            ROOT / "src" / "ycbt" / "deviceinfo.c",
            ROOT / "src" / "power" / "fuel_lut.c",
            ROOT / "src" / "storage" / "userlog_geom.c",
            ROOT / "src" / "sdk" / "vfs.c",
            ROOT / "src" / "sdk" / "device.c",
            ROOT / "src" / "sdk" / "heap_cbuf.c",
            ROOT / "src" / "sdk" / "lowpower.c",
            ROOT / "src" / "ble" / "btctrler_task.c",
            ROOT / "src" / "ble" / "bt_rf.c",
            ROOT / "src" / "sdk" / "clock.c",
            ROOT / "src" / "ota" / "update.c",
            ROOT / "src" / "sdk" / "sys_timer.c",
            ROOT / "src" / "sdk" / "os_ram_code.c",
            ROOT / "src" / "sdk" / "ram_sfc_pmu.c",
            ROOT / "src" / "ble" / "gatt_server.c",
            ROOT / "src" / "ble" / "sm.c",
            ROOT / "src" / "ble" / "btstack_pool_sm.c",
            ROOT / "src" / "ble" / "btstack_task.c",
            ROOT / "src" / "ble" / "btstack_ble_gap.c",
            ROOT / "src" / "ble" / "btstack_hci.c",
            ROOT / "src" / "ble" / "btstack_l2cap.c",
            ROOT / "src" / "ble" / "btstack_rfcomm.c",
            ROOT / "src" / "ble" / "hci_task.c",
            ROOT / "src" / "ble" / "ble_bb_fifo.c",
            ROOT / "src" / "ble" / "ble_bb_ctrl.c",
            ROOT / "src" / "ble" / "ble_bb_isr.c",
            ROOT / "src" / "ble" / "ll_pdu.c",
            ROOT / "src" / "ble" / "ll_conn.c",
            ROOT / "src" / "ble" / "ll_hci_task.c",
            ROOT / "src" / "ble" / "ble_crypto.c",
            ROOT / "src" / "ble" / "ble_glue.c",
            ROOT / "src" / "board" / "board_adc_pwr.c",
            ROOT / "src" / "board" / "board_sys.c",
            ROOT / "src" / "board" / "board_hal_pmu.c",
            ROOT / "src" / "storage" / "userlog_fs.c",
            ROOT / "src" / "ota" / "rcsp_ota.c",
            ROOT / "src" / "ycbt" / "ycbt_cmd_sys.c",
            ROOT / "src" / "ycbt" / "ycbt_adv_meas.c",
            ROOT / "src" / "ycbt" / "ycbt_rtc_sched.c",
            ROOT / "src" / "ycbt" / "ycbt_misc_task.c",
            ROOT / "src" / "ycbt" / "ycbt_history_tx.c",
            ROOT / "src" / "ycbt" / "ycbt_rx_cmd.c",
            ROOT / "src" / "sensors" / "imu_sc7a2x.c",
            ROOT / "src" / "sensors" / "ppg_hal_drv.c",
            ROOT / "src" / "sensors" / "algo_core.c",
            ROOT / "src" / "sensors" / "hrm_algo_pre.c",
            ROOT / "src" / "sensors" / "hrm_algo_core.c",
            ROOT / "src" / "sensors" / "hrm_filter.c",
            ROOT / "src" / "sensors" / "hrv_fft.c",
            ROOT / "src" / "sensors" / "spo2_algo_core.c",
            ROOT / "src" / "sensors" / "spo2_algo_mid.c",
            ROOT / "src" / "sensors" / "spo2_algo_tail.c",
            ROOT / "src" / "sleep" / "sleep_fsm.c",
        ]
        info = build_app(
            q32s_bin=q32s_bin,
            out_bin=reloc_app,
            c_sources=tip_c,
            c_flags=["-std=c11", "-Werror"],
            defines=[
                "CONFIG_TK5_MIDSLEEP_USERLOG=1",
                "CONFIG_TK5_FW_MINOR=23",
                "CONFIG_TK5_FW_MAJOR=1",
            ],
        )
        intent_b = reloc_app.read_bytes()
        print(
            f"from_reloc size={info['size']} sha256={info['sha256']} "
            f"replaced={info['replaced_syms']}"
        )
    else:
        tip_app = extract_app(decrypted)
        print(f"template_app_sha256={sha256(tip_app)}")

        units = json.loads(args.units.read_text(encoding="utf-8"))
        stitched, stitch_report = stitch(tip_app, units, args.asm)
        print(
            "stitch",
            {
                k: stitch_report[k]
                for k in (
                    "units",
                    "patched",
                    "missing_n",
                    "size_mism_n",
                    "out_sha256",
                )
            },
        )
        if stitch_report["missing_n"] or stitch_report["size_mism_n"]:
            raise SystemExit("stitch incomplete — refuse tip rebuild")

        stock = bytearray(stitched)
        clear_intent_caves(stock)  # wrap/fmt sit outside units.json
        stock_b = bytes(stock)
        stock_sha = sha256(stock_b)
        print(f"stock_app_sha256={stock_sha} match={stock_sha == STOCK_APP_SHA256}")
        if stock_sha != STOCK_APP_SHA256:
            raise SystemExit("stock normalize failed — refuse")

        intent = bytearray(stock_b)
        report = patch_app(intent, bump_version=True)
        for k, v in report.items():
            print(f"  patch {k}: {v}")
        intent_b = bytes(intent)
        intent_sha = sha256(intent_b)
        print(f"intent_app_sha256={intent_sha} match={intent_sha == INTENT_APP_SHA256}")
        if intent_sha != INTENT_APP_SHA256:
            raise SystemExit("intent patch sha mismatch — refuse")

    flash_new = patch_flash(flash, decrypted, intent_b, app_off=APP_OFF)
    sealed = seal_ufw(parse_ufw(template), flash_new)
    out_sha = sha256(sealed)
    tip_match = out_sha == TIP_UFW_SHA256
    tmpl_match = sealed == template.read_bytes()

    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_bytes(sealed)
    meta = out.with_suffix(out.suffix + ".sha256")
    meta.write_text(f"{out_sha}\n", encoding="utf-8")
    print(f"wrote {out} size={len(sealed)} sha256={out_sha}")
    print(f"wrote {meta}")
    print(f"tip_rebuild_sha_match={tip_match}")
    print(f"template_byte_identical={tmpl_match}")

    if args.require_tip_match and not tip_match:
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
