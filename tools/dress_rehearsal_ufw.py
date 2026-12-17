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
from sfc_flash import SFC_BASE, SFC_KEY, decrypt_flash, sfc_crypt  # noqa: E402
from ufw_cdn_shape import parse_ufw, seal_ufw  # noqa: E402

# TK5 1.20 CDN: plaintext app.bin lives at this offset in decrypted flash.
APPFS_DIR_OFF = 0x2000  # app_area_head (32B; UFW@9216 = 0x400 + 0x2000)
APP_DIR_OFF = 0x2020  # app.bin directory entry (32B)
CFG_DIR_OFF = 0x2040  # cfg_tool.bin directory entry (32B)
APP_OFF = 8480
APP_SIZE = 291632
CFG_ALIGN = 16  # matches stock cfg_tool.bin offset 0x49450 (rel 0x47450)
FLASH_SIZE = 307200
FLASH_TAIL_OFF = 0x4AFF8  # preserves 8B raw flash trailer at 0x4AFF8..0x4B000
STOCK_CFG_SIZE = 718
STOCK_TRAILING_CHAIN_SIZE = 0x100 + 0x1020  # EXT_RESERVED (256B) + p11_code.bin (4128B)
# Maximum app.bin size fitting before 16B-aligned cfg_tool.bin + trailing SDFILE chain + trailer:
#   max_cfg_off = (0x4AFF8 - 4384 - 718) & ~0xF = 0x49C00 (302,080)
#   MAX_APP_SIZE = 0x49C00 - 0x2120 = 0x47AE0 = 293,600 B (+1,968 B over stock 291,632 B)
MAX_APP_SIZE = (
    (FLASH_TAIL_OFF - STOCK_TRAILING_CHAIN_SIZE - STOCK_CFG_SIZE) & ~(CFG_ALIGN - 1)
) - APP_OFF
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


def _walk_trailing_chain(dec: bytes | bytearray, head_end: int, head_inv: int) -> list[dict]:
    """Walk chained SDFILE sibling areas after app_area_head (EXT_RESERVED, p11_code.bin)."""
    entries: list[dict] = []
    if head_inv & 1:
        return entries
    off = head_end
    while off + 32 <= len(dec):
        hcrc, dcrc, addr, length, attr, _res, inv, raw_name = struct.unpack_from(
            "<HHIIBBH16s", dec, off
        )
        calc_hcrc = jl_crc16(bytes(dec[off + 2 : off + 32]))
        if hcrc != calc_hcrc:
            raise ValueError(
                f"trailing SDFILE entry @{off:#x} hcrc mismatch: "
                f"stored={hcrc:#06x} calc={calc_hcrc:#06x}"
            )
        if length < 32 or off + length > len(dec) or addr < 32 or addr > length:
            raise ValueError(
                f"trailing SDFILE entry @{off:#x} invalid bounds addr={addr:#x} len={length:#x}"
            )
        calc_dcrc = jl_crc16(bytes(dec[off + addr : off + length]))
        if dcrc != calc_dcrc:
            raise ValueError(
                f"trailing SDFILE entry @{off:#x} dcrc mismatch: "
                f"stored={dcrc:#06x} calc={calc_dcrc:#06x}"
            )
        name = raw_name.split(b"\x00", 1)[0].decode("ascii", errors="replace")
        entries.append(
            {
                "name": name,
                "offset": off,
                "addr": addr,
                "length": length,
                "attr": attr,
                "inv": inv,
                "hcrc": hcrc,
                "dcrc": dcrc,
            }
        )
        off += length
        if inv & 1:
            return entries
    raise ValueError(f"unterminated SDFILE chain past {off:#x}")


def validate_appfs_dir_crcs(dec: bytes | bytearray) -> dict:
    """Validate app-FS directory CRCs at 0x2000 (app_area_head), 0x2020 (app.bin),
    0x2040 (cfg_tool.bin), and any trailing chained SDFILE entries (EXT_RESERVED, p11_code.bin).
    """
    if len(dec) < APP_OFF:
        raise ValueError(f"decrypted flash too short: {len(dec)}")

    head_hcrc, head_dcrc, head_addr, head_len, _hattr, _hres, head_inv, _hname = (
        struct.unpack_from("<HHIIBBH16s", dec, APPFS_DIR_OFF)
    )
    calc_head_hcrc = jl_crc16(bytes(dec[APPFS_DIR_OFF + 2 : APPFS_DIR_OFF + 32]))
    if head_hcrc != calc_head_hcrc:
        raise ValueError(
            f"app_area_head hcrc mismatch: stored={head_hcrc:#06x} calc={calc_head_hcrc:#06x}"
        )
    if head_len <= 32 or APPFS_DIR_OFF + head_len > len(dec):
        raise ValueError(f"unexpected app_area_head len={head_len}")
    head_end = APPFS_DIR_OFF + head_len
    calc_head_dcrc = jl_crc16(bytes(dec[APP_DIR_OFF:head_end]))
    if head_dcrc != calc_head_dcrc:
        raise ValueError(
            f"app_area_head dcrc mismatch: stored={head_dcrc:#06x} calc={calc_head_dcrc:#06x}"
        )

    app_hcrc, app_dcrc, app_rel, app_len = struct.unpack_from("<HHII", dec, APP_DIR_OFF)
    calc_app_hcrc = jl_crc16(bytes(dec[APP_DIR_OFF + 2 : APP_DIR_OFF + 32]))
    if app_hcrc != calc_app_hcrc:
        raise ValueError(
            f"app.bin hcrc mismatch: stored={app_hcrc:#06x} calc={calc_app_hcrc:#06x}"
        )
    app_off = APPFS_DIR_OFF + app_rel
    if app_len == 0 or app_off + app_len > head_end:
        raise ValueError(
            f"app.bin bounds invalid: off={app_off:#x} len={app_len} head_end={head_end:#x}"
        )
    calc_app_dcrc = jl_crc16(bytes(dec[app_off : app_off + app_len]))
    if app_dcrc != calc_app_dcrc:
        raise ValueError(
            f"app.bin dcrc mismatch: stored={app_dcrc:#06x} calc={calc_app_dcrc:#06x}"
        )

    cfg_hcrc, cfg_dcrc, cfg_rel, cfg_len = struct.unpack_from("<HHII", dec, CFG_DIR_OFF)
    calc_cfg_hcrc = jl_crc16(bytes(dec[CFG_DIR_OFF + 2 : CFG_DIR_OFF + 32]))
    if cfg_hcrc != calc_cfg_hcrc:
        raise ValueError(
            f"cfg_tool.bin hcrc mismatch: stored={cfg_hcrc:#06x} calc={calc_cfg_hcrc:#06x}"
        )
    cfg_off = APPFS_DIR_OFF + cfg_rel
    if cfg_off < app_off + app_len or cfg_off + cfg_len > head_end:
        raise ValueError(
            f"cfg_tool.bin bounds invalid: off={cfg_off:#x} len={cfg_len} "
            f"app_end={app_off + app_len:#x} head_end={head_end:#x}"
        )
    calc_cfg_dcrc = jl_crc16(bytes(dec[cfg_off : cfg_off + cfg_len]))
    if cfg_dcrc != calc_cfg_dcrc:
        raise ValueError(
            f"cfg_tool.bin dcrc mismatch: stored={cfg_dcrc:#06x} calc={calc_cfg_dcrc:#06x}"
        )

    trailing = _walk_trailing_chain(dec, head_end, head_inv)
    return {
        "app_area_head": {
            "offset": APPFS_DIR_OFF,
            "addr": head_addr,
            "length": head_len,
            "end": head_end,
            "hcrc": head_hcrc,
            "dcrc": head_dcrc,
        },
        "app": {
            "rel_addr": app_rel,
            "offset": app_off,
            "length": app_len,
            "hcrc": app_hcrc,
            "dcrc": app_dcrc,
        },
        "cfg_tool": {
            "rel_addr": cfg_rel,
            "offset": cfg_off,
            "length": cfg_len,
            "hcrc": cfg_hcrc,
            "dcrc": cfg_dcrc,
        },
        "trailing": trailing,
    }


def refresh_appfs_crcs(
    dec: bytearray, app_off: int = APP_OFF, app_size: int | None = None
) -> None:
    """Recompute JieLi app-FS directory CRCs at 0x2020 (app.bin), 0x2040 (cfg_tool.bin),
    and 0x2000 (app_area_head).
    """
    app_addr, stored_app_len = struct.unpack_from("<II", dec, APP_DIR_OFF + 4)
    if app_size is None:
        app_size = stored_app_len
    if APPFS_DIR_OFF + app_addr != app_off or stored_app_len != app_size:
        raise ValueError(
            f"unexpected app.bin dir entry addr={app_addr:#x} len={stored_app_len} "
            f"(want off={app_off:#x} len={app_size})"
        )
    app_dcrc = jl_crc16(bytes(dec[app_off : app_off + app_size]))
    struct.pack_into("<H", dec, APP_DIR_OFF + 2, app_dcrc)
    app_hcrc = jl_crc16(bytes(dec[APP_DIR_OFF + 2 : APP_DIR_OFF + 32]))
    struct.pack_into("<H", dec, APP_DIR_OFF, app_hcrc)

    cfg_addr, cfg_len = struct.unpack_from("<II", dec, CFG_DIR_OFF + 4)
    cfg_off = APPFS_DIR_OFF + cfg_addr
    if cfg_off < app_off + app_size or cfg_off + cfg_len > len(dec):
        raise ValueError(
            f"unexpected cfg_tool.bin dir entry addr={cfg_addr:#x} len={cfg_len}"
        )
    cfg_dcrc = jl_crc16(bytes(dec[cfg_off : cfg_off + cfg_len]))
    struct.pack_into("<H", dec, CFG_DIR_OFF + 2, cfg_dcrc)
    cfg_hcrc = jl_crc16(bytes(dec[CFG_DIR_OFF + 2 : CFG_DIR_OFF + 32]))
    struct.pack_into("<H", dec, CFG_DIR_OFF, cfg_hcrc)

    _, head_len = struct.unpack_from("<II", dec, APPFS_DIR_OFF + 4)
    if head_len <= 32 or APPFS_DIR_OFF + head_len > len(dec):
        raise ValueError(f"unexpected app_area_head len={head_len}")
    head_dcrc = jl_crc16(bytes(dec[APP_DIR_OFF : APPFS_DIR_OFF + head_len]))
    struct.pack_into("<H", dec, APPFS_DIR_OFF + 2, head_dcrc)
    head_hcrc = jl_crc16(bytes(dec[APPFS_DIR_OFF + 2 : APPFS_DIR_OFF + 32]))
    struct.pack_into("<H", dec, APPFS_DIR_OFF, head_hcrc)


def patch_flash(
    flash: bytes, decrypted: bytes, app: bytes, app_off: int = APP_OFF
) -> bytes:
    if len(flash) != len(decrypted):
        raise ValueError(
            f"flash {len(flash)} != decrypted {len(decrypted)}"
        )
    if len(app) == 0:
        raise ValueError("app.bin must be non-empty")

    # Stock-size fast path: preserve exact byte-identical CDN/tip UFW round-trip.
    if len(app) == APP_SIZE and app_off == APP_OFF:
        if app_off + len(app) > len(decrypted):
            raise ValueError("app past end of decrypted")
        keystream = bytes(a ^ b for a, b in zip(flash, decrypted))
        dec_new = bytearray(decrypted)
        dec_new[app_off : app_off + len(app)] = app
        refresh_appfs_crcs(dec_new, app_off=app_off, app_size=len(app))
        return bytes(d ^ k for d, k in zip(dec_new, keystream))

    # Dynamic-size path: relocate cfg_tool.bin (16B-aligned after app.bin) and
    # any chained trailing SDFILE entries (EXT_RESERVED + p11_code.bin).
    _, _, _, old_head_len, _, _, old_head_inv = struct.unpack_from(
        "<HHIIBBH", decrypted, APPFS_DIR_OFF
    )
    old_head_end = APPFS_DIR_OFF + old_head_len
    trailing_ents = _walk_trailing_chain(decrypted, old_head_end, old_head_inv)
    trailing_end = (
        trailing_ents[-1]["offset"] + trailing_ents[-1]["length"]
        if trailing_ents
        else old_head_end
    )
    trailing_blob = bytes(decrypted[old_head_end:trailing_end])

    _, _, old_cfg_rel, cfg_len = struct.unpack_from("<HHII", decrypted, CFG_DIR_OFF)
    old_cfg_off = APPFS_DIR_OFF + old_cfg_rel
    if old_cfg_off + cfg_len > len(decrypted):
        raise ValueError(
            f"existing cfg_tool.bin out of range: off={old_cfg_off:#x} len={cfg_len}"
        )
    cfg_bytes = bytes(decrypted[old_cfg_off : old_cfg_off + cfg_len])

    app_end = app_off + len(app)
    new_cfg_off = (app_end + CFG_ALIGN - 1) & ~(CFG_ALIGN - 1)
    new_cfg_rel = new_cfg_off - APPFS_DIR_OFF
    new_head_end = new_cfg_off + cfg_len
    new_head_len = new_cfg_rel + cfg_len
    new_chain_end = new_head_end + len(trailing_blob)

    limit = FLASH_TAIL_OFF if len(decrypted) == FLASH_SIZE else len(decrypted)
    if new_chain_end > limit:
        max_allowed = (
            (limit - len(trailing_blob) - cfg_len) & ~(CFG_ALIGN - 1)
        ) - app_off
        raise ValueError(
            f"app.bin ({len(app)} B) overflows flash partition: "
            f"app+pad+cfg_tool+trailing ends at {new_chain_end:#x} > limit {limit:#x} "
            f"(max app.bin is {max_allowed} B)"
        )

    dec_new = bytearray(decrypted)
    dec_new[app_off:app_end] = app
    dec_new[app_end:new_cfg_off] = b"\xff" * (new_cfg_off - app_end)
    dec_new[new_cfg_off:new_head_end] = cfg_bytes
    dec_new[new_head_end:new_chain_end] = trailing_blob
    dec_new[new_chain_end:limit] = b"\xff" * (limit - new_chain_end)

    # Update dir[1] (app.bin), dir[2] (cfg_tool.bin), and dir[0] (app_area_head).
    struct.pack_into("<II", dec_new, APP_DIR_OFF + 4, app_off - APPFS_DIR_OFF, len(app))
    struct.pack_into("<II", dec_new, CFG_DIR_OFF + 4, new_cfg_rel, cfg_len)
    struct.pack_into("<I", dec_new, APPFS_DIR_OFF + 8, new_head_len)
    refresh_appfs_crcs(dec_new, app_off=app_off, app_size=len(app))

    # Re-encrypt via SFC cipher; keep unencrypted uboot head, raw 0xFF erased tail,
    # and the 8B raw flash trailer intact (matching stock flash.bin structure).
    flash_new = bytearray(sfc_crypt(bytes(dec_new), baseaddr=SFC_BASE, key=SFC_KEY))
    flash_new[:APPFS_DIR_OFF] = flash[:APPFS_DIR_OFF]
    flash_new[new_chain_end:limit] = b"\xff" * (limit - new_chain_end)
    if limit < len(flash):
        flash_new[limit:] = flash[limit:]
    return bytes(flash_new)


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
