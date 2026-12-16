#!/usr/bin/env python3
"""CI/desk: rebuild mid_sleep tip UFW from tip template + asm + intent patch.

Flow (no flash):
  1) resolve tip-shaped template UFW
  2) SFC-decrypt type-0 flash (base 0x2000 / key 0x2F1B)
  3) stitch asm/*.s onto tip app slot → restore stock units; clear wrap/fmt caves
  4) patch_intent_midsleep → tip intent app
  5) reseal via dress_rehearsal keystream into template → dist/tk5-cfw-{ver}.ufw

Proves tip rebuild when output sha == tip sha c220edb4…
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import sys
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "jl-misctools" / "firmware"))

from dress_rehearsal_ufw import APP_OFF, extract_flash, patch_flash  # noqa: E402
from patch_intent_midsleep import (  # noqa: E402
    INTENT_APP_SHA256,
    STOCK_APP_SHA256,
    clear_intent_caves,
    patch_app,
)
from sfc_flash import SFC_BASE, SFC_KEY, decrypt_flash, extract_app  # noqa: E402
from stitch_from_asm import stitch  # noqa: E402
from ufw_cdn_shape import parse_ufw, seal_ufw  # noqa: E402

TIP_UFW_SHA256 = (
    "c220edb400fc01c7c7b9b3e993a00d684a480facd61ad7a6e3079f7935d3f746"
)


def sha256(b: bytes) -> str:
    return hashlib.sha256(b).hexdigest()


def resolve_template(explicit: Path | None) -> Path:
    if explicit is not None:
        if not explicit.is_file():
            raise SystemExit(f"--template missing: {explicit}")
        return explicit

    env = os.environ.get("TK5_UFW_TEMPLATE")
    if env:
        p = Path(env)
        if p.is_file():
            return p
        raise SystemExit(f"TK5_UFW_TEMPLATE missing: {p}")

    # Prefer local tip assets (same bytes as published tip).
    for name in ("tk5-cfw-1.22.ufw", "tk5-cfw-1.22.1.ufw"):
        local = ROOT / "dist" / name
        if local.is_file():
            return local

    # Download from firmware.json tip ufw_url (or v1.22).
    index_path = ROOT / "firmware.json"
    url = None
    if index_path.is_file():
        index = json.loads(index_path.read_text(encoding="utf-8"))
        releases = index.get("releases") or []
        for want in ("1.22", "1.22.1"):
            hit = next((r for r in releases if r.get("version") == want), None)
            if hit and hit.get("ufw_url"):
                url = hit["ufw_url"]
                break
        if url is None and releases:
            url = releases[0].get("ufw_url")
    if not url:
        raise SystemExit("no template: pass --template or place dist/tk5-cfw-*.ufw")

    dest = ROOT / "dist" / Path(url).name
    dest.parent.mkdir(parents=True, exist_ok=True)
    print(f"download {url} → {dest}")
    urllib.request.urlretrieve(url, dest)  # noqa: S310 — release asset URL from firmware.json
    return dest


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--version", default=None, help="output version tag (default: VERSION)")
    ap.add_argument("--template", type=Path, default=None)
    ap.add_argument("--out", type=Path, default=None)
    ap.add_argument(
        "--units", type=Path, default=ROOT / "q32s-out/matching/units.json"
    )
    ap.add_argument("--asm", type=Path, default=ROOT / "asm")
    ap.add_argument(
        "--require-tip-match",
        action="store_true",
        help="exit 1 unless rebuilt UFW sha == tip c220edb4…",
    )
    args = ap.parse_args()

    ver = args.version
    if ver is None:
        ver = (ROOT / "VERSION").read_text(encoding="utf-8").strip()
    out = args.out or (ROOT / "dist" / f"tk5-cfw-{ver}.ufw")

    template = resolve_template(args.template)
    tmpl_sha = sha256(template.read_bytes())
    print(f"template={template} sha256={tmpl_sha}")

    flash = extract_flash(template)
    decrypted = decrypt_flash(flash, baseaddr=SFC_BASE, key=SFC_KEY)
    tip_app = extract_app(decrypted)
    print(f"tip_app_sha256={sha256(tip_app)}")
    if sha256(tip_app) != INTENT_APP_SHA256:
        print(
            f"WARN: tip app sha != known intent {INTENT_APP_SHA256[:16]}…",
            file=sys.stderr,
        )

    units = json.loads(args.units.read_text(encoding="utf-8"))
    stitched, stitch_report = stitch(tip_app, units, args.asm)
    print(
        "stitch",
        {
            k: stitch_report[k]
            for k in (
                "units",
                "patched",
                "missing_n",
                "size_mism_n",
                "out_sha256",
            )
        },
    )
    if stitch_report["missing_n"] or stitch_report["size_mism_n"]:
        raise SystemExit("stitch incomplete — refuse tip rebuild")

    stock = bytearray(stitched)
    clear_intent_caves(stock)  # wrap/fmt sit outside units.json
    stock_b = bytes(stock)
    stock_sha = sha256(stock_b)
    print(f"stock_app_sha256={stock_sha} match={stock_sha == STOCK_APP_SHA256}")
    if stock_sha != STOCK_APP_SHA256:
        raise SystemExit("stock normalize failed — refuse")

    intent = bytearray(stock_b)
    report = patch_app(intent, bump_version=True)
    for k, v in report.items():
        print(f"  patch {k}: {v}")
    intent_b = bytes(intent)
    intent_sha = sha256(intent_b)
    print(f"intent_app_sha256={intent_sha} match={intent_sha == INTENT_APP_SHA256}")
    if intent_sha != INTENT_APP_SHA256:
        raise SystemExit("intent patch sha mismatch — refuse")

    flash_new = patch_flash(flash, decrypted, intent_b, app_off=APP_OFF)
    sealed = seal_ufw(parse_ufw(template), flash_new)
    out_sha = sha256(sealed)
    tip_match = out_sha == TIP_UFW_SHA256
    tmpl_match = sealed == template.read_bytes()

    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_bytes(sealed)
    meta = out.with_suffix(out.suffix + ".sha256")
    meta.write_text(f"{out_sha}\n", encoding="utf-8")
    print(f"wrote {out} size={len(sealed)} sha256={out_sha}")
    print(f"wrote {meta}")
    print(f"tip_rebuild_sha_match={tip_match}")
    print(f"template_byte_identical={tmpl_match}")

    if args.require_tip_match and not tip_match:
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
