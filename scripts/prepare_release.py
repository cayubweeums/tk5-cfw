#!/usr/bin/env python3
"""Sync VERSION + firmware.json tip for a semantic-release version.

Firmware channel versions stay two-part when patch is 0 (1.23.0 → 1.23)
so HA/deviceInfo stay aligned with YCBT-style X.Y strings. Patch bumps
keep the third component (1.23.1).

Builds the tip UFW via scripts/ci_build_release_ufw.py (no committed .ufw).
"""
from __future__ import annotations

import hashlib
import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def channel_version(semver: str) -> str:
    parts = semver.split(".")
    if len(parts) == 3 and parts[2] == "0":
        return f"{parts[0]}.{parts[1]}"
    return semver


def build_tip_ufw(tip: str, out: Path) -> None:
    script = ROOT / "scripts" / "ci_build_release_ufw.py"
    if not script.is_file():
        print(f"FAIL: missing {script}", file=sys.stderr)
        raise SystemExit(1)
    out.parent.mkdir(parents=True, exist_ok=True)
    cmd = [sys.executable, str(script), "--version", tip, "--out", str(out)]
    print("+", " ".join(cmd), flush=True)
    subprocess.check_call(cmd, cwd=str(ROOT))


def main() -> int:
    if len(sys.argv) != 2:
        print("usage: prepare_release.py <semver>", file=sys.stderr)
        return 2
    semver = sys.argv[1].lstrip("v")
    tip = channel_version(semver)

    (ROOT / "VERSION").write_text(tip + "\n", encoding="utf-8")

    pkg_path = ROOT / "package.json"
    pkg = json.loads(pkg_path.read_text(encoding="utf-8"))
    pkg["version"] = semver
    pkg_path.write_text(json.dumps(pkg, indent=2) + "\n", encoding="utf-8")

    dist = ROOT / "dist"
    new_ufw = dist / f"tk5-cfw-{tip}.ufw"
    build_tip_ufw(tip, new_ufw)
    if not new_ufw.is_file():
        print(f"FAIL: ci_build did not produce {new_ufw}", file=sys.stderr)
        return 1

    blob = new_ufw.read_bytes()
    sha = hashlib.sha256(blob).hexdigest()
    (dist / f"{new_ufw.name}.sha256").write_text(sha + "\n", encoding="utf-8")

    index_path = ROOT / "firmware.json"
    index = json.loads(index_path.read_text(encoding="utf-8"))
    url = (
        f"https://github.com/cayubweeums/tk5-cfw/releases/download/v{semver}/"
        f"{new_ufw.name}"
    )
    tip_entry = {
        "version": tip,
        "channel": "stable",
        "ufw_url": url,
        "ufw_sha256": sha,
        "size": len(blob),
        "notes": f"Release v{semver} (see CHANGELOG.md).",
        "features": index["releases"][0].get("features", []) if index.get("releases") else [],
        "min_battery_pct": 30,
    }
    # Keep tip first; drop duplicate same version.
    rest = [r for r in index.get("releases", []) if r.get("version") != tip]
    index["releases"] = [tip_entry, *rest]
    index_path.write_text(json.dumps(index, indent=2) + "\n", encoding="utf-8")
    print(f"OK tip={tip} semver={semver} sha={sha[:12]}… size={len(blob)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
