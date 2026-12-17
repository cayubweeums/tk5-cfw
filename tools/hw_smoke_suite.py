#!/usr/bin/env python3
"""TK5 Phase 2 Layer 3 repeatable BLE hardware smoke suite.

Pure-Python YCBT framing, Orbit swap/nibble CRC16, packet parsers, safety guards,
and --dry-run work without bleak installed so host CI tests always run cleanly.
Live BLE execution (--mac <MAC> without --dry-run) imports bleak lazily.

Safety guarantees (unconditional):
- Refuses any 0x0540..0x054F history-delete opcode (ValueError).
- Never encodes or sends setUserInfo (0x0103).
- Never runs OTA round-trip unless ALL THREE of --ota-ufw <path>,
  --i-confirm-flash, and exact --mac <MAC> are explicitly provided.
- Never embeds a default MAC address or firmware path.
"""
from __future__ import annotations

import argparse
import asyncio
import json
import re
import subprocess
import sys
import time
from datetime import datetime, timezone
from pathlib import Path
from typing import Any

# --- GATT UUIDs (src/ycbt/gatt_fw.h + gatt_fw.c) ---
YCBT_SERVICE_UUID = "be940000-7333-be46-b7ae-689e71722bd5"
YCBT_CMD_CHAR_UUID = "be940001-7333-be46-b7ae-689e71722bd5"
YCBT_DATA_CHAR_UUID = "be940003-7333-be46-b7ae-689e71722bd5"
AE00_SERVICE_UUID = "0000ae00-0000-1000-8000-00805f9b34fb"
AE01_CHAR_UUID = "0000ae01-0000-1000-8000-00805f9b34fb"
AE02_CHAR_UUID = "0000ae02-0000-1000-8000-00805f9b34fb"

# --- YCBT Opcodes (src/ycbt/rx_dispatch.h, deviceinfo_fw.h, measure_fw.h, history_fw.h) ---
OP_SET_TIME = 0x0100
OP_SET_USER_INFO = 0x0103  # Forbidden: never send setUserInfo
OP_DEVICE_INFO = 0x0200
OP_GET_DEVICE_LOG = 0x0208
OP_REALTIME_HR = 0x0309
OP_MEASURE = 0x032F
OP_MEASURE_DONE = 0x040E
OP_HISTORY_GROUP = 0x05
OP_HISTORY_END = 0x0580
OP_LIVE_HR = 0x0601
OP_LIVE_SPO2 = 0x0602
OP_LIVE_BP = 0x0603
OP_LIVE_HRV = 0x0603
OP_LIVE_STRESS = 0x0610

DEVICE_INFO_MAGIC = b"GC"
EPOCH_2000 = 946684800  # seconds from 1970-01-01 to 2000-01-01

# Read-only history sub-opcodes (0x05 << 8 | sub). Delete opcodes 0x0540..0x054F are refused.
HISTORY_TYPES: dict[str, int] = {
    "SPORT": 0x02,
    "SLEEP": 0x04,
    "HEART": 0x06,
    "BLOOD": 0x08,
    "ALL": 0x09,
    "SPO2": 0x1A,
    "BODY": 0x33,
}
DEFAULT_SMOKE_HISTORY_TYPES: tuple[str, ...] = (
    "SPORT",
    "SLEEP",
    "HEART",
    "BLOOD",
    "ALL",
    "BODY",
)
HISTORY_NO_DATA_MAX_PAYLOAD = 9

# Live PPG measurement types (src/ycbt/measure_fw.h + live_tx_fw.h)
MEASURE_TYPES: dict[str, int] = {
    "HEART_RATE": 0,
    "BLOOD_PRESSURE": 1,
    "SPO2": 2,
    "HRV": 10,
    "STRESS": 12,
}
LIVE_FRAME_TYPES: dict[str, int] = {
    "HEART_RATE": OP_LIVE_HR,
    "BLOOD_PRESSURE": OP_LIVE_BP,
    "SPO2": OP_LIVE_SPO2,
    "HRV": OP_LIVE_HRV,
    "STRESS": OP_LIVE_STRESS,
}
DEFAULT_LIVE_PPG_METRICS: tuple[str, ...] = (
    "HEART_RATE",
    "BLOOD_PRESSURE",
    "SPO2",
)

# Sleep stage enum (2..6) emitted by CFW USERLOG "S:%u" and stock FSM lines.
SLEEP_STAGE_NAMES: dict[int, str] = {
    2: "light",
    3: "deep",
    4: "rem",
    5: "awake",
    6: "end",
}
HISTORY_SLEEP_FORM_STAGES: dict[int, str] = {
    0xF1: "DEEP",
    0xF2: "LIGHT",
    0xF3: "REM",
    0xF4: "AWAKE",
}
_CFW_STAGE_RE = re.compile(r"(?:^|[^A-Za-z0-9])S:([2-6])(?:[^0-9]|$)")
_FSM_STAGE_CODES: dict[str, int] = {
    "LIGHT": 2,
    "DEEP": 3,
    "REM": 4,
    "WAKE": 5,
    "AWAKE": 5,
    "END": 6,
}
_FSM_STAGE_RE = re.compile(
    r"\b(?:START|LIGHT|DEEP|REM|AWAKE|END|ASLEEP)\s*->\s*(LIGHT|DEEP|REM|AWAKE|WAKE|END)\b"
)
_WEAR_LOG_RE = re.compile(r"\b(?:wear|prox|unworn|abandon)\b", re.IGNORECASE)
_MAC_RE = re.compile(r"^[0-9A-Fa-f]{2}(?::[0-9A-Fa-f]{2}){5}$")

EXIT_CONFIRM_REQUIRED = 99
DEFAULT_COMMAND_TIMEOUT_S = 5.0
DEFAULT_GDL_FIRST_WAIT_S = 6.0
DEFAULT_GDL_IDLE_WAIT_S = 3.0
DEFAULT_GDL_MAX_WAIT_S = 30.0
DEFAULT_OTA_SETTLE_S = 35.0
MIN_OTA_BATTERY_PCT = 30


class SafetyGuardError(ValueError):
    """Raised when an unsafe opcode or unconfirmed flash action is attempted."""


# ---------------------------------------------------------------------------
# CRC16, framing, and unconditional protocol safety guards
# ---------------------------------------------------------------------------


def crc16(data: bytes, seed: int = 0xFFFF) -> int:
    """Orbit / TK5 stock swap+nibble CRC16 (matches FUN_01e092f0 / crc16_fw.c)."""
    s = seed & 0xFFFF
    for b in data:
        s = ((s << 8) & 0xFF00) | ((s >> 8) & 0xFF)
        s ^= b
        s ^= (s & 0xFF) >> 4
        s ^= (s << 12) & 0xFFFF
        s ^= ((s & 0xFF) << 5) & 0xFFFF
    return s & 0xFFFF


def is_history_delete_opcode(ftype: int) -> bool:
    """True iff ftype is in the 0x0540..0x054F history-delete group."""
    return ((ftype >> 8) & 0xFF) == OP_HISTORY_GROUP and 0x40 <= (ftype & 0xFF) <= 0x4F


def is_forbidden_opcode(ftype: int) -> bool:
    """True for any opcode unconditionally banned by the smoke suite."""
    return is_history_delete_opcode(ftype) or (ftype & 0xFFFF) == OP_SET_USER_INFO


def encode_frame(ftype: int, payload: bytes = b"") -> bytes:
    """Encode a YCBT wire frame after enforcing unconditional safety guards.

    Wire layout: [type_hi, type_lo, total_lo, total_hi, payload..., crc_lo, crc_hi]
    where total = len(payload) + 6 and CRC16 covers bytes [0 .. total-3].
    """
    if not (0 <= ftype <= 0xFFFF):
        raise ValueError(f"ftype out of u16 range: {ftype:#x}")
    if is_history_delete_opcode(ftype):
        raise SafetyGuardError(
            f"REFUSED: history-delete opcode 0x{ftype:04X} (0x0540..0x054F) is forbidden"
        )
    if ftype == OP_SET_USER_INFO:
        raise SafetyGuardError(
            f"REFUSED: setUserInfo opcode 0x{ftype:04X} is forbidden by smoke suite"
        )
    total = len(payload) + 6
    if total > 0xFFFF:
        raise ValueError(f"frame payload too large: {len(payload)} bytes")
    head = bytes([(ftype >> 8) & 0xFF, ftype & 0xFF, total & 0xFF, (total >> 8) & 0xFF]) + payload
    c = crc16(head)
    return head + bytes([c & 0xFF, (c >> 8) & 0xFF])


def decode_frame(raw: bytes) -> tuple[int, bytes] | None:
    """Decode and CRC-verify a YCBT wire frame. Returns (ftype, payload) or None."""
    if len(raw) < 6:
        return None
    declared = raw[2] | (raw[3] << 8)
    if declared != len(raw):
        return None
    expected_crc = raw[-2] | (raw[-1] << 8)
    if crc16(raw[:-2]) != expected_crc:
        return None
    ftype = (raw[0] << 8) | raw[1]
    return ftype, bytes(raw[4:-2])


def validate_mac(mac: str) -> str:
    """Validate and normalize a colon-separated 6-byte BLE MAC address."""
    cleaned = mac.strip()
    if not _MAC_RE.match(cleaned):
        raise ValueError(f"invalid BLE MAC address: {mac!r} (expected XX:XX:XX:XX:XX:XX)")
    return cleaned.upper()


def validate_ota_guard(
    ota_ufw: Path | None,
    confirm_flash: bool,
    mac: str | None,
    *,
    require_existing_file: bool = True,
) -> tuple[bool, int, str | None]:
    """Enforce OTA round-trip safety gate.

    Returns (ota_enabled, exit_code, error_message).
    OTA is allowed ONLY when --ota-ufw, --i-confirm-flash, and a valid --mac
    are ALL explicitly provided.
    """
    if ota_ufw is None and not confirm_flash:
        return (False, 0, None)
    if ota_ufw is None and confirm_flash:
        return (
            False,
            3,
            "REFUSED: --i-confirm-flash requires --ota-ufw <path> and --mac <MAC>",
        )
    assert ota_ufw is not None
    if not confirm_flash:
        return (
            False,
            EXIT_CONFIRM_REQUIRED,
            "REFUSED: OTA round-trip requires --i-confirm-flash alongside --ota-ufw and --mac",
        )
    if not mac:
        return (
            False,
            2,
            "REFUSED: OTA round-trip requires exact --mac <MAC>",
        )
    try:
        validate_mac(mac)
    except ValueError as err:
        return (False, 2, f"REFUSED: {err}")
    if require_existing_file and not ota_ufw.is_file():
        return (False, 3, f"REFUSED: --ota-ufw file not found: {ota_ufw}")
    return (True, 0, None)


def assert_ota_allowed(
    ota_ufw: Path | None,
    confirm_flash: bool,
    mac: str | None,
    *,
    require_existing_file: bool = True,
) -> bool:
    """Raise SafetyGuardError if OTA flags violate safety policy; return ota_enabled."""
    enabled, code, msg = validate_ota_guard(
        ota_ufw, confirm_flash, mac, require_existing_file=require_existing_file
    )
    if code != 0:
        raise SafetyGuardError(msg or "OTA refused by safety guard")
    return enabled


# ---------------------------------------------------------------------------
# Validity helpers & ring timestamp conversion
# ---------------------------------------------------------------------------


def valid_hr(v: int) -> bool:
    return 30 <= v <= 220


def valid_spo2(v: int) -> bool:
    return 70 <= v <= 100


def valid_bp(sys_v: int, dia_v: int) -> bool:
    return 70 <= sys_v <= 230 and 40 <= dia_v <= 150 and sys_v > dia_v


def valid_hrv(v: int) -> bool:
    return 1 <= v <= 250


def ring_time_iso(raw: int) -> str | None:
    """Convert ring seconds-since-2000-01-01 to ISO-8601 UTC string (None if 0)."""
    if raw == 0:
        return None
    dt = datetime.fromtimestamp(EPOCH_2000 + raw, tz=timezone.utc)
    return dt.isoformat()


# ---------------------------------------------------------------------------
# Check 1: 0x0200 deviceInfo
# ---------------------------------------------------------------------------


def build_device_info_frame() -> bytes:
    """Build 0x0200 deviceInfo request frame with 'GC' payload."""
    return encode_frame(OP_DEVICE_INFO, DEVICE_INFO_MAGIC)


def parse_device_info(payload: bytes) -> dict[str, Any]:
    """Parse 0x0200 deviceInfo reply payload (src/ycbt/deviceinfo_fw.c layout).

    Stock 24-byte reply:
      [0..1] device_id (u16 LE, e.g. 0x00A3)
      [2]    fw_minor  (e.g. 0x14 -> 20)
      [3]    fw_major  (e.g. 0x01 -> 1)
      [4]    charge_flag (0=discharging, non-zero=charging/seated)
      [5]    battery_pct (0..100)
      [6]    flag_xor1
    """
    if len(payload) == 1 and payload[0] in (0xFE, 0xFC):
        raise ValueError(f"deviceInfo error status 0x{payload[0]:02X}")
    if len(payload) < 6:
        raise ValueError(f"deviceInfo payload too short: {len(payload)} bytes (expected >=6)")
    device_id = payload[0] | (payload[1] << 8)
    fw_minor = payload[2]
    fw_major = payload[3]
    charge_flag = payload[4]
    battery_pct = payload[5]
    return {
        "device_id": device_id,
        "fw_major": fw_major,
        "fw_minor": fw_minor,
        "firmware": f"{fw_major}.{fw_minor}",
        "charge_flag": charge_flag,
        "charging": bool(charge_flag),
        "battery_pct": battery_pct,
        "flag_byte6": payload[6] if len(payload) > 6 else None,
        "raw_hex": payload.hex(),
    }


# ---------------------------------------------------------------------------
# Check 2: 0x0100 setTime
# ---------------------------------------------------------------------------


def build_set_time_payload(dt: datetime | None = None) -> bytes:
    """Encode 8-byte YCBT 0x0100 setTime payload:
    [year_lo, year_hi, month, day, hour, minute, second, weekday(0=Mon..6=Sun)].
    """
    target = dt if dt is not None else datetime.now().astimezone()
    if not (2000 <= target.year <= 2099):
        raise ValueError(f"setTime year out of supported range 2000..2099: {target.year}")
    return bytes(
        [
            target.year & 0xFF,
            (target.year >> 8) & 0xFF,
            target.month,
            target.day,
            target.hour,
            target.minute,
            target.second,
            target.weekday(),
        ]
    )


def build_set_time_frame(dt: datetime | None = None) -> bytes:
    """Build 0x0100 setTime frame for the given (or current local) timestamp."""
    return encode_frame(OP_SET_TIME, build_set_time_payload(dt))


def parse_set_time_ack(payload: bytes) -> dict[str, Any]:
    """Parse 0x0100 setTime 1-byte ACK reply."""
    if not payload:
        raise ValueError("setTime ACK payload is empty")
    status = payload[0]
    return {
        "status": status,
        "ok": status == 0,
        "unsupported": status == 0xFC,
        "raw_hex": payload.hex(),
    }


# ---------------------------------------------------------------------------
# Check 3: 0x0208 GetDeviceLog (USERLOG + mid-sleep S:2..S:6 markers)
# ---------------------------------------------------------------------------


def build_get_device_log_frame() -> bytes:
    """Build 0x0208 GetDeviceLog request frame."""
    return encode_frame(OP_GET_DEVICE_LOG)


def is_device_log_final_payload(payload: bytes) -> bool:
    """True when a 0x0208 USERLOG frame carries the 0xFF final-chunk marker."""
    return bool(payload) and payload[0] == 0xFF


def device_log_payload_text(payload: bytes) -> str:
    """Extract printable ASCII from one 0x0208 chunk (skips short <=2B ACK)."""
    if len(payload) <= 2:
        return ""
    body = payload[1:] if payload[0] in (0x02, 0xFF) else payload
    return "".join(chr(b) if 32 <= b < 127 else "\n" for b in body)


def extract_device_log_lines(payloads: list[bytes]) -> list[str]:
    """Flatten streamed 0x0208 reply payloads into stripped non-empty lines."""
    text = "\n".join(device_log_payload_text(p) for p in payloads)
    return [ln.strip() for ln in text.splitlines() if ln.strip()]


def parse_device_log(payloads_or_lines: list[bytes] | list[str] | str) -> dict[str, Any]:
    """Parse USERLOG frames or lines, extracting mid-sleep S:2..S:6 and FSM markers."""
    final_marker_seen = False
    frame_count = 0
    if isinstance(payloads_or_lines, str):
        lines = [ln.strip() for ln in payloads_or_lines.splitlines() if ln.strip()]
    elif payloads_or_lines and isinstance(payloads_or_lines[0], (bytes, bytearray)):
        raw_list = [bytes(p) for p in payloads_or_lines if isinstance(p, (bytes, bytearray))]
        frame_count = len(raw_list)
        final_marker_seen = any(is_device_log_final_payload(p) for p in raw_list)
        lines = extract_device_log_lines(raw_list)
    else:
        lines = [str(ln).strip() for ln in payloads_or_lines if str(ln).strip()]

    last_code: int | None = None
    last_line: str | None = None
    last_source: str | None = None
    midsleep_markers: list[dict[str, Any]] = []
    fsm_transitions: list[dict[str, Any]] = []
    wear_log_lines: list[str] = []

    for ln in lines:
        if _WEAR_LOG_RE.search(ln):
            wear_log_lines.append(ln)
        if "Reset source:" in ln:
            # Reboot clears live sleep FSM RAM; do not carry pre-reset stages forward.
            last_code = None
            last_line = None
            last_source = None
            continue
        m_cfw = _CFW_STAGE_RE.search(ln)
        if m_cfw:
            code = int(m_cfw.group(1))
            name = SLEEP_STAGE_NAMES[code]
            midsleep_markers.append({"code": code, "stage": name, "line": ln})
            last_code = code
            last_line = ln
            last_source = "cfw"
            continue
        m_fsm = _FSM_STAGE_RE.search(ln)
        if m_fsm:
            code = _FSM_STAGE_CODES[m_fsm.group(1)]
            name = SLEEP_STAGE_NAMES[code]
            fsm_transitions.append({"code": code, "stage": name, "line": ln})
            last_code = code
            last_line = ln
            last_source = "fsm"

    return {
        "frame_count": frame_count,
        "line_count": len(lines),
        "lines": lines,
        "final_marker_seen": final_marker_seen,
        "sleep_stage": SLEEP_STAGE_NAMES[last_code] if last_code is not None else None,
        "sleep_stage_code": last_code,
        "stage_source": last_source,
        "stage_line": last_line,
        "midsleep_markers": midsleep_markers,
        "s_marker_count": len(midsleep_markers),
        "fsm_transition_count": len(fsm_transitions),
        "wear_log_lines": wear_log_lines,
    }


# ---------------------------------------------------------------------------
# Check 4: 0x05xx read-only history sync (never 0x054x)
# ---------------------------------------------------------------------------


def resolve_history_sub(history_type: str | int) -> tuple[str, int]:
    """Resolve a history type name or sub-opcode while refusing delete range."""
    if isinstance(history_type, int):
        sub = history_type & 0xFF
        ftype = history_type if history_type > 0xFF else ((OP_HISTORY_GROUP << 8) | sub)
        if is_history_delete_opcode(ftype):
            raise SafetyGuardError(
                f"REFUSED: history-delete opcode 0x{ftype:04X} (0x0540..0x054F) is forbidden"
            )
        for name, val in HISTORY_TYPES.items():
            if val == (ftype & 0xFF):
                return name, val
        raise ValueError(f"unknown read-only history opcode: 0x{ftype:04X}")

    key = history_type.strip().upper()
    if key not in HISTORY_TYPES:
        raise ValueError(
            f"unknown history type {history_type!r}; allowed: {', '.join(HISTORY_TYPES)}"
        )
    return key, HISTORY_TYPES[key]


def build_history_request_frame(history_type: str | int) -> bytes:
    """Build a read-only 0x05xx history pull request frame."""
    _, sub = resolve_history_sub(history_type)
    return encode_frame((OP_HISTORY_GROUP << 8) | sub)


def build_history_end_ack_frame(ok: bool = True) -> bytes:
    """Build 0x0580 history stream end ACK (0=OK, 4=NACK). Not a delete frame."""
    return encode_frame(OP_HISTORY_END, bytes([0 if ok else 4]))


def verify_history_end(buf: bytes, end_payload: bytes) -> bool:
    """Verify 0x0580 end frame total length (u16@2) and CRC16 (u16@4)."""
    if len(end_payload) < 6:
        return False
    expected_len = end_payload[2] | (end_payload[3] << 8)
    expected_crc = end_payload[4] | (end_payload[5] << 8)
    return expected_len == (len(buf) & 0xFFFF) and crc16(buf) == expected_crc


def parse_history_records(name: str, data: bytes) -> dict[str, Any]:
    """Decode assembled read-only history payload bytes by history type."""
    key = name.strip().upper()
    out: dict[str, Any] = {"type": key, "byte_count": len(data)}

    if key == "SLEEP":
        sessions: list[dict[str, Any]] = []
        o = 0
        while o < len(data):
            if o + 20 > len(data):
                out["trailing_bytes"] = len(data) - o
                break
            rec_len = data[o + 2] | (data[o + 3] << 8)
            if rec_len < 20 or o + rec_len > len(data):
                out["malformed_at"] = o
                break
            start_raw = int.from_bytes(data[o + 4 : o + 8], "little")
            end_raw = int.from_bytes(data[o + 8 : o + 12], "little")
            segs: list[dict[str, Any]] = []
            for i in range((rec_len - 20) // 8):
                s = o + 20 + i * 8
                stage = HISTORY_SLEEP_FORM_STAGES.get(data[s])
                if stage is None:
                    continue
                ts = int.from_bytes(data[s + 1 : s + 5], "little")
                dur = data[s + 5] | (data[s + 6] << 8) | (data[s + 7] << 16)
                segs.append({"stage": stage, "start": ring_time_iso(ts), "duration_sec": dur})
            sessions.append(
                {
                    "start": ring_time_iso(start_raw),
                    "end": ring_time_iso(end_raw),
                    "start_raw": start_raw,
                    "end_raw": end_raw,
                    "in_progress_flag": end_raw <= start_raw,
                    "segment_count": len(segs),
                    "segments": segs,
                }
            )
            o += rec_len
        out["record_count"] = len(sessions)
        out["sleep_sessions"] = sessions
        return out

    if key == "SPORT":
        buckets: list[dict[str, Any]] = []
        total_steps = 0
        for o in range(0, len(data) - 13, 14):
            start_raw = int.from_bytes(data[o : o + 4], "little")
            end_raw = int.from_bytes(data[o + 4 : o + 8], "little")
            steps = data[o + 8] | (data[o + 9] << 8)
            dist = data[o + 10] | (data[o + 11] << 8)
            kcal = data[o + 12] | (data[o + 13] << 8)
            total_steps += steps
            buckets.append(
                {
                    "start": ring_time_iso(start_raw),
                    "end": ring_time_iso(end_raw),
                    "steps": steps,
                    "distance_m": dist,
                    "kcal": kcal,
                }
            )
        out["record_count"] = len(buckets)
        out["total_steps"] = total_steps
        out["buckets"] = buckets
        return out

    if key in ("HEART", "SPO2"):
        recs: list[dict[str, Any]] = []
        for o in range(0, len(data) - 5, 6):
            ts = int.from_bytes(data[o : o + 4], "little")
            val = data[o + 5]
            ok = valid_hr(val) if key == "HEART" else valid_spo2(val)
            recs.append({"time": ring_time_iso(ts), "value": val, "valid": ok})
        last_valid = next((r for r in reversed(recs) if r["valid"]), None)
        out["record_count"] = len(recs)
        out["last_valid"] = last_valid
        out["records"] = recs
        return out

    if key == "BLOOD":
        recs = []
        for o in range(0, len(data) - 7, 8):
            ts = int.from_bytes(data[o : o + 4], "little")
            sys_v, dia_v, hr_v = data[o + 5], data[o + 6], data[o + 7]
            recs.append(
                {
                    "time": ring_time_iso(ts),
                    "systolic": sys_v,
                    "diastolic": dia_v,
                    "hr": hr_v,
                    "valid": valid_bp(sys_v, dia_v),
                }
            )
        last_valid = next((r for r in reversed(recs) if r["valid"]), None)
        out["record_count"] = len(recs)
        out["last_valid"] = last_valid
        out["records"] = recs
        return out

    if key == "ALL":
        recs = []
        max_steps = 0
        last_valid_vitals: dict[str, int] = {}
        for o in range(0, len(data) - 19, 20):
            ts = int.from_bytes(data[o : o + 4], "little")
            steps = data[o + 4] | (data[o + 5] << 8)
            hr_v, sys_v, dia_v = data[o + 6], data[o + 7], data[o + 8]
            spo2_v, resp_v, hrv_v = data[o + 9], data[o + 10], data[o + 11]
            if steps > max_steps:
                max_steps = steps
            recs.append(
                {
                    "time": ring_time_iso(ts),
                    "steps_day_total": steps,
                    "hr": hr_v,
                    "systolic": sys_v,
                    "diastolic": dia_v,
                    "spo2": spo2_v,
                    "resp": resp_v,
                    "hrv": hrv_v,
                }
            )
        for r in reversed(recs):
            if "hr" not in last_valid_vitals and valid_hr(r["hr"]):
                last_valid_vitals["hr"] = r["hr"]
            if "spo2" not in last_valid_vitals and valid_spo2(r["spo2"]):
                last_valid_vitals["spo2"] = r["spo2"]
            if "hrv" not in last_valid_vitals and valid_hrv(r["hrv"]):
                last_valid_vitals["hrv"] = r["hrv"]
            if "systolic" not in last_valid_vitals and valid_bp(r["systolic"], r["diastolic"]):
                last_valid_vitals["systolic"] = r["systolic"]
                last_valid_vitals["diastolic"] = r["diastolic"]
        out["record_count"] = len(recs)
        out["max_steps_day_total"] = max_steps
        out["last_valid"] = last_valid_vitals or None
        out["records"] = recs
        return out

    if key == "BODY":
        recs = []
        for o in range(0, len(data) - 27, 28):
            ts = int.from_bytes(data[o : o + 4], "little")
            hrv_v, stress_v = data[o + 6], data[o + 8]
            recs.append(
                {
                    "time": ring_time_iso(ts),
                    "hrv": hrv_v,
                    "stress": stress_v,
                    "valid": valid_hrv(hrv_v),
                }
            )
        last_valid = next((r for r in reversed(recs) if r["valid"]), None)
        out["record_count"] = len(recs)
        out["last_valid"] = last_valid
        out["records"] = recs
        return out

    raise ValueError(f"unsupported history type for decode: {name!r}")


# ---------------------------------------------------------------------------
# Check 5 & 6: 0x032F live PPG (HR/BP/SpO2) and wear status
# ---------------------------------------------------------------------------


def _resolve_mtype(metric: str | int) -> tuple[str, int]:
    if isinstance(metric, int):
        for name, val in MEASURE_TYPES.items():
            if val == metric:
                return name, val
        raise ValueError(f"unknown measure mtype: {metric}")
    key = metric.strip().upper()
    aliases = {"HR": "HEART_RATE", "BP": "BLOOD_PRESSURE", "SPO2": "SPO2"}
    key = aliases.get(key, key)
    if key not in MEASURE_TYPES:
        raise ValueError(f"unknown measure metric {metric!r}; allowed: {', '.join(MEASURE_TYPES)}")
    return key, MEASURE_TYPES[key]


def build_measure_start_frame(metric: str | int) -> bytes:
    """Build 0x032F start measurement frame ([1, mtype])."""
    _, mtype = _resolve_mtype(metric)
    return encode_frame(OP_MEASURE, bytes([1, mtype]))


def build_measure_stop_frame(metric: str | int) -> bytes:
    """Build 0x032F stop measurement frame ([0, mtype])."""
    _, mtype = _resolve_mtype(metric)
    return encode_frame(OP_MEASURE, bytes([0, mtype]))


def build_realtime_hr_frame(enable: bool) -> bytes:
    """Build 0x0309 realtime HR stream toggle ([1|0, 1, 2])."""
    return encode_frame(OP_REALTIME_HR, bytes([1 if enable else 0, 1, 2]))


def parse_measure_ack(payload: bytes) -> dict[str, Any]:
    """Parse 0x032F start/stop ACK byte (0=accepted, 0xFC=unsupported, else rejected)."""
    if not payload:
        raise ValueError("0x032F measure ACK payload is empty")
    status = payload[0]
    return {
        "status": status,
        "accepted": status == 0,
        "unsupported": status == 0xFC,
        "raw_hex": payload.hex(),
    }


def parse_wear_done_frame(payload: bytes) -> dict[str, Any]:
    """Parse 0x040E measurement completion / wear-status notification payload.

    payload[1]: 0x01 = done (ring worn), 0x02 = NOT_WORN.
    """
    if len(payload) < 2:
        raise ValueError(f"0x040E payload too short: {len(payload)} bytes (expected >=2)")
    status_code = payload[1]
    if status_code == 1:
        status = "done"
        worn: bool | None = True
    elif status_code == 2:
        status = "not_worn"
        worn = False
    else:
        status = f"unknown_{status_code}"
        worn = None
    return {
        "kind": "done",
        "mtype_hint": payload[0],
        "status_code": status_code,
        "status": status,
        "worn": worn,
        "raw_hex": payload.hex(),
    }


def parse_live_ppg_frame(
    ftype: int,
    payload: bytes,
    *,
    metric: str | None = None,
) -> dict[str, Any] | None:
    """Parse a live 0x06xx PPG telemetry frame or 0x040E done/wear frame."""
    if ftype == OP_MEASURE_DONE:
        if len(payload) < 2:
            return None
        return parse_wear_done_frame(payload)

    if not payload:
        return None

    if ftype == OP_LIVE_HR:
        hr = payload[0]
        return {
            "kind": "HEART_RATE",
            "hr": hr,
            "valid": valid_hr(hr),
            "raw_hex": payload.hex(),
        }

    if ftype == OP_LIVE_SPO2:
        spo2 = payload[0]
        return {
            "kind": "SPO2",
            "spo2": spo2,
            "valid": valid_spo2(spo2),
            "raw_hex": payload.hex(),
        }

    if ftype == OP_LIVE_BP:
        if metric and metric.strip().upper() == "HRV":
            hrv = payload[0]
            return {
                "kind": "HRV",
                "hrv": hrv,
                "valid": valid_hrv(hrv),
                "raw_hex": payload.hex(),
            }
        if len(payload) < 2:
            return None
        sys_v, dia_v = payload[0], payload[1]
        return {
            "kind": "BLOOD_PRESSURE",
            "systolic": sys_v,
            "diastolic": dia_v,
            "valid": valid_bp(sys_v, dia_v),
            "raw_hex": payload.hex(),
        }

    if ftype == OP_LIVE_STRESS:
        val = payload[0]
        return {
            "kind": "STRESS",
            "stress": val,
            "valid": 1 <= val <= 100,
            "raw_hex": payload.hex(),
        }

    return None


def evaluate_wear_status(
    *,
    device_info: dict[str, Any] | None = None,
    live_ppg_results: dict[str, dict[str, Any]] | None = None,
    device_log: dict[str, Any] | None = None,
    skip_live_ppg: bool = False,
) -> dict[str, Any]:
    """Synthesize ring wear verdict from deviceInfo, live PPG 0x040E/samples, and USERLOG."""
    charging = bool(device_info.get("charging")) if device_info else False
    wear_log_lines = list((device_log or {}).get("wear_log_lines", []))

    saw_not_worn = False
    saw_worn_done = False
    saw_valid_ppg = False

    for res in (live_ppg_results or {}).values():
        if res.get("done_status_code") == 2 or res.get("worn") is False:
            saw_not_worn = True
        if res.get("done_status_code") == 1 or res.get("worn") is True:
            saw_worn_done = True
        if res.get("valid_sample_count", 0) > 0:
            saw_valid_ppg = True

    if charging:
        verdict = "charging"
        worn: bool | None = False
        reason = "deviceInfo charge_flag != 0 (case-seated / charging)"
    elif saw_not_worn and not saw_valid_ppg:
        verdict = "not_worn"
        worn = False
        reason = "0x040E reported NOT_WORN (status=2) during live PPG check"
    elif saw_valid_ppg or saw_worn_done:
        verdict = "worn"
        worn = True
        reason = "live PPG produced valid samples or 0x040E done (status=1)"
    elif skip_live_ppg:
        verdict = "unknown_bench"
        worn = None
        reason = "live PPG skipped (--skip-live-ppg); ring not charging"
    else:
        verdict = "unknown"
        worn = None
        reason = "no conclusive 0x040E wear status or valid PPG sample observed"

    return {
        "verdict": verdict,
        "worn": worn,
        "charging": charging,
        "saw_not_worn_frame": saw_not_worn,
        "saw_worn_done_frame": saw_worn_done,
        "saw_valid_ppg_sample": saw_valid_ppg,
        "wear_log_line_count": len(wear_log_lines),
        "wear_log_lines": wear_log_lines[:10],
        "reason": reason,
    }


# ---------------------------------------------------------------------------
# Dry-run self-verification & test matrix builder (zero BLE required)
# ---------------------------------------------------------------------------


def build_planned_test_matrix(
    *,
    set_time_dt: datetime,
    history_types: tuple[str, ...],
    skip_live_ppg: bool,
    ota_ufw: Path | None,
    ota_enabled: bool,
) -> list[dict[str, Any]]:
    """Return the ordered Phase 2 Layer 3 smoke test matrix with encoded wire frames."""
    di_frame = build_device_info_frame()
    st_frame = build_set_time_frame(set_time_dt)
    gdl_frame = build_get_device_log_frame()

    history_frames = {
        h: build_history_request_frame(h).hex() for h in history_types
    }
    live_frames = {
        m: {
            "start_frame_hex": build_measure_start_frame(m).hex(),
            "stop_frame_hex": build_measure_stop_frame(m).hex(),
            "live_rx_opcode": f"0x{LIVE_FRAME_TYPES[m]:04X}",
        }
        for m in DEFAULT_LIVE_PPG_METRICS
    }

    return [
        {
            "step": 1,
            "name": "deviceInfo",
            "opcode": f"0x{OP_DEVICE_INFO:04X}",
            "enabled": True,
            "tx_frame_hex": di_frame.hex(),
            "expects": "24B reply with fw_major.fw_minor, charge_flag, battery_pct",
        },
        {
            "step": 2,
            "name": "setTime",
            "opcode": f"0x{OP_SET_TIME:04X}",
            "enabled": True,
            "timestamp": set_time_dt.isoformat(),
            "tx_frame_hex": st_frame.hex(),
            "expects": "1B ACK status == 0x00",
        },
        {
            "step": 3,
            "name": "historySync",
            "opcode": "0x05xx (read-only)",
            "enabled": True,
            "history_types": list(history_types),
            "tx_frames_hex": history_frames,
            "end_ack_ok_hex": build_history_end_ack_frame(True).hex(),
            "expects": "header + data blocks + 0x0580 CRC/len match (0x054x strictly forbidden)",
        },
        {
            "step": 4,
            "name": "getDeviceLog",
            "opcode": f"0x{OP_GET_DEVICE_LOG:04X}",
            "enabled": True,
            "tx_frame_hex": gdl_frame.hex(),
            "expects": "USERLOG ASCII stream with idle timeout / 0xFF tail + optional S:2..S:6 markers",
        },
        {
            "step": 5,
            "name": "livePPG",
            "opcode": f"0x{OP_MEASURE:04X}",
            "enabled": not skip_live_ppg,
            "skipped_reason": "--skip-live-ppg" if skip_live_ppg else None,
            "metrics": live_frames,
            "expects": "HR (0x0601), BP (0x0603), SpO2 (0x0602) samples + guaranteed stop frame",
        },
        {
            "step": 6,
            "name": "wearStatus",
            "opcode": f"0x{OP_MEASURE_DONE:04X} + 0x{OP_DEVICE_INFO:04X} + 0x{OP_GET_DEVICE_LOG:04X}",
            "enabled": True,
            "expects": "wear verdict (worn / not_worn / charging / unknown_bench)",
        },
        {
            "step": 7,
            "name": "otaRoundTrip",
            "opcode": "AE00/RCSP (external ae00_ota_client.py)",
            "enabled": ota_enabled,
            "ota_ufw": str(ota_ufw) if ota_enabled and ota_ufw else None,
            "skipped_reason": None if ota_enabled else "requires --ota-ufw + --i-confirm-flash + --mac",
            "expects": "preflight -> dual-pass upgrade -> post-flash 0x0200 version proof",
        },
    ]


def run_dry_run_self_checks(
    *,
    set_time_dt: datetime,
    history_types: tuple[str, ...],
    skip_live_ppg: bool,
    mac: str | None,
    ota_ufw: Path | None,
    ota_enabled: bool,
) -> dict[str, Any]:
    """Validate CRC vectors, frame round-trips, parsers, and safety guards offline."""
    # 1. Known Orbit FrameTest.kt CRC16 vectors
    v1 = build_device_info_frame()
    if v1.hex() != "0200080047436fec":
        raise AssertionError(f"deviceInfo vector mismatch: {v1.hex()}")
    v2 = encode_frame(0x0220)
    if v2.hex() != "02200600c845":
        raise AssertionError(f"0x0220 vector mismatch: {v2.hex()}")
    if decode_frame(v1) != (OP_DEVICE_INFO, DEVICE_INFO_MAGIC):
        raise AssertionError("deviceInfo decode round-trip failed")

    # 2. Unconditional safety guard checks: 0x0540..0x054F and 0x0103 must refuse
    refused_deletes = 0
    for op in range(0x0540, 0x0550):
        try:
            encode_frame(op)
        except SafetyGuardError:
            refused_deletes += 1
        else:
            raise AssertionError(f"history-delete 0x{op:04X} was NOT refused")

    set_userinfo_refused = False
    try:
        encode_frame(OP_SET_USER_INFO, b"\x00")
    except SafetyGuardError:
        set_userinfo_refused = True
    if not set_userinfo_refused:
        raise AssertionError("setUserInfo 0x0103 was NOT refused")

    # 0x0580 history end ACK must remain permitted
    if decode_frame(build_history_end_ack_frame(True)) != (OP_HISTORY_END, b"\x00"):
        raise AssertionError("0x0580 ACK frame round-trip failed")

    # 3. Synthetic parser checks
    di_raw = bytearray(24)
    di_raw[0], di_raw[1], di_raw[2], di_raw[3], di_raw[4], di_raw[5] = 0xA3, 0x00, 0x17, 0x01, 0, 88
    di_parsed = parse_device_info(bytes(di_raw))
    assert di_parsed["firmware"] == "1.23" and di_parsed["battery_pct"] == 88

    st_ack = parse_set_time_ack(b"\x00")
    assert st_ack["ok"] is True

    gdl_parsed = parse_device_log(
        [
            b"\x02Log 1: <2026-12-16 01:00:00> [V1.23]S:2\n",
            b"\xffLog 2: <2026-12-16 01:30:00> [V1.23]S:3\n",
        ]
    )
    assert gdl_parsed["sleep_stage"] == "deep" and gdl_parsed["s_marker_count"] == 2

    sport_rec = bytearray(14)
    sport_rec[0:4] = (1000).to_bytes(4, "little")
    sport_rec[4:8] = (2800).to_bytes(4, "little")
    sport_rec[8:10] = (420).to_bytes(2, "little")
    sport_parsed = parse_history_records("SPORT", bytes(sport_rec))
    assert sport_parsed["total_steps"] == 420

    hr_parsed = parse_live_ppg_frame(OP_LIVE_HR, bytes([72]))
    bp_parsed = parse_live_ppg_frame(OP_LIVE_BP, bytes([118, 76]))
    spo2_parsed = parse_live_ppg_frame(OP_LIVE_SPO2, bytes([98]))
    done_parsed = parse_live_ppg_frame(OP_MEASURE_DONE, bytes([0, 1]))
    assert hr_parsed and hr_parsed["valid"]
    assert bp_parsed and bp_parsed["valid"]
    assert spo2_parsed and spo2_parsed["valid"]
    assert done_parsed and done_parsed["worn"] is True

    wear_parsed = evaluate_wear_status(
        device_info=di_parsed,
        live_ppg_results={"HEART_RATE": {"done_status_code": 1, "valid_sample_count": 1}},
        device_log=gdl_parsed,
        skip_live_ppg=skip_live_ppg,
    )
    assert wear_parsed["verdict"] == "worn"

    matrix = build_planned_test_matrix(
        set_time_dt=set_time_dt,
        history_types=history_types,
        skip_live_ppg=skip_live_ppg,
        ota_ufw=ota_ufw,
        ota_enabled=ota_enabled,
    )

    return {
        "mode": "dry-run",
        "mac": mac,
        "safety_guards": {
            "history_delete_0x0540_0x054F_refused": refused_deletes == 16,
            "set_user_info_0x0103_refused": set_userinfo_refused,
            "history_end_ack_0x0580_allowed": True,
            "ota_gate_enforced": True,
            "ota_enabled": ota_enabled,
        },
        "self_checks": {
            "crc16_vectors_ok": True,
            "frame_roundtrip_ok": True,
            "parsers_ok": True,
        },
        "test_matrix": matrix,
    }


# ---------------------------------------------------------------------------
# Live BLE smoke execution (lazy bleak import — never imported in dry-run/CI)
# ---------------------------------------------------------------------------


async def _scan_for_device(mac: str, timeout: float, adapter: str | None) -> Any:
    """Scan-before-connect so BlueZ always resolves a fresh live advertisement."""
    from bleak import BleakScanner

    target = mac.upper()
    hit: dict[str, Any] = {}

    def _cb(dev: Any, adv: Any) -> None:
        if dev.address.upper() == target:
            hit["device"] = dev
            hit["rssi"] = getattr(adv, "rssi", None)

    scan_kwargs: dict[str, Any] = {"detection_callback": _cb}
    if adapter:
        scan_kwargs["adapter"] = adapter

    async with BleakScanner(**scan_kwargs):
        deadline = time.monotonic() + timeout
        while "device" not in hit and time.monotonic() < deadline:
            await asyncio.sleep(0.25)
    if "device" not in hit:
        raise TimeoutError(f"NO_ADV: target {target} did not advertise within {timeout:.1f}s")
    return hit["device"], hit.get("rssi")


async def run_live_smoke(
    *,
    mac: str,
    set_time_dt: datetime,
    history_types: tuple[str, ...],
    skip_live_ppg: bool,
    timeout: float,
    gdl_idle_timeout: float,
    live_timeout: float,
    adapter: str | None,
    ota_ufw: Path | None,
    confirm_flash: bool,
    ota_settle_s: float = DEFAULT_OTA_SETTLE_S,
) -> dict[str, Any]:
    """Execute the full repeatable YCBT BLE smoke suite against a live TK5 ring."""
    from bleak import BleakClient

    norm_mac = validate_mac(mac)
    ota_enabled = assert_ota_allowed(
        ota_ufw, confirm_flash, norm_mac, require_existing_file=True
    )

    device, rssi = await _scan_for_device(norm_mac, timeout=timeout, adapter=adapter)
    client_kwargs: dict[str, Any] = {"timeout": timeout}
    if adapter:
        client_kwargs["adapter"] = adapter

    replies: asyncio.Queue[bytes] = asyncio.Queue()

    def on_notify(_handle: Any, data: bytearray) -> None:
        replies.put_nowait(bytes(data))

    report: dict[str, Any] = {
        "mode": "live",
        "mac": norm_mac,
        "rssi": rssi,
        "checks": {},
        "passed": False,
    }
    device_info: dict[str, Any] | None = None
    device_log: dict[str, Any] | None = None
    live_results: dict[str, dict[str, Any]] = {}

    async def safe_write(client: Any, raw_frame: bytes) -> bool:
        for attempt in range(4):
            try:
                await client.write_gatt_char(YCBT_CMD_CHAR_UUID, raw_frame, response=True)
                return True
            except Exception:
                await asyncio.sleep(0.75 * (attempt + 1))
        return False

    async def command(
        client: Any, ftype: int, payload: bytes = b"", cmd_timeout: float = DEFAULT_COMMAND_TIMEOUT_S
    ) -> bytes | None:
        wire = encode_frame(ftype, payload)
        for _ in range(2):
            if not await safe_write(client, wire):
                continue
            deadline = time.monotonic() + cmd_timeout
            while time.monotonic() < deadline:
                rem = max(0.05, deadline - time.monotonic())
                try:
                    raw = await asyncio.wait_for(replies.get(), timeout=rem)
                except asyncio.TimeoutError:
                    break
                decoded = decode_frame(raw)
                if decoded is not None and decoded[0] == ftype:
                    return decoded[1]
        return None

    client = BleakClient(device, **client_kwargs)
    await client.connect()
    try:
        await client.start_notify(YCBT_CMD_CHAR_UUID, on_notify)
        await client.start_notify(YCBT_DATA_CHAR_UUID, on_notify)

        # 1. 0x0200 deviceInfo
        di_payload = await command(client, OP_DEVICE_INFO, DEVICE_INFO_MAGIC)
        if di_payload is None:
            report["checks"]["deviceInfo"] = {"ok": False, "error": "timeout"}
            device_info: dict[str, Any] | None = None
        else:
            device_info = parse_device_info(di_payload)
            report["checks"]["deviceInfo"] = {"ok": True, **device_info}

        # 2. 0x0100 setTime
        st_payload = await command(client, OP_SET_TIME, build_set_time_payload(set_time_dt))
        if st_payload is None:
            report["checks"]["setTime"] = {"ok": False, "error": "timeout"}
        else:
            st_ack = parse_set_time_ack(st_payload)
            report["checks"]["setTime"] = {
                "timestamp": set_time_dt.isoformat(),
                **st_ack,
            }

        # 3. 0x05xx read-only history sync (never 0x054x)
        hist_report: dict[str, Any] = {}
        for hname in history_types:
            _, sub = resolve_history_sub(hname)
            req = build_history_request_frame(hname)
            if not await safe_write(client, req):
                hist_report[hname] = {"ok": False, "result": "TX_FAIL"}
                continue
            buf = bytearray()
            header_seen = False
            started = False
            end_payload: bytes | None = None
            deadline = time.monotonic() + 60.0
            while time.monotonic() < deadline and end_payload is None:
                rem = min(DEFAULT_COMMAND_TIMEOUT_S, max(0.1, deadline - time.monotonic()))
                try:
                    raw = await asyncio.wait_for(replies.get(), timeout=rem)
                except asyncio.TimeoutError:
                    break
                decoded = decode_frame(raw)
                if decoded is None:
                    continue
                ftype, body = decoded
                if (ftype >> 8) != OP_HISTORY_GROUP:
                    continue
                s = ftype & 0xFF
                if s == sub and not header_seen:
                    header_seen = True
                    if len(body) <= HISTORY_NO_DATA_MAX_PAYLOAD:
                        hist_report[hname] = {"ok": True, "result": "EMPTY", "record_count": 0}
                        break
                    started = True
                elif started and s == (OP_HISTORY_END & 0xFF):
                    end_payload = body
                elif started:
                    buf.extend(body)
            if hname in hist_report:
                continue
            if not header_seen:
                hist_report[hname] = {"ok": False, "result": "NO_HEADER"}
                continue
            if end_payload is None:
                hist_report[hname] = {
                    "ok": False,
                    "result": "STALLED",
                    "buffered_bytes": len(buf),
                }
                continue
            crc_ok = verify_history_end(bytes(buf), end_payload)
            await safe_write(client, build_history_end_ack_frame(ok=crc_ok))
            if crc_ok:
                decoded_hist = parse_history_records(hname, bytes(buf))
                hist_report[hname] = {"ok": True, "result": "OK", **decoded_hist}
            else:
                hist_report[hname] = {
                    "ok": False,
                    "result": "CORRUPT",
                    "buffered_bytes": len(buf),
                }
        report["checks"]["historySync"] = hist_report

        # 4. 0x0208 GetDeviceLog (runs right after 0x0504 so CFW S:2..S:6 markers are fresh)
        gdl_payloads: list[bytes] = []
        if await safe_write(client, build_get_device_log_frame()):
            now = time.monotonic()
            hard_deadline = now + DEFAULT_GDL_MAX_WAIT_S
            idle_deadline = min(hard_deadline, now + DEFAULT_GDL_FIRST_WAIT_S)
            while True:
                rem = min(idle_deadline, hard_deadline) - time.monotonic()
                if rem <= 0:
                    break
                try:
                    raw = await asyncio.wait_for(replies.get(), timeout=min(0.5, rem))
                except asyncio.TimeoutError:
                    continue
                decoded = decode_frame(raw)
                if decoded is None or decoded[0] != OP_GET_DEVICE_LOG:
                    continue
                body = decoded[1]
                gdl_payloads.append(body)
                if is_device_log_final_payload(body):
                    break
                idle_deadline = min(hard_deadline, time.monotonic() + gdl_idle_timeout)
        device_log = parse_device_log(gdl_payloads)
        report["checks"]["getDeviceLog"] = {
            "ok": len(gdl_payloads) > 0,
            **device_log,
        }

        # 5. 0x032F live PPG (HR/BP/SpO2), optional --skip-live-ppg
        live_results: dict[str, dict[str, Any]] = {}
        if skip_live_ppg:
            report["checks"]["livePPG"] = {"ok": True, "skipped": True, "reason": "--skip-live-ppg"}
        else:
            for metric in DEFAULT_LIVE_PPG_METRICS:
                _, mtype = _resolve_mtype(metric)
                expected_live_op = LIVE_FRAME_TYPES[metric]
                samples: list[dict[str, Any]] = []
                done_info: dict[str, Any] | None = None
                start_ack: dict[str, Any] | None = None
                try:
                    if metric == "HEART_RATE":
                        await command(client, OP_REALTIME_HR, bytes([1, 1, 2]))
                    ack_bytes = await command(client, OP_MEASURE, bytes([1, mtype]))
                    if ack_bytes is not None:
                        start_ack = parse_measure_ack(ack_bytes)
                    if start_ack is not None and not start_ack["accepted"]:
                        live_results[metric] = {
                            "ok": False,
                            "start_ack": start_ack,
                            "sample_count": 0,
                            "valid_sample_count": 0,
                        }
                        continue
                    deadline = time.monotonic() + live_timeout
                    while time.monotonic() < deadline and done_info is None:
                        rem = max(0.1, deadline - time.monotonic())
                        try:
                            raw = await asyncio.wait_for(replies.get(), timeout=rem)
                        except asyncio.TimeoutError:
                            break
                        decoded = decode_frame(raw)
                        if decoded is None:
                            continue
                        ftype, body = decoded
                        if ftype == OP_MEASURE_DONE:
                            done_info = parse_live_ppg_frame(ftype, body, metric=metric)
                        elif ftype == expected_live_op:
                            parsed = parse_live_ppg_frame(ftype, body, metric=metric)
                            if parsed is not None:
                                samples.append(parsed)
                finally:
                    try:
                        await safe_write(client, build_measure_stop_frame(metric))
                        if metric == "HEART_RATE":
                            await safe_write(client, build_realtime_hr_frame(False))
                    except Exception:
                        pass

                valid_count = sum(1 for s in samples if s.get("valid"))
                live_results[metric] = {
                    "ok": valid_count > 0,
                    "start_ack": start_ack,
                    "sample_count": len(samples),
                    "valid_sample_count": valid_count,
                    "last_sample": samples[-1] if samples else None,
                    "done_status_code": done_info["status_code"] if done_info else None,
                    "done_status": done_info["status"] if done_info else "timeout",
                    "worn": done_info["worn"] if done_info else (True if valid_count > 0 else None),
                }
            report["checks"]["livePPG"] = {
                "ok": all(r["ok"] for r in live_results.values()),
                "skipped": False,
                "metrics": live_results,
            }

        # 6. Wear status synthesis
        wear_status = evaluate_wear_status(
            device_info=device_info,
            live_ppg_results=live_results,
            device_log=device_log,
            skip_live_ppg=skip_live_ppg,
        )
        report["checks"]["wearStatus"] = {"ok": True, **wear_status}
    finally:
        try:
            if client.is_connected:
                await client.disconnect()
        except Exception:
            pass

    # 7. Optional OTA round-trip hook (strictly gated on --ota-ufw + --i-confirm-flash + --mac)
    if ota_enabled and ota_ufw is not None:
        ota_client = Path(__file__).resolve().parents[1] / "local-auth" / "ae00_ota_client.py"
        if not ota_client.is_file():
            report["checks"]["otaRoundTrip"] = {
                "ok": False,
                "error": f"missing OTA client: {ota_client}",
            }
        elif device_info is not None and device_info["battery_pct"] < MIN_OTA_BATTERY_PCT:
            report["checks"]["otaRoundTrip"] = {
                "ok": False,
                "stage": "battery_gate",
                "battery_pct": device_info["battery_pct"],
                "min_battery_pct": MIN_OTA_BATTERY_PCT,
                "error": (
                    f"REFUSED: battery {device_info['battery_pct']}% < "
                    f"{MIN_OTA_BATTERY_PCT}% minimum for dual-pass OTA"
                ),
            }
        else:
            # Post-GATT quiet settle before AE00 preflight/upgrade (docs/FLASH.md: >=30-60s).
            if ota_settle_s > 0:
                await asyncio.sleep(ota_settle_s)
            pre = subprocess.run(
                [
                    sys.executable,
                    str(ota_client),
                    "preflight",
                    "--address",
                    norm_mac,
                    "--ufw",
                    str(ota_ufw),
                ],
                capture_output=True,
                text=True,
                check=False,
            )
            if pre.returncode != 0:
                report["checks"]["otaRoundTrip"] = {
                    "ok": False,
                    "stage": "preflight",
                    "returncode": pre.returncode,
                    "stderr": pre.stderr[-1000:],
                }
            else:
                if ota_settle_s > 0:
                    await asyncio.sleep(ota_settle_s)
                upg = subprocess.run(
                    [
                        sys.executable,
                        str(ota_client),
                        "upgrade",
                        "--address",
                        norm_mac,
                        "--ufw",
                        str(ota_ufw),
                        "--i-confirm-flash",
                    ],
                    capture_output=True,
                    text=True,
                    check=False,
                )
                if upg.returncode != 0:
                    report["checks"]["otaRoundTrip"] = {
                        "ok": False,
                        "stage": "upgrade",
                        "returncode": upg.returncode,
                        "ufw": str(ota_ufw),
                        "stderr": upg.stderr[-1000:],
                    }
                else:
                    # Post-flash authoritative version proof via live YCBT 0x0200 deviceInfo.
                    if ota_settle_s > 0:
                        await asyncio.sleep(ota_settle_s)
                    post_dev, _ = await _scan_for_device(norm_mac, timeout=timeout, adapter=adapter)
                    post_client = BleakClient(post_dev, **client_kwargs)
                    post_di: dict[str, Any] | None = None
                    await post_client.connect()
                    try:
                        while not replies.empty():
                            replies.get_nowait()
                        await post_client.start_notify(YCBT_CMD_CHAR_UUID, on_notify)
                        post_payload = await command(post_client, OP_DEVICE_INFO, DEVICE_INFO_MAGIC)
                        if post_payload is not None:
                            post_di = parse_device_info(post_payload)
                    finally:
                        try:
                            if post_client.is_connected:
                                await post_client.disconnect()
                        except Exception:
                            pass
                    report["checks"]["otaRoundTrip"] = {
                        "ok": post_di is not None,
                        "stage": "verified" if post_di is not None else "post_flash_deviceInfo_timeout",
                        "returncode": upg.returncode,
                        "ufw": str(ota_ufw),
                        "post_flash_device_info": post_di,
                    }
    else:
        report["checks"]["otaRoundTrip"] = {"ok": True, "skipped": True}

    core_ok = (
        report["checks"].get("deviceInfo", {}).get("ok", False)
        and report["checks"].get("setTime", {}).get("ok", False)
        and report["checks"].get("getDeviceLog", {}).get("ok", False)
        and all(v.get("ok", False) for v in report["checks"].get("historySync", {}).values())
        and report["checks"].get("livePPG", {}).get("ok", False)
        and report["checks"].get("otaRoundTrip", {}).get("ok", False)
    )
    report["passed"] = bool(core_ok)
    return report


# ---------------------------------------------------------------------------
# CLI entrypoint
# ---------------------------------------------------------------------------


def _parse_history_types_arg(raw: str) -> tuple[str, ...]:
    items = [part.strip().upper() for part in raw.split(",") if part.strip()]
    if not items:
        raise ValueError("--history-types must list at least one read-only history type")
    resolved: list[str] = []
    for item in items:
        name, _ = resolve_history_sub(item)
        if name not in resolved:
            resolved.append(name)
    return tuple(resolved)


def _parse_set_time_arg(raw: str | None) -> datetime:
    if raw is None:
        return datetime.now(timezone.utc)
    dt = datetime.fromisoformat(raw)
    return dt


def build_arg_parser() -> argparse.ArgumentParser:
    ap = argparse.ArgumentParser(
        description="TK5 Phase 2 Layer 3 repeatable BLE hardware smoke suite."
    )
    ap.add_argument(
        "--mac",
        default=None,
        help="Target ring BLE MAC (XX:XX:XX:XX:XX:XX). Required for live mode and OTA.",
    )
    ap.add_argument(
        "--dry-run",
        action="store_true",
        help="Validate frame encoding, parsers, and safety guards offline; print planned matrix as JSON.",
    )
    ap.add_argument(
        "--skip-live-ppg",
        action="store_true",
        help="Skip 0x032F live PPG checks (use for unworn/bench checks).",
    )
    ap.add_argument(
        "--history-types",
        default=",".join(DEFAULT_SMOKE_HISTORY_TYPES),
        help="Comma-separated read-only 0x05xx history types (default: SPORT,SLEEP,HEART,BLOOD,ALL,BODY).",
    )
    ap.add_argument(
        "--set-time-iso",
        default=None,
        help="Explicit ISO-8601 timestamp for 0x0100 setTime (default: current UTC time).",
    )
    ap.add_argument(
        "--adapter",
        default=None,
        help="Optional BlueZ adapter name (e.g. hci0).",
    )
    ap.add_argument(
        "--timeout",
        type=float,
        default=25.0,
        help="BLE scan/connect timeout in seconds (default: 25.0).",
    )
    ap.add_argument(
        "--gdl-idle-timeout",
        type=float,
        default=DEFAULT_GDL_IDLE_WAIT_S,
        help="0x0208 GetDeviceLog idle timeout in seconds (default: 3.0).",
    )
    ap.add_argument(
        "--live-timeout",
        type=float,
        default=45.0,
        help="Per-metric 0x032F live PPG sample window in seconds (default: 45.0).",
    )
    ap.add_argument(
        "--ota-ufw",
        type=Path,
        default=None,
        help="Optional CDN-shaped .ufw for OTA round-trip (requires --i-confirm-flash AND --mac).",
    )
    ap.add_argument(
        "--i-confirm-flash",
        action="store_true",
        help="Explicit flash confirmation required alongside --ota-ufw and --mac.",
    )
    ap.add_argument(
        "--ota-settle-s",
        type=float,
        default=DEFAULT_OTA_SETTLE_S,
        help="Post-GATT quiet settle window in seconds between OTA phases (default: 35.0).",
    )
    ap.add_argument(
        "--json-out",
        type=Path,
        default=None,
        help="Optional file path to write the JSON smoke report.",
    )
    return ap


def main(argv: list[str] | None = None) -> int:
    ap = build_arg_parser()
    args = ap.parse_args(argv)

    # Enforce OTA safety guard unconditionally (even in --dry-run).
    ota_enabled, ota_code, ota_err = validate_ota_guard(
        args.ota_ufw,
        args.i_confirm_flash,
        args.mac,
        require_existing_file=not args.dry_run,
    )
    if ota_code != 0:
        print(ota_err, file=sys.stderr)
        return ota_code

    norm_mac: str | None = None
    if args.mac is not None:
        try:
            norm_mac = validate_mac(args.mac)
        except ValueError as err:
            print(f"ERROR: {err}", file=sys.stderr)
            return 2

    try:
        history_types = _parse_history_types_arg(args.history_types)
        set_time_dt = _parse_set_time_arg(args.set_time_iso)
    except ValueError as err:
        print(f"ERROR: {err}", file=sys.stderr)
        return 2

    if args.dry_run:
        result = run_dry_run_self_checks(
            set_time_dt=set_time_dt,
            history_types=history_types,
            skip_live_ppg=args.skip_live_ppg,
            mac=norm_mac,
            ota_ufw=args.ota_ufw,
            ota_enabled=ota_enabled,
        )
        encoded = json.dumps(result, indent=2)
        if args.json_out is not None:
            args.json_out.parent.mkdir(parents=True, exist_ok=True)
            args.json_out.write_text(encoded + "\n", encoding="utf-8")
        print(encoded)
        return 0

    if norm_mac is None:
        print("ERROR: --mac <MAC> is required for live BLE mode (or pass --dry-run)", file=sys.stderr)
        return 2

    try:
        result = asyncio.run(
            run_live_smoke(
                mac=norm_mac,
                set_time_dt=set_time_dt,
                history_types=history_types,
                skip_live_ppg=args.skip_live_ppg,
                timeout=args.timeout,
                gdl_idle_timeout=args.gdl_idle_timeout,
                live_timeout=args.live_timeout,
                adapter=args.adapter,
                ota_ufw=args.ota_ufw,
                confirm_flash=args.i_confirm_flash,
                ota_settle_s=args.ota_settle_s,
            )
        )
    except ModuleNotFoundError as err:
        print(f"ERROR: live BLE mode requires optional dependency: {err}", file=sys.stderr)
        return 4
    except Exception as err:
        print(f"ERROR: live smoke failed: {type(err).__name__}: {err}", file=sys.stderr)
        return 1

    encoded = json.dumps(result, indent=2)
    if args.json_out is not None:
        args.json_out.parent.mkdir(parents=True, exist_ok=True)
        args.json_out.write_text(encoded + "\n", encoding="utf-8")
    print(encoded)
    return 0 if result.get("passed") else 1


if __name__ == "__main__":
    raise SystemExit(main())
