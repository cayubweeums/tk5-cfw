#!/usr/bin/env python3
"""CDN-shaped UFW round-trip / reseal.

Parses a JieLi UFW (SmartHealth CDN update.ufw layout), optionally replaces
the type-0 flash.bin payload, and re-seals directory + CRC + ENC header.

CRC order matches jl-misctools fwunpack_newfw.load_ufw_now:
  - list CRC is over *encrypted* entry blocks
  - header CRC is over descrambled bytes [2:0x40]

Self-check: resealing CDN with its own flash.bin must be byte-identical.
Does not flash a device.
"""
from __future__ import annotations

import argparse
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
FWDIR = ROOT / "tools" / "jl-misctools" / "firmware"
sys.path.insert(0, str(FWDIR))

from jltech.cipher import jl_enc_cipher  # noqa: E402
from jltech.crc import jl_crc16  # noqa: E402
from jltech.utils import nulltermstr  # noqa: E402

UFW_KEY = 0xFFFF
HDR0 = 0x40
ENT = 0x50
ENT_FMT = "<HHHHIII44s16s"  # 80 bytes; 44s = pad, 16s = name


def parse_ufw(path: Path) -> dict:
    data = bytearray(path.read_bytes())
    peek = bytearray(data[:HDR0])
    jl_enc_cipher(peek, 0, HDR0, key=UFW_KEY)
    hdrcrc, listcrc, imgsize, numents, wa3, wa4, chipname = struct.unpack_from(
        "<HHIHHI48s", peek, 0
    )
    if jl_crc16(peek[2:HDR0]) != hdrcrc:
        raise ValueError("UFW header CRC mismatch")
    headersize = HDR0 + numents * ENT
    if len(data) < headersize:
        raise ValueError(f"header truncated: have {len(data)} need {headersize}")
    # list CRC is over still-encrypted entry bytes
    if jl_crc16(data[HDR0:headersize]) != listcrc:
        raise ValueError("UFW list CRC mismatch")

    header = bytearray(data[:headersize])
    jl_enc_cipher(header, 0, HDR0, key=UFW_KEY)
    entries = []
    for off in range(HDR0, headersize, ENT):
        jl_enc_cipher(header, off, ENT, key=UFW_KEY)
        etype, eindex, edcrc, ewa1, eoffset, esize, esize2, epad, ename = (
            struct.unpack_from(ENT_FMT, header, off)
        )
        name = nulltermstr(ename, "ascii")
        blob = bytes(data[eoffset : eoffset + esize]) if esize else b""
        entries.append(
            {
                "type": etype,
                "index": eindex,
                "crc": edcrc,
                "wa1": ewa1,
                "offset": eoffset,
                "size": esize,
                "size2": esize2,
                "pad": epad,
                "name": name,
                "raw_name": ename,
                "data": blob,
            }
        )
    return {
        "path": path,
        "imgsize": imgsize,
        "numents": numents,
        "wa3": wa3,
        "wa4": wa4,
        "chipname": chipname,
        "headersize": headersize,
        "entries": entries,
        "raw": bytes(data),
    }


def seal_ufw(parsed: dict, flash_bin: bytes | None = None) -> bytes:
    """Rebuild UFW bytes. If flash_bin given, replace type-0 entry payload."""
    entries = [dict(e) for e in parsed["entries"]]
    if flash_bin is not None:
        hit = next((e for e in entries if e["type"] == 0), None)
        if hit is None:
            raise ValueError("no type-0 flash.bin entry")
        if len(flash_bin) != hit["size"]:
            raise ValueError(
                f"flash.bin size {len(flash_bin)} != CDN slot {hit['size']}"
            )
        hit["data"] = bytes(flash_bin)
        hit["_crc_refresh"] = True

    # Start from original bytes so inter-entry gaps stay intact.
    out = bytearray(parsed["raw"])
    if len(out) != parsed["imgsize"]:
        raise ValueError("raw size != imgsize")
    headersize = parsed["headersize"]
    header = bytearray(headersize)

    chip = parsed["chipname"]
    if isinstance(chip, str):
        chip = chip.encode("ascii")
    chip = (chip + b"\x00" * 48)[:48]

    struct.pack_into(
        "<HHIHHI48s",
        header,
        0,
        0,
        0,
        parsed["imgsize"],
        parsed["numents"],
        parsed["wa3"],
        parsed["wa4"],
        chip,
    )

    for i, e in enumerate(entries):
        off = HDR0 + i * ENT
        # CDN stores some entry CRCs that are not jl_crc16(payload); keep
        # original unless this entry's data was replaced (flash.bin path).
        if e.get("_crc_refresh"):
            e["crc"] = jl_crc16(e["data"]) if e["size"] else 0
        crc = e["crc"]
        pad = e.get("pad") or (b"\x00" * 44)
        if len(pad) != 44:
            pad = (pad + b"\x00" * 44)[:44]
        name = e.get("raw_name")
        if not isinstance(name, (bytes, bytearray)) or len(name) != 16:
            nb = e["name"].encode("ascii")[:16]
            name = nb + b"\x00" * (16 - len(nb))
        struct.pack_into(
            ENT_FMT,
            header,
            off,
            e["type"],
            e["index"],
            crc,
            e["wa1"],
            e["offset"],
            e["size"],
            e["size2"],
            pad,
            name,
        )
        if e["size"]:
            end = e["offset"] + e["size"]
            if end > len(out):
                raise ValueError(f"entry {e['name']} past imgsize")
            out[e["offset"] : end] = e["data"]

    # Scramble each entry first; list CRC covers encrypted entry bytes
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
        "--template",
        type=Path,
        default=ROOT / "frame" / "update.ufw",
        help="CDN-shaped UFW to clone directory from",
    )
    ap.add_argument(
        "--flash-bin",
        type=Path,
        help="optional replacement flash.bin (same size as template slot)",
    )
    ap.add_argument("--out", type=Path, help="write resealed UFW here")
    ap.add_argument(
        "--self-check",
        action="store_true",
        help="reseal template with its own flash; require byte-identical",
    )
    args = ap.parse_args()

    parsed = parse_ufw(args.template)
    flash = args.flash_bin.read_bytes() if args.flash_bin else None
    sealed = seal_ufw(parsed, flash)

    if args.self_check:
        ok = sealed == parsed["raw"]
        print(
            f"template={args.template} size={len(parsed['raw'])} ents={parsed['numents']}"
        )
        print(f"sealed_size={len(sealed)} identical={ok}")
        if not ok:
            n = min(len(sealed), len(parsed["raw"]))
            first = next((i for i in range(n) if sealed[i] != parsed["raw"][i]), None)
            print(f"first_diff={first}")
            return 1
        print("OK CDN UFW round-trip")
        return 0

    if args.out:
        args.out.parent.mkdir(parents=True, exist_ok=True)
        args.out.write_bytes(sealed)
        print(f"wrote {args.out} ({len(sealed)} bytes)")
    else:
        print(f"sealed {len(sealed)} bytes (pass --out to write)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
