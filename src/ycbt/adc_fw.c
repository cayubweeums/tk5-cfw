/* NON_MATCHING — ADC helpers.
 *
 * Cite-only deepening (2026-12-14):
 * - VBAT raw→fuel path (adc_fw.h / fuel_fw); case-prompt if batt too low for OTA.
 * - Flash vehicle = packer-valid CDN UFW (BOOT-PATH.md), not smoke ELF.
 */
#include "adc_fw.h"

/* ---- Device-side readable draft: FUN_01e0049e @ 0x1E0049E, Gate A stock_size=42.
 * NON_MATCHING — cite-only deepening from q32s-out/matching/disasm/FUN_01e0049e.lst.
 * units.json NOT flipped; INCLUDE_ASM keep. No flash/OTA/AE00.
 *
 * CFG per .lst:
 *   if (r0 == 0x3000C) return h[0x38B0 + 44] (u16 cached sample);
 *   else: two relative calls (declare-only stubs) then tail-call ratio helper.
 */
#define TK5_ADC_CACHE_MAGIC   0x3000Cu /* .lst literal r1 = 196621 */
#define TK5_STATE_BLOCK_BASE  0x38B0u  /* .lst literal r0 = 14512 */
#define TK5_ADC_CACHED_OFF    44       /* h[base + 44], u16 load */

/* Declare-only stubs for the two relative calls (annot targets not resolved
 * this window; names are host-side placeholders, NOT stock symbols). */
extern uint32_t tk5_adc_rel_call_a(uint32_t arg); /* .lst call at +0x1a, r0=0xD */
extern uint32_t tk5_adc_rel_call_b(uint32_t arg); /* .lst call at +0x20, r0=r4  */
extern uint32_t tk5_adc_ratio_tail(uint32_t a, uint32_t b); /* tail-goto helper  */
extern uint16_t tk5_fw_state_h_u16(uint32_t base_plus_off); /* h[] u16 read   */

uint32_t tk5_adc_read_sample(uint32_t sample)
{
    if (sample == TK5_ADC_CACHE_MAGIC) {
        /* cached-sample path: single halfword load from state block */
        return (uint32_t)tk5_fw_state_h_u16(TK5_STATE_BLOCK_BASE + TK5_ADC_CACHED_OFF);
    }
    /* miss path: two relative calls, arg pair shuffled into (r0,r1), tail-call */
    uint32_t a = tk5_adc_rel_call_a(0xDu);       /* r0 = 13; r5 = ret   */
    uint32_t b = tk5_adc_rel_call_b(sample);     /* r1 = ret of second  */
    return tk5_adc_ratio_tail(a, b);             /* tail-goto helper    */
}

uint16_t tk5_adc_vbat_from_raw(uint32_t raw_ratio)
{
    return (uint16_t)(((raw_ratio << 2) / 10u) & 0xffffu);
}

uint32_t tk5_adc_ratio(uint32_t sample, uint32_t ref, int cal_nibble, int cal_neg)
{
    int cal = cal_nibble * 3;
    uint32_t term;

    if (cal_neg)
        cal = -cal;
    term = (uint32_t)(cal + 0x321) * sample;
    if (ref == 0)
        return 0;
    return term / ref;
}

/* Device-side draft of FUN_01e00438 (Gate A 42) — mean of 16 halfwords @ r0+2.
 * .lst: sum nonzero h[i]; count++; if sum==0 return 1 else return (sum/count).l.
 * INCLUDE_ASM keep. */
uint32_t tk5_adc_mean16(const uint16_t *samples)
{
    uint32_t sum = 0;
    uint32_t n = 0;
    uint32_t i;

    for (i = 0; i < 16u; i++) {              /* .lst r3 0..32 step 2 */
        uint16_t v = samples[i];             /* .lst h[r1+r3] */
        if (v != 0u) {
            sum += v;
            n += 1u;
        }
    }
    if (sum == 0u)
        return 1u;                           /* .lst +0x24 */
    return (sum / n) & 0xffffu;              /* .lst +0x1e / +0x26 */
}

/* Cal halfword load for FUN_01e002da — declare-only (RAM @0x800+30). */
uint16_t tk5_adc_cal_h_at_0x81e(void);

/* Device-side draft of FUN_01e002da (Gate A 42) — cal-scaled ratio.
 * .lst: h[0x800+30] >>4 → nibble; *3; bit4→negate; +0x321; sample*term / ref.
 * INCLUDE_ASM keep. */
uint32_t tk5_adc_ratio_leaf(uint32_t ref, uint32_t sample)
{
    uint16_t cal_h = tk5_adc_cal_h_at_0x81e(); /* .lst h[0x800+30] */
    uint32_t nib = (uint32_t)(cal_h >> 4) & 15u;
    int32_t term3 = (int32_t)(nib * 3u);
    int32_t signed_term;

    if (((cal_h >> 4) & 16u) != 0u)         /* .lst (r4 & 16) */
        signed_term = -term3;
    else
        signed_term = term3;
    signed_term += 0x321;                   /* .lst +801 */
    if (ref == 0u)
        return 0u;
    return ((uint32_t)signed_term * sample) / ref;
}

/* Device-side draft of FUN_01e00462 (Gate A stock_size=60 AUTHORITATIVE) — opcode/
 * table-base scan. Fully inline zero-call; closed rts. INCLUDE_ASM keep.
 * .lst: q32s-out/matching/disasm/FUN_01e00462.lst (nbytes=60).
 * CFG: base lit 0x3E30; code==13 → return base+34; code==0x5000C → return base;
 * else walk 10×16B entries at 0x4644, compare [entry-4] to code; hit → h[entry] (u);
 * miss → 1. Absolute lits via host-safe (uintptr_t) casts — not pointer chase from lit. */
uint32_t tk5_adc_opcode_table_scan_00462(uint32_t code)
{
    uint32_t base = 0x3E30u;                          /* .lst +0x0: r1 = 15920 */
    uintptr_t entry;
    uint32_t i;

    if (code == 13u)                                  /* .lst +0x6: if (r0==13) → +0x32 */
        return base + 34u;                            /* .lst +0x32..+0x34: r1+=34; r0=r1 */
    if (code == 0x5000Cu)                             /* .lst +0xa..+0x10: if (r0==0x5000C) → +0x34 */
        return base;                                  /* .lst +0x34: r0=r1 */

    entry = (uintptr_t)0x4644u;                       /* .lst +0x14: r1 = 17988 */
    for (i = 0u; i < 10u; i++) {                      /* .lst +0x1a r2=0; +0x2a ifs(r2<=9) */
        uint32_t key = *(volatile uint32_t *)(uintptr_t)(entry - 4u); /* .lst +0x1e: [r1-4] */
        if (key == code) {                            /* .lst +0x22: if (r3==r0) → +0x38 */
            return (uint32_t)*(volatile uint16_t *)(uintptr_t)entry; /* .lst +0x38: h[r1] (u) */
        }
        entry += 16u;                                 /* .lst +0x26: r1+=16 */
    }
    return 1u;                                        /* .lst +0x2e..+0x30: r0=1; rts */
}
