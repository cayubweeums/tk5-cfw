"""Phase 5 exit-gate tests: direct template-free UFW packer, CFW profiles, and host C sim."""
from __future__ import annotations

import hashlib
import json
import shutil
import subprocess
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[1]
TOOLS = ROOT / "tools"
JL_FW = TOOLS / "jl-misctools" / "firmware"
SCRIPTS = ROOT / "scripts"
for _p in (str(TOOLS), str(JL_FW), str(SCRIPTS)):
    if _p not in sys.path:
        sys.path.insert(0, _p)

from build_app_elf import (  # noqa: E402
    build_app,
    discover_firmware_c_sources,
    list_cfw_profiles,
    load_cfw_profile,
    resolve_q32s_bin,
)
from dress_rehearsal_ufw import MAX_APP_SIZE, validate_appfs_dir_crcs  # noqa: E402
from pack_ufw import build_flash_bin, extract_vendor_blobs, pack_ufw  # noqa: E402
from sfc_flash import SFC_BASE, SFC_KEY, decrypt_flash  # noqa: E402
from ufw_cdn_shape import parse_ufw  # noqa: E402


def _q32s_bin() -> Path:
    try:
        return resolve_q32s_bin(None)
    except SystemExit as exc:
        pytest.skip(str(exc))
    raise AssertionError("unreachable")


def test_phase5_cfw_profiles_schema_and_cli(tmp_path: Path) -> None:
    """config/cfw_profiles.json defines both cfw-midsleep and stock-1.20 cleanly."""
    profiles = list_cfw_profiles()
    assert "cfw-midsleep" in profiles
    assert "stock-1.20" in profiles
    assert profiles["cfw-midsleep"]["defines"]["CONFIG_TK5_MIDSLEEP_USERLOG"] == 1
    assert profiles["cfw-midsleep"]["defines"]["CONFIG_TK5_FW_MINOR"] >= 24
    assert profiles["stock-1.20"]["defines"]["CONFIG_TK5_MIDSLEEP_USERLOG"] == 0
    assert profiles["stock-1.20"]["defines"]["CONFIG_TK5_FW_MINOR"] == 20

    with pytest.raises(ValueError, match="Unknown CFW profile"):
        load_cfw_profile("nonexistent-profile")

    out = subprocess.check_output(
        [sys.executable, str(TOOLS / "build_app_elf.py"), "--list-profiles"],
        text=True,
    )
    parsed = json.loads(out)
    assert set(parsed) >= {"cfw-midsleep", "stock-1.20"}

    # Build stock-1.20 purely via --profile CLI flag
    tc = _q32s_bin()
    stock_bin = tmp_path / "stock120.bin"
    res = subprocess.check_output(
        [
            sys.executable,
            str(TOOLS / "build_app_elf.py"),
            "--q32s-bin",
            str(tc),
            "--profile",
            "stock-1.20",
            "--out",
            str(stock_bin),
        ],
        text=True,
    )
    info = json.loads(res)
    assert info["size"] <= MAX_APP_SIZE
    assert info["compiled_c_files"] == 70


def test_phase5_direct_pack_ufw_template_free_roundtrip(
    tip_ufw: Path, tmp_path: Path
) -> None:
    """Direct template-free pack_ufw.py reproduces TIP_UFW_SHA256 bit-for-bit without app.bin in blobs."""
    pytest.importorskip("crcmod")
    tc = _q32s_bin()
    blobs_dir = tmp_path / "vendor_blobs"
    manifest = extract_vendor_blobs(tip_ufw, blobs_dir)

    # Confirm app.bin is NEVER stored in the vendor blobs directory.
    assert not (blobs_dir / "app.bin").exists()
    assert (blobs_dir / "uboot.bin").is_file()
    assert (blobs_dir / "cfg_tool.bin").is_file()
    assert (blobs_dir / "trailing_sdfile.bin").is_file()
    assert (blobs_dir / "manifest.json").is_file()
    assert manifest["numents"] >= 2

    # Compile pure-C CFW app.bin and pack directly from blobs_dir (zero template UFW!)
    cfw_app = tmp_path / "cfw-app.bin"
    prof = load_cfw_profile("cfw-midsleep")
    build_app(
        q32s_bin=tc,
        out_bin=cfw_app,
        c_sources=discover_firmware_c_sources(),
        c_flags=list(prof["c_flags"]),
        defines=[f"{k}={v}" for k, v in prof["defines"].items()],
        pure_c=True,
    )
    packed = pack_ufw(cfw_app.read_bytes(), blobs_dir)
    assert packed == tip_ufw.read_bytes(), "Direct template-free UFW must match tip_ufw bit-for-bit"

    # Also test scripts/ci_build_release_ufw.py --blobs-dir --profile stock-1.20 (zero --template!)
    stock_ufw = tmp_path / "tk5-stock-1.20.ufw"
    subprocess.check_call(
        [
            sys.executable,
            str(SCRIPTS / "ci_build_release_ufw.py"),
            "--version",
            "1.20-stock",
            "--profile",
            "stock-1.20",
            "--blobs-dir",
            str(blobs_dir),
            "--out",
            str(stock_ufw),
        ],
        cwd=str(ROOT),
    )
    assert stock_ufw.is_file()
    assert hashlib.sha256(stock_ufw.read_bytes()).hexdigest() != hashlib.sha256(packed).hexdigest()

    parsed = parse_ufw(stock_ufw)
    type0 = next(e for e in parsed["entries"] if e["type"] == 0)
    dec = decrypt_flash(type0["data"], baseaddr=SFC_BASE, key=SFC_KEY)
    meta = validate_appfs_dir_crcs(dec)
    assert meta["app"]["length"] <= MAX_APP_SIZE
    assert len(meta["trailing"]) == 2

    # Overflow guard: app.bin > MAX_APP_SIZE must be rejected cleanly
    with pytest.raises(ValueError, match="overflows flash partition"):
        build_flash_bin(b"\x00" * (MAX_APP_SIZE + 16), blobs_dir)


def test_phase5_host_stateful_sleep_ppg_simulation_asan(tmp_path: Path) -> None:
    """Compile and run deterministic overnight sleep + PPG + fuel-gauge simulation under ASan/UBSan."""
    cc = shutil.which("gcc") or shutil.which("clang")
    if not cc:
        pytest.skip("No host C compiler (gcc/clang) found")

    exe = tmp_path / "test_sleep_ppg_sim"
    sources = [
        ROOT / "tests" / "c" / "test_sleep_ppg_sim.c",
        ROOT / "src" / "sleep" / "sleep_form.c",
        ROOT / "src" / "storage" / "userlog_geom.c",
        ROOT / "src" / "sensors" / "measure.c",
        ROOT / "src" / "ycbt" / "crc16.c",
        ROOT / "src" / "ycbt" / "frame.c",
        ROOT / "src" / "power" / "fuel_lut.c",
    ]
    subprocess.check_call(
        [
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
            *(str(s) for s in sources),
            "-o",
            str(exe),
        ]
    )
    res = subprocess.run([str(exe)], capture_output=True, text=True, check=False)
    assert res.returncode == 0, f"Host simulation failed:\n{res.stdout}\n{res.stderr}"
    assert "SIM SUMMARY: 3/3 stateful scenarios passed" in res.stdout


def test_phase5_version_propagation_into_firmware_binary(tmp_path: Path) -> None:
    """--version propagates into CONFIG_TK5_FW_MAJOR/MINOR across deviceInfo and USERLOG."""
    from ci_build_release_ufw import parse_fw_major_minor, resolve_profile_defines

    assert parse_fw_major_minor("1.24") == (1, 24)
    assert parse_fw_major_minor("v1.25.0") == (1, 25)
    assert parse_fw_major_minor("1.20-stock") == (1, 20)
    assert parse_fw_major_minor("phase3-reloc") is None
    with pytest.raises(ValueError, match="out of u8 range"):
        parse_fw_major_minor("1.256")

    cfw_prof = load_cfw_profile("cfw-midsleep")
    stock_prof = load_cfw_profile("stock-1.20")
    d_cfw = resolve_profile_defines("cfw-midsleep", cfw_prof, "1.25", explicit_version=True)
    assert (d_cfw["CONFIG_TK5_FW_MAJOR"], d_cfw["CONFIG_TK5_FW_MINOR"]) == (1, 25)
    d_fallback = resolve_profile_defines(
        "cfw-midsleep", cfw_prof, "phase3-reloc", explicit_version=True
    )
    assert d_fallback["CONFIG_TK5_FW_MINOR"] == cfw_prof["defines"]["CONFIG_TK5_FW_MINOR"]
    d_stock = resolve_profile_defines("stock-1.20", stock_prof, "1.24", explicit_version=False)
    assert (d_stock["CONFIG_TK5_FW_MAJOR"], d_stock["CONFIG_TK5_FW_MINOR"]) == (1, 20)

    tc = _q32s_bin()
    elf_25 = tmp_path / "cfw25.elf"
    build_app(
        q32s_bin=tc,
        out_bin=tmp_path / "cfw25.bin",
        out_elf=elf_25,
        c_sources=discover_firmware_c_sources(),
        c_flags=["-std=c11", "-Werror"],
        defines=[f"{k}={v}" for k, v in d_cfw.items()],
        pure_c=True,
    )
    dis = subprocess.check_output([str(tc / "objdump"), "-d", str(elf_25)], text=True)
    # Extract tk5_deviceinfo_build_reply and tk5_fmt_log_b disassembly
    cur = None
    funcs: dict[str, list[str]] = {"tk5_deviceinfo_build_reply": [], "tk5_fmt_log_b": []}
    for ln in dis.splitlines():
        s = ln.strip()
        if s.endswith(":") and not s.startswith(("1e", "20")):
            cur = s[:-1]
        elif cur in funcs:
            funcs[cur].append(s)
    assert any("= 25" in l for l in funcs["tk5_deviceinfo_build_reply"]), (
        "CONFIG_TK5_FW_MINOR=25 missing in tk5_deviceinfo_build_reply"
    )
    assert any("= 25" in l for l in funcs["tk5_fmt_log_b"]), (
        "CONFIG_TK5_FW_MINOR=25 missing in USERLOG formatter tk5_fmt_log_b"
    )
