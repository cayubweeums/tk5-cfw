#!/usr/bin/env python3
"""Phase 2: assemble-owned INCLUDE_ASM tree → stitched app.bin → CDN-shaped UFW.

Soft/desk only — does not flash.

Steps:
  1) stitch_matching_appbin.py  (asm/ FUN_*.s → stitched-app.bin)
  2) dress_rehearsal_ufw.py     (stitched app → CDN UFW)

Stock-identical tree must yield app sha 428bf51f… and UFW cmp==frame/update.ufw.
"""
from __future__ import annotations

import argparse
import hashlib
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
STOCK_APP = "428bf51fa54bcf15f3beabe10f2111f17740ff6c47a4c82a318368d7565f7a56"
_VENV_PY = ROOT / "tools/venv/bin/python3"
PY = str(_VENV_PY if _VENV_PY.is_file() else Path(sys.executable))


def sha256(p: Path) -> str:
    return hashlib.sha256(p.read_bytes()).hexdigest()


def run(cmd: list[str]) -> None:
    print("+", " ".join(cmd), flush=True)
    subprocess.check_call(cmd, cwd=ROOT)


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--skip-stitch", action="store_true")
    ap.add_argument(
        "--skip-verify-kind-c",
        action="store_true",
        help="skip tools/verify_matching_kind_c.py before stitch",
    )
    ap.add_argument(
        "--out",
        type=Path,
        default=ROOT / "q32s-out/matching/dress-rehearsal/from-tree-cdn.ufw",
    )
    args = ap.parse_args()

    if not args.skip_verify_kind_c:
        run([PY, str(ROOT / "tools/verify_matching_kind_c.py")])

    stitch = ROOT / "q32s-out/matching/stitched-app.bin"
    if not args.skip_stitch:
        run([PY, str(ROOT / "tools/stitch_matching_appbin.py")])
    if not stitch.is_file():
        raise SystemExit(f"missing {stitch}")
    app_sha = sha256(stitch)
    print(f"stitched-app.bin sha256={app_sha}")

    args.out.parent.mkdir(parents=True, exist_ok=True)
    run(
        [
            PY,
            str(ROOT / "tools/dress_rehearsal_ufw.py"),
            "--app",
            str(stitch),
            "--out",
            str(args.out),
        ]
    )
    ufw_sha = sha256(args.out)
    cdn = ROOT / "frame/update.ufw"
    cdn_sha = sha256(cdn) if cdn.is_file() else None
    identical_cdn = cdn.is_file() and args.out.read_bytes() == cdn.read_bytes()
    report = {
        "stitched_app_sha256": app_sha,
        "stock_app_match": app_sha == STOCK_APP,
        "ufw_out": str(args.out),
        "ufw_sha256": ufw_sha,
        "cdn_sha256": cdn_sha,
        "ufw_byte_identical_to_cdn": identical_cdn,
    }
    out_json = ROOT / "q32s-out/matching/from-tree-build-report.json"
    out_json.write_text(__import__("json").dumps(report, indent=2) + "\n")
    print(report)
    print(f"wrote {out_json}")
    if app_sha != STOCK_APP:
        print("NOTE: stitched app diverges from stock CDN app — expected for intentional CFW")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
