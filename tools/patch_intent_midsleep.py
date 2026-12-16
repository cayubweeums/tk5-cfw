#!/usr/bin/env python3
"""Desk: intentional CFW — mid-sleep stage mirror into USERLOG (no flash).

Patches stock/stitched app.bin:
  1) Leaf at cave VA 0x1E386C2 (82B zero pad after sleep algo desc @0x1E38640):
     wrap FUN_01e1179c's USERLOG call — read live stage byte *( *(0x3B9C) + 0xEB )
     with zero RAM writes; when in 2..6 emit "S:%u", then forward original args
     to FUN_01e041a0.
  2) Format lit at far cave 0x1E45428 ("S:%u\\0").
  3) Retarget FUN_01e1179c+0x1C call @0x1E117B8 ("query sleep record = %d, %d!",
     runs on every 0x0504 SLEEP query right before 0x0208 GetDeviceLog) from
     USERLOG → wrap (81 f3 long call). Strictly outside poison cluster
     0x1E22A78..0x1E23B2E.
  4) Optional deviceInfo minor bump 0x14→0x17 (1.23) so GATT proves the image.

DESK ONLY — does not flash. Prefer scripts/ci_build_release_ufw.py for UFW reseal.
"""
from __future__ import annotations

import argparse
import hashlib
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BASE = 0x1E00120
APP_SIZE = 291632

# Hook: bf f3 short call USERLOG inside FUN_01e1179c ("query sleep record = %d, %d!")
HOOK_CALL_VA = 0x1E117B8
HOOK_STOCK = bytes.fromhex("bff3f294")  # → 0x1E041A0

WRAP_VA = 0x1E386C2
FMT_VA = 0x1E45428
USERLOG_VA = 0x1E041A0

# clang -target q32s -Oz wrap_sync_only.o .text (68B):
# Read-only peek of *(uint8_t *)(*(uint32_t *)0x3B9C + 0xEB); zero RAM writes.
WRAP_TEXT = bytes.fromhex(
    "780104fb9c3b04483808250816080708"
    "102801f9eb4010fcfeff000440e00980"
    "c0ff00000000c4ffa041e00102700370"
    "8400c4ffa041e0017008610852088308"
    "84005801"
)
WRAP_FMT_RELOC_OFF = 0x20  # c0 ff imm32 placeholder
FMT_BYTES = b"S:%u\x00"

# deviceInfo minor imm @ FUN_01e10cea (same site as upgrade30)
VA_MINOR = 0x1E10D2A
STOCK_MINOR = bytes([0x41, 0x71])  # mov r1, #0x14 (1.20)
BUMP_MINOR = bytes([0x71, 0x71])   # mov r1, #0x17 → 1.23

CAVE_LEN = 82

INTENT_APP_SHA256 = (
    "39f8c5276cdbf89b8bb993a433c9f026c4edd53f96f7b7ab70f544eb19bae6d9"
)
STOCK_APP_SHA256 = (
    "428bf51fa54bcf15f3beabe10f2111f17740ff6c47a4c82a318368d7565f7a56"
)


def sha256(b: bytes) -> str:
    return hashlib.sha256(b).hexdigest()


def encode_long_call(site: int, dest: int) -> bytes:
    """80/81 f3: dest = site+4 + ((((op0&1)<<16)|tag) * 2), forward only."""
    nxt = site + 4
    delta = dest - nxt
    if delta < 0 or delta % 2 != 0:
        raise SystemExit(
            f"long call not even-forward: site={site:#x} dest={dest:#x} delta={delta}"
        )
    half = delta // 2
    if half > 0x1FFFF:
        raise SystemExit(f"long call out of 17-bit range: half={half:#x}")
    op0 = 0x80 | ((half >> 16) & 1)
    tag = half & 0xFFFF
    return bytes([op0, 0xF3, tag & 0xFF, (tag >> 8) & 0xFF])


def clear_intent_caves(app: bytearray) -> None:
    """Zero wrap/fmt caves (outside units.json). Stock has zeros here."""
    wrap_off = WRAP_VA - BASE
    fmt_off = FMT_VA - BASE
    app[wrap_off : wrap_off + CAVE_LEN] = b"\x00" * CAVE_LEN
    app[fmt_off : fmt_off + len(FMT_BYTES)] = b"\x00" * len(FMT_BYTES)


def patch_app(app: bytearray, *, bump_version: bool) -> dict:
    report = {}

    # --- place wrap + fmt ---
    wrap_off = WRAP_VA - BASE
    fmt_off = FMT_VA - BASE
    if wrap_off < 0 or fmt_off < 0:
        raise SystemExit("VA below base")
    cave = bytes(app[wrap_off : wrap_off + CAVE_LEN])
    if cave != b"\x00" * CAVE_LEN:
        raise SystemExit(f"wrap cave @{WRAP_VA:#x} not zero (got {cave[:16].hex()}…)")
    if any(app[fmt_off : fmt_off + len(FMT_BYTES)]):
        raise SystemExit(f"fmt cave @{FMT_VA:#x} not zero")

    if len(WRAP_TEXT) != 68 or len(WRAP_TEXT) > CAVE_LEN:
        raise SystemExit(f"unexpected wrap size {len(WRAP_TEXT)}")
    blob = bytearray(WRAP_TEXT)
    if blob[WRAP_FMT_RELOC_OFF : WRAP_FMT_RELOC_OFF + 6] != bytes.fromhex("c0ff00000000"):
        raise SystemExit("wrap fmt reloc slot mismatch")
    struct.pack_into("<I", blob, WRAP_FMT_RELOC_OFF + 2, FMT_VA)

    app[wrap_off : wrap_off + len(blob)] = blob
    app[fmt_off : fmt_off + len(FMT_BYTES)] = FMT_BYTES
    report["wrap_va"] = hex(WRAP_VA)
    report["wrap_bytes"] = len(blob)
    report["fmt_va"] = hex(FMT_VA)

    # --- retarget FUN_01e1179c ("query sleep record") USERLOG call → wrap ---
    hook_off = HOOK_CALL_VA - BASE
    got = bytes(app[hook_off : hook_off + 4])
    if got != HOOK_STOCK:
        raise SystemExit(
            f"hook @{HOOK_CALL_VA:#x}: want {HOOK_STOCK.hex()} got {got.hex()}"
        )
    new_call = encode_long_call(HOOK_CALL_VA, WRAP_VA)
    app[hook_off : hook_off + 4] = new_call
    report["hook"] = f"{HOOK_CALL_VA:#x} {got.hex()} → {new_call.hex()} → {WRAP_VA:#x}"

    # sanity: decode back
    op0, _, lo, hi = new_call
    tag = lo | (hi << 8)
    half = ((op0 & 1) << 16) | tag
    dest = HOOK_CALL_VA + 4 + half * 2
    if dest != WRAP_VA:
        raise SystemExit(f"hook encode roundtrip fail: {dest:#x}")

    if bump_version:
        m_off = VA_MINOR - BASE
        old = bytes(app[m_off : m_off + 2])
        if old not in (STOCK_MINOR, BUMP_MINOR):
            raise SystemExit(f"minor imm unexpected {old.hex()}")
        app[m_off : m_off + 2] = BUMP_MINOR
        report["version_minor"] = f"{old.hex()} → {BUMP_MINOR.hex()} (1.23)"
    else:
        report["version_minor"] = "unchanged"

    return report


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--app-in", type=Path, required=True)
    ap.add_argument("--app-out", type=Path, required=True)
    ap.add_argument(
        "--no-version-bump",
        action="store_true",
        help="keep deviceInfo 1.20 (default bumps minor→1.23)",
    )
    ap.add_argument(
        "--clear-caves-first",
        action="store_true",
        help="zero wrap/fmt before patch (tip→stock normalize)",
    )
    args = ap.parse_args()

    raw = args.app_in.read_bytes()
    if len(raw) != APP_SIZE:
        raise SystemExit(f"app size {len(raw)} != {APP_SIZE}")
    print(f"in {args.app_in} sha256={sha256(raw)}")

    app = bytearray(raw)
    if args.clear_caves_first:
        clear_intent_caves(app)
    report = patch_app(app, bump_version=not args.no_version_bump)
    for k, v in report.items():
        print(f"  {k}: {v}")

    args.app_out.parent.mkdir(parents=True, exist_ok=True)
    args.app_out.write_bytes(app)
    print(f"app-out {args.app_out} sha256={sha256(bytes(app))}")
    print("DESK ONLY — do not flash")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
