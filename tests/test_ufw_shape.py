"""CDN-shaped UFW parse smoke — refuse releasing a corrupt tip asset."""
from __future__ import annotations

import json
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[1]


def test_tip_ufw_size_and_nonempty(tip_ufw: Path) -> None:
    data = json.loads((ROOT / "firmware.json").read_text(encoding="utf-8"))
    tip = data["releases"][0]
    assert tip_ufw.is_file()
    blob = tip_ufw.read_bytes()
    assert len(blob) == tip["size"]
    assert len(blob) > 100_000  # CDN-shaped ~535 KiB; refuse tiny stubs


def test_tip_ufw_parses_cdn_layout(tip_ufw: Path) -> None:
    pytest.importorskip("crcmod")
    sys.path.insert(0, str(ROOT / "tools"))
    sys.path.insert(0, str(ROOT / "tools" / "jl-misctools" / "firmware"))
    from ufw_cdn_shape import parse_ufw  # noqa: E402

    data = json.loads((ROOT / "firmware.json").read_text(encoding="utf-8"))
    parsed = parse_ufw(tip_ufw)
    names = {e["name"] for e in parsed["entries"]}
    assert any(e["type"] == 0 for e in parsed["entries"]), names
    assert parsed["numents"] >= 2
    assert tip_ufw.stat().st_size == data["releases"][0]["size"]
