#!/usr/bin/env python3
"""E1 vector regression — exit 0 only when Python matches native oracle."""
import subprocess
import sys
from pathlib import Path

from jl_auth import MAGIC, STATIC_KEY, function_E1test

NATIVE = "e5807e887bde07630b4d0e715b3e8991"
HERE = Path(__file__).resolve().parent


def py_vector() -> str:
    inp = list(range(16))
    out = [0] * 16
    function_E1test(MAGIC, inp, STATIC_KEY, out)
    return bytes(out).hex()


def native_vector() -> str:
    p = subprocess.run(
        [sys.executable, str(HERE / "host_rcsp_auth_oracle.py"), "vector"],
        capture_output=True,
        text=True,
        cwd=str(HERE),
    )
    for line in p.stdout.splitlines():
        if line.startswith("vector="):
            return line.split("=", 1)[1].strip()
    raise RuntimeError(p.stdout + p.stderr)


if __name__ == "__main__":
    nv = native_vector()
    pv = py_vector()
    print("native", nv)
    print("python", pv)
    if nv != pv:
        print("FAIL: python E1 still diverges — use host_rcsp_auth_oracle for OTA")
        sys.exit(1)
    print("OK")
