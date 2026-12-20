#!/usr/bin/env python3
"""CI/desk: rebuild mid_sleep tip UFW from tip template + relocatable C wrap.

Default flow (no flash):
  1) resolve tip-shaped template UFW
  2) SFC-decrypt type-0 flash (base 0x2000 / key 0x2F1B)
  3) build app.bin via tools/build_app_elf.py (asm/reloc + Phase 3 REPLACE C)
  4) reseal via dress_rehearsal keystream into template → dist/tk5-cfw-{ver}.ufw

Legacy cave path remains behind --legacy-cave-intent (stitch + patch_intent).
Proves tip rebuild when output sha == TIP_UFW_SHA256.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import sys
import tempfile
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
from sfc_flash import SFC_BASE, SFC_KEY, decrypt_flash  # noqa: E402
from ufw_cdn_shape import parse_ufw, seal_ufw  # noqa: E402

TIP_UFW_SHA256 = (
    "885b127ab7850df817c6e3637a3de47d86a0de9a7e02f405df98319d6dbd00f5"
)
TIP_UFW_SIZE = 534784


def sha256(b: bytes) -> str:
    return hashlib.sha256(b).hexdigest()


def parse_fw_major_minor(ver: str) -> tuple[int, int] | None:
    """Parse leading X.Y version (e.g. '1.24', 'v1.25.0', '1.20-stock') to u8 (major, minor)."""
    m = re.match(r"^v?(\d+)\.(\d+)(?:[.\-+].*)?$", ver.strip())
    if not m:
        return None
    major, minor = int(m.group(1)), int(m.group(2))
    if not (0 <= major <= 255 and 0 <= minor <= 255):
        raise ValueError(f"Firmware version {ver!r} out of u8 range (0..255)")
    return major, minor


def resolve_profile_defines(profile: str, prof: dict, ver: str, *, explicit_version: bool) -> dict:
    """Merge profile defines with --version MAJOR/MINOR (preserving stock-1.20 unless explicit)."""
    defs = dict(prof.get("defines") or {})
    if profile != "stock-1.20" or explicit_version:
        parsed = parse_fw_major_minor(ver)
        if parsed is not None:
            defs["CONFIG_TK5_FW_MAJOR"] = parsed[0]
            defs["CONFIG_TK5_FW_MINOR"] = parsed[1]
    return defs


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

    dest = Path(tempfile.gettempdir()) / f"tk5-cfw-template-{Path(url).name}"
    if not dest.is_file():
        print(f"download {url} → {dest}")
        urllib.request.urlretrieve(url, dest)  # noqa: S310 — release asset URL from firmware.json
    return dest


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--version", default=None, help="output version tag (default: VERSION)")
    ap.add_argument("--template", type=Path, default=None)
    ap.add_argument(
        "--blobs-dir",
        type=Path,
        default=None,
        help="BYO vendor blobs directory (manifest.json + uboot/cfg_tool/ota); bypasses --template",
    )
    ap.add_argument(
        "--profile",
        default="cfw-midsleep",
        help="CFW build profile from config/cfw_profiles.json (default: cfw-midsleep)",
    )
    ap.add_argument("--out", type=Path, default=None)
    ap.add_argument(
        "--app-bin",
        type=Path,
        default=None,
        help="pack a prebuilt/compiled app.bin directly (supports dynamic size)",
    )
    ap.add_argument(
        "--from-reloc",
        action="store_true",
        default=True,
        help=(
            "build app.bin from pure-C src/ + src/boot/crt0.S using --profile "
            "(default; cfw-midsleep -> CONFIG_TK5_MIDSLEEP_USERLOG=1, 1.23)"
        ),
    )
    ap.add_argument(
        "--legacy-cave-intent",
        action="store_true",
        help="use stock build + patch_intent_midsleep cave path instead of pure-C build",
    )
    ap.add_argument(
        "--require-tip-match",
        action="store_true",
        help="exit 1 unless rebuilt UFW sha == TIP_UFW_SHA256",
    )
    args = ap.parse_args()
    if args.legacy_cave_intent or args.app_bin is not None:
        args.from_reloc = False
    if args.legacy_cave_intent and args.app_bin is not None:
        raise SystemExit("--legacy-cave-intent and --app-bin are mutually exclusive")

    ver = args.version
    if ver is None:
        ver = (ROOT / "VERSION").read_text(encoding="utf-8").strip()
    out = args.out or (ROOT / "dist" / f"tk5-cfw-{ver}.ufw")

    if args.app_bin is not None:
        intent_b = args.app_bin.read_bytes()
        print(f"app_bin={args.app_bin} size={len(intent_b)} sha256={sha256(intent_b)}")
    elif args.from_reloc:
        from build_app_elf import (
            build_app,
            discover_firmware_c_sources,
            load_cfw_profile,
            resolve_q32s_bin,
        )

        prof = load_cfw_profile(args.profile)
        defs = resolve_profile_defines(
            args.profile, prof, ver, explicit_version=(args.version is not None)
        )
        q32s_bin = resolve_q32s_bin(None)
        reloc_app = out.parent / f"tk5-cfw-{ver}-reloc-app.bin"
        out.parent.mkdir(parents=True, exist_ok=True)
        # Pure-C Phase 4/5 build: firmware C modules + src/data/*.c + src/boot/crt0.S
        info = build_app(
            q32s_bin=q32s_bin,
            out_bin=reloc_app,
            c_sources=discover_firmware_c_sources(),
            c_flags=list(prof.get("c_flags") or ["-std=c11", "-Werror"]),
            defines=[f"{k}={v}" for k, v in defs.items()],
            pure_c=bool(prof.get("pure_c", True)),
        )
        intent_b = reloc_app.read_bytes()
        print(
            f"from_reloc(pure_c, profile={args.profile}, "
            f"fw={defs.get('CONFIG_TK5_FW_MAJOR')}.{defs.get('CONFIG_TK5_FW_MINOR')}) "
            f"size={info['size']} sha256={info['sha256']} "
            f"c_files={info['compiled_c_files']} "
            f"text_bytes={info['compiled_c_text_bytes']}"
        )
    else:
        from build_app_elf import build_app, resolve_q32s_bin

        q32s_bin = resolve_q32s_bin(None)
        stock_app_path = out.parent / f"tk5-cfw-{ver}-stock-app.bin"
        out.parent.mkdir(parents=True, exist_ok=True)
        build_app(q32s_bin=q32s_bin, out_bin=stock_app_path, c_sources=[])
        stock_b = stock_app_path.read_bytes()
        stock_sha = sha256(stock_b)
        print(f"stock_app_sha256={stock_sha} match={stock_sha == STOCK_APP_SHA256}")
        if stock_sha != STOCK_APP_SHA256:
            raise SystemExit("stock baseline build failed — refuse")

        intent = bytearray(stock_b)
        report = patch_app(intent, bump_version=True)
        for k, v in report.items():
            print(f"  patch {k}: {v}")
        intent_b = bytes(intent)
        intent_sha = sha256(intent_b)
        print(f"intent_app_sha256={intent_sha} match={intent_sha == INTENT_APP_SHA256}")
        if intent_sha != INTENT_APP_SHA256:
            raise SystemExit("intent patch sha mismatch — refuse")

    blobs_dir = args.blobs_dir or (
        Path(os.environ["TK5_VENDOR_BLOBS_DIR"])
        if os.environ.get("TK5_VENDOR_BLOBS_DIR")
        else None
    )
    if blobs_dir is not None:
        from pack_ufw import pack_ufw

        print(f"blobs_dir={blobs_dir} (template-free direct UFW pack)")
        sealed = pack_ufw(intent_b, blobs_dir)
        tmpl_match = False
    else:
        template = resolve_template(args.template)
        tmpl_sha = sha256(template.read_bytes())
        print(f"template={template} sha256={tmpl_sha}")

        flash = extract_flash(template)
        decrypted = decrypt_flash(flash, baseaddr=SFC_BASE, key=SFC_KEY)
        flash_new = patch_flash(flash, decrypted, intent_b, app_off=APP_OFF)
        sealed = seal_ufw(parse_ufw(template), flash_new)
        tmpl_match = sealed == template.read_bytes()

    out_sha = sha256(sealed)
    tip_match = out_sha == TIP_UFW_SHA256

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
