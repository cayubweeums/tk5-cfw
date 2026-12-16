/* NON_MATCHING — readable C for Nap sleep (evt_id=7).
 *
 * Gate B note: documentation-grade ONLY. Stock Gate A owners remain
 *   asm/FUN_01e054c6.s (44 B INCLUDE_ASM, identical sha 30eaa9ac…)
 *   asm/FUN_01e054f2.s (78 B INCLUDE_ASM — Nap 8B segment body)
 * Census-split: 054c6 unpack prologue; 054f2 writes wire stage 0xF5.
 * Nap is NOT a 12B F1–F4 form tag — 8-byte session segment (PROMOTE / sleep_form_fw.h).
 * Do NOT flip units.json. tk5_-prefixed. Poison untouched.
 */
#include <stdint.h>

#define TK5_WIRE_STAGE_NAP  0xF5u

extern void     tk5_form_window_read(uint32_t va, uint8_t *out); /* FUN_01e03d44 */
extern void     tk5_fmt_log3(uint32_t lit, uint8_t a, uint8_t b, uint8_t c); /* 0x1E36879 */
extern void     tk5_store_u32(uint32_t v, uint8_t *p); /* FUN_01e043b2 */
extern void     tk5_store_u24(uint32_t v, uint8_t *p); /* FUN_01e043a6 */

typedef struct {
    uint8_t  pad228[0x228];
    uint32_t copy_src;
    uint8_t  pad314[0x314 - 0x22c];
    uint32_t seg_bank_off; /* +0x314 */
    uint32_t form_size;    /* +0x318 */
    uint32_t rec_count;    /* +0x31c */
    uint32_t tot_a;
    uint32_t nap_acc;      /* +0x324 accumulates Nap dure */
    uint32_t f32c;         /* +0x32c */
} tk5_sleep_session_nap_cite;

uint32_t tk5_sleep_nap(tk5_sleep_session_nap_cite *sess, uint32_t rec_base)
{
    uint8_t win_a[4], win_b[4];
    uint32_t start_va = *(uint32_t *)(uintptr_t)(rec_base + 4u);
    uint32_t end_va   = *(uint32_t *)(uintptr_t)(rec_base + 8u);

    tk5_form_window_read(start_va, win_a); /* 054c6 .lst 0x0-0x4 */
    tk5_form_window_read(end_va, win_b);   /* 054c6 .lst 0x8-0xc */

    tk5_fmt_log3(0x1e36879u, win_b[0], win_b[1], win_b[2]); /* Nap sleep time… */

    sess->f32c = sess->copy_src;
    uint8_t *slot = (uint8_t *)(uintptr_t)(sess->seg_bank_off + sess->rec_count * 8u);
    slot[0] = (uint8_t)TK5_WIRE_STAGE_NAP;
    tk5_store_u32(start_va, slot + 1);
    {
        uint32_t dure = end_va - start_va;
        tk5_store_u24(dure, slot + 5);
        sess->nap_acc += dure;
    }
    sess->rec_count += 1u;
    return sess->rec_count;
}
