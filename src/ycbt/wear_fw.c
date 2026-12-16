/* NON_MATCHING — wear axis gate + sleep abandon helper from maps.
 *
 * Cite-only deepening (2026-12-14):
 * - Sleep wear cb @0x4b44 (TK5_RAM_SLEEP_WEAR_CB); charge ROM cbs @0x4b4c/50 — wear_fw.h / NAMED-RAM.
 * - Wear abandon ≠ ADV go-dark (0x0208 USERLOG-only); soft-poweroff = POWER_LOW-only.
 */
#include "wear_fw.h"

int tk5_wear_axis_ok(uint8_t axis)
{
    return axis >= TK5_WEAR_AXIS_LO && axis <= TK5_WEAR_AXIS_HI;
}

int tk5_sleep_wear_abandoned(uint8_t abandon_flag)
{
    return abandon_flag == 1;
}

/* --- NON_MATCHING readable device draft of wear leaf FUN_01e09fb2 (48 B) ---
 * Gate A stock_size=48 AUTHORITATIVE (units.json lines 3235-3240; report.json
 * ours_len=stock_len=matched_bytes=48, match_pct=100.0, identical=true).
 * CFG cites q32s-out/matching/disasm/FUN_01e09fb2.lst ONLY (q32s ISA; no Thumb/capstone).
 * Documentation-grade; stock owner remains asm/FUN_01e09fb2.s (INCLUDE_ASM keep).
 * Do NOT flip units.json. tk5_-prefixed — no link collision. Not linked as replacement
 * until matching_report proves byte identity (PROMOTE.md Gate A rule).
 * Cross-cite: existing host helpers tk5_wear_axis_ok + TK5_WEAR_AXIS_LO/HI (5..0x50,
 * wear_fw.h:34-35) govern the downstream obj+0x441 flag clear per IMU-WEAR-FINDINGS;
 * the .lst 0x20-0x24 check below is a separate axis-index window (base -30, span >4).
 */
#define TK5_WEAR_MSG_TYPE    13u      /* .lst 0x10: if (r0 != 13) bail          */
#define TK5_WEAR_MSG_SUBTYPE 2u       /* .lst 0x16: if r0 != 2 -> subtype gate   */
#define TK5_WEAR_AXIS_WIN_BASE 30u    /* .lst 0x20: r0 = r2 + (-30)              */
#define TK5_WEAR_AXIS_WIN_SPAN 4u     /* .lst 0x24: if (r0 > 4) retry packet read*/

extern void   tk5_wear_pkt_read(void);      /* declare-only ROM/IMU packet call, .lst 0xc */
extern uint32_t tk5_wear_type_r0(void);     /* r0 after packet read (.lst 0x10)           */
extern uint32_t tk5_wear_slot4(void);       /* [sp+4] subtype slot (.lst 0x14)            */
extern uint32_t tk5_wear_axis_slot8(void);  /* [sp+8] axis value (.lst 0x1a helper r2)    */
extern void   tk5_wear_axis_dispatch(uint32_t idx); /* tbb [r0], idx 0..4, .lst 0x28      */

void tk5_wear_leaf_probe(void)
{
    for (;;) { /* .lst 0x24: out-of-window retries packet read (goto 0x6 back-edge) */
        tk5_wear_pkt_read();                          /* .lst 0xc; r1=sp+4, r2=16 */
        if (tk5_wear_type_r0() != TK5_WEAR_MSG_TYPE) return;   /* .lst 0x10 bail   */
        if (tk5_wear_slot4() != TK5_WEAR_MSG_SUBTYPE) return;  /* .lst 0x14-0x16   */
        uint32_t idx = tk5_wear_axis_slot8() - TK5_WEAR_AXIS_WIN_BASE; /* .lst 0x20 */
        if (idx > TK5_WEAR_AXIS_WIN_SPAN) continue;               /* .lst 0x24      */
        tk5_wear_axis_dispatch(idx);                   /* .lst 0x28 tbb [r0]        */
        return;                                        /* .lst 0x2c-0x2e: rts       */
    }
}

/* --- NON_MATCHING readable device draft of FUN_01e03e6c (charge/wear query, 34 B) ---
 * Gate A stock_size=34 AUTHORITATIVE (units.json; report.json ours_len=stock_len=
 * matched_bytes=34, match_pct=100.0, identical=true). CFG cites
 * q32s-out/matching/disasm/FUN_01e03e6c.lst ONLY (q32s ISA; no Thumb/capstone).
 * Stock owner remains asm/FUN_01e03e6c.s (INCLUDE_ASM keep); units.json NOT flipped.
 * tk5_-prefixed — no link collision. ROM cbs @0x4b4c/@0x4b50 are DECLARE-ONLY:
 * the slot table base r5=0x4a70 is stock RAM; installer bodies live in ROM and
 * must not be invented here.
 */

/* Slot-table accessor stubs (declare-only; real bindings resolve at link in device FW). */
typedef uint32_t (*tk5_rom_cb_t)(void);
extern tk5_rom_cb_t *tk5_charge_cb_table(uint32_t ram_addr); /* base+r5 offset read */

uint32_t tk5_charge_wear_query(void)
{
    /* r5 = 0x4a70 (.lst 0x2-0x7): stock RAM slot-table base. */
    uint32_t result = 0;                                   /* .lst 0xc: r4 = 0 default */

    tk5_rom_cb_t *cb0_slot = tk5_charge_cb_table(TK5_RAM_CHARGE_CB0); /* .lst 0x8: [r5+220]=0x4b4c */
    if (cb0_slot != 0 && *cb0_slot != 0) {
        (*cb0_slot)();                                      /* .lst 0xe-0x10: call iff non-NULL; result discarded */
    }

    tk5_rom_cb_t *cb1_slot = tk5_charge_cb_table(TK5_RAM_CHARGE_CB1); /* .lst 0x14: [r5+224]=0x4b50 */
    if (cb1_slot != 0 && *cb1_slot != 0) {
        result = (*cb1_slot)();                             /* .lst 0x1a-0x1c: r4 = r0; else r4 stays 0 (.lst 0xc) */
    }
    return result;                                          /* .lst 0x1e-0x20: r0=r4; pop r5/r4/rets */
}
/* Caller contract (cite, not invented): PWM start / bphr_user_meas_open treat
 * return==TK5_CHARGE_WEAR_FAIL (5) as wear-fail (wave3). 0 = no CB ran. */

/* --- NON_MATCHING readable device draft of FUN_01e03148 (Gate A 34) ---
 * Gate A stock_size=34 AUTHORITATIVE (units.json; report.json ours_len=stock_len=
 * matched_bytes=34, match_pct=100.0, identical=true). CFG cites
 * q32s-out/matching/disasm/FUN_01e03148.lst ONLY (q32s ISA; no Thumb/capstone).
 * Stock owner remains asm/FUN_01e03148.s (INCLUDE_ASM keep); units.json NOT flipped.
 * Sibling of FUN_01e03126 (same shape; that leaf uses b[obj+9]/[obj+4] — fuel
 * home owns tk5_fuel_byte9_store_03126). Fully inline rts — zero helpers.
 * Modeling: r1=0x3EA0; obj=[0x3EA0+44]; if obj: optional h[*out]=b[obj+8](u),
 * ret=[obj+0]; else optional h[*out]=0, ret=0. Absolute [lit+off] — not *lit.
 */
uint32_t tk5_wear_byte8_store_03148(uint16_t *out)
{
    volatile uint8_t *obj =
        *(volatile uint8_t *volatile *)(uintptr_t)(0x3EA0u + 44u); /* .lst 0x0–0x6 */

    if (obj != 0) {                                          /* .lst 0x8: if (r1==0) → +0x14 */
        if (out != 0) {                                      /* .lst 0xa: if (r0==0) → +0x10 */
            *out = (uint16_t)obj[8];                         /* .lst 0xc–0xe: r2=b[r1+8](u); h[r0]=r2 */
        }
        return *(volatile uint32_t *)(void *)obj;            /* .lst 0x10–0x12: r1=[r1+0]; goto +0x1e */
    }
    if (out != 0) {                                          /* .lst 0x14: if (r0==0) → +0x1c */
        *out = 0;                                            /* .lst 0x16–0x18: r1=0; h[r0]=r1 */
    }
    return 0;                                                /* .lst 0x1c–0x20: r1=0; r0=r1; rts */
}

/* --- NON_MATCHING readable device draft of FUN_01e0316a (Gate A 70) ---
 * Gate A stock_size=70 AUTHORITATIVE (units.json; report.json ours_len=stock_len=
 * matched_bytes=70, match_pct=100.0, identical=true). CFG cites
 * q32s-out/matching/disasm/FUN_01e0316a.lst ONLY (q32s ISA; no Thumb/capstone).
 * Stock owner remains asm/FUN_01e0316a.s (INCLUDE_ASM keep); units.json NOT flipped.
 * One bare call @+0x1a: next-insn AUTHORITATIVE
 *   printf $((0x1E0316A+0x1a+2+(-414))) → VA 0x1E02FE8 (FUN_01e02fe8 size 178) —
 *   deepened below as tk5_wear_slot_init_02fe8. Absolute slot base 0x24D6 — not *lit.
 */
uint32_t tk5_wear_slot_init_02fe8(uint32_t src_va, uint16_t *dst,
                                  uint32_t len, uint16_t *base);

uint16_t tk5_wear_slot_pack_0316a(uint32_t mode)
{
    volatile uint16_t *slot =
        (volatile uint16_t *)(uintptr_t)0x24D6u; /* .lst +0x2: r4 = 0x24D6 */
    volatile uint8_t *b = (volatile uint8_t *)(void *)slot;
    uint8_t hi;
    uint8_t lo;

    if (slot[0] == 0) { /* .lst +0x8/+0xc: h[r4]==0 → init helper */
        tk5_wear_slot_init_02fe8(
            0x1E35FEFu,                                 /* .lst +0x10: r0 */
            (uint16_t *)(uintptr_t)(0x24D6u + 2u),      /* .lst +0xe: r1 = r4+2 */
            16u,                                        /* .lst +0x16: r2 = 16 */
            (uint16_t *)(uintptr_t)0x24D6u);            /* .lst +0x18: r3 = r4 */
    }

    if (mode == 2u) {                                       /* .lst +0x1c */
        hi = b[6];                                          /* .lst +0x2c */
        lo = b[7];                                          /* .lst +0x2e */
    } else if (mode == 1u) {                                /* .lst +0x20 */
        hi = b[4];                                          /* .lst +0x32 */
        lo = b[5];                                          /* .lst +0x34 */
    } else if (mode == 0u) {                                /* .lst +0x24 */
        hi = b[2];                                          /* .lst +0x26 */
        lo = b[3];                                          /* .lst +0x28 */
    } else {
        return 0xFFFFu;                                     /* .lst +0x3c/+0x42: r0=0xFFFF; .l */
    }

    /* .lst +0x36: r0 <= insert(r1, p:8, l:24); +0x42: r0 = r0.l (u) */
    return (uint16_t)((uint32_t)lo | ((uint32_t)hi << 8));
}

/* Declare-only helpers for FUN_01e02fe8 — next-insn AUTHORITATIVE (listing hex tags).
 * +0x1c `81 f3` tag 0x312A0 → 0x1E342A8 (mid +0x20 of FUN_01e34288; ≠ entry 0x1E34288).
 * +0x2c `81 f3` tag 0x313D8 → 0x1E343F0 (mid +0x30 of FUN_01e343c0; ≠ entry).
 * +0x44 `81 f3` tag 0x31416 → 0x1E34446 (mid +0x48 of FUN_01e343fe; ≠ entry).
 * +0x4e `81 f3` tag 0x313D8 → 0x1E34412 (mid +0x14 of FUN_01e343fe; ≠ +0x2c).
 * +0x8c `81 f3` tag 0x31416 → 0x1E3448E (mid +0x44 of FUN_01e3444a; ≠ +0x44).
 * +0x96 `81 f3` tag 0x313D8 → 0x1E3445A (mid +0x10 of FUN_01e3444a; ≠ +0x2c/+0x4e).
 * +0x58 `98 f3` tag 0x303F14 → ROM 0x2103F14.
 * +0x62 `98 f3` tag 0x303F04 → ROM 0x2103F04 (≠ +0x58). */
void *tk5_wear_call_342a8(uint32_t path_a, uint32_t path_b); /* .lst +0x1c */
uint32_t tk5_wear_call_343f0(void *handle, void *buf, uint32_t n); /* .lst +0x2c */
uint32_t tk5_wear_call_34446(void *handle, uint32_t a, uint32_t b); /* .lst +0x44 */
uint32_t tk5_wear_call_34412(void *handle, void *buf, uint32_t n); /* .lst +0x4e ≠343f0 */
uint32_t tk5_wear_rom_03f14(uint32_t src_va); /* .lst +0x58 ROM */
uint32_t tk5_wear_rom_03f04(void *slot, uint32_t src_va, uint32_t dig); /* .lst +0x62 ROM ≠03f14 */
uint32_t tk5_wear_call_3448e(void *handle, uint32_t pos, uint32_t zero); /* .lst +0x8c */
uint32_t tk5_wear_call_3445a(void *handle, void *dst, uint32_t n); /* .lst +0x96 */

/* --- NON_MATCHING readable device draft of FUN_01e02fe8 (Gate A 178) ---
 * Gate A stock_size=178 AUTHORITATIVE (units.json; report.json ours_len=stock_len=
 * matched_bytes=178, match_pct=100.0, identical=true). CFG cites
 * q32s-out/matching/disasm/FUN_01e02fe8.lst ONLY (q32s ISA; no Thumb/capstone).
 * Stock owner remains asm/FUN_01e02fe8.s (INCLUDE_ASM keep); units.json NOT flipped.
 * Deepen of declare-only cited by tk5_wear_slot_pack_0316a. Helpers outside Gate A =
 * declare-only (mid-window / ROM). .lst arity: r0=src_va r1=dst r2=len r3=base;
 * r0 return status (3/5/4/0). Lit open args from listing decimal → 0x1E35FC1/0x1E377DF.
 * shortcut: frame[] fills by declare-only helpers unmodeled, deepen callees later.
 */
uint32_t tk5_wear_slot_init_02fe8(uint32_t src_va, uint16_t *dst,
                                  uint32_t len, uint16_t *base)
{
    uint8_t frame[64];
    void *handle;
    uint32_t status = 3u;   /* r10 */
    uint32_t offset = 32u;  /* r4 */
    uint32_t idx = 0u;      /* r5 */
    uint32_t found_st = 0u; /* r12 */
    uint32_t count;
    uint32_t dig;
    uint32_t size;
    uint32_t pos;
    uint32_t nread;

    *base = 0; /* .lst +0xc..+0xe: r0=0; h[r3+0]=r0 */

    handle = tk5_wear_call_342a8(0x1E35FC1u, 0x1E377DFu); /* .lst +0x10..+0x1c → 0x1E342A8 */
    if (handle == 0) /* .lst +0x24: if (r7==0) → +0xac */
        return status;

    nread = tk5_wear_call_343f0(handle, frame, 32u); /* .lst +0x26..+0x2c → 0x1E343F0 */
    if (nread != 32u) /* .lst +0x30: if (r0!=32) → +0xac */
        return status;

    /* .lst +0x34..+0x3c: r13=sp+48; r12=0; r5=0; goto +0x6c */
    found_st = 0u;
    idx = 0u;
    goto loop_cond;

loop_body: /* .lst +0x3e */
    (void)tk5_wear_call_34446(handle, 0u, offset); /* .lst +0x3e..+0x44 → 0x1E34446 */
    nread = tk5_wear_call_34412(handle, frame + 32, 32u); /* .lst +0x48..+0x4e → 0x1E34412 */
    if (nread != 32u) /* .lst +0x52 → +0xac; r10 still 3 */
        return 3u;

    dig = tk5_wear_rom_03f14(src_va); /* .lst +0x56..+0x58 ROM → 0x2103F14 */
    if (tk5_wear_rom_03f04(frame + 48, src_va, dig) == 0u) /* .lst +0x5e..+0x66 ROM → 0x2103F04 */
        goto matched; /* .lst +0x66 → +0x78 */

    idx += 1u;     /* .lst +0x68 */
    offset += 32u; /* .lst +0x6a */

loop_cond: /* .lst +0x6c */
    count = (uint32_t)*(uint16_t *)(void *)(frame + 12); /* .lst +0x6c: h[sp+12] (u) */
    if (idx < count) /* .lst +0x70..+0x72: r6=r5.l; if (r6 < r0) → +0x3e */
        goto loop_body;
    goto after_loop; /* .lst +0x76 → +0xa0 */

matched: /* .lst +0x78 */
    size = *(uint32_t *)(void *)(frame + 40); /* .lst +0x78: [sp+40] */
    found_st = 4u; /* .lst +0x7a: r12=4 */
    if (len < size) /* .lst +0x7c: if (r9 < r0) → +0xa0 */
        goto after_loop;

    pos = *(uint32_t *)(void *)(frame + 36); /* .lst +0x80: r1=[sp+36] */
    *base = (uint16_t)size; /* .lst +0x82: h[r11+0]=r0 */
    found_st = 0u; /* .lst +0x88: r12=0 */
    (void)tk5_wear_call_3448e(handle, pos, 0u); /* .lst +0x86..+0x8c → 0x1E3448E */
    nread = tk5_wear_call_3445a(handle, dst, size); /* .lst +0x90..+0x96 → 0x1E3445A */
    if (nread != size) /* .lst +0x9a..+0x9c: if (r0!=r1) → +0xac */
        return 3u;

after_loop: /* .lst +0xa0 */
    count = (uint32_t)*(uint16_t *)(void *)(frame + 12); /* .lst +0xa0 */
    status = 5u; /* .lst +0xa4: r10=5 */
    if (count == idx) /* .lst +0xa6: if (r0==r6) → +0xac keep 5 */
        return status;
    return found_st; /* .lst +0xaa: r10=r12; +0xac r0=r10 */
}

/* --- NON_MATCHING readable device draft of FUN_01e15e8c (Gate A 24) ---
 * Gate A stock_size=24 AUTHORITATIVE (units.json; report.json ours_len=stock_len=
 * matched_bytes=24, match_pct=100.0, identical=true). CFG cites
 * q32s-out/matching/disasm/FUN_01e15e8c.lst ONLY (q32s ISA; no Thumb/capstone).
 * Stock owner remains asm/FUN_01e15e8c.s (INCLUDE_ASM keep); units.json NOT flipped.
 * Fully inline rts — zero helpers. Absolute [0x3AB0+300] obj ptr, then b[obj+228].
 * Arity re-derived: void in, r0 out (1 if byte nonzero, else 0).
 */
uint32_t tk5_wear_obj_byte228_probe(void)
{
    volatile uint8_t *obj =
        *(volatile uint8_t *volatile *)(uintptr_t)(0x3AB0u + 300u); /* .lst 0x0–0x6 */

    if (obj == 0) /* .lst 0xa: if (r0==0) → +0x14 */
        return 0; /* .lst 0x14: r0=0; rts */
    if (obj[228] != 0) { /* .lst 0xc: r1=b[r0+228](u); 0x12: if (r1!=0) → +0x16 */
        return 1; /* .lst 0x10: r0=1; fall to rts @+0x16 */
    }
    return 0; /* .lst 0x14: r0=0; rts */
}

/* --- NON_MATCHING readable device draft of FUN_01e21bbc (Gate A 22) ---
 * Gate A stock_size=22 AUTHORITATIVE (units.json; report.json ours_len=stock_len=
 * matched_bytes=22, match_pct=100.0, identical=true).
 * CFG cites q32s-out/matching/disasm/FUN_01e21bbc.lst ONLY (q32s ISA; no Thumb/capstone).
 * Stock owner remains asm/FUN_01e21bbc.s (INCLUDE_ASM keep); units.json NOT flipped.
 * Fully inline rts — zero helpers. Absolute [0x3AB0+300] obj ptr, then word[obj+184].
 * Same obj root as tk5_wear_obj_byte228_probe; names stay separate (byte@+228 vs word@+184).
 * Arity re-derived: void in, r0 out (loaded word, or 0 if obj null).
 */
uint32_t tk5_wear_obj_word184_load(void)
{
    uint32_t obj =
        *(volatile uint32_t *)(uintptr_t)(0x3AB0u + 300u); /* .lst 0x0–0x6 */

    if (obj == 0) /* .lst 0xa: if (r0==0) → +0x12 */
        return 0; /* .lst 0x12: r0=0; rts */
    return *(volatile uint32_t *)(uintptr_t)(obj + 184u); /* .lst 0xc: [r0+184]; rts */
}

/* --- NON_MATCHING readable device draft of FUN_01e24bf8 (Gate A 16) ---
 * Gate A stock_size=16 AUTHORITATIVE (units.json; report.json ours_len=stock_len=
 * matched_bytes=16, match_pct=100.0, identical=true).
 * CFG cites q32s-out/matching/disasm/FUN_01e24bf8.lst ONLY (q32s ISA; no Thumb/capstone).
 * Stock owner remains asm/FUN_01e24bf8.s (INCLUDE_ASM keep); units.json NOT flipped.
 * Fully inline rts — zero helpers. Live-in r0=obj r1=v.
 * Clears [obj+4]/[obj+8]; if (v<=1) v=0; then [obj+0]=v.
 */
void tk5_wear_obj_fields_init_24bf8(void *obj, uint32_t v)
{
    volatile uint32_t *o = (volatile uint32_t *)obj;

    o[1] = 0; /* .lst 0x0–0x2: r2=0; [r0+4]=r2 */
    o[2] = 0; /* .lst 0x4: [r0+8]=r2 */
    if (!(v > 1u)) /* .lst 0x6: ifs (r1 > 1) goto +0xc */
        v = 0; /* .lst 0xa: r1=0 */
    o[0] = v; /* .lst 0xc: [r0+0]=r1; 0xe: rts */
}

/* --- NON_MATCHING readable device draft of FUN_01e240d0 (Gate A 64) ---
 * Gate A stock_size=64 AUTHORITATIVE (units.json; report.json ours_len=stock_len=
 * matched_bytes=64, match_pct=100.0, identical=true).
 * CFG cites q32s-out/matching/disasm/FUN_01e240d0.lst ONLY (q32s ISA; no Thumb/capstone).
 * Stock owner remains asm/FUN_01e240d0.s (INCLUDE_ASM keep); units.json NOT flipped.
 * Zero-call fully-inline {pc,r4} — no helpers. Live-in r0=table r1=idx_in.
 * Clamp/% arithmetic follows .lst exactly (+10, %25, -11, -25); no invented wrap.
 */
uint32_t tk5_wear_table_index_40d0(void *table, int32_t idx_in)
{
    int32_t r1 = idx_in;
    int32_t r2;
    int32_t r3;
    uint32_t r4;
    int32_t r4s;

    r2 = r1 + 10; /* .lst +0x2 */
    r3 = (int32_t)(int16_t)r2; /* .lst +0x4: r3 = r2.l (s) */
    if (!(r3 > 0)) /* .lst +0x6: ifs (r3 > 0) goto +0xc */
        r2 = 0; /* .lst +0xa */
    r2 += 14; /* .lst +0xc */
    r3 = r2 - r1; /* .lst +0xe */
    r4 = (uint32_t)(uint16_t)r3; /* .lst +0x10: r4 = r3.l (u) */
    r2 = 25; /* .lst +0x12 */
    r4 = r4 % (uint32_t)r2; /* .lst +0x14: r4 = r4 % r2 (u) */
    r3 = r3 - (int32_t)r4; /* .lst +0x18 */
    r1 += r3; /* .lst +0x1a */
    r3 = -11; /* .lst +0x1c */
    r3 = r3 - r1; /* .lst +0x1e */
    r4s = (int32_t)(int16_t)r3; /* .lst +0x20: r4 = r3.l (s) */
    if (!(r4s > -25)) /* .lst +0x22: ifs (r4 > -25) goto +0x28 */
        r3 = -25; /* .lst +0x26 */
    r1 += 10; /* .lst +0x28 */
    r3 += r1; /* .lst +0x2a */
    r3 += 25; /* .lst +0x2c */
    r4 = (uint32_t)(uint16_t)r3; /* .lst +0x2e: r4 = r3.l (u) */
    r2 = (int32_t)(r4 % (uint32_t)r2); /* .lst +0x30: r2 still 25; r2 = r4 % r2 (u) */
    r2 = r2 - r3; /* .lst +0x34 */
    r1 += r2; /* .lst +0x36 */
    r1 = (int32_t)(int16_t)r1; /* .lst +0x38: r1 = r1.l (s) */
    return ((volatile uint32_t *)table)[r1]; /* .lst +0x3a: [r0+r1<<2]; +0x3e {pc,r4} */
}
