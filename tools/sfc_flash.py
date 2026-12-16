#!/usr/bin/env python3
"""SFC decrypt/encrypt for TK5 type-0 flash.bin (jl_sfc_cipher).

XOR is involutory: same call encrypts or decrypts.
Verified: baseaddr=0x2000, key=0x2F1B on CDN/tip flash → plaintext FS.
"""
from __future__ import annotations

import argparse
import hashlib
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools" / "jl-misctools" / "firmware"))

from jltech.cipher import jl_sfc_cipher  # noqa: E402

SFC_BASE = 0x2000
SFC_KEY = 0x2F1B
FLASH_SIZE = 307200
APP_OFF = 8480
APP_SIZE = 291632


def sha256(b: bytes) -> str:
    return hashlib.sha256(b).hexdigest()


def sfc_crypt(
    flash: bytes,
    *,
    baseaddr: int = SFC_BASE,
    key: int = SFC_KEY,
) -> bytes:
    """In-place-style SFC pass over a flash.bin copy; returns new bytes."""
    buf = bytearray(flash)
    jl_sfc_cipher(buf, 0, len(buf), baseaddr, key)
    return bytes(buf)


def decrypt_flash(
    flash: bytes,
    *,
    baseaddr: int = SFC_BASE,
    key: int = SFC_KEY,
) -> bytes:
    return sfc_crypt(flash, baseaddr=baseaddr, key=key)


def extract_app(decrypted: bytes, app_off: int = APP_OFF, app_size: int = APP_SIZE) -> bytes:
    if app_off + app_size > len(decrypted):
        raise SystemExit(
            f"app slot past end: off={app_off} size={app_size} flash={len(decrypted)}"
        )
    return decrypted[app_off : app_off + app_size]


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("flash", type=Path, help="type-0 flash.bin (encrypted or plaintext)")
    ap.add_argument("--out", type=Path, required=True)
    ap.add_argument("--baseaddr", type=lambda s: int(s, 0), default=SFC_BASE)
    ap.add_argument("--key", type=lambda s: int(s, 0), default=SFC_KEY)
    ap.add_argument(
        "--extract-app",
        type=Path,
        help="also write plaintext app.bin from decrypted flash",
    )
    args = ap.parse_args()

    raw = args.flash.read_bytes()
    out = sfc_crypt(raw, baseaddr=args.baseaddr, key=args.key)
    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_bytes(out)
    print(f"wrote {args.out} size={len(out)} sha256={sha256(out)}")
    if args.extract_app:
        app = extract_app(out)
        args.extract_app.parent.mkdir(parents=True, exist_ok=True)
        args.extract_app.write_bytes(app)
        print(f"app {args.extract_app} size={len(app)} sha256={sha256(app)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
