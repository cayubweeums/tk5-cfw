/* NON_MATCHING — readable C draft of FUN_01e05068 (sleep LIGHT form writer, evt_id=1).
 *
 * Gate B note: documentation-grade ONLY. The stock-identical owner remains
 * asm/FUN_01e05068.s (kind=asm, note=INCLUDE_ASM, report.json matched_bytes=244/244,
 * identical=true, sha 13da7d3c...0a2d2). Do NOT flip units.json kind until matching_report
 * proves byte identity. tk5_-prefixed symbols so this draft can never collide with the
 * MATCHING FUN symbol at link time.
 *
 * Size rule: Gate A 244 B is authoritative; wave51-force.txt size=354 is CFG hint only —
 * no bytes are invented past 0xF4. Poison window 0x1e22a78-0x1e23b2e untouched.
 * Full ABI/CFG notes: q32s-out/phase1-fun01e05068-promote-20261214.md.
 */
#include <stdint.h>

#define TK5_STAGE_LIGHT_TAG 0xF2u /* on-disk LIGHT form tag (SLEEP-EVT-HANDLERS.md) */
#define TK5_MERGE_WINDOW    4u    /* .lst off 0xa8: if (start - rec > 4) overwrite, else merge */
#define TK5_SEC_PER_HOUR    3600u /* .lst off 0xc6 */
#define TK5_MIN_SECONDS     60u   /* .lst off 0xce */

/* Opaque stock helpers referenced by the asm unit (declare-only, no invented bodies). */
extern void     tk5_form_window_read(uint32_t va, uint8_t *out4); /* FUN_01e03d44 pair, .lst 0xc/0x14 */
extern uint32_t tk5_fmt_log_a(uint32_t lit, uint8_t a, uint8_t b, uint8_t c); /* .lst 0x44 */
extern void     tk5_fmt_log_b(uint32_t lit, uint8_t a, uint8_t b, uint8_t c); /* .lst 0x56 / 0xe2 h:m:s */
extern uint32_t tk5_pack_u24(uint8_t b0, uint8_t b1, uint8_t b2);              /* FUN_01e04396, .lst 0x94 */
extern uint32_t tk5_load_u32(const uint8_t *p);                                /* FUN_01e0437e, .lst 0x9e */
extern void     tk5_store_u24(uint32_t v, uint8_t *p);                         /* FUN_01e043a6, .lst 0xc2 */
extern uint32_t tk5_light_record_write(uint8_t tag, uint32_t va, uint16_t dure);/* func_0x01e043c2, .lst 0xee */

/* Session-object fields are cited from wave51-force.txt layout (+0x228/+0x314/+0x318/
 * +0x31c/+0x324); the real base pointers arrive via unaff r9/r4 and are passed in here. */
typedef struct {
    uint8_t  pad[0x228];        /* +0x228 source of session copy */
    uint32_t seg_bank_off;      /* +0x314 segment-bank pointer (guard at .lst 0x0) */
    uint32_t f22c_shadow;       /* +0x32C written from +0x228, .lst 0x68 */
    uint32_t total_dur;         /* +0x324 accumulated duration */
    uint32_t rec_count;         /* +0x31c record count / cursor */
} tk5_sleep_session_cite;

/* Readable skeleton of the LIGHT form writer. Semantics per .lst offsets and wave51 hint;
 * deliberately minimal — do not invent accumulator names or tail bytes. */
uint32_t tk5_sleep_light_form(tk5_sleep_session_cite *sess, uint32_t start_va,
                              uint32_t end_va, uint8_t lit_a, uint8_t lit_b)
{
    uint8_t win[4];

    if (sess->seg_bank_off == 0u)            /* .lst 0x0-0x4: guard [r9+0x314]==0 -> tail */
        return 0u;

    tk5_form_window_read(start_va, win);     /* .lst 0x8-0xe  (sp+92 buffer) */
    tk5_form_window_read(end_va, win + 4);   /* .lst 0x10-0x16 (sp+84 buffer) */

    tk5_fmt_log_a(0x1e3667eu, lit_a, lit_b, 0u); /* .lst 0x44 — "Light sleep time..." print path */
    tk5_fmt_log_b(0x1e3667eu, lit_a, lit_b, 0u); /* .lst 0x56 second dispatch w/ same literal */

    sess->f22c_shadow = *(const uint32_t *)((const uint8_t *)sess + 0x228); /* .lst 0x68 */
    uint32_t delta = end_va - start_va;                                   /* .lst 0x6e r10 */

    /* Merge-or-overwrite decision (.lst 0x72-0xa8, wave51 hint): last on-disk record must
     * carry tag 0xF2 and its stored u32 + packed u24 must lie within TK5_MERGE_WINDOW of
     * start_va; otherwise fall through to overwrite. Record-slot byte layout is cited from
     * the .lst loads (off 0x86-0x9c), not invented here. */
    uint32_t rec_stored = tk5_load_u32((const uint8_t *)0u); /* placeholder cursor — see note */
    uint32_t packed = tk5_pack_u24(0u, 0u, 0u);              /* .lst 0x94 helper call shape */
    if (delta > TK5_MERGE_WINDOW || rec_stored + packed != start_va) {
        tk5_light_record_write(TK5_STAGE_LIGHT_TAG, start_va, (uint16_t)delta); /* .lst 0xee tail */
        return delta;
    }
    sess->total_dur += delta + packed;                       /* .lst 0xb4-0xbc accumulate +0x324 */
    tk5_store_u24(delta + packed, (uint8_t *)0u);            /* .lst 0xc2 store-back shape */

    uint32_t hours   = delta / TK5_SEC_PER_HOUR;             /* .lst 0xc6-0xca */
    uint32_t minutes = (delta % TK5_SEC_PER_HOUR) / TK5_MIN_SECONDS; /* .lst 0xd0/0xd8 */
    uint32_t seconds = delta % TK5_MIN_SECONDS;              /* .lst 0xd4 */
    tk5_fmt_log_b(0x1e366b0u, (uint8_t)hours, (uint8_t)minutes, (uint8_t)seconds); /* .lst 0xe2 */

    return tk5_light_record_write(TK5_STAGE_LIGHT_TAG, start_va, (uint16_t)(delta & 0xffffu));
}
