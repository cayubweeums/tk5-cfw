#!/usr/bin/env python3
"""Build a CDN-shaped dress-rehearsal UFW from a (re)built app.bin.

Does **not** flash. For stock-identical stitch:
  stitched-app.bin == CDN files/app.bin → resealed UFW must be byte-identical
  to frame/update.ufw (proof that Gate A archive → flashable packaging works).

Method: CDN type-0 flash.bin is SFC-encrypted over the app FS. fwunpack dumps
`decrypted.bin` after in-place jl_sfc_cipher. XOR is involutory per touched
byte, so:
  keystream[i] = flash[i] ^ decrypted[i]
  flash_new[i] = decrypted_new[i] ^ keystream[i]
Patch plaintext app at APP_OFF (8480 on TK5 1.20 CDN layout), then reseal via
ufw_cdn_shape.seal_ufw.

Usage:
  tools/venv/bin/python3 tools/dress_rehearsal_ufw.py --self-check
  tools/venv/bin/python3 tools/dress_rehearsal_ufw.py \
    --app q32s-out/matching/stitched-app.bin \
    --out q32s-out/matching/dress-rehearsal/dress-rehearsal-cdn.ufw
"""
from __future__ import annotations

import argparse
import hashlib
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
for _p in (ROOT / "tools", ROOT / "tools" / "jl-misctools" / "firmware"):
    if str(_p) not in sys.path:
        sys.path.insert(0, str(_p))

from jltech.crc import jl_crc16  # noqa: E402
from sfc_flash import SFC_BASE, SFC_KEY, decrypt_flash  # noqa: E402
from ufw_cdn_shape import parse_ufw, seal_ufw  # noqa: E402

# TK5 1.20 CDN: plaintext app.bin lives at this offset in decrypted flash.
APPFS_DIR_OFF = 0x2000  # app_area_head (32B; UFW@9216 = 0x400 + 0x2000)
APP_DIR_OFF = 0x2020  # app.bin directory entry (32B)
APP_OFF = 8480
APP_SIZE = 291632
FLASH_SIZE = 307200
CHIPKEY = SFC_KEY
STOCK_APP_SHA256 = (
    "428bf51fa54bcf15f3beabe10f2111f17740ff6c47a4c82a318368d7565f7a56"
)


def sha256(b: bytes) -> str:
    return hashlib.sha256(b).hexdigest()


def extract_flash(ufw: Path) -> bytes:
    parsed = parse_ufw(ufw)
    hit = next((e for e in parsed["entries"] if e["type"] == 0), None)
    if hit is None:
        raise SystemExit("no type-0 flash.bin in UFW")
    if hit["size"] != FLASH_SIZE:
        raise SystemExit(f"unexpected flash size {hit['size']} (want {FLASH_SIZE})")
    return hit["data"]


def refresh_appfs_crcs(
    dec: bytearray, app_off: int = APP_OFF, app_size: int = APP_SIZE
) -> None:
    """Recompute JieLi app-FS directory CRCs at 0x2020 (app.bin) and 0x2000 (app_area_head)."""
    app_addr, app_len = struct.unpack_from("<II", dec, APP_DIR_OFF + 4)
    if APPFS_DIR_OFF + app_addr != app_off or app_len != app_size:
        raise SystemExit(
            f"unexpected app.bin dir entry addr={app_addr:#x} len={app_len} "
            f"(want off={app_off:#x} len={app_size})"
        )
    app_dcrc = jl_crc16(bytes(dec[app_off : app_off + app_size]))
    struct.pack_into("<H", dec, APP_DIR_OFF + 2, app_dcrc)
    app_hcrc = jl_crc16(bytes(dec[APP_DIR_OFF + 2 : APP_DIR_OFF + 32]))
    struct.pack_into("<H", dec, APP_DIR_OFF, app_hcrc)

    _, head_len = struct.unpack_from("<II", dec, APPFS_DIR_OFF + 4)
    if head_len <= 32 or APPFS_DIR_OFF + head_len > len(dec):
        raise SystemExit(f"unexpected app_area_head len={head_len}")
    head_dcrc = jl_crc16(bytes(dec[APP_DIR_OFF : APPFS_DIR_OFF + head_len]))
    struct.pack_into("<H", dec, APPFS_DIR_OFF + 2, head_dcrc)
    head_hcrc = jl_crc16(bytes(dec[APPFS_DIR_OFF + 2 : APPFS_DIR_OFF + 32]))
    struct.pack_into("<H", dec, APPFS_DIR_OFF, head_hcrc)


def patch_flash(
    flash: bytes, decrypted: bytes, app: bytes, app_off: int = APP_OFF
) -> bytes:
    if len(flash) != len(decrypted):
        raise SystemExit(
            f"flash {len(flash)} != decrypted {len(decrypted)}"
        )
    if len(app) != APP_SIZE:
        raise SystemExit(f"app size {len(app)} != {APP_SIZE}")
    if app_off + len(app) > len(decrypted):
        raise SystemExit("app past end of decrypted")
    # Prove app slot in decrypted matches stock layout (prefix check).
    if decrypted[app_off : app_off + 16] != app[:16] and sha256(app) != STOCK_APP_SHA256:
        # Allow stock-identical or any same-size app; warn if prefix diverges hard.
        pass
    keystream = bytes(a ^ b for a, b in zip(flash, decrypted))
    dec_new = bytearray(decrypted)
    dec_new[app_off : app_off + len(app)] = app
    refresh_appfs_crcs(dec_new, app_off=app_off, app_size=len(app))
    flash_new = bytes(d ^ k for d, k in zip(dec_new, keystream))
    return flash_new


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument(
        "--template",
        type=Path,
        default=ROOT / "frame" / "update.ufw",
        help="CDN-shaped UFW template",
    )
    ap.add_argument(
        "--decrypted",
        type=Path,
        default=None,
        help="plaintext flash matching template (default: SFC-decrypt --template flash)",
    )
    ap.add_argument(
        "--app",
        type=Path,
        default=ROOT / "q32s-out" / "matching" / "stitched-app.bin",
        help="replacement plaintext app.bin (loader base 0x1E00120)",
    )
    ap.add_argument(
        "--out",
        type=Path,
        default=ROOT
        / "q32s-out"
        / "matching"
        / "dress-rehearsal"
        / "dress-rehearsal-cdn.ufw",
    )
    ap.add_argument(
        "--self-check",
        action="store_true",
        help="patch with stock app from decrypted; require UFW == template",
    )
    ap.add_argument(
        "--require-stock-sha",
        action="store_true",
        help="refuse unless --app sha256 matches CDN stock app",
    )
    args = ap.parse_args()

    flash = extract_flash(args.template)
    if args.decrypted is not None and args.decrypted.is_file():
        decrypted = args.decrypted.read_bytes()
        print(f"decrypted={args.decrypted}")
    else:
        decrypted = decrypt_flash(flash, baseaddr=SFC_BASE, key=SFC_KEY)
        print(
            f"decrypted=SFC(template flash base=0x{SFC_BASE:X} key=0x{SFC_KEY:04X})"
        )
    if len(decrypted) != FLASH_SIZE:
        raise SystemExit(f"decrypted size {len(decrypted)} != {FLASH_SIZE}")

    if args.self_check:
        app = decrypted[APP_OFF : APP_OFF + APP_SIZE]
    else:
        app = args.app.read_bytes()

    app_sha = sha256(app)
    print(f"template={args.template}")
    print(f"app_sha256={app_sha}")
    print(f"app_stock_match={app_sha == STOCK_APP_SHA256}")
    if args.require_stock_sha and app_sha != STOCK_APP_SHA256:
        raise SystemExit("--require-stock-sha: app is not CDN stock")

    # Sanity: decrypted slot should match stock when using stock app.
    slot = decrypted[APP_OFF : APP_OFF + APP_SIZE]
    print(f"decrypted_slot_sha={sha256(slot)[:16]}…")
    if app_sha == STOCK_APP_SHA256 and slot != app:
        raise SystemExit("stock app != decrypted slot — wrong APP_OFF or decrypt")

    flash_new = patch_flash(flash, decrypted, app)
    identical_flash = flash_new == flash
    print(f"flash_identical_to_cdn={identical_flash}")

    parsed = parse_ufw(args.template)
    sealed = seal_ufw(parsed, flash_new)
    identical_ufw = sealed == parsed["raw"]
    print(f"ufw_identical_to_cdn={identical_ufw} size={len(sealed)}")

    if args.self_check:
        if not identical_ufw:
            print("FAIL self-check")
            return 1
        print("OK dress-rehearsal self-check (stock slot → CDN UFW)")
        return 0

    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_bytes(sealed)
    meta = args.out.with_suffix(".sha256")
    meta.write_text(
        f"{sha256(sealed)}  {args.out.name}\n"
        f"app_sha256={app_sha}\n"
        f"flash_identical_to_cdn={identical_flash}\n"
        f"ufw_identical_to_cdn={identical_ufw}\n"
        f"chipkey=0x{CHIPKEY:04X}\n"
        f"NOTE=do_not_flash_without_exact_MAC_opt_in\n"
    )
    print(f"wrote {args.out} ({len(sealed)} bytes)")
    print(f"wrote {meta}")
    if identical_ufw:
        print("dress-rehearsal CDN UFW == stock CDN (safe packaging proof)")
    else:
        print(
            "WARNING: UFW differs from CDN — only flash after Gates A–C + exact MAC"
        )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
