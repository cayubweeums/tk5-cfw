"""Phase 2 Layer 1: host C11 ASan/UBSan unit tests and Python CRC16 parity checks."""
from __future__ import annotations

import shutil
import struct
import subprocess
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[1]

C_SOURCES = [
    ROOT / "src" / "ycbt" / "crc16.c",
    ROOT / "src" / "ycbt" / "frame.c",
    ROOT / "src" / "ycbt" / "deviceinfo.c",
    ROOT / "src" / "ycbt" / "settime.c",
    ROOT / "src" / "ycbt" / "getdevicelog.c",
    ROOT / "src" / "power" / "fuel_lut.c",
    ROOT / "src" / "power" / "delay.c",
    ROOT / "src" / "sensors" / "adc.c",
    ROOT / "src" / "sensors" / "i2c.c",
    ROOT / "src" / "sensors" / "led.c",
    ROOT / "src" / "sensors" / "measure.c",
    ROOT / "src" / "sensors" / "wear.c",
    ROOT / "src" / "sensors" / "live.c",
    ROOT / "src" / "sensors" / "hrmon.c",
    ROOT / "src" / "sleep" / "sleep_form.c",
    ROOT / "src" / "sleep" / "algo_reg.c",
    ROOT / "src" / "storage" / "history.c",
    ROOT / "src" / "storage" / "userlog_geom.c",
    ROOT / "src" / "ota" / "rcsp_auth_core.c",
    ROOT / "src" / "ble" / "advt.c",
]

C_UNIT_DRIVER = ROOT / "tests" / "c" / "test_tk5_units.c"


def _find_host_cc() -> str:
    for cc in ("gcc", "clang"):
        if shutil.which(cc):
            return cc
    pytest.skip("No host C compiler (gcc/clang) found")


def _python_orbit_crc16(data: bytes, seed: int = 0xFFFF) -> int:
    """Reference Python implementation of stock Orbit swap/nibble CRC16 (fn_01e092f0)."""
    s = seed & 0xFFFF
    for b in data:
        s = ((s << 8) & 0xFF00) | ((s >> 8) & 0xFF)
        s ^= b
        s ^= (s & 0xFF) >> 4
        s ^= (s << 12) & 0xFFFF
        s ^= ((s & 0xFF) << 5) & 0xFFFF
    return s & 0xFFFF


def test_host_c_units_asan_ubsan(tmp_path: Path) -> None:
    """Compile and execute tests/c/test_tk5_units.c + all Phase-2/3.1 C modules under ASan/UBSan."""
    cc = _find_host_cc()
    exe = tmp_path / "test_tk5_units"
    cmd = [
        cc,
        "-std=c11",
        "-O1",
        "-g",
        "-fsanitize=address,undefined",
        "-Wall",
        "-Wextra",
        "-Werror",
        "-DTK5_HOST_TEST=1",
        "-I",
        str(ROOT / "include"),
        str(C_UNIT_DRIVER),
        *(str(src) for src in C_SOURCES),
        "-o",
        str(exe),
    ]
    subprocess.check_call(cmd)

    res = subprocess.run([str(exe)], capture_output=True, text=True, check=False)
    assert res.returncode == 0, f"C unit tests failed:\nSTDOUT:\n{res.stdout}\nSTDERR:\n{res.stderr}"
    assert "SUMMARY: 19/19 passed" in res.stdout, f"unexpected summary:\n{res.stdout}"


def test_deviceinfo_version_override_via_defines(tmp_path: Path) -> None:
    """Verify CONFIG_TK5_FW_MAJOR / CONFIG_TK5_FW_MINOR can be overridden at compile time."""
    cc = _find_host_cc()
    exe = tmp_path / "test_tk5_units_v123"
    cmd = [
        cc,
        "-std=c11",
        "-O1",
        "-g",
        "-fsanitize=address,undefined",
        "-Wall",
        "-Wextra",
        "-Werror",
        "-DTK5_HOST_TEST=1",
        "-DCONFIG_TK5_FW_MAJOR=1u",
        "-DCONFIG_TK5_FW_MINOR=23u",
        "-I",
        str(ROOT / "include"),
        str(C_UNIT_DRIVER),
        *(str(src) for src in C_SOURCES),
        "-o",
        str(exe),
    ]
    subprocess.check_call(cmd)

    res = subprocess.run([str(exe)], capture_output=True, text=True, check=False)
    assert res.returncode == 0, f"C unit tests (v1.23) failed:\n{res.stdout}\n{res.stderr}"
    assert "SUMMARY: 19/19 passed" in res.stdout


@pytest.mark.parametrize(
    ("name", "frame_hex", "expected_crc"),
    [
        ("deviceInfo_0x0200_GC", "0200080047436fec", 0xEC6F),
        ("getDeviceLog_0x0208", "0208070000dc55", 0x55DC),
        ("sleepQuery_0x0504", "05040600e34e", 0x4EE3),
        ("setTime_0x0100", "01000e00ea070c101631000229a7", 0xA729),
    ],
)
def test_python_orbit_crc16_matches_known_ycbt_frames(
    name: str, frame_hex: str, expected_crc: int
) -> None:
    """Cross-verify known YCBT wire frames with independent Python Orbit CRC16."""
    raw = bytes.fromhex(frame_hex)
    declared_len = struct.unpack_from("<H", raw, 2)[0]
    assert declared_len == len(raw), f"{name}: length header mismatch"
    wire_crc = struct.unpack_from("<H", raw, len(raw) - 2)[0]
    calc_crc = _python_orbit_crc16(raw[:-2])
    assert calc_crc == expected_crc == wire_crc, (
        f"{name}: calc={calc_crc:#06x} wire={wire_crc:#06x} expected={expected_crc:#06x}"
    )


def test_stock_app_bin_battery_lut_parity_when_present() -> None:
    """If stock_app.bin is cached locally, verify exact 12-point LUT bytes at 0x01E38550..0x01E385AF."""
    stock_bin = Path.home() / ".cache" / "tk5-cfw" / "stock_app.bin"
    if not stock_bin.is_file():
        pytest.skip("local stock_app.bin cache not present")

    raw = stock_bin.read_bytes()
    base = 0x01E00120
    lut_va = 0x01E38550
    expected = [
        (330, 0),
        (360, 5),
        (363, 10),
        (367, 20),
        (371, 30),
        (375, 40),
        (380, 50),
        (385, 60),
        (390, 70),
        (396, 80),
        (401, 90),
        (406, 100),
    ]
    actual = [
        struct.unpack_from("<ii", raw, (lut_va - base) + i * 8)
        for i in range(len(expected))
    ]
    assert actual == expected
