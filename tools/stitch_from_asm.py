#!/usr/bin/env python3
"""Pure-Python Gate A stitch: overlay asm/FUN_*.s .byte payloads onto stock app.

No q32s clang required. Stock-identical when units + asm match CDN app.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BASE = 0x1E00120
STOCK_APP_SHA = (
    "428bf51fa54bcf15f3beabe10f2111f17740ff6c47a4c82a318368d7565f7a56"
)
BYTE_RE = re.compile(r"\.byte\s+((?:0x[0-9a-fA-F]+,?\s*)+)")


def sha256(b: bytes) -> str:
    return hashlib.sha256(b).hexdigest()


def parse_asm_bytes(path: Path) -> bytes:
    out = bytearray()
    for m in BYTE_RE.finditer(path.read_text(encoding="utf-8", errors="replace")):
        for part in m.group(1).split(","):
            part = part.strip()
            if part:
                out.append(int(part, 0))
    return bytes(out)


def stitch(stock: bytes, units: list, asm_dir: Path) -> tuple[bytes, dict]:
    out = bytearray(stock)
    patched = 0
    missing = []
    size_mism = []
    for it in units:
        uid = it["id"]
        size = int(it["stock_size"])
        va = it["stock_va"]
        if isinstance(va, str):
            va = int(va, 0)
        path = asm_dir / f"{uid}.s"
        if not path.is_file():
            missing.append(uid)
            continue
        blob = parse_asm_bytes(path)
        if len(blob) != size:
            size_mism.append({"id": uid, "want": size, "got": len(blob)})
            continue
        off = va - BASE
        if off < 0 or off + size > len(out):
            size_mism.append({"id": uid, "reason": "oob"})
            continue
        out[off : off + size] = blob
        patched += 1
    report = {
        "units": len(units),
        "patched": patched,
        "missing_n": len(missing),
        "size_mism_n": len(size_mism),
        "missing_sample": missing[:10],
        "size_mism_sample": size_mism[:10],
        "out_sha256": sha256(bytes(out)),
        "stock_sha256": sha256(stock),
        "identical_to_stock": bytes(out) == stock,
    }
    return bytes(out), report


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--stock", type=Path, help="stock/base app.bin (291632 B)")
    ap.add_argument(
        "--units", type=Path, default=ROOT / "q32s-out/matching/units.json"
    )
    ap.add_argument("--asm", type=Path, default=ROOT / "asm")
    ap.add_argument(
        "--out", type=Path, default=ROOT / "q32s-out/matching/stitched-app.bin"
    )
    ap.add_argument("--require-stock", action="store_true")
    args = ap.parse_args()
    if not args.stock or not args.stock.is_file():
        print("FAIL: --stock app.bin required", file=sys.stderr)
        return 2
    stock = args.stock.read_bytes()
    if len(stock) != 291632:
        print(f"FAIL: stock size {len(stock)}", file=sys.stderr)
        return 2
    units = json.loads(args.units.read_text(encoding="utf-8"))
    app, report = stitch(stock, units, args.asm)
    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_bytes(app)
    print(report)
    print(f"wrote {args.out} sha256={report['out_sha256']}")
    if args.require_stock and report["out_sha256"] != STOCK_APP_SHA:
        print("FAIL: not stock-identical", file=sys.stderr)
        return 1
    if report["missing_n"]:
        print("WARN: missing asm units", report["missing_n"])
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
