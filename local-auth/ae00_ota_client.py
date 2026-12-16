#!/usr/bin/env python3
"""TK5 AE00 RCSP OTA client — native auth + Aes-App state machine.

Modes:
  info       auth + GetTargetInfo only (safe)
  preflight  auth + GetTargetInfo + E1 file-offset + E2 inquire — STOP before EnterUpdateMode
  upgrade    full flash — REQUIRES --i-confirm-flash

Require --address and --ufw (no lab MAC / path defaults).
"""
from __future__ import annotations

import argparse
import asyncio
import os
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
AES_ROOT = HERE.parent / "tools" / "aes-bt-ota"

sys.path.insert(0, str(HERE))
sys.path.insert(0, str(AES_ROOT))

from host_rcsp_auth_oracle import e1_native  # noqa: E402

# host_rcsp_auth_oracle may os.execv once to inject libc_shim into LD_LIBRARY_PATH.
# Prime BEFORE any BLE — mid-auth re-exec was restarting this CLI while GATT stayed
# held, which looked like double FLASHING + immediate NO_ADV on the new process.
try:
    e1_native(bytes(range(16)))
except Exception as _e1_prime_err:  # noqa: F841 — connect path surfaces real auth errors
    pass


class NativeAuthEmulator:
    """Drop-in for bt_ota.jl_auth.AuthEmulator using our proven native E1."""

    def __init__(self, *args, **kwargs) -> None:
        pass

    def get_encrypted_auth_data(self, msg17: bytes) -> bytes:
        if len(msg17) != 17:
            raise ValueError("auth message must be 17 bytes")
        return bytes([0x01]) + e1_native(bytes(msg17[1:17]))

    def validate_ufw(self, ufw: bytes) -> int:
        # shortcut: skip unicorn parse_fw_info; device E2 is the real gate
        return 0 if len(ufw) >= 64 else -2


def _patch_auth() -> None:
    import bt_ota.jl_auth as jl_auth

    jl_auth.AuthEmulator = NativeAuthEmulator  # type: ignore[misc,assignment]


def _log(msg: str) -> None:
    try:
        task = asyncio.current_task()
        tid = hex(id(task)) if task else "-"
    except RuntimeError:
        tid = "no-loop"
    print(f"[ae00_ota pid={os.getpid()} task={tid}] {msg}", flush=True)


def _acquire_upgrade_lock() -> object:
    """One upgrade at a time — overlapping clients steal ADV and look like double FLASHING."""
    import fcntl

    lock_path = Path("/tmp/tk5-ae00-ota.lock")
    fh = open(lock_path, "w")
    try:
        fcntl.flock(fh.fileno(), fcntl.LOCK_EX | fcntl.LOCK_NB)
    except BlockingIOError as e:
        fh.close()
        raise SystemExit(
            "REFUSED: another ae00_ota_client upgrade holds /tmp/tk5-ae00-ota.lock"
        ) from e
    fh.write(f"{os.getpid()}\n")
    fh.flush()
    return fh  # keep FD open for lock lifetime


async def _resolve_device(address: str, timeout: float = 25.0):
    """BlueZ needs a live ADV hit; prefer detection-callback device over address-only."""
    from bleak import BleakScanner

    addr = address.upper()
    _log(f"scanning for {address}…")
    hit = {}

    def cb(d, adv):
        if d.address.upper() == addr:
            hit["d"] = d
            hit["rssi"] = adv.rssi

    async with BleakScanner(detection_callback=cb):
        deadline = asyncio.get_running_loop().time() + timeout
        while "d" not in hit and asyncio.get_running_loop().time() < deadline:
            await asyncio.sleep(0.25)
        await asyncio.sleep(0.15)
    if "d" not in hit:
        raise RuntimeError(f"not advertising: {address}")
    _log(f"found {hit['d'].address} name={hit['d'].name} rssi={hit.get('rssi')}")
    return hit["d"]


async def cmd_info(address: str, timeout: float) -> int:
    _patch_auth()
    from bt_ota.ota import AnytoneBtOta, OtaError

    ota = AnytoneBtOta(use_auth=True, log_cb=_log)
    try:
        dev = await _resolve_device(address)
        _log("info: resolve done, calling connect")
        await ota.connect(dev)
        _log("info: connect returned")
        info = await ota.get_target_info()
    except OtaError as e:
        _log(f"error: {e}")
        return 1
    finally:
        await ota.disconnect()

    print("\nDevice info:")
    for k, v in vars(info).items():
        if k == "raw" or v in ("", 0, False):
            continue
        print(f"  {k:24}: {v}")
    mode = (
        "double-backup"
        if info.support_double_backup
        else "SINGLE-backup (reboot+reconnect risk)"
    )
    print(f"  {'backup_mode':24}: {mode}")
    return 0


async def cmd_preflight(address: str, ufw_path: Path, timeout: float) -> int:
    """Auth + inquire only — never EnterUpdateMode."""
    _patch_auth()
    from bt_ota import rcsp
    from bt_ota.ota import AnytoneBtOta, OtaError, INQUIRE_RESULT

    ufw = ufw_path.read_bytes()
    _log(f"ufw={ufw_path} bytes={len(ufw)}")
    ota = AnytoneBtOta(use_auth=True, log_cb=_log)
    try:
        await ota.connect(await _resolve_device(address))
        info = await ota.get_target_info()
        _log(
            f"fw={info.firmware_version_name or 'n/a'} "
            f"backup={'double' if info.support_double_backup else 'single'}"
        )
        off_resp = await ota._command(rcsp.CMD_OTA_GET_DEVICE_UPDATE_FILE_INFO_OFFSET)
        flag_offset = (
            int.from_bytes(off_resp.param[0:4], "big") if len(off_resp.param) >= 4 else 0
        )
        flag_len = (
            int.from_bytes(off_resp.param[4:6], "big") if len(off_resp.param) >= 6 else 0
        )
        if flag_offset == 0 and flag_len == 0:
            flag = bytes([0])
            _log("file-flag region: none (0,0) -> inquire priority 0x00")
        else:
            flag = ufw[flag_offset : flag_offset + flag_len]
            _log(f"file-flag region: offset={flag_offset} len={flag_len}")
        inq = await ota._command(rcsp.CMD_OTA_INQUIRE_DEVICE_IF_CAN_UPDATE, flag)
        code = inq.param[0] if inq.param else 0xFF
        _log(f"inquire: {code} ({INQUIRE_RESULT.get(code, 'unknown')})")
        print("\nPREFLIGHT_OK — stopped before EnterUpdateMode (no flash)")
        print(f"  inquire_code={code}")
        if code != 0:
            return 2
        return 0
    except OtaError as e:
        _log(f"error: {e}")
        return 1
    finally:
        await ota.disconnect()


async def cmd_upgrade(address: str, ufw_path: Path, timeout: float) -> int:
    lock_fh = _acquire_upgrade_lock()
    _patch_auth()
    from bt_ota.ota import AnytoneBtOta, OtaError

    ufw = ufw_path.read_bytes()
    _log(f"FLASHING ufw={ufw_path} bytes={len(ufw)} address={address}")
    # write-with-response: large E5 frames are ATT-chunked; WWR can drop mid-frame
    ota = AnytoneBtOta(use_auth=True, write_without_response=False, log_cb=_log)

    def progress(sent: int, total: int) -> None:
        if total:
            pct = 100.0 * sent / total
            _log(f"progress {sent}/{total} ({pct:.1f}%)")

    try:
        dev = await _resolve_device(address)
        await asyncio.sleep(1.5)  # let scanner release before GATT
        await ota.connect(dev)
        _log("connect+auth done — entering upgrade()")
        result = await ota.upgrade(ufw, progress_cb=progress, transfer_timeout=timeout)
        _log(f"upgrade result: {result}")
        return 0
    except OtaError as e:
        _log(f"error: {e}")
        return 1
    finally:
        await ota.disconnect()
        _ = lock_fh  # keep exclusive flock until process exit


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("mode", choices=("info", "preflight", "upgrade"))
    ap.add_argument(
        "--address",
        required=True,
        help="Ring BLE MAC (app mode). Required — no default.",
    )
    ap.add_argument(
        "--ufw",
        type=Path,
        default=None,
        help="CDN-shaped .ufw path (required for preflight/upgrade)",
    )
    ap.add_argument("--timeout", type=float, default=120.0)
    ap.add_argument(
        "--i-confirm-flash",
        action="store_true",
        help="Required for upgrade mode — streams UFW after EnterUpdateMode",
    )
    args = ap.parse_args()

    if args.mode in ("preflight", "upgrade") and args.ufw is None:
        print("missing --ufw (required for preflight/upgrade)", file=sys.stderr)
        return 3
    if args.mode == "upgrade" and not args.i_confirm_flash:
        print(
            "REFUSED: upgrade requires --i-confirm-flash "
            "(EnterUpdateMode + stream). Use preflight first.",
            file=sys.stderr,
        )
        return 99
    if args.mode in ("preflight", "upgrade") and not args.ufw.is_file():
        print(f"missing ufw: {args.ufw}", file=sys.stderr)
        return 3

    if args.mode == "info":
        return asyncio.run(cmd_info(args.address, args.timeout))
    if args.mode == "preflight":
        return asyncio.run(cmd_preflight(args.address, args.ufw, args.timeout))
    return asyncio.run(cmd_upgrade(args.address, args.ufw, args.timeout))


if __name__ == "__main__":
    raise SystemExit(main())
