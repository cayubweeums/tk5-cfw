#!/usr/bin/env python3
"""Host-side RCSP auth helper for TK5 / JL_OTA (offline).

Uses native function_E1test via Android→glibc shim (LIBC version node).
Pure-Python jl_auth still diverges (db3a… ≠ e580…) — --python is for debug only.

Usage:
  ./host_rcsp_auth_oracle.py vector
  ./host_rcsp_auth_oracle.py challenge [--rand HEX32]   # default: random
  ./host_rcsp_auth_oracle.py verify --rand HEX32 --device-enc HEX32
  ./host_rcsp_auth_oracle.py respond --device-payload HEX  # 17B: 01||E(rand)

No BLE. No flash.
"""
from __future__ import annotations

import argparse
import ctypes
import os
import secrets
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
MAGIC = bytes.fromhex("112233332211")
STATIC = bytes.fromhex("06775f87918dd423005df1d8cf0c142b")
NATIVE_VECTOR = "e5807e887bde07630b4d0e715b3e8991"
INPUT_00_0F = bytes(range(16))
PASS = b"pass"

_lib = None


def _shim_dirs() -> list[Path]:
    return [
        HERE / "shim",
        Path("/tmp/jl-ota-re/shim"),
        Path.home() / "tools" / "jl-ota-shim",
    ]


def _ensure_shim_on_ld_path(shim: Path) -> None:
    """dlopen NEEDED resolution ignores late os.environ changes — re-exec once."""
    shim_s = str(shim.resolve())
    cur = os.environ.get("LD_LIBRARY_PATH", "")
    parts = [p for p in cur.split(":") if p]
    if shim_s in parts or os.environ.get("_JL_OTA_SHIM_READY") == shim_s:
        return
    os.environ["LD_LIBRARY_PATH"] = shim_s + (":" + cur if cur else "")
    os.environ["_JL_OTA_SHIM_READY"] = shim_s
    os.execv(sys.executable, [sys.executable, *sys.argv])


def _load_native():
    global _lib
    if _lib is not None:
        return _lib

    shim = next((d for d in _shim_dirs() if (d / "libc_shim.so").is_file()), None)
    if shim is None:
        raise FileNotFoundError(
            "missing shim/libc_shim.so — run local-auth/shim-src/rebuild.sh"
        )

    _ensure_shim_on_ld_path(shim)

    so = shim / "libjl_ota_auth.so"
    if not so.is_file():
        # fall back to sibling copies
        for cand in (
            HERE / "libjl_ota_auth.x86_64.so",
            Path("/tmp/jl-ota-re/local-auth/libjl_ota_auth.x86_64.so"),
        ):
            if cand.is_file():
                so = cand
                break
    if not so.is_file():
        raise FileNotFoundError("missing libjl_ota_auth.so")

    # Preload order: versioned libc, then Android stubs
    for name in ("libc_shim.so", "liblog.so", "libandroid.so"):
        p = shim / name
        if p.is_file():
            ctypes.CDLL(str(p), mode=ctypes.RTLD_GLOBAL)

    lib = ctypes.CDLL(str(so))
    lib.function_E1test.argtypes = [
        ctypes.POINTER(ctypes.c_ubyte),
        ctypes.POINTER(ctypes.c_ubyte),
        ctypes.POINTER(ctypes.c_ubyte),
        ctypes.POINTER(ctypes.c_ubyte),
    ]
    lib.function_E1test.restype = None
    _lib = lib
    return lib


def e1_native(inp: bytes) -> bytes:
    if len(inp) != 16:
        raise ValueError("input must be 16 bytes")
    lib = _load_native()
    magic = (ctypes.c_ubyte * 6)(*MAGIC)
    din = (ctypes.c_ubyte * 16)(*inp)
    seed = (ctypes.c_ubyte * 16)(*STATIC)
    out = (ctypes.c_ubyte * 16)()
    lib.function_E1test(magic, din, seed, out)
    return bytes(out)


def e1_python(inp: bytes) -> bytes:
    sys.path.insert(0, str(HERE))
    from jl_auth import function_E1test, MAGIC as M, STATIC_KEY as S

    out = [0] * 16
    function_E1test(list(M), list(inp), list(S), out)
    return bytes(out)


def e1(inp: bytes, force_python: bool) -> bytes:
    return e1_python(inp) if force_python else e1_native(inp)


def pkt_host_challenge(rand16: bytes) -> bytes:
    if len(rand16) != 16:
        raise ValueError("rand must be 16 bytes")
    return b"\x00" + rand16


def pkt_device_reply(enc16: bytes) -> bytes:
    return b"\x01" + enc16


def pkt_pass() -> bytes:
    return b"\x02" + PASS


def cmd_vector(force_python: bool) -> int:
    got = e1(INPUT_00_0F, force_python).hex()
    src = "python" if force_python else "native"
    print(f"source={src}")
    print(f"vector={got}")
    print(f"match_native_gt={got == NATIVE_VECTOR}")
    if force_python:
        return 0
    return 0 if got == NATIVE_VECTOR else 1


def cmd_challenge(rand_hex: str | None, force_python: bool) -> int:
    rnd = bytes.fromhex(rand_hex) if rand_hex else secrets.token_bytes(16)
    if len(rnd) != 16:
        raise SystemExit("--rand must be 16 bytes hex")
    enc = e1(rnd, force_python)
    print(f"rand={rnd.hex()}")
    print(f"host_tx={pkt_host_challenge(rnd).hex()}")
    print(f"expect_device={pkt_device_reply(enc).hex()}")
    print(f"host_pass={pkt_pass().hex()}")
    return 0


def cmd_verify(rand_hex: str, device_enc_hex: str, force_python: bool) -> int:
    rnd = bytes.fromhex(rand_hex)
    got = bytes.fromhex(device_enc_hex)
    if len(rnd) != 16 or len(got) != 16:
        raise SystemExit("rand and device-enc must each be 16 bytes hex")
    expect = e1(rnd, force_python)
    ok = got == expect
    print(f"expect={expect.hex()}")
    print(f"got={got.hex()}")
    print(f"match={ok}")
    if ok:
        print(f"host_pass={pkt_pass().hex()}")
    return 0 if ok else 1


def cmd_respond(device_payload_hex: str, force_python: bool) -> int:
    """Parse device 01||E(…) and, for role-reverse, encrypt host's next challenge.

    After host sends pass, device may send 00||randB; host replies 01||E(randB).
    If given a 01-payload, this just validates shape and prints pass.
    If given a 00-payload (device challenge), compute 01||E(rand).
    """
    raw = bytes.fromhex(device_payload_hex)
    if len(raw) != 17:
        raise SystemExit("device-payload must be 17 bytes hex")
    kind, body = raw[0], raw[1:]
    if kind == 0x01:
        print(f"device_enc={body.hex()}")
        print(f"host_pass={pkt_pass().hex()}")
        print("note=verify against host challenge rand separately via verify")
        return 0
    if kind == 0x00:
        enc = e1(body, force_python)
        print(f"device_rand={body.hex()}")
        print(f"host_tx={pkt_device_reply(enc).hex()}")
        return 0
    raise SystemExit(f"unknown prefix 0x{kind:02x}")


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--python", action="store_true", help="force pure-Python (mismatched)")
    sub = ap.add_subparsers(dest="cmd", required=True)
    sub.add_parser("vector")
    p_ch = sub.add_parser("challenge")
    p_ch.add_argument("--rand", default=None, help="16-byte hex (default: random)")
    p_v = sub.add_parser("verify")
    p_v.add_argument("--rand", required=True)
    p_v.add_argument("--device-enc", required=True, help="16-byte E(rand) from device")
    p_r = sub.add_parser("respond")
    p_r.add_argument("--device-payload", required=True, help="17-byte hex 00/01||…")
    args = ap.parse_args()
    if args.cmd == "vector":
        return cmd_vector(args.python)
    if args.cmd == "challenge":
        return cmd_challenge(args.rand, args.python)
    if args.cmd == "verify":
        return cmd_verify(args.rand, args.device_enc, args.python)
    if args.cmd == "respond":
        return cmd_respond(args.device_payload, args.python)
    return 2


if __name__ == "__main__":
    raise SystemExit(main())
