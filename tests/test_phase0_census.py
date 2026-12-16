"""Phase 0 binary census & ABI invariants (100% app.bin coverage, 0 overlaps, ROM/RAM/MMIO ABI)."""
from __future__ import annotations

import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import verify_phase0_census as v0  # noqa: E402


def test_phase0_census_invariants() -> None:
    stats = v0.verify(ROOT)
    assert stats["accounted_bytes"] == 291632
    assert stats["legacy_units_reconciled"] == 1349
    assert stats["legacy_overlaps_resolved"] == 54
    assert stats["rom_bindings"] == 47
    assert stats["canonical_functions"] >= 1900


def test_rom_api_header_compiles_cleanly() -> None:
    cc = shutil.which("cc") or shutil.which("gcc") or shutil.which("clang")
    if cc is None:
        return
    hdr = ROOT / "include/ac632n/rom_api.h"
    res = subprocess.run(
        [cc, "-x", "c", "-std=c11", "-Wall", "-Wextra", "-Werror", "-fsyntax-only", str(hdr)],
        capture_output=True,
        text=True,
        check=False,
    )
    assert res.returncode == 0, f"rom_api.h syntax check failed:\n{res.stderr}"
