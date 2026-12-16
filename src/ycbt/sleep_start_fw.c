/* NON_MATCHING — readable C for sleep Start (evt_id=0).
 *
 * Gate B note: documentation-grade ONLY. Stock Gate A owners remain
 *   asm/FUN_01e04fe0.s (36 B INCLUDE_ASM, identical sha 8962e026…)
 *   asm/FUN_01e05004.s (100 B INCLUDE_ASM — session-init body)
 * AllFns census-split: 04fe0 is the unpack prologue; 05004 continues the
 * Start-sleep body (ForceDecomp size=36 but decomp body spans into 05004).
 * Do NOT flip units.json. tk5_-prefixed — no link collision.
 *
 * SLEEP-EVT-HANDLERS: Start sleep date/time log; form size 0x32; alloc 0x190;
 * then FUN_01e04db2 scanner. Poison 0x1e22a78–0x1e23b2e untouched.
 */
#include <stdint.h>

#define TK5_FORM_SIZE_START  0x32u  /* session +0x318 */
#define TK5_START_ALLOC      0x190u /* 400 — bank alloc size */
#define TK5_CLEAR_LEN        0x14u  /* memset region at +0x330 */

extern void     tk5_form_window_read(uint32_t va, uint8_t *out); /* FUN_01e03d44 */
extern void     tk5_fmt_log_date(uint32_t lit, uint16_t y, uint8_t mo, uint8_t d);
extern void     tk5_fmt_log_time(uint32_t lit, uint8_t h, uint8_t mi, uint8_t s);
extern void     tk5_mem_clear(void *p, uint32_t zero, uint32_t n); /* ROM/helper */
extern uint32_t tk5_alloc_bank(uint32_t nbytes); /* FUN_01e32b3a(400) */
extern void     tk5_start_fail_halt(void);
extern void     tk5_start_post_alloc(void); /* func_0x01e042be */
extern uint32_t tk5_sleep_form_scan(uint32_t start_va); /* FUN_01e04db2 */

typedef struct {
    uint8_t  pad228[0x228];
    uint32_t copy_src;       /* +0x228 → +0x32c */
    uint8_t  pad314[0x314 - 0x22c];
    uint32_t seg_bank_off;   /* +0x314 alloc result */
    uint32_t form_size;      /* +0x318 = 0x32 */
    uint32_t rec_count;      /* +0x31c */
    uint32_t tot_a;          /* +0x320 / "800" */
    uint32_t tot_b;          /* +0x324 */
    uint32_t tot_c;          /* +0x328 */
    uint32_t f32c;           /* +0x32c */
    uint8_t  clear_zone[0x14]; /* +0x330 */
    uint32_t start_va;       /* +0x334 */
    uint16_t flag_ffff;      /* +0x33c */
} tk5_sleep_session_start_cite;

/* Logical Start-sleep (04fe0 prologue + 05004 body). */
uint32_t tk5_sleep_start(tk5_sleep_session_start_cite *sess, uint32_t rec_base)
{
    uint8_t win[8];
    uint32_t start_va = *(uint32_t *)(uintptr_t)(rec_base + 4u); /* [r4+4] */

    tk5_form_window_read(start_va, win); /* 04fe0 .lst 0x0-0x4 */

    /* Literals live in 05004: 0x1E36638 date, 0x1E36662 time */
    tk5_fmt_log_date(0x1e36638u,
                     (uint16_t)(win[0] | ((uint16_t)win[1] << 8)),
                     win[2], win[3]);
    tk5_fmt_log_time(0x1e36662u, win[4], win[5], win[6]);

    tk5_mem_clear(sess->clear_zone, 0u, TK5_CLEAR_LEN);
    sess->start_va     = start_va;
    sess->form_size    = TK5_FORM_SIZE_START;
    sess->tot_c        = 0u;
    sess->tot_b        = 0u;
    sess->tot_a        = 0u;
    sess->rec_count    = 0u;
    sess->flag_ffff    = 0xffffu;
    sess->f32c         = sess->copy_src;

    sess->seg_bank_off = tk5_alloc_bank(TK5_START_ALLOC);
    if (sess->seg_bank_off == 0u)
        tk5_start_fail_halt();

    tk5_start_post_alloc();
    return tk5_sleep_form_scan(start_va);
}
