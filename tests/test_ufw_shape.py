"""CDN-shaped UFW parse smoke — refuse releasing a corrupt tip asset."""
from __future__ import annotations

import json
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[1]


def test_tip_ufw_size_and_nonempty() -> None:
    data = json.loads((ROOT / "firmware.json").read_text(encoding="utf-8"))
    tip = data["releases"][0]
    ufw = ROOT / "dist" / f"tk5-cfw-{tip['version']}.ufw"
    assert ufw.is_file()
    blob = ufw.read_bytes()
    assert len(blob) == tip["size"]
    assert len(blob) > 100_000  # CDN-shaped ~535 KiB; refuse tiny stubs


def test_tip_ufw_parses_cdn_layout() -> None:
    pytest.importorskip("crcmod")
    sys.path.insert(0, str(ROOT / "tools"))
    sys.path.insert(0, str(ROOT / "tools" / "jl-misctools" / "firmware"))
    from ufw_cdn_shape import parse_ufw  # noqa: E402

    data = json.loads((ROOT / "firmware.json").read_text(encoding="utf-8"))
    tip = data["releases"][0]["version"]
    ufw = ROOT / "dist" / f"tk5-cfw-{tip}.ufw"
    parsed = parse_ufw(ufw)
    names = {e["name"] for e in parsed["entries"]}
    assert any(e["type"] == 0 for e in parsed["entries"]), names
    assert parsed["numents"] >= 2
    assert ufw.stat().st_size == data["releases"][0]["size"]
