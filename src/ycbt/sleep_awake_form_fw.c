/* NON_MATCHING — readable C draft of FUN_01e053de (sleep AWAKE form writer, evt_id=6).
 *
 * Gate B note: documentation-grade ONLY. The stock-identical owner remains
 * asm/FUN_01e053de.s (kind=asm, note=INCLUDE_ASM, report.json matched_bytes=334/334,
 * identical=true, sha 5af60cfb...ca5). Do NOT flip units.json kind until matching_report
 * proves byte identity. tk5_-prefixed symbols so this draft can never collide with the
 * MATCHING FUN symbol at link time.
 *
 * Size rule: Gate A 334 B is authoritative (units.json, report.json and wave51-force.txt
 * all agree at 334 — no conflict for this leaf). No bytes are invented past 0x14E.
 * Poison window 0x1e22a78-0x1e23b2e untouched. Full ABI/CFG notes:
 * q32s-out/phase1-fun01e053de-promote-20261214.md.
 */
#include <stdint.h>

#define TK5_STAGE_AWAKE_TAG 0xF4u /* on-disk AWAKE tag: .lst 0x7e compare (!=244), 0xe0 dispatch (r0=244); wave51 l.415/425 */
#define TK5_MERGE_WINDOW      4u  /* .lst 0xa6: if (start - rec_end > 4) overwrite, else merge; wave51 l.421 */
#define TK5_SEC_PER_HOUR   3600u  /* .lst 0xba */
#define TK5_MIN_SECONDS     60u   /* .lst 0xc2 */

/* Opaque stock helpers referenced by the asm unit (declare-only, no invented bodies). */
extern void     tk5_form_window_read(uint32_t va, uint8_t *out); /* FUN_01e03d44 pair, .lst 0xc/0x14; block B pair 0xec/0xf4 */
extern void     tk5_fmt_log_a(uint32_t lit, uint8_t a, uint8_t b, uint8_t c); /* FUN_01e041a0-style, .lst 0x44; block B twin 0x11c (lit 0x1E36878) */
extern void     tk5_fmt_log_b(uint32_t lit, uint8_t a, uint8_t b, uint8_t c); /* FUN_01e03886-style, .lst 0x56 and 0xd6 (h:m:s formatter) */
extern uint32_t tk5_pack_u24(uint8_t b0, uint8_t b1, uint8_t b2);              /* FUN_01e04396 pack helper, .lst 0x92 */
extern uint32_t tk5_load_u32(const uint8_t *p);                                /* FUN_01e0437e load u32, .lst 0x9c */
extern void     tk5_store_u24(uint32_t v, uint8_t *p);                         /* FUN_01e043a6 store u24 LE, .lst 0xb6 */
extern uint32_t tk5_awake_record_write(uint8_t tag, uint32_t va, uint16_t dure); /* func_0x01e043c2, .lst 0xe2 */

/* Session-object fields cited from wave51-force.txt layout (+0x228/+0x314/+0x31c/+0x32c);
 * the real base pointers arrive via unaff r9/r4 and are passed in here. NOTE: unlike the REM
 * sibling, no +0x328 session-total accumulator is touched by any byte-cited offset in this frame. */
typedef struct {
    uint8_t  pad[0x228];        /* +0x228 source of session copy (.lst 0x5a / 0x120) */
    uint32_t seg_bank_off;      /* +0x314 bank-ptr field (guard at .lst 0x0; [r7+0] at 0x6c) */
    uint32_t rec_count;         /* +0x31C record count / cursor (.lst 0x6a / 0x12e) */
    uint32_t f32c_shadow;       /* +0x32C written from +0x228 (.lst 0x68 / 0x12c) */
} tk5_sleep_session_cite;

/* Readable skeleton of the AWAKE form writer. Semantics per .lst offsets and wave51 hint;
 * deliberately minimal — do not invent accumulator names, append-path code, or tail bytes. */
uint32_t tk5_sleep_awake_form(tk5_sleep_session_cite *sess, uint32_t start_va,
                              uint32_t end_va, uint8_t lit_a, uint8_t lit_b)
{
    uint8_t win_start[8];       /* .lst 0xa: out-buffer sp+44 */
    uint8_t win_end[8];         /* .lst 0x12: out-buffer sp+36 */

    if (sess->seg_bank_off == 0u)            /* .lst 0x0-0x4: guard [r9+0x314]==0 -> tail */
        return 0u;

    tk5_form_window_read(start_va, win_start); /* .lst 0x8-0xe  */
    tk5_form_window_read(end_va, win_end);     /* .lst 0x10-0x16 */

    /* Six single-byte loads (.lst 0x18-0x2c: sp+50/49/48 and sp+40/41/42) feed the print
     * args r10/r11/r12; modeled lossily as (lit_a, lit_b, 0) exactly like the REM sibling draft. */
    tk5_fmt_log_a(0x1e3679eu, lit_a, lit_b, 0u); /* .lst 0x44 — AWAKE log print path */
    tk5_fmt_log_b(0x1e3679eu, lit_a, lit_b, 0u); /* .lst 0x56 second dispatch w/ same literal */

    sess->f32c_shadow = *(const uint32_t *)((const uint8_t *)sess + 0x228); /* .lst 0x68 */
    uint32_t delta = end_va - start_va;                                   /* .lst 0x6e r10 */

    /* Merge-or-overwrite decision (.lst 0x72-0xa6, wave51 l.415-421): count!=0 gate (0x72),
     * last on-disk record byte must == 0xF4 (0x7e tag gate, folded into the cursor placeholder
     * below), and stored u32 + packed u24 within TK5_MERGE_WINDOW of start_va; else append.
     * Record cursor = bank + count*8 arrives via unaff r9/r4, not a frame-visible pointer arg —
     * placeholder 0u casts mirror the REM/LIGHT sibling drafts; see promote note §7. */
    uint32_t rec_stored = tk5_load_u32((const uint8_t *)0u); /* placeholder cursor — see note */
    uint32_t packed = tk5_pack_u24(0u, 0u, 0u);              /* .lst 0x86-0x96 helper-call shape */
    uint32_t diff = start_va - (rec_stored + packed);        /* .lst 0xa0-0xa2 */
    if (sess->rec_count == 0u || diff > TK5_MERGE_WINDOW) {
        /* Append path — block B (.lst 0xe8-0x14c) is in-frame but its reachability is not
         * byte-establishable (branch-target displacement artifacts, see promote note §6);
         * semantics cited from wave51 l.429-445 ONLY: tag 0xF4 at bank+count*8 (.lst 0x136-0x138
         * renders imm 245 — flagged mismatch), start via FUN_01e043b2-shape store (.lst 0x13e),
         * duration u24 at rec+5 (.lst 0x14c computes the pointer, no store call in-frame),
         * count++, capacity vs +0x318 with realloc-style growth. Not modeled as code. */
        tk5_awake_record_write(TK5_STAGE_AWAKE_TAG, start_va, (uint16_t)delta); /* .lst 0xe2 tail shape */
        return delta;
    }
    uint32_t new_dur = packed + delta + diff;          /* .lst 0xae-0xb2; wave51 l.422 */
    tk5_store_u24(new_dur, (uint8_t *)0u);             /* .lst 0xb4-0xb6 store-back shape (rec+5) */

    uint32_t hours   = new_dur / TK5_SEC_PER_HOUR;                    /* .lst 0xba-0xbe */
    uint32_t minutes = (new_dur % TK5_SEC_PER_HOUR) / TK5_MIN_SECONDS; /* .lst 0xc8-0xcc */
    uint32_t seconds = new_dur % TK5_MIN_SECONDS;                     /* .lst 0xc4 */
    tk5_fmt_log_b(0x1e367du, (uint8_t)hours, (uint8_t)minutes, (uint8_t)seconds); /* .lst 0xd0-0xd6 */

    return tk5_awake_record_write(TK5_STAGE_AWAKE_TAG, start_va, (uint16_t)(delta & 0xffffu)); /* .lst 0xda-0xe2 */
}