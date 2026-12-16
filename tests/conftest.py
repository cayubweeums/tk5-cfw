"""Pytest path bootstrap for tk5-cfw host tests."""
from __future__ import annotations

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
LOCAL_AUTH = ROOT / "local-auth"
SCRIPTS = ROOT / "scripts"

for p in (str(LOCAL_AUTH), str(SCRIPTS), str(ROOT)):
    if p not in sys.path:
        sys.path.insert(0, p)
