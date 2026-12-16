/* NON_MATCHING helpers — Gate B: parity/ycbt_hrmonitor.c
 *
 * Cite-only deepening (2026-12-14):
 * - 0x010C auto-HR interval ≠ LIVE TX 0x032F (hrmonitor_fw.h / live_tx).
 * - Flash vehicle = packer-valid CDN UFW (BOOT-PATH.md), not smoke ELF.
 */
#include "hrmonitor_fw.h"

void tk5_hrmon_payload(uint8_t enable, uint8_t minutes, uint8_t out[2])
{
    out[0] = enable ? 1u : 0u;
    out[1] = minutes;
}

uint32_t tk5_hrmon_apply_flags(uint32_t flags38, uint8_t enable)
{
    uint32_t u;

    if (enable)
        u = flags38 | TK5_HRMON_FLAG_BIT;
    else
        u = flags38 & ~TK5_HRMON_FLAG_BIT;
    return (u & 0xffffdfffu) | (((u & 0xffffffu) >> 5) & 1u) << 13;
}

/* ---- Device-side readable draft: FUN_01e111b0 @ 0x1E111B0, Gate A stock_size=40.
 * NON_MATCHING — cite-only deepening from q32s-out/matching/disasm/FUN_01e111b0.lst
 * (source=asm/FUN_01e111b0.s nbytes=40 stock_vma=0x1E111B0; report.json: ours==stock,
 * sha 18438527…b49194, match_pct=100.0). units.json NOT flipped; INCLUDE_ASM keep.
 * No flash/OTA/AE00. Tail-goto target lies outside Gate A → declare-only, no invented bytes.
 *
 * CFG per .lst (offsets are byte offsets into the 40-byte Gate A body):
 *   +0x00 r2 = b[r9+5] (u)        ; minutes byte load from payload
 *   +0x04 h[r10+270] = r2         ; store #1 into state block
 *   +0x08 r0  = [r10+56]          ; flags word load
 *   +0x0c r3  = b[r9+4] (u)       ; enable byte load from payload
 *   +0x10 r1  = r0 & 4294967263   ; mask clearing bit 5 (0xFFFFFFDF; inverse 0x20)
 *   +0x14 r0 |= 32                ; set flag bit 0x20
 *   +0x16 h[r10+284] = r2         ; store #2 (same minutes byte, second offset)
 *   +0x1a if (r3 != 0) goto +0x1e ; enable branch
 *   +0x1c r0  = r1                ; fall-through: keep masked word
 *   +0x1e r1  = r0 << 8
 *   +0x20 r1  = r1 >> 13
 *   +0x22 r0 <= insert(r1, p:13, l:1)
 *   +0x26 goto tail               ; target outside Gate A → declare-only
 */
#define TK5_HRMON_MINUTES_OFF_A 270u /* h[r10+270], .lst +0x04 */
#define TK5_HRMON_MINUTES_OFF_B 284u /* h[r10+284], .lst +0x16 */
#define TK5_HRMON_FLAGS_OFF     56u  /* [r10+56],   .lst +0x08 */

/* Declare-only host-side names — NOT stock symbols; semantics not absorbed
 * this window (same convention as adc_fw.c draft). */
extern void tk5_hrmon_state_store_b(uint32_t off, uint8_t val); /* h[] byte store */
extern uint32_t tk5_hrmon_state_load_w(uint32_t off);           /* word load      */
extern uint32_t tk5_q32s_insert_bit(uint32_t v, uint8_t p, uint8_t l); /* +0x22   */
extern uint32_t tk5_hrmon_tail_goto(uint32_t flags);            /* +0x26, outside Gate A */

uint32_t tk5_hrmon_leaf_apply(uint8_t enable, uint8_t minutes)
{
    uint32_t flags;
    uint32_t cleared;
    uint32_t shifted;

    tk5_hrmon_state_store_b(TK5_HRMON_MINUTES_OFF_A, minutes); /* r2 = b[r9+5]  */
    flags = tk5_hrmon_state_load_w(TK5_HRMON_FLAGS_OFF);       /* r0 = [r10+56] */
    cleared = flags & 4294967263u;                              /* +0x10 mask (clear bit5) */
    flags |= TK5_HRMON_FLAG_BIT;                                /* +0x14 r0 |= 32 */
    tk5_hrmon_state_store_b(TK5_HRMON_MINUTES_OFF_B, minutes); /* h[r10+284]=r2  */
    if (enable == 0u)
        flags = cleared;                                        /* +0x1c r0 = r1  */
    shifted = flags << 8;                                       /* +0x1e          */
    shifted >>= 13;                                             /* +0x20          */
    return tk5_hrmon_tail_goto(tk5_q32s_insert_bit(shifted, 13u, 1u)); /* +0x22/+0x26 */
}
