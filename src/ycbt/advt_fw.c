/* NON_MATCHING — documentation + host-visible constants only.
 * Gate A bodies stay in asm/FUN_01e07c80.s and asm/FUN_01e07cd6.s.
 *
 * Cite-only deepening (2026-12-14):
 * - LIVE ADV-quiet: wait/rescan 30–60s; miss≥3 → case prompt (advt_fw.h).
 * - 0x0208 USERLOG-only ≠ ADV go-dark; btctrler ops 1/2 → ADVT/CUS_ADVT.
 */
#include "advt_fw.h"

/* Period / handle constants are the desk contract for RF wait budgets. */
const uint32_t tk5_advt_period_ms = TK5_ADVT_PERIOD_MS;

/* Device-side NON_MATCHING draft of FUN_01e07cd6 (CUS_ADVT, 82 B MATCHING asm).
 * .lst: if [0x4240+96]==2 early-out; else btctrler toggle + interval + once-flag.
 * ROM helpers declare-only. Sibling ADVT 07c80 Gate A units.json=16 (census-split).
 * INCLUDE_ASM keep — do not flip units.json. */
extern uint32_t tk5_btctrler(uint32_t a, uint32_t b, uint32_t c, uint32_t d);
extern void     tk5_adv_post_a(void);   /* .lst call @+0x1e */
extern uint32_t tk5_adv_post_b(uint32_t v); /* .lst @+0x3c */

/* Declare-only ROM/soft-timer helpers for the arm path (FUN_01e06f40, 162 B).
 * Bodies stay in stock asm; names are local draft convention, not stock syms. */
extern void     tk5_rom_timer_reschedule(uint32_t handle, uint32_t ms); /* .lst +0x38/+0x72 (rel −126/−184) */
extern uint32_t tk5_soft_timer_arm(void **slot, void *cb, uint32_t z, uint32_t ms, uint32_t flag); /* .lst +0x58/+0x94 */
extern uint32_t tk5_timer_start(uint32_t handle); /* .lst +0x5e/+0x9c (rel −208/−270) */

uint32_t tk5_cus_advt_cb(void)
{
    volatile uint32_t *base = (volatile uint32_t *)(uintptr_t)0x4240u;
    volatile uint8_t  *once = (volatile uint8_t *)(uintptr_t)(0x4240u + 100u);
    uint32_t interval;

    if (base[96 / 4] == 2u)                  /* .lst 0xa–0xc */
        return 0;

    (void)tk5_btctrler(1u, 1u, 0u, 0u);      /* .lst 0x14–0x1a toggle off */
    tk5_adv_post_a();

    interval = (*once) ? TK5_ADV_INTERVAL_RAW : 0x320u; /* .lst 0x26–0x2c */
    (void)tk5_btctrler(2u, 3u, interval, 7u); /* .lst 0x30–0x36 op2 */
    (void)tk5_adv_post_b(1u);
    (void)tk5_btctrler(1u, 1u, 1u, 0u);      /* .lst 0x40–0x46 toggle on */
    return 0;
}

/* Device-side NON_MATCHING readable draft of FUN_01e06f40 (arm ADVT + CUS_ADVT,
 * Gate A stock_size=162 @0x1E06F40 AUTHORITATIVE — asm/FUN_01e06f40.s stays owner).
 * CFG per q32s-out/matching/disasm/FUN_01e06f40.lst: btctrler op2 interval 0x320;
 * clear once-flags @0x4240+100/+104; ADVT handle@0x4240+80 (0x4290): null → arm
 * cb 0x1E07C80 "ADVT" @60s, else reschedule; CUS handle@0x38B0+220 (0x398c):
 * null → arm cb 0x1E07CD6 @60s, else reschedule. ROM helpers declare-only;
 * arg orders are best-effort from .lst — NOT byte-matching, not linked into any gate. */
void tk5_advt_arm(void)
{
    volatile uint32_t *base_a = (volatile uint32_t *)(uintptr_t)0x4240u;

    (void)tk5_btctrler(7u, 2u, 3u, 0x320u); /* .lst +0xe–0x16 op2 interval 0x320 */
    (void)tk5_adv_post_a();                 /* .lst +0x1a */

    base_a[100 / 4] = 0;                    /* .lst +0x26 once-flag clear @0x42A4 */
    base_a[104 / 4] = 0;                    /* .lst +0x2a once-flag clear @0x42A8 */

    if (base_a[80 / 4] == 0u)               /* .lst +0x2e handle@0x4290 null → arm */
        (void)tk5_soft_timer_arm((void **)(uintptr_t)(0x4240u + 80u),
                                 (void *)(uintptr_t)0x1E07C80u, 0u,
                                 TK5_ADVT_PERIOD_MS, 0u); /* .lst +0x3c–0x58 "ADVT" str @0x1E36492 */
    else
        tk5_rom_timer_reschedule(base_a[80 / 4], TK5_ADVT_PERIOD_MS); /* .lst +0x32–0x38 */

    {
        volatile uint32_t *base_c = (volatile uint32_t *)(uintptr_t)0x38B0u;
        if (base_c[220 / 4] == 0u)          /* .lst +0x66 handle@0x398c null → arm */
            (void)tk5_soft_timer_arm((void **)(uintptr_t)(0x38B0u + 220u),
                                     (void *)(uintptr_t)0x1E07CD6u, 0u,
                                     TK5_ADVT_PERIOD_MS, 1u); /* .lst +0x76–0x94 str @0x1E3648E */
        else
            tk5_rom_timer_reschedule(base_c[220 / 4], TK5_ADVT_PERIOD_MS); /* .lst +0x6c–0x72 */
    }
}

/* Device-side draft of FUN_01e06ea0 (48B) — ADV post pair helper.
 * .lst: helper(0x42AC,0) → ROM(3,2,r0,0x42AC); helper(0x42AC+31,1) → tail ROM(4,2,…).
 * INCLUDE_ASM keep. */
extern uint32_t tk5_adv_slot_prep(uint32_t *slot, uint32_t mode); /* .lst @+0xc/@+0x20 */
extern uint32_t tk5_adv_slot_post(uint32_t a, uint32_t b, uint32_t c, uint32_t *slot);

void tk5_adv_post_pair(void)
{
    volatile uint32_t *slot = (volatile uint32_t *)(uintptr_t)0x42acu;
    uint32_t v;

    v = tk5_adv_slot_prep((uint32_t *)(uintptr_t)slot, 0); /* .lst 0x8–0xe */
    (void)tk5_adv_slot_post(3u, 2u, v, (uint32_t *)(uintptr_t)slot);
    slot = (volatile uint32_t *)(uintptr_t)(0x42acu + 31u); /* .lst 0x1a */
    v = tk5_adv_slot_prep((uint32_t *)(uintptr_t)slot, 1);
    (void)tk5_adv_slot_post(4u, 2u, v, (uint32_t *)(uintptr_t)slot); /* .lst tail */
}

/* Device-side draft of FUN_01e00e9a (80B) — store ADV mode @0x4240+96.
 * .lst: [0x4240+96]=v; helper(38); if mode!=2 return; else table walk @0x1E385C8.
 * Float/table helpers declare-only. INCLUDE_ASM keep. */
extern void     tk5_adv_mode_notify(uint32_t code); /* .lst call @+0xc r0=38 */
extern uint32_t tk5_adv_tbl_step(uint32_t a, uint32_t b); /* .lst @+0x26 */
extern uint32_t tk5_adv_tbl_f1(uint32_t x); /* .lst @+0x2e */
extern uint32_t tk5_adv_tbl_f2(uint32_t x); /* .lst @+0x36 */
extern void     tk5_adv_tbl_sink(uint32_t idx); /* .lst @+0x4a */

uint32_t tk5_adv_mode_set(uint32_t mode)
{
    volatile uint32_t *base = (volatile uint32_t *)(uintptr_t)0x4240u;
    volatile uint32_t *tbl = (volatile uint32_t *)(uintptr_t)0x1e385c8u;
    int32_t i;
    int8_t lim;
    uint32_t st;

    base[96 / 4] = mode;                     /* .lst 0x8 */
    tk5_adv_mode_notify(38u);
    if (base[96 / 4] != 2u)                  /* .lst 0xe–0x10 */
        return 0;

    i = -1;
    lim = (int8_t)255;
    do {
        st = tk5_adv_tbl_step(tbl[-1], *tbl); /* .lst 0x1e–0x26 */
        tbl++;
        (void)tk5_adv_tbl_f1(0x3f000000u);   /* .lst 0x2a lit */
        (void)tk5_adv_tbl_f2(0x40800000u);   /* .lst 0x32 lit */
        i++;
        lim = (int8_t)((uint8_t)lim + 1u);   /* .lst 0x3c–0x3e */
        if ((int32_t)st < 0)
            continue;                        /* .lst 0x40 back-edge */
        if (lim < 0)
            break;
        tk5_adv_tbl_sink((uint32_t)i);       /* .lst 0x48–0x4a */
    } while (0); /* table walk abbreviated — INCLUDE_ASM owns exact loop */
    return 0;
}

/* Device-side draft of FUN_01e03886 (Gate A stock_size=158 AUTHORITATIVE @0x1E03886) —
 * deepen of prior declare-only tk5_adv_call_03886. .lst: save {r3-r1}+{rets,r11-r4},
 * sp-=268; format via 81 f3 → 0x1E352FE (gap declare-only); if [0x4240+96]!=2 epi;
 * bare call → 0x1E0387A; len gate; up to 10×: flag b[0x38B0+22], HW spin @0x1E0400,
 * 81 f3 → 0x1E2C3C8 (mid FUN_01e2c338+0x90 declare-only). INCLUDE_ASM keep. */
extern uint32_t tk5_adv_call_352fe(uint8_t *dst, uint32_t len, uint32_t fmt); /* +0x16 81 f3 → 0x1E352FE gap */
extern uint32_t tk5_adv_call_2c3c8(uint32_t a, uint32_t b, uint32_t c, uint8_t *buf,
                                   uint32_t n); /* +0x8c 81 f3 → 0x1E2C3C8 mid+0x90 */

/* Device-side draft of FUN_01e0387a (Gate A stock_size=12 AUTHORITATIVE @0x1E0387A) —
 * deepen of prior declare-only cited by tk5_adv_call_03886 (+0x28). Zero-call fully-inline:
 * r0=0x3AB0; r0=b[r0+477] (u); rts. INCLUDE_ASM keep. */
uint32_t tk5_adv_call_0387a(void)
{
    return *(volatile uint8_t *)(uintptr_t)(0x3AB0u + 477u); /* .lst +0x0/+0x6/+0xa */
}

void tk5_adv_call_03886(uint32_t lit, ...)
{
    uint8_t buf[256];
    uint32_t n;
    uint32_t tries;
    volatile uint32_t *mode = (volatile uint32_t *)(uintptr_t)0x4240u;
    volatile uint8_t *flag = (volatile uint8_t *)(uintptr_t)(0x38B0u + 22u);
    volatile uint32_t *hw = (volatile uint32_t *)(uintptr_t)0x1E0400u;
    int first;

    /* .lst +0xe..+0x16: r0=sp+12 r1=256 r2=fmt; varargs live in saved {r3-r1} — unmodeled */
    n = tk5_adv_call_352fe(buf, 256u, lit);
    if (mode[96 / 4] != 2u)                                  /* .lst +0x1a..+0x24 [0x42A0] */
        return;
    if (tk5_adv_call_0387a() != 0u)                          /* .lst +0x28 → 0x1E0387A */
        return;
    if ((uint32_t)((n & 0xffffu) - 1u) > 254u)               /* .lst +0x2c..+0x32 */
        return;

    tries = 10u;                                             /* .lst +0x36 r5=10 */
    first = 1;                                               /* .lst +0x56 goto +0x78 skip spin */
    do {
        if (!first) {
            /* .lst +0x58..+0x76 HW mailbox @0x1E0400 — same shape as tk5_delay_ms fine */
            hw[0] = 16384u;
            hw[1] = 0u;
            hw[2] = (*(volatile uint32_t *)(uintptr_t)0x5610u / 1000000u) * 10u;
            hw[0] = 1u;
            while ((int16_t)(hw[0] & 0xffffu) >= 0)
                ;
            hw[0] = 16384u;
        }
        first = 0;
        if (*flag != 0u) {                                   /* .lst +0x78 b[0x38B0+22] */
            /* .lst +0x80..+0x8c: r0=10 r1=4 r2=23 r3=buf [sp]=n; [sp+4]=1 unmodeled */
            if (tk5_adv_call_2c3c8(10u, 4u, 23u, buf, n) == 0u)
                return;                                      /* .lst +0x90 if r0==0 epi */
        }
    } while (--tries != 0u);                                 /* .lst +0x92 */
                                                             /* .lst +0x96..+0x9c rts */
}

/* Device-side draft of FUN_01e05870 (Gate A stock_size=18 AUTHORITATIVE @0x1E05870) —
 * .lst: r0=lit 0x1E364A0; bf f3 call → VA 0x1E03886 (tk5_adv_call_03886 deepened);
 * r0=5; [r4+368]=r0; {pc,r4}=[sp++]. r4 live obj at entry. INCLUDE_ASM keep. */
void tk5_adv_slot368_set5_05870(uint32_t *obj)
{
    tk5_adv_call_03886(0x1E364A0u);                          /* .lst +0x0/+0x6 lit + call */
    *(volatile uint32_t *)(void *)((uint8_t *)obj + 368) = 5u; /* .lst +0xa/+0xc [r4+368]=5 */
                                                             /* .lst +0x10 {pc,r4}=[sp++] */
}

/* Device-side draft of FUN_01e05e86 (Gate A stock_size=24 AUTHORITATIVE @0x1E05E86) —
 * .lst zero-call: if r0==0 rts; else [r0]=0x80000000, [r0+4]=0x7FFFFFFF,
 * [r0+8]=0x80000000, [r0+12]=0x7FFFFFFF, [r0+16]=10; rts.
 * INCLUDE_ASM keep — do not flip units.json. */
void tk5_adv_fill_bounds10_05e86(uint32_t *obj)
{
    if (obj == 0)                                            /* .lst +0x0 if (r0==0) goto rts */
        return;
    obj[0] = 0x80000000u;                                    /* .lst +0x2/+0x6 [r0]=0x80000000 */
    obj[1] = 0x7FFFFFFFu;                                    /* .lst +0x8/+0xc [r0+4]=r1-1 */
    obj[2] = 0x80000000u;                                    /* .lst +0xe [r0+8]=r1 */
    obj[3] = 0x7FFFFFFFu;                                    /* .lst +0x10 [r0+12]=r2 */
    obj[4] = 10u;                                            /* .lst +0x12 [r0+16]=10 */
                                                             /* .lst +0x16 rts */
}
