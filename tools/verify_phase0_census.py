#!/usr/bin/env python3
"""Verify Phase 0 binary census & ABI artifacts against all exit-gate invariants.

Runs purely on committed repo files (census/*.json, linker/rom_symbols.ld,
include/ac632n/rom_api.h, q32s-out/matching/units.json) with stdlib Python so
CI can gate every PR. Optionally cross-checks raw byte padding if --app-bin is
provided locally.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import re
from collections import Counter
from pathlib import Path

BASE_VA = 0x1E00120
APP_SIZE = 291632
END_VA = BASE_VA + APP_SIZE
STOCK_APP_SHA256 = "428bf51fa54bcf15f3beabe10f2111f17740ff6c47a4c82a318368d7565f7a56"
RODATA_START, RODATA_END = 0x1E35DAC, 0x1E3A5F8


def verify(repo_root: Path, app_bin: Path | None = None) -> dict[str, int]:
    census_dir = repo_root / "census"
    app_regions = json.loads((census_dir / "app_regions.json").read_text())
    functions_doc = json.loads((census_dir / "functions.json").read_text())
    recon_doc = json.loads((census_dir / "units_reconciliation.json").read_text())
    ram_doc = json.loads((census_dir / "ram_map.json").read_text())
    mmio_doc = json.loads((census_dir / "mmio_map.json").read_text())
    rom_ld = (repo_root / "linker/rom_symbols.ld").read_text()
    rom_h = (repo_root / "include/ac632n/rom_api.h").read_text()
    legacy_units = json.loads((repo_root / "q32s-out/matching/units.json").read_text())

    # 1. 100% byte-exact, gap-free, overlap-free partition of app.bin (0x1E00120..0x1E47450)
    assert app_regions["stock_app_sha256"] == STOCK_APP_SHA256
    assert app_regions["total_bytes"] == APP_SIZE
    assert app_regions["accounted_bytes"] == APP_SIZE

    sec_cursor = BASE_VA
    for sec in app_regions["sections"]:
        s = int(sec["lma"], 16)
        e = int(sec["lma_end"], 16)
        sz = int(sec["size"])
        assert sz > 0 and e - s == sz, f"Invalid section span: {sec}"
        assert s == sec_cursor, f"Section gap/overlap at {hex(s)} != {hex(sec_cursor)}: {sec}"
        sec_cursor = e
    assert sec_cursor == END_VA, f"Sections ended at {hex(sec_cursor)} != {hex(END_VA)}"

    cursor = BASE_VA
    total_size = 0
    kind_bytes: Counter[str] = Counter()
    owner_bytes: Counter[str] = Counter()
    jt_count = 0
    embed_count = 0
    for r in app_regions["regions"]:
        s = int(r["lma"], 16)
        e = int(r["lma_end"], 16)
        sz = int(r["size"])
        assert sz > 0, f"Non-positive region size: {r}"
        assert e - s == sz, f"Region size mismatch: {r}"
        assert s == cursor, f"Gap or overlap at LMA {hex(s)} (expected {hex(cursor)}): {r}"
        cursor = e
        total_size += sz
        kind_bytes[r["kind"]] += sz
        owner_bytes[r["owner"]] += sz
        if r["kind"].startswith("jump_table_"):
            jt_count += 1
        elif r["kind"] == "embedded_rodata":
            embed_count += 1
    assert cursor == END_VA, f"Regions ended at {hex(cursor)} != {hex(END_VA)}"
    assert total_size == APP_SIZE
    assert dict(sorted(kind_bytes.items())) == app_regions["summary_by_kind_bytes"], "summary_by_kind_bytes drift"
    assert dict(sorted(owner_bytes.items())) == app_regions["summary_by_owner_bytes"], "summary_by_owner_bytes drift"
    assert jt_count == app_regions["jump_table_count"], "jump_table_count drift"
    assert embed_count == app_regions["embedded_rodata_count"], "embedded_rodata_count drift"

    # 2. Canonical functions: strictly non-overlapping within every section & owned/classified
    fns = functions_doc["functions"]
    assert len(fns) == functions_doc["total_functions"]
    by_sec: dict[str, list[tuple[int, int, str]]] = {}
    sec_counts: Counter[str] = Counter()
    owner_counts: Counter[str] = Counter()
    named_non_sub = 0
    fn_va_set: set[str] = set()
    for fn in fns:
        va = int(fn["va"], 16)
        end_va = int(fn["end_va"], 16)
        assert end_va - va == fn["size"] > 0
        assert fn["owner"] in ("tk5_oem", "jieli_sdk", "sdk_startup")
        by_sec.setdefault(fn["section"], []).append((va, end_va, fn["name"]))
        sec_counts[fn["section"]] += 1
        owner_counts[fn["owner"]] += 1
        if not fn["name"].startswith("sub_"):
            named_non_sub += 1
        fn_va_set.add(fn["va"])
    assert dict(sorted(sec_counts.items())) == functions_doc["counts_by_section"], "counts_by_section drift"
    assert dict(sorted(owner_counts.items())) == functions_doc["counts_by_owner"], "counts_by_owner drift"
    assert named_non_sub == functions_doc["named_non_sub_count"], "named_non_sub_count drift"
    for sec, spans in by_sec.items():
        spans.sort()
        for i in range(len(spans) - 1):
            assert spans[i][1] <= spans[i + 1][0], (
                f"Overlapping canonical functions in {sec}: {spans[i]} vs {spans[i + 1]}"
            )

    # 3. Legacy units.json reconciliation: every legacy unit & overlap accounted for
    assert recon_doc["legacy_units_total"] == len(legacy_units)
    assert len(recon_doc["reconciliation"]) == len(legacy_units)
    assert recon_doc["legacy_overlap_pairs_total"] == len(recon_doc["legacy_overlap_pairs"]) == 54
    for pair in recon_doc["legacy_overlap_pairs"]:
        a_end = int(pair["first_va"], 16) + int(pair["first_size"])
        b_start = int(pair["second_va"], 16)
        assert a_end > b_start and pair["overlap_bytes"] == a_end - b_start, f"Invalid overlap pair: {pair}"
    legacy_ids = {u["id"] for u in legacy_units}
    recon_ids = {r["legacy_id"] for r in recon_doc["reconciliation"]}
    assert legacy_ids == recon_ids, "Reconciliation ID set does not match units.json"
    status_counts: Counter[str] = Counter()
    for r in recon_doc["reconciliation"]:
        status_counts[r["status"]] += 1
        if r["canonical_va"] is not None:
            assert r["canonical_va"] in fn_va_set, f"Dangling canonical_va in reconciliation: {r}"
        if r["status"] == "rodata_false_positive":
            va = int(r["legacy_va"], 16)
            assert RODATA_START <= va < RODATA_END, f"rodata_false_positive outside .rodata: {r}"
    assert dict(sorted(status_counts.items())) == recon_doc["summary_by_status"], "summary_by_status drift"

    # 4. Mask-ROM ABI: bidirectional match between linker/rom_symbols.ld and include/ac632n/rom_api.h
    all_provides = re.findall(r"PROVIDE\(([A-Za-z0-9_]+)\s*=\s*(0x[0-9a-fA-F]+)\);", rom_ld)
    provide_map: dict[str, int] = {}
    for sym, addr_hex in all_provides:
        assert sym not in provide_map, f"Duplicate PROVIDE symbol in rom_symbols.ld: {sym}"
        provide_map[sym] = int(addr_hex, 16)

    stub_provides = {k: v for k, v in provide_map.items() if k.startswith("__stub_")}
    assert len(stub_provides) == 154, f"Expected 154 BD19 __stub_* vectors, got {len(stub_provides)}"
    for sym, addr in stub_provides.items():
        assert 0x02106D98 <= addr <= 0x02106FFC and (addr % 4) == 0, f"Invalid __stub_* addr {sym}={hex(addr)}"

    rom_aliases = [(k, v) for k, v in provide_map.items() if k.startswith("rom_")]
    assert len(rom_aliases) == 47, f"Expected 46 runtime stubs + rom_main_entry (47), got {len(rom_aliases)}"
    for sym, addr in rom_aliases:
        assert addr == 0x00106060 or (0x02106D98 <= addr <= 0x02106FFC), f"Out-of-range ROM sym {sym}={hex(addr)}"
        if sym != "rom_main_entry":
            stub_sym = "__stub_" + sym.removeprefix("rom_")
            assert provide_map.get(stub_sym) == addr, f"Mismatched stub alias {sym} vs {stub_sym}"
        assert re.search(rf"\b{re.escape(sym)}\s*\(", rom_h), f"Missing C declaration for {sym} in rom_api.h"

    header_rom_syms = set(re.findall(r"\b(rom_[A-Za-z0-9_]+)\s*\(", rom_h))
    ld_rom_syms = {k for k, _ in rom_aliases}
    assert header_rom_syms == ld_rom_syms, (
        f"rom_api.h vs rom_symbols.ld mismatch: only_in_h={header_rom_syms - ld_rom_syms}, "
        f"only_in_ld={ld_rom_syms - header_rom_syms}"
    )

    # 5. RAM ownership map: complete 64 KiB (0x0000..0x10000) partition, pinned vs relocatable
    ram_cursor = 0
    seg_bounds: dict[str, tuple[int, int]] = {}
    for seg in ram_doc["segments"]:
        s = int(seg["start"], 16)
        e = int(seg["end"], 16)
        assert s == ram_cursor, f"RAM segment gap/overlap at {hex(s)} != {hex(ram_cursor)}"
        assert e - s == seg["size"]
        assert seg["ownership"] in ("rom_pinned", "app_relocatable")
        assert isinstance(seg["relocatable"], bool)
        assert seg["relocatable"] == (seg["ownership"] == "app_relocatable"), f"RAM relocatable mismatch: {seg}"
        seg_bounds[seg["name"]] = (s, e)
        ram_cursor = e
    assert ram_cursor == ram_doc["sram_total_bytes"] == 0x10000
    assert len(ram_doc["rom_runtime_symbols"]) > 0
    for sym in ram_doc["rom_runtime_symbols"]:
        a = int(sym["addr"], 16)
        assert 0xFC00 <= a < 0x10000, f"Unexpected ROM runtime RAM addr outside 0xFC00..0xFFFF: {sym}"
    assert ram_doc["app_dereferenced_slots_count"] == len(ram_doc["app_dereferenced_slots"])
    for slot in ram_doc["app_dereferenced_slots"]:
        a = int(slot["addr"], 16)
        lo, hi = seg_bounds[slot["segment"]]
        assert lo <= a < hi, f"RAM slot {slot['addr']} outside claimed segment {slot['segment']}"

    # 6. MMIO map sanity
    assert mmio_doc["total_unique_addrs"] > 0
    counted_regs = 0
    counted_refs = 0
    for page in mmio_doc["pages"]:
        page_addr = int(page["page"], 16)
        assert len(page["registers"]) == page["reg_count"]
        page_refs = 0
        for reg in page["registers"]:
            raddr = int(reg["addr"], 16)
            assert 0x1A0000 <= raddr < 0x1F4000, f"Out-of-range MMIO register: {reg}"
            assert (raddr & 0xFFFF00) == page_addr, f"MMIO reg {reg['addr']} in wrong page {page['page']}"
            page_refs += int(reg["refs"])
        assert page_refs == page["total_refs"], f"MMIO page total_refs drift: {page['page']}"
        counted_regs += page["reg_count"]
        counted_refs += page_refs
    assert counted_regs == mmio_doc["total_unique_addrs"]
    assert counted_refs == mmio_doc["total_refs"]

    # 7. Optional check against stock app.bin on disk
    if app_bin is not None:
        blob = app_bin.read_bytes()
        assert len(blob) == APP_SIZE
        assert hashlib.sha256(blob).hexdigest() == STOCK_APP_SHA256
        for r in app_regions["regions"]:
            if r["kind"] == "padding":
                s = int(r["lma"], 16) - BASE_VA
                e = int(r["lma_end"], 16) - BASE_VA
                assert all(b == 0 for b in blob[s:e]), f"Non-zero padding region {r}"

    return {
        "accounted_bytes": total_size,
        "regions": len(app_regions["regions"]),
        "canonical_functions": len(fns),
        "legacy_units_reconciled": len(legacy_units),
        "legacy_overlaps_resolved": recon_doc["legacy_overlap_pairs_total"],
        "rom_bindings": len(rom_aliases),
        "ram_segments": len(ram_doc["segments"]),
        "mmio_registers": mmio_doc["total_unique_addrs"],
    }


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--repo-root", type=Path, default=Path(__file__).resolve().parents[1])
    ap.add_argument("--app-bin", type=Path, default=None, help="Optional local stock 1.20 app.bin for byte verification")
    args = ap.parse_args()
    stats = verify(args.repo_root.resolve(), args.app_bin)
    print("PHASE0_CENSUS_OK:", json.dumps(stats))


if __name__ == "__main__":
    main()
