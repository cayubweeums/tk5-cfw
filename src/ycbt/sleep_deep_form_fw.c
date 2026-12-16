/* NON_MATCHING — readable C draft of FUN_01e0515c (sleep DEEP form writer).
 *
 * Gate B note: documentation-grade ONLY. The stock-identical owner remains
 * asm/FUN_01e0515c.s (kind=asm, note=INCLUDE_ASM, units.json stock_size=222).
 * Do NOT flip units.json kind until matching_report proves byte identity.
 * tk5_-prefixed symbols so this draft cannot collide with the MATCHING FUN.
 *
 * Size rule: Gate A **222** authoritative; wave51-force size=332 is CFG hint only —
 * no bytes invented past Gate A leaf. Poison 0x1e22a78–0x1e23b2e untouched.
 * CFG: q32s-out/matching/disasm/FUN_01e0515c.lst; prep: frame-phase1-fun01e0515c-prep.
 * Sister of LIGHT 05068 / REM 052ea — tag 0xF1 (DEEP).
 */
#include <stdint.h>

#define TK5_STAGE_DEEP_TAG  0xF1u /* on-disk DEEP form tag (SLEEP-EVT-HANDLERS) */
#define TK5_MERGE_WINDOW    4u    /* .lst off 0x8e-0x92: if (r1 > 3) append else merge */
#define TK5_SEC_PER_HOUR    3600u /* .lst off 0xb0 */
#define TK5_MIN_SECONDS     60u   /* .lst off 0xb8 */

/* Opaque stock helpers (declare-only). */
extern void     tk5_form_window_read(uint32_t va, uint8_t *out4); /* .lst 0xc / 0x14 */
extern void     tk5_fmt_log(uint32_t lit, uint8_t a, uint8_t b, uint8_t c); /* .lst 0x3c / 0xcc */
extern uint32_t tk5_pack_u24(uint8_t b0, uint8_t b1, uint8_t b2); /* .lst 0x7a */
extern uint32_t tk5_load_u32(const uint8_t *p);                   /* .lst 0x84 */
extern void     tk5_store_u24(uint32_t v, uint8_t *p);            /* .lst 0xac */
extern uint32_t tk5_deep_record_write(uint8_t tag, uint32_t va, uint16_t dure); /* .lst 0xd8 */

typedef struct {
    uint8_t  pad[0x228];
    uint32_t seg_bank_off; /* +0x314 guard .lst 0x0 */
    uint32_t total_dur;    /* +0x320 region — .lst writes [r9+800]=0x320 */
} tk5_sleep_session_cite_deep;

/* Readable skeleton: DEEP tag 0xF1 gate + merge-if-gap≤4 + h:m:s log + record write. */
uint32_t tk5_sleep_deep_form(tk5_sleep_session_cite_deep *sess,
                             uint32_t start_va, uint32_t end_va)
{
    uint8_t win_a[4], win_b[4];

    if (sess->seg_bank_off == 0u) /* .lst 0x0-0x4 */
        return 0u;

    tk5_form_window_read(start_va, win_a); /* .lst 0x8-0xe */
    tk5_form_window_read(end_va, win_b);   /* .lst 0x10-0x16 */

    /* "Deep sleep time…" path — literal @0x1E366E0 (.lst 0x34) */
    tk5_fmt_log(0x1e366e0u, win_a[0], win_a[1], win_a[2]);

    uint32_t delta = end_va - start_va; /* .lst 0x54 r10 */

    /* Last-seg tag must be 0xF1 (.lst 0x66) else append path (branch artifact past leaf). */
    /* Merge window: packed prior duration vs start — .lst 0x8a-0x92 (r1>3 → append). */
    uint32_t packed = tk5_pack_u24(0u, 0u, 0u);
    uint32_t prior  = tk5_load_u32((const uint8_t *)0u); /* placeholder cursor — see .lst */
    (void)prior;
    if (delta > TK5_MERGE_WINDOW) {
        return tk5_deep_record_write(TK5_STAGE_DEEP_TAG, start_va, (uint16_t)delta);
    }

    sess->total_dur += delta + packed; /* .lst 0x96-0xa2 accumulate */
    tk5_store_u24(delta + packed, (uint8_t *)0u);

    uint32_t hours   = (delta + packed) / TK5_SEC_PER_HOUR;
    uint32_t minutes = ((delta + packed) % TK5_SEC_PER_HOUR) / TK5_MIN_SECONDS;
    uint32_t seconds = (delta + packed) % TK5_MIN_SECONDS;
    tk5_fmt_log(0x1e36710u, (uint8_t)hours, (uint8_t)minutes, (uint8_t)seconds); /* .lst 0xc6 */

    return tk5_deep_record_write(TK5_STAGE_DEEP_TAG, start_va,
                                 (uint16_t)(delta & 0xffffu)); /* .lst 0xd0-0xd8 */
}
