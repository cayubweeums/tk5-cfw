"""Phase 3: --from-reloc builds mid-sleep CFW app without cave patch_intent."""
from __future__ import annotations

import subprocess
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[1]
SCRIPT = ROOT / "scripts" / "ci_build_release_ufw.py"


def test_from_reloc_builds_valid_ufw_without_cave_patch(
    tip_ufw: Path, tmp_path: Path
) -> None:
    pytest.importorskip("crcmod")
    out = tmp_path / "from-reloc.ufw"
    subprocess.check_call(
        [
            sys.executable,
            str(SCRIPT),
            "--version",
            "phase3-reloc",
            "--template",
            str(tip_ufw),
            "--from-reloc",
            "--out",
            str(out),
        ],
        cwd=str(ROOT),
    )
    assert out.is_file()
    assert out.stat().st_size > 100_000

    # App slot must differ from stock-tip cave intent (reloc C wrap, not tip SHA).
    tools = str(ROOT / "tools")
    jl_fw = str(ROOT / "tools" / "jl-misctools" / "firmware")
    for p in (tools, jl_fw):
        if p not in sys.path:
            sys.path.insert(0, p)
    from build_app_elf import STOCK_APP_SIZE
    from dress_rehearsal_ufw import MAX_APP_SIZE, validate_appfs_dir_crcs
    from sfc_flash import SFC_BASE, SFC_KEY, decrypt_flash
    from ufw_cdn_shape import parse_ufw

    parsed = parse_ufw(out)
    type0 = next(e for e in parsed["entries"] if e["type"] == 0)
    dec = decrypt_flash(type0["data"], baseaddr=SFC_BASE, key=SFC_KEY)
    meta = validate_appfs_dir_crcs(dec)
    assert 0 < meta["app"]["length"] <= MAX_APP_SIZE
    assert meta["app"]["length"] < STOCK_APP_SIZE
