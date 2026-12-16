/* FUN_01e095d6 delay — NON_MATCHING. Gate B: parity/ycbt_delay.*
 *
 * Cite-only deepening (2026-12-14):
 * - Coarse/fine tick helpers for host Gate B; CUS_ADVT/ADVT 60 s soft-timers
 *   (advt_fw.h) own ADV restart after quiet — not this leaf alone.
 * - Soft-poweroff is POWER_LOW-only (power_events_fw.h); delay ≠ halt path.
 * - LIVE measure soft-timer arm is e7c2→e5ee (live_tx_fw.h) — distinct VAs.
 */
#ifndef TK5_YCBT_DELAY_FW_H
#define TK5_YCBT_DELAY_FW_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define TK5_DELAY_FN_VA         0x01e095d6u
#define TK5_DELAY_TICKS_PER_SEC 1000000u
#define TK5_DELAY_FINE_MAX      999u

uint32_t tk5_delay_deadline(uint32_t ticks, uint32_t param);
uint32_t tk5_delay_coarse_units(uint32_t param);
int tk5_delay_use_os(uint32_t param);
/* Device-side NON_MATCHING draft of FUN_01e095d6. */
void tk5_delay_ms(uint32_t ms);
/* Device-side NON_MATCHING draft of FUN_01e00950 (Gate A 44). */
void tk5_delay_block_post(void);
void tk5_delay_block_arm(uint32_t period);
/* Device-side NON_MATCHING draft of FUN_01e06722 (Gate A 52). INCLUDE_ASM keep. */
void tk5_delay_half_arm_mode(uint32_t mode);
/* Device-side NON_MATCHING draft of FUN_01e06756 (Gate A 52) — sibling @0x2538. */
void tk5_delay_half_arm_mode_2538(uint32_t mode);

/* Device-side NON_MATCHING draft of FUN_01e06ad2 (Gate A stock_size=56 AUTHORITATIVE) —
 * zero-frame probe then dual pack-call. `81 f3` → `@0x1E359B6` / `@0x1E35B92` / `@0x1E35B9C`.
 * INCLUDE_ASM keep. */
void *tk5_delay_call_359b6(uint32_t z0); /* .lst +0x12 → VA 0x1E359B6 (declare-only) */
void tk5_delay_call_35b92(void *frame); /* .lst +0x26 → VA 0x1E35B92 (declare-only) */
void tk5_delay_call_35b9c(void *frame); /* .lst +0x30 → VA 0x1E35B9C (declare-only; ≠35b92) */
void tk5_delay_probe_dual_pack(uint32_t a, uint32_t b);

/* Device-side NON_MATCHING draft of FUN_01e03782 (Gate A stock_size=24 AUTHORITATIVE) —
 * compare h[0x38B0+152] to 0x5A02; return 1 on match else 0. Fully inline. INCLUDE_ASM keep. */
uint32_t tk5_delay_mode_probe_5a02(void);

/* Device-side NON_MATCHING draft of FUN_01e059fe (Gate A stock_size=38 AUTHORITATIVE) —
 * set b[0x38B0+376]=1; if [+380]==0 early out; else call1 then call2([+380]); [+380]=0.
 * Helpers outside Gate A → declare-only local extern (power owns tk5_obj_teardown_if_flag
 * @0x1E00E0A — do NOT #include power_events_fw.h). INCLUDE_ASM keep. */
uint32_t tk5_delay_call_00e0a(void *obj); /* .lst +0x14 bf f3 → VA 0x1E00E0A (declare-only) */
/* Device-side NON_MATCHING draft of FUN_01e059b0 (Gate A stock_size=78 AUTHORITATIVE) —
 * deepen of prior declare-only cited by 059fe. INCLUDE_ASM keep. */
uint32_t tk5_delay_call_059b0(void *obj);
void tk5_delay_flag376_clear_059fe(void);

/* Device-side NON_MATCHING draft of FUN_01e0b0fa (Gate A 26) — MMIO spin @0x1E3100. */
uint32_t tk5_delay_mmio_spin_b0fa(void);

/* Device-side NON_MATCHING draft of FUN_01e31ba0 (Gate A 16) — store cb @0x1E0109C into [0x248C+52]. */
void tk5_delay_slot_cb_31ba0(void);
/* Device-side NON_MATCHING draft of FUN_01e31b46 (Gate A 16) — store cb @0x1E38268 into [0x248C+16]. */
void tk5_delay_slot_cb_31b46(void);
/* Device-side NON_MATCHING draft of FUN_01e42710 (Gate A 16) — store cb @0x1E440FE into [0x16E0]. */
void tk5_delay_slot_store_42710(void);
/* Device-side NON_MATCHING draft of FUN_01e2cd1e (Gate A 16) — store cb @0x1E0109C into [0x21FC]. */
void tk5_delay_slot_store_cd1e(void);

/* Device-side NON_MATCHING draft of FUN_01e427f0 (Gate A 88) — in-place 16B obj byte permute;
 * zero-call; b[6]/b[9] untouched; returns obj (live r0). INCLUDE_ASM keep. */
void *tk5_delay_obj_nibble_shuffle_27f0(void *obj);

#ifdef __cplusplus
}
#endif

#endif
