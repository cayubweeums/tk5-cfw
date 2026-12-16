"""E1 vector regression — pure-Python must match known native oracle vector.

Does not load vendor .so (KS table is embedded in jl_auth). Native oracle
cross-check is optional when libjl_ota_auth.so is present locally.
"""
from __future__ import annotations

import subprocess
import sys
from pathlib import Path

from jl_auth import MAGIC, STATIC_KEY, function_E1test

NATIVE = "e5807e887bde07630b4d0e715b3e8991"
HERE = Path(__file__).resolve().parents[1] / "local-auth"


def py_vector() -> str:
    out = [0] * 16
    function_E1test(MAGIC, list(range(16)), STATIC_KEY, out)
    return bytes(out).hex()


def test_python_e1_matches_known_native_vector() -> None:
    assert py_vector() == NATIVE


def test_optional_native_oracle_matches_when_so_present() -> None:
    so = HERE / "libjl_ota_auth.so"
    if not so.is_file():
        return  # CI never ships .so — skip quietly
    p = subprocess.run(
        [sys.executable, str(HERE / "host_rcsp_auth_oracle.py"), "vector"],
        capture_output=True,
        text=True,
        cwd=str(HERE),
        check=False,
    )
    nv = None
    for line in p.stdout.splitlines():
        if line.startswith("vector="):
            nv = line.split("=", 1)[1].strip()
            break
    assert nv == NATIVE, f"native oracle mismatch: {nv!r} stdout={p.stdout!r} stderr={p.stderr!r}"
    assert py_vector() == nv
