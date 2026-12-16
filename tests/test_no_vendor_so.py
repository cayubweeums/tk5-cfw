"""Guard: vendor libjl_ota_auth / *.so must never ship in the public tree."""
from __future__ import annotations

from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SKIP_DIRS = {".git", "__pycache__", ".venv", "venv", "node_modules"}


def test_no_shared_objects_in_tree() -> None:
    bad: list[str] = []
    for path in ROOT.rglob("*"):
        if any(part in SKIP_DIRS for part in path.parts):
            continue
        if not path.is_file():
            continue
        name = path.name
        if name.endswith(".so") or name.endswith(".so.1") or name.startswith("libjl_ota_auth"):
            bad.append(str(path.relative_to(ROOT)))
    assert not bad, f"vendor/native libs must not ship: {bad}"
