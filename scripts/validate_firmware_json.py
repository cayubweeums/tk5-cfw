#!/usr/bin/env python3
"""Validate root firmware.json against HA ycbt_ring schema 1."""
from __future__ import annotations

import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
INDEX = ROOT / "firmware.json"
SHA_RE = re.compile(r"^[0-9a-fA-F]{64}$")
VER_RE = re.compile(r"^\d+(\.\d+)*$")


def fail(msg: str) -> None:
    print(f"FAIL: {msg}", file=sys.stderr)
    raise SystemExit(1)


def main() -> int:
    raw = INDEX.read_text(encoding="utf-8")
    try:
        data = json.loads(raw)
    except json.JSONDecodeError as e:
        fail(f"json_invalid: {e}")

    if data.get("schema") != 1:
        fail("schema_unsupported (need 1)")
    if data.get("model") != "TK5":
        fail("model_unsupported (need TK5)")
    releases = data.get("releases")
    if not isinstance(releases, list) or not releases:
        fail("releases_empty")

    for i, rel in enumerate(releases):
        if not isinstance(rel, dict):
            fail(f"releases[{i}] not object")
        ver = rel.get("version")
        if not isinstance(ver, str) or not VER_RE.match(ver):
            fail(f"releases[{i}].version bad: {ver!r}")
        url = rel.get("ufw_url")
        if not isinstance(url, str) or not url.startswith("https://"):
            fail(f"releases[{i}].ufw_url must be https")
        sha = rel.get("ufw_sha256")
        if not isinstance(sha, str) or not SHA_RE.match(sha):
            fail(f"releases[{i}].ufw_sha256 must be 64 hex")
        size = rel.get("size")
        if size is not None and (not isinstance(size, int) or size <= 0):
            fail(f"releases[{i}].size must be positive int")
        # If dist asset exists for this version, verify hash/size locally.
        local = ROOT / "dist" / f"tk5-cfw-{ver}.ufw"
        if local.is_file():
            import hashlib

            blob = local.read_bytes()
            got = hashlib.sha256(blob).hexdigest()
            if got.lower() != sha.lower():
                fail(f"dist/{local.name} sha mismatch: {got} != {sha}")
            if size is not None and len(blob) != size:
                fail(f"dist/{local.name} size mismatch: {len(blob)} != {size}")
            print(f"OK dist/{local.name} sha+size")

    print(f"OK firmware.json ({len(releases)} release(s))")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
