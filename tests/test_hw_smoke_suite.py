"""Host unit tests for Phase 2 Layer 3 repeatable BLE hardware smoke suite."""
from __future__ import annotations

import ast
import json
import subprocess
import sys
from datetime import datetime, timezone
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[1]
TOOLS_DIR = ROOT / "tools"
if str(TOOLS_DIR) not in sys.path:
    sys.path.insert(0, str(TOOLS_DIR))

import hw_smoke_suite as hws  # noqa: E402

SCRIPT = TOOLS_DIR / "hw_smoke_suite.py"
SYNTHETIC_MAC = "AA:BB:CC:DD:EE:FF"


def _run_cli(args: list[str]) -> subprocess.CompletedProcess[str]:
    return subprocess.run(
        [sys.executable, str(SCRIPT), *args],
        capture_output=True,
        text=True,
        cwd=str(ROOT),
        check=False,
    )


# ---------------------------------------------------------------------------
# 1. CRC16 & Frame Encode / Decode Round-Trip
# ---------------------------------------------------------------------------


def test_crc16_and_frame_known_orbit_vectors() -> None:
    di = hws.build_device_info_frame()
    assert di.hex() == "0200080047436fec"
    assert hws.decode_frame(di) == (hws.OP_DEVICE_INFO, b"GC")

    f220 = hws.encode_frame(0x0220)
    assert f220.hex() == "02200600c845"
    assert hws.decode_frame(f220) == (0x0220, b"")


@pytest.mark.parametrize(
    ("ftype", "payload"),
    [
        (hws.OP_DEVICE_INFO, b"GC"),
        (hws.OP_SET_TIME, bytes([0xEA, 0x07, 12, 16, 22, 30, 5, 2])),
        (hws.OP_GET_DEVICE_LOG, b""),
        (0x0502, b""),
        (0x0504, b""),
        (hws.OP_HISTORY_END, b"\x00"),
        (hws.OP_MEASURE, b"\x01\x00"),
        (hws.OP_LIVE_HR, bytes([72, 0, 1])),
    ],
)
def test_frame_encode_decode_roundtrip(ftype: int, payload: bytes) -> None:
    wire = hws.encode_frame(ftype, payload)
    assert len(wire) == len(payload) + 6
    assert (wire[2] | (wire[3] << 8)) == len(wire)
    assert hws.decode_frame(wire) == (ftype, payload)


def test_decode_frame_rejects_corrupt_or_truncated() -> None:
    valid = hws.build_device_info_frame()
    assert hws.decode_frame(valid[:-1]) is None
    assert hws.decode_frame(b"\x02\x00\x06") is None

    # Flip one CRC bit
    bad_crc = bytearray(valid)
    bad_crc[-1] ^= 0x01
    assert hws.decode_frame(bytes(bad_crc)) is None

    # Flip declared length
    bad_len = bytearray(valid)
    bad_len[2] ^= 0x02
    assert hws.decode_frame(bytes(bad_len)) is None


# ---------------------------------------------------------------------------
# 2. Unconditional Safety Guards (0x0540..0x054F delete & setUserInfo)
# ---------------------------------------------------------------------------


@pytest.mark.parametrize("opcode", list(range(0x0540, 0x0550)))
def test_history_delete_opcodes_unconditionally_refused(opcode: int) -> None:
    assert hws.is_history_delete_opcode(opcode)
    assert hws.is_forbidden_opcode(opcode)
    with pytest.raises(ValueError, match="history-delete"):
        hws.encode_frame(opcode)
    with pytest.raises(ValueError, match="history-delete"):
        hws.build_history_request_frame(opcode)


def test_set_user_info_unconditionally_refused() -> None:
    assert hws.is_forbidden_opcode(hws.OP_SET_USER_INFO)
    with pytest.raises(ValueError, match="setUserInfo"):
        hws.encode_frame(hws.OP_SET_USER_INFO, b"\x01\x02")


def test_history_end_ack_0x0580_still_permitted() -> None:
    assert not hws.is_history_delete_opcode(hws.OP_HISTORY_END)
    ok_frame = hws.build_history_end_ack_frame(ok=True)
    nack_frame = hws.build_history_end_ack_frame(ok=False)
    assert hws.decode_frame(ok_frame) == (hws.OP_HISTORY_END, b"\x00")
    assert hws.decode_frame(nack_frame) == (hws.OP_HISTORY_END, b"\x04")


# ---------------------------------------------------------------------------
# 3. 0x0200 deviceInfo & 0x0100 setTime Parsers
# ---------------------------------------------------------------------------


def test_parse_device_info_ok_and_errors() -> None:
    raw = bytearray(24)
    raw[0], raw[1] = 0xA3, 0x00
    raw[2], raw[3] = 0x17, 0x01  # fw 1.23
    raw[4], raw[5] = 0, 84       # not charging, 84%
    raw[6] = 1
    info = hws.parse_device_info(bytes(raw))
    assert info["device_id"] == 0x00A3
    assert info["fw_major"] == 1
    assert info["fw_minor"] == 23
    assert info["firmware"] == "1.23"
    assert info["charging"] is False
    assert info["battery_pct"] == 84

    raw[4] = 1
    assert hws.parse_device_info(bytes(raw))["charging"] is True

    with pytest.raises(ValueError, match="0xFE"):
        hws.parse_device_info(b"\xfe")
    with pytest.raises(ValueError, match="too short"):
        hws.parse_device_info(b"\xa3\x00\x14")


def test_set_time_encode_and_ack_parser() -> None:
    dt = datetime(2026, 12, 16, 22, 15, 45, tzinfo=timezone.utc)
    payload = hws.build_set_time_payload(dt)
    assert len(payload) == 8
    assert payload == bytes([2026 & 0xFF, 2026 >> 8, 12, 16, 22, 15, 45, dt.weekday()])

    wire = hws.build_set_time_frame(dt)
    assert hws.decode_frame(wire) == (hws.OP_SET_TIME, payload)

    assert hws.parse_set_time_ack(b"\x00")["ok"] is True
    assert hws.parse_set_time_ack(b"\x01")["ok"] is False
    assert hws.parse_set_time_ack(b"\xfc")["unsupported"] is True
    with pytest.raises(ValueError, match="empty"):
        hws.parse_set_time_ack(b"")


# ---------------------------------------------------------------------------
# 4. 0x0208 GetDeviceLog Parser (including mid-sleep S:2..S:6 markers)
# ---------------------------------------------------------------------------


def test_parse_device_log_midsleep_s2_to_s6_and_final_marker() -> None:
    chunks = [
        b"\x00",  # 1-byte initial ACK, ignored
        b"\x02Log 1: <2026-12-16 01:00:00> [V1.23]S:2\n"
        b"Log 2: <2026-12-16 01:25:00> [V1.23]S:3\n"
        b"Log 3: <2026-12-16 02:10:00> [V1.23]S:4\n",
        b"\x02Log 4: <2026-12-16 03:00:00> [V1.23]S:5\n"
        b"Log 5: <2026-12-16 03:05:00> wear ok prox=20\n",
        b"\xffLog 6: <2026-12-16 06:45:00> [V1.23]S:6\n",
    ]
    parsed = hws.parse_device_log(chunks)
    assert parsed["frame_count"] == 4
    assert parsed["final_marker_seen"] is True
    assert parsed["s_marker_count"] == 5
    assert [m["code"] for m in parsed["midsleep_markers"]] == [2, 3, 4, 5, 6]
    assert [m["stage"] for m in parsed["midsleep_markers"]] == [
        "light",
        "deep",
        "rem",
        "awake",
        "end",
    ]
    assert parsed["sleep_stage"] == "end"
    assert parsed["sleep_stage_code"] == 6
    assert parsed["stage_source"] == "cfw"
    assert len(parsed["wear_log_lines"]) == 1


def test_parse_device_log_reset_clears_pre_reset_stage_and_parses_fsm() -> None:
    lines = [
        "Log 1: <2026-12-16 01:00:00> [V1.23]S:3",
        "Reset source: SOFT_RESET",
        "Log 2: <2026-12-16 02:00:00> START -> LIGHT",
        "Log 3: <2026-12-16 02:30:00> LIGHT -> DEEP",
    ]
    parsed = hws.parse_device_log(lines)
    assert parsed["sleep_stage"] == "deep"
    assert parsed["stage_source"] == "fsm"
    assert parsed["fsm_transition_count"] == 2

    # If reset is the final line, live stage must clear to None.
    after_reset = hws.parse_device_log(
        ["Log 1: [V1.23]S:4", "Reset source: POWER_ON"]
    )
    assert after_reset["sleep_stage"] is None
    assert after_reset["sleep_stage_code"] is None


# ---------------------------------------------------------------------------
# 5. 0x05xx Read-Only History Sync Decoders & End CRC Verification
# ---------------------------------------------------------------------------


def test_verify_history_end_and_decode_sleep_and_sport() -> None:
    # Build one SLEEP record: 20B header + 2 x 8B segments (LIGHT + DEEP)
    rec_len = 20 + 16
    sleep_buf = bytearray(rec_len)
    sleep_buf[2:4] = rec_len.to_bytes(2, "little")
    sleep_buf[4:8] = (800_000_000).to_bytes(4, "little")  # start_raw
    sleep_buf[8:12] = (800_003_600).to_bytes(4, "little")  # end_raw (+1h)
    # Segment 0: 0xF2 LIGHT, 1800s
    sleep_buf[20] = 0xF2
    sleep_buf[21:25] = (800_000_000).to_bytes(4, "little")
    sleep_buf[25:28] = (1800).to_bytes(3, "little")
    # Segment 1: 0xF1 DEEP, 1800s
    sleep_buf[28] = 0xF1
    sleep_buf[29:33] = (800_001_800).to_bytes(4, "little")
    sleep_buf[33:36] = (1800).to_bytes(3, "little")

    c = hws.crc16(bytes(sleep_buf))
    end_payload = bytes([0, 0, rec_len & 0xFF, rec_len >> 8, c & 0xFF, c >> 8])
    assert hws.verify_history_end(bytes(sleep_buf), end_payload) is True
    assert hws.verify_history_end(bytes(sleep_buf), end_payload[:-1] + b"\x00") is False

    dec_sleep = hws.parse_history_records("SLEEP", bytes(sleep_buf))
    assert dec_sleep["record_count"] == 1
    sess = dec_sleep["sleep_sessions"][0]
    assert sess["in_progress_flag"] is False
    assert [s["stage"] for s in sess["segments"]] == ["LIGHT", "DEEP"]
    assert [s["duration_sec"] for s in sess["segments"]] == [1800, 1800]

    # Build two 14B SPORT buckets
    sport_buf = bytearray(28)
    sport_buf[0:4] = (1000).to_bytes(4, "little")
    sport_buf[4:8] = (2800).to_bytes(4, "little")
    sport_buf[8:10] = (350).to_bytes(2, "little")
    sport_buf[14:18] = (2800).to_bytes(4, "little")
    sport_buf[18:22] = (4600).to_bytes(4, "little")
    sport_buf[22:24] = (150).to_bytes(2, "little")
    dec_sport = hws.parse_history_records("SPORT", bytes(sport_buf))
    assert dec_sport["record_count"] == 2
    assert dec_sport["total_steps"] == 500


def test_decode_heart_blood_all_and_body_history() -> None:
    heart = bytearray(6)
    heart[0:4] = (5000).to_bytes(4, "little")
    heart[5] = 68
    dec_h = hws.parse_history_records("HEART", bytes(heart))
    assert dec_h["record_count"] == 1
    assert dec_h["last_valid"]["value"] == 68

    blood = bytearray(8)
    blood[0:4] = (5100).to_bytes(4, "little")
    blood[5], blood[6], blood[7] = 120, 78, 70
    dec_b = hws.parse_history_records("BLOOD", bytes(blood))
    assert dec_b["last_valid"]["systolic"] == 120
    assert dec_b["last_valid"]["diastolic"] == 78

    all_rec = bytearray(20)
    all_rec[0:4] = (5200).to_bytes(4, "little")
    all_rec[4:6] = (4321).to_bytes(2, "little")
    all_rec[6], all_rec[7], all_rec[8], all_rec[9] = 66, 118, 76, 98
    all_rec[11] = 45
    dec_a = hws.parse_history_records("ALL", bytes(all_rec))
    assert dec_a["max_steps_day_total"] == 4321
    assert dec_a["last_valid"] == {
        "hr": 66,
        "spo2": 98,
        "hrv": 45,
        "systolic": 118,
        "diastolic": 76,
    }

    body = bytearray(28)
    body[0:4] = (5300).to_bytes(4, "little")
    body[6], body[8] = 52, 24
    dec_body = hws.parse_history_records("BODY", bytes(body))
    assert dec_body["last_valid"]["hrv"] == 52
    assert dec_body["last_valid"]["stress"] == 24


# ---------------------------------------------------------------------------
# 6. 0x032F Live PPG & Wear Detection Parsers
# ---------------------------------------------------------------------------


def test_live_ppg_frames_and_wear_evaluation() -> None:
    assert hws.decode_frame(hws.build_measure_start_frame("HR")) == (hws.OP_MEASURE, b"\x01\x00")
    assert hws.decode_frame(hws.build_measure_stop_frame("BP")) == (hws.OP_MEASURE, b"\x00\x01")
    assert hws.decode_frame(hws.build_measure_start_frame("SPO2")) == (hws.OP_MEASURE, b"\x01\x02")
    assert hws.decode_frame(hws.build_realtime_hr_frame(True)) == (
        hws.OP_REALTIME_HR,
        b"\x01\x01\x02",
    )
    assert hws.decode_frame(hws.build_realtime_hr_frame(False)) == (
        hws.OP_REALTIME_HR,
        b"\x00\x01\x02",
    )

    assert hws.parse_measure_ack(b"\x00")["accepted"] is True
    assert hws.parse_measure_ack(b"\x05")["accepted"] is False
    assert hws.parse_measure_ack(b"\xfc")["unsupported"] is True

    hr = hws.parse_live_ppg_frame(hws.OP_LIVE_HR, bytes([74]))
    bp = hws.parse_live_ppg_frame(hws.OP_LIVE_BP, bytes([116, 75]))
    spo2 = hws.parse_live_ppg_frame(hws.OP_LIVE_SPO2, bytes([97]))
    done_worn = hws.parse_live_ppg_frame(hws.OP_MEASURE_DONE, bytes([0, 1]))
    done_unworn = hws.parse_live_ppg_frame(hws.OP_MEASURE_DONE, bytes([0, 2]))

    assert hr and hr["hr"] == 74 and hr["valid"] is True
    assert bp and bp["systolic"] == 116 and bp["diastolic"] == 75 and bp["valid"] is True
    assert spo2 and spo2["spo2"] == 97 and spo2["valid"] is True
    assert done_worn and done_worn["status"] == "done" and done_worn["worn"] is True
    assert done_unworn and done_unworn["status"] == "not_worn" and done_unworn["worn"] is False

    # Wear synthesis verdicts
    assert (
        hws.evaluate_wear_status(
            device_info={"charging": True},
            live_ppg_results={},
        )["verdict"]
        == "charging"
    )
    assert (
        hws.evaluate_wear_status(
            device_info={"charging": False},
            live_ppg_results={"HEART_RATE": {"done_status_code": 2, "valid_sample_count": 0}},
        )["verdict"]
        == "not_worn"
    )
    assert (
        hws.evaluate_wear_status(
            device_info={"charging": False},
            live_ppg_results={"HEART_RATE": {"done_status_code": 1, "valid_sample_count": 2}},
        )["verdict"]
        == "worn"
    )
    assert (
        hws.evaluate_wear_status(
            device_info={"charging": False},
            live_ppg_results={},
            skip_live_ppg=True,
        )["verdict"]
        == "unknown_bench"
    )


# ---------------------------------------------------------------------------
# 7. OTA Safety Guard (matches test_flasher_safety.py discipline)
# ---------------------------------------------------------------------------


def test_ota_guard_refuses_without_confirm_flag(tmp_path: Path) -> None:
    fake_ufw = tmp_path / "synthetic.ufw"
    fake_ufw.write_bytes(b"UFW")

    p = _run_cli(["--dry-run", "--mac", SYNTHETIC_MAC, "--ota-ufw", str(fake_ufw)])
    assert p.returncode == hws.EXIT_CONFIRM_REQUIRED
    assert "--i-confirm-flash" in (p.stderr + p.stdout)


def test_ota_guard_refuses_without_mac(tmp_path: Path) -> None:
    fake_ufw = tmp_path / "synthetic.ufw"
    fake_ufw.write_bytes(b"UFW")

    p = _run_cli(["--dry-run", "--ota-ufw", str(fake_ufw), "--i-confirm-flash"])
    assert p.returncode == 2
    assert "--mac" in (p.stderr + p.stdout)


def test_ota_guard_refuses_confirm_without_ufw() -> None:
    p = _run_cli(["--dry-run", "--mac", SYNTHETIC_MAC, "--i-confirm-flash"])
    assert p.returncode == 3
    assert "--ota-ufw" in (p.stderr + p.stdout)


def test_ota_guard_refuses_missing_ufw_file_in_live_mode(tmp_path: Path) -> None:
    missing = tmp_path / "does-not-exist.ufw"
    enabled, code, msg = hws.validate_ota_guard(
        missing, True, SYNTHETIC_MAC, require_existing_file=True
    )
    assert enabled is False
    assert code == 3
    assert msg and "not found" in msg


def test_ota_guard_allows_when_all_three_flags_explicit(tmp_path: Path) -> None:
    fake_ufw = tmp_path / "synthetic.ufw"
    fake_ufw.write_bytes(b"UFW")
    p = _run_cli(
        [
            "--dry-run",
            "--mac",
            SYNTHETIC_MAC,
            "--ota-ufw",
            str(fake_ufw),
            "--i-confirm-flash",
        ]
    )
    assert p.returncode == 0
    out = json.loads(p.stdout)
    assert out["safety_guards"]["ota_enabled"] is True
    ota_step = next(s for s in out["test_matrix"] if s["name"] == "otaRoundTrip")
    assert ota_step["enabled"] is True
    assert ota_step["ota_ufw"] == str(fake_ufw)


# ---------------------------------------------------------------------------
# 8. CLI --dry-run, Lazy bleak Import, and Hygiene Checks
# ---------------------------------------------------------------------------


def test_cli_dry_run_succeeds_without_bleak_and_prints_json_matrix(tmp_path: Path) -> None:
    out_file = tmp_path / "smoke_dry_run.json"
    p = _run_cli(
        [
            "--dry-run",
            "--skip-live-ppg",
            "--set-time-iso",
            "2026-12-16T22:00:00+00:00",
            "--json-out",
            str(out_file),
        ]
    )
    assert p.returncode == 0, p.stderr
    data = json.loads(p.stdout)
    assert data == json.loads(out_file.read_text(encoding="utf-8"))
    assert data["mode"] == "dry-run"
    assert data["safety_guards"]["history_delete_0x0540_0x054F_refused"] is True
    assert data["safety_guards"]["set_user_info_0x0103_refused"] is True
    assert data["safety_guards"]["ota_enabled"] is False
    assert data["self_checks"]["crc16_vectors_ok"] is True

    names = [step["name"] for step in data["test_matrix"]]
    assert names == [
        "deviceInfo",
        "setTime",
        "historySync",
        "getDeviceLog",
        "livePPG",
        "wearStatus",
        "otaRoundTrip",
    ]
    live_step = next(s for s in data["test_matrix"] if s["name"] == "livePPG")
    assert live_step["enabled"] is False
    assert live_step["skipped_reason"] == "--skip-live-ppg"


def test_live_mode_requires_mac_argument() -> None:
    p = _run_cli([])
    assert p.returncode == 2
    assert "--mac" in (p.stderr + p.stdout)


def test_in_process_dry_run_succeeds_with_bleak_blocked(
    monkeypatch: pytest.MonkeyPatch, capsys: pytest.CaptureFixture[str]
) -> None:
    monkeypatch.setitem(sys.modules, "bleak", None)
    rc = hws.main(["--dry-run", "--skip-live-ppg"])
    assert rc == 0
    payload = json.loads(capsys.readouterr().out)
    assert payload["mode"] == "dry-run"
    assert payload["self_checks"]["parsers_ok"] is True


def test_no_top_level_bleak_import_and_no_hardcoded_lab_defaults() -> None:
    source = SCRIPT.read_text(encoding="utf-8")
    tree = ast.parse(source)

    # bleak must never be imported at module top level
    for node in tree.body:
        if isinstance(node, ast.Import):
            for alias in node.names:
                assert not alias.name.startswith("bleak")
        elif isinstance(node, ast.ImportFrom):
            assert not (node.module or "").startswith("bleak")

    # No personal paths or default MAC/UFW constants in tool source
    for forbidden in ("/home/", "DEFAULT_MAC", "DEFAULT_UFW"):
        assert forbidden not in source, f"forbidden marker {forbidden!r} found in {SCRIPT.name}"
