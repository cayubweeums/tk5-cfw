/* YCBT setTime 0x0100 — stock FUN_01e10bc2 (NON_MATCHING readable).
 * MATCHING: asm/FUN_01e10bc2.s size=62.
 * Host pack/parse: parity/ycbt_settime.c
 * Source: q32s-out/wave56-force.txt
 *
 * Cite-only deepening (2026-12-14):
 * - Day-jump gate TK5_SETTIME_DAY_JUMP_SECS (3600): |Δt| > gate → FUN_01e09220
 *   clears day-steps bank (SPORT/ALL daily totals). Not a soft-poweroff.
 * - setTimeZone 0x0144 is NOT this leaf — residual FUN_01e10e26 → 0xFC
 *   (spo2monitor_fw.h). Do not invent TZ period RAM on 1.20/1.21.
 * - RX demux hi=1 lo=0 → this VA (rx_dispatch); Gate B host tests OK.
 */
#ifndef TK5_YCBT_SETTIME_FW_H
#define TK5_YCBT_SETTIME_FW_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define TK5_SETTIME_FTYPE 0x0100u
#define TK5_SETTIME_DAY_JUMP_SECS 0xe10u /* 3600 — clear day bank if Δt > this */

/* Stock handler (frame via unaff regs). ACK 1B via FUN_01e0f07c. */
uint32_t FUN_01e10bc2(void);

void FUN_01e09220(void); /* clear day steps bank on day jump / date change */
/* Device-side NON_MATCHING draft of FUN_01e03cf6 (Gate A 78B @0x1E03CF6) —
 * RTC/buf pack → civil_to_epoch. Helpers 0x1E03C00 / ROM 0x21031EE declare-only
 * (≠0x2106EE4 rom_copy12); civil 0x1E03C56 = tk5_civil_to_epoch. INCLUDE_ASM keep. */
uint32_t tk5_settime_read_rom(void);
/* Device-side NON_MATCHING draft of FUN_01e04076 (24B). */
uint32_t tk5_settime_prior(void);
/* Device-side NON_MATCHING draft of FUN_01e09220 (14B Gate A prologue). */
void tk5_settime_day_bank_clear(void);
/* Device-side NON_MATCHING readable draft of FUN_01e03c56 (Gate A 160B,
 * calendar civil→epoch; INCLUDE_ASM keep, units.json not flipped). */
uint32_t tk5_civil_to_epoch(const uint8_t *dt);

/* Host-readable: true when |Δt| seconds exceeds stock day-jump gate. */
int tk5_settime_day_jump(uint32_t abs_delta_secs);
/* Device-side NON_MATCHING draft of FUN_01e0b20c (Gate A 46) — clear @0x32E8 cluster.
 * Helpers outside Gate A declare-only; INCLUDE_ASM keep. */
void tk5_settime_half_flag_quiesce(void);

/* Device-side NON_MATCHING readable draft of FUN_01e32544 (Gate A 46B @0x1E32544) —
 * walk list-head slot @0xA78; on h[node+28]==half_key set bit 0x1000000 in [node+24].
 * Tail exits the Gate A window; ROM helper @0x2005860 declare-only.
 * INCLUDE_ASM keep; units.json not flipped. */
void tk5_settime_list_flag_by_half(uint32_t half_key);

/* Device-side NON_MATCHING readable draft of FUN_01e3291e (Gate A 42B @0x1E3291E) —
 * sibling list-store leaf: walk list-head slot @0xA78; on h[node+28]==key store val
 * at [node+12]; advance every iteration (no break). ROM lock/unlock helpers
 * (0x2005860 / 0x2005862) declare-only per size rule. INCLUDE_ASM keep; units.json not flipped. */
void tk5_settime_list_store_by_half(uint32_t key, uint32_t val);

/* Device-side NON_MATCHING readable draft of FUN_01e09d0c (Gate A 48B @0x1E09D0C) —
 * slot-store12 leaf: gate-check, bump arena counter @0x3CB0+48, copy 12 bytes from src
 * into table base @0x4890 + idx*12 + 224. Helpers: gate 0x1E09CF6 / ROM 0x2106EE4
 * declare-only; bump 0x1E09C84 deepened as tk5_settime_slot_bump. INCLUDE_ASM keep. */
void tk5_settime_slot_store12(void *src);
/* Device-side NON_MATCHING draft of FUN_01e09c84 (Gate A stock_size=12 AUTHORITATIVE) —
 * counter bump: return (cur<20)?cur+1:0. Fully inline. INCLUDE_ASM keep. */
uint32_t tk5_settime_slot_bump(uint32_t cur);
/* Device-side NON_MATCHING draft of FUN_01e32b60 (Gate A stock_size=48 AUTHORITATIVE) —
 * ROM lock @0x2005860, mid @0x2106DB0, unlock @0x2005864; forward 4 regs + 2 stack args.
 * Helpers declare-only. INCLUDE_ASM keep; do not flip units.json. */
void tk5_settime_rom_unlock_5864(void); /* .lst call → VA 0x2005864 */
uint32_t tk5_settime_rom_mid_db0(uint32_t a, uint32_t b, uint32_t c, uint32_t d,
                                 uint32_t e, uint32_t f); /* .lst → VA 0x2106DB0 ROM */
uint32_t tk5_settime_rom_locked_call(uint32_t a, uint32_t b, uint32_t c, uint32_t d,
                                     uint32_t e, uint32_t f);
/* Device-side NON_MATCHING draft of FUN_01e32314 (Gate A stock_size=50 AUTHORITATIVE) —
 * sorted intrusive list insert by ([node+24] & 0xffffff). Fully inline.
 * INCLUDE_ASM keep; do not flip units.json. */
void tk5_settime_list_insert_key24(void *node, void *sentinel);

/* Device-side NON_MATCHING draft of FUN_01e008fc (Gate A stock_size=84 AUTHORITATIVE
 * @ VA 0x1E008FC). Fully inline: if b[0x38B0+496]==0 early out; else mul [0x38B0+484]*0x2EE0,
 * divide-loop over table @0x1E38CA8 (16 entries), clamp vs 0x7EFD, pack @0x1E0500.
 * INCLUDE_ASM keep; units.json not flipped. */
void tk5_settime_mode_pack_008fc(void);

/* Device-side NON_MATCHING draft of FUN_01e09c90 (Gate A stock_size=26 AUTHORITATIVE
 * @ VA 0x1E09C90). Ring gate: bump [0x3CB0+52] via REUSE tk5_settime_slot_bump @0x1E09C84,
 * compare to cap [0x3CB0+48]; return 1 if equal else 0. INCLUDE_ASM keep. */
uint32_t tk5_settime_slot_ring_gate(void); /* .lst → VA 0x1E09C90 */
/* Device-side NON_MATCHING draft of FUN_01e09caa (Gate A stock_size=56 AUTHORITATIVE
 * @ VA 0x1E09CAA). Ring sibling of slot_store12: gate REUSE tk5_settime_slot_ring_gate
 * @0x1E09C90; bump REUSE tk5_settime_slot_bump @0x1E09C84; ROM copy @0x2106EE4 REUSE;
 * counter [0x3CB0+52]. Watermark tail overlaps FUN_01e09ce0 — unmodeled. INCLUDE_ASM keep. */
uint32_t tk5_settime_slot_store12_ring(void *src);

/* Device-side NON_MATCHING draft of FUN_01e0a340 (Gate A stock_size=24 AUTHORITATIVE
 * @ VA 0x1E0A340). Fully inline: if (idx>7) return 7; else store val at
 * [0x3CB0+(idx<<2)+288]; return 0. Live-ins r1=val r2=idx. INCLUDE_ASM keep. */
uint32_t tk5_settime_slot_store_a340(uint32_t val, uint32_t idx);

/* Device-side NON_MATCHING draft of FUN_01e0a33e (Gate A stock_size=26 AUTHORITATIVE
 * @ VA 0x1E0A33E). Sibling of a340 (≠merge): fully inline; if (idx>7) return 7; else
 * store val at [0x3CB0+(idx<<2)+288]; return 0. Live-ins r0=idx r1=val. INCLUDE_ASM keep. */
uint32_t tk5_settime_slot_store_a33e(uint32_t idx, uint32_t val);

/* Device-side NON_MATCHING draft of FUN_01e09204 (Gate A stock_size=28 AUTHORITATIVE
 * @ VA 0x1E09204). Fully inline: copy [0x253C+552] into 20 word slots starting at
 * [0x253C+560] (i=0..76 step 4). void(void). INCLUDE_ASM keep. */
void tk5_settime_half_fill_9204(void);

/* Device-side NON_MATCHING draft of FUN_01e2c8dc (Gate A stock_size=32 AUTHORITATIVE
 * @ VA 0x1E2C8DC). Fully inline: r2=max(v,23); if v>517 store/return 517 else store/return r2
 * at half[0x10CC]. Zero-call rts. INCLUDE_ASM keep. */
uint32_t tk5_settime_half_clamp_store_c8dc(uint32_t v);

#ifdef __cplusplus
}
#endif

#endif
