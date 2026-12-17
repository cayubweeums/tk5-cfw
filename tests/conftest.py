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


def build_current_ufw(out: Path, *, legacy_cave: bool = False) -> Path:
    """Build current tree UFW into out via ci_build_release_ufw.

    Default path is Phase 3 --from-reloc (TIP_UFW_SHA256). Pass
    legacy_cave=True to exercise stitch + patch_intent_midsleep.
    """
    script = SCRIPTS / "ci_build_release_ufw.py"
    if not script.is_file():
        pytest.skip(
            f"missing {script.name} (sibling CI build script required)"
        )
    out.parent.mkdir(parents=True, exist_ok=True)
    cmd = [
        sys.executable,
        str(script),
        "--version",
        tip_version(),
        "--out",
        str(out),
    ]
    if legacy_cave:
        cmd.append("--legacy-cave-intent")
    else:
        cmd.append("--require-tip-match")
    subprocess.check_call(cmd, cwd=str(ROOT))
    if not out.is_file():
        pytest.fail(f"ci_build_release_ufw did not produce {out}")
    return out


@pytest.fixture(scope="session")
def tip_ufw(tmp_path_factory: pytest.TempPathFactory) -> Path:
    out = tmp_path_factory.mktemp("ufw") / f"tk5-cfw-{tip_version()}.ufw"
    return build_current_ufw(out)


@pytest.fixture(scope="session")
def tip_ufw_legacy_cave(tmp_path_factory: pytest.TempPathFactory) -> Path:
    """Cave-intent tip (stock-size app) for patch_intent / packer regression tests."""
    out = tmp_path_factory.mktemp("ufw-cave") / f"tk5-cfw-{tip_version()}-cave.ufw"
    return build_current_ufw(out, legacy_cave=True)


@pytest.fixture(scope="session")
def stock_size_ufw() -> Path:
    """1.22.1 CDN-shaped UFW with stock-size (291632 B) app slot for packer tests."""
    for name in ("tk5-cfw-1.22.1.ufw", "tk5-cfw-1.22.ufw"):
        p = ROOT / "dist" / name
        if p.is_file():
            return p
    pytest.skip("missing dist/tk5-cfw-1.22.1.ufw stock-size template")
    raise AssertionError("unreachable")
