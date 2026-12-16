/* NON_MATCHING — algo descriptor + registry bit ops.
 *
 * Cite-only deepening (2026-12-14):
 * - methods-data / poison FSM ban (algo_fw.h); never ForceDecomp 0x1e22a78–0x1e23b2e.
 * - Flash vehicle = packer-valid CDN UFW (BOOT-PATH.md), not smoke ELF.
 */
#include "algo_fw.h"

#include <string.h>

static uint32_t le32(const uint8_t *p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

int tk5_algo_desc_parse(tk5_algo_desc_t *out, const uint8_t *raw, size_t n)
{
    if (!out || !raw || n < TK5_ALGO_DESC_BYTES)
        return 0;
    memset(out, 0, sizeof(*out));
    out->methods_va = le32(raw + 0x00);
    out->field_04 = le32(raw + 0x04);
    out->field_08 = le32(raw + 0x08);
    out->evt_fn = le32(raw + 0x0c);
    out->field_10 = le32(raw + 0x10);
    out->field_14 = le32(raw + 0x14);
    out->field_18 = le32(raw + 0x18);
    out->field_1c = le32(raw + 0x1c);
    out->pad_20 = le32(raw + 0x20);
    out->pad_24 = le32(raw + 0x24);
    out->fn_28 = le32(raw + 0x28);
    out->fn_2c = le32(raw + 0x2c);
    out->fn_30 = le32(raw + 0x30);
    out->fn_34 = le32(raw + 0x34);
    out->fn_38 = le32(raw + 0x38);
    out->pad_3c = le32(raw + 0x3c);
    out->pad_40 = le32(raw + 0x40);
    out->tick_fn = le32(raw + 0x44);
    out->field_48 = le32(raw + 0x48);
    out->field_4c = le32(raw + 0x4c);
    return 1;
}

int tk5_algo_desc_stock_ok(const tk5_algo_desc_t *d)
{
    if (!d)
        return 0;
    return d->methods_va == TK5_ALGO_METHODS_VA &&
           d->field_04 == 0x844u &&
           d->evt_fn == TK5_ALGO_DESC_FN_EVT &&
           d->fn_28 == TK5_ALGO_DESC_FN_0X28 &&
           d->fn_2c == TK5_ALGO_DESC_FN_0X2C &&
           d->fn_30 == TK5_ALGO_DESC_FN_0X30 &&
           d->fn_34 == TK5_ALGO_DESC_FN_0X34 &&
           d->fn_38 == TK5_ALGO_DESC_FN_0X38 &&
           d->tick_fn == TK5_ALGO_DESC_FN_TICK;
}

uint32_t tk5_algo_fn_28(int probe_ok)
{
    return probe_ok ? 9u : 0u;
}

uint32_t tk5_algo_fn_2c(void)
{
    return 9u;
}

uint32_t tk5_algo_fn_34(void)
{
    return 0u;
}

uint32_t tk5_algo_fn_38(void)
{
    return 0u;
}

uint32_t tk5_algo_tick_cache(uint32_t cached, uint32_t sample)
{
    return sample ? sample : cached;
}

int tk5_algo_evt_known(uint32_t cls)
{
    return cls == TK5_ALGO_EVT_STEPS || cls == TK5_ALGO_EVT_SLEEP ||
           cls == TK5_ALGO_EVT_BLE_FRAME || cls == TK5_ALGO_EVT_ACT_STATE ||
           cls == TK5_ALGO_EVT_IMU_ID;
}

uint32_t tk5_algo_enable_bits(uint32_t current, uint32_t mask)
{
    return current | mask;
}

uint32_t tk5_algo_disable_bits(uint32_t current, uint32_t mask)
{
    return current ^ (current & mask); /* XOR-clear, same as stock */
}

int tk5_algo_slot_valid(uint32_t slot)
{
    return slot < TK5_ALGO_SLOT_MAX;
}

/* Declare-only: .lst call rel −4872 → VA 0x1E15BF4 (outside Gate A). */
uint32_t tk5_algo_temp_alloc(uint32_t nbytes);
/* Declare-only: .lst call +0x2EFFE8 ROM-range (outside Gate A). */
void tk5_algo_temp_body(void *obj, uint32_t nbytes);
/* Declare-only: .lst call rel −4938 → VA 0x1E15BB2 (outside Gate A). */
void tk5_algo_temp_release(void *obj);

/* Device-side draft of FUN_01e16efc (Gate A 40) — scoped temp around obj.
 * .lst: null-obj→0; alloc(nbytes); if 0→0; body(obj,nbytes); release(obj); return alloc.
 * INCLUDE_ASM keep; units.json not flipped. */
uint32_t tk5_algo_temp_scoped(void *obj, uint32_t nbytes)
{
    uint32_t handle;

    if (obj == 0)                                          /* .lst if (r4 == 0) */
        return 0;
    handle = tk5_algo_temp_alloc(nbytes);                  /* .lst r0=r5; call alloc */
    if (handle == 0)                                       /* .lst if (r7 == 0) */
        return 0;
    tk5_algo_temp_body(obj, nbytes);                       /* .lst r1=obj r2=nbytes; ROM */
    tk5_algo_temp_release(obj);                            /* .lst r0=obj; call release */
    return handle;                                         /* .lst r0=r7 */
}

/* Device-side draft of FUN_01e182ec (Gate A 44) — reset algo buffer obj.
 * .lst: null→ret; zero [obj+4] word array for count [obj+36]; clear +40/+0/+32;
 *       store 0xBF800000 (−1.0f) at +8/+12. INCLUDE_ASM keep. */
void tk5_algo_buf_reset(void *obj)
{
    volatile uint32_t *o = (volatile uint32_t *)obj;
    uint32_t n;
    uint32_t i;
    volatile uint32_t *arr;

    if (obj == 0)                                          /* .lst if (r0 == 0) */
        return;
    n = o[9];                                              /* .lst r1 = [r0+36] */
    arr = (volatile uint32_t *)(uintptr_t)o[1];            /* .lst [r0+4] base */
    i = 0;
    while (n != 0) {                                       /* .lst if (r1 != 0) loop */
        arr[i] = 0u;                                       /* .lst [r4+r3]=0 */
        n -= 1u;
        i += 1u;                                           /* .lst r3 += 4 → word idx */
    }
    o[10] = 0u;                                            /* .lst [r0+40]=0 */
    o[0] = 0u;                                             /* .lst [r0+0]=0 */
    o[8] = 0u;                                             /* .lst [r0+32]=0 */
    o[2] = 0xBF800000u;                                    /* .lst [r0+8]=−1.0f */
    o[3] = 0xBF800000u;                                    /* .lst [r0+12]=−1.0f */
}

/* Declare-only helpers for tk5_algo_range_apply (bodies outside this Gate A unit → declare-only):
 * get: .lst +0x20 call rel −354, next-insn PC-relative → VA 0x1E16418 (FUN_01e16418 size 68 in units.json).
 *      Naive base+rel would mis-resolve to 0x1E163F6; the next-insn rule is AUTHORITATIVE:
 *      0x1E16558 + 0x22 (next insn) − 354 = 0x1E16418.
 * put: .lst +0x2e tail-goto rel −108, next-insn PC-relative → VA 0x1E1651C (FUN_01e1651c size 60 in units.json).
 *      Naive base+rel would mis-resolve to 0x1E164EC; AUTHORITATIVE: 0x1E16558 + 0x30 − 108 = 0x1E1651C. */
uint32_t tk5_algo_range_get(uint32_t key);
uint32_t tk5_algo_range_put(uint32_t key, uint32_t val);

/* Device-side NON_MATCHING draft of FUN_01e16558 (Gate A stock_size=48 AUTHORITATIVE) —
 * bitfield range-insert leaf, callee of tk5_algo_range_triple (triple's .lst calls rel −140/−152 +
 * tail-goto rel −166 all resolve to this VA; func_rel −124, PC-next-relative disp).
 * .lst: prologue [--sp]={rets,r6-r4}; r4=r0=key saved (+0x2); width=(1−lo)+hi unsigned-wrap (+0x4/+0x8);
 *       r2=1; span=(1<<width)−1 (+0xa..+0x10); bits=span&r3 VALUE (+0x12 — stock ANDs r3 as a value,
 *       not a pointer); insert=bits<<lo (+0x16); clear=span<<lo (+0x1a); cur=get(key)→VA 0x1E16418
 *       (+0x1e/+0x20); result=(cur&~clear)|insert (+0x22/+0x26); put(key, result.l(u)=low halfword)
 *       via tail-goto →VA 0x1E1651C (+0x28..+0x2e). Signature kept as the existing declare-only form so
 *       tk5_algo_range_triple compiles unchanged. Matching-C unrealistic (exact PC-relative call encodings +
 *       fixed register assignment) → NON_MATCHING; INCLUDE_ASM keep; units.json kind not flipped. */
uint32_t tk5_algo_range_apply(uint32_t c, uint32_t lo, uint32_t hi, void *arg)
{
    uint32_t width = (1u - lo) + hi;                 /* .lst +0x4/+0x8: r0 = 1-r1; r0 += r2 (unsigned wrap ⇒ hi−lo+1) */
    uint32_t span = (1u << width) - 1u;              /* .lst +0xa/+0xc/+0x10: r2=1; r0 = r2<<r0; r0 += −1 */
    uint32_t bits = span & (uint32_t)(uintptr_t)arg; /* .lst +0x12: r2 = r0 & r3 — stock treats r3 as a VALUE */
    uint32_t insert = bits << lo;                    /* .lst +0x16: r5 = r2 << r1 */
    uint32_t clear = span << lo;                     /* .lst +0x1a: r6 = r0 << r1 */
    uint32_t cur = tk5_algo_range_get(c);            /* .lst +0x1e/+0x20: r0 = r4; call rel −354 → VA 0x1E16418 */
    uint32_t result = (cur & ~clear) | insert;       /* .lst +0x22/+0x26: r0 &= ~r6; r0 |= r5 */
    return tk5_algo_range_put(c, result & 0xFFFFu);  /* .lst +0x28: r1 = r0.l (u) low halfword; +0x2a: r0 = r4; tail-goto rel −108 → VA 0x1E1651C */
}

/* Device-side draft of FUN_01e165d4 (Gate A 42) — triple range apply on arg.
 * .lst: save {rets,r4}; r4=r0=arg; apply(310,4,6,arg); apply(310,7,9,arg);
 *       restore {rets,r4}; tail-goto apply(310,10,12,arg) — third result propagates via rets.
 * Matching-C unrealistic → NON_MATCHING; INCLUDE_ASM keep; units.json not flipped. */
uint32_t tk5_algo_range_triple(void *arg)
{
    tk5_algo_range_apply(310u, 4u, 6u, arg);           /* .lst +0x4–0xe: r0=310(0x136) r1=4 r2=6 r3=r4; call */
    tk5_algo_range_apply(310u, 7u, 9u, arg);           /* .lst +0x10–0x1a: r0=310 r1=7 r2=9 r3=r4; call */
    return tk5_algo_range_apply(310u, 10u, 12u, arg);  /* .lst +0x1c–0x28: r3=r4; {rets,r4}=[sp++]; tail-goto */
}

/* Device-side NON_MATCHING draft of FUN_01e16588 (Gate A stock_size=52 AUTHORITATIVE) —
 * halfword pair-walk verify leaf, sibling of tk5_algo_range_apply / tk5_algo_range_triple.
 * Reuses the SAME declare-only helpers (no new prototypes): call1 at .lst +0x14 rel −130,
 * next-insn PC-relative → VA 0x1E1651C = tk5_algo_range_put (FUN_01e1651c size 60); call2 at
 * +0x22 rel −404 → VA 0x1E16418 = tk5_algo_range_get (FUN_01e16418 size 68). Naive base+rel
 * would mis-resolve to 0x1E16506 / 0x1E163F4 — next-insn rule AUTHORITATIVE.
 * .lst: prologue [--sp]={rets,r6-r4}; r4=r1=count saved (+0x2); r5=r0+2 byte cursor (+0x4);
 *       r6=0 (+0x6); loop cond +0x8 → +0x2e ifs (r6<r4). Each iter: r1=h[r5] (+0xa);
 *       r0=h[r5-2] & 4294905855=0xFFFF0FFF, clears bits 12–15 (+0xc/+0x10); put(r0,r1) → VA
 *       0x1E1651C (+0x14); reload r0=h[r5-2] unmasked (+0x16); if bit12 (4096) set → advance
 *       only (+0x1a→+0x2a); else re-mask (+0x1e), get(r0) → VA 0x1E16418 (+0x22); r1=h[r5]
 *       reload (+0x24); ret != h[r5] → epilogue/break, no advance (+0x26→+0x32); else cur+=4,
 *       i+=1 (+0x2a/+0x2c). Matching-C unrealistic (exact PC-relative call encodings + fixed
 *       register assignment) → NON_MATCHING; INCLUDE_ASM keep; units.json kind not flipped. */
void tk5_algo_range_walk_verify(void *base, uint32_t count)
{
    uintptr_t cur = (uintptr_t)base + 2u;              /* .lst +0x4: r5 = r0+2 — h[r5]/h[r5-2] read the pair's byte offsets 2/0 */
    uint32_t i = 0u;                                   /* .lst +0x6: r6 = 0 loop counter; r4=r1=count saved (+0x2) */

    while (i < count) {                                /* .lst +0x8 → +0x2e: ifs (r6 < r4) */
        volatile uint16_t *hi = (volatile uint16_t *)cur;         /* .lst +0xa: r1 = h[r5] */
        volatile uint16_t *lo = (volatile uint16_t *)(cur - 2u);  /* .lst +0xc: r0 = h[r5-2] */
        uint32_t masked = (*lo) & 0xFFFF0FFFu;                    /* .lst +0x10: r0 &= 4294905855 — clears bits 12–15 */

        tk5_algo_range_put(masked, *hi);               /* .lst +0x12/+0x14: r0=masked r1=*hi; call rel −130 → VA 0x1E1651C (declare-only) */
        if ((*lo & 4096u) != 0u) {                      /* .lst +0x16/+0x1a: reload h[r5-2] unmasked; bit12 set → skip get, advance only */
            cur += 4u;                                  /* .lst +0x2a: r5 += 4 */
        } else {
            uint32_t got = tk5_algo_range_get(masked);  /* .lst +0x1e/+0x22: re-mask; call rel −404 → VA 0x1E16418 (declare-only) */
            if (got != *hi)                             /* .lst +0x24/+0x26: r1=h[r5] reload; ret != stored halfword → break out of walk */
                break;                                  /* .lst +0x32 epilogue: {pc,r6-r4}=[sp++] — no advance on mismatch */
            cur += 4u;                                  /* .lst +0x2a: r5 += 4 (match → advance) */
        }
        i += 1u;                                       /* .lst +0x2c: r6 += 1 */
    }
}

/* Declare-only: .lst call rel +48580, next-insn PC-relative → VA 0x1E2B092.
 * Outside Gate A (no units.json row) → declare-only body. Naive base+rel would give the WRONG helper (0x1E2B08E); the `0c81e`/`2bd58` next-insn lesson applies. */
int tk5_algo_float_cmp_hi(uint32_t val_bits, uint32_t bound_bits);
/* Declare-only: .lst call rel +48558, next-insn PC-relative → VA 0x1E2B08E.
 * Outside Gate A (no units.json row) → declare-only body. */
int tk5_algo_float_cmp_lo(uint32_t val_bits, uint32_t bound_bits);

/* Device-side draft of FUN_01e1f2ba (Gate A 46) — float clamp leaf vs hi/lo bounds.
 * .lst: r4=r0=slot; r6=[slot]; call cmp_hi(val, 0x411CCCCC ~9.8f) → VA 0x1E2B092;
 *       if result>0 store hi bound and ret; else r5=0x3F333332 (~0.7f); call cmp_lo(val, lo) → VA 0x1E2B08E;
 *       ifs (r0 > -1) skips store, so store lo only when result ≤ −1 ("not >-1").
 * Bounds kept as raw bit patterns. Matching-C unrealistic (exact PC-relative call encodings + register assignment) → NON_MATCHING; INCLUDE_ASM keep; units.json not flipped. */
void tk5_algo_float_clamp_hi_lo(uint32_t *slot)
{
    uint32_t val = slot[0];                                 /* .lst +0x4: r6 = [r4+0] */
    if (tk5_algo_float_cmp_hi(val, 0x411CCCCCu) > 0) {      /* .lst +0xc–0x14: r0=r6 r1=hi; call rel +48580 → VA 0x1E2B092; ifs (r0>0) */
        slot[0] = 0x411CCCCCu;                              /* .lst +0x2a: [r4+0]=r5 (r5=hi bound); ret */
        return;
    }
    if (tk5_algo_float_cmp_lo(val, 0x3F333332u) <= -1) {   /* .lst +0x1e–0x26: call rel +48558 → VA 0x1E2B08E; ifs (r0>-1) → epilogue skips store */
        slot[0] = 0x3F333332u;                              /* .lst +0x2a: [r4+0]=r5 (r5=lo bound) */
    }
}

/* Device-side draft of FUN_01e35728 (Gate A 44) — bind obj from halfword table @0x1E385BA.
 * .lst: key=h[obj]; walk keys; on match write h[obj+2]=val, [obj+4]=off; else 0.
 * Fully inline; INCLUDE_ASM keep; units.json not flipped. */
uint32_t tk5_algo_table_bind_by_key(void *obj)
{
    volatile uint16_t *o = (volatile uint16_t *)obj;
    volatile uint16_t *cursor = (volatile uint16_t *)(uintptr_t)0x1E385BAu;
    uint32_t key = o[0];                                   /* .lst +0x2 h[r0] */
    uint32_t acc = 0u;                                     /* .lst +0xa r1 */
    uint32_t tab_key = 102u;                               /* .lst +0xc r4 = 102 */
    uint32_t val;

    for (;;) {
        val = cursor[-1];                                  /* .lst +0xe h[r3-2] */
        if (tab_key == key) {                              /* .lst +0x12 if (r4 == r2) */
            o[1] = (uint16_t)val;                          /* .lst +0x24 h[r0+2] */
            *(volatile uint32_t *)(uintptr_t)((uint8_t *)obj + 4) = acc; /* .lst +0x26 */
            return 1u;                                     /* .lst +0x28 */
        }
        tab_key = *cursor;                                 /* .lst +0x16 post-inc load */
        cursor += 2;                                       /* .lst ++= 4 bytes */
        acc += val;                                        /* .lst +0x1a */
        acc += 4u;                                         /* .lst +0x1c */
        if (tab_key == 0u)                                 /* .lst +0x1e */
            return 0u;                                     /* .lst +0x20 */
    }
}

/* Declare-only: .lst +0xe call rel +2954354, next-insn PC-relative → VA 0x2106E24 (ROM range).
 * Outside Gate A (no units.json row) → declare-only body. Name is a placeholder for the ROM VA;
 * `0c81e`/`2bd58` next-insn lesson applied (naive base+rel would resolve wrong). */
uint32_t tk5_algo_rom_list_hook_a(uint32_t list_id);
/* Declare-only: .lst +0x1c call rel +2954344, next-insn PC-relative → VA 0x2106E28 (ROM range).
 * Outside Gate A (no units.json row) → declare-only body. */
uint32_t tk5_algo_rom_list_hook_b(uint32_t list_id);

/* Device-side draft of FUN_01e359a0 (Gate A stock_size=46 AUTHORITATIVE) — list prev-or-0 leaf.
 * .lst: r5=0x334C; call ROM hook_a(r0=r5) → VA 0x2106E24; r6=0xA40; r7=[r6];
 *       call ROM hook_b(r0=r5) → VA 0x2106E28; if r7==r6 keep r4=0 else r4=r7-16; return r4.
 * Also notes: r1=0 (+0x8), r4=0 pre-init (+0xa) — mirrored by early init in C.
 * Matching-C unrealistic (exact PC-relative call encodings + fixed register assignment) → NON_MATCHING;
 * INCLUDE_ASM keep; units.json kind not flipped. */
uint32_t tk5_algo_list_prev_or_zero(void)
{
    const uint32_t list_id = 0x334Cu;                    /* .lst +0x2 r5 = 13132 */
    const uint32_t node_va = 0x0A40u;                    /* .lst +0x12 r6 = 2624 */
    uint32_t prev_or_zero = 0u;                          /* .lst +0xa r4 = 0 pre-init */

    tk5_algo_rom_list_hook_a(list_id);                   /* .lst +0xc–0xe: r0=r5; call rel +2954354 → VA 0x2106E24 */
    {
        volatile uint32_t *const node = (volatile uint32_t *)(uintptr_t)node_va;
        uint32_t head = node[0];                         /* .lst +0x18 r7 = [r6+0] */

        tk5_algo_rom_list_hook_b(list_id);               /* .lst +0x1a–0x1c: r0=r5; call rel +2954344 → VA 0x2106E28 */
        if (head != node_va)                             /* .lst +0x24 if (r7 == r6) → store skipped, r4 stays 0 */
            prev_or_zero = head - 16u;                   /* .lst +0x20/+0x28 r0 = r7−16 → r4 */
    }
    return prev_or_zero;                                 /* .lst +0x2a–0x2c r0=r4; ret */
}

/* Device-side draft of FUN_01e3ab24 (Gate A stock_size=46 AUTHORITATIVE) — table-rank leaf.
 * .lst: prologue [--sp]={rets,r4}; r1=0 (steps); r3=20 (index); r2=0x1148 (base lit 4424).
 *       loop: r4=b[r2+r3](u); if r4>key(r0) → r0=b[r2+50]; r0=r0−r1; done: r0=r0.b0.
 *       else r4=r3−18; r3++; r1++; if r4<31 → loop; else r0=0 → done.
 * Fully inline (no outside helpers); base literal 0x1148 is an absolute data pointer per stock .lst.
 * Matching-C unrealistic (exact literal load encodings + register assignment) → NON_MATCHING;
 * INCLUDE_ASM keep; units.json kind not flipped. */
uint8_t tk5_algo_table_rank_gt(uint32_t key)
{
    const volatile uint8_t *const table = (const volatile uint8_t *)(uintptr_t)0x1148u; /* .lst +0x6 r2 = 4424 */
    uint32_t steps = 0u;                                    /* .lst +0x2 r1 = 0 */
    uint32_t index = 20u;                                   /* .lst +0x4 r3 = 20 */

    for (;;) {
        uint8_t val = table[index];                         /* .lst +0xc r4 = b[r3+r2] (u) */
        if (val > key)                                      /* .lst +0x10 if (r4 > r0) → +0x24 */
            return (uint8_t)(table[50u] - steps);           /* .lst +0x24 r0=b[r2+50]; +0x28 r0−=r1; +0x2a r0.b0 */
        {
            uint32_t off = index - 18u;                     /* .lst +0x14 r4 = r3-18 (pre-inc) */
            index += 1u;                                    /* .lst +0x18 r3 += 1 */
            steps += 1u;                                    /* .lst +0x1a r1 += 1 */
            if (off < 31u)                                  /* .lst +0x1c if (r4 < 31) → loop */
                continue;
        }
        return 0u;                                          /* .lst +0x20 r0=0; +0x2a b0 → 0 */
    }
}

/* Device-side draft of FUN_01e3e85e (Gate A stock_size=46 AUTHORITATIVE) — bit-pair scan leaf.
 * .lst: prologue [--sp]={rets,r5,r4}; r1=0 (bit); r2=0x1C8028 (abs lit 1867816, +0x4).
 *       loop @+0xc: r0=1; mask=r0<<r1; if (([r2+0]&mask)&[r2+8])!=0 → done_hit (+0x2c, r0 still 1);
 *       else mask&=[r2+36]; if ((mask&[r2+40]))!=0 → done_hit; else r1++; if r1<=7 → loop; else r0=0.
 *       epilogue {pc,r5,r4}=[sp++]. Fully inline (no outside helpers).
 * Matching-C unrealistic (exact literal-load encodings + fixed register assignment) → NON_MATCHING;
 * INCLUDE_ASM keep; units.json kind not flipped. */
uint32_t tk5_algo_bitpair_any(void)
{
    const volatile uint32_t *const base = (const volatile uint32_t *)(uintptr_t)0x1C8028u; /* .lst +0x4 r2 = 1867816 */
    uint32_t one = 1u;                                   /* .lst +0xa r0 = 1 */
    uint32_t bit = 0u;                                   /* .lst +0x2 r1 = 0 */

    for (;;) {
        uint32_t mask = one << bit;                       /* .lst +0x10 r3 = r0 << r1 */
        if (((base[0] & mask) & base[2]) != 0u)           /* .lst +0xc/+0xe [r2+0],[r2+8]; +0x14 r4&=r3; +0x16 if → +0x2c */
            return one;                                   /* .lst +0x2c done_hit: epilogue, r0 still 1 */
        mask &= base[9];                                  /* .lst +0x1a r4=[r2+36]; +0x1e r3 &= r4 */
        if ((mask & base[10]) != 0u)                      /* .lst +0x1c r5=[r2+40]; +0x20 if → +0x2c */
            return one;                                   /* .lst +0x2c done_hit */
        bit += 1u;                                        /* .lst +0x24 r1 += 1 */
        if (bit <= 7u)                                    /* .lst +0x26 if (r1 <= 7) → +0xc loop */
            continue;
        break;
    }
    return 0u;                                            /* .lst +0x2a r0 = 0 */
}

/* Device-side draft of FUN_01e3fde4 (Gate A stock_size=44 AUTHORITATIVE) — obj tag5 dispatch.
 * .lst: sp-=12; [sp+8]=sp+24; b[r0+120]=5; r4=[r0++=120]; [sp+4]=1; r2=lit 0x1E40C0A;
 * r1=0; r3=3; [sp]=r0; r0=r4; call → VA 0x1E3D87A (FUN_01e3d87a size 144 declare-only).
 * INCLUDE_ASM keep; units.json not flipped. */
extern uint32_t tk5_algo_tag5_dispatch_helper(uint32_t word, uint32_t a1, uint32_t lit,
                                              uint32_t a3);

void tk5_algo_obj_tag5_dispatch(void *obj)
{
    volatile uint8_t *base = (volatile uint8_t *)obj;
    uint32_t word;
    uintptr_t obj_plus_120;
    uint32_t stack_slot[3];

    stack_slot[2] = (uint32_t)(uintptr_t)(stack_slot + 6); /* .lst +0x4/+0x6: [sp+8]=sp+24 model */
    base[120] = 5u;                                        /* .lst +0x8/+0xa */
    word = *(volatile uint32_t *)(base + 120);             /* .lst +0xe: r4=[r0++=120] */
    obj_plus_120 = (uintptr_t)(base + 120);                /* writeback r0 += 120 */
    stack_slot[1] = 1u;                                    /* .lst +0x12/+0x14 */
    stack_slot[0] = (uint32_t)obj_plus_120;                /* .lst +0x20 */
    (void)stack_slot;
    (void)tk5_algo_tag5_dispatch_helper(word, 0u, 0x1e40c0au, 3u); /* .lst +0x16..+0x24 */
}

/* Local extern for FUN_01e01e62 (Gate A 56) — power home owns tk5_pwr_rom_locked_byte_feed;
 * do not #include power_events_fw.h from algo. next-insn from 3557a+0x46 be f3 (−210786) → 0x1E01E62. */
extern uint32_t tk5_algo_byte_feed_01e62(const uint8_t *src, uint32_t len); /* VA 0x1E01E62 */

/* Device-side NON_MATCHING draft of FUN_01e3557a (Gate A stock_size=96 AUTHORITATIVE) —
 * ctx pair walk/match leaf (was declare-only helper for 355da). Soft-only deepen.
 * ABI (.lst): r0=a (buf), r1=b (len), r2=arg (half/store base). end=a+b; walk LE words;
 * span=word>>20; key=(word>>8)&0xFFF; match h[arg+0] then byte-feed(record+4, span);
 * success stores h[arg+2]=span / [arg+4]=record+4 and returns 0; fail codes −251/−249/−253.
 * Helper outside this Gate A → local declare-only alias of 01e62. INCLUDE_ASM keep. */
uint32_t tk5_algo_ctx_pair_helper(uint32_t a, uint32_t b, uint32_t arg)
{
    volatile uint16_t *const half = (volatile uint16_t *)(uintptr_t)arg; /* .lst +0x2 r4=r2 */
    const uint8_t *p = (const uint8_t *)(uintptr_t)a;
    const uint8_t *const end = (const uint8_t *)(uintptr_t)(a + b); /* .lst +0x4 r1+=r0 */

    while (p < end) {                                       /* .lst +0x6..+0x30 loop; exit +0x34 */
        uint32_t word = (uint32_t)p[0]
                      | ((uint32_t)p[1] << 8)
                      | ((uint32_t)p[2] << 16)
                      | ((uint32_t)p[3] << 24);           /* .lst +0x6..+0x16 LE pack */
        uint32_t span = word >> 20;                         /* .lst +0x1a r5=r7>>20 */
        uint32_t key;

        if (span > 800u)                                    /* .lst +0x1c if (r5 > 800) */
            return (uint32_t)-249;                          /* .lst +0x3a r0=-249 */

        key = (word >> 8) & 0xFFFu;                         /* .lst +0x24 uextra(r7,p:8,l:12) */
        if (key == (uint32_t)half[0]) {                     /* .lst +0x22 h[r4+0]; +0x28 if r3==r2 */
            const uint8_t *rec4 = p + 4;                    /* .lst +0x40 r6=r0+4 */
            uint32_t fed = tk5_algo_byte_feed_01e62(rec4, span); /* .lst +0x42..+0x46 → VA 0x1E01E62 */
            if ((fed & 0xFFu) != (word & 0xFFu))            /* .lst +0x4a/+0x4c/+0x52 r1.b0 vs r7.b0 */
                return (uint32_t)-253;                      /* .lst +0x4e r0=-253; +0x5e epilogue */
            half[1] = (uint16_t)span;                       /* .lst +0x56 h[r4+2]=r5 */
            *(volatile uint32_t *)(uintptr_t)(arg + 4u) = (uint32_t)(uintptr_t)rec4; /* .lst +0x58 [r4+4]=r6 */
            return 0u;                                      /* .lst +0x5a */
        }
        p += (size_t)span + 4u;                             /* .lst +0x2c/+0x2e r0+=r5; r0+=4 */
    }
    return (uint32_t)-251;                                  /* .lst +0x34 r0=-251 */
}

/* Device-side draft of FUN_01e355da (Gate A stock_size=40 AUTHORITATIVE) — dual-path ctx dispatch leaf.
 * .lst: prologue [--sp]={rets,r5,r4}; r5=lit 0x3504 (+0x2); r1=b[r5+12] byte-load (+0x8); r4=r0 arg saved (+0xa).
 *       if b[r5+12] != 1 → alt (+0xc).
 *       path==1: a=[r5+16], v=[r5+20]; call pair_helper(a, v, arg) → VA 0x1E3557A; if result == 0 → return 0.
 *       alt (also reached by fall-through when path-1 helper returned non-zero): a=[r5+4], v=[r5+8];
 *       call SAME pair_helper(a, v, arg); epilogue returns the helper result (+0x22).
 * Matching-C unrealistic (absolute base literal + fixed register assignment) → NON_MATCHING;
 * INCLUDE_ASM keep; units.json kind not flipped. */
uint32_t tk5_algo_ctx_dual_dispatch(uint32_t arg)
{
    const volatile uint8_t *const base = (const volatile uint8_t *)(uintptr_t)0x3504u; /* .lst +0x2 r5=13572 */

    if (base[12] == 1u) {                                   /* .lst +0x8 r1=b[r5+12]; +0xc if (r1 != 1) → alt */
        uint32_t a = *(const volatile uint32_t *)(base + 16); /* .lst +0x12 r0=[r5+16] */
        uint32_t v = *(const volatile uint32_t *)(base + 20); /* .lst +0x10 r1=[r5+20] */
        if (tk5_algo_ctx_pair_helper(a, v, arg) == 0u)       /* .lst +0x14 r2=r4; +0x16 call rel −120 → VA 0x1E3557A; +0x18 if (r0==0) */
            return 0u;                                       /* .lst +0x24 r0=0; +0x26 epilogue */
    }
    {
        uint32_t a = *(const volatile uint32_t *)(base + 4);  /* .lst +0x1c r0=[r5+4] */
        uint32_t v = *(const volatile uint32_t *)(base + 8);  /* .lst +0x1a r1=[r5+8] */
        return tk5_algo_ctx_pair_helper(a, v, arg);           /* .lst +0x1e r2=r4; +0x20 call rel −130 → VA 0x1E3557A; +0x22 epilogue returns helper r0 */
    }
}

/* Declare-only: .lst +0x6 call rel −4462, next-insn PC-relative → VA 0x1E32B3A (FUN_01e32b3a size 10).
 * Outside this unit → declare-only. Naive base+rel would mis-resolve; next-insn rule is AUTHORITATIVE. */
uint32_t tk5_algo_slot_alloc124(uint32_t size);

/* Device-side NON_MATCHING draft of FUN_01e33b00 (Gate A stock_size=24 AUTHORITATIVE) —
 * slot field fill leaf; soft-only, fully inline closed `rts` (zero helpers).
 * ABI (.lst): r0=obj, r1=v, r2=add — prior 2-arg soft declare was wrong; caller a48_bind fixed.
 * INCLUDE_ASM keep; units.json kind not flipped. */
void tk5_algo_slot_fill256(void *obj, uint32_t v, uint32_t add)
{
    volatile uint8_t *b = (volatile uint8_t *)obj;

    *(volatile uint32_t *)(void *)(b + 24) = 0u;          /* .lst +0x0 r3=0; +0x2 [r0+24]=r3 */
    *(volatile uint32_t *)(void *)(b + 20) = 0u;          /* .lst +0x4 [r0+20]=r3 */
    *(volatile uint32_t *)(void *)(b + 0) = v;            /* .lst +0x6 [r0+0]=r1 */
    *(volatile uint32_t *)(void *)(b + 8) = v;            /* .lst +0x8 [r0+8]=r1 */
    *(volatile uint32_t *)(void *)(b + 12) = v;           /* .lst +0xa [r0+12]=r1 */
    *(volatile uint32_t *)(void *)(b + 16) = v;           /* .lst +0xc [r0+16]=r1 */
    *(volatile uint32_t *)(void *)(b + 4) = v + add;      /* .lst +0xe r1+=r2; +0x10 [r0+4]=r1 */
    *(volatile uint32_t *)(void *)(b + 28) = add;         /* .lst +0x12 [r0+28]=r2 */
    *(volatile uint32_t *)(void *)(b + 32) = 0u;          /* .lst +0x14 [r0+32]=r3; +0x16 rts */
}

/* Device-side draft of FUN_01e33c9e (Gate A stock_size=40 AUTHORITATIVE) — slot-A48 bind leaf.
 * .lst: prologue [--sp]=rets; r0=0x124; call alloc → VA 0x1E32B3A; r1=0xA48; [r1+16]=r0;
 *       if r0==0 → r0=-12, epilogue; else r1=r0+36, r2=256; call fill → VA 0x1E33B00 (r0 still handle); r0=0; epilogue.
 * Alloc helper outside Gate A → declare-only; fill deepened in-place above.
 * Matching-C unrealistic (exact PC-relative call encodings + fixed register assignment) → NON_MATCHING;
 * INCLUDE_ASM keep; units.json kind not flipped. */
int32_t tk5_algo_slot_a48_bind(void)
{
    volatile uint32_t *const base = (volatile uint32_t *)(uintptr_t)0xA48u; /* .lst +0xa r1=2632 */
    uint32_t handle;

    handle = tk5_algo_slot_alloc124(0x124u);           /* .lst +0x2 r0=292; +0x6 call rel −4462 → VA 0x1E32B3A */
    base[4] = handle;                                  /* .lst +0x10 [r1+16]=r0 */
    if (handle == 0u)                                  /* .lst +0x12 if (r0 == 0) → +0x24 */
        return -12;                                    /* .lst +0x24 r0=-12; +0x26 pc=[sp++] */
    tk5_algo_slot_fill256((void *)(uintptr_t)handle, handle + 36u, 256u); /* .lst +0x14 r1=r0+36; +0x18 r2=256; +0x1c → VA 0x1E33B00 (r0=handle) */
    return 0;                                          /* .lst +0x20 r0=0; +0x22 pc=[sp++] */
}

/* Device-side draft of FUN_01e3538e (Gate A stock_size=42 AUTHORITATIVE) — dual-cb dispatch leaf.
 * .lst: prologue [--sp]={rets,r9-r4} (+0x0); r5=r0 obj (+0x2); r6=[r5+4] cb1 (+0x4);
 *       r8=r3, r9=r2, r7=r1 saved (+0x6..+0xa); r4=0 default return (+0xc).
 *       if cb1==0 → epilogue returns r4=0 (+0xe).
 *       r0=r7 (arg1); call r6 cb1 (+0x12); if r0!=1 → return 0 (+0x14).
 *       r3=[r5+8] cb2 (+0x18); if cb2==0 → return 0 (+0x1a).
 *       r0=r7; r1=r9 (arg2); r2=r8 (arg3); call r3 cb2 (+0x22); r4=r0; epilogue returns r4.
 * Fully inline: no direct call targets in .lst — both calls are register-indirect, so the
 * size rule forbids any outside fixed-VA helper. Matching-C unrealistic (fixed register
 * assignment + indirect register call encodings) → NON_MATCHING; INCLUDE_ASM keep;
 * units.json kind not flipped. */
uint32_t tk5_algo_obj_dual_cb(void *obj, uint32_t a1, uint32_t a2, uint32_t a3)
{
    volatile uint8_t *const o = (volatile uint8_t *)obj;
    tk5_algo_cb1_fn cb1 = *(tk5_algo_cb1_fn *)(const void *)(o + 4);   /* .lst +0x4 r6=[r5+4] */
    tk5_algo_cb2_fn cb2;
    uint32_t result;

    if (cb1 == 0)                                        /* .lst +0xe if (r6==0) → epilogue, r4=0 */
        return 0u;
    result = cb1(a1);                                    /* .lst +0x10 r0=r7; +0x12 call r6 */
    if (result != 1u)                                    /* .lst +0x14 if (r0!=1) → epilogue, r4=0 */
        return 0u;
    cb2 = *(tk5_algo_cb2_fn *)(const void *)(o + 8);     /* .lst +0x18 r3=[r5+8] */
    if (cb2 == 0)                                        /* .lst +0x1a if (r3==0) → epilogue, r4=0 */
        return 0u;
    result = cb2(a1, a2, a3);                            /* .lst +0x1c..+0x22 r0=r7,r1=r9,r2=r8; call r3 */
    return result;                                       /* .lst +0x24 r4=r0; +0x26 r0=r4; epilogue */
}

/* Declare-only helper for FUN_01e31b56: .lst +0x2 bf f3 (−23374) next-insn → VA 0x1E2C00E
 * (= fatfs slot_find_by_half). Local extern ≠ #include fatfs_fw.h while fatfs is parallel-owned. */
extern void *tk5_algo_call_2c00e(void *obj); /* VA 0x1E2C00E */

/* Device-side NON_MATCHING draft of FUN_01e31b56 (Gate A stock_size=20 AUTHORITATIVE) —
 * algo obj gate20: call @0x1E2C00E; if null → 0; else return ptr+120. Closed {pc}.
 * Soft-only; INCLUDE_ASM keep; units.json kind not flipped. */
void *tk5_algo_obj_gate20(void *obj)
{
    void *r1;

    r1 = tk5_algo_call_2c00e(obj);                       /* .lst +0x2 bf f3 → VA 0x1E2C00E */
    if (r1 == 0)                                         /* .lst +0xe if (r1 == 0) */
        return 0;                                        /* .lst +0xc r0=0 */
    return (void *)((uint8_t *)r1 + 120);                /* .lst +0x8 r2=r1+120; +0x10 r0=r2 */
}

/* Declare-only callback type for the register-indirect call at .lst +0x26 (`call r2`).
 * Stock loads its first arg as a halfword h[base+44] (u) → zero-extended; second arg = idx. */
typedef void (*tk5_algo_obj_cb_fn)(uint32_t first, uint32_t idx);

/* Device-side draft of FUN_01e31fa2 (Gate A stock_size=42 AUTHORITATIVE) — algo obj bitfield+cb leaf.
 * .lst: [--sp]={rets,r4}; r4=r1=idx; if obj==0 → epilogue; call gate20(obj) → VA 0x1E31B56; if 0 → epilogue;
 *       p = ret+576; byte update b[p+3] = (b[p+3] & 0xC3) | ((idx<<2)&28); cb = [p+4] word;
 *       if cb==0 → epilogue; else r0=h[base+44]; r1=idx; call r2 (register-indirect).
 * Matching-C unrealistic (exact PC-relative call encodings + register assignment) → NON_MATCHING;
 * INCLUDE_ASM keep; units.json kind not flipped. */
void tk5_algo_obj_bit3_cb(void *obj, uint32_t idx)
{
    volatile uint8_t *const o = (volatile uint8_t *)obj;
    uintptr_t base;
    tk5_algo_obj_cb_fn cb;

    if (o == 0)                                              /* .lst +0x4 if (r0 == 0) → epilogue */
        return;
    base = (uintptr_t)tk5_algo_obj_gate20(obj);              /* .lst +0x6 call rel −1108 → VA 0x1E31B56 */
    if (base == 0)                                           /* .lst +0x8 if (r0 == 0) → epilogue */
        return;
    {
        volatile uint8_t *const p3 = (volatile uint8_t *)(base + 576u + 3u); /* .lst +0xa r1=r0+576; +0xe b[r1+3] */
        uint32_t v = *(const volatile uint8_t *)p3;
        *p3 = (uint8_t)((v & 0xC3u) | ((idx << 2) & 28u));   /* .lst +0x10..+0x1c r3=(r4<<2)&28; r2&=0xC3; |=; b[r1+3]=r2 */
    }
    cb = *(tk5_algo_obj_cb_fn *)(const void *)(base + 576u + 4u); /* .lst +0x1e r2=[r1+4] word */
    if (cb == 0)                                             /* .lst +0x20 if (r2 == 0) → epilogue */
        return;
    cb(*(const volatile uint16_t *)(const void *)(base + 44u), idx); /* .lst +0x22 r0=h[r0+44]; +0x24 r1=r4; +0x26 call r2 */
}

/* Device-side NON_MATCHING draft of FUN_01e2bd84 (Gate A stock_size=84 AUTHORITATIVE) —
 * float60 prep: integer→IEEE-ish pack (clz/mantissa/exp). Fully inline closed {pc,r4}.
 * ABI: r0=d in, r0 out. INCLUDE_ASM keep; units.json kind not flipped. */
uint32_t tk5_algo_f60_prep(uint32_t d)
{
    uint32_t r1, r2, r3, r4;

    if (d == 0u)                                             /* .lst +0x2 if (r0 == 0) → +0x1a */
        return 0u;                                           /* .lst +0x1a r0=0; +0x1c {pc,r4} */

    r1 = (uint32_t)__builtin_clz(d);                         /* .lst +0x4 r1=clz(r0) */
    r1 ^= 31u;                                               /* .lst +0x8 r1^=31 */
    if (r1 > 23u) {                                          /* .lst +0xc if (r1 > 23) → +0x1e */
        r2 = 55u - r1;                                       /* .lst +0x1e r2=55-r1 */
        r3 = d << r2;                                        /* .lst +0x22 r3=r0<<r2 */
        r2 = 1u;                                             /* .lst +0x26 r2=1 */
        if (!(r3 > 0x80000000u))                             /* .lst +0x28 if (r3 > 0x80000000) skip */
            r2 = 0u;                                         /* .lst +0x2e r2=0 */
        r4 = r1 + (uint32_t)-23;                             /* .lst +0x30 r4=r1-23 */
        d >>= r4;                                            /* .lst +0x34 r0>>=r4 */
        r4 = (r2 + d) & 1u;                                  /* .lst +0x36..+0x38 r4=(r2+r0)&1 */
        if (r3 != 0x80000000u)                               /* .lst +0x3c if (r3 == 0x80000000) keep r4 */
            r4 = 0u;                                         /* .lst +0x42 r4=0 */
        d ^= 0x800000u;                                      /* .lst +0x44 r0^=0x800000 */
        d = d + r2 + r4;                                     /* .lst +0x46..+0x48 r0+=r2; r0+=r4 */
    } else {
        r2 = 23u - r1;                                       /* .lst +0x10 r2=23-r1 */
        d <<= r2;                                            /* .lst +0x14 r0<<=r2 */
        d ^= 0x800000u;                                      /* .lst +0x16 r0^=0x800000 */
    }
    r1 <<= 23;                                               /* .lst +0x4a r1<<=23 */
    d = d + r1 + 0x3F800000u;                                /* .lst +0x4c..+0x4e r0+=r1; r0+=0x3F800000 */
    return d;                                                /* .lst +0x52 {pc,r4} */
}
/* Declare-only: .lst +0x16 call rel 66846, next-insn PC-relative → VA 0x1E2B3C2
 * (FUN_01e2b3c2 size 374). Outside this Gate A unit → declare-only body. */
uint32_t tk5_algo_f60_cmp(uint32_t val_bits, uint32_t bound_bits);
/* Declare-only helpers for FUN_01e1ad62 (outside Gate A; next-insn 80 f3 AUTHORITATIVE):
 * VA 0x1E2B95C (FUN_01e2b95c size 322), 0x1E27226 (size 68), 0x1E2AD0C (size 362),
 * 0x1E2BAA6 (size 8). Same listing angle at multiple sites → one symbol each (VA equality). */
uint32_t tk5_algo_f60_op_b95c(uint32_t x, uint32_t y); /* VA 0x1E2B95C */
uint32_t tk5_algo_f60_op_7226(uint32_t x);             /* VA 0x1E27226 */
uint32_t tk5_algo_f60_op_ad0c(uint32_t x, uint32_t y); /* VA 0x1E2AD0C */
uint32_t tk5_algo_f60_op_baa6(uint32_t x, uint32_t y); /* VA 0x1E2BAA6 */

/* Device-side NON_MATCHING draft of FUN_01e1ad62 (Gate A stock_size=296 AUTHORITATIVE) —
 * float60 tail: table-slot loads, mode branch (b==0 / b==1 / else ret 2), IEEE helper chain,
 * writes words at a+0/+4/+8/+12/+16/+20/+24/+28. Deepens existing declare-only tk5_algo_f60_tail.
 * Helpers outside Gate A → declare-only (REUSE tk5_algo_f60_cmp @0x1E2B3C2). Matching-C unrealistic
 * (exact PC-relative call encodings + fixed register assignment) → NON_MATCHING; INCLUDE_ASM keep;
 * units.json kind not flipped. */
uint32_t tk5_algo_f60_tail(uint32_t a, uint32_t b, uint32_t ten, uint32_t c, uint32_t extra)
{
    volatile uint32_t *const obj = (volatile uint32_t *)(uintptr_t)a; /* .lst +0x2 r4=r0 */
    uint32_t slot = (uint32_t)(0x1E391B4u + (ten << 4));           /* .lst +0x6 r2<<=4; +0x8 r5=lit; +0xe r2+=r5 */
    uint32_t r5, r6, r7, r8, r9;
    uint32_t v;

    r9 = *(const volatile uint32_t *)(uintptr_t)(slot - 8u); /* .lst +0x10 r9=[r2-8] → 0x1E391AC+ten*16 */
    r7 = *(const volatile uint32_t *)(uintptr_t)(slot - 4u); /* .lst +0x14 r7=[r2-4] → 0x1E391B0+ten*16 */
    r5 = extra;                                                      /* .lst +0x18 r5=[sp+28] (5th arg) */
    obj[1] = 2u;                                                     /* .lst +0x1a [r4+4]=2 */
    obj[0] = 2u;                                                     /* .lst +0x1c [r4+0]=2 */
    obj[2] = b;                                                      /* .lst +0x1e [r4+8]=r1 */

    if (b != 0u && b != 1u)                                           /* .lst +0x20/+0x24 */
        return 2u;                                                   /* .lst +0x126 early: r0 still 2 */

    if (b == 0u) {                                                   /* .lst +0x26..+0x8c */
        v = tk5_algo_f60_cmp(0x40490FDBu, c);                        /* .lst +0x26..+0x2e → VA 0x1E2B3C2 */
        v = tk5_algo_f60_op_b95c(v, r5);                             /* .lst +0x32/+0x34 → VA 0x1E2B95C */
        v = tk5_algo_f60_op_7226(v);                                 /* .lst +0x38 → VA 0x1E27226 */
        v = tk5_algo_f60_cmp(0x3F800000u, v);                        /* .lst +0x3c..+0x42 → VA 0x1E2B3C2 */
        r5 = v;                                                      /* .lst +0x46 r5=r0 */
        r6 = tk5_algo_f60_op_b95c(r5, r5);                           /* .lst +0x48/+0x4a → VA 0x1E2B95C */
        r8 = tk5_algo_f60_op_b95c(r7, r5);                           /* .lst +0x50..+0x54 → VA 0x1E2B95C */
        v = tk5_algo_f60_op_ad0c(r9, r8);                            /* .lst +0x5a..+0x5e → VA 0x1E2AD0C */
        v = tk5_algo_f60_op_ad0c(r6, v);                             /* .lst +0x62..+0x66 → VA 0x1E2AD0C */
        r7 = tk5_algo_f60_cmp(0x3F800000u, v);                       /* .lst +0x6a..+0x70 → VA 0x1E2B3C2 */
        v = tk5_algo_f60_op_b95c(r9, r7);                            /* .lst +0x76..+0x7a → VA 0x1E2B95C */
        obj[5] = v;                                                  /* .lst +0x7e [r4+20] */
        obj[3] = v;                                                  /* .lst +0x80 [r4+12] */
        v = tk5_algo_f60_op_ad0c(v, v);                              /* .lst +0x82/+0x84 → VA 0x1E2AD0C */
        r5 = 0x40000000u;                                            /* .lst +0x88; +0x8c goto +0xEA */
        obj[4] = v;                                                  /* .lst +0xEA [r4+16]=r0 (ad0c across goto) */
    } else {                                                         /* b==1: .lst +0x8e..+0xe6 */
        v = tk5_algo_f60_cmp(0x40490FDBu, c);                        /* .lst +0x8e..+0x96 → VA 0x1E2B3C2 */
        v = tk5_algo_f60_op_b95c(v, r5);                             /* .lst +0x9a/+0x9c → VA 0x1E2B95C */
        r5 = tk5_algo_f60_op_7226(v);                                /* .lst +0xa0/+0xa4 → VA 0x1E27226 */
        r6 = tk5_algo_f60_op_b95c(r5, r5);                           /* .lst +0xa6/+0xa8 → VA 0x1E2B95C */
        r8 = tk5_algo_f60_op_b95c(r7, r5);                           /* .lst +0xae..+0xb2 → VA 0x1E2B95C */
        v = tk5_algo_f60_op_ad0c(r9, r8);                            /* .lst +0xb8..+0xbc → VA 0x1E2AD0C */
        v = tk5_algo_f60_op_ad0c(r6, v);                             /* .lst +0xc0..+0xc4 → VA 0x1E2AD0C */
        r7 = tk5_algo_f60_cmp(0x3F800000u, v);                       /* .lst +0xc8..+0xce → VA 0x1E2B3C2 */
        v = tk5_algo_f60_op_b95c(r9, r7);                            /* .lst +0xd4..+0xd8 → VA 0x1E2B95C */
        obj[5] = v;                                                  /* .lst +0xdc [r4+20] */
        obj[3] = v;                                                  /* .lst +0xde [r4+12] */
        r5 = 0xC0000000u;                                            /* .lst +0xe0/+0xe4 */
        v = tk5_algo_f60_op_b95c(v, r5);                             /* .lst +0xe6 → VA 0x1E2B95C */
        obj[4] = v;                                                  /* .lst +0xEA [r4+16] */
    }

    /* Shared join +0xEC..+0x126 — r5 is ±2.0f bits; r6/r7/r8/r9 live from branch. */
    v = tk5_algo_f60_op_baa6(r6, r9);                                /* .lst +0xec..+0xf0 → VA 0x1E2BAA6 */
    v = tk5_algo_f60_op_b95c(v, r5);                                 /* .lst +0xf4/+0xf6 → VA 0x1E2B95C */
    v = tk5_algo_f60_op_b95c(v, r7);                                 /* .lst +0xfa/+0xfc → VA 0x1E2B95C */
    obj[6] = v;                                                      /* .lst +0x100 [r4+24] */
    v = tk5_algo_f60_op_baa6(r9, r8);                                /* .lst +0x102..+0x106 → VA 0x1E2BAA6 */
    v = tk5_algo_f60_op_ad0c(r6, v);                                 /* .lst +0x10a..+0x10e → VA 0x1E2AD0C */
    v = tk5_algo_f60_op_b95c(r7, v);                                 /* .lst +0x112..+0x116 → VA 0x1E2B95C */
    v = tk5_algo_f60_op_baa6(0x80000000u, v);                        /* .lst +0x11a..+0x120 → VA 0x1E2BAA6 */
    obj[7] = v;                                                      /* .lst +0x124 [r4+28] */
    return v;                                                        /* .lst +0x126 {pc,r9-r4}=[sp++] */
}

/* Device-side draft of FUN_01e1ae8a (Gate A stock_size=42 AUTHORITATIVE) — float60 prep/cmp/tail leaf.
 * .lst: prologue [--sp]={rets,r6-r4}; sp−=4 (+0x2 alloc for the tail stack arg); r4=r2(c), r5=r1(b),
 *       r6=r0(a), r0=r3(d) (+0x4..+0xa); call prep(d) → VA 0x1E2BD84 (+0xc, next-insn PC-relative);
 *       r1=0x42700000 (60.0f) (+0x10); call cmp(prep_result, 60.0f) → VA 0x1E2B3C2 (+0x16);
 *       r2=10 (+0x1a); [sp]=cmp result (+0x1c); restore r0=r6, r1=r5, r3=r4 (+0x1e..+0x22);
 *       call tail(a, b, 10, c, cmp_result) → VA 0x1E1AD62 (+0x24); sp+=4; epilogue returns tail's r0.
 * Matching-C unrealistic (exact PC-relative call encodings + fixed register assignment) → NON_MATCHING;
 * INCLUDE_ASM keep; units.json kind not flipped. */
uint32_t tk5_algo_float60_then(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    uint32_t prepped = tk5_algo_f60_prep(d);                 /* .lst +0xa r0=r3; +0xc call rel 69354 → VA 0x1E2BD84 */
    uint32_t cmpres = tk5_algo_f60_cmp(prepped, 0x42700000u); /* .lst +0x10 r1=60.0f; +0x16 call rel 66846 → VA 0x1E2B3C2 */
    return tk5_algo_f60_tail(a, b, 10u, c, cmpres);           /* .lst +0x1a r2=10; +0x1c [sp]=r0; +0x1e..+0x22 r0=r6,r1=r5,r3=r4; +0x24 call rel −334 → VA 0x1E1AD62 */
}

/* Declare-only: .lst +0xc/+0x24 calls next-insn PC-relative → VA 0x1E3DAEA (FUN_01e3daea size 64).
 * Outside this Gate A unit → declare-only. Args mirror .lst r0/r1/r2 at each call site:
 * call1 ([obj], 8, obj+36); call3 ([obj], 18, 0). Naive base+rel would mis-resolve; next-insn rule AUTHORITATIVE. */
uint32_t tk5_algo_obj_method_call(uint32_t first, uint32_t second, uint32_t third);
/* Device-side NON_MATCHING draft of FUN_01e40b34 (Gate A stock_size=20 AUTHORITATIVE) —
 * obj method mid: clear bit (1<<mode) from word at obj+116 if set. Fully inline closed rts.
 * ABI: r0=obj, r1=mode. INCLUDE_ASM keep; units.json kind not flipped. */
void tk5_algo_obj_method_mid(void *obj, uint32_t mode)
{
    volatile uint32_t *const word = (volatile uint32_t *)((uintptr_t)obj + 116u); /* .lst +0x0 [r0+116] */
    uint32_t cur = *word;                                        /* .lst +0x0 r2=[r0+116] */
    uint32_t bit = 1u << mode;                                   /* .lst +0x2 r3=1; +0x4 r1=r3<<r1 */

    if ((cur & bit) == 0u)                                       /* .lst +0x8 if ((r2&r1)==0) → rts */
        return;
    *word = cur & ~bit;                                          /* .lst +0xc r1=r2&~r1; +0x10 [r0+116]=r1 */
}

/* Device-side draft of FUN_01e40bbc (Gate A stock_size=42 AUTHORITATIVE) — algo obj method-arm leaf.
 * .lst: [--sp]={rets,r4}; r4=r0=obj; call method_call([obj], 8, obj+36) → VA 0x1E3DAEA (+0xc);
 *       if b[obj+61] != 1 → call method_mid(obj, 1) → VA 0x1E40B34 (+0x1c);
 *       call method_call([obj], 18, 0) → VA 0x1E3DAEA again (+0x24); epilogue.
 * Helpers outside Gate A → declare-only. Matching-C unrealistic (exact PC-relative call encodings +
 * fixed register assignment) → NON_MATCHING; INCLUDE_ASM keep; units.json kind not flipped. */
void tk5_algo_obj_method_arm(void *obj)
{
    volatile uint32_t *const o = (volatile uint32_t *)obj;   /* .lst +0x2 r4=r0 */

    tk5_algo_obj_method_call(o[0], 8u, (uint32_t)((uintptr_t)obj + 36u)); /* .lst +0x4..+0xc: r0=[r4+0]; r1=8; r2=r4+36; call rel −12514 → VA 0x1E3DAEA */
    if (*(const volatile uint8_t *)(const void *)((uintptr_t)obj + 61u) != 1u) { /* .lst +0x10/+0x14: r0=b[r4+61]; if (r0==1) → epilogue */
        tk5_algo_obj_method_mid(obj, 1u);                    /* .lst +0x18..+0x1c: r1=1; r0=r4; call rel −166 → VA 0x1E40B34 */
        tk5_algo_obj_method_call(o[0], 18u, 0u);             /* .lst +0x1e..+0x24: r0=[r4+0]; r1=18; r2=0; call rel −12538 → VA 0x1E3DAEA */
    }
}

/* Declare-only: .lst +0x1c call rel +2895696, next-insn PC-relative → VA 0x2106EF0 (ROM memset).
 * Outside Gate A (no units.json row) → declare-only. Naive base+rel would mis-resolve;
 * next-insn rule is AUTHORITATIVE. */
void tk5_algo_rom_memset(void *dst, int val, uint32_t n);

/* Device-side draft of FUN_01e43f80 (Gate A stock_size=42 AUTHORITATIVE) — slot registry bind leaf.
 * .lst: [--sp]={rets,r4}; r0=104(0x68); call alloc → VA 0x1E32B3A (FUN_01e32b3a size 10; reuses the
 *       sibling declare-only tk5_algo_slot_alloc124 — same helper VA, here the size arg is 0x68 not 0x124);
 *       r4=handle; [0x3AB0+156]=handle (base literal 0x3AB0 is an absolute pointer per stock .lst);
 *       if handle==0 → epilogue (+0x28, forward disp +18 from next-insn +0x16);
 *       r1=0; r2=104; r0=handle; call rom_memset → VA 0x2106EF0 (next-insn +0x20 rel +2895696);
 *       [handle+96]=0x1E036F6 (fn VA lit). Helpers outside Gate A → declare-only.
 * Matching-C unrealistic (exact PC-relative call encodings + fixed register assignment) → NON_MATCHING;
 * INCLUDE_ASM keep; units.json kind not flipped. */
void tk5_algo_slot_3ab0_bind(void)
{
    volatile uint32_t *const reg = (volatile uint32_t *)(uintptr_t)0x3AB0u; /* .lst +0xa r0=15024 */
    uint32_t handle;

    handle = tk5_algo_slot_alloc124(0x68u);                  /* .lst +0x2/+0x4: r0=104; call rel −70734 → VA 0x1E32B3A */
    reg[39] = handle;                                        /* .lst +0xa..+0x10: [0x3AB0+156]=r4 (word idx 156/4=39) */
    if (handle == 0u)                                        /* .lst +0x14 if (r4==0) → +0x28 epilogue */
        return;
    tk5_algo_rom_memset((void *)(uintptr_t)handle, 0, 104u); /* .lst +0x16..+0x1c: r1=0; r2=104; r0=r4; call rel +2895696 → VA 0x2106EF0 */
    *(volatile uint32_t *)(uintptr_t)(handle + 96u) = 0x1E036F6u; /* .lst +0x20/+0x26: r0=fn VA lit 0x1E036F6; [r4+96]=r0 */
}

/* Declare-only helper for FUN_01e20e1a: .lst +0x6 bare (−70) next-insn → VA 0x1E20DDC
 * (FUN_01e20ddc size 62; has `call r5` — leave undeepened). */
extern int tk5_algo_call_20ddc(uint32_t key, uint8_t *out, uint32_t one); /* VA 0x1E20DDC */

/* Device-side NON_MATCHING draft of FUN_01e20e1a (Gate A stock_size=16 AUTHORITATIVE) —
 * algo key get wrapper: call @0x1E20DDC with third=1; return 1 if helper==0 else 0.
 * Soft-only; INCLUDE_ASM keep; units.json kind not flipped. */
int tk5_algo_key32_get(uint32_t key, uint8_t *out)
{
    int r;

    r = tk5_algo_call_20ddc(key, out, 1u);               /* .lst +0x2 r2=1; +0x4 r4=1; +0x6 bare → VA 0x1E20DDC */
    if (r == 0)                                          /* .lst +0x8 if (r0 == 0) keep r4=1 */
        return 1;
    return 0;                                            /* .lst +0xa r4=0; +0xc r0=r4 */
}
/* Declare-only helper for FUN_01e20ede: .lst +0xe bare (−76) next-insn → VA 0x1E20EA2
 * (FUN_01e20ea2 size 60; has `call r6` + ROM `97 f3` — leave undeepened). */
extern int tk5_algo_call_20ea2(uint32_t key, uint8_t *slot, uint32_t one); /* VA 0x1E20EA2 */

/* Device-side NON_MATCHING draft of FUN_01e20ede (Gate A stock_size=26 AUTHORITATIVE) —
 * algo key put wrapper: park val at sp+3; call @0x1E20EA2 with third=1; return 1 iff helper==0.
 * Soft-only; INCLUDE_ASM keep; units.json kind not flipped. */
uint32_t tk5_algo_key32_put(uint32_t key, uint8_t val)
{
    uint8_t slot;
    int r;

    slot = val;                                          /* .lst +0x4: b[sp+3]=r1 */
    r = tk5_algo_call_20ea2(key, &slot, 1u);             /* .lst +0x8..+0xe: r1=&slot; r2=1; r4=1; bare → VA 0x1E20EA2 */
    if (r == 0)                                          /* .lst +0x10 if (r0 == 0) keep r4=1 */
        return 1u;
    return 0u;                                           /* .lst +0x12 r4=0; +0x14 r0=r4 */
}

/* Device-side NON_MATCHING draft of FUN_01e20f74 (Gate A stock_size=40 AUTHORITATIVE) —
 * algo key32 nibble-RMW leaf. .lst: [--sp]={rets,r4}; sp+=−4 (4-byte stack frame, byte slot at
 * sp+3); r4=r0=bits; r1=&slot; r0=32; call get(32,&slot) → VA 0x1E20E1A (+0xc if r0==0 → +0x24
 * epilogue, returns 0 — put NOT called on miss); else r0=b[sp+3]; r0&=15; insert(r4,p:4,l:28);
 * b[sp+3]=r0; r1=r0.b0; r0=32; call put(32,new byte) → VA 0x1E20EDE; epilogue returns put result.
 * Helpers outside Gate A → declare-only. Matching-C unrealistic (exact PC-relative call encodings +
 * fixed register assignment) → NON_MATCHING; INCLUDE_ASM keep; units.json kind not flipped. */
uint32_t tk5_algo_key32_nibble_rmw(uint32_t bits)
{
    uint8_t slot = 0u;                                      /* .lst +0x2/+0x6: stack byte at sp+3 (r1=&slot) */

    if (tk5_algo_key32_get(32u, &slot) == 0)                /* .lst +0x8..+0xa: r0=32; call rel −358 → VA 0x1E20E1A */
        return 0u;                                          /* .lst +0xc if r0==0 → +0x24 epilogue ({pc,r4}=[sp++], r0=0) */
    slot = (uint8_t)((slot & 0x0fu) | ((bits << 4) & 0xf0u)); /* .lst +0xe..+0x1a: b[sp+3]; &15; insert(r4,p:4,l:28); store */
    return tk5_algo_key32_put(32u, slot);                   /* .lst +0x1e/+0x20/+0x22: r1=r0.b0; r0=32; call rel −186 → VA 0x1E20EDE */
}

/* Device-side NON_MATCHING draft of FUN_01e20f9c (Gate A stock_size=48 AUTHORITATIVE) —
 * algo key35 nibble-RMW leaf, sibling of tk5_algo_key32_nibble_rmw. Reuses the SAME declare-only
 * helpers above (tk5_algo_key32_get → VA 0x1E20E1A; tk5_algo_key32_put → VA 0x1E20EDE): call1
 * next-insn PC-relative (+0xc, rel −398) and call2 (+0x24, rel −226); naive base+rel would
 * mis-resolve to 0x1E20E0E / 0x1E20EBA — next-insn rule AUTHORITATIVE. .lst: [--sp]={rets,r4};
 * sp+=−4 (byte slot at sp+3); r4=r0=bits; call get(35,&slot) → miss returns 0 (put NOT called on
 * miss, mirroring sibling); else slot=(slot&207)|(bits<<4), b[sp+3]=r0.b0; put(35,r0.b0) → VA
 * 0x1E20EDE; epilogue normalizes put result to 1/0 (r1=put_ret; r0=1; keep 1 iff r1!=0 else r0=0).
 * Matching-C unrealistic (exact PC-relative call encodings + fixed register assignment) → NON_MATCHING;
 * INCLUDE_ASM keep; units.json kind not flipped. */
uint32_t tk5_algo_key35_nibble_rmw(uint32_t bits)
{
    uint8_t slot = 0u;                                      /* .lst +0x2/+0x6: stack byte at sp+3 (r1=&slot) */

    if (tk5_algo_key32_get(35u, &slot) == 0)                /* .lst +0x8..+0xa: r0=35; call rel −398 → VA 0x1E20E1A */
        return 0u;                                          /* .lst +0xc if r0==0 → +0x2a epilogue (put NOT called on miss) */
    slot = (uint8_t)((slot & 207u) | (bits << 4));          /* .lst +0xe..+0x1c: b[sp+3]; &=207; |=r4<<4; b[sp+3]=r0.b0 */
    {
        uint32_t put_ret = tk5_algo_key32_put(35u, slot);   /* .lst +0x1e..+0x22: r1=r0.b0; r0=35; call rel −226 → VA 0x1E20EDE */
        return (put_ret != 0u) ? 1u : 0u;                   /* .lst +0x24..+0x2a: normalize put result to 1/0; epilogue */
    }
}

/* Device-side NON_MATCHING draft of FUN_01e444b8 (Gate A stock_size=40 AUTHORITATIVE) —
 * algo table rank>=key store leaf, sibling of tk5_algo_table_rank_gt / tk5_algo_key35_nibble_rmw.
 * .lst: r2=lit 0x1710 base (+0x0); r1=0 count (+0x6); loop @+0x8: word-load w/ stride-20
 * writeback ("[r2++=20]" — load at cursor, then advance the cursor 20 bytes per slot, per the
 * FUN_01e0c81e convention); if word >= key (r0) → break to epilogue (@+0xc); else r1+=1 (@+0x10)
 * and loop while r1<6 (@+0x12). Epilogue @+0x16: r0=5 fallback; if r1!=6 → r0=r1 (@+0x1c), so
 * rank = (r1==6) ? 5 : r1. Store byte b[0x5604]=r0 (@+0x1e r1=22020 lit + @+0x24); return rank
 * in r0 (@+0x26 rts). Fully inline — no outside helpers (size rule: Gate A stock_size=40
 * AUTHORITATIVE). Matching-C unrealistic (absolute base-literal encodings at +0x0/+0x1e + fixed
 * register assignment) → NON_MATCHING; INCLUDE_ASM keep; units.json kind not flipped. */
uint32_t tk5_algo_rank_ge_store(uint32_t key)
{
    volatile uint8_t *cursor = (volatile uint8_t *)(uintptr_t)0x1710u; /* .lst +0x0: r2=5904 (lit 0x1710) — table base */
    uint32_t rank = 0u;                                                /* .lst +0x6: r1=0 — count of slots below key */

    for (;;) {
        uint32_t word = *(const volatile uint32_t *)(const void *)cursor; /* .lst +0x8: r3=[r2++=20] — word-load w/ stride-20 writeback */
        cursor += 20u;                                                    /* same insn advances the cursor one slot (stride 20 bytes) */
        if (word >= key)                                                   /* .lst +0xc: if (r3 >= r0) → break to epilogue @+0x16 */
            break;
        rank += 1u;                                                         /* .lst +0x10: r1 += 1 */
        if (rank < 6u)                                                      /* .lst +0x12: ifs (r1 < 6) → loop @+0x8; else fall through to epilogue */
            continue;
        break;
    }
    {
        uint32_t final_rank;
        final_rank = (rank == 6u) ? 5u : rank;                              /* .lst +0x16 r0=5; +0x18 if (r1==6) → skip overwrite; +0x1c r0=r1 */
        *(volatile uint8_t *)(uintptr_t)0x5604u = (uint8_t)final_rank;      /* .lst +0x1e r1=22020 (0x5604); +0x24 b[r1+0]=r0 — low byte store */
        return final_rank;                                                  /* .lst +0x26: rts — returns rank in r0 */
    }
}

/* Device-side NON_MATCHING draft of FUN_01e3fd54 (Gate A stock_size=48 AUTHORITATIVE) —
 * algo list find-by-half leaf, sibling of tk5_algo_list_prev_or_zero / tk5_algo_rank_ge_store.
 * .lst: prologue [--sp]={rets,r4}; r3=lit 0x4F28 base (+0x2); r2=b[r3+114] flag byte (+0x8);
 *       r1=r0 key saved (+0xc); r0=0 default return (+0xe). if flag==0 → epilogue returns 0 (+0x10).
 *       head r2=[r3+116] (+0x12); r3 += 116 → sentinel = address of the head slot (+0x14);
 *       if head==sentinel → return 0 (empty list, +0x16). Walk: r4=h[r2+116] halfword (+0x1a);
 *       if r4==r1(key) → match (+0x1e): r0=r2−52 (+0x2a), epilogue returns node−52; else
 *       node=[node+0] (+0x22) and loop while node!=sentinel (+0x24). Miss → 0.
 * Fully inline — no outside helpers, per size rule (Gate A stock_size=48 AUTHORITATIVE); the
 * .lst window contains no direct/indirect calls. Matching-C unrealistic (absolute base-literal
 * load encoding at +0x2 + fixed register assignment) → NON_MATCHING; INCLUDE_ASM keep;
 * units.json kind not flipped (`asm`, note INCLUDE_ASM, stock_size=48). */
uint32_t tk5_algo_list_find_by_half(uint32_t key)
{
    const volatile uint8_t *const base = (const volatile uint8_t *)(uintptr_t)0x4F28u; /* .lst +0x2: r3=20264 (lit 0x4F28) — registry base */

    if (base[114] == 0u)                                    /* .lst +0x8 r2=b[r3+114] (u); +0xc r1=r0 key; +0xe r0=0; +0x10 if (r2==0) → epilogue, return 0 */
        return 0u;
    {
        uintptr_t node = *(const volatile uint32_t *)(const void *)(base + 116); /* .lst +0x12: r2=[r3+116] — list head */
        const uintptr_t sentinel = (uintptr_t)(base + 116);                       /* .lst +0x14: r3 += 116 → cursor bound = address of the head slot */

        while (node != sentinel) {                             /* .lst +0x16 if (r2==r3) → return 0 on empty; +0x24 if (r2!=r3) → loop @+0x1a */
            if (*(const volatile uint16_t *)(const void *)(node + 116) == key) /* .lst +0x1a r4=h[r2+116] (u) zero-extended; +0x1e if (r4==r1) → match */
                return (uint32_t)(node - 52u);                  /* .lst +0x2a: r0=r2−52; epilogue returns node−52 in r0 */
            node = *(const volatile uint32_t *)(const void *)node; /* .lst +0x22: r2=[r2+0] — next link, walk until sentinel */
        }
    }
    return 0u;                                                 /* miss/empty → 0 (.lst +0xe r0=0 pre-set) */
}

/* Declare-only: .lst +0x1a call rel −2948, next-insn PC-relative → VA 0x1E3EA42
 * (FUN_01e3ea42 stock_size=62 in units.json). Outside this Gate A unit → declare-only body.
 * Naive base+rel would mis-resolve; the next-insn rule is AUTHORITATIVE:
 * 0x1E3F5A8 + 0x1e (next insn) − 2948 = 0x1E3EA42. */
uint32_t tk5_algo_obj_flag_helper(void *obj, uint32_t mode);

/* Device-side NON_MATCHING draft of FUN_01e3f5a8 (Gate A stock_size=48 AUTHORITATIVE) —
 * algo obj flag-probe leaf, sibling of tk5_algo_list_find_by_half / tk5_algo_rank_ge_store.
 * .lst: prologue [--sp]={rets} (+0x0); r2=r0=obj saved (+0x2); head r1=[r2+0] (+0x4);
 *       flag b[head+347] (u) (+0x6); r0=0 default return pre-set (+0xa).
 *       if flag==0 → epilogue returns 0 (+0xc/+0x2e).
 *       byte b[head+348] (u) (+0xe); if ==1 → epilogue returns 0 (+0x12).
 *       r1=9 mode (+0x16); r0=obj first arg (+0x18); call helper(obj, 9) → VA 0x1E3EA42
 *       (next-insn PC-relative, +0x1a); r1=ret saved (+0x1e); r2=mask 0xFF80 (+0x20);
 *       r0=1; if ((ret & mask) != 0) keep 1 else r0=0 (+0x26..+0x2c); epilogue.
 * Helper outside Gate A → declare-only. Matching-C unrealistic (exact PC-relative call
 * encoding + fixed register assignment) → NON_MATCHING; INCLUDE_ASM keep; units.json
 * kind not flipped (`asm`, note INCLUDE_ASM, stock_size=48). */
uint32_t tk5_algo_obj_flag_probe(void *obj)
{
    volatile uint8_t *const o = (volatile uint8_t *)obj;                        /* .lst +0x2: r2=r0 obj saved */
    uintptr_t head = *(const volatile uint32_t *)(const void *)o;               /* .lst +0x4: r1=[r2+0] — head word ptr */

    if (*(const volatile uint8_t *)(head + 347) == 0u)                          /* .lst +0x6/+0xa/+0xc: b[r1+347]; r0=0; if (r3==0) → epilogue return 0 */
        return 0u;
    if (*(const volatile uint8_t *)(head + 348) == 1u)                          /* .lst +0xe/+0x12: b[r1+348]; if (r1==1) → epilogue return 0 */
        return 0u;
    {
        uint32_t ret = tk5_algo_obj_flag_helper((void *)o, 9u);                 /* .lst +0x16..+0x1a: r1=9; r0=r2=obj; call rel −2948 → VA 0x1E3EA42 (next-insn PC-relative) */
        return ((ret & 0xFF80u) != 0u) ? 1u : 0u;                               /* .lst +0x1e..+0x2c: r1=ret; r2=0xFF80; r0=1; if ((r1&r2)!=0) keep 1 else r0=0 */
    }
}

/* Declare-only: .lst +0x28 call rel −20504, next-insn PC-relative → VA 0x1E3CB0A
 * (FUN_01e3cb0a stock_size=112 in units.json). Outside this Gate A unit → declare-only body.
 * Naive base+rel would mis-resolve to 0x1E3CADE; the next-insn rule is AUTHORITATIVE:
 * 0x1E41AF6 + 0x2c (next insn) − 20504 = 0x1E3CB0A. */
void tk5_algo_pack_cb0a(uint32_t cmd, uint32_t len, uint32_t tag, void *saved_a0, void *saved_a1); /* .lst call → VA 0x1E3CB0A (declare-only) */

/* Device-side NON_MATCHING draft of FUN_01e41af6 (Gate A stock_size=48 AUTHORITATIVE) —
 * algo arg-pack trampoline leaf, sibling of tk5_algo_obj_flag_probe.
 * .lst: prologue [--sp]={rets,r6-r4} (+0x0); sp−=24 frame (+0x2); r4=r1 a1 saved (+0x4);
 *       r5=r0 a0 saved (+0x6). Pulls 3 caller-stack args: r0=[sp+48] (+0x8), r1=[sp+44]
 *       (+0xa), r6=[sp+40] (+0xc); packs into frame slots [sp+20]/[sp+16]/[sp+12]
 *       (+0xe..+0x12) and stores orig r3/r2 at [sp+8]/[sp+4] (+0x14/+0x16).
 *       Lit call args: r0=0x400006 wide-lit (+0x18), r1=8 (+0x1e), r2=0x2012 wide-lit
 *       (+0x20); [sp]=r4 (saved a1, +0x24); r3=r5 (saved a0, +0x26). Call rel −20504
 *       → VA 0x1E3CB0A (next-insn PC-relative AUTHORITATIVE: base+0x2c−20504; naive
 *       base+rel would mis-resolve to 0x1E3CADE). Epilogue sp+=24 (+0x2c); restore
 *       {pc,r6-r4}=[sp++] (+0x2e). Matching-C unrealistic (exact PC-relative call
 *       encoding + fixed register/stack-slot assignment) → NON_MATCHING; INCLUDE_ASM
 *       keep; units.json kind not flipped (`asm`, note INCLUDE_ASM, stock_size=48). */
void tk5_algo_pack_call_cb0a(uint32_t a0, uint32_t a1)
{
    /* .lst +0x4/+0x6: r4=r1, r5=r0 — both caller args saved before the pack. */
    volatile uint32_t saved_a1 = a1;                                              /* .lst +0x4: r4=r1 (saved) */
    volatile uint32_t saved_a0 = a0;                                              /* .lst +0x6: r5=r0 (saved) */

    /* .lst +0x8..+0x16: caller-stack args [sp+48]/[sp+44]/[sp+40] are pulled and
     * packed into frame slots [sp+20]/[sp+16]/[sp+12]; orig r3/r2 stored at
     * [sp+8]/[sp+4]. Frame layout is stock-ABI plumbing — modeled as pass-through. */

    tk5_algo_pack_cb0a(0x400006u, 8u, 0x2012u,                                    /* .lst +0x18..+0x20: r0=4194310 (lit 0x400006); r1=8; r2=8211 (lit 0x2012) */
                       (void *)(uintptr_t)saved_a0,                               /* .lst +0x26: r3=r5 (saved a0) */
                       (void *)(uintptr_t)saved_a1);                              /* .lst +0x24: [sp]=r4 (saved a1) */
    (void)saved_a1; (void)saved_a0;                                               /* keep saved-arg semantics visible for readers */
}

/* Declare-only: .lst +0xe call rel −912, next-insn PC-relative → VA 0x1E09660.
 * No units.json row / no FUN body in Gate A; naive base+rel would mis-resolve to
 * 0x1E09650 (the nearby-unit trap). Next-insn rule AUTHORITATIVE:
 * 0x1E099E0 + 0x10 (next insn) − 912 = 0x1E09660. */
int32_t tk5_algo_table_slot_bind_helper(void *desc_table, void *handle_slot);

/* Declare-only: .lst +0x1c call rel −502, next-insn PC-relative → VA 0x1E09808
 * (FUN_01e09808 stock_size=58 in units.json; body outside this Gate A unit).
 * 0x1E099E0 + 0x1e (next insn) − 502 = 0x1E09808. */
int32_t tk5_algo_table_slot_enable_helper(void *ptr, uint32_t mode);

/* Declare-only: .lst +0x22 call rel −272, next-insn PC-relative → VA 0x1E098F4.
 * No units.json row / no FUN body in Gate A; naive base+rel would mis-resolve to
 * 0x1E098F2. Next-insn rule AUTHORITATIVE: 0x1E099E0 + 0x24 (next insn) − 272 = 0x1E098F4. */
void tk5_algo_table_slot_release_helper(void *ptr);

/* Device-side NON_MATCHING draft of FUN_01e099e0 (Gate A stock_size=50 AUTHORITATIVE) —
 * algo table-slot probe leaf, sibling of tk5_algo_pack_call_cb0a / tk5_algo_obj_flag_probe.
 * .lst: +0x0 r0=lit 0x1E38640 (desc-table VA); +0x6 r4=lit 0x8B0 (handle slot); +0xc r1=r4;
 *       +0xe call rel −912 → VA 0x1E09660. +0x10 r1=ret saved; +0x12 r0=−1 preset;
 *       +0x14 if (r1==0) goto +0x18 skips the epilogue → ret!=0 falls through and returns −1
 *       (Ghidra wave107-force.txt corroborates: `if (iVar1 != 0) return ...0xffffffff`;
 *       the prep-doc sketch line "ret==0 → −1" is inverted — .lst is PRIMARY).
 *       +0x18 r0=[r4+0] handle ptr; +0x1a r1=3; +0x1c call rel −502 → VA 0x1E09808.
 *       +0x1e if (r0==0) goto +0x28 success path. ret2!=0: +0x20 reloads [r4+0];
 *       +0x22 call rel −272 → VA 0x1E098F4; +0x24 r0=−2; epilogue.
 *       Success: +0x28 r0=1; +0x2a b[r5+1085]=r0 (1085=0x43D); +0x2e r0=0; epilogue.
 *       r5 is live-in — NOT set anywhere in the 50-byte Gate A window → modeled as the
 *       incoming ctx arg (provenance UNVERIFIED, accepted per prep). Epilogues restore
 *       {pc,r5,r4}=[sp++]; stock-ABI plumbing, implicit. Matching-C unrealistic (absolute
 *       literal bases + fixed register assignment) → NON_MATCHING; INCLUDE_ASM keep;
 *       units.json kind not flipped (`asm`, note INCLUDE_ASM, stock_size=50). */
int32_t tk5_algo_table_slot_probe(void *ctx)
{
    int32_t ret = tk5_algo_table_slot_bind_helper((void *)(uintptr_t)TK5_ALGO_DESC_VA,  /* .lst +0x0: r0=31688256 (lit 0x1E38640); +0xe call rel −912 → VA 0x1E09660 */
                                                  (void *)(uintptr_t)0x8B0u);            /* .lst +0x6: r4=2224 (lit 0x8B0 handle slot); +0xc r1=r4 — second arg */

    if (ret != 0)                                                                        /* .lst +0x10..+0x16: r1=ret saved; r0=−1 preset; if (r1==0) goto +0x18 skips epilogue → ret!=0 returns −1 */
        return -1;

    {
        void *ptr = *(void *volatile *)(uintptr_t)0x8B0u;                                /* .lst +0x18: r0=[r4+0] — handle ptr loaded from RAM slot 0x8B0 */
        int32_t ret2 = tk5_algo_table_slot_enable_helper(ptr, 3u);                       /* .lst +0x1a/+0x1c: r1=3; call rel −502 → VA 0x1E09808 (FUN_01e09808 size 58) */

        if (ret2 != 0) {                                                                 /* .lst +0x1e: if (r0==0) goto +0x28 success; ret2!=0 falls through to release path */
            void *ptr2 = *(void *volatile *)(uintptr_t)0x8B0u;                           /* .lst +0x20: r0=[r4+0] — same slot reloaded as helper3 arg */
            tk5_algo_table_slot_release_helper(ptr2);                                    /* .lst +0x22: call rel −272 → VA 0x1E098F4 */
            return -2;                                                                   /* .lst +0x24/+0x26: r0=−2 preset; epilogue returns −2 */
        }
    }

    *(volatile uint8_t *)((uintptr_t)ctx + 1085u) = 1u;                                  /* .lst +0x28..+0x2a: r0=1; b[r5+1085]=r0 (1085=0x43D); r5 live-in → ctx arg */
    return 0;                                                                            /* .lst +0x2e/+0x30: r0=0 preset; epilogue returns 0 */
}

/* Device-side draft of FUN_01e34eee (Gate A stock_size=52 AUTHORITATIVE) — parse decimal
 * digits from *pp, advance *pp, return accumulator. Fully inline. INCLUDE_ASM keep. */
int32_t tk5_algo_parse_digits(uint8_t **pp)
{
    uint8_t *p = *pp;                                       /* .lst +0x2: r2=[r0] */
    uint32_t d0 = *p++;                                     /* .lst +0x4: r1=b[r2++] */
    int32_t dig = (int32_t)d0 - 48;                         /* .lst +0x8..+0xa */
    int32_t acc = 0;                                        /* .lst +0xc: r1=0 */

    if ((uint32_t)dig > 9u)                                 /* .lst +0xe: if (r3>9) */
        return 0;                                           /* .lst +0x30: r0=r1 */

    for (;;) {
        *pp = p;                                            /* .lst +0x14: [r0]=r2 */
        {
            int32_t ch = (int8_t)p[-1];                     /* .lst +0x16: r4=b[r2-1] (s) */
            uint32_t next = *p++;                           /* .lst +0x1a: r5=b[r2++] */
            ch += acc * 10;                                 /* .lst +0x1e: r4 += r1*r3(10) */
            dig = (int32_t)next - 48;                       /* .lst +0x22..+0x26 */
            acc = ch - 48;                                  /* .lst +0x28: r1=r4-48 */
            if ((uint32_t)dig >= 10u)                       /* .lst +0x2c: ifs (r5<10) loop */
                break;
        }
    }
    return acc;                                             /* .lst +0x30: r0=r1 */
}

/* Device-side NON_MATCHING draft of FUN_01e164e6 (Gate A stock_size=54 @ 0x1E164E6 AUTHORITATIVE) —
 * algo word-walk compare leaf, sibling of tk5_algo_range_walk_verify / tk5_algo_parse_digits.
 * .lst: +0x0 prologue [--sp]={rets,r8-r4}; +0x2 r5=r2 (count); +0x4 r6=r1 (words);
 *       +0x6 r4=r0 (seed/a0 saved); +0x8 r7=−1; +0xa r8=lit 0x358637BD (897988541).
 *       Loop head +0x10: r7+=1; +0x12 ifs (r7>=r5) → +0x30 exhaustion. Body: +0x16 r0=[r6++=4]
 *       word load w/ post-increment; +0x1a r1=r4; +0x1c call rel 87456 → VA 0x1E20FD6 (declare-only,
 *       next-insn PC-relative AUTHORITATIVE); +0x20 call → VA 0x1E1EAA2 (r0/r1 carried from prior
 *       setup — no re-arm between the two calls); +0x24 r1=r8; +0x26 call → VA 0x1E20ACF.
 *       +0x2a ifs (r0 > −1) → loop head (+0x10); else +0x2e goto +0x32 skips the exhaustion store —
 *       mismatch returns r4 = original a0/seed. Exhaustion: +0x30 r4=0; +0x32 r0=r4; epilogue.
 *       Naive base+rel would mis-resolve the three calls to 0x1E2BAA6 / 0x1E2703A / 0x1E2B08E —
 *       the next-insn rule is AUTHORITATIVE (0x1E164E6 + call_site_off + 4 + unsigned tag).
 *       Helpers outside Gate A → declare-only (no units.json rows for their VAs). Matching-C
 *       unrealistic (exact PC-relative call encodings + fixed register assignment) → NON_MATCHING;
 *       INCLUDE_ASM keep; units.json kind not flipped (`asm`, stock_size=54). */
uint32_t tk5_algo_word_walk_cmp(uint32_t seed, const uint32_t *words, uint32_t count)
{
    const uint32_t magic = 0x358637BDu;                     /* .lst +0xa: r8 = 897988541 (lit 0x358637BD) */
    int32_t i = -1;                                         /* .lst +0x8: r7 = −1 — pre-increment loop counter */

    for (;;) {
        i += 1;                                             /* .lst +0x10: r7 += 1 (loop head) */
        if ((uint32_t)i >= count)                           /* .lst +0x12: ifs (r7 >= r5) → exhaustion */
            return 0u;                                      /* .lst +0x30/+0x32: r4=0; r0=r4; epilogue — ret 0 on full walk */

        uint32_t prev = words[i];                           /* .lst +0x16: r0=[r6++=4] — word load w/ cursor post-inc (i indexes the same walk) */
        prev = tk5_algo_word_walk_helper1(prev, seed);      /* .lst +0x1a/+0x1c: r1=r4; call rel 87456 → VA 0x1E20FD6 (declare-only) */
        prev = tk5_algo_word_walk_helper2(prev, seed);      /* .lst +0x20: call → VA 0x1E1EAA2 — r0/r1 carried from prior setup, no re-arm between calls */
        int32_t cmpres = tk5_algo_word_walk_magic_cmp(prev, magic); /* .lst +0x24/+0x26: r1=r8; call → VA 0x1E20ACF (declare-only) */

        if (cmpres > -1)                                    /* .lst +0x2a: ifs (r0 > −1) → loop head +0x10 — match/continue */
            continue;
        return seed;                                        /* .lst +0x2e/+0x32: goto skips r4=0 store; r0=r4 — mismatch returns original a0/seed */
    }
}

/* Declare-only helpers for FUN_01e19a8e (outside Gate A / gap+ROM):
 * +0x6 bf f3 next-insn 0x1E19A8E+0x6+4+(−16020) → VA 0x1E15C04 (no units row — gap OK).
 * +0x12 97 f3 tag 2ed462 → ROM VA 0x20ED462 (=0x1E00000+tag); ≠ tk5_algo_rom_memset@0x2106EF0. */
uint32_t tk5_algo_call_15c04(uint32_t nbytes); /* .lst +0x6 → VA 0x1E15C04 (declare-only) */
void     tk5_algo_rom_20ed462(void *dst, uint32_t fill, uint32_t n); /* .lst +0x12 → ROM 0x20ED462 */

/* Device-side NON_MATCHING draft of FUN_01e19a8e (Gate A stock_size=26 @ 0x1E19A8E
 * AUTHORITATIVE) — product nbytes=a*b, alloc, optional ROM zero-fill, return ptr.
 * .lst: +0x0 prologue {rets,r5,r4}; +0x2 r4=r1*r0; +0x4 r0=r4; +0x6 bf f3 → 0x1E15C04;
 * +0xa r5=r0; +0xc if(r5==0)→+0x16; +0xe r1=0; +0x10 r2=r4; +0x12 97 f3 → 0x20ED462;
 * +0x16 r0=r5; +0x18 {pc,r5,r4}=[sp++]. Deepens existing declare-only tk5_algo_call_19a8e
 * (callers in tk5_algo_obj_alloc_fill_f1). Matching-C unrealistic (exact call encodings) →
 * NON_MATCHING; INCLUDE_ASM keep; units.json kind not flipped (`asm`, stock_size=26). */
uint32_t tk5_algo_call_19a8e(uint32_t a, uint32_t b)
{
    uint32_t nbytes = b * a;                                   /* .lst +0x2: r4 = r1 * r0 */
    uint32_t ptr = tk5_algo_call_15c04(nbytes);                /* .lst +0x4/+0x6: r0=r4; call → VA 0x1E15C04 */

    if (ptr == 0u)                                             /* .lst +0xa/+0xc: r5=r0; if (r5 == 0) → +0x16 */
        return 0u;                                             /* .lst +0x16/+0x18: r0=r5; epilogue */

    tk5_algo_rom_20ed462((void *)(uintptr_t)ptr, 0u, nbytes);  /* .lst +0xe..+0x12: r1=0; r2=r4; r0=ptr; ROM @0x20ED462 */
    return ptr;                                                /* .lst +0x16/+0x18: r0=r5; epilogue */
}

/* Device-side draft of FUN_01e1af74 (Gate A stock_size=54 AUTHORITATIVE) — alloc/fill
 * object leaf. Helper @0x1E19A8E deepened as tk5_algo_call_19a8e; @0x1E15BD4 declare-only.
 * bf f3 next=call_site+4+signed. Both +0x8 and +0x14 land on same VA 0x1E19A8E — one name.
 * INCLUDE_ASM keep. */
uint32_t tk5_algo_obj_alloc_fill_f1(uint32_t a0)
{
    uint32_t obj;

    obj = tk5_algo_call_19a8e(1u, 44u);                     /* .lst +0x4/+0x6/+0x8: r0=1; r1=44; call → VA 0x1E19A8E */
    if (obj == 0u)                                          /* .lst +0xe: if (r4 == 0) → epilogue ret 0 */
        return 0u;

    {
        uint32_t filled = tk5_algo_call_19a8e(a0, 4u);      /* .lst +0x10/+0x12/+0x14: r1=4; r0=a0; call → same VA */
        ((uint32_t *)(uintptr_t)obj)[1] = filled;           /* .lst +0x18: [r4+4] = r0 */
        if (filled == 0u) {                                 /* .lst +0x1a: if (r0 == 0) → teardown path */
            tk5_algo_call_15bd4(obj);                       /* .lst +0x2a/+0x2c: r0=r4; call → VA 0x1E15BD4 */
            return 0u;                                      /* .lst +0x30/+0x32: r4=0; r0=r4 */
        }
        ((uint32_t *)(uintptr_t)obj)[9] = a0;               /* .lst +0x1c: [r4+36] = r5 */
        {
            uint32_t f1 = 0xBF800000u;                       /* .lst +0x1e: r0 = 3212836864 (−1.0f) */
            ((uint32_t *)(uintptr_t)obj)[2] = f1;           /* .lst +0x24: [r4+8] = r0 */
            ((uint32_t *)(uintptr_t)obj)[3] = f1;           /* .lst +0x26: [r4+12] = r0 */
        }
        return obj;                                         /* .lst +0x28/+0x32: goto epilogue; r0=r4 */
    }
}

/* Device-side NON_MATCHING draft of FUN_01e35c3a (Gate A stock_size=54 @ 0x1E35C3A AUTHORITATIVE) —
 * algo wildcard byte-walk compare leaf, sibling of tk5_algo_word_walk_cmp / tk5_algo_parse_digits.
 * .lst: +0x0 prologue [--sp]={rets,r4}; +0x2 r2=0 index; loop head +0x4/+0x8: r4=b[r0+r2](u),
 *       r3=b[r1+r2](u). NUL guards: +0xc if(r4==0)→+0x2C (both-NUL check); +0xe if(r3==0)→+0x2E
 *       (ret r2+1 mismatch). Wildcards/equality: +0x10 if(r4==42 '*' )→continue; +0x14 if(r4==63 '?')
 *       →continue; +0x18 if(r3==42 '*')→continue; +0x1c if(r4==r3)→continue; +0x20 if(r3!=63 '?')
 *       →+0x2E ret r2+1 (else y=='?' falls through to continue). Advance: +0x24 r2+=1; +0x26
 *       if(r2!=-1)→loop head +0x4; wrap (+0x2a goto +0x32) → r0=0 ret. Exit blocks: +0x2C
 *       if(r3==0)→+0x32 r0=0 (both NUL match); +0x2E r0=r2+1; +0x30/+0x34 epilogues {pc,r4}=[sp++].
 * ASCII literals verified with on-disk printf: 42='*' ($((42)) → $(printf '\052')), 63='?'.
 * Fully inline — no helpers/calls (size rule: Gate A stock_size=54 AUTHORITATIVE). Matching-C
 * unrealistic (fixed register assignment + wrap-only loop exit encoding) → NON_MATCHING;
 * INCLUDE_ASM keep; units.json kind not flipped (`asm`, note INCLUDE_ASM, stock_size=54). */
uint32_t tk5_algo_wildcard_byte_cmp(const uint8_t *a, const uint8_t *b)
{
    uint32_t i = 0u;                                        /* .lst +0x2: r2=0 — byte index */

    for (;;) {
        uint8_t x = a[i];                                   /* .lst +0x4: r4=b[r0+r2] (u) */
        uint8_t y = b[i];                                   /* .lst +0x8: r3=b[r1+r2] (u) */

        if (x == 0u) {                                      /* .lst +0xc: if (r4 == 0) → +0x2C */
            if (y == 0u)                                     /* .lst +0x2C: if (r3 == 0) → +0x32 */
                return 0u;                                   /* .lst +0x32/+0x34: r0=0 — both NUL ⇒ match */
            return i + 1u;                                   /* .lst +0x2E/+0x30: r0=r2+1 — a ends first ⇒ mismatch len */
        }
        if (y == 0u)                                         /* .lst +0xe: if (r3 == 0) → +0x2E */
            return i + 1u;                                   /* .lst +0x2E/+0x30: r0=r2+1 — b ends first ⇒ mismatch len */

        if (x == 42u) continue;                              /* .lst +0x10: if (r4 == 42 '*') → +0x24 wildcard skip */
        if (x == 63u) continue;                              /* .lst +0x14: if (r4 == 63 '?') → +0x24 wildcard skip */
        if (y == 42u) continue;                              /* .lst +0x18: if (r3 == 42 '*') → +0x24 wildcard skip */
        if (x == y) continue;                                /* .lst +0x1c: if (r4 == r3) → +0x24 bytes equal ⇒ match step */
        if (y != 63u) return i + 1u;                         /* .lst +0x20: if (r3 != 63 '?') → +0x2E mismatch len */
        /* y == '?' ('?') falls through to the advance block — .lst +0x24 */

        i += 1u;                                             /* .lst +0x24: r2 += 1 */
        if (i != 0xFFFFFFFFu)                                /* .lst +0x26: if (r2 != -1) → loop head +0x4 */
            continue;
        break;                                               /* .lst +0x2a: goto +0x32 — index wrapped ⇒ full-walk match */
    }
    return 0u;                                               /* .lst +0x32: r0=0 — ret 0 means match */
}

/* Device-side NON_MATCHING draft of FUN_01e01e18 (Gate A stock_size=74 AUTHORITATIVE) —
 * xor-keyed byte walk with LFSR-ish key update. Fully inline closed {pc,r6-r4}.
 * ABI: r0=packed key, r1=dst, r2=n, r3=z (if z!=0: key ^= z>>2). INCLUDE_ASM keep. */
void tk5_algo_call_01e18(uint32_t packed, void *dst, uint32_t n, uint32_t z)
{
    uint8_t *p = (uint8_t *)dst;                             /* .lst +0x8 r1 */
    uint32_t key = packed;                                   /* .lst +0x0 r0 */
    uint32_t remain = n;                                     /* .lst +0x0 r2 */
    uint32_t mask = 0xFFFFEFDEu;                             /* .lst +0x14 r3 = −4130 */

    if (z != 0u) {                                           /* .lst +0x2 if (r3==0) skip */
        key ^= (z >> 2);                                     /* .lst +0x4/+0x6 */
    }

    {
        uint32_t b = p[0];                                   /* .lst +0x8 r3=b[r1] */
        b ^= key;                                            /* .lst +0xa */
        remain -= 1u;                                        /* .lst +0xc */
        *p++ = (uint8_t)b;                                   /* .lst +0xe b[r1++]=r3 */
        if (remain == 0u)                                    /* .lst +0x12 */
            return;
    }

    for (;;) {
        uint32_t r4 = key << 1;                              /* .lst +0x18 */
        uint32_t r0, r5, r6;

        r4 &= mask;                                          /* .lst +0x1a */
        r0 = (uint32_t)(uint16_t)key;                        /* .lst +0x1c r0=r0.l */
        r5 = r0 >> 15;                                       /* .lst +0x1e */
        r4 |= r5;                                            /* .lst +0x20 */
        r6 = r0 >> 11;                                       /* .lst +0x22 */
        r6 ^= r5;                                            /* .lst +0x24 */
        r6 = (r6 << 12) & 4096u;                             /* .lst +0x26/+0x28 */
        r4 |= r6;                                            /* .lst +0x2c */
        r0 = (r0 >> 4) ^ r5;                                 /* .lst +0x2e/+0x30 */
        r5 = p[0];                                           /* .lst +0x32 */
        r0 = (r0 << 5) & 32u;                                /* .lst +0x34/+0x36 */
        r0 |= r4;                                            /* .lst +0x3a */
        key = r0;                                            /* next-iter key */
        remain -= 1u;                                        /* .lst +0x40 */
        *p++ = (uint8_t)(r5 ^ r0);                           /* .lst +0x3c/+0x42 */
        if (remain == 0u)                                    /* .lst +0x46 */
            break;
    }
}

/* Device-side draft of FUN_01e42ea0 (Gate A stock_size=54 AUTHORITATIVE) — xor-keyed
 * chunked xfer. Helper deepened `tk5_algo_call_01e18` → VA 0x1E01E18 (Gate A 74).
 * 5th arg max_chunk at [sp+28] after `{rets,r9-r4}` push (7 words). INCLUDE_ASM keep. */
void tk5_algo_xor_chunk_xfer(uint32_t xor_key, void *dst, uint32_t len, void *src, uint32_t max_chunk)
{
    uint8_t *p = (uint8_t *)src;                             /* .lst +0x2: r4 = r3 */
    uint8_t *q = (uint8_t *)dst;                             /* .lst +0x4: r5 = r1 */
    uint32_t remain;

    if (len == 0u)                                           /* .lst +0x8: if (r2 == 0) → epilogue */
        return;

    remain = (uint32_t)(uint16_t)len;                        /* .lst +0xe: r6 = r2.l (u) */
    do {
        uint32_t chunk = max_chunk;                          /* .lst +0xa/+0x10: r9=[sp+28]; r7=r9 */
        uint32_t packed;

        if (remain <= chunk)                                 /* .lst +0x12: if (r6 > r7) skip */
            chunk = remain;                                  /* .lst +0x16: r7 = r6 */

        packed = (uint32_t)(uint16_t)((uintptr_t)p >> 2); /* .lst +0x18: r0 = r4 >> 2 */
        packed ^= xor_key;                                   /* .lst +0x1a: r0 = r0 ^ r8 */
        packed = (uint32_t)(uint16_t)packed;                 /* .lst +0x1e: r0 = r0.l (u) */

        tk5_algo_call_01e18(packed, q, chunk, 0u);           /* .lst +0x20..+0x26: r3=0;r1=r5;r2=r7; → @0x1E01E18 */

        p += chunk;                                          /* .lst +0x2a: r4 += r7 */
        remain -= chunk;                                     /* .lst +0x2c: r2 = r6 - r7 */
        remain = (uint32_t)(uint16_t)remain;                 /* .lst +0x2e: r0 = r2.l (u) */
        q += chunk;                                          /* .lst +0x30: r5 += r7 */
    } while (remain != 0u);                                  /* .lst +0x32: if (r0 != 0) → +0xE */
}

/* Declare-only cross-home helper (body outside Gate A; do NOT #include power_events_fw.h).
 * .lst +0x22 `be f3` call rel −240346 resolves next-insn PC-relative: 0x1E3C916+0x22+4−240346 = 0x1E01E62
 * (FUN_01e01e62; already drafted on power home as tk5_pwr_rom_locked_byte_feed, src,len→u32 — reuse that
 * exact symbol/signature via this local extern). */
extern uint32_t tk5_pwr_rom_locked_byte_feed(const uint8_t *src, uint32_t len);

/* Device-side draft of FUN_01e3c916 (Gate A stock_size=56 AUTHORITATIVE @ 0x1E3C916) — algo table@1148
 * half-pack emit leaf; sibling of tk5_algo_table_rank_gt / tk5_algo_xor_chunk_xfer.
 * .lst: [--sp]={rets,r4} (+0x0); sp−=8 (+0x2); r0=lit 0x1148 (+0x6); if b[r0+12](u) != 0 → epilogue
 *       (+0xa/+0xc, goto +0x34). Body: r1=h[r0+10] (s) signed halfword (+0xe — the only "(s)" op in the
 *       sanctioned disasm dir); r4=sp+0 (+0x12); r0=r4|2 ISA tag (+0x14); r2=r1>>16 (+0x18; Ghidra renders
 *       >>0xf — .lst AUTHORITATIVE, discrepancy noted per prep); h[r0+2]=r2 (+0x1a); h[sp+2]=r1 (+0x1c);
 *       r1=4 (+0x20); call1 → VA 0x1E01E62 (+0x22); h[sp]=ret (+0x26); r0=110 (+0x2a); r2=6 (+0x2c);
 *       r1=r4 (+0x2e); call2 → VA 0x1E35320 (+0x30; next-insn rule — naive base+rel would mis-resolve to
 *       0x1E3531C); epilogue sp+=8, {pc,r4}=[sp++] (+0x34/+0x36). Returns uint32_t: r0 live at pop on both
 *       paths (early exit returns base lit 0x1148; body path returns the call2 result — Ghidra wave105-force.txt
 *       corroborates `return uVar1`); prep "Suggested: void" deviation documented here + promote doc.
 * Matching-C unrealistic (exact PC-relative call encodings + sp|2 tag semantics) → NON_MATCHING;
 * INCLUDE_ASM keep; units.json kind not flipped (`asm`, stock_size=56). */
uint32_t tk5_algo_table1148_half_pack_emit(void)
{
    const volatile uint8_t *const base = (const volatile uint8_t *)(uintptr_t)0x1148u; /* .lst +0x6 r0=4424 lit */

    if (base[12] != 0u)                                       /* .lst +0xa r1=b[r0+12](u); +0xc if(r1!=0) → +0x34 epilogue */
        return 0x1148u;                                       /* early exit: r0 still base lit at {pc,r4} pop */

    const int16_t s = *(const volatile int16_t *)(const void *)(base + 10); /* .lst +0xe r1=h[r0+10] (s): signed halfword load */

    volatile uint8_t frame[8];                                 /* .lst +0x2 sp−=8: stock frame, modeled as local buffer */
    const uintptr_t fp = (uintptr_t)frame;                     /* .lst +0x12 r4=sp+0 */
    const uintptr_t tagged = fp | 2u;                          /* .lst +0x14 r0=r4|2: ISA-level tag, mirrored literally */

    const uint32_t hi = (uint32_t)(int32_t)s >> 16u;           /* .lst +0x18 r2=r1>>16 (Ghidra shows >>0xf — .lst AUTHORITATIVE) */
    *(volatile uint16_t *)(uintptr_t)(tagged + 2u) = (uint16_t)hi; /* .lst +0x1a h[r0+2]=r2 */
    *(volatile uint16_t *)(uintptr_t)(fp + 2u) = (uint16_t)s;      /* .lst +0x1c h[sp+2]=r1 */

    const uint32_t ret = tk5_pwr_rom_locked_byte_feed((const uint8_t *)(uintptr_t)tagged, 4u); /* .lst +0x20 r1=4; +0x22 call rel −240346 → VA 0x1E01E62 (src=r0 tagged) */
    *(volatile uint16_t *)(uintptr_t)fp = (uint16_t)ret;       /* .lst +0x26 h[sp]=r0 */

    return tk5_algo_call_35320(110u, (void *)(uintptr_t)fp, 6u); /* .lst +0x2a r0=110; +0x2c r2=6; +0x2e r1=r4; +0x30 call rel −30250 → VA 0x1E35320 (next-insn rule) */
}

/* Device-side NON_MATCHING draft of FUN_01e41108 (Gate A stock_size=56 @ 0x1E41108 AUTHORITATIVE) —
 * algo obj half-scale store leaf; sibling of tk5_algo_wildcard_byte_cmp / tk5_algo_table1148_half_pack_emit.
 * .lst: +0x0 r1=b[obj+21] (u); +0x2 r1=r1>>4; +0x4 r1=r1&14 (nibble mask → {0,2,..,14});
 *       +0x8 r2=lit 31717744 (table base 0x1E3F970); +0xe r1=h[r1+r2] (u) — halfword load at base+nibble;
 *       +0x12 r2=h[obj+10] (u); +0x14 r3=h[obj+12] (u); +0x16 r1=r1+500; +0x1a r1=r2*r1;
 *       +0x1c r2=r3+1; +0x1e r1=r1*r2; +0x20 r2=lit 1250; +0x24 r1=r1*r2;
 *       +0x26 r2=lit 1000000 (0xF4240); +0x2c r1=r1/r2 (u); +0x30 r1=r1<<1; +0x32 r1+=2;
 *       +0x34 h[obj+22]=r1 (halfword store, low half); +0x36 rts. No prologue/calls — pure leaf.
 * Fully inline — no helpers/calls (size rule: Gate A stock_size=56 AUTHORITATIVE). Multiply chain wraps
 * mod 2^32 exactly like the stock register-width ops (do NOT widen to uint64_t); division unsigned per
 * .lst markers; h[] halfword access modeled per sibling convention (byte-offset pointer cast). Literals
 * verified with on-disk printf: 31717744=0x1E3F970, 1000000=0xF4240. Matching-C unrealistic (exact
 * register-width multiply-then-divide + fixed h[] halfword encodings) → NON_MATCHING; INCLUDE_ASM keep;
 * units.json kind not flipped (`asm`, stock_size=56). */
void tk5_algo_obj_half_scale_store(uint8_t *obj)
{
    const uint32_t nibble = ((uint32_t)obj[21] >> 4) & 14u;      /* .lst +0x0 r1=b[r0+21](u); +0x2 >>4; +0x4 &14 */

    const uint32_t scale = *(const volatile uint16_t *)(const void *)((uintptr_t)0x1E3F970u + (uintptr_t)nibble); /* .lst +0x8 r2=lit 31717744; +0xe r1=h[r1+r2] (u) */
    const uint32_t v10 = *(const volatile uint16_t *)(const void *)(obj + 10);  /* .lst +0x12 r2=h[obj+10] (u) */
    const uint32_t v12 = *(const volatile uint16_t *)(const void *)(obj + 12);  /* .lst +0x14 r3=h[obj+12] (u) */

    uint32_t r1 = scale + 500u;                                   /* .lst +0x16 r1=r1+500 */
    r1 *= v10;                                                    /* .lst +0x1a r1=r2*r1 — wraps mod 2^32 (stock width) */
    r1 *= v12 + 1u;                                               /* .lst +0x1c r2=r3+1; +0x1e r1=r1*r2 */
    r1 *= 1250u;                                                  /* .lst +0x20 r2=lit 1250; +0x24 r1=r1*r2 */
    r1 /= 1000000u;                                               /* .lst +0x26 r2=lit 1000000 (0xF4240); +0x2c r1=r1/r2 (u) */
    r1 = (r1 << 1) + 2u;                                          /* .lst +0x30 r1<<=1; +0x32 r1+=2 */
    *(volatile uint16_t *)(void *)(obj + 22) = (uint16_t)r1;      /* .lst +0x34 h[obj+22]=r1 — halfword store, low half */
}

/* Declare-only helper for tk5_algo_half1608_gate_pack (bodies outside this Gate A unit → declare-only):
 * .lst +0x2c call rel −7302; next-insn PC-relative → VA 0x1E3FD92 (FUN_01e3fd92 stock_size=82 in
 * units.json). Naive base+rel would mis-resolve to 0x1E3FD8E — the next-insn rule is AUTHORITATIVE:
 * 0x1E419E8 + 0x2c (next insn) − 7302 = 0x1E3FD92 (printf-verified). The stock ABI frame args are
 * modeled as pass-through params, per the tk5_algo_pack_call_cb0a precedent; the leaf discards the
 * result at this call site (.lst +0x30 r0=0 regardless). */
uint32_t tk5_algo_call_3fd92(uint32_t found, uint32_t code70, void *lit_base,
                             void *saved_a0, void *saved_a1, void *saved_a2, void *saved_a3);

/* Device-side NON_MATCHING draft of FUN_01e419E8 (Gate A stock_size=58 @ 0x1E419E8 AUTHORITATIVE) —
 * algo half@1608 gate-pack leaf, sibling of tk5_algo_list_find_by_half / tk5_algo_obj_half_scale_store.
 * .lst: prologue [--sp]={rets,r8-r4} (+0x0); sp−=12 frame (+0x2). r4=lit 5640 (0x1608) half base
 * (+0x4, both objdump renderings agree); key=h[base+0] (u) zero-extended halfword load (+0xa).
 * Incoming args preserved across the call: r7=r3, r6=r2, r5=r1, r8=r0 (+0xc..+0x12). r0=key (+0x14);
 * call1 rel −7342 → VA 0x1E3FD54 = tk5_algo_list_find_by_half (next-insn rule:
 * 0x1E419E8+0x16+4−7342; units.json stock_va=31718740) — REUSE the existing algo_fw sibling at that
 * exact name/arity, no second alias. if (found==0) → +0x1a branch to miss block (+0x34 r0=−1).
 * Hit path: pack stock-ABI frame slots [sp+8]=r7(a3) (+0x1c), [sp+4]=r6(a2) (+0x1e), [sp]=r5(a1)
 * (+0x28); r2=lit 0x1E37908 (+0x20 — hex annotation AUTHORITATIVE: objdump's decimal display prints
 * 31684873=0x1E37909, running +1 on this tagged immediate; the sibling FUN_01e41af6 r2 shows the
 * same quirk and its existing draft uses the hex-annotation value 0x2012); r1=70 (+0x26);
 * r3=r8(a0) (+0x2a). call2 rel −7302 → VA 0x1E3FD92 (next-insn rule: 0x1E419E8+0x2c+4−7302;
 * units.json stock_va=31718802, stock_size=82). r0 keeps the live found value from call1 — it is
 * NOT re-set between +0x16 and +0x2c. Epilogue: sp+=12 (+0x36), {pc,r8-r4}=[sp++] (+0x38).
 * Matching-C unrealistic (exact PC-relative call encodings + fixed register assignment) →
 * NON_MATCHING; INCLUDE_ASM keep; units.json kind not flipped (`asm`, note INCLUDE_ASM, stock_size=58). */
int32_t tk5_algo_half1608_gate_pack(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    const uint32_t key = *(const volatile uint16_t *)(const void *)(uintptr_t)0x1608u; /* .lst +0x4 r4=lit 5640 (0x1608); +0xa r4=h[r4+0] (u) */

    const uint32_t found = tk5_algo_list_find_by_half(key); /* .lst +0x14 r0=r4; +0x16 call rel −7342 → VA 0x1E3FD54 — existing sibling, exact name/arity */

    if (found == 0u)                                        /* .lst +0x1a if (r0==0) → miss block */
        return -1;                                          /* .lst +0x34 r0=−1; epilogue returns −1 on miss */

    /* Hit path — frame pack + register setup are stock-ABI plumbing, modeled as pass-through args
     * (tk5_algo_pack_call_cb0a precedent). r0 found stays live from call1 into call2. */
    tk5_algo_call_3fd92(found, 70u,                          /* .lst +0x26 r1=70; +0x2c call rel −7302 → VA 0x1E3FD92 (declare-only helper); r0=found live */
                        (void *)(uintptr_t)0x1E37908u,       /* .lst +0x20 r2=lit — hex annotation authoritative over decimal display (+1 quirk) */
                        (void *)(uintptr_t)a0,               /* .lst +0x2a r3=r8 (saved a0) */
                        (void *)(uintptr_t)a1,               /* .lst +0x28 [sp]=r5 (saved a1) */
                        (void *)(uintptr_t)a2,               /* .lst +0x1e [sp+4]=r6 (saved a2) */
                        (void *)(uintptr_t)a3);              /* .lst +0x1c [sp+8]=r7 (saved a3) */

    return 0;                                                /* .lst +0x30 r0=0 — hit returns 0 (call2 result discarded); +0x36/+0x38 epilogue */
}

/* Declare-only helpers for tk5_algo_slot160c_teardown (bodies outside Gate A → declare-only).
 * next-insn AUTHORITATIVE: +0x14 bf f3 → 0x1E3D0CE; +0x1c be f3 → 0x1E035A0; +0x26/+0x34 be f3
 * both → 0x1E035A6 (collapse by computed VA equality — one symbol). */
void tk5_algo_call_3d0ce(uint32_t p);
void tk5_algo_call_035a0(uint32_t p);
void tk5_algo_call_035a6(uint32_t p);

/* Device-side NON_MATCHING draft of FUN_01e3fa00 (Gate A stock_size=60 @ 0x1E3FA00 AUTHORITATIVE) —
 * algo slot@160C teardown leaf. .lst: r5=lit 0x160C; head=*[0x160C]; if head==0 or [head+4]==0 ret;
 * node=[head+4]; if [node]!=0 call @0x1E3D0CE([node]); if [node+20]!=0 call @0x1E035A0 then clear;
 * call @0x1E035A6(node); clear [head+4] and b[head]; if head!=0 call @0x1E035A6(head); *[0x160C]=0.
 * INCLUDE_ASM keep; units.json kind not flipped. */
void tk5_algo_slot160c_teardown(void)
{
    volatile uint32_t *head_slot = (volatile uint32_t *)(uintptr_t)0x160Cu; /* .lst +0x2 r5=lit 0x160C */
    uint32_t head = head_slot[0];                         /* .lst +0x8 r0=[r5+0] */
    uint32_t node;
    uint32_t sub;

    if (head == 0u)                                       /* .lst +0xa if (r0==0) → epilogue */
        return;
    node = *(volatile uint32_t *)(uintptr_t)(head + 4u);  /* .lst +0xc r4=[r0+4] */
    if (node == 0u)                                       /* .lst +0xe if (r4==0) → epilogue */
        return;

    sub = *(volatile uint32_t *)(uintptr_t)(node + 0u);   /* .lst +0x10 r0=[r4+0] */
    if (sub != 0u)                                        /* .lst +0x12 if (r0==0) skip call */
        tk5_algo_call_3d0ce(sub);                         /* .lst +0x14 bf f3 → VA 0x1E3D0CE */

    sub = *(volatile uint32_t *)(uintptr_t)(node + 20u);  /* .lst +0x18 r0=[r4+20] */
    if (sub != 0u) {                                      /* .lst +0x1a if (r0==0) skip */
        tk5_algo_call_035a0(sub);                         /* .lst +0x1c be f3 → VA 0x1E035A0 */
        *(volatile uint32_t *)(uintptr_t)(node + 20u) = 0u; /* .lst +0x20 [r4+20]=0 */
    }

    tk5_algo_call_035a6(node);                            /* .lst +0x24 r0=r4; +0x26 be f3 → VA 0x1E035A6 */

    head = head_slot[0];                                  /* .lst +0x2a r0=[r5+0] */
    *(volatile uint32_t *)(uintptr_t)(head + 4u) = 0u;    /* .lst +0x2c r4=0; +0x2e [r0+4]=0 */
    *(volatile uint8_t *)(uintptr_t)(head + 0u) = 0u;     /* .lst +0x30 b[r0+0]=0 */
    if (head != 0u)                                       /* .lst +0x32 if (r0==0) skip */
        tk5_algo_call_035a6(head);                        /* .lst +0x34 be f3 → VA 0x1E035A6 (same symbol) */
    head_slot[0] = 0u;                                    /* .lst +0x38 [r5+0]=0 */
}

/* Declare-only helpers for tk5_algo_obj_mode8_arm (bodies outside Gate A).
 * next-insn AUTHORITATIVE: +0x22 be f3 → 0x1E157E4; +0x34 bf f3 → 0x1E3CBC6.
 * 0x1E157E4 is drafted on power_events as tk5_obj_byte21_bump_vt — local extern
 * alias here (no #include of that home). */
void tk5_algo_call_157e4(uint32_t lit); /* .lst +0x22 be f3 → VA 0x1E157E4 (declare-only; stock_size=40) */
void tk5_algo_call_3cbc6(uint32_t code5, void *lit, uint32_t zero,
                         uint32_t saved168, uint32_t tag); /* .lst +0x34 bf f3 → VA 0x1E3CBC6 (declare-only; stock_size=78) */

/* Device-side NON_MATCHING draft of FUN_01e4009e (Gate A stock_size=60 @ 0x1E4009E AUTHORITATIVE) —
 * algo obj mode@+60 arm leaf. If b[obj+60]==8 return; else save b[obj+168], set mode=8 and
 * b[obj+313]=tag, call @0x1E157E4(lit 0x4F30), then pack-call @0x1E3CBC6 (r0=5, r1=lit 0x1E378F4,
 * r2=0, r3=saved168, [sp]=tag). INCLUDE_ASM keep; units.json kind not flipped. */
void tk5_algo_obj_mode8_arm(uint8_t *obj, uint32_t tag)
{
    uint32_t mode;
    uint32_t saved168;

    mode = obj[60];                                       /* .lst +0x4 r2=b[r0+60] */
    if (mode == 8u)                                       /* .lst +0xa if (r2==8) → epilogue */
        return;

    saved168 = obj[168];                                  /* .lst +0xe r5=b[r0+168] */
    obj[60] = 8u;                                         /* .lst +0x12/+0x14 b[r0+60]=8 */
    obj[313] = (uint8_t)tag;                              /* .lst +0x18 b[r0+313]=r4(tag) */

    tk5_algo_call_157e4(0x4F30u);                         /* .lst +0x1c r0=0x4F30; +0x22 be f3 → VA 0x1E157E4 */

    /* .lst +0x26 r1=lit 0x1E378F4; +0x2c r0=5; +0x2e r2=0; +0x30 [sp]=tag; +0x32 r3=saved168 */
    tk5_algo_call_3cbc6(5u, (void *)(uintptr_t)0x1E378F4u, 0u, saved168, tag);
                                                          /* .lst +0x34 bf f3 → VA 0x1E3CBC6 */
}

/* Device-side NON_MATCHING draft of FUN_01e16e6a (Gate A stock_size=20 @ 0x1E16E6A AUTHORITATIVE) —
 * dual release via REUSE tk5_algo_call_15bd4 @0x1E15BD4 (both call sites collapse).
 * INCLUDE_ASM keep; units.json kind not flipped. */
void tk5_algo_call_16e6a(uint32_t p)
{
    if (p == 0u)                                            /* .lst +0x4: if (r4 == 0) → epilogue */
        return;
    tk5_algo_call_15bd4(*(uint32_t *)(uintptr_t)(p + 4u));  /* .lst +0x6/+0x8: r0=[r4+4]; bf f3 → VA 0x1E15BD4 */
    tk5_algo_call_15bd4(p);                                 /* .lst +0xc/+0xe: r0=r4; bf f3 → same VA */
}

/* Device-side NON_MATCHING draft of FUN_01e1dad8 (Gate A stock_size=58 @ 0x1E1DAD8 AUTHORITATIVE) —
 * algo obj field-release walk. Gate: if obj==0 return; if (b[*obj+7]&1) release four word
 * slots via call_15bd4; then dual call_16e6a on +28/+24; finally call_15bd4(obj).
 * INCLUDE_ASM keep; units.json kind not flipped. */
void tk5_algo_obj_release_fields(uint32_t *obj)
{
    uint32_t inner;
    uint8_t flag;

    if (obj == 0)                                           /* .lst +0x4: if (r4 == 0) → epilogue */
        return;

    inner = obj[0];                                         /* .lst +0x6: r0 = [r4+0] */
    flag = *(volatile uint8_t *)(uintptr_t)(inner + 7u);    /* .lst +0x8: r0 = b[r0+7] (u) */
    if ((flag & 1u) != 0u) {                                /* .lst +0xa: if ((r0 & 1) == 0) skip block */
        tk5_algo_call_15bd4(obj[4]);                        /* .lst +0xe/+0x10: r0=[r4+16] → VA 0x1E15BD4 */
        tk5_algo_call_15bd4(obj[2]);                        /* .lst +0x14/+0x16: r0=[r4+8] → same VA */
        tk5_algo_call_15bd4(obj[1]);                        /* .lst +0x1a/+0x1c: r0=[r4+4] → same VA */
        tk5_algo_call_15bd4(obj[3]);                        /* .lst +0x20/+0x22: r0=[r4+12] → same VA */
    }
    tk5_algo_call_16e6a(obj[7]);                            /* .lst +0x26/+0x28: r0=[r4+28] → VA 0x1E16E6A */
    tk5_algo_call_16e6a(obj[6]);                            /* .lst +0x2c/+0x2e: r0=[r4+24] → same VA */
    tk5_algo_call_15bd4((uint32_t)(uintptr_t)obj);          /* .lst +0x32/+0x34: r0=r4 → VA 0x1E15BD4 */
}

/* Device-side NON_MATCHING draft of FUN_01e03576 (Gate A stock_size=32 @ 0x1E03576 AUTHORITATIVE) —
 * circular DLL drain until sentinel. Helper declare-only @0x1E034FA. INCLUDE_ASM keep. */
void tk5_algo_list_drain_03576(uint32_t *sentinel)
{
    uint32_t *node;
    uint32_t *n_next;
    uint32_t *n_prev;

    node = (uint32_t *)(uintptr_t)sentinel[0];              /* .lst +0x4: r0 = [r4+0] */
    if (node == sentinel)                                   /* .lst +0x6: if (r0 == r4) → epilogue */
        return;

    do {
        n_prev = (uint32_t *)(uintptr_t)node[1];            /* .lst +0xa: r1 = [r0+4] (+4=prev) */
        n_next = (uint32_t *)(uintptr_t)node[0];            /* .lst +0xc: r5 = [r0+0] (+0=next) */
        n_next[1] = (uint32_t)(uintptr_t)n_prev;            /* .lst +0xe: [r5+4] = r1 */
        n_prev[0] = (uint32_t)(uintptr_t)n_next;            /* .lst +0x10: [r1+0] = r5 */
        node[0] = (uint32_t)(uintptr_t)node;                /* .lst +0x12: [r0+0] = r0 */
        node[1] = (uint32_t)(uintptr_t)node;                /* .lst +0x14: [r0+4] = r0 */
        tk5_algo_call_034fa((uint32_t)(uintptr_t)node);     /* .lst +0x16 bare → VA 0x1E034FA */
        node = n_next;                                      /* .lst +0x18: r0 = r5 */
    } while (node != sentinel);                             /* .lst +0x1a: if (r5 != r4) goto +0xa */
}

/* Device-side NON_MATCHING draft of FUN_01e3caf6 (Gate A stock_size=20 @ 0x1E3CAF6 AUTHORITATIVE) —
 * absolute byte saturate-bump at lit 0x4E6C. Zero-call fully-inline (rts @+0x12).
 * INCLUDE_ASM keep; units.json kind not flipped (`asm`, stock_size=20, identical=True). */
void tk5_algo_byte_bump_caf6(void)
{
    volatile uint8_t *const p = (volatile uint8_t *)(uintptr_t)0x4E6Cu; /* .lst +0x0: r0=20076 (lit 0x4E6C) */
    uint8_t v;

    v = *p;                                                 /* .lst +0x6: r1 = b[r0+0] (u) */
    if (v == 255u)                                          /* .lst +0x8: if (r1 == 255) goto +0x12 (rts) */
        return;
    *p = (uint8_t)(v + 1u);                                 /* .lst +0xe: r1 += 1; +0x10: b[r0+0]=r1 */
}

/* Device-side NON_MATCHING draft of FUN_01e182dc (Gate A stock_size=16 @ 0x1E182DC AUTHORITATIVE) —
 * null-guard then clear five obj fields. Zero-call fully-inline (rts @+0xe).
 * Sibling of tk5_algo_buf_reset @0x1E182EC. INCLUDE_ASM keep; units.json not flipped. */
void tk5_algo_obj_clear_fields_182dc(void *obj)
{
    volatile uint8_t *o = (volatile uint8_t *)obj;

    if (obj == 0)                                           /* .lst +0x0: if (r0 == 0) goto +0xe (rts) */
        return;
    *(volatile uint32_t *)(void *)(o + 16) = 0u;            /* .lst +0x2 r1=0; +0x4: [r0+16]=r1 */
    *(volatile uint16_t *)(void *)(o + 40) = 0u;            /* .lst +0x6: h[r0+40]=r1 */
    *(volatile uint32_t *)(void *)(o + 32) = 0u;            /* .lst +0x8: [r0+32]=r1 */
    *(volatile uint32_t *)(void *)(o + 28) = 0u;            /* .lst +0xa: [r0+28]=r1 */
    *(volatile uint32_t *)(void *)(o + 24) = 0u;            /* .lst +0xc: [r0+24]=r1 */
}

/* Device-side NON_MATCHING draft of FUN_01e3ca18 (Gate A stock_size=16 AUTHORITATIVE) —
 * store app VA 0x1E033E6 into word [0x1548]. Fully inline zero-call; rts @+0xe.
 * Soft-only; INCLUDE_ASM keep; units.json kind not flipped. */
void tk5_algo_slot_cb_3ca18(void)
{
    /* .lst +0x0: r0=0x1548; +0x6: r1=0x1E033E6; +0xc: [r0+0]=r1; +0xe rts */
    *(volatile uint32_t *)(uintptr_t)0x1548u = 0x1E033E6u;
}

/* Device-side NON_MATCHING draft of FUN_01e16690 (Gate A stock_size=16 @ 0x1E16690 AUTHORITATIVE) —
 * pack three low bytes: ((a&0xff)<<16)|((b&0xff)<<8)|(c&0xff). Zero-call fully-inline (rts @+0xe).
 * INCLUDE_ASM keep; units.json kind not flipped (`asm`, stock_size=16, identical=True). */
uint32_t tk5_algo_pack3_16690(uint32_t a, uint32_t b, uint32_t c)
{
    uint32_t r0;
    uint32_t r1;

    r1 = b & 0xffu;                                         /* .lst +0x0: r1 = r1.b0 (u) */
    r0 = a & 0xffu;                                         /* .lst +0x2: r0 = r0.b0 (u) */
    r0 = r0 << 16;                                          /* .lst +0x4: r0 = r0 << 16 */
    r0 = (r0 & ~(0xffu << 8)) | ((r1 & 0xffu) << 8);        /* .lst +0x6: r0 <= insert(r1, p:8, l:8) */
    r1 = c & 0xffu;                                         /* .lst +0xa: r1 = r2.b0 (u) */
    r0 |= r1;                                               /* .lst +0xc: r0 |= r1 */
    return r0;                                              /* .lst +0xe: rts */
}

/* Device-side NON_MATCHING draft of FUN_01e3c904 (Gate A stock_size=18 @ 0x1E3C904 AUTHORITATIVE) —
 * absolute 0x1148 gate-byte then unsigned half add. Zero-call fully-inline (rts @+0x10).
 * Sibling of tk5_algo_table1148_half_pack_emit (same lit base + gate@+12). INCLUDE_ASM keep;
 * units.json kind not flipped (`asm`, stock_size=18, identical=True). */
void tk5_algo_half1148_add_c904(uint32_t v)
{
    volatile uint8_t *const base = (volatile uint8_t *)(uintptr_t)0x1148u; /* .lst +0x0: r1=4424 lit 0x1148 */
    uint16_t half;

    if (base[12] != 0u)                                       /* .lst +0x6: r2=b[r1+12](u); +0x8: if(r2!=0) → +0x10 rts */
        return;
    half = *(volatile uint16_t *)(void *)(base + 10);         /* .lst +0xa: r2=h[r1+10](u) */
    *(volatile uint16_t *)(void *)(base + 10) =
        (uint16_t)(v + (uint32_t)half);                       /* .lst +0xc: r0+=r2; +0xe: h[r1+10]=r0 */
}

/* Device-side NON_MATCHING draft of FUN_01e33b9c (Gate A stock_size=22 @ 0x1E33B9C AUTHORITATIVE) —
 * span = word[obj+28]-word[obj+24]; ret 0 if !obj or span < lim else span. Zero-call; rts.
 * INCLUDE_ASM keep; units.json kind not flipped (`asm`, stock_size=22). */
uint32_t tk5_algo_obj_span_ge_33b9c(void *obj, uint32_t lim)
{
    uint32_t lo;
    uint32_t hi;
    uint32_t span;

    if (obj == 0)                                             /* .lst +0x0: if (r0==0) → +0x12 */
        return 0u;                                            /* .lst +0x12/+0x14: r0=0; rts */
    lo = *(volatile uint32_t *)((uint8_t *)obj + 24);         /* .lst +0x2: r2=[r0+24] */
    hi = *(volatile uint32_t *)((uint8_t *)obj + 28);         /* .lst +0x4: r0=[r0+28] */
    span = hi - lo;                                           /* .lst +0x6: r2 = r0 - r2 */
    if (span < lim)                                           /* .lst +0x8/+0xa: r0=0; if (r2<r1) → +0x10 */
        return 0u;
    return span;                                              /* .lst +0xe/+0x10: r0=r2; rts */
}

/* Device-side NON_MATCHING draft of FUN_01e3a5f8 (Gate A stock_size=28 @ 0x1E3A5F8 AUTHORITATIVE) —
 * absolute 0x1148 scale: clear +15; b[+6]=low byte of (v/1000000u); b[+7]=10.
 * Zero-call fully-inline (rts @+0x1a). Sibling of tk5_algo_half1148_add_c904 (same lit base).
 * INCLUDE_ASM keep; units.json kind not flipped (`asm`, stock_size=28, identical=True). */
void tk5_algo_table1148_scale_a5f8(uint32_t v)
{
    volatile uint8_t *const base = (volatile uint8_t *)(uintptr_t)0x1148u; /* .lst +0x0: r1=4424 lit 0x1148 */
    uint32_t q;

    base[15] = 0u;                                            /* .lst +0x6/+0x8: r2=0; b[r1+15]=r2 */
    q = v / 1000000u;                                         /* .lst +0xa/+0x10: r2=0xF4240; r0=r0/r2 (u) */
    base[6] = (uint8_t)q;                                     /* .lst +0x14: b[r1+6]=r0 (low byte) */
    base[7] = 10u;                                            /* .lst +0x16/+0x18: r0=10; b[r1+7]=r0 */
}

/* Device-side NON_MATCHING draft of FUN_01e3e840 (Gate A stock_size=30 @ 0x1E3E840 AUTHORITATIVE) —
 * half h[0x1148+10] → negate → <<20 → signed / 24000 → word[*obj+292].
 * Zero-call fully-inline (rts @+0x1c). INCLUDE_ASM keep; units.json kind not flipped. */
void tk5_algo_obj_scale_e840(void *obj)
{
    volatile uint16_t *const tab = (volatile uint16_t *)(uintptr_t)0x1148u; /* .lst +0x0: r1=0x1148 */
    int32_t half;
    uint32_t *dst;
    int32_t scaled;

    half = (int32_t)(uint32_t)tab[5];                         /* .lst +0x6: r1=h[r1+10] (u16→) */
    half = -half;                                             /* .lst +0x8: r1 = 0 - r1 */
    dst = *(uint32_t *volatile *)obj;                         /* .lst +0xc: r0=[r0+0] */
    scaled = (int32_t)((uint32_t)half << 20);                 /* .lst +0xe: r1 = r1 << 20 */
    scaled = scaled / 24000;                                  /* .lst +0x10/+0x14: r2=0x5DC0; r1=r1/r2 (s) */
    *(volatile uint32_t *)((uint8_t *)dst + 292) = (uint32_t)scaled; /* .lst +0x18: [r0+292]=r1 */
}

/* Device-side NON_MATCHING draft of FUN_01e35848 (Gate A stock_size=26 @ 0x1E35848 AUTHORITATIVE) —
 * scan halfwords: seed 102, then h[0x1E385BA ++= 4] until 0; return 1 if ==needle else 0.
 * Zero-call dual-rts. Sibling of tk5_algo_table_bind_by_key (same table/seed).
 * INCLUDE_ASM keep; units.json kind not flipped (`asm`, stock_size=26, identical=True). */
uint32_t tk5_algo_half_scan_5848(uint32_t needle)
{
    volatile uint16_t *cursor = (volatile uint16_t *)(uintptr_t)0x1E385BAu; /* .lst +0x0: r1=0x1E385BA */
    uint32_t cur = 102u;                                  /* .lst +0x6: r2=102 */

    for (;;) {
        if (cur == needle)                                /* .lst +0x8: if (r2 == r0) → +0x16 */
            return 1u;                                    /* .lst +0x16/+0x18: r0=1; rts */
        cur = *cursor;                                    /* .lst +0xc: r2 = h[r1 ++= 4] (u) */
        cursor += 2;                                      /* post-inc +4 bytes */
        if (cur == 0u)                                    /* .lst +0x10: if (r2 != 0) → +0x8 */
            return 0u;                                    /* .lst +0x12/+0x14: r0=0; rts */
    }
}

/* Device-side NON_MATCHING draft of FUN_01e3d2c0 (Gate A stock_size=68 @ 0x1E3D2C0 AUTHORITATIVE) —
 * zero-call fully-inline clamp vs @0x1148 then [obj+288]. INCLUDE_ASM keep;
 * units.json kind not flipped (`asm`, stock_size=68, identical=True). */
void *tk5_algo_obj_clamp_store_d2c0(void *obj, int32_t v)
{
    volatile uint8_t *const slot = (volatile uint8_t *)((uint8_t *)obj + 468); /* .lst +0x2: r2=r0+468 */
    volatile uint8_t *const tab = (volatile uint8_t *)(uintptr_t)0x1148u; /* .lst +0x1a: r3=4424 */
    int32_t cur = v;
    uint32_t maxb;
    int32_t hi;

    slot[3] = (uint8_t)cur;                               /* .lst +0x6: b[r2+3]=r1  (obj+471) */
    if (cur < 0) {                                        /* .lst +0x8: ifs (r1<0) → +0x14 */
        cur = 0;                                          /* .lst +0x14: r3=0 */
        slot[3] = (uint8_t)cur;                           /* .lst +0x16: b[r2+3]=r3 */
    } else if (cur >= 11) {                               /* .lst +0xc/+0xe: r3=10; ifs (r1>=11) → +0x16 */
        cur = 10;
        slot[3] = (uint8_t)cur;                           /* .lst +0x16/+0x18: store; r1=r3 */
    }
    /* else .lst +0x12 goto +0x1a: keep raw cur already stored */

    maxb = tab[3];                                        /* .lst +0x20: r4=b[r3+3](u) */
    if (maxb != 255u && cur > (int32_t)maxb) {            /* .lst +0x22/+0x28: ==255 skip; ifs (r1<=r4) skip */
        cur = (int32_t)maxb;                              /* .lst +0x2c/+0x2e: b[r2+3]=r4; r1=r4 */
        slot[3] = (uint8_t)cur;
    }

    hi = (int32_t)((uint32_t)*(volatile uint16_t *)(void *)tab >> 12); /* .lst +0x30/+0x34: r3=h[r3+0](u)>>12 */
    cur = (int32_t)(int8_t)(uint8_t)cur;                  /* .lst +0x32: r1=r1.b0 (s) */
    if (cur >= hi)                                        /* .lst +0x36: ifs (r1<r3) → +0x3c else */
        cur = hi;                                         /* .lst +0x3a: r1=r3 */
    slot[3] = (uint8_t)cur;                               /* .lst +0x3c: b[r2+3]=r1 */
    *(volatile uint32_t *)((uint8_t *)obj + 288) = (uint32_t)cur; /* .lst +0x3e: [r0+288]=r1 */
    return obj;                                           /* .lst +0x42: {pc,r4}=[sp++]; r0=obj live */
}
