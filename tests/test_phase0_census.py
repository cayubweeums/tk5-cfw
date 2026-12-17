"""Tests for Phase 0 binary census & AC632N ABI discovery artifacts and tooling."""
from __future__ import annotations

import hashlib
import json
import re
import shutil
import struct
import subprocess
import sys
from pathlib import Path
from unittest import mock

import pytest

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT / "tools") not in sys.path:
    sys.path.insert(0, str(ROOT / "tools"))

import generate_phase0_census as g0  # noqa: E402
import verify_phase0_census as v0  # noqa: E402


# ---------------------------------------------------------------------------
# Helpers
# ---------------------------------------------------------------------------

def _clone_phase0_tree(dst: Path) -> Path:
    """Copy the minimal Phase 0 artifact subset into tmp_path for mutation tests."""
    for rel in (
        "census/app_regions.json",
        "census/functions.json",
        "census/units_reconciliation.json",
        "census/ram_map.json",
        "census/mmio_map.json",
        "linker/rom_symbols.ld",
        "include/ac632n/rom_api.h",
        "q32s-out/matching/units.json",
    ):
        target = dst / rel
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(ROOT / rel, target)
    return dst


def _patch_json(path: Path, fn) -> None:
    doc = json.loads(path.read_text())
    fn(doc)
    path.write_text(json.dumps(doc))


# ---------------------------------------------------------------------------
# 1. Committed Phase 0 artifacts & cross-artifact invariants
# ---------------------------------------------------------------------------

def test_phase0_census_invariants() -> None:
    stats = v0.verify(ROOT)
    assert stats == {
        "accounted_bytes": 291632,
        "regions": 2163,
        "canonical_functions": 1934,
        "legacy_units_reconciled": 1349,
        "legacy_overlaps_resolved": 54,
        "rom_bindings": 47,
        "ram_segments": 9,
        "mmio_registers": 102,
    }


def test_verify_cli_exits_zero() -> None:
    res = subprocess.run(
        [sys.executable, str(ROOT / "tools/verify_phase0_census.py"), "--repo-root", str(ROOT)],
        capture_output=True,
        text=True,
        check=False,
    )
    assert res.returncode == 0, res.stderr
    assert res.stdout.startswith("PHASE0_CENSUS_OK: ")
    payload = json.loads(res.stdout.removeprefix("PHASE0_CENSUS_OK: "))
    assert payload["accounted_bytes"] == 291632
    assert payload["rom_bindings"] == 47


def test_sections_vma_lma_and_function_coverage() -> None:
    regions_doc = json.loads((ROOT / "census/app_regions.json").read_text())
    fns_doc = json.loads((ROOT / "census/functions.json").read_text())

    # Verify VMA/LMA mapping per section across every region
    jt_vmas: set[int] = set()
    code_or_jt_intervals: list[tuple[int, int]] = []
    for r in regions_doc["regions"]:
        lma = int(r["lma"], 16)
        lma_end = int(r["lma_end"], 16)
        vma = int(r["vma"], 16)
        if r["section"] == "data":
            assert vma == g0.DATA1_VMA + (lma - g0.DATA1_LMA)
        elif r["section"] == "data_code":
            assert vma == g0.DATA2_EXEC + (lma - g0.DATA2_LMA)
        else:
            assert vma == lma, f"Unexpected VMA!=LMA for flash region {r}"
        if r["kind"].startswith("jump_table_"):
            jt_vmas.add(vma)
            code_or_jt_intervals.append((lma, lma_end))
        elif r["kind"] == "code":
            code_or_jt_intervals.append((lma, lma_end))

    # Merge contiguous code/jump_table intervals and ensure every canonical function is inside one
    code_or_jt_intervals.sort()
    merged: list[tuple[int, int]] = []
    for a, b in code_or_jt_intervals:
        if merged and merged[-1][1] == a:
            merged[-1] = (merged[-1][0], b)
        else:
            merged.append((a, b))

    for fn in fns_doc["functions"]:
        va = int(fn["va"], 16)
        end_va = int(fn["end_va"], 16)
        lma = int(fn["lma"], 16)
        lma_end = lma + int(fn["size"])
        assert any(a <= lma and lma_end <= b for a, b in merged), f"Function spills outside code/jt: {fn}"
        for jt_hex in fn["jump_tables"]:
            jt_va = int(jt_hex, 16)
            assert va <= jt_va < end_va
            assert jt_va in jt_vmas
        for alt_hex in fn["alt_entries"]:
            alt_va = int(alt_hex, 16)
            assert va < alt_va < end_va


def test_key_functions_sleep_fsm_and_roadmap_gaps() -> None:
    regions_doc = json.loads((ROOT / "census/app_regions.json").read_text())
    fns = json.loads((ROOT / "census/functions.json").read_text())["functions"]
    recon = json.loads((ROOT / "census/units_reconciliation.json").read_text())["reconciliation"]

    by_va = {int(f["va"], 16): f for f in fns}
    assert by_va[0x01E00120]["name"] == "_start"
    assert by_va[0x01E00120]["section"] == "text.startup"
    assert by_va[0x01E001D0]["name"] == "_ota_reboot_trampoline"
    assert by_va[0x01E001D0]["section"] == "text.startup"

    # Poison sleep-FSM cluster (0x1E22A78..0x1E23B2E) sits inside one canonical function
    fsm_parents = [
        f for f in fns if int(f["va"], 16) <= 0x01E22A78 and int(f["end_va"], 16) >= 0x01E23B2E
    ]
    assert len(fsm_parents) == 1
    assert fsm_parents[0]["va"] == "0x01e22000"
    assert fsm_parents[0]["end_va"] == "0x01e23bea"

    # Legacy .rodata false positive is explicitly flagged
    by_uid = {r["legacy_id"]: r for r in recon}
    assert by_uid["FUN_01e39bf0"]["status"] == "rodata_false_positive"
    assert by_uid["FUN_01e39bf0"]["canonical_va"] is None

    # All 9 multi-KB inter-unit gaps listed in docs/ROADMAP.md are 100% covered
    roadmap_gaps = [
        (0x1E1BEEC, 0x1E1D1F0),
        (0x1E280D8, 0x1E29154),
        (0x1E32D56, 0x1E33B00),
        (0x1E29B40, 0x1E2A750),
        (0x1E1E530, 0x1E1F0B6),
        (0x1E31062, 0x1E31B46),
        (0x1E1AFAA, 0x1E1BA04),
        (0x1E2DB42, 0x1E2E50C),
        (0x1E21004, 0x1E21940),
    ]
    regions = [(int(r["lma"], 16), int(r["lma_end"], 16)) for r in regions_doc["regions"]]
    for lo, hi in roadmap_gaps:
        covered = sum(max(0, min(hi, b) - max(lo, a)) for a, b in regions)
        assert covered == hi - lo, f"Roadmap gap {hex(lo)}..{hex(hi)} not fully covered"


def test_ram_ownership_product_slots_are_relocatable() -> None:
    ram = json.loads((ROOT / "census/ram_map.json").read_text())
    rom_addrs = {int(s["addr"], 16) for s in ram["rom_runtime_symbols"]}
    segs = ram["segments"]

    def seg_for(addr: int) -> dict:
        for seg in segs:
            if int(seg["start"], 16) <= addr < int(seg["end"], 16):
                return seg
        raise AssertionError(f"Unmapped RAM addr {hex(addr)}")

    # ROM-pinned boundaries
    assert seg_for(0x0000)["ownership"] == "rom_pinned"
    assert seg_for(0x0800)["ownership"] == "rom_pinned"
    assert seg_for(0xFC04)["ownership"] == "rom_pinned"

    # Key product RAM slots documented in docs/ROADMAP.md & NAMED-RAM.md are app-relocatable
    for addr in (0x0A78, 0x3B04, 0x3EDE, 0x4504, 0x4AF8, 0x4B44, 0x4B4C, 0x4B50):
        seg = seg_for(addr)
        assert seg["ownership"] == "app_relocatable", f"{hex(addr)} unexpectedly pinned"
        assert seg["relocatable"] is True
        assert addr not in rom_addrs


def test_rom_api_header_compiles_c_and_cpp(tmp_path: Path) -> None:
    hdr = ROOT / "include/ac632n/rom_api.h"
    cc = shutil.which("cc") or shutil.which("gcc") or shutil.which("clang")
    if cc is None:
        pytest.skip("no host C compiler installed")

    # Include twice to verify header guard idempotency under C11
    probe_c = tmp_path / "probe.c"
    probe_c.write_text(f'#include "{hdr}"\n#include "{hdr}"\nint main(void) {{ return 0; }}\n')
    res = subprocess.run(
        [cc, "-std=c11", "-Wall", "-Wextra", "-Werror", "-fsyntax-only", str(probe_c)],
        capture_output=True,
        text=True,
        check=False,
    )
    assert res.returncode == 0, f"rom_api.h C11 check failed:\n{res.stderr}"

    cxx = shutil.which("c++") or shutil.which("g++") or shutil.which("clang++")
    if cxx is not None:
        probe_cpp = tmp_path / "probe.cpp"
        probe_cpp.write_text(f'#include "{hdr}"\nint main() {{ return 0; }}\n')
        res_cpp = subprocess.run(
            [cxx, "-std=c++17", "-Wall", "-Wextra", "-Werror", "-fsyntax-only", str(probe_cpp)],
            capture_output=True,
            text=True,
            check=False,
        )
        assert res_cpp.returncode == 0, f"rom_api.h C++17 check failed:\n{res_cpp.stderr}"


def test_no_host_paths_or_secrets_in_phase0_artifacts() -> None:
    forbidden = re.compile(r"/home/|hermes|07:32:00|libjl_ota_auth", re.IGNORECASE)
    files = [
        *sorted((ROOT / "census").glob("*")),
        ROOT / "linker/rom_symbols.ld",
        ROOT / "include/ac632n/rom_api.h",
        ROOT / "tools/generate_phase0_census.py",
        ROOT / "tools/verify_phase0_census.py",
    ]
    for p in files:
        assert not forbidden.search(p.read_text()), f"Forbidden host/lab string in {p.relative_to(ROOT)}"


# ---------------------------------------------------------------------------
# 2. Negative / mutation tests for tools/verify_phase0_census.py
# ---------------------------------------------------------------------------

def test_verify_detects_region_gap_and_overlap(tmp_path: Path) -> None:
    root = _clone_phase0_tree(tmp_path / "gap")
    _patch_json(root / "census/app_regions.json", lambda d: d["regions"].pop(5))
    with pytest.raises(AssertionError, match="Gap or overlap"):
        v0.verify(root)

    root2 = _clone_phase0_tree(tmp_path / "overlap")

    def _make_overlap(d: dict) -> None:
        r0 = d["regions"][0]
        r0["lma_end"] = hex(int(r0["lma_end"], 16) + 2)
        r0["size"] += 2

    _patch_json(root2 / "census/app_regions.json", _make_overlap)
    with pytest.raises(AssertionError, match="Gap or overlap"):
        v0.verify(root2)


def test_verify_detects_summary_and_section_drift(tmp_path: Path) -> None:
    root = _clone_phase0_tree(tmp_path / "summary")
    _patch_json(root / "census/app_regions.json", lambda d: d["summary_by_kind_bytes"].__setitem__("code", 0))
    with pytest.raises(AssertionError, match="summary_by_kind_bytes"):
        v0.verify(root)

    root2 = _clone_phase0_tree(tmp_path / "sec")
    _patch_json(root2 / "census/app_regions.json", lambda d: d["sections"].pop())
    with pytest.raises(AssertionError, match="Sections ended"):
        v0.verify(root2)


def test_verify_detects_overlapping_functions_and_bad_owner(tmp_path: Path) -> None:
    root = _clone_phase0_tree(tmp_path / "fn_ov")

    def _overlap_fn(d: dict) -> None:
        # Pick two consecutive functions in text1 and stretch the first into the second
        t1 = [f for f in d["functions"] if f["section"] == "text1"]
        t1[0]["end_va"] = hex(int(t1[1]["va"], 16) + 2)
        t1[0]["size"] = int(t1[0]["end_va"], 16) - int(t1[0]["va"], 16)

    _patch_json(root / "census/functions.json", _overlap_fn)
    with pytest.raises(AssertionError, match="Overlapping canonical functions"):
        v0.verify(root)

    root2 = _clone_phase0_tree(tmp_path / "fn_owner")
    _patch_json(root2 / "census/functions.json", lambda d: d["functions"][0].__setitem__("owner", "mystery"))
    with pytest.raises(AssertionError):
        v0.verify(root2)


def test_verify_detects_reconciliation_errors(tmp_path: Path) -> None:
    root = _clone_phase0_tree(tmp_path / "dangling")

    def _break_va(d: dict) -> None:
        for r in d["reconciliation"]:
            if r["canonical_va"] is not None:
                r["canonical_va"] = "0x01e99999"
                break

    _patch_json(root / "census/units_reconciliation.json", _break_va)
    with pytest.raises(AssertionError, match="Dangling canonical_va"):
        v0.verify(root)

    root2 = _clone_phase0_tree(tmp_path / "overlap_pair")
    _patch_json(
        root2 / "census/units_reconciliation.json",
        lambda d: d["legacy_overlap_pairs"][0].__setitem__("overlap_bytes", 9999),
    )
    with pytest.raises(AssertionError, match="Invalid overlap pair"):
        v0.verify(root2)


def test_verify_detects_rom_abi_drift(tmp_path: Path) -> None:
    # Missing C declaration in rom_api.h
    root = _clone_phase0_tree(tmp_path / "missing_decl")
    h_path = root / "include/ac632n/rom_api.h"
    h_path.write_text(h_path.read_text().replace("void rom_os_init(void);", "/* removed */"))
    with pytest.raises(AssertionError, match="Missing C declaration"):
        v0.verify(root)

    # Extra declaration in rom_api.h not backed by rom_symbols.ld
    root2 = _clone_phase0_tree(tmp_path / "extra_decl")
    h_path2 = root2 / "include/ac632n/rom_api.h"
    h_path2.write_text(h_path2.read_text().replace("#ifdef __cplusplus", "void rom_ghost_fn(void);\n#ifdef __cplusplus", 1))
    with pytest.raises(AssertionError, match="rom_api.h vs rom_symbols.ld mismatch"):
        v0.verify(root2)

    # Duplicate PROVIDE in rom_symbols.ld
    root3 = _clone_phase0_tree(tmp_path / "dup_ld")
    ld_path3 = root3 / "linker/rom_symbols.ld"
    ld_path3.write_text(ld_path3.read_text() + "PROVIDE(rom_os_init = 0x02106da4);\n")
    with pytest.raises(AssertionError, match="Duplicate PROVIDE"):
        v0.verify(root3)

    # Out-of-range ROM vector address
    root4 = _clone_phase0_tree(tmp_path / "bad_addr")
    ld_path4 = root4 / "linker/rom_symbols.ld"
    ld_path4.write_text(ld_path4.read_text().replace("0x02106da4", "0x02199998"))
    with pytest.raises(AssertionError, match="Invalid __stub_"):
        v0.verify(root4)

    # Mismatched __stub_* vs rom_* alias address
    root5 = _clone_phase0_tree(tmp_path / "alias_mismatch")
    ld_path5 = root5 / "linker/rom_symbols.ld"
    ld_path5.write_text(
        ld_path5.read_text().replace("PROVIDE(rom_os_init = 0x02106da4);", "PROVIDE(rom_os_init = 0x02106da8);")
    )
    with pytest.raises(AssertionError, match="Mismatched stub alias"):
        v0.verify(root5)


def test_verify_detects_ram_and_mmio_errors(tmp_path: Path) -> None:
    root = _clone_phase0_tree(tmp_path / "ram_flag")
    _patch_json(root / "census/ram_map.json", lambda d: d["segments"][0].__setitem__("relocatable", True))
    with pytest.raises(AssertionError, match="RAM relocatable mismatch"):
        v0.verify(root)

    root2 = _clone_phase0_tree(tmp_path / "ram_sym")
    _patch_json(root2 / "census/ram_map.json", lambda d: d["rom_runtime_symbols"][0].__setitem__("addr", "0x4000"))
    with pytest.raises(AssertionError, match="Unexpected ROM runtime RAM addr"):
        v0.verify(root2)

    root_gap = _clone_phase0_tree(tmp_path / "ram_gap")
    _patch_json(root_gap / "census/ram_map.json", lambda d: d["segments"].pop(2))
    with pytest.raises(AssertionError, match="RAM segment gap/overlap"):
        v0.verify(root_gap)

    root_slot = _clone_phase0_tree(tmp_path / "ram_slot")
    _patch_json(
        root_slot / "census/ram_map.json",
        lambda d: d["app_dereferenced_slots"][0].__setitem__("segment", "rom_runtime_sram"),
    )
    with pytest.raises(AssertionError, match="outside claimed segment"):
        v0.verify(root_slot)

    root3 = _clone_phase0_tree(tmp_path / "mmio_page")
    _patch_json(
        root3 / "census/mmio_map.json",
        lambda d: d["pages"][0]["registers"][0].__setitem__("addr", "0x1e5300"),
    )
    with pytest.raises(AssertionError, match="wrong page"):
        v0.verify(root3)

    root4 = _clone_phase0_tree(tmp_path / "mmio_refs")
    _patch_json(root4 / "census/mmio_map.json", lambda d: d.__setitem__("total_refs", 1))
    with pytest.raises(AssertionError):
        v0.verify(root4)


def test_verify_app_bin_check_catches_bad_size_sha_and_nonzero_padding(tmp_path: Path, monkeypatch: pytest.MonkeyPatch) -> None:
    # Wrong size
    bad_size = tmp_path / "short.bin"
    bad_size.write_bytes(b"\x00" * 16)
    with pytest.raises(AssertionError):
        v0.verify(ROOT, app_bin=bad_size)

    # Right size, wrong SHA
    bad_sha = tmp_path / "zeros.bin"
    bad_sha.write_bytes(b"\x00" * v0.APP_SIZE)
    with pytest.raises(AssertionError):
        v0.verify(ROOT, app_bin=bad_sha)

    # Right size + accepted SHA, all-zero padding passes
    zero_sha = hashlib.sha256(bad_sha.read_bytes()).hexdigest()
    monkeypatch.setattr(v0, "STOCK_APP_SHA256", zero_sha)
    root = _clone_phase0_tree(tmp_path / "pad_ok")
    _patch_json(root / "census/app_regions.json", lambda d: d.__setitem__("stock_app_sha256", zero_sha))
    assert v0.verify(root, app_bin=bad_sha)["accounted_bytes"] == v0.APP_SIZE

    # Non-zero byte in a padding region must fail
    regions_doc = json.loads((root / "census/app_regions.json").read_text())
    pad_region = next(r for r in regions_doc["regions"] if r["kind"] == "padding")
    dirty = bytearray(v0.APP_SIZE)
    dirty[int(pad_region["lma"], 16) - v0.BASE_VA] = 0xFF
    dirty_bin = tmp_path / "dirty_pad.bin"
    dirty_bin.write_bytes(bytes(dirty))
    dirty_sha = hashlib.sha256(dirty).hexdigest()
    monkeypatch.setattr(v0, "STOCK_APP_SHA256", dirty_sha)
    _patch_json(root / "census/app_regions.json", lambda d: d.__setitem__("stock_app_sha256", dirty_sha))
    with pytest.raises(AssertionError, match="Non-zero padding region"):
        v0.verify(root, app_bin=dirty_bin)


# ---------------------------------------------------------------------------
# 3. Unit tests for tools/generate_phase0_census.py helpers
# ---------------------------------------------------------------------------

def test_parse_rom_lst(tmp_path: Path) -> None:
    lst = tmp_path / "rom.lst"
    lst.write_text(
        "  # header noise\n"
        "__stub_local_irq_enable:\n"
        "  106d98:    bf f3 00 00 \tgoto -0x6978 <local_irq_enable : 100420 >\n"
        "\n"
        "empty_label:\n"
        "local_irq_enable:\n"
        "  100420:    c0 ff 8c fc 00 00 \tr0 = 0xfc8c <the_debug_isr_stack : fc8c >\n"
        "  100426:    20 00 \trts\n"
    )
    by_off, funcs = g0.parse_rom_lst(lst)
    assert by_off == {0x106D98: "__stub_local_irq_enable", 0x100420: "local_irq_enable"}
    assert "empty_label" not in funcs
    assert funcs["local_irq_enable"][0] == 0x100420
    assert len(funcs["local_irq_enable"][1]) == 2


def test_find_jump_tables_tbb_and_tbh() -> None:
    base = 0x1000
    # Layout:
    # 0x1000: if (r0 > 2) goto 100   (3 cases -> 3 bytes padded to 4)
    # 0x1004: tbb [r0]               (2 B, table @ 0x1006..0x100A, min target = 0x1006 + 2*2 = 0x100A)
    # 0x100A: tbb [r1]               (unguarded fallback, 2 entries [2, 3] -> 2 B @ 0x100C..0x100E, stops at 0x1010? Wait: min_tgt = 0x100C + 2*1 = 0x100E)
    # 0x100E: if (r1 >= 2) goto 100  (2 cases -> 4 bytes)
    # 0x1012: tbh [r1]               (2 B, table @ 0x1014..0x1018, halfwords [2, 4] -> min target = 0x1014 + 4 = 0x1018)
    # 0x1018: tbh [r2]               (unguarded fallback, halfwords [2, 3] -> 4 B @ 0x101A..0x101E)
    # 0x101E: tbb [r0] inside embed_ranges -> must be skipped!
    blob = bytearray(0x40)
    # Guarded tbb (3 cases -> tbytes=4): entries [2, 4, 6], pad 0
    blob[0x06:0x0A] = bytes([2, 4, 6, 0])
    # Unguarded tbb: entries [1, 2] -> min_tgt = 0x100C + 2 = 0x100E -> k stops at 2 (tbytes=2)
    blob[0x0C:0x0E] = bytes([1, 2])
    # Guarded tbh (2 cases -> tbytes=4): entries [2, 5]
    struct.pack_into("<HH", blob, 0x14, 2, 5)
    # Unguarded tbh: entries [2, 4] -> min_tgt = 0x101A + 4 = 0x101E -> stops at k=2 (tbytes=4)
    struct.pack_into("<HH", blob, 0x1A, 2, 4)

    insns = [
        (0x1000, b"\x00" * 4, "if (r0 > 2) goto 100"),
        (0x1004, b"\x00\x00", "tbb [r0]"),
        (0x1006, b"\x00\x00", "tbb [r9]"),  # inside table bytes — must be skipped!
        (0x100A, b"\x00\x00", "tbb [r1]"),
        (0x100E, b"\x00" * 4, "if (r1 >= 2) goto 100"),
        (0x1012, b"\x00\x00", "tbh [r1]"),
        (0x1018, b"\x00\x00", "tbh [r2]"),
        (0x101E, b"\x00\x00", "tbb [r0]"),  # in embed_ranges
    ]
    tables = g0.find_jump_tables(insns, bytes(blob), base, 0x1000, 0x1040, embed_ranges=[(0x101E, 0x1028)])
    assert len(tables) == 4
    assert [(t["kind"], t["table_va"], t["size"], t["cases"]) for t in tables] == [
        ("tbb", 0x1006, 4, 3),
        ("tbb", 0x100C, 2, 2),
        ("tbh", 0x1014, 4, 2),
        ("tbh", 0x101A, 4, 2),
    ]
    assert tables[0]["targets"] == [0x100A, 0x100E, 0x1012]
    assert tables[2]["targets"] == [0x1018, 0x101E]

    # Malformed jump table whose min target does not equal tbase + tbytes raises AssertionError
    bad_blob = bytearray(0x20)
    bad_blob[0x06:0x0A] = bytes([5, 6, 7, 0])  # min target 0x1010 != 0x100A
    bad_insns = [
        (0x1000, b"\x00" * 4, "if (r0 > 2) goto 100"),
        (0x1004, b"\x00\x00", "tbb [r0]"),
    ]
    with pytest.raises(AssertionError, match="Jump table end mismatch"):
        g0.find_jump_tables(bad_insns, bytes(bad_blob), base, 0x1000, 0x1020, embed_ranges=[])


def test_is_uncond_end_and_is_prologue() -> None:
    for asm in ("rts", "rti", "pc = [sp++]", "{pc, r7-r4} = [sp++]", "goto -16", "goto 42"):
        assert g0.is_uncond_end(asm), asm
    for asm in ("if (r0 == 0) goto 4", "call -12", "{rets, r4} = [sp++]", "nop", "r0 = 0"):
        assert not g0.is_uncond_end(asm), asm

    for asm in ("[--sp] = rets", "[--sp] = {rets, r7-r4}", "[--sp] = {rets, r4}"):
        assert g0.is_prologue(asm), asm
    for asm in ("[--sp] = {r3-r0}", "sp += -8", "rts"):
        assert not g0.is_prologue(asm), asm


def test_subtract_ranges() -> None:
    assert g0.subtract_ranges(0, 100, []) == [(0, 100)]
    assert g0.subtract_ranges(0, 100, [(200, 300)]) == [(0, 100)]
    assert g0.subtract_ranges(0, 100, [(40, 60), (10, 20)]) == [(0, 10), (20, 40), (60, 100)]
    assert g0.subtract_ranges(0, 100, [(0, 10), (90, 100)]) == [(10, 90)]
    assert g0.subtract_ranges(0, 100, [(10, 50), (30, 70)]) == [(0, 10), (70, 100)]
    assert g0.subtract_ranges(0, 100, [(0, 100)]) == []


def test_classify_domain() -> None:
    assert g0.classify_domain(0x1E00120, "text.startup", None) == ("crt0", "sdk_startup")
    assert g0.classify_domain(0x02005640, "data_code", None) == ("jieli_data_code", "jieli_sdk")

    # text2 bands
    assert g0.classify_domain(0x1E3A600, "text2", None) == ("jieli_sdk_btctrler", "jieli_sdk")
    assert g0.classify_domain(0x1E42600, "text2", None) == ("jieli_sdk_crypto", "jieli_sdk")
    assert g0.classify_domain(0x1E43000, "text2", None) == ("jieli_sdk_ota", "jieli_sdk")
    assert g0.classify_domain(0x1E44400, "text2", None) == ("jieli_sdk_clock_power", "jieli_sdk")

    # text1 with src_file hints
    assert g0.classify_domain(0x1E05000, "text1", "userlog_fw.c") == ("tk5_userlog", "tk5_oem")
    assert g0.classify_domain(0x1E2C000, "text1", "fatfs_fw.c") == ("jieli_sdk_ble", "jieli_sdk")

    # text1 VA bands without hints
    expected_bands = [
        (0x1E01000, "tk5_board_power_ota", "tk5_oem"),
        (0x1E05000, "tk5_ycbt_userlog_fs", "tk5_oem"),
        (0x1E09000, "tk5_ppg_measure_time", "tk5_oem"),
        (0x1E10000, "tk5_ycbt_history_live", "tk5_oem"),
        (0x1E15000, "tk5_tasks_ble_glue", "tk5_oem"),
        (0x1E1A000, "tk5_algo_hrm_hrv", "tk5_oem"),
        (0x1E22000, "tk5_imu_sleep_spo2", "tk5_oem"),
        (0x1E29000, "libgcc_softfloat_dsp", "jieli_sdk"),
        (0x1E2D000, "jieli_sdk_btstack_fatfs", "jieli_sdk"),
        (0x1E33000, "jieli_sdk_system_vfs", "jieli_sdk"),
    ]
    for va, dom, owner in expected_bands:
        assert g0.classify_domain(va, "text1", None) == (dom, owner)


def test_load_named_src_map_and_ram_notes(tmp_path: Path) -> None:
    # Missing dirs return empty maps
    assert g0.load_named_src_map(tmp_path) == {}
    assert g0.load_named_ram_notes(tmp_path) == {}

    # Synthetic src/ycbt/*.c
    ycbt = tmp_path / "src/ycbt"
    ycbt.mkdir(parents=True)
    (ycbt / "a_fw.c").write_text(
        "/* 0x01e041a0 */\nvoid tk5_userlog_write(void) {}\n"
        "/* FUN_01e05000 */\nint tk5_helper(int x) { return x; }\n"
        "/* 0x01e00010 below BASE */\nvoid tk5_ignored(void) {}\n"
    )
    (ycbt / "b_fw.c").write_text(
        "/* 0x01e041a0 duplicate */\nvoid tk5_duplicate_loses(void) {}\n"
    )
    src_map = g0.load_named_src_map(tmp_path)
    assert src_map == {
        0x1E041A0: ("tk5_userlog_write", "a_fw.c"),
        0x1E05000: ("tk5_helper", "a_fw.c"),
    }

    # Synthetic NAMED-RAM.md
    stubs = tmp_path / "src/stubs"
    stubs.mkdir(parents=True)
    (stubs / "NAMED-RAM.md").write_text(
        "| Abs | Name | Role |\n"
        "| --- | --- | --- |\n"
        "| `0x3b04`/`0x3b08` | OTA arena | RX buffer |\n"
        "| `0x1e0000` | MMIO ignored | not RAM |\n"
    )
    ram_notes = g0.load_named_ram_notes(tmp_path)
    assert ram_notes == {
        0x3B04: "OTA arena — RX buffer",
        0x3B08: "OTA arena — RX buffer",
    }

    # Real repo smoke checks (legacy src/ycbt/*_fw.c & src/stubs/NAMED-RAM.md were retired in Phase 4;
    # their extracted metadata lives permanently in census/functions.json and census/ram_map.json).
    fn_doc = json.loads((ROOT / "census/functions.json").read_text(encoding="utf-8"))
    assert fn_doc["named_non_sub_count"] >= 250
    ram_doc = json.loads((ROOT / "census/ram_map.json").read_text(encoding="utf-8"))
    noted = {int(s["addr"], 16): s["note"] for s in ram_doc["app_dereferenced_slots"] if s.get("note")}
    assert 0x0A78 in noted


def test_disasm_blob_invokes_toolchain_and_parses_output(tmp_path: Path) -> None:
    fake_objdump = (
        "s.elf:     file format ELF32-q32s\n"
        "\n"
        "Disassembly of section .text:\n"
        "_s:\n"
        " 1e00120:    34 00             \t[--sp] = rets\n"
        " 1e00122:    20 00             \trts\n"
    )
    calls: list[list[str]] = []

    def fake_check_call(cmd: list[str]) -> int:
        calls.append(cmd)
        return 0

    with (
        mock.patch.object(g0.subprocess, "check_call", side_effect=fake_check_call),
        mock.patch.object(g0.subprocess, "check_output", return_value=fake_objdump) as mock_out,
    ):
        insns = g0.disasm_blob(tmp_path, b"\x34\x00\x20\x00", 0x1E00120)

    assert len(calls) == 2
    assert calls[0][0] == str(tmp_path / "clang")
    assert "-target" in calls[0] and "q32s" in calls[0]
    assert calls[1][0] == str(tmp_path / "ld")
    assert "-m" in calls[1] and "elf32q32s" in calls[1] and "0x1e00120" in calls[1]
    assert mock_out.call_args[0][0][0] == str(tmp_path / "objdump")
    assert insns == [
        (0x1E00120, b"\x34\x00", "[--sp] = rets"),
        (0x1E00122, b"\x20\x00", "rts"),
    ]


def test_generator_cli_rejects_bad_app_bin(tmp_path: Path) -> None:
    fake_rom = tmp_path / "rom.lst"
    fake_rom.write_text("")
    bad_size = tmp_path / "short.bin"
    bad_size.write_bytes(b"\x00" * 32)
    res1 = subprocess.run(
        [
            sys.executable,
            str(ROOT / "tools/generate_phase0_census.py"),
            "--app-bin",
            str(bad_size),
            "--q32s-bin",
            str(tmp_path),
            "--rom-lst",
            str(fake_rom),
        ],
        capture_output=True,
        text=True,
        check=False,
    )
    assert res1.returncode != 0
    assert "Expected 291632 B app.bin" in res1.stderr

    bad_sha = tmp_path / "badsha.bin"
    bad_sha.write_bytes(b"\x00" * g0.APP_SIZE)
    res2 = subprocess.run(
        [
            sys.executable,
            str(ROOT / "tools/generate_phase0_census.py"),
            "--app-bin",
            str(bad_sha),
            "--q32s-bin",
            str(tmp_path),
            "--rom-lst",
            str(fake_rom),
        ],
        capture_output=True,
        text=True,
        check=False,
    )
    assert res2.returncode != 0
    assert "Expected stock 1.20 app.bin sha256" in res2.stderr
