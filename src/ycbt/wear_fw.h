/* IMU / wear — NON_MATCHING documentation (maps).
 * FUN_01e09fb2: axis filters → xn/yn/zn; wear flag obj+0x441 cleared when any
 * axis <5 or >0x50. Host: parity/ycbt_wear.c
 * Sleep FSM wear-abandon: SLEEP-WEAR-GATE.md (+0xed on sleep obj).
 * MATCHING body stays in asm/ when present.
 *
 * Cite-only deepening (2026-12-14):
 * - Sleep wear-abandon CONFIRMED in wear_fw (Local soft); +0xed==1 → not asleep.
 * - Charge/wear query FUN_01e03e6c → ROM cbs @0x4b4c/@0x4b50 — declare-only
 *   (sensors_power / led_fw cross-cite; no invented ROM installer).
 * - IMU wear gates sleep FSM, NOT ADV restart — ADV quiet = CUS_ADVT/ADVT
 *   (advt_fw.h); no shake-to-wake. Case = charge/RF, not wear recovery.
 * - Do not reopen measure +0x104 / 0x4504 as measure (LED desc copy only).
 */
#ifndef TK5_YCBT_WEAR_FW_H
#define TK5_YCBT_WEAR_FW_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void FUN_01e09fb2(void); /* IMU sample / wear update */
void FUN_01e05566(void); /* sleep_wear_state (evt 10) */
/* Charge/wear query — 34 B MATCHING. Calls ROM cbs @0x4b4c then @0x4b50.
 * PWM start treats return==5 as wear-fail (wave3). Bodies are ROM — declare-only. */
uint32_t FUN_01e03e6c(void);

#define TK5_RAM_CHARGE_CB0 0x4b4cu
#define TK5_RAM_CHARGE_CB1 0x4b50u
#define TK5_CHARGE_WEAR_FAIL 5u /* seen vs PWM / bphr_user_meas_open */

#define TK5_WEAR_AXIS_LO 5u
#define TK5_WEAR_AXIS_HI 0x50u
#define TK5_WEAR_FLAG_OFF 0x441u /* IMU obj: axes in band */
#define TK5_WEAR_STICKY_OFF 0x442u
#define TK5_WEAR_QUALITY_OFF 0x443u
#define TK5_WEAR_COUNTER_OFF 0x444u

/* Sleep object (via *(0x3ab0+0xec)) — see src/stubs/NAMED-RAM.md + SLEEP-WEAR-GATE.md */
#define TK5_SLEEP_STAGE_OFF 0xebu
#define TK5_SLEEP_WEAR_ABANDON_OFF 0xedu
#define TK5_SLEEP_WEAR_COMPANION_OFF 0xeau
#define TK5_SLEEP_SESSION_OFF 0x100u

int tk5_wear_axis_ok(uint8_t axis);
int tk5_sleep_wear_abandoned(uint8_t abandon_flag); /* abandon_flag==1 → not asleep */
/* Device-side NON_MATCHING draft of FUN_01e03e6c (Gate A 34).
 * Calls ROM cb @TK5_RAM_CHARGE_CB0 then @TK5_RAM_CHARGE_CB1 (declare-only slots);
 * PWM/wear-fail treats return==5 (TK5_CHARGE_WEAR_FAIL). */
uint32_t tk5_charge_wear_query(void);
/* Device-side NON_MATCHING draft of FUN_01e09fb2 (Gate A 48). */
void tk5_wear_leaf_probe(void);
/* Device-side NON_MATCHING draft of FUN_01e03148 (Gate A 34, fully inline).
 * Sibling of FUN_01e03126 (byte@+9 / word@+4); this leaf: byte@+8 / word@+0.
 * r0=out half ptr; ret=[obj+0] or 0. obj from absolute [0x3EA0+44]. */
uint32_t tk5_wear_byte8_store_03148(uint16_t *out);
/* Device-side NON_MATCHING draft of FUN_01e0316a (Gate A 70).
 * Slot half @0x24D6; mode 0/1/2 packs b[+2/+3]/[+4/+5]/[+6/+7] LE halfword;
 * else 0xFFFF. Optional init → tk5_wear_slot_init_02fe8 (VA 0x1E02FE8). */
uint16_t tk5_wear_slot_pack_0316a(uint32_t mode);
/* Device-side NON_MATCHING draft of FUN_01e02fe8 (Gate A 178).
 * Deepen of prior declare-only. r0=src_va r1=dst r2=len r3=base; returns status
 * 3/5/4/0. Helpers mid/ROM declare-only (next-insn hex tags). */
uint32_t tk5_wear_slot_init_02fe8(uint32_t src_va, uint16_t *dst,
                                  uint32_t len, uint16_t *base);
/* Device-side NON_MATCHING draft of FUN_01e15e8c (Gate A 24, fully inline rts).
 * obj=[0x3AB0+300]; ret 1 iff obj!=0 && b[obj+228]!=0; else 0. Absolute lit. */
uint32_t tk5_wear_obj_byte228_probe(void);
/* Device-side NON_MATCHING draft of FUN_01e21bbc (Gate A 22, fully inline rts).
 * Same obj root [0x3AB0+300] as byte228_probe; ret word@[obj+184] or 0. */
uint32_t tk5_wear_obj_word184_load(void);
/* Device-side NON_MATCHING draft of FUN_01e24bf8 (Gate A 16, fully inline rts).
 * Clears word@[obj+4]/[obj+8]; if v<=1 then v=0; word@[obj+0]=v. */
void tk5_wear_obj_fields_init_24bf8(void *obj, uint32_t v);
/* Device-side NON_MATCHING draft of FUN_01e240d0 (Gate A 64, zero-call {pc,r4}).
 * Signed idx clamp/%25 (+10, -11, -25) then word at table[adjusted]. */
uint32_t tk5_wear_table_index_40d0(void *table, int32_t idx_in);

#ifdef __cplusplus
}
#endif

#endif
