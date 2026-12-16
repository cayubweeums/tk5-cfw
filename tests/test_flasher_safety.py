"""Flasher CLI safety — never brick via missing confirm / lab defaults."""
from __future__ import annotations

import ast
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CLIENT = ROOT / "local-auth" / "ae00_ota_client.py"
SMOKE = ROOT / "local-auth" / "ae00_auth_smoke.py"

LAB_MAC = "07:32:00:0E:B0:97"
LAB_PATH_MARKERS = ("/home/cayub", "DEFAULT_MAC", "DEFAULT_UFW")


def _run(args: list[str]) -> subprocess.CompletedProcess[str]:
    return subprocess.run(
        [sys.executable, *args],
        capture_output=True,
        text=True,
        cwd=str(ROOT),
        check=False,
    )


def test_upgrade_refuses_without_confirm_flag() -> None:
    p = _run(
        [
            str(CLIENT),
            "upgrade",
            "--address",
            "AA:BB:CC:DD:EE:FF",
            "--ufw",
            str(ROOT / "dist" / "tk5-cfw-1.22.ufw"),
        ]
    )
    assert p.returncode == 99
    assert "--i-confirm-flash" in (p.stderr + p.stdout)


def test_preflight_requires_ufw() -> None:
    p = _run([str(CLIENT), "preflight", "--address", "AA:BB:CC:DD:EE:FF"])
    assert p.returncode == 3
    assert "--ufw" in (p.stderr + p.stdout).lower() or "ufw" in (p.stderr + p.stdout).lower()


def test_address_required_no_default() -> None:
    p = _run([str(CLIENT), "info"])
    assert p.returncode != 0
    combined = (p.stderr + p.stdout).lower()
    assert "address" in combined or "required" in combined


def test_no_lab_mac_or_path_defaults_in_flasher_sources() -> None:
    for path in (CLIENT, SMOKE):
        text = path.read_text(encoding="utf-8")
        assert LAB_MAC not in text, f"lab MAC leaked in {path.name}"
        for marker in LAB_PATH_MARKERS:
            assert marker not in text, f"{marker} leaked in {path.name}"


def test_upgrade_argparse_requires_address() -> None:
    tree = ast.parse(CLIENT.read_text(encoding="utf-8"))
    # Find add_argument("--address" ...) and assert required=True
    found = False
    for node in ast.walk(tree):
        if not isinstance(node, ast.Call):
            continue
        if not isinstance(node.func, ast.Attribute):
            continue
        if node.func.attr != "add_argument":
            continue
        if not node.args:
            continue
        first = node.args[0]
        if isinstance(first, ast.Constant) and first.value == "--address":
            for kw in node.keywords:
                if kw.arg == "required" and isinstance(kw.value, ast.Constant):
                    assert kw.value.value is True
                    found = True
    assert found, "--address required=True not found in ae00_ota_client.py"
