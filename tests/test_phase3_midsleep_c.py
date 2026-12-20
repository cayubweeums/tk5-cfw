"""Phase 3 Slice 3.1: mid-sleep USERLOG C wrap under CONFIG_TK5_MIDSLEEP_USERLOG."""
from __future__ import annotations

import subprocess
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[1]
TOOLS = ROOT / "tools"
JL_FW = TOOLS / "jl-misctools" / "firmware"
for _p in (str(TOOLS), str(JL_FW)):
    if _p not in sys.path:
        sys.path.insert(0, _p)

MIDSLEEP_C = ROOT / "src" / "ycbt" / "midsleep_userlog.c"
SLEEP_FORM_C = ROOT / "src" / "sleep" / "sleep_form.c"


@pytest.fixture(scope="module")
def q32s_bin() -> Path:
    from build_app_elf import resolve_q32s_bin

    return resolve_q32s_bin(None)


def test_midsleep_userlog_wrap_defined_links_clean_and_packs_ufw(
    q32s_bin: Path, tip_ufw: Path, tmp_path: Path
) -> None:
    """Build with CONFIG_TK5_MIDSLEEP_USERLOG=1: nm shows tk5_midsleep_userlog_wrap,
    zero undefined symbols, and a CRC-valid UFW packs.
    """
    pytest.importorskip("crcmod")
    from build_app_elf import build_app
    from dress_rehearsal_ufw import MAX_APP_SIZE, extract_flash, patch_flash, validate_appfs_dir_crcs
    from sfc_flash import SFC_BASE, SFC_KEY, decrypt_flash
    from ufw_cdn_shape import parse_ufw, seal_ufw

    assert MIDSLEEP_C.is_file(), f"missing {MIDSLEEP_C}"

    out_bin = tmp_path / "phase3_midsleep_app.bin"
    out_elf = tmp_path / "phase3_midsleep_app.elf"
    info = build_app(
        q32s_bin=q32s_bin,
        out_bin=out_bin,
        out_elf=out_elf,
        c_sources=[MIDSLEEP_C, SLEEP_FORM_C],
        defines=["CONFIG_TK5_MIDSLEEP_USERLOG=1"],
        c_flags=["-std=c11", "-Werror"],
    )

    assert 0 < info["size"] <= MAX_APP_SIZE
    assert info["entry"] == "0x1e00120"

    nm_defined = subprocess.check_output(
        [str(q32s_bin / "nm"), "-g", "--defined-only", str(out_elf)],
        text=True,
    )
    assert "tk5_midsleep_userlog_wrap" in nm_defined, (
        f"tk5_midsleep_userlog_wrap not defined in ELF:\n{nm_defined}"
    )

    undef = subprocess.check_output(
        [str(q32s_bin / "nm"), "-u", str(out_elf)], text=True
    ).strip()
    assert undef == "", f"unexpected undefined symbols in ELF:\n{undef}"

    parsed = parse_ufw(tip_ufw)
    flash = extract_flash(tip_ufw)
    dec = decrypt_flash(flash, baseaddr=SFC_BASE, key=SFC_KEY)
    flash_new = patch_flash(flash, dec, out_bin.read_bytes())
    sealed = seal_ufw(parsed, flash_new)

    ufw_out = tmp_path / "phase3_midsleep.ufw"
    ufw_out.write_bytes(sealed)
    reparsed = parse_ufw(ufw_out)
    type0 = next(e for e in reparsed["entries"] if e["type"] == 0)
    dec_new = decrypt_flash(type0["data"], baseaddr=SFC_BASE, key=SFC_KEY)
    meta = validate_appfs_dir_crcs(dec_new)
    assert meta["app"]["length"] == info["size"]
