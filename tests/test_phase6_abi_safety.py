"""Phase 6 pre-flash q32s ABI & binary safety gate.

Verifies critical AC632N/q32s invariants on every pure-C build before hardware
flashing:
  1. Exact ISR & OTA pass-2 reboot trampoline RTI/prologue parity vs asm/reloc.
  2. Zero unintended compiler/libgcc 64-bit or soft-float helper calls.
  3. Zero struct-by-value returns on global fn_*/tk5_* firmware symbols
     (q32s clang compiles struct returns via hidden r0 sret pointer).
  4. All 79 RAM-resident .data_code functions live in [0x02005640, 0x02007020)
     with intact D2AC footer and exact ROM-pinned RAM boundaries.
  5. Every function pointer referenced in src/data/*.c resolves in valid code.
  6. Stack frame allocations stay within safe AC632N task/ISR ceilings.
"""
from __future__ import annotations

import re
import subprocess
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[1]
TOOLS = ROOT / "tools"
if str(TOOLS) not in sys.path:
    sys.path.insert(0, str(TOOLS))

from build_app_elf import (  # noqa: E402
    build_app,
    discover_firmware_c_sources,
    get_elf_symbols,
    resolve_q32s_bin,
)

EXPECTED_XIP_ISRS = {
    "fn_01e00402",
    "fn_01e123f0",
    "fn_01e129c4",
    "fn_01e3ec7e",
    "fn_01e3f47a",
}
EXPECTED_RAM_ISRS = {
    "fn_0200578c",
    "fn_020057fc",
}
EXPECTED_RTI_FUNCS = EXPECTED_XIP_ISRS | EXPECTED_RAM_ISRS | {"_ota_reboot_trampoline"}

FORBIDDEN_LIBGCC_RE = re.compile(
    r"<(__[a-z0-9_]*(?:di3|si3|df3|sf3|df2|sf2|di2|si2|float|fix|mul|div|mod|ash|lshr|cmp)[a-z0-9_]*)\s*:"
)


def _q32s_bin() -> Path:
    try:
        return resolve_q32s_bin(None)
    except SystemExit as exc:
        pytest.skip(str(exc))
    raise AssertionError("unreachable")


@pytest.fixture(scope="module")
def pure_c_elf_bundle(tmp_path_factory: pytest.TempPathFactory) -> tuple[Path, Path, Path, str]:
    tc = _q32s_bin()
    td = tmp_path_factory.mktemp("phase6_abi")
    out_bin = td / "cfw.bin"
    out_elf = td / "cfw.elf"
    build_app(
        q32s_bin=tc,
        out_bin=out_bin,
        out_elf=out_elf,
        c_sources=discover_firmware_c_sources(),
        c_flags=["-std=c11", "-Werror"],
        defines=[
            "CONFIG_TK5_MIDSLEEP_USERLOG=1",
            "CONFIG_TK5_FW_MAJOR=1",
            "CONFIG_TK5_FW_MINOR=24",
        ],
        pure_c=True,
    )
    dis = subprocess.check_output([str(tc / "objdump"), "-d", str(out_elf)], text=True)
    return tc, out_bin, out_elf, dis


def _split_disasm_by_func(dis: str) -> dict[str, list[str]]:
    funcs: dict[str, list[str]] = {}
    cur: str | None = None
    for ln in dis.splitlines():
        s = ln.strip()
        if s.endswith(":") and not re.match(r"^[0-9a-fA-F]+:", s):
            cur = s[:-1]
            funcs.setdefault(cur, [])
        elif cur is not None:
            funcs[cur].append(s)
    return funcs


def test_phase6_isr_and_ota_trampoline_rti_parity(
    pure_c_elf_bundle: tuple[Path, Path, Path, str],
) -> None:
    """All 8 hardware ISRs and _ota_reboot_trampoline emit valid q32s RTI sequences."""
    _tc, _out_bin, _out_elf, dis = pure_c_elf_bundle
    funcs = _split_disasm_by_func(dis)

    rti_funcs = {
        name
        for name, lines in funcs.items()
        if any(re.search(r"\brti\b", l) for l in lines)
    }
    assert rti_funcs == EXPECTED_RTI_FUNCS, (
        f"RTI function set mismatch: got={sorted(rti_funcs)} expected={sorted(EXPECTED_RTI_FUNCS)}"
    )

    # Pass-2 BLE OTA reboot trampoline must jump to mask-ROM entry 0x106060 via reti + rti
    ota_lines = funcs["_ota_reboot_trampoline"]
    assert any("reti = 1073248" in l for l in ota_lines), (
        "_ota_reboot_trampoline missing reti = 0x106060 (1073248)"
    )

    # Every XIP hardware ISR must preserve {psr, rets, reti}
    for name in sorted(EXPECTED_XIP_ISRS):
        body = "\n".join(funcs[name])
        assert "[--sp] = {psr, rets, reti}" in body, f"{name} missing ISR prologue"
        assert "{psr, rets, reti} = [sp++]" in body, f"{name} missing ISR epilogue"

    # Both RAM scheduler ISRs must bracket critical context restore with cli / sti / rti
    for name in sorted(EXPECTED_RAM_ISRS):
        body = "\n".join(funcs[name])
        assert "\tcli" in body or " cli" in body or body.endswith("cli"), f"{name} missing cli"
        assert "\tsti" in body or " sti" in body, f"{name} missing sti"


def test_phase6_zero_libgcc_helpers_and_safe_stack_frames(
    pure_c_elf_bundle: tuple[Path, Path, Path, str],
) -> None:
    """Zero compiler runtime 64-bit/float calls; stack frames stay within AC632N ceilings."""
    _tc, _out_bin, _out_elf, dis = pure_c_elf_bundle
    bad_calls = sorted(set(FORBIDDEN_LIBGCC_RE.findall(dis)))
    assert not bad_calls, f"Forbidden compiler/libgcc calls in ELF: {bad_calls}"

    funcs = _split_disasm_by_func(dis)
    oversize_tasks: list[tuple[str, int]] = []
    oversize_isrs: list[tuple[str, int]] = []
    for name, lines in funcs.items():
        for l in lines:
            m = re.search(r"sp\s*\+=\s*-(\d+)", l)
            if not m:
                continue
            sz = int(m.group(1))
            if sz > 1024:
                oversize_tasks.append((name, sz))
            if name in EXPECTED_XIP_ISRS and sz > 64:
                oversize_isrs.append((name, sz))
    assert not oversize_tasks, f"Oversize task stack frames (>1024 B): {oversize_tasks}"
    assert not oversize_isrs, f"Oversize ISR stack frames (>64 B): {oversize_isrs}"


def test_phase6_zero_struct_by_value_returns_in_firmware_c() -> None:
    """Enforce q32s ABI rule: never return a struct by value from global firmware functions."""
    typedef_structs: set[str] = set()
    for p in list((ROOT / "include").rglob("*.h")) + list((ROOT / "src").rglob("*.c")):
        txt = p.read_text(encoding="utf-8")
        for m in re.finditer(r"\}\s*([A-Za-z0-9_]+_t)\s*;", txt):
            typedef_structs.add(m.group(1))

    violations: list[tuple[str, int, str]] = []
    for p in sorted((ROOT / "src").rglob("*.c")):
        for lineno, ln in enumerate(p.read_text(encoding="utf-8").splitlines(), 1):
            if re.match(r"^\s*struct\s+[A-Za-z0-9_]+\s+(?!\*)(fn_|tk5_)", ln):
                violations.append((p.relative_to(ROOT).as_posix(), lineno, ln.strip()))
            m = re.match(r"^\s*([A-Za-z0-9_]+_t)\s+(fn_[0-9a-fA-F]+|tk5_[A-Za-z0-9_]+)\s*\(", ln)
            if m and m.group(1) in typedef_structs:
                violations.append((p.relative_to(ROOT).as_posix(), lineno, ln.strip()))
    assert not violations, f"q32s sret ABI violations (struct-by-value returns): {violations}"


def test_phase6_data_code_ram_bounds_and_data_table_refs(
    pure_c_elf_bundle: tuple[Path, Path, Path, str],
) -> None:
    """All 79 .data_code functions stay in RAM [0x02005640, 0x02007020) and data-table refs resolve."""
    tc, out_bin, out_elf, _dis = pure_c_elf_bundle
    syms = get_elf_symbols(tc, out_elf)

    # All RAM-resident .data_code functions from stock asm baseline stay in .data_code VMA
    asm_dc: set[str] = set()
    for p in sorted((ROOT / "asm" / "reloc").glob("50_data_code_*.S")):
        for m in re.finditer(r"^(fn_0200[0-9a-fA-F]+):", p.read_text(encoding="utf-8"), re.M):
            asm_dc.add(m.group(1))
    assert len(asm_dc) == 79
    bad_dc = [
        (s, hex(syms[s]) if s in syms else None)
        for s in sorted(asm_dc)
        if s not in syms or not (0x02005640 <= syms[s] < 0x02007020)
    ]
    assert not bad_dc, f".data_code functions outside RAM window: {bad_dc}"
    assert syms["__data_code_vma_start"] == 0x02005640
    assert syms["__data_code_vma_end"] < 0x02007020
    assert b"D2AC" in out_bin.read_bytes()[-64:]

    # Every fn_* function pointer referenced by src/data/*.c resolves in valid code space
    fn_refs: set[str] = set()
    for p in sorted((ROOT / "src" / "data").glob("*.c")):
        for m in re.finditer(r"\b(fn_[0-9a-fA-F]+)\b", p.read_text(encoding="utf-8")):
            fn_refs.add(m.group(1))
    assert len(fn_refs) >= 100
    bad_refs = [
        (s, hex(syms[s]) if s in syms else None)
        for s in sorted(fn_refs)
        if s not in syms
        or not (
            (0x01E00120 <= syms[s] < 0x01E47C00)
            or (0x02005640 <= syms[s] < 0x02007020)
        )
    ]
    assert not bad_refs, f"Invalid src/data/*.c function-pointer refs: {bad_refs[:10]}"


def test_phase6_host_tested_modules_linked_and_called_in_firmware(
    pure_c_elf_bundle: tuple[Path, Path, Path, str],
) -> None:
    """Anti-split-brain gate: every shared host-tested C module is linked and called by firmware."""
    tc, _out_bin, out_elf, dis = pure_c_elf_bundle
    syms = get_elf_symbols(tc, out_elf)

    required_called_syms = (
        "tk5_rcsp_auth_is_pass_payload",
        "tk5_rcsp_auth_build_challenge_pkt",
        "tk5_rcsp_auth_build_pass_reply",
        "tk5_rcsp_auth_build_response_pkt",
        "tk5_sleep_form_pack",
        "tk5_sleep_seg_pack",
        "tk5_sleep_is_midsleep_stage",
        "tk5_adc_mean16",
        "tk5_adc_ratio_leaf",
        "tk5_power_delay_use_os",
        "tk5_power_delay_coarse_units",
        "tk5_power_delay_deadline",
        "tk5_settime_is_day_jump",
        "tk5_meas_cmd_ok",
        "tk5_meas_mask_apply",
        "tk5_meas_soft_timer_cb_ok",
        "tk5_meas_soft_timer_period_ok",
        "tk5_hrmon_apply_flags",
        "tk5_charge_wear_failed",
        "tk5_live_hr_ready_to_tx",
        "tk5_live_hdr_fill",
    )
    for sym in required_called_syms:
        assert sym in syms, f"Shared host-tested symbol {sym} missing from firmware ELF"
        assert re.search(rf"\b(?:call|goto)\b[^<\n]*<{re.escape(sym)}\s*:", dis), (
            f"Shared host-tested symbol {sym} linked but never called in firmware"
        )


def test_phase6_zero_cross_tu_missing_arg_calls() -> None:
    """Every direct cross-TU call to fn_* must pass >= the callee's register-slot arity."""

    def count_slots(param_str: str) -> int:
        s = " ".join(param_str.split()).strip()
        if not s or s == "void":
            return 0
        depth, parts, cur = 0, [], []
        for ch in s:
            if ch == "(":
                depth += 1
            elif ch == ")":
                depth -= 1
            elif ch == "," and depth == 0:
                parts.append("".join(cur).strip())
                cur = []
                continue
            cur.append(ch)
        if cur:
            parts.append("".join(cur).strip())
        parts = [p for p in parts if p and p != "..."]
        return sum(
            2 if re.search(r"\b(uint64_t|int64_t|tk5_u32x2)\b", p) else 1
            for p in parts
        )

    defs: dict[str, tuple[str, int]] = {}
    for p in sorted((ROOT / "src").rglob("*.c")):
        lines = p.read_text(encoding="utf-8").splitlines()
        for i, ln in enumerate(lines):
            if ln[:1] in (" ", "\t", "*", "/") or ln.startswith("static"):
                continue
            hdr = ln
            if "(" in hdr and ")" not in hdr and i + 1 < len(lines):
                hdr = ln + " " + lines[i + 1]
            m = re.match(
                r"^([A-Za-z0-9_*\s]+?)\b(fn_0[12][0-9a-f]{6})\s*\(([^;{}]*)\)\s*$",
                hdr.strip(),
            )
            if m and i + 1 < len(lines) and (
                lines[i + 1].strip().startswith("{")
                or (i + 2 < len(lines) and lines[i + 2].strip().startswith("{"))
            ):
                defs[m.group(2)] = (p.relative_to(ROOT).as_posix(), count_slots(m.group(3)))

    bugs: list[tuple[str, int, str, int, str, int]] = []
    for p in sorted((ROOT / "src").rglob("*.c")):
        lines = p.read_text(encoding="utf-8").splitlines()
        for lineno, ln in enumerate(lines, 1):
            m = re.match(
                r"^\s*extern\s+([A-Za-z0-9_*\s]+?)\b(fn_0[12][0-9a-f]{6})\s*\(([^;{}]*)\)\s*;",
                ln,
            )
            if not m:
                continue
            name = m.group(2)
            if name not in defs:
                continue
            dp, dslots = defs[name]
            eslots = count_slots(m.group(3))
            if eslots < dslots and any(
                idx + 1 != lineno and re.search(rf"\b{name}\s*\(", l)
                for idx, l in enumerate(lines)
            ):
                bugs.append((p.relative_to(ROOT).as_posix(), lineno, name, eslots, dp, dslots))
    assert not bugs, f"Cross-TU missing-arg direct call bugs: {bugs}"


def test_phase6_readability_and_hygiene_ratchet() -> None:
    """Ratchet: keep refactored product modules free of opaque ro_* string pools & raw magic bugs."""
    sleep_fsm = (ROOT / "src" / "sleep" / "sleep_fsm.c").read_text(encoding="utf-8")
    assert not re.findall(r"\bro_01e3[0-9a-f]{4}\b", sleep_fsm), (
        "src/sleep/sleep_fsm.c regressed to opaque ro_01e3* string symbols"
    )
    for raw_f32 in ("1084227584u", "1092616192u", "1103626240u", "1106247680u", "1120403456u"):
        assert raw_f32 not in sleep_fsm, f"Raw IEEE-754 decimal literal {raw_f32} regressed in sleep_fsm.c"
    assert '#include "tk5/fw_api.h"' in sleep_fsm

    userlog_fs = (ROOT / "src" / "storage" / "userlog_fs.c").read_text(encoding="utf-8")
    assert "0x55AA55AA" not in userlog_fs, (
        "Regressed to broken 0x55AA55AA sleep-form magic (stock 1.20 uses TK5_SLEEP_FORM_MAGIC 0x55AA1234)"
    )
    assert "TK5_SLEEP_FORM_MAGIC" in userlog_fs
    assert "tk5_sleep_ram_ctx_t" in userlog_fs
    assert '#include "tk5/fw_api.h"' in userlog_fs

    # Ceiling on remaining non-string/binary ro_01e3* table refs in refactored product files
    ro_ceilings = {
        "src/sleep/sleep_fsm.c": 0,
        "src/storage/userlog_fs.c": 4,
        "src/ycbt/ycbt_rx_cmd.c": 6,
        "src/ota/rcsp_ota.c": 6,
        "src/sensors/ppg_hal_drv.c": 6,
    }
    for rel, max_refs in ro_ceilings.items():
        txt = (ROOT / rel).read_text(encoding="utf-8")
        # Exclude comment lines
        code_only = "\n".join(
            ln for ln in txt.splitlines()
            if not ln.lstrip().startswith(("/*", "*", "//"))
        )
        refs = sorted(set(re.findall(r"\bro_01e3[0-9a-f]{4}\b", code_only)))
        assert len(refs) <= max_refs, f"{rel} has {len(refs)} ro_01e3* refs > ceiling {max_refs}: {refs}"



