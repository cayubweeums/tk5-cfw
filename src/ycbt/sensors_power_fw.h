/* NON_MATCHING — sensors/power ownership index (stock 1.20).
 * Readable leaves: fuel_fw / wear_fw / adc_fw / led_fw / power_events_fw.
 * Gate A keeps MATCHING asm for FUN bodies; this header is the promote map.
 *
 * Cite-only deepening (2026-12-14):
 * - Index only — do not duplicate leaf macros; fuel/wear/adc/led/power_events
 *   own the VAs (local-sensors-power-crosscite-20261214.md).
 * - RAM 0x4504 here is LED PWM desc copy (led_fw), NOT measure +0x104 CLOSED.
 * - Soft-poweroff POWER_LOW-only ≠ ADV quiet; charge cbs ROM-outside declare-only.
 * Follow-on (2026-12-14, frame-c6-absorb / local-c6): all 31 .c companions under src/ycbt
 * now Cite-only; smoke ELF ≠ flash; packer-valid upgrade29/30 LIVE; custom_flash 100%
 * (q32s-out/frame-c6-absorb-20261214.md; fuel_fw.h batt=100% cite stays here).
 */
#ifndef TK5_SENSORS_POWER_FW_H
#define TK5_SENSORS_POWER_FW_H

#include "adc_fw.h"
#include "fuel_fw.h"
#include "led_fw.h"
#include "power_events_fw.h"
#include "wear_fw.h"

/* Key VAs / RAM (maps + NAMED-RAM.md; power_events_fw.h cross-cites marked ⇠):
 *   fuel %        bRam00000b11 ← FUN_01e075ea read (TK5_BATTERY_PCT_RAM); writer
 *                 FUN_01e07940 hysteresis; LUT FUN_01e0774a @0x1e38558 (fuel_fw.h)
 *   IMU wear gate FUN_01e09fb2 axes lo=5 hi=0x50, flag +0x441 (wear_fw.h TK5_WEAR_*)
 *   sleep obj     *(0x3ab0+0xec); +0xeb stage / +0xed wear-abandon; evt10 → cb 0x4b44
 *                 (SLEEP-WEAR-GATE.md; wear_fw.h TK5_SLEEP_*_OFF)
 *   charge cbs    ROM @0x4b4c/0x4b50 via FUN_01e03e6c trampoline, return==5 =
 *                 wear-fail (TK5_RAM_CHARGE_CB0/CB1; COVERAGE evidence — declare-only)
 *   LED PWM       start FUN_01e057ee copies 0x10 desc → RAM @0x4504; stop 0591a sets
 *                 state @0x4570=6 (TK5_RAM_LED_*); terminal ROM cb @0x4af8 →
 *                 FUN_01e02e62 opcode path (led_fw.h; WAVE66/67/79) — RAM 0x4504 is the
 *                 LED desc copy, NOT measure +0x104 (CLOSED stock NULL); do not reopen
 *   soft-poweroff POWER_LOW-only halt/reboot chain (NOT an ADV pause; trigger is low
 *                 batt, live 0x0200 byte was 0x50 ≈80% so it did not fire):
 *                 FUN_01e07228 → 05d08(1) → 07016 → sleep(200) [func_0x02106db8] →
 *                 06cc0 → schedules FUN_01e32592(…, SUB_01e0ee86, 300) → delayed ROM
 *                 halt (WAVE67/69/71-FINDINGS.md); string TK5_PWR_STR_SOFT_POWEROFF =
 *                 0x1e36447 "POWER_LOW TO SOFT_POWEROFF" (frame/app-strings.txt:1485);
 *                 quiesce decls FUN_01e041a0/05af2/06fe2/0ee86 — all in power_events_fw.h ⇠
 * ROM: PWM @0x4af8 / charge cbs @0x4b4c/50 — declare-only in rom_sdk.h; bodies live
 * in ROM, do not invent. Sleep poison 0x1e22a78–0x1e23b2e stays InsnWindow/MATCHING.
 */

#endif
