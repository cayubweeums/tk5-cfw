#!/usr/bin/env python3
"""TK5 AE00 RcspAuth smoke — AUTH ONLY, no OTA / no flash / no RCSP opcodes.

Writes raw challenge bytes on AE01, reads replies on AE02 notify.
Uses native function_E1test via host_rcsp_auth_oracle (libc_shim).

Usage:
  ae00_auth_smoke.py [--address MAC] [--timeout SEC] [--adapter hciX]

Require --address (no lab MAC default).
Exits 0 on mutual auth success; non-zero otherwise.
"""
from __future__ import annotations

import argparse
import asyncio
import secrets
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

from host_rcsp_auth_oracle import (  # noqa: E402
    e1_native,
    pkt_device_reply,
    pkt_host_challenge,
    pkt_pass,
)

AE01 = "0000ae01-0000-1000-8000-00805f9b34fb"  # write-without-response
AE02 = "0000ae02-0000-1000-8000-00805f9b34fb"  # notify
PASS = pkt_pass()  # 02 70 61 73 73


def _hex(b: bytes) -> str:
    return b.hex(" ")


async def run_auth(address: str, timeout: float, adapter: str | None) -> int:
    from bleak import BleakClient

    print("oracle_preload…", flush=True)
    _ = e1_native(bytes(range(16)))
    print("oracle_ok", flush=True)

    kwargs: dict = {}
    if adapter:
        kwargs["adapter"] = adapter

    q: asyncio.Queue[bytes] = asyncio.Queue()

    def on_notify(_handle: int, data: bytearray) -> None:
        raw = bytes(data)
        print(f"RX ae02 {_hex(raw)}", flush=True)
        q.put_nowait(raw)

    async def wait_pkt(deadline: float) -> bytes:
        remaining = deadline - time.monotonic()
        if remaining <= 0:
            raise TimeoutError("auth timeout waiting for AE02")
        return await asyncio.wait_for(q.get(), timeout=remaining)

    from bleak import BleakScanner

    found = {}

    def _scan_cb(d, adv):
        if d.address.upper() == address.upper():
            found["dev"] = d
            found["rssi"] = getattr(adv, "rssi", None)

    print(f"scan-before-connect {address} ({timeout}s)", flush=True)
    async with BleakScanner(detection_callback=_scan_cb, **({} if not adapter else {"adapter": adapter})):
        deadline = time.monotonic() + timeout
        while time.monotonic() < deadline and "dev" not in found:
            await asyncio.sleep(0.25)
    if "dev" not in found:
        print("FAIL: NO_ADV before AE00 connect", file=sys.stderr)
        return 2
    print(f"ADV rssi={found.get('rssi')} — connecting", flush=True)
    try:
        client = BleakClient(found["dev"], timeout=timeout, **kwargs)
        await client.connect()
    except Exception as e:
        print(f"FAIL: connect {type(e).__name__}: {e}", file=sys.stderr)
        return 3

    try:
        print(f"connected={client.is_connected}", flush=True)
        services = client.services
        ae01 = services.get_characteristic(AE01)
        ae02 = services.get_characteristic(AE02)
        if ae01 is None or ae02 is None:
            print("FAIL: AE01/AE02 missing — dump services:", file=sys.stderr)
            for s in services:
                print(f"  svc {s.uuid}", file=sys.stderr)
                for c in s.characteristics:
                    print(f"    chr {c.uuid} {c.properties}", file=sys.stderr)
            return 4

        await client.start_notify(AE02, on_notify)
        await asyncio.sleep(0.5)

        deadline = time.monotonic() + timeout
        host_rand = secrets.token_bytes(16)
        tx = pkt_host_challenge(host_rand)
        expect_enc = e1_native(host_rand)
        print(f"TX ae01 challenge {_hex(tx)}", flush=True)
        print(f"expect_device_enc={expect_enc.hex()}", flush=True)
        await client.write_gatt_char(AE01, tx, response=False)

        # Phase 1: device answers with 01||E(host_rand)
        while True:
            pkt = await wait_pkt(deadline)
            if len(pkt) == 17 and pkt[0] == 0x01:
                got = pkt[1:]
                ok = got == expect_enc
                print(f"device_enc_match={ok}", flush=True)
                if not ok:
                    print(f"got={got.hex()} expect={expect_enc.hex()}", file=sys.stderr)
                    return 5
                print(f"TX ae01 pass {_hex(PASS)}", flush=True)
                await client.write_gatt_char(AE01, PASS, response=False)
                break
            if len(pkt) == 17 and pkt[0] == 0x00:
                enc = e1_native(pkt[1:])
                reply = pkt_device_reply(enc)
                print(f"TX ae01 answer-first {_hex(reply)}", flush=True)
                await client.write_gatt_char(AE01, reply, response=False)
                continue
            print(f"ignore unexpected early pkt {_hex(pkt)}", flush=True)

        # Phase 2: device challenges host with 00||randB
        while True:
            pkt = await wait_pkt(deadline)
            if len(pkt) == 17 and pkt[0] == 0x00:
                enc = e1_native(pkt[1:])
                reply = pkt_device_reply(enc)
                print(f"TX ae01 answer {_hex(reply)}", flush=True)
                await client.write_gatt_char(AE01, reply, response=False)
                break
            if pkt == PASS:
                print("RX early pass (waiting for device challenge)", flush=True)
                continue
            print(f"ignore mid pkt {_hex(pkt)}", flush=True)

        # Phase 3: device pass
        while True:
            pkt = await wait_pkt(deadline)
            if pkt == PASS:
                print("AUTH_OK mutual pass received", flush=True)
                return 0
            if len(pkt) == 17 and pkt[0] == 0x01:
                print(f"ignore late 01 {_hex(pkt)}", flush=True)
                continue
            print(f"ignore late pkt {_hex(pkt)}", flush=True)
    except TimeoutError as e:
        print(f"FAIL: {e}", file=sys.stderr)
        return 6
    except Exception as e:
        print(f"FAIL: {type(e).__name__}: {e}", file=sys.stderr)
        return 1
    finally:
        try:
            if client.is_connected:
                await client.disconnect()
        except Exception:
            pass


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument(
        "--address",
        required=True,
        help="Ring BLE MAC (app mode). Required — no default.",
    )
    ap.add_argument("--timeout", type=float, default=30.0)
    ap.add_argument("--adapter", default=None, help="BlueZ adapter name e.g. hci0")
    args = ap.parse_args()
    return asyncio.run(run_auth(args.address, args.timeout, args.adapter))


if __name__ == "__main__":
    raise SystemExit(main())
