#!/usr/bin/env python3
"""Direct template-free JieLi AC632N CDN-shaped UFW packer for TK5 CFW.

Builds flash.bin and update.ufw directly from:
  1) Freshly compiled pure-C app.bin (zero stock app.bin bytes needed)
  2) A BYO vendor-blobs directory containing immutable JieLi/OEM non-app assets:
       - manifest.json          (container metadata + SDFILE dir attributes)
       - uboot.bin              (0x0000..0x2000 unencrypted bootloader head)
       - appfs_pad.bin          (0x2060..0x2120 SDFILE dir padding / metadata)
       - cfg_tool.bin           (718 B OEM board config blob)
       - trailing_sdfile.bin    (EXT_RESERVED + p11_code.bin chained SDFILE areas)
       - flash_tail.bin         (8 B raw flash trailer at 0x4AFF8..0x4B000)
       - entry_<idx>_<name>.bin (non-flash UFW container payloads: ota.bin,
                                 blimit.bin, script.ver, tail.bin, ...)

Two subcommands / modes:
  --extract-blobs <ufw> --blobs-dir <dir>
      One-time extraction of immutable BYO vendor blobs from an OEM/release UFW.
      Intentionally does NOT extract app.bin.
  --app <app.bin> --blobs-dir <dir> --out <out.ufw>
      Assemble flash.bin from scratch (generated app-FS directory CRCs + SFC
      encryption) and seal a packer-valid CDN-shaped .ufw with zero template UFW.

Does NOT flash hardware.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
for _p in (ROOT / "tools", ROOT / "tools" / "jl-misctools" / "firmware"):
    if str(_p) not in sys.path:
        sys.path.insert(0, str(_p))

from dress_rehearsal_ufw import (  # noqa: E402
    APP_DIR_OFF,
    APP_OFF,
    APPFS_DIR_OFF,
    CFG_ALIGN,
    CFG_DIR_OFF,
    FLASH_SIZE,
    FLASH_TAIL_OFF,
    MAX_APP_SIZE,
    _walk_trailing_chain,
    refresh_appfs_crcs,
    validate_appfs_dir_crcs,
)
from jltech.cipher import jl_enc_cipher  # noqa: E402
from jltech.crc import jl_crc16  # noqa: E402
from sfc_flash import SFC_BASE, SFC_KEY, decrypt_flash, sfc_crypt  # noqa: E402
from ufw_cdn_shape import ENT, ENT_FMT, HDR0, UFW_KEY, parse_ufw  # noqa: E402

APPFS_DIR_PAD_OFF = CFG_DIR_OFF + 32  # 0x2060..0x2120 (192 B)


def sha256(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def _safe_filename(idx: int, name: str) -> str:
    clean = "".join(ch if (ch.isalnum() or ch in "._-") else "_" for ch in name)
    return f"entry_{idx:02d}_{clean or 'unnamed'}.bin"


def extract_vendor_blobs(ufw_path: Path, blobs_dir: Path) -> dict:
    """Extract immutable BYO vendor blobs (excluding app.bin) into blobs_dir."""
    parsed = parse_ufw(ufw_path)
    raw = parsed["raw"]
    blobs_dir.mkdir(parents=True, exist_ok=True)

    flash_ent = next((e for e in parsed["entries"] if e["type"] == 0), None)
    if flash_ent is None or flash_ent["size"] != FLASH_SIZE:
        raise ValueError(f"Expected {FLASH_SIZE}-byte type-0 flash.bin in {ufw_path}")

    flash = flash_ent["data"]
    dec = decrypt_flash(flash, baseaddr=SFC_BASE, key=SFC_KEY)
    validate_appfs_dir_crcs(dec)

    # Extract uboot head (raw, unencrypted), appfs dir pad (plaintext), cfg_tool.bin,
    # trailing SDFILE chain (EXT_RESERVED + p11_code.bin), and raw 8B flash tail.
    (blobs_dir / "uboot.bin").write_bytes(flash[:APPFS_DIR_OFF])
    (blobs_dir / "appfs_pad.bin").write_bytes(dec[APPFS_DIR_PAD_OFF:APP_OFF])
    (blobs_dir / "flash_tail.bin").write_bytes(flash[FLASH_TAIL_OFF:FLASH_SIZE])

    def _dir_meta(off: int) -> dict:
        _hcrc, _dcrc, addr, length, attr, res, inv, raw_name = struct.unpack_from(
            "<HHIIBBH16s", dec, off
        )
        return {
            "addr": addr,
            "length": length,
            "attr": attr,
            "res": res,
            "inv": inv,
            "raw_name_hex": raw_name.hex(),
        }

    head_meta = _dir_meta(APPFS_DIR_OFF)
    app_meta = _dir_meta(APP_DIR_OFF)
    cfg_meta = _dir_meta(CFG_DIR_OFF)

    cfg_off = APPFS_DIR_OFF + cfg_meta["addr"]
    cfg_bytes = dec[cfg_off : cfg_off + cfg_meta["length"]]
    (blobs_dir / "cfg_tool.bin").write_bytes(cfg_bytes)

    old_head_end = APPFS_DIR_OFF + head_meta["length"]
    trailing_ents = _walk_trailing_chain(dec, old_head_end, head_meta["inv"])
    trailing_end = (
        trailing_ents[-1]["offset"] + trailing_ents[-1]["length"]
        if trailing_ents
        else old_head_end
    )
    trailing_bytes = dec[old_head_end:trailing_end]
    (blobs_dir / "trailing_sdfile.bin").write_bytes(trailing_bytes)

    # Determine inter-entry gap fill byte & preserve any non-uniform inter-entry gaps.
    occupied = bytearray(len(raw))
    occupied[0 : parsed["headersize"]] = b"\x01" * parsed["headersize"]
    ent_records = []
    for idx, e in enumerate(parsed["entries"]):
        rec = {
            "type": e["type"],
            "index": e["index"],
            "crc": e["crc"],
            "wa1": e["wa1"],
            "offset": e["offset"],
            "size": e["size"],
            "size2": e["size2"],
            "pad_hex": e["pad"].hex(),
            "name": e["name"],
            "raw_name_hex": e["raw_name"].hex(),
        }
        if e["size"]:
            occupied[e["offset"] : e["offset"] + e["size"]] = b"\x01" * e["size"]
        if e["type"] == 0:
            rec["file"] = None  # built dynamically from app.bin
        elif e["size"] > 0:
            fname = _safe_filename(idx, e["name"])
            (blobs_dir / fname).write_bytes(e["data"])
            rec["file"] = fname
        else:
            rec["file"] = None
        ent_records.append(rec)

    # Detect inter-entry gap bytes (typically all 0x00 or 0xFF; preserve any non-zero spans).
    gap_spans = []
    i = 0
    n = len(raw)
    while i < n:
        if occupied[i]:
            i += 1
            continue
        j = i
        while j < n and not occupied[j]:
            j += 1
        chunk = raw[i:j]
        if any(b != 0 for b in chunk):
            # Compact RLE if uniform byte, else hex
            if len(set(chunk)) == 1:
                gap_spans.append({"offset": i, "length": j - i, "fill": chunk[0]})
            else:
                gap_spans.append({"offset": i, "length": j - i, "hex": chunk.hex()})
        i = j

    manifest = {
        "schema_version": 1,
        "imgsize": parsed["imgsize"],
        "numents": parsed["numents"],
        "wa3": parsed["wa3"],
        "wa4": parsed["wa4"],
        "chipname_hex": parsed["chipname"].hex(),
        "headersize": parsed["headersize"],
        "sfc_base": SFC_BASE,
        "sfc_key": SFC_KEY,
        "flash_size": FLASH_SIZE,
        "flash_tail_off": FLASH_TAIL_OFF,
        "app_off": APP_OFF,
        "cfg_align": CFG_ALIGN,
        "appfs_dir": {
            "app_area_head": {
                "attr": head_meta["attr"],
                "res": head_meta["res"],
                "inv": head_meta["inv"],
                "raw_name_hex": head_meta["raw_name_hex"],
                "addr": head_meta["addr"],
            },
            "app": {
                "attr": app_meta["attr"],
                "res": app_meta["res"],
                "inv": app_meta["inv"],
                "raw_name_hex": app_meta["raw_name_hex"],
            },
            "cfg_tool": {
                "attr": cfg_meta["attr"],
                "res": cfg_meta["res"],
                "inv": cfg_meta["inv"],
                "raw_name_hex": cfg_meta["raw_name_hex"],
            },
        },
        "entries": ent_records,
        "gap_spans": gap_spans,
    }
    (blobs_dir / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    return manifest


def build_flash_bin(app_bytes: bytes, blobs_dir: Path, manifest: dict | None = None) -> bytes:
    """Assemble and SFC-encrypt a complete 307,200 B flash.bin from pure-C app.bin + vendor blobs."""
    if not app_bytes:
        raise ValueError("app.bin must be non-empty")
    if manifest is None:
        manifest = json.loads((blobs_dir / "manifest.json").read_text(encoding="utf-8"))

    uboot = (blobs_dir / "uboot.bin").read_bytes()
    appfs_pad = (blobs_dir / "appfs_pad.bin").read_bytes()
    cfg_bytes = (blobs_dir / "cfg_tool.bin").read_bytes()
    trailing_bytes = (blobs_dir / "trailing_sdfile.bin").read_bytes()
    flash_tail = (blobs_dir / "flash_tail.bin").read_bytes()

    flash_size = int(manifest.get("flash_size", FLASH_SIZE))
    tail_off = int(manifest.get("flash_tail_off", FLASH_TAIL_OFF))
    app_off = int(manifest.get("app_off", APP_OFF))
    cfg_align = int(manifest.get("cfg_align", CFG_ALIGN))
    sfc_base = int(manifest.get("sfc_base", SFC_BASE))
    sfc_key = int(manifest.get("sfc_key", SFC_KEY))

    if len(uboot) != APPFS_DIR_OFF:
        raise ValueError(f"uboot.bin size {len(uboot)} != {APPFS_DIR_OFF}")
    if len(appfs_pad) != (app_off - APPFS_DIR_PAD_OFF):
        raise ValueError(
            f"appfs_pad.bin size {len(appfs_pad)} != {app_off - APPFS_DIR_PAD_OFF}"
        )
    if len(flash_tail) != (flash_size - tail_off):
        raise ValueError(
            f"flash_tail.bin size {len(flash_tail)} != {flash_size - tail_off}"
        )

    app_end = app_off + len(app_bytes)
    cfg_off = (app_end + cfg_align - 1) & ~(cfg_align - 1)
    cfg_rel = cfg_off - APPFS_DIR_OFF
    head_end = cfg_off + len(cfg_bytes)
    head_len = cfg_rel + len(cfg_bytes)
    chain_end = head_end + len(trailing_bytes)

    if chain_end > tail_off:
        max_allowed = ((tail_off - len(trailing_bytes) - len(cfg_bytes)) & ~(cfg_align - 1)) - app_off
        raise ValueError(
            f"app.bin ({len(app_bytes)} B) overflows flash partition: "
            f"end {chain_end:#x} > limit {tail_off:#x} (max app.bin is {max_allowed} B)"
        )

    # Construct plaintext flash buffer (0xFF erased baseline)
    dec = bytearray(b"\xff" * flash_size)
    dec[:APPFS_DIR_OFF] = uboot
    dec[APPFS_DIR_PAD_OFF:app_off] = appfs_pad
    dec[app_off:app_end] = app_bytes
    dec[cfg_off:head_end] = cfg_bytes
    dec[head_end:chain_end] = trailing_bytes

    # Generate the three 32-byte SDFILE directory entries
    dmeta = manifest["appfs_dir"]
    h = dmeta["app_area_head"]
    a = dmeta["app"]
    c = dmeta["cfg_tool"]

    struct.pack_into(
        "<HHIIBBH16s",
        dec,
        APPFS_DIR_OFF,
        0,
        0,
        h["addr"],
        head_len,
        h["attr"],
        h["res"],
        h["inv"],
        bytes.fromhex(h["raw_name_hex"]),
    )
    struct.pack_into(
        "<HHIIBBH16s",
        dec,
        APP_DIR_OFF,
        0,
        0,
        app_off - APPFS_DIR_OFF,
        len(app_bytes),
        a["attr"],
        a["res"],
        a["inv"],
        bytes.fromhex(a["raw_name_hex"]),
    )
    struct.pack_into(
        "<HHIIBBH16s",
        dec,
        CFG_DIR_OFF,
        0,
        0,
        cfg_rel,
        len(cfg_bytes),
        c["attr"],
        c["res"],
        c["inv"],
        bytes.fromhex(c["raw_name_hex"]),
    )

    refresh_appfs_crcs(dec, app_off=app_off, app_size=len(app_bytes))
    validate_appfs_dir_crcs(dec)

    # SFC-encrypt the app-FS + trailing SDFILE chain; keep uboot, erased tail, and 8B trailer raw.
    flash_enc = bytearray(sfc_crypt(bytes(dec), baseaddr=sfc_base, key=sfc_key))
    flash_enc[:APPFS_DIR_OFF] = uboot
    flash_enc[chain_end:tail_off] = b"\xff" * (tail_off - chain_end)
    flash_enc[tail_off:flash_size] = flash_tail
    return bytes(flash_enc)


def pack_ufw(app_bytes: bytes, blobs_dir: Path) -> bytes:
    """Build a complete CDN-shaped .ufw directly from pure-C app.bin + vendor blobs."""
    manifest = json.loads((blobs_dir / "manifest.json").read_text(encoding="utf-8"))
    flash_bin = build_flash_bin(app_bytes, blobs_dir, manifest=manifest)

    imgsize = int(manifest["imgsize"])
    numents = int(manifest["numents"])
    headersize = int(manifest["headersize"])
    if headersize != HDR0 + numents * ENT:
        raise ValueError(f"headersize mismatch: {headersize} != {HDR0 + numents * ENT}")

    out = bytearray(imgsize)
    for span in manifest.get("gap_spans", []):
        off = int(span["offset"])
        length = int(span["length"])
        if "fill" in span:
            out[off : off + length] = bytes([int(span["fill"])]) * length
        else:
            raw_gap = bytes.fromhex(span["hex"])
            if len(raw_gap) != length:
                raise ValueError(f"gap span length mismatch at {off:#x}")
            out[off : off + length] = raw_gap

    header = bytearray(headersize)
    chip = bytes.fromhex(manifest["chipname_hex"])
    if len(chip) != 48:
        chip = (chip + b"\x00" * 48)[:48]
    struct.pack_into(
        "<HHIHHI48s",
        header,
        0,
        0,
        0,
        imgsize,
        numents,
        int(manifest["wa3"]),
        int(manifest["wa4"]),
        chip,
    )

    for idx, e in enumerate(manifest["entries"]):
        off = HDR0 + idx * ENT
        etype = int(e["type"])
        esize = int(e["size"])
        eoffset = int(e["offset"])
        if etype == 0:
            payload = flash_bin
            if len(payload) != esize:
                raise ValueError(f"flash.bin size {len(payload)} != slot {esize}")
            ecrc = jl_crc16(payload)
        elif e.get("file"):
            payload = (blobs_dir / e["file"]).read_bytes()
            if len(payload) != esize:
                raise ValueError(f"{e['file']} size {len(payload)} != slot {esize}")
            ecrc = int(e["crc"])
        else:
            payload = b""
            ecrc = int(e["crc"])

        pad = bytes.fromhex(e["pad_hex"])
        raw_name = bytes.fromhex(e["raw_name_hex"])
        struct.pack_into(
            ENT_FMT,
            header,
            off,
            etype,
            int(e["index"]),
            ecrc,
            int(e["wa1"]),
            eoffset,
            esize,
            int(e["size2"]),
            pad,
            raw_name,
        )
        if esize:
            out[eoffset : eoffset + esize] = payload

    for off in range(HDR0, headersize, ENT):
        jl_enc_cipher(header, off, ENT, key=UFW_KEY)
    listcrc = jl_crc16(header[HDR0:headersize])
    struct.pack_into("<H", header, 2, listcrc)
    hdrcrc = jl_crc16(header[2:HDR0])
    struct.pack_into("<H", header, 0, hdrcrc)
    jl_enc_cipher(header, 0, HDR0, key=UFW_KEY)

    out[0:headersize] = header
    return bytes(out)


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument(
        "--extract-blobs",
        type=Path,
        default=None,
        help="one-time extract immutable vendor blobs (excluding app.bin) from a BYO UFW",
    )
    ap.add_argument(
        "--blobs-dir",
        type=Path,
        required=True,
        help="directory holding BYO vendor blobs + manifest.json",
    )
    ap.add_argument(
        "--app",
        type=Path,
        default=None,
        help="compiled pure-C app.bin to pack (<= %d B)" % MAX_APP_SIZE,
    )
    ap.add_argument("--out", type=Path, default=None, help="output .ufw path")
    args = ap.parse_args()

    if args.extract_blobs is not None:
        manifest = extract_vendor_blobs(args.extract_blobs, args.blobs_dir)
        print(
            f"extracted vendor blobs -> {args.blobs_dir} "
            f"(entries={manifest['numents']}, imgsize={manifest['imgsize']}, app.bin omitted)"
        )
        if args.app is None:
            return 0

    if args.app is None or args.out is None:
        ap.error("--app and --out are required when packing a UFW")

    app_bytes = args.app.read_bytes()
    sealed = pack_ufw(app_bytes, args.blobs_dir)
    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_bytes(sealed)
    meta = args.out.with_suffix(args.out.suffix + ".sha256")
    out_sha = sha256(sealed)
    meta.write_text(f"{out_sha}\n", encoding="utf-8")
    print(
        f"packed {args.out} size={len(sealed)} sha256={out_sha} "
        f"(app={len(app_bytes)} B, headroom={MAX_APP_SIZE - len(app_bytes)} B)"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
