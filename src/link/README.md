# Experimental q32s link

Cite-only deepening (2026-12-14):
- `rom_weak.c` = intentional fake for smoke ELF only — never flash; declare-only catalog is `rom_sdk.h` (`local-romsdk-cite-deepen-20261214.md`).
- Flash vehicle LIVE = stitch/packer-valid → CDN UFW (upgrade29/30) — **not** `smoke_*.elf` (no ELF `_start`).
- 0 ELF undef on smoke_combo proves archive/toolchain shape only (`SDK-GLUE-NOTES.md`).

## What exists

- `q32s-out/matching/libstock_matching.a` — 1349 MATCHING objects (`tools/build_matching_archive.py`)
- `src/stubs/rom_sdk.h` — declare-only ROM/memset/alloc/FatFS/BLE symbols
- `src/stubs/rom_weak.c` — **intentional fake** bodies for link smoke only (never flash)
- `src/link/smoke_entry.c` — pulls `FUN_01e092f0` from the archive
- `src/ycbt/*_fw.*` — NON_MATCHING readable maps (not Gate A replacements)

## Proven smoke (2026-12-14)

```bash
export JIELI_Q32S=$PWD/tools/jieli-toolchain/prefix/q32s
$JIELI_Q32S/bin/clang -target q32s -c -O2 -fno-builtin -I src/stubs \
  -o q32s-out/matching/link-smoke/rom_weak.o src/stubs/rom_weak.c
$JIELI_Q32S/bin/clang -target q32s -c -O2 -fno-builtin \
  -o q32s-out/matching/link-smoke/smoke_entry.o src/link/smoke_entry.c

# GetDeviceLog thunk+reader + intentional rom_weak → smoke_gdl_weak.elf (0 undef)
# LED chain MATCHING objs (068dc…02e62) + rom_weak → smoke_led.elf (0 undef; not flashable)
# Combined: smoke_combo.c + CRC/DI/setTime/measure/GDL/LED/SLEEP + rom_weak → smoke_combo.elf (0 undef)
# Task bodies: misc/bphr/gs address-of → smoke_boot_tasks.elf (0 undef; still no ROM _start)
# extract one leaf
$JIELI_Q32S/bin/ar x q32s-out/matching/libstock_matching.a FUN_01e092f0.o
# clang driver passes wrong ld emulation (elf_x86_64) — use raw ld:
$JIELI_Q32S/bin/ld -m elf32q32s -o q32s-out/matching/link-smoke/smoke_crc_only.elf \
  q32s-out/matching/link-smoke/smoke_entry.o FUN_01e092f0.o
```

Result: ELF32 `e_machine=0xf2` (q32s), symbols `tk5_link_smoke_crc_empty` + `FUN_01e092f0`.
Warning only: no `_start` (expected — not a boot image).

Pitfall: `$JIELI_Q32S/bin/clang -target q32s …` **compile** works; **link via clang** fails with `unrecognised emulation mode: elf_x86_64`. Always link with `$JIELI_Q32S/bin/ld -m elf32q32s`.

## What does **not** exist

- TK5 product `apps/` tree (public `fw-AC63_BT_SDK` is hid/spp demos only)
- Real ROM `.a` / BLE stack objects for AC632N from this tree
- Bootable `_start` / interrupt vectors / CDN-shaped `app.bin` from this smoke

## Honest next link step

1. Keep Gate A archive as the product code blob.
2. **Flash path:** stitch → CDN UFW reseal — not this smoke ELF (`link-smoke/BOOT-PATH.md`).
3. Do not invent TK5 `apps/` or flash a partial link image.
4. Grow smoke only when a leaf emits real ELF `U`s; most product ROM reach is abs/RAM callbacks.
