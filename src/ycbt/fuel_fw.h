/* Fuel / battery % path — NON_MATCHING documentation (maps).
 * deviceInfo[5] ← FUN_01e075ea reads bRam @0xb11; writer = FUN_01e07940 (hysteresis).
 * MATCHING leaves stay in asm/.
 *
 * Cite-only deepening (2026-12-14 Gate C LIVE):
 * - Post-upgrade30 deviceInfo batt=100% via this path (FUN_01e075ea ← uRam00000b11).
 * - Charge gate FUN_01e09590 blocks measure start when charging (measure_fw.h);
 *   soft-poweroff POWER_LOW-only (power_events_fw.h) — not fuel % alone.
 * - Prefer seat-in-case for OTA when batt low or ADV quiet; fuel index also in
 *   sensors_power_fw.h. Cross-cite deviceinfo_fw.h for reply layout.
 */
#ifndef TK5_YCBT_FUEL_FW_H
#define TK5_YCBT_FUEL_FW_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

uint8_t FUN_01e075ea(void);  /* read % */
uint32_t FUN_01e07678(void); /* filtered mV */
uint32_t FUN_01e0774a(void); /* LUT @ 0x1e38558 → 0..100 */
void FUN_01e07940(void);     /* hysteresis write bRam00000b11 */
int FUN_01e09590(int arg);   /* charge flag (bRam001a1819>>3)&1 */

#define TK5_BATTERY_PCT_RAM 0xb11u

/* Host-readable helpers (NON_MATCHING). Full LUT: parity/ycbt_battery.c */
int tk5_fuel_pct_in_range(uint16_t mv_units); /* 0 / 100 / -1 → LUT */
int tk5_fuel_hysteresis_should_write(uint8_t stored, uint8_t new_pct);

/* Device-side NON_MATCHING draft of FUN_01e0774a (LUT lerp). */
uint8_t tk5_fuel_pct_from_mv(uint32_t mv);
uint8_t tk5_fuel_pct_read(void);
/* Device-side NON_MATCHING draft of FUN_01e075ea (read @0xb11). */
uint8_t tk5_fuel_pct_ram(void);
/* Device-side NON_MATCHING draft of FUN_01e07940 (hysteresis write). */
void tk5_fuel_pct_hysteresis_write(void);
/* Device-side NON_MATCHING draft of FUN_01e07678 (filtered mV). */
uint32_t tk5_fuel_filtered_mv(void);
/* Device-side NON_MATCHING draft of FUN_01e09590 (charge bit). */
int tk5_charge_flag(void);
/* Device-side NON_MATCHING draft of FUN_01e07650 (40B float EMA). */
void tk5_fuel_float_ema(uint32_t sample, uint32_t alpha, uint32_t *out);
/* Device-side NON_MATCHING draft of FUN_01e07954 (Gate A 42 min-track). */
uint8_t tk5_fuel_min_track(uint8_t sample, uint32_t mode_ge);
void tk5_fuel_min_changed_arm(uint8_t neu); /* declare-only past Gate A */
/* Device-side NON_MATCHING draft of FUN_01e0e380 (Gate A 44 charge bits OR). */
void tk5_charge_bits_pre(void);
void tk5_charge_bits_post(void);
void tk5_charge_bits_or(uint32_t bit);
/* Device-side NON_MATCHING draft of FUN_01e261da (Gate A 44) — 0x3AB0+304 gate + 0xB10 cb.
 * Gate A stock_size=44 AUTHORITATIVE; INCLUDE_ASM keep. */
int32_t tk5_fuel_bank_dispatch_or_129(uint32_t arg);
/* Device-side NON_MATCHING draft of FUN_01e0209e (Gate A stock_size=50 AUTHORITATIVE) —
 * slot table @0x4B70 vs meta @0x4CD8 thresh. Fully inline; INCLUDE_ASM keep. */
uint32_t tk5_fuel_slot_thresh_gt(void);
/* Device-side NON_MATCHING draft of FUN_01e03126 (Gate A stock_size=34 AUTHORITATIVE) —
 * obj = *[0x3EA0+44]; optional half out = b[obj+9] or 0; ret [obj+4] or 0.
 * Fully inline; INCLUDE_ASM keep. */
uint32_t tk5_fuel_byte9_store_03126(uint16_t *out_half);
/* Device-side NON_MATCHING draft of FUN_01e02040 (Gate A stock_size=94 AUTHORITATIVE) —
 * bit4@0x4B70+365 selects >>8/>>12 walk; helper @0x1E01F10 declare-only. INCLUDE_ASM keep. */
void tk5_fuel_call_02040(uint32_t obj);
/* Device-side NON_MATCHING draft of FUN_01e0214e (Gate A stock_size=78 AUTHORITATIVE) —
 * slot @0x4B70 init + ROM clear; deepened @0x1E02040; helpers @0x1E020D0 / ROM @0x2104DA2 declare-only. */
void tk5_fuel_slot_init_0214e(void);
/* Device-side NON_MATCHING draft of FUN_01e0779a (Gate A stock_size=28 AUTHORITATIVE) —
 * b[0xB10+1]; if <5 → 0 else signed (v-5)/10; ret r0.b0. Fully inline rts; INCLUDE_ASM keep. */
uint32_t tk5_fuel_b10_scaled_div(void);
/* Device-side NON_MATCHING draft of FUN_01e44612 (Gate A stock_size=28 @ 0x1E44612 AUTHORITATIVE) —
 * find largest u8 q in 0..lim such that dividend/(q+1) > thresh; else return lim+? from .lst:
 * r3 counts up while (r0/(r3.b0+1) > r1) and (r3.b0 <= r2); return r3.b0.
 * Zero-call {pc,r4}; arity uint32_t(uint32_t dividend, uint32_t thresh, uint32_t lim).
 * INCLUDE_ASM keep; units.json kind not flipped. */
uint32_t tk5_fuel_u8_quot_loop_4612(uint32_t dividend, uint32_t thresh, uint32_t lim);

#ifdef __cplusplus
}
#endif

#endif
