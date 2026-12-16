"""firmware.json schema + tip UFW integrity (brick-prevention gate)."""
from __future__ import annotations

import hashlib
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
INDEX = ROOT / "firmware.json"
SHA_RE = re.compile(r"^[0-9a-fA-F]{64}$")
VER_RE = re.compile(r"^\d+(\.\d+)*$")


def _load() -> dict:
    return json.loads(INDEX.read_text(encoding="utf-8"))


def test_firmware_json_schema_and_tip() -> None:
    data = _load()
    assert data.get("schema") == 1
    assert data.get("model") == "TK5"
    releases = data["releases"]
    assert isinstance(releases, list) and releases
    for i, rel in enumerate(releases):
        assert isinstance(rel, dict), i
        assert VER_RE.match(rel["version"]), rel["version"]
        assert rel["ufw_url"].startswith("https://"), rel["ufw_url"]
        assert SHA_RE.match(rel["ufw_sha256"]), rel["ufw_sha256"]
        size = rel.get("size")
        if size is not None:
            assert isinstance(size, int) and size > 0


def test_built_ufw_matches_expected_sha_and_size(tip_ufw: Path) -> None:
    """Rebuilt UFW from current tree must match pinned TIP_UFW_SHA256/size."""
    from ci_build_release_ufw import TIP_UFW_SHA256, TIP_UFW_SIZE

    assert tip_ufw.is_file()
    blob = tip_ufw.read_bytes()
    got = hashlib.sha256(blob).hexdigest()
    assert got.lower() == TIP_UFW_SHA256.lower()
    assert len(blob) == TIP_UFW_SIZE


def test_validate_firmware_json_script_exits_zero() -> None:
    import runpy

    # scripts/validate_firmware_json.py exits via SystemExit(0) on success
    try:
        runpy.run_path(str(ROOT / "scripts" / "validate_firmware_json.py"), run_name="__main__")
    except SystemExit as e:
        assert e.code in (0, None)
