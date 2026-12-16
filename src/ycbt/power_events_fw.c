/* NON_MATCHING — power event table. Gate B: parity/ycbt_power_events.c
 * Cite-only deepening (2026-12-14): soft-poweroff is POWER_LOW-only halt
 * (FUN_01e07228), NOT ADV quiet — ADV = JL stack + CUS_ADVT/ADVT timers and
 * 0x0208 is USERLOG-only (power_events_fw.h / advt_fw.h / getdevicelog_fw.h
 * Cite-only; q32s-out/ADV-DARK-FINDINGS.md). E6 status 9 ≠ 128 (rcsp_ota_fw.h);
 * charge/LED evt ids cross-cite led_fw. No flash/OTA/AE00 implied here.
 */
#include "power_events_fw.h"

const tk5_pwr_evt_t TK5_PWR_EVT_TABLE[TK5_PWR_EVT_COUNT] = {
    { 1,  3, 0x0fffffffu, "pown" },
    { 2,  1, 0x1f4u,      "batlow" },
    { 3,  2, 0x1f4u,      "ble_con" },
    { 4,  1, 0x0fffffffu, "charge" },
    { 5,  2, 0x1d4c0u,    "charg_full" },
    { 6,  2, 0x0fffffffu, "sysfail_gs" },
    { 7,  1, 0x0fffffffu, "sysfail_ppg" },
    { 8,  3, 0x2bf20u,    "selfcheck_bus" },
    { 9,  2, 0x2bf20u,    "selfcheck_pass" },
    { 10, 1, 0x2bf20u,    "selfcheck_error" },
    { 11, 2, 0x3e8u,      "selfcheck_tp_pass" },
};

const tk5_pwr_evt_t *tk5_pwr_evt_by_id(uint8_t id)
{
    unsigned i;

    for (i = 0; i < TK5_PWR_EVT_COUNT; i++) {
        if (TK5_PWR_EVT_TABLE[i].id == id)
            return &TK5_PWR_EVT_TABLE[i];
    }
    return 0;
}

/* Device-side draft of FUN_01e00e0a (42B) — object teardown if flag set.
 * .lst @0: r0=0; if !obj return 0; require b[obj+0x11]!=0 and [obj+8]!=0;
 *   if b[obj+0x10] call path A(obj) else call path B; clear [obj+8]; return 1.
 * Rel-call helpers declare-only (outside Gate A stock_size=42):
 *   path A = FUN_01e00e0a+0x31452 → VA 0x1E322AC ; path B = +0x31636 → 0x1E32978.
 * WAVE71: free via 00e0a/059b0 for slot 03a2c; WAVE72: object teardown if obj+0x11 set.
 * INCLUDE_ASM keep. */

/* Helper call targets declare-only (rel, outside Gate A). */
extern void     tk5_obj_free_path_a(void *obj); /* .lst rel @+0x31452 — path A when b[obj+0x10]!=0 */
extern void     tk5_obj_free_path_b(void *obj); /* .lst rel @+0x31636 — path B when b[obj+0x10]==0 */

uint32_t tk5_obj_teardown_if_flag(void *obj)
{
    volatile uint8_t *b = (volatile uint8_t *)obj;
    volatile void   **slot;

    if (!obj || !b[0x11])          /* .lst 0xa/0x6: null-obj or b[obj+0x11]==0 → return 0 */
        return 0u;
    slot = (volatile void **)((uintptr_t)obj + 8u);   /* .lst 0xc: r1=[obj+8] */
    if (!*slot)                                     /* .lst 0xe: [obj+8]==0 → return 0 */
        return 0u;
    if (b[0x10])                                    /* .lst 0x12: b[obj+0x10]!=0 */
        tk5_obj_free_path_a(obj);                   /* .lst 0x16: r0=obj → path A */
    else
        tk5_obj_free_path_b(obj);                   /* .lst 0x1e: r0=obj → path B */
    *slot = 0;                                      /* .lst 0x22: clear [obj+8] */
    return 1u;                                      /* .lst 0x26 */
}

/* Device-side draft of FUN_01e06ed0 (44B) — object setup/alloc if flag set.
 * Sibling of tk5_obj_teardown_if_flag (FUN_01e00e0a). Gate A stock_size=44
 * AUTHORITATIVE; no bytes invented past the window. INCLUDE_ASM keep. */

/* Helper call targets declare-only (rel, outside Gate A stock_size=44).
 * At call time .lst shows r1=[obj+0], b[obj+0x10] tested, r2=0 set, r0=[obj+4];
 * signatures approximate — helper bodies are outside the 44-byte window. */
extern void *tk5_obj_setup_path_a(void); /* .lst rel @+0x2B560 → VA 0x1E32430; path A when b[obj+0x10]!=0 */
extern void *tk5_obj_setup_path_b(void); /* .lst rel @+0x2B6D2 → VA 0x1E325A2; path B when b[obj+0x10]==0 */

uint32_t tk5_obj_setup_if_flag(void *obj)
{
    volatile uint8_t *b = (volatile uint8_t *)obj;
    volatile void   **slot;

    if (!obj || !b[0x11])          /* .lst 0x6/0xa: null-obj or b[obj+0x11]==0 → return 0 */
        return 0u;
    slot = (volatile void **)((uintptr_t)obj + 8u);   /* .lst 0xc: r1=[obj+8] */
    if (*slot)                                     /* .lst 0xe: [obj+8]!=0 → already set up, return 0 */
        return 0u;

    if (b[0x10]) {                                 /* .lst 0x12/0x16: b[obj+0x10]!=0 */
        *slot = tk5_obj_setup_path_a();            /* .lst 0x18–0x1a: r2=0; call A → store [obj+8] (.lst 0x26) */
    } else {
        *slot = tk5_obj_setup_path_b();            /* .lst 0x20–0x22: r2=0; call B → store [obj+8] (.lst 0x26) */
    }
    return 1u;                                     /* .lst 0x28 */
}

/* Device-side draft of FUN_01e148f6 (44B) — object wait/half-equal poll.
 * Sibling of tk5_obj_setup_if_flag / tk5_obj_teardown_if_flag (same obj slot pattern).
 * .lst: r5=expect(r1), r6=obj(r0), r4=0; if expect==0 → ret 0 (.lst 0x8);
 *   load lit word [0x248C+12] into [obj+0] (.lst 0xa–0x12); if null → ret 0 (.lst 0x14);
 *   loop: call step helper (rel −558 → VA 0x1E146C8, declare-only, .lst 0x18);
 *   if h[obj+8]==expect → r4=1 break (.lst 0x1a–0x1c/0x26); else if [obj+0]!=0 continue
 *   else break (.lst 0x20–0x24); return r4 (.lst 0x28). Gate A stock_size=44 AUTHORITATIVE —
 *   no bytes invented past the window; helper is outside Gate A. INCLUDE_ASM keep. */

/* Helper call target declare-only (rel −558 from call site, outside Gate A stock_size=44). */
extern void tk5_obj_wait_step(void); /* .lst 0x18: rel −558 → VA 0x1E146C8; step/wait helper */

uint32_t tk5_obj_wait_half_eq(void *obj, uint16_t expect)
{
    volatile void   **slot;   /* [obj+0] — filled from lit table (.lst 0xa–0x12) */
    volatile uint16_t *half;  /* h[obj+8] — readiness half/counter (.lst 0x1a) */
    uint32_t ready = 0u;      /* r4=0 (.lst 0x6); result register (.lst 0x28) */

    if (expect == 0u)                 /* .lst 0x8: if (r5 == 0) → ret 0 */
        return 0u;

    slot = (volatile void **)((uintptr_t)obj + 0u);          /* .lst 0x4/0x12: [r6+0] */
    *slot = *(volatile void * volatile *)(uintptr_t)(0x248cu + 12u); /* .lst 0xa–0x10: lit word @0x248C+12 (annotated FUN_01e148f6+0x248C) */
    if (*slot == 0)                   /* .lst 0x14: null → ret 0 */
        return 0u;

    for (;;) {                        /* loop head (.lst 0x16) */
        tk5_obj_wait_step();          /* .lst 0x18: rel −558 → VA 0x1E146C8 (declare-only) */
        half = (volatile uint16_t *)((uintptr_t)obj + 8u);   /* .lst 0x1a: h[r6+8] */
        if (*half == expect) {        /* .lst 0x1c: if (r0 == r5) */
            ready = 1u;               /* .lst 0x26: r4=1 break */
            break;
        }
        if (*slot != 0)               /* .lst 0x20–0x22: [obj+0]!=0 → continue */
            continue;
        break;                        /* .lst 0x24: else break → epilogue */
    }
    return ready;                     /* .lst 0x28: r0=r4; {pc,r6-r4}=[sp++] (.lst 0x2a) */
}

/* Device-side draft of FUN_01e14834 (Gate A stock_size=52 AUTHORITATIVE @0x1E14834) —
 * obj half-range probe leaf. Sibling of tk5_obj_wait_half_eq / tk5_obj_setup_if_flag /
 * tk5_obj_teardown_if_flag (same obj-slot family). .lst: sp-=12; r3=bound=r0 (.lst 0x4);
 * r1=lit 0x24AC (.lst 0x6); call1 with frame-relative r0=sp+0 setup (.lst 0xc–0xe);
 * call2 (.lst 0x12–0x14); if result==0 → r0=0 epilogue (.lst 0x18→0x2e, sp+=12/pc=[sp++] .lst 0x30–0x32);
 * else loop head = .lst 0x12: call3 (.lst 0x1a–0x1c) then h[ret+4]>bound (.lst 0x20–0x22) OR
 * h[ret+6]<bound (.lst 0x26–0x28) → retry. BOTH retry branches annotate +0x12 under the
 * next-insn decode (0x26−20=0x12; 0x2c−26=0x12) — retry re-enters BEFORE call2 and SKIPS
 * call1 (prep's "retry from call1" phrasing is loose; primary .lst AUTHORITATIVE). Success
 * falls through to the epilogue returning the call3 handle in r0. Gate A stock_size=52
 * AUTHORITATIVE — no bytes invented past the window; all three helpers declare-only;
 * callee signatures approximate (frame-relative r0=sp+0 arg setup not modeled, per
 * history_fw.c precedent). MATCHING-C unrealistic → NON_MATCHING + INCLUDE_ASM keep;
 * do not flip units.json kind. */

/* Helper call targets declare-only (outside Gate A 52-byte window; bodies not invented).
 * Next-insn PC-relative AUTHORITATIVE: VA = call_site+4 + unsigned tag; naive base+rel
 * would mis-resolve (call1 tag 0x18BE0 naively gives 0x1E2D414, truth is 0x1E2D426). */
extern void     tk5_obj_half_probe_arm(void);  /* .lst 0xe call → VA 0x1E2D426; no units row; r1=lit 0x24AC pre-set (.lst 0x6) */
extern uint32_t tk5_obj_half_probe_step(void); /* .lst 0x14 call → VA 0x1E2BFEA; no units row; result null-tested at .lst 0x18 */
/* call3 target HAS a units.json row: FUN_01e2c00e stock_va=31637518 size=46 = the existing
 * tk5_fatfs_slot_find_by_half draft (fatfs_fw.h:67). Mirrored here as a local extern per
 * task scope — fatfs_fw.* NOT edited. */
extern void    *tk5_fatfs_slot_find_by_half(uint32_t half_key); /* .lst 0x1c call → VA 0x1E2C00E */

uint32_t tk5_obj_half_range_probe(uint16_t bound)
{
    volatile uint16_t *lo, *hi;   /* h[obj+6] / h[obj+4] — range halves (.lst 0x20/0x26) */
    void *obj;                    /* call-result handle (r0) */

    tk5_obj_half_probe_arm();     /* .lst 0xc–0xe: r1=lit 0x24AC; r0=sp+0 frame arg → call (declare-only, VA 0x1E2D426) */

    for (;;) {                    /* retry head = .lst 0x12 — pre-call2 setup, NOT call1 (.lst annotations +0x12) */
        obj = (void *)(uintptr_t)tk5_obj_half_probe_step(); /* .lst 0x12–0x14: r0=sp+0 → call → VA 0x1E2BFEA (declare-only) */
        if (obj == 0)             /* .lst 0x18: null result → ret 0 (.lst 0x2e r0=0; epilogue .lst 0x30–0x32) */
            return 0u;
        obj = tk5_fatfs_slot_find_by_half(0u); /* .lst 0x1a–0x1c: r0=sp+0 frame arg → call3 (approx arg; VA 0x1E2C00E) */
        hi = (volatile uint16_t *)((uintptr_t)obj + 4u);   /* .lst 0x20: r1=h[r0+4] (u) */
        if ((uint32_t)*hi > (uint32_t)bound)   /* .lst 0x22: if (r1 > r3) → retry from .lst 0x12 */
            continue;
        lo = (volatile uint16_t *)((uintptr_t)obj + 6u);   /* .lst 0x26: r1=h[r0+6] (u) */
        if ((uint32_t)*lo < (uint32_t)bound)   /* .lst 0x28: if (r1 < r3) → retry from .lst 0x12 */
            continue;
        return (uint32_t)(uintptr_t)obj;       /* .lst 0x2c–0x32: epilogue with r0 = call3 result preserved */
    }
}

/* Device-side draft of FUN_01e15bd8 (44B) — obj slot clear @ base 0x3AB0 (+168).
 * Sibling of tk5_obj_teardown_if_flag / tk5_obj_setup_if_flag / tk5_obj_wait_half_eq
 * (same obj-slot pattern). Gate A stock_size=44 AUTHORITATIVE (units.json/report.json
 * identical, kind=asm) — indirect/vtable ops declare-only, no bytes invented past the
 * window. .lst: save {rets,r4}; r4=0x3AB0; obj=[r4+168]; if null → ret; r0=[obj+28] →
 * indirect call (.lst 0xe–0x10); r4=r4+168 (.lst 0x12 — rebase aliases the SAME +168
 * slot word, so ops b/c/d reload [r4+0]==obj at each call site); r0=[obj+20]→call;
 * r0=[obj+12]→call; call again with obj (.lst 0x22–0x24); [r4+0]=0 clear slot (.lst 0x26).
 * Callee signatures approximate — helper bodies are outside the 44-byte window.
 * Lit 0x3AB0 is the sleep/obj base (NAMED-RAM cite). MATCHING-C unrealistic →
 * NON_MATCHING + INCLUDE_ASM keep; do not flip units.json kind. */

/* Indirect/vtable op targets declare-only (rel calls, outside Gate A stock_size=44). */
extern void tk5_obj_slot_op_a(void);       /* .lst 0xe–0x10: r0=[obj+28] → indirect call */
extern void tk5_obj_slot_op_b(void *obj);  /* .lst 0x16–0x1a: r0=[r4+0]; [obj+20] → call */
extern void tk5_obj_slot_op_c(void *obj);  /* .lst 0x1c–0x20: r0=[r4+0]; [obj+12] → call */
extern void tk5_obj_slot_op_d(void *obj);  /* .lst 0x22–0x24: call again with obj */

void tk5_obj_slot_clear_3ab0(void)
{
    volatile void **slot = (volatile void **)((uintptr_t)0x3ab0u + 168u); /* .lst 0x2–0x8: r4=0x3AB0; r0=[r4+168] */
    void *obj;

    obj = *(void * volatile *)slot;         /* .lst 0x8: obj=[r4+168] */
    if (obj == 0)                          /* .lst 0xc: null → ret (.lst 0x2a epilogue) */
        return;

    tk5_obj_slot_op_a();                   /* .lst 0xe–0x10: r0=[obj+28] → indirect call (declare-only) */
    tk5_obj_slot_op_b(obj);                /* .lst 0x16–0x1a: r0=[r4+0]; [obj+20] → call (declare-only) */
    tk5_obj_slot_op_c(obj);                /* .lst 0x1c–0x20: r0=[r4+0]; [obj+12] → call (declare-only) */
    tk5_obj_slot_op_d(obj);                /* .lst 0x22–0x24: call again with obj (declare-only) */

    *slot = 0;                             /* .lst 0x26: [r4+0]=0 — clear slot (rebased r4 aliases this word) */
}

/* Declare-only: .lst +0x1e call +0x1F013A ROM-range (outside Gate A). */
void tk5_obj_slot_pick_apply_bail(void);
/* Declare-only: .lst +0x28 goto −150 (outside Gate A). */
void tk5_obj_slot_pick_apply_tail(void *fn, uint32_t arg);

/* Device-side draft of FUN_01e15744 (Gate A 42) — pick slot @0x3AB0 then apply.
 * .lst: if use_hi_slot≠0 try [0x3AB0+72] else [0x3AB0+68]; null→bail; load *slot; tail(fn,arg).
 * INCLUDE_ASM keep; units.json not flipped. */
void tk5_obj_slot_pick_apply(uint32_t use_hi_slot, uint32_t arg)
{
    volatile uint32_t *base = (volatile uint32_t *)(uintptr_t)0x3ab0u;
    volatile uint32_t *slot;
    void *fn;

    if (use_hi_slot != 0) {                                /* .lst if (r0 != 0) */
        slot = (volatile uint32_t *)(uintptr_t)((uintptr_t)base + 72u);
        if (*slot != 0)                                    /* .lst if ([+72] != 0) */
            goto apply;
        /* fall through to bail when hi slot empty */
    } else {
        slot = (volatile uint32_t *)(uintptr_t)((uintptr_t)base + 68u);
        if (*slot != 0)
            goto apply;
    }
    tk5_obj_slot_pick_apply_bail();                        /* .lst call ROM declare-only */
    /* .lst still falls into load [r3] after bail — slot may be null */
apply:
    fn = (void *)(uintptr_t)*slot;                         /* .lst r0 = [r3+0] */
    tk5_obj_slot_pick_apply_tail(fn, arg);                 /* .lst r1=arg; goto declare-only */
}

/* Declare-only: .lst +0x4 call +0x1F007C ROM-range (outside Gate A). */
void tk5_obj_byte21_rom_a(void);
/* Declare-only: .lst +0x1c call +0x1F0080 ROM-range (outside Gate A). */
void tk5_obj_byte21_rom_b(void);

/* Device-side draft of FUN_01e157e4 (Gate A 40) — clear b[obj+22], bump b[obj+21], vtable.
 * .lst: rom_a; +22=0; +21 += ( +21==255 ? 0 : 1 ); rom_b; goto *[ *[obj+8] +20 ].
 * INCLUDE_ASM keep; units.json not flipped. */
void tk5_obj_byte21_bump_vt(void *obj)
{
    uint8_t *b = (uint8_t *)obj;
    uint32_t *w;
    uint8_t cur;
    uint8_t add;
    void (*vt)(void);

    if (obj == 0)
        return;

    tk5_obj_byte21_rom_a();                                /* .lst +0x4 call ROM */
    b[22] = 0;                                             /* .lst +0xa */
    cur = b[21];                                           /* .lst +0xc */
    add = (cur != 255u) ? 1u : 0u;                         /* .lst +0xe..0x16 */
    b[21] = (uint8_t)(cur + add);                          /* .lst +0x18..0x1a */
    tk5_obj_byte21_rom_b();                                /* .lst +0x1c call ROM */
    w = *(uint32_t **)((uintptr_t)obj + 8u);               /* .lst +0x20 [obj+8] */
    if (w == 0)
        return;
    vt = (void (*)(void))(uintptr_t)w[5];                  /* .lst +0x22 [r0+20] */
    if (vt != 0)
        vt();                                              /* .lst +0x26 goto r0 */
}

/* Declare-only: .lst +0x4 call +0x1F00A6 ROM-range (outside Gate A). */
void tk5_obj_list_rom_enter(void);
/* Declare-only: .lst +0x26 goto +0x1F00AA ROM-range (outside Gate A). */
void tk5_obj_list_rom_exit(void);

/* Device-side draft of FUN_01e157ba (Gate A 42) — node at obj-16; bump +15; insert if was 0.
 * .lst: rom_enter; clear +14; cnt=+15; if old_cnt==0 doubly-link via [node+8]; rom_exit.
 * INCLUDE_ASM keep; units.json not flipped. */
void tk5_obj_list_insert_if_fresh(void *obj)
{
    uint8_t *node;
    uint8_t old_cnt;
    uint32_t *head;
    uint32_t *prev;

    if (obj == 0)
        return;

    tk5_obj_list_rom_enter();                              /* .lst +0x4 */
    node = (uint8_t *)((uintptr_t)obj - 16u);              /* .lst +0xa r0=r4-16 */
    node[14] = 0;                                          /* .lst +0xe */
    old_cnt = node[15];                                    /* .lst +0x10 */
    node[15] = (uint8_t)(old_cnt + 1u);                    /* .lst +0x12..0x14 */
    if (old_cnt == 0) {                                    /* .lst +0x16 if (r1 != 0) skip */
        head = *(uint32_t **)(node + 8);                   /* .lst +0x18 [r0+8] */
        if (head != 0) {
            prev = (uint32_t *)(uintptr_t)head[1];         /* .lst +0x1a [r1+4] */
            head[1] = (uint32_t)(uintptr_t)node;           /* .lst +0x1c */
            *(uint32_t *)(void *)node = (uint32_t)(uintptr_t)head; /* .lst +0x1e [r0+0]=r1 */
            *(uint32_t *)(void *)(node + 4) = (uint32_t)(uintptr_t)prev; /* .lst +0x20 */
            if (prev != 0)
                *prev = (uint32_t)(uintptr_t)node;         /* .lst +0x22 [r2+0]=r0 */
        }
    }
    tk5_obj_list_rom_exit();                               /* .lst +0x26 goto ROM */
}

/* Device-side draft of FUN_01e06cc0 (86B) — soft-poweroff schedule step.
 * .lst: set b[0x38B0+172]=1; two quiesce calls; clear [0x38B0+92];
 * schedule SUB_01e0ee86 @300ms. ROM helpers declare-only. INCLUDE_ASM keep. */
extern void     tk5_pwr_quiesce_a(uint32_t arg); /* .lst rel @+0x14/+0x1a */
extern void     tk5_pwr_quiesce_b(uint32_t arg); /* .lst rel @+0x20 */
extern uint32_t tk5_pwr_schedule(uint32_t a0, void *sub, uint32_t ms);

void tk5_soft_poweroff_schedule(void)
{
    volatile uint8_t  *st = (volatile uint8_t *)(uintptr_t)0x38b0u;
    volatile uint32_t *slot = (volatile uint32_t *)(uintptr_t)(0x38b0u + 92u);

    st[172] = 1;                         /* .lst 0xc–0x10 */
    tk5_pwr_quiesce_a(0);
    tk5_pwr_quiesce_a(0);
    tk5_pwr_quiesce_b(0);

    if (*slot) {
        /* .lst 0x28–0x3c: tear down prior scheduled object */
        *slot = 0;
    }

    (void)tk5_pwr_schedule(0, (void *)(uintptr_t)0x1e0ee86u, 300u);
}

/* Device-side draft of FUN_01e05d08 (36B) — soft-off / Recover_off quiesce.
 * .lst: save mode; call teardown; if mode==0 extra call; then fixed call chain.
 * Callees declare-only (rel targets outside Gate A). INCLUDE_ASM keep. */
extern void tk5_pwr_teardown(void);     /* .lst call @+0x4 */
extern void tk5_pwr_recover_extra(void); /* .lst call @+0xa — mode==0 only */
extern void tk5_pwr_q_step_a(void);     /* .lst @+0xc */
extern void tk5_pwr_q_step_b(void);     /* .lst @+0xe */
extern void tk5_pwr_q_step_c(void);     /* .lst @+0x10 */
extern void tk5_pwr_q_step_d(void);     /* .lst @+0x14 */
extern void tk5_pwr_q_step_e(void);     /* .lst @+0x16 */
extern void tk5_pwr_q_step_f(uint32_t z); /* .lst @+0x1c r0=0 */
extern void tk5_pwr_q_tail(void);       /* .lst goto @+0x22 */

void tk5_pwr_quiesce_mode(uint32_t mode)
{
    tk5_pwr_teardown();
    if (mode == 0u)
        tk5_pwr_recover_extra();             /* .lst 0x8–0xa */
    tk5_pwr_q_step_a();
    tk5_pwr_q_step_b();
    tk5_pwr_q_step_c();
    tk5_pwr_q_step_d();
    tk5_pwr_q_step_e();
    tk5_pwr_q_step_f(0);
    tk5_pwr_q_tail();
}

/* Device-side draft of FUN_01e07016 (38B) — I2C/pad down if flag set.
 * .lst: if b[0x38B0+224]!=0 → ROM call(0x4150,0) + local + clear flag. */
extern void tk5_pwr_i2c_rom_down(uint32_t a0, uint32_t a1); /* .lst @+0x18 */
extern void tk5_pwr_i2c_local(uint32_t z);                  /* .lst @+0x1e */

void tk5_pwr_i2c_down(void)
{
    volatile uint8_t *st = (volatile uint8_t *)(uintptr_t)0x38b0u;

    if (st[224] == 0)
        return;
    tk5_pwr_i2c_rom_down(0x4150u, 0);
    tk5_pwr_i2c_local(0);
    st[224] = 0;                             /* .lst 0x20 */
}

/* Device-side draft of FUN_01e07228 (30B) — POWER_LOW soft-poweroff entry.
 * .lst: log str @0x1e36446; 05d08(1); 07016; sleep(200); 06cc0. INCLUDE_ASM. */
extern void tk5_pwr_log(const char *msg);      /* .lst call @+0x6 → 041a0 */
extern void tk5_os_sleep_ms(uint32_t ms);      /* .lst ROM sleep */

void tk5_soft_poweroff_entry(void)
{
    tk5_pwr_log((const char *)(uintptr_t)TK5_PWR_STR_SOFT_POWEROFF);
    tk5_pwr_quiesce_mode(1u);                  /* .lst r0=1 → 05d08 */
    tk5_pwr_i2c_down();
    tk5_os_sleep_ms(200u);
    tk5_soft_poweroff_schedule();              /* .lst → 06cc0 */
}

/* Device-side draft of FUN_01e0ee86 (78B) — delayed soft-poweroff → ROM halt.
 * .lst: clear @0x3344; copy flags from 0x7020+55/+64 into @0x1A0FB0;
 * then forever-call ROM @0x1F73C8 or @0x1F7390. Documentation-grade;
 * ROM halt bodies declare-only. INCLUDE_ASM keep. */
extern void tk5_rom_halt_a(void); /* .lst call @+0x42 → 0x1F73C8 */
extern void tk5_rom_halt_b(void); /* .lst call @+0x48 → 0x1F7390 */

/* Device-side draft of FUN_01e06fe2 (52B) — I2C pad isolate MMIO @0x1E5008.
 * .lst: OR bit7 then bit8 into [base]; clear bit7 then bit8 on +4/+8/+12.
 * Called via 07016 path. INCLUDE_ASM keep. */
void tk5_pwr_i2c_pad_isolate(void)
{
    volatile uint32_t *mmio = (volatile uint32_t *)(uintptr_t)0x1e5008u;

    mmio[0] |= 128u;                         /* .lst 0x6 */
    mmio[2] &= ~128u;                        /* +8 */
    mmio[3] &= ~128u;                        /* +12 */
    mmio[1] &= ~128u;                        /* +4 */
    mmio[0] |= 256u;                         /* .lst 0x1c */
    mmio[2] &= ~256u;
    mmio[3] &= ~256u;
    mmio[1] &= ~256u;
}

/* Device-side draft of FUN_01e05af2 (170B) — BLE/stack teardown used by soft-off.
 * .lst: early-out if b[0x38B0+376]; else probe chain → memset stack pkt →
 * ROM fills → btctrler-ish xfer → bump h[0x38B0+78]. Callees declare-only.
 * INCLUDE_ASM keep. */
extern uint32_t tk5_ble_probe_a(void);           /* .lst @+0x10 */
extern uint32_t tk5_ble_probe_b(void);           /* .lst @+0x16 */
extern uint32_t tk5_ble_xfer(uint32_t a, uint32_t b, uint32_t c);
extern void     tk5_ble_memset(void *p, uint32_t v, uint32_t n); /* @+0x4a */
extern uint32_t tk5_ble_fill(void);              /* .lst @+0x56 */
extern uint32_t tk5_ble_local(uint32_t a);       /* .lst @+0x6e */
extern uint32_t tk5_ble_post(void *pkt, uint32_t n, uint32_t z); /* @+0x7a */
extern uint32_t tk5_ble_copy(uint32_t dst, void *src, uint32_t n); /* @+0x9c */

void tk5_pwr_ble_teardown(void)
{
    volatile uint8_t *st = (volatile uint8_t *)(uintptr_t)0x38b0u;
    volatile uint16_t *ctr = (volatile uint16_t *)(uintptr_t)(0x38b0u + 78u);
    uint8_t pkt[32];
    uint32_t h;

    if (st[376] != 0)                            /* .lst 0xa–0xe */
        return;
    if (tk5_ble_probe_a() == 0 || tk5_ble_probe_b() == 0)
        return;

    h = (uint32_t)(*ctr);
    if ((h - 1u) >= 127u) {                      /* .lst 0x1c–0x24 */
        *ctr = 0;
        (void)tk5_ble_xfer(*(volatile uint32_t *)(uintptr_t)(0x38b0u + 348u), 0, 0);
        (void)tk5_ble_local(*(volatile uint32_t *)(uintptr_t)(0x38b0u + 348u));
    }

    tk5_ble_memset(pkt, 0, 20);
    *(uint16_t *)pkt = 0x1234u;                  /* .lst 0x4e–0x52 */
    (void)tk5_ble_fill();
    (void)tk5_ble_post(pkt, 28, 0);
    (void)tk5_ble_xfer(*(volatile uint32_t *)(uintptr_t)(0x38b0u + 348u),
                       (uint32_t)(*ctr) << 5, 0);
    (void)tk5_ble_copy(*(volatile uint32_t *)(uintptr_t)(0x38b0u + 348u), pkt, 32);
    (*ctr)++;                                    /* .lst 0xa0–0xa4 */
}

/* Device-side draft of FUN_01e05c84 (42B) — clear soft-power / sleep flags.
 * .lst: if b[0x38B0+228] call helper then clear; if b[0x3AB0+469] clear h[+468].
 * Helper declare-only. INCLUDE_ASM keep. */
extern void tk5_pwr_flag_clear_helper(void); /* .lst call @+0xe */

void tk5_pwr_soft_flag_clear(void)
{
    volatile uint8_t *b38 = (volatile uint8_t *)(uintptr_t)0x38b0u;
    volatile uint8_t *b3a = (volatile uint8_t *)(uintptr_t)0x3ab0u;
    volatile uint16_t *h3a = (volatile uint16_t *)(uintptr_t)(0x3ab0u + 468u);

    if (b38[228] != 0) {                         /* .lst 0x8–0xc */
        tk5_pwr_flag_clear_helper();
        b38[228] = 0;                            /* .lst 0x10–0x12 */
    }
    if (b3a[469] != 0)                           /* .lst 0x1c–0x20 */
        *h3a = 0;                                /* .lst 0x22–0x24 */
}

/* Device-side draft of FUN_01e05cde (42B) — MMIO bit5 @0x1E5100/+8.
 * .lst: if r0!=0 clear bit5 on [base+0] and [base+8]; else set bit5 on [+0],
 * clear bit5 on [+8], then tail-goto delay(250). Delay declare-only. */
extern void tk5_pwr_mmio_delay(uint32_t ms); /* .lst tail goto @+0x26 */

void tk5_pwr_mmio_bit5(uint32_t enable)
{
    volatile uint32_t *base = (volatile uint32_t *)(uintptr_t)0x1e5100u;
    uint32_t v;

    v = base[0];
    if (enable != 0) {                           /* .lst 0x8 */
        base[0] = v & ~32u;                      /* .lst 0xa–0xe */
        base[2] = base[2] & ~32u;                /* .lst 0x10–0x14 */
        return;
    }
    base[0] = v | 32u;                           /* .lst 0x18–0x1c */
    base[2] = base[2] & ~32u;                    /* .lst 0x1e–0x22 */
    tk5_pwr_mmio_delay(250u);                    /* .lst 0x24–0x26 */
}

void tk5_soft_poweroff_halt_cb(void)
{
    volatile uint8_t *gate = (volatile uint8_t *)(uintptr_t)0x3344u;
    volatile uint8_t *src  = (volatile uint8_t *)(uintptr_t)0x7020u;
    volatile uint8_t *dst  = (volatile uint8_t *)(uintptr_t)0x1a0fb0u;

    *gate = 0;                                 /* .lst 0x12 */
    dst[0] = src[55];                          /* .lst 0xc–0x1a */
    dst[1] = 0;
    dst[19] = 0;
    if (src[64])
        dst[19] = 1;                           /* .lst 0x20–0x28 */
    if (dst[19] || dst[1])
        dst[1] = 1;                            /* .lst 0x2a–0x34 */

    if (dst[19]) {
        for (;;)                               /* .lst 0x48–0x4c */
            tk5_rom_halt_b();
    }
    for (;;)                                   /* .lst 0x42–0x46 */
        tk5_rom_halt_a();
}

/* Device-side draft of FUN_01e00c9a (46B) — 0x38B0 halfword flag scan.
 * .lst: r1(i)=0 (@2); limit=(arg==0)?1:0 (@4 r2=1 / @6 B1 skips @8 r2=0);
 * base=0x38B0 (@0xa lit); ptr=(arg==0)?base+58:base (@0x10 r3=r4+58 = 0x38EA,
 * cross-ref wave108-force.txt; @0x16 r3=r4). Loop while i.s8<limit (@0x22 sx /
 * @0x24 ifs): h[ptr+i]!=0 → i++ (@0x1a load / @0x20) and re-test; zero-hit exits
 * with current i (@0x1e B4 → @0x2a epilogue). Loop exhausted without hit →
 * r1=255 (@0x28); return (int8_t)r1 (@0x2a sx byte).
 * Gate A stock_size=46 AUTHORITATIVE (units.json/report.json identical 46/46) —
 * fully inline, no outside helpers. MATCHING-C unrealistic → NON_MATCHING +
 * INCLUDE_ASM keep; do not flip units.json kind. */

int8_t tk5_pwr_halfword_flag_scan(uint32_t use_base)
{
    volatile uint16_t *ptr = (use_base == 0u)
        ? (volatile uint16_t *)(uintptr_t)(0x38b0u + 58u) /* .lst @0xa/@0x10: base+58 (=0x38EA; wave108-force.txt) */
        : (volatile uint16_t *)(uintptr_t)0x38b0u;        /* .lst @0x16: r3=r4 (base) */
    int8_t i = 0;                                         /* .lst @2: r1=0 — scan index/hit counter */
    int8_t limit = (use_base == 0u) ? 1 : 0;              /* .lst @4/@6-B1/@8: r2=(arg==0)?1:0 */

    for (; (int8_t)i < limit; i++) {                      /* .lst @0x22 sx / @0x24 ifs: i.s8 < limit */
        volatile uint16_t hw = ptr[i];                    /* .lst @0x1a: r0=h[ptr+i] (u) */
        if (hw != 0)                                      /* .lst @0x1e B4: zero-hit exits loop … */
            continue;                                     /* … nonzero → i++ (.lst @0x20 r1+=1), re-test */
        return (int8_t)i;                                 /* .lst @0x1e→@0x2a: return sign_extend(r1=i) */
    }
    return -1;                                            /* .lst @0x28: no hit → r1=255; @0x2a return (int8_t)r1 = -1 */
}

/* Device-side draft of FUN_01e0c81e (Gate A stock_size=46 AUTHORITATIVE) — power evt-table
 * bit scan → dispatch helper on match. .lst: prologue r2=lit 0x1E3881C (@0; = TK5_PWR_EVT_BASE_VA+4,
 * cursor), r0(i)=0 (@6), r3(mask)=1926=0x786 (@8 — bits {1,2,7,8,9,10}; WAVE63-FINDINGS.md cites
 * mask 0x786); @c prologue jumps to loop test (layout artifact — i=0 passes the first test
 * unconditionally; folded into the C for). Body @e: b = byte-load w/ stride-28 writeback
 * ("b[r2++=28]"; device entry stride 0x1c). @12: b != arg(r1) → i++ (@1e) and re-test. Match →
 * @16 r4 = mask >> i; @1a bit set → @26 r1=0; call rel −24430 from next-insn → FUN_01e068dc
 * VA 0x1E068DC (units.json row exists, kind=asm) then @2c epilogue return. @20: ifs (r0 <= 10) →
 * body else fall-through @24 epilogue (r0 unused — void). Gate A stock_size=46 AUTHORITATIVE —
 * no bytes invented past the window; helper outside Gate A = declare-only. MATCHING-C unrealistic
 * → NON_MATCHING + INCLUDE_ASM keep; do not flip units.json kind. */

/* Helper call target declare-only (rel −24430 measured from next-insn @+0x28 → VA 0x1E068DC =
 * FUN_01e068dc, "app_led_set" dispatch per power_events_fw.h header note / WAVE63-FINDINGS.md;
 * signature approximate — at call time r0=i (current index, untouched on match path), r1=0 set
 * @+0x26; callee body is outside the 46-byte Gate A window. Note: prep/task text cites VA
 * 0x1E068B0 (base+rel misread, −0x2C off); convention verified against FUN_01e07228.lst call
 * @0x6 rel −12434 → 0x1E041A0 = FUN_01e041a0 exactly — next-insn measurement confirmed.) */
extern void tk5_pwr_evt_dispatch(uint32_t idx, uint32_t on);

void tk5_pwr_evt_table_bit_scan(uint32_t id)
{
    volatile uint8_t *cursor = (volatile uint8_t *)(uintptr_t)0x01e3881cu; /* .lst @0: r2=lit 0x1E3881C (= TK5_PWR_EVT_BASE_VA+4) */
    const uint32_t mask = 1926u;                                            /* .lst @8: r3=0x786 — enabled-entry bit mask */
    uint32_t i = 0u;                                                        /* .lst @6: r0=0 — scan index (r0 unused as return) */

    for (;;) {                                /* body @e; loop test folded in (.lst @c prologue jump / @20 ifs) */
        uint8_t b = *cursor;                  /* .lst @e: r4=b[r2++=28] (u) — byte-load w/ stride-28 writeback */
        cursor += 28u;                        /* same insn advances the cursor one entry (stride 0x1c) */
        if (b == id && ((mask >> i) & 1u) != 0u) { /* .lst @12/@16/@1a: b==arg(r1) and mask bit i set */
            tk5_pwr_evt_dispatch(i, 0u);      /* .lst @26 r1=0; @28 call rel −24430 → FUN_01e068dc (declare-only) */
            return;                           /* .lst @2c: {pc,r4}=[sp++] epilogue — r0 unused */
        }
        i++;                                  /* .lst @1e: r0 += 1 (mismatch @12 or bit-clear @1a path) */
        if (i > 10u)                          /* .lst @20: ifs (r0 <= 10) → back to body @e; else epilogue */
            return;                           /* .lst @24: {pc,r4}=[sp++] — fall-through return, r0 unused */
    }
}

/* Device-side draft of FUN_01e05bec (Gate A stock_size=48 AUTHORITATIVE) — mask clear by shift.
 * .lst: r1=1; r4=1<<r0; r5=r4>>8; call ROM @0x2005860 (next-insn 0x1E05BEC+0xE+2096230);
 * csync; base=0x1A1850; b[base+9]=r5; b[base+8]=r4; clear bits in b[base+1]/b[base+0];
 * tail-goto ROM @0x2005864 (annot FUN+0x1FFC78). Helpers declare-only. INCLUDE_ASM keep. */
extern void tk5_pwr_rom_mask_sync_a(void);
extern void tk5_pwr_rom_mask_sync_b(void);

void tk5_pwr_mask_clear_by_shift(uint32_t bit_idx)
{
    uint32_t lo = 1u << bit_idx;                          /* .lst @2/@4: r1=1; r4=r1<<r0 */
    uint32_t hi = lo >> 8;                                /* .lst @8: r5=r4>>8 */
    volatile uint8_t *base;
    uint8_t t;

    tk5_pwr_rom_mask_sync_a();                            /* .lst @a: call → VA 0x2005860 */
    /* .lst @e: csync — host no-op */
    base = (volatile uint8_t *)(uintptr_t)0x1a1850u;      /* .lst @10: r0=lit 0x1A1850 */
    base[9] = (uint8_t)hi;                                /* .lst @16 */
    base[8] = (uint8_t)lo;                                /* .lst @18 */
    t = base[1];                                          /* .lst @1a */
    base[1] = (uint8_t)(t & ~(uint8_t)hi);                /* .lst @1c–@20 */
    t = base[0];                                          /* .lst @22 */
    base[0] = (uint8_t)(t & ~(uint8_t)lo);                /* .lst @24–@28 */
    tk5_pwr_rom_mask_sync_b();                            /* .lst @2c: tail goto → VA 0x2005864 */
}

/* Device-side draft of FUN_01e05c1c (Gate A stock_size=36 AUTHORITATIVE @0x1E05C1C) —
 * walk 12 slots at base 0x3AB0: table=[base+16]; for off=0..44 step 4 / idx++,
 * ptr=[table+off]; if b[ptr+4]==0 call mask-clear(idx.b0). Helper bare call at .lst
 * +0x18: next-insn 0x1E05C1C+0x18+2-74 = 0x1E05BEC → reuse deepened
 * tk5_pwr_mask_clear_by_shift (do not invent a second alias). INCLUDE_ASM keep. */
void tk5_pwr_slot_byte4_walk_05c1c(void)
{
    volatile uint32_t *base = (volatile uint32_t *)(uintptr_t)0x3ab0u; /* .lst @4: r5=lit 0x3AB0 */
    uint32_t idx = 0u;                                    /* .lst @2: r4=0 */
    uint32_t off = 0u;                                    /* .lst @a: r6=0 */

    do {
        uint32_t table = base[4];                         /* .lst @c: r0=[r5+16] */
        uint8_t *ptr = *(uint8_t **)(uintptr_t)(table + off); /* .lst @e: r0=[r0+r6] */
        uint8_t b = ptr[4];                               /* .lst @12: r0=b[r0+4] (u) */

        if (b == 0u)                                      /* .lst @14: if (r0!=0) skip call */
            tk5_pwr_mask_clear_by_shift((uint32_t)(uint8_t)idx); /* .lst @16/@18: r0=r4.b0; call → 0x1E05BEC */

        off += 4u;                                        /* .lst @1a: r6+=4 */
        idx += 1u;                                        /* .lst @1c: r4+=1 */
    } while (off != 48u);                                 /* .lst @1e: if (r6!=48) → @c */
}                                                         /* .lst @22: {pc,r6-r4}=[sp++] */

/* Device-side draft of FUN_01e05cae (Gate A stock_size=48 AUTHORITATIVE) — GPIO bit1 arm.
 * .lst: r4=lit 0x1E5000; if r0==0 → clear bit1 on [r4+0] and [r4+8] then return;
 * else call delay(200) @0x1E00E44, [r4+0]|=2, [r4+8]&=~2, epilogue then tail-goto
 * delay(100) @0x1E00E42. Helpers declare-only (00e44 units size 12; 00e42 no row).
 * WAVE71: 05d08 quiesce → 05cae(0). INCLUDE_ASM keep. */
extern void tk5_pwr_gpio_delay(uint32_t ms);
extern void tk5_pwr_gpio_delay_tail(uint32_t ms);

void tk5_pwr_gpio_bit1_arm(uint32_t on)
{
    volatile uint32_t *base = (volatile uint32_t *)(uintptr_t)0x1e5000u; /* .lst @2: r4=lit 0x1E5000 */

    if (on == 0u) {                                       /* .lst @8: if (r0==0) goto clear */
        base[0] = base[0] & ~2u;                          /* .lst @22–@26 */
        base[2] = base[2] & ~2u;                          /* .lst @28–@2c */
        return;                                           /* .lst @2e epilogue */
    }
    tk5_pwr_gpio_delay(200u);                             /* .lst @a r0=200; @c call → 0x1E00E44 */
    base[0] |= 2u;                                        /* .lst @10 */
    base[2] = base[2] & ~2u;                              /* .lst @14–@18 */
    tk5_pwr_gpio_delay_tail(100u);                        /* .lst @1a r0=100; @1c epilogue; @1e goto → 0x1E00E42 */
}

/* Device-side draft of FUN_01e0025c (Gate A stock_size=50 AUTHORITATIVE) — arm flag
 * bytes at @0x1A1894. Fully inline; INCLUDE_ASM keep. */
void tk5_pwr_flag_byte_arm(uint32_t mode)
{
    volatile uint8_t *base = (volatile uint8_t *)(uintptr_t)0x1a1894u; /* .lst +0x0: r1=lit 0x1A1894 */
    uint32_t cleared = (uint32_t)base[0] & 0xffffffe1u;               /* .lst +0x6..+0x8: & ~0x1e */

    if (mode == 0u) {                                                 /* .lst +0xc: if r0==0 */
        base[0] = (uint8_t)cleared;                                   /* .lst +0x1a */
        base[0] = (uint8_t)(base[0] | 32u);                           /* .lst +0x1c..+0x20 */
        base[0] = (uint8_t)(base[0] | 64u);                           /* .lst +0x22..+0x26 */
        base[9] = (uint8_t)(base[9] | 32u);                           /* .lst +0x28..+0x2e */
        return;
    }
    mode = ((mode << 1) & 0xffffe01eu) | cleared;                     /* .lst +0xe..+0x16 */
    base[0] = (uint8_t)mode;                                          /* .lst +0x2e store */
}

/* Declare-only: .lst +0x1c `98 f3` ROM call → VA 0x210413C (listing tag 30413c). */
void tk5_pwr_mode_slot_rom(void);

/* Device-side draft of FUN_01e02da8 (Gate A stock_size=50 AUTHORITATIVE) — mode
 * slot at @0x38B0+108. If mode matches stored tag: mode==1 may ROM-call then
 * store arg at +112 and clear tag; mode==2 clears tag; then optional cb at +128.
 * INCLUDE_ASM keep. */
void tk5_pwr_mode_slot_apply(uint32_t mode, uint32_t arg)
{
    volatile uint32_t *st = (volatile uint32_t *)(uintptr_t)0x38b0u; /* .lst +0x2: r5=lit 0x38B0 */
    void (*cb)(void);

    if (mode != st[27])                                               /* .lst +0x8..+0xc: [r5+108] */
        return;                                                       /* .lst +0x30 epilogue */
    if (mode == 2u) {                                                 /* .lst +0x10: ==2 → clear @22 */
        st[27] = 0u;                                                  /* .lst +0x22: [r5+108]=0 */
    } else if (mode == 1u) {                                          /* .lst +0x14: !=1 → skip to cb */
        if (st[29] != 0u) {                                           /* .lst +0x18..+0x1a: [r5+116]==0 → cb, no clear */
            tk5_pwr_mode_slot_rom();                                  /* .lst +0x1c: ROM @0x210413C */
            st[28] = arg;                                             /* .lst +0x20: [r5+112]=r4 */
            st[27] = 0u;                                              /* .lst +0x22 */
        }
    }
    cb = (void (*)(void))(uintptr_t)st[32];                           /* .lst +0x26: [r5+128] */
    if (cb != 0)                                                      /* .lst +0x2a */
        cb();                                                         /* .lst +0x2c..+0x2e: r0=0; call r1 */
}

/* Declare-only: .lst +0x2c `bf f3` call → VA 0x1E01DAC (FUN_01e01dac size 104). */
void tk5_pwr_e5_send6(uint32_t opcode, void *buf, uint32_t len, uint32_t flag);

/* Device-side draft of FUN_01e02d0a (Gate A stock_size=52 AUTHORITATIVE) — pack
 * r1(32)+r2(16) into 6 stack bytes and call helper(0xE5, buf, 6, 1).
 * INCLUDE_ASM keep. */
void tk5_pwr_e5_pack6_call(uint32_t w32, uint32_t w16)
{
    uint8_t buf[6];

    buf[0] = (uint8_t)(w32 >> 24);                                    /* .lst +0x4..+0x6 */
    buf[1] = (uint8_t)(w32 >> 16);                                    /* .lst +0xa..+0xc */
    buf[2] = (uint8_t)(w32 >> 8);                                     /* .lst +0x10..+0x12 */
    buf[3] = (uint8_t)w32;                                            /* .lst +0x16 */
    buf[4] = (uint8_t)(w16 >> 8);                                     /* .lst +0x1a..+0x1c */
    buf[5] = (uint8_t)w16;                                            /* .lst +0x20 */
    tk5_pwr_e5_send6(229u, buf, 6u, 1u);                              /* .lst +0x26..+0x2c → VA 0x1E01DAC */
}

/* Declare-only helpers for FUN_01e0e644 — all five call targets are outside Gate A
 * (stock_size=48 AUTHORITATIVE), so declare-only local prototypes per prep note;
 * do NOT #include led_fw.h / settime_fw.h. 0591a/0b20c signatures match the existing
 * named drafts tk5_led_pwm_stop (led_fw.h) / tk5_settime_half_flag_quiesce
 * (settime_fw.h) — cite-only, no edits to those files. */
extern uint32_t tk5_pwr_probe_gate(void);        /* .lst +0x2 `80 f3` tag 0x3784: next-insn = call_site+4 → VA 0x1E11DCE (no units row; returns r0 tested at +0x6) */
extern void     tk5_led_pwm_stop_decl(void);     /* .lst +0x8 `bf f3` −36150: next-insn → VA 0x1E0591A = FUN_01e0591a size 46 (matches named draft tk5_led_pwm_stop, led_fw.h) */
extern void     tk5_settime_quiesce_decl(void);  /* .lst +0xc `bf f3` −13384: next-insn → VA 0x1E0B20C = FUN_01e0b20c size 46 (matches named draft tk5_settime_half_flag_quiesce, settime_fw.h) */
extern void     tk5_pwr_slot_helper_decl(void);  /* .lst +0x1c `81 f3` tag 0x2454C: next-insn → VA 0x1E32BB0 (declare-only) */
/* Device-side NON_MATCHING draft of FUN_01e0a578 (Gate A stock_size=38 @ 0x1E0A578 AUTHORITATIVE) —
 * clear bits of half @0x38B0+70 via mask r0, then set b[@0x38B0+304] = ((cleared&0xFFFF)==0). Fully
 * inline closed rts. INCLUDE_ASM keep. Name kept from prior declare-only (caller used r0=4096). */
void tk5_pwr_delay4096_decl(uint32_t mask)
{
    volatile uint16_t *half = (volatile uint16_t *)(uintptr_t)(0x38b0u + 70u); /* .lst +0x0/+0x6: r1=0x38B0; h[r1+70] */
    uint32_t r2;
    uint32_t flag;

    r2 = (uint32_t)*half;                            /* .lst +0x6: r2 = h[r1+70] (u) */
    r2 = r2 & ~mask;                                 /* .lst +0xa: r2 = r2 & ~r0 */
    *half = (uint16_t)r2;                            /* .lst +0xe: h[r1+70]=r2 */
    flag = ((r2 & 0xffffu) == 0u) ? 1u : 0u;         /* .lst +0x12..+0x1e: r3=0xFFFF; r0=1; if ((r2&r3)==0) keep 1 else r0=0 */
    *(volatile uint8_t *)(uintptr_t)(0x38b0u + 304u) = (uint8_t)flag; /* .lst +0x20: b[r1+304]=r0 */
}

/* Device-side draft of FUN_01e0e644 (Gate A stock_size=48 AUTHORITATIVE) — power
 * slot-clear leaf at @0x38B0+420. .lst: push {rets,r4}; probe call → if ret==0 skip to
 * epilogue; two quiesce calls; r4=0x38B0; if [r4+420]!=0 → slot helper then [r4+420]=0;
 * r0=4096 → mask-clear call; pop. Next-insn PC-relative AUTHORITATIVE — no bytes invented past
 * the window. MATCHING-C unrealistic → NON_MATCHING + INCLUDE_ASM keep; do not flip
 * units.json kind. */
void tk5_pwr_slot420_clear_if_probe(void)
{
    volatile uint32_t *slot;

    if (tk5_pwr_probe_gate() == 0u) return;        /* .lst +0x2 call probe → VA 0x1E11DCE; +0x6: if (r0==0) → epilogue @+0x2e */
    tk5_led_pwm_stop_decl();                     /* .lst +0x8: → VA 0x1E0591A (declare-only) */
    tk5_settime_quiesce_decl();                  /* .lst +0xc: → VA 0x1E0B20C (declare-only) */

    slot = (volatile uint32_t *)(uintptr_t)(0x38b0u + 420u);   /* .lst +0x10/+0x16: r4=0x38B0; [r4+420] */
    if (*slot != 0u) {                               /* .lst +0x1a: if (r0==0) skip to +0x26 */
        tk5_pwr_slot_helper_decl();                  /* .lst +0x1c: → VA 0x1E32BB0 (declare-only) */
        *slot = 0u;                                  /* .lst +0x20/+0x22: [r4+420]=0 */
    }

    tk5_pwr_delay4096_decl(4096u);                   /* .lst +0x26/+0x2a: r0=4096 → VA 0x1E0A578 (deepened) */
}                                                   /* .lst +0x2e: {pc,r4}=[sp++] epilogue */

/* Declare-only ROM helpers for FUN_01e01e62 — `98 f3` tags → ROM VA 0x1E00000+tag. */
extern void tk5_pwr_rom_lock_32f4(void *slot);   /* .lst +0x12 → VA 0x2104FC2 */
extern void tk5_pwr_rom_unlock_32f4(void *slot); /* .lst +0x30 → VA 0x2104FC6 */

/* Device-side draft of FUN_01e01e62 (Gate A stock_size=56 AUTHORITATIVE) — ROM-locked
 * byte feed to absolute mailbox @0x1E3500. Lock/unlock declare-only; loop stores each
 * src byte to the same absolute address (no dst advance). INCLUDE_ASM keep. */
uint32_t tk5_pwr_rom_locked_byte_feed(const uint8_t *src, uint32_t len)
{
    void *lock = (void *)(uintptr_t)0x32F4u;              /* .lst +0x6: r4=0x32F4 */
    volatile uint8_t *mbox = (volatile uint8_t *)(uintptr_t)0x1E3500u; /* .lst +0x16 */

    tk5_pwr_rom_lock_32f4(lock);                          /* .lst +0x12: ROM @0x2104FC2 */
    *(volatile uint32_t *)(uintptr_t)(0x1E3500u + 4u) = 0u; /* .lst +0x1c: [0x1E3500+4]=0 */

    if (len != 0u) {                                      /* .lst +0x1e: if (r5==0) skip */
        do {
            *mbox = *src++;                               /* .lst +0x20/+0x26: b[r6++]; [0x1E3500]=r1 */
            len--;                                        /* .lst +0x24 */
        } while (len != 0u);                              /* .lst +0x28 */
    }

    /* .lst +0x2a: csync — host model: no-op */
    {
        uint32_t hi = *(volatile uint32_t *)(uintptr_t)(0x1E3500u + 4u); /* .lst +0x2c */
        tk5_pwr_rom_unlock_32f4(lock);                    /* .lst +0x30: ROM @0x2104FC6 */
        return hi & 0xffffu;                              /* .lst +0x34: r0=r5.l */
    }
}

/* Device-side draft of FUN_01e033e6 (Gate A stock_size=56 AUTHORITATIVE) — opcode-gated
 * 16-byte stack buffer fill via ROM copy then helper. `98 f3` → ROM VA 0x1E00000+tag;
 * `82 f3` next=call_site+4+unsigned tag → VA 0x1E43F6A (no units row). INCLUDE_ASM keep. */
void tk5_pwr_opcode_copy16_then(uint32_t opcode)
{
    uint8_t buf[32];                                      /* .lst +0x2: sp += -32 */
    void *dst;
    const void *src;

    if (opcode == 0x40000Au) {                            /* .lst +0x4/+0xa: r1=0x40000A; if (r0==r1) */
        dst = buf;                                        /* .lst +0x1e: r4 = sp + 0 */
        src = (const void *)(uintptr_t)0x1E381A0u;        /* .lst +0x20: r1 = 0x1E381A0 */
    } else if (opcode == 0x400008u) {                     /* .lst +0xe/+0x10: r1+=-2; if (r0!=r1) → epilogue */
        dst = buf + 16;                                   /* .lst +0x14: r4 = sp + 16 */
        src = (const void *)(uintptr_t)0x1E38190u;        /* .lst +0x16: r1 = 0x1E38190 */
    } else {
        return;                                           /* .lst +0x34 epilogue early */
    }

    tk5_pwr_rom_copy16(dst, src, 16u);                    /* .lst +0x26/+0x28/+0x2a: r2=16; r0=r4; ROM @0x2103AFE */
    tk5_pwr_call_43f6a(dst);                              /* .lst +0x2e/+0x30: r0=r4; call → VA 0x1E43F6A */
}

/* Device-side draft of FUN_01e03842 (Gate A stock_size=56 AUTHORITATIVE) — stack probe
 * then ROM fill @0xC1C then pack-call. `81 f3` → @0x1E41A94; `98 f3` ROM → @0x21036B6;
 * `81 f3` → @0x1E352FA. INCLUDE_ASM keep. */
void tk5_pwr_stack_probe_rom_pack(void)
{
    uint8_t buf[40];                                      /* .lst +0x2: sp += -40 */
    uint8_t b34;
    uint8_t b35;

    tk5_pwr_call_41a94(buf + 34);                         /* .lst +0x4/+0x6: r0=sp+34 → @0x1E41A94 */
    tk5_pwr_rom_fill_c1c(buf + 5, 0xC1Cu);                /* .lst +0xa..+0x14: r1=0xC1C; r4=sp+5; ROM @0x21036B6 */
    b35 = buf[35];                                        /* .lst +0x18: r3 = b[sp+35] */
    b34 = buf[34];                                        /* .lst +0x1c: r2 = b[sp+34] */
    tk5_pwr_call_352fa(0x42EAu,                           /* .lst +0x20: r0 = 0x42EA */
                       (const void *)(uintptr_t)0x1E3647Eu, /* .lst +0x26: r1 = 0x1E3647E */
                       (uint32_t)(uintptr_t)(buf + 5),    /* .lst +0x2e: r2 = r4 */
                       (uint32_t)b35,                     /* .lst +0x18 live-in r3 */
                       (uint32_t)b34);                    /* .lst +0x2c: [sp] = r2(=b34) */
}

/* Device-side NON_MATCHING draft of FUN_01e09e26 (Gate A stock_size=38 AUTHORITATIVE @0x1E09E26) —
 * I2C/pad flag arm (up) — inverse sibling of tk5_pwr_i2c_down (07016). If b[0x38B0+224]!=0
 * return 1; else ROM(0x4150) @0x20FCFF6 (≠07016 ROM @0x20FFE0A), call_09de0(0) (≠07016 local
 * @0x1E06FE2), set flag=1, return 1. INCLUDE_ASM keep; units.json kind not flipped. */
extern void tk5_pwr_i2c_rom_up(uint32_t a0);   /* .lst +0x14 97 f3 tag 2FCFF6 → ROM VA 0x20FCFF6 */
extern void tk5_pwr_call_09de0(uint32_t z);    /* .lst +0x1a bare → VA 0x1E09DE0 (gap; declare-only) */

uint32_t tk5_pwr_i2c_up(void)
{
    volatile uint8_t *st = (volatile uint8_t *)(uintptr_t)0x38b0u; /* .lst +0x2: r4=0x38B0 */

    if (st[224] != 0u)                                     /* .lst +0x8/+0xc: b[r4+224]; if !=0 → ret1 */
        return 1u;                                         /* .lst +0x22: r0=1 */

    tk5_pwr_i2c_rom_up(0x4150u);                           /* .lst +0xe/+0x14: r0=0x4150; ROM @0x20FCFF6 */
    tk5_pwr_call_09de0(0u);                                /* .lst +0x18/+0x1a: r0=0; call → VA 0x1E09DE0 */
    st[224] = 1u;                                          /* .lst +0x1c/+0x1e: r0=1; b[r4+224]=r0 */
    return 1u;                                             /* .lst +0x22 path / fallthrough r0=1 */
}

/* Device-side draft of FUN_01e00abc (Gate A stock_size=18 AUTHORITATIVE @0x1E00ABC) —
 * absolute lit word mirror: r0=[0x5610]; [0x24D0]=r0; rts. Fully inline zero-call;
 * next-insn N/A. Tick source @0x5610 (WAVE59); dest @0x24D0. void(void): r0 ends as
 * loaded word but rts without live-out return contract. INCLUDE_ASM keep. */
void tk5_pwr_word_mirror_00abc(void)
{
    volatile uint32_t *src = (volatile uint32_t *)(uintptr_t)0x5610u; /* .lst +0x0: r0=lit 0x5610 */
    volatile uint32_t *dst = (volatile uint32_t *)(uintptr_t)0x24d0u; /* .lst +0x8: r1=lit 0x24D0 */
    uint32_t w;

    w = *src;                                               /* .lst +0x6: r0 = [r0+0] */
    *dst = w;                                               /* .lst +0xe: [r1+0] = r0 */
                                                            /* .lst +0x10: rts */
}

/* Device-side NON_MATCHING draft of FUN_01e2d414 (Gate A stock_size=12 AUTHORITATIVE @0x1E2D414) —
 * obj link fill: [obj+0]=0; [obj+4]=src; [obj+8]=*src; rts. Fully inline zero-call.
 * Arity: r0=obj, r1=src (both live-in). INCLUDE_ASM keep; units.json kind not flipped. */
void tk5_pwr_obj_link_2d414(uint32_t *obj, uint32_t *src)
{
    uint32_t v;

    obj[0] = 0u;                                            /* .lst +0x0: [r0+0]=0 */
    obj[1] = (uint32_t)(uintptr_t)src;                      /* .lst +0x4: [r0+4]=r1 */
    v = src[0];                                             /* .lst +0x6: r1=[r1+0] */
    obj[2] = v;                                             /* .lst +0x8: [r0+8]=r1 */
                                                            /* .lst +0xa: rts */
}

/* Device-side draft of FUN_01e0f01c (Gate A stock_size=18 AUTHORITATIVE @0x1E0F01C) —
 * set bits of word @0x38B0+312 via mask r0: [base+312] = [base+312] | mask; rts.
 * Fully inline zero-call; next-insn N/A. Absolute lit+off (0x38B0+312=0x39E8), not
 * pointer chase. Inverse of tk5_pwr_mask_clear_f068. void(uint32_t): r0 is live-in
 * mask; ORed word sits in r0 at rts but callers/Ghidra treat as void (no live-out
 * return contract). INCLUDE_ASM keep. */
void tk5_pwr_mask_or_f01c(uint32_t mask)
{
    volatile uint32_t *slot = (volatile uint32_t *)(uintptr_t)(0x38b0u + 312u); /* .lst +0x0/+0x6: r1=0x38B0; [r1+312] */

    *slot = *slot | mask;                                   /* .lst +0x6..+0xc: r2=[r1+312]; r0|=r2; [r1+312]=r0 */
                                                            /* .lst +0x10: rts */
}

/* Device-side draft of FUN_01e0f068 (Gate A stock_size=20 AUTHORITATIVE @0x1E0F068) —
 * clear bits of word @0x38B0+312 via mask r0: [base+312] = [base+312] & ~mask; rts.
 * Fully inline zero-call; next-insn N/A. Absolute lit+off (0x38B0+312=0x39E8), not
 * pointer chase. void(uint32_t): r0 is live-in mask; cleared word sits in r0 at rts
 * but callers/Ghidra treat as void (no live-out return contract). INCLUDE_ASM keep. */
void tk5_pwr_mask_clear_f068(uint32_t mask)
{
    volatile uint32_t *slot = (volatile uint32_t *)(uintptr_t)(0x38b0u + 312u); /* .lst +0x0/+0x6: r1=0x38B0; [r1+312] */

    *slot = *slot & ~mask;                                  /* .lst +0x6..+0xe: r2=[r1+312]; r0=r2&~r0; [r1+312]=r0 */
                                                            /* .lst +0x12: rts */
}

/* Device-side draft of FUN_01e069b4 (Gate A stock_size=18 AUTHORITATIVE @0x1E069B4) —
 * conditional byte store at sleep/obj base 0x3AB0: if b[+469]==0 rts; else b[+468]=r0.
 * Fully inline zero-call; next-insn N/A. Absolute lit+off (0x3AB0+469=0x3C85 gate,
 * +468=0x3C84 stash) — not pointer chase. Related clear path: tk5_pwr_soft_flag_clear
 * (05c84) zeros h[+468] when gate set. Arity void(uint32_t v): r0 live-in at entry
 * (callers pass 1); byte store truncates. INCLUDE_ASM keep. */
void tk5_pwr_obj_cond_store_69b4(uint32_t v)
{
    volatile uint8_t *base = (volatile uint8_t *)(uintptr_t)0x3ab0u; /* .lst +0x0: r1=lit 0x3AB0 */

    if (base[469] == 0u)                                    /* .lst +0x6/+0xa: r2=b[r1+469]; if ==0 → rts */
        return;                                             /* .lst +0x10: rts */
    base[468] = (uint8_t)v;                                 /* .lst +0xc: b[r1+468]=r0 */
                                                            /* .lst +0x10: rts */
}

/* Device-side NON_MATCHING draft of FUN_01e004c8 (Gate A stock_size=34 AUTHORITATIVE @0x1E004C8) —
 * early-out if b[0x840]==r0 (u8 load vs full r0); else b[0x840]=r0 and RMW b[0x1A181A]:
 * keep low nibble, insert(r0,p:4,l:8), byte-store (high nibble of insert lost).
 * Fully inline zero-call; closed rts @+0x20. Absolute lits — not pointer chase.
 * Arity void(uint32_t v): r0 live-in. INCLUDE_ASM keep; units.json kind not flipped. */
void tk5_pwr_byte_clear_rmw_04c8(uint32_t v)
{
    volatile uint8_t *p840 = (volatile uint8_t *)(uintptr_t)0x840u; /* .lst +0x0: r1=lit 0x840 */
    volatile uint8_t *p;
    uint32_t r2;

    if ((uint32_t)*p840 == v)                               /* .lst +0x6/+0x8: r2=b[r1](u); if (r2==r0) → rts */
        return;                                             /* .lst +0x20: rts */
    *p840 = (uint8_t)v;                                     /* .lst +0xc: b[r1+0]=r0 */

    p = (volatile uint8_t *)(uintptr_t)0x1a181au;           /* .lst +0xe: r1=lit 0x1A181A */
    r2 = (uint32_t)*p & 15u;                                /* .lst +0x14/+0x16: r2=b[r1](u); r2&=15 */
    r2 = (r2 & ~0xff0u) | ((v & 0xffu) << 4);               /* .lst +0x1a: r2 <= insert(r0, p:4, l:8) */
    *p = (uint8_t)r2;                                       /* .lst +0x1e: b[r1+0]=r2 (byte trunc) */
                                                            /* .lst +0x20: rts */
}

/* Device-side NON_MATCHING draft of FUN_01e41a9a (Gate A stock_size=24 AUTHORITATIVE @0x1E41A9A) —
 * absolute word pair store at lit 0x161C: [base+4]=0x3DBFF807 then [base+0]=0xFFFBFFFF; rts.
 * Fully inline zero-call; next-insn N/A. Immediates from insn bytes / listing decimal
 * (1035991047 / 4294705151) — reloc angle comments are −1. Absolute lit, not pointer chase.
 * Arity void(void). INCLUDE_ASM keep; units.json kind not flipped. */
void tk5_pwr_word_pair_store_41a9a(void)
{
    volatile uint32_t *base = (volatile uint32_t *)(uintptr_t)0x161Cu; /* .lst +0x0: r0=lit 5660=0x161C */

    base[1] = 0x3dbff807u;                                  /* .lst +0x6/+0xc: r1=1035991047; [r0+4]=r1 */
    base[0] = 0xfffbffffu;                                  /* .lst +0xe/+0x14: r1=4294705151; [r0+0]=r1 */
                                                            /* .lst +0x16: rts */
}

/* Device-side NON_MATCHING draft of FUN_01e1584c (Gate A stock_size=20 AUTHORITATIVE @0x1E1584C) —
 * fill n bytes at dst from absolute word source @0x1E3B00. Fully inline zero-call; closed rts.
 * Source pointer r2 does NOT advance — each iter reloads [0x1E3B00] and stores low byte to *dst++.
 * Arity void(uint8_t *dst, uint32_t n): r0=dst, r1=n. INCLUDE_ASM keep; units.json kind not flipped. */
void tk5_pwr_fill_from_3b00(uint8_t *dst, uint32_t n)
{
    volatile uint32_t *src = (volatile uint32_t *)(uintptr_t)0x1E3B00u; /* .lst +0x2: r2=lit 0x1E3B00 */
    uint32_t w;

    if (n == 0u)                                            /* .lst +0x0: if (r1==0) → rts */
        return;                                             /* .lst +0x12: rts */
    do {
        w = *src;                                           /* .lst +0x8: r3=[r2+0] — r2 fixed */
        *dst++ = (uint8_t)w;                                /* .lst +0xa: b[r0 ++= 1]=r3 */
        n--;                                                /* .lst +0xe: --r1 */
    } while (n != 0u);                                      /* .lst +0xe: if (--r1!=0) goto +0x8 */
                                                            /* .lst +0x12: rts */
}

/* Device-side NON_MATCHING draft of FUN_01e03924 (Gate A stock_size=116 AUTHORITATIVE @0x1E03924) —
 * day-scale year/month peel: r2 year_idx from 0; year=(idx.b0)+2000; Gregorian leap via
 * (year&3)==0 AND (year%100)!=0, OR (year%400)==0 → 366 else 365; while days.l >= year_len
 * subtract and idx++. Store year half at out+0; month table leap @0x1E3910B (insn bytes
 * c2 ff 0b 91 e3 01) / non-leap @0x1E39118; index from 1; store month @out+2, day=remain+1
 * @out+3. Fully inline zero-call; closed {pc,r9-r4}@+0x72. Returns day in r0.
 * INCLUDE_ASM keep; units.json kind not flipped. */
uint32_t tk5_pwr_loop_scale_3924(uint32_t days, uint16_t *out)
{
    uint32_t year_idx = 0u;                                 /* .lst +0x2: r2=0 */
    uint32_t year;                                          /* r5 */
    uint32_t leap;                                          /* r6 */
    uint32_t ylen;                                          /* r7 */
    uint32_t rem;                                           /* r0.l / r6 in month loop */
    uint32_t month;                                         /* r3 */
    uint32_t mdays;                                         /* r5 month-loop */
    uint32_t rem_save;                                      /* r4 */
    const volatile uint8_t *table;                          /* r2 month-loop */
    uint32_t f4;                                            /* r7 mid year */
    uint32_t f100;                                          /* r3 mid year */

                                                            /* .lst +0x4/+0x6: r8=100; r9=400; goto +0x10 */
    for (;;) {
        year = (year_idx & 0xffu) + 2000u;                  /* .lst +0x10/+0x12: r3=r2.b0; r5=r3+2000 */
        f4 = 1u;                                            /* .lst +0x18: r7=1 */
        if ((year & 3u) != 0u)                              /* .lst +0x1a: if ((r5&3)==0) goto +0x22 */
            f4 = 0u;                                        /* .lst +0x20: r7=0 */
        rem = year % 100u;                                  /* .lst +0x22: r4=r5%r8 */
        f100 = 1u;                                          /* .lst +0x26: r3=1 */
        if (rem == 0u)                                      /* .lst +0x28: if (r4!=0) goto +0x2c */
            f100 = 0u;                                      /* .lst +0x2a: r3=0 */
        f4 &= f100;                                         /* .lst +0x2c: r7&=r3 */
        rem = year % 400u;                                  /* .lst +0x2e: r3=r5%r9 */
        leap = 1u;                                          /* .lst +0x16: r6=1 (set early; cleared below) */
        if (rem != 0u)                                      /* .lst +0x32: if (r3==0) goto +0x36 */
            leap = 0u;                                      /* .lst +0x34: r6=0 */
        leap |= f4;                                         /* .lst +0x36: r6|=r7 */
        ylen = 366u;                                        /* .lst +0x38: r7=366 */
        if (leap == 0u)                                     /* .lst +0x3c: if (r6!=0) goto +0x40 */
            ylen -= 1u;                                     /* .lst +0x3e: r7+=-1 → 365 */
        rem = days & 0xffffu;                               /* .lst +0x40: r3=r0.l */
        if (rem < ylen)                                     /* .lst +0x42: if (r3>=r7) goto +0xc */
            break;
        days = days - ylen;                                 /* .lst +0xc: r0=r0-r7 */
        year_idx += 1u;                                     /* .lst +0xe: r2+=1 */
    }

    out[0] = (uint16_t)year;                                /* .lst +0x46: h[r1+0]=r5 */

    if (leap != 0u)                                         /* .lst +0x48: if (r6!=0) goto +0x52 */
        table = (const volatile uint8_t *)(uintptr_t)0x1E3910Bu; /* .lst +0x52: r2=0x1E3910B */
    else
        table = (const volatile uint8_t *)(uintptr_t)0x1E39118u; /* .lst +0x4a: r2=0x1E39118 */

    month = 0u;                                             /* .lst +0x58: r3=0 */
    do {
        month += 1u;                                        /* .lst +0x5a: r3+=1 */
        mdays = (uint32_t)table[month & 0xffu];             /* .lst +0x5c/+0x5e: r4=r3.b0; r5=b[r2+r4] */
        rem_save = days;                                    /* .lst +0x62: r4=r0 */
        rem = rem_save & 0xffffu;                           /* .lst +0x64: r6=r4.l */
        days = rem_save - mdays;                            /* .lst +0x66: r0=r4-r5 */
    } while (rem >= mdays);                                 /* .lst +0x68: if (r6>=r5) goto +0x5a */

    ((uint8_t *)out)[2] = (uint8_t)month;                   /* .lst +0x6c: b[r1+2]=r3 */
    days = rem_save + 1u;                                   /* .lst +0x6e: r0=r4+1 */
    ((uint8_t *)out)[3] = (uint8_t)days;                    /* .lst +0x70: b[r1+3]=r0 */
    return days;                                            /* .lst +0x72: {pc,r9-r4}=[sp++] */
}
