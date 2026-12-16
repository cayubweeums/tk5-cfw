# Firmware source tree (functional decomp)

Gate A INCLUDE_ASM census is **closed** (`asm/` ~1350 units). This directory is the
**readable / linkable** side of the bar — not more `.byte` dumps.

## Layout

| Path | Role |
| --- | --- |
| `../asm/FUN_*.s` | MATCHING stock bytes (Gate A). Prefer leave as-is until a C rewrite matches. |
| `../q32s-out/matching/c/FUN_*.c` | Same MATCHING units as clang-friendly C payloads. |
| `src/ycbt/` | Firmware-facing wrappers / NON_MATCHING C that call MATCHING leaves. |
| `src/stubs/` | Declared ROM/RTOS/SDK entrypoints we do **not** own (no invented bodies). |
| `src/link/` | Experimental q32s link scripts / smoke helpers (not flashable). |

## Rules

1. Do not invent TK5 `apps/` — public JieLi demos are hid/spp only.
2. Poison sleep-FSM VAs stay INCLUDE_ASM bytes; ban index `src/ycbt/sleep_fsm_poison_fw.h` (never ForceDecomp `0x1e22a78`–`0x1e23b2e`).
3. Promote order: see `src/ycbt/PROMOTE.md`.
4. Reseal / flash vehicle: see [`docs/BUILD.md`](../docs/BUILD.md) and [`docs/FLASH.md`](../docs/FLASH.md).

## Cite notes

- **Gate A**: `../asm/FUN_*.s` + `../q32s-out/matching/c/` — MATCHING census closed.
- **Flash vehicle** = stitch/packer-valid → CDN UFW. Link-smoke ELF is **not** bootable/flashable.
- **ROM stubs**: `stubs/rom_sdk.h` = declare-only; `stubs/rom_weak.c` = smoke-link fakes, never flashed.
- **Poison FSM ban**: `ycbt/sleep_fsm_poison_fw.h` index only.
