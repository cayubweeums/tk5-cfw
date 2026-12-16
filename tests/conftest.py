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


def build_current_ufw(out: Path) -> Path:
    """Build current tree UFW into out via ci_build_release_ufw (--require-tip-match)."""
    script = SCRIPTS / "ci_build_release_ufw.py"
    if not script.is_file():
        pytest.skip(
            f"missing {script.name} (sibling CI build script required)"
        )
    out.parent.mkdir(parents=True, exist_ok=True)
    subprocess.check_call(
        [
            sys.executable,
            str(script),
            "--version",
            tip_version(),
            "--out",
            str(out),
            "--require-tip-match",
        ],
        cwd=str(ROOT),
    )
    if not out.is_file():
        pytest.fail(f"ci_build_release_ufw did not produce {out}")
    return out


@pytest.fixture(scope="session")
def tip_ufw(tmp_path_factory: pytest.TempPathFactory) -> Path:
    out = tmp_path_factory.mktemp("ufw") / f"tk5-cfw-{tip_version()}.ufw"
    return build_current_ufw(out)
