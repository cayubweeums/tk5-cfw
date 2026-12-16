"""Pytest path bootstrap + ensure tip UFW exists for brick-prevention tests."""
from __future__ import annotations

import json
import subprocess
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[1]
LOCAL_AUTH = ROOT / "local-auth"
SCRIPTS = ROOT / "scripts"

for p in (str(LOCAL_AUTH), str(SCRIPTS), str(ROOT)):
    if p not in sys.path:
        sys.path.insert(0, p)


def tip_version() -> str:
    data = json.loads((ROOT / "firmware.json").read_text(encoding="utf-8"))
    return data["releases"][0]["version"]


def tip_ufw_path() -> Path:
    return ROOT / "dist" / f"tk5-cfw-{tip_version()}.ufw"


def ensure_tip_ufw() -> Path:
    """Return tip dist UFW, building via ci_build_release_ufw when missing."""
    out = tip_ufw_path()
    if out.is_file():
        return out
    script = SCRIPTS / "ci_build_release_ufw.py"
    if not script.is_file():
        pytest.skip(
            f"missing tip UFW {out.name} and {script.name} "
            "(sibling CI build script required)"
        )
    out.parent.mkdir(parents=True, exist_ok=True)
    subprocess.check_call(
        [sys.executable, str(script), "--version", tip_version(), "--out", str(out)],
        cwd=str(ROOT),
    )
    if not out.is_file():
        pytest.fail(f"ci_build_release_ufw did not produce {out}")
    return out


@pytest.fixture(scope="session")
def tip_ufw() -> Path:
    return ensure_tip_ufw()
