/* NON_MATCHING — readable map of FUN_01e0e7c2 (wave68 + Local ABI notes).
 * MATCHING body: asm/FUN_01e0e7c2.s (46 B).
 *
 * Cite-only deepening (2026-12-14):
 * - Soft-timer LIVE CLOSED: e7c2→e5ee (HR/BP/SpO2/HRV/STRESS cbs) — measure_fw.h.
 * - +0x104 / 0x4504 stock NULL CLOSED (LED desc dual-use ≠ LIVE TX); Gate B = parity/ycbt_measure.*
 *
 * if (start_stop > 2) { FUN_01e09590(); return 0; }
 * stop (0): clear enable bit + stop helper
 * start: if FUN_01e09590()!=0 fail; else set bit + start helper
 * switch (mtype):
 *   0 HR     stop FUN_01e0e62a / start FUN_01e0e5ee(FUN_01e0eb1c, 1000)
 *   1 BP     stop FUN_01e0e6b2 / start FUN_01e0e674
 *   2 SpO2   stop FUN_01e0e644 / start FUN_01e0f402 timer (10B alloc; fail →
 *            FUN_01e0e93e(2,2))
 *   4        no-op break
 *   10 HRV   stop FUN_01e0e70c / start FUN_01e0e6cc
 *   12 STRESS stop FUN_01e0e760 / start FUN_01e0e726
 *   default  return 0
 * FUN_01e0e774(status); return 1 on handled path
 *
 * shortcut: ROM helpers not reimplemented — Gate B in parity/ycbt_measure.*
 */
#include "measure_fw.h"

uint16_t tk5_measure_enable_bit(uint8_t mtype)
{
    switch (mtype) {
    case TK5_MTYPE_HR:
        return TK5_MEAS_BIT_HR;
    case TK5_MTYPE_BP:
        return TK5_MEAS_BIT_BP;
    case TK5_MTYPE_SPO2:
        return TK5_MEAS_BIT_SPO2;
    case TK5_MTYPE_HRV:
        return TK5_MEAS_BIT_HRV;
    case TK5_MTYPE_STRESS:
        return TK5_MEAS_BIT_STRESS;
    default:
        return 0;
    }
}

/* Device-side draft of FUN_01e0e3ac (40B) — walk measure-type table @0x3AB0+16.
 * .lst: 12 slots ×4; if b[slot+4]==mtype call helper(idx); INCLUDE_ASM keep. */
void tk5_meas_type_walk(uint32_t mtype)
{
    volatile uint32_t *base = (volatile uint32_t *)(uintptr_t)0x3ab0u;
    uint32_t *tbl = (uint32_t *)(uintptr_t)base[4]; /* .lst [r6+16] */
    uint32_t i;

    for (i = 0; i < 12u; i++) {                  /* .lst r7 0..48 step 4 */
        uint8_t tag = *(volatile uint8_t *)(uintptr_t)(tbl[i] + 4u);
        if (tag == (uint8_t)mtype) {             /* .lst 0x14–0x16 */
            tk5_meas_type_hit(i);                /* .lst 0x1a–0x1c */
            return;
        }
    }
}

/* Device-side draft of FUN_01e0c84c (Gate A 40) — LIVE/algo gate.
 * .lst: r2=b[0x4a70+124]; r1=(r2<5); r2=b[0x4400+264]; if bit4 set r0=0;
 * return r0&r1. INCLUDE_ASM keep. */
uint32_t tk5_meas_gate(void)
{
    volatile uint8_t *algo = (volatile uint8_t *)(uintptr_t)0x4a70u;
    volatile uint8_t *obj = (volatile uint8_t *)(uintptr_t)0x4400u;
    uint32_t ok = 1u;
    uint32_t stage_ok = 1u;
    uint8_t stage = algo[124]; /* .lst +0x6 */
    uint8_t flags = obj[264];  /* .lst +0x1a */

    if (stage >= 5u)           /* .lst +0xe if (r2 < 5) */
        stage_ok = 0u;
    if ((flags & 16u) != 0u)   /* .lst +0x1e bit4 set → fail */
        ok = 0u;
    return ok & stage_ok;      /* .lst +0x24 */
}

/* Device-side draft of FUN_01e0ce18 (Gate A 42) — measure/algo stage arm + toggle commit.
 * q32s .lst widths: b[]=byte, h[]=halfword, bare []=word. Register-context bases
 * (r14 guard block, r3 ctrl block, r9 halfword base) and payload r7 are NOT resolved
 * to literals inside Gate A — declared as parameters; no invented addresses beyond the
 * one observed literal (r1=0x4400 @+0xe). Both tail gotos land outside Gate A →
 * declare-only stubs. Matching-C not realistic (register context + out-of-Gate-A tails);
 * NON_MATCHING + INCLUDE_ASM is success. Do NOT flip units.json kind. */
uint32_t tk5_meas_stage_arm_toggle(volatile uint8_t *guard_r14,
                                   volatile uint8_t *ctrl_r3,
                                   volatile uint8_t *half_r9,
                                   uint32_t payload_r7)
{
    if (guard_r14[252] == 0u) {                          /* .lst +0x0 b[r14+252]; +0x4 if==0 */
        tk5_meas_stage_arm_bail();                       /* declare-only: tail goto +0x280, outside Gate A */
        return 0u;                                       /* placeholder — guard-path ret not visible in Gate A */
    }

    *(volatile uint32_t *)((uintptr_t)ctrl_r3 + 100u) = payload_r7;  /* .lst +0x8 [r3+100]=r7 (word) */

    volatile uint8_t bit = ctrl_r3[28];                  /* .lst +0xa b[r3+28] (byte read) */
    bit ^= 1u;                                           /* .lst +0xc r0 ^= 1 (toggle) */
    *(volatile uint8_t *)(uintptr_t)(0x4400u + 337u) = bit; /* .lst +0xe..+0x14 b[0x4400+337]=r0 — only literal base in body */

    *(volatile uint16_t *)((uintptr_t)half_r9 + 96u) = 30u;         /* .lst +0x18..+0x1a h[r9+96]=30 (halfword) */
    *(volatile uint32_t *)((uintptr_t)ctrl_r3 + 96u) = 0x41C80000u; /* .lst +0x1e..+0x24 [r3+96]=0x41C80000 (==25.0f IEEE754); word */

    return 7u;                                           /* .lst +0x26 r0=7; +0x28 tail goto +0x5e, outside Gate A (declare-only) */
}

/* Device-side draft of FUN_01e0cef8 (Gate A 42 AUTHORITATIVE) — measure/algo stage arm
 * WITH runtime callback slot: sibling of tk5_meas_stage_arm_toggle (FUN_01e0ce18), distinct name.
 * q32s .lst widths: b[]=byte, h[]=halfword, bare []=word. Register-context bases
 * (r14 guard block, r9 halfword base) and caller-context ctrl block are NOT resolved
 * to literals inside Gate A — declared as parameters; no invented addresses in the body
 * (unlike 0ce18 there is no 0x4400 literal here). CFG quirk verified from .lst: at +0xe
 * `if (r1 == 0) goto +0x16` skips BOTH `call r1` (+0x10) AND `r3 = [r9+84]` (+0x12),
 * so the ctrl block falls back to caller register context when the callback slot is NULL.
 * Both tail gotos land outside Gate A → declare-only stubs. Matching-C not realistic
 * (register context + out-of-Gate-A tails); NON_MATCHING + INCLUDE_ASM is success.
 * Do NOT flip units.json kind. */
typedef void (*tk5_meas_arm_cb_t)(void); /* ABI unresolved in Gate A — call-site draft only */

uint32_t tk5_meas_stage_arm_cb5(volatile uint8_t *guard_r14,
                                volatile uint8_t *half_r9,
                                volatile uint8_t *ctrl_ctx)
{
    if (guard_r14[252] == 0u) {                          /* .lst +0x0 b[r14+252]; +0x4 if==0 */
        tk5_meas_stage_arm_cb5_bail();                   /* declare-only: tail goto +0x2c2, outside Gate A */
        return 0u;                                       /* placeholder — guard-path ret not visible in Gate A */
    }

    volatile uint32_t cb = *(volatile uint32_t *)((uintptr_t)half_r9 + 192u); /* .lst +0x8 r1=[r9+192] (word slot) */
    volatile uint8_t *ctrl = ctrl_ctx;                   /* caller register context until +0x12 reload */

    if (cb != 0u) {                                      /* .lst +0xe if(r1==0) goto +0x16 — skips call AND r3 load */
        ((tk5_meas_arm_cb_t)(uintptr_t)cb)();            /* .lst +0x10 call r1 (ABI unresolved in Gate A) */
        ctrl = (volatile uint8_t *)(uintptr_t)*(volatile uint32_t *)((uintptr_t)half_r9 + 84u); /* .lst +0x12 r3=[r9+84] */
    }

    *(volatile uint32_t *)((uintptr_t)ctrl + 100u) = 5u;         /* .lst +0x16..+0x18 [r3+100]=5 (word; bare [] convention) */
    *(volatile uint16_t *)((uintptr_t)half_r9 + 96u) = 100u;     /* .lst +0x1a..+0x1c h[r9+96]=100 (halfword) */
    *(volatile uint32_t *)((uintptr_t)ctrl + 96u) = 0x437A0000u; /* .lst +0x20..+0x26 [r3+96]=0x437A0000 (==250.0f IEEE754); word */

    return 0u;                                           /* .lst +0xc r0=0 is the last visible r0 write in Gate A; +0x28 tail goto +0x68 outside Gate A (declare-only) */
}

/* Declare-only: .lst +0x4 guard goto +0x2A4 / +0x2e ok goto +0x3D0 outside Gate A. */
void tk5_meas_stage_arm_v100_bail(void);
void tk5_meas_stage_arm_v100_cont(void);

/* Device-side draft of FUN_01e0ce4e (Gate A stock_size=48 AUTHORITATIVE) — measure/algo
 * stage arm sibling of tk5_meas_stage_arm_toggle (0ce18) with half=40 / float 0x42C80000
 * (100.0f) and extra ctrl bytes +30/+31. INCLUDE_ASM keep. */
uint32_t tk5_meas_stage_arm_v100(volatile uint8_t *guard_r14,
                                 volatile uint8_t *ctrl_r3,
                                 volatile uint8_t *half_r9,
                                 uint32_t payload_r7)
{
    if (guard_r14[252] == 0u) {                          /* .lst +0x0..+0x4 */
        tk5_meas_stage_arm_v100_bail();                  /* declare-only: goto +0x2A4 */
        return 0u;
    }

    *(volatile uint32_t *)((uintptr_t)ctrl_r3 + 100u) = payload_r7; /* .lst +0x8 */

    {
        volatile uint8_t bit = ctrl_r3[28];               /* .lst +0xa */
        bit ^= 1u;                                       /* .lst +0xc */
        *(volatile uint8_t *)(uintptr_t)(0x4400u + 337u) = bit; /* .lst +0xe..+0x14 */
    }

    *(volatile uint16_t *)((uintptr_t)half_r9 + 96u) = 40u;         /* .lst +0x18..+0x1a */
    *(volatile uint32_t *)((uintptr_t)ctrl_r3 + 96u) = 0x42C80000u; /* .lst +0x1e..+0x24 (==100.0f) */
    ctrl_r3[30] = 5u;                                              /* .lst +0x26..+0x28 */
    ctrl_r3[31] = 4u;                                              /* .lst +0x2a..+0x2c */
    tk5_meas_stage_arm_v100_cont();                                /* .lst +0x2e goto +0x3D0 */
    return 0u;
}

/* Declare-only: .lst +0x4 guard goto +0x2F2 / +0x2e ok goto +0x356 outside Gate A. */
void tk5_meas_stage_arm_v50_bail(void);
void tk5_meas_stage_arm_v50_cont(void);

/* Device-side draft of FUN_01e0cec8 (Gate A stock_size=48 AUTHORITATIVE) — measure/algo
 * stage arm sibling of tk5_meas_stage_arm_v100 (0ce4e) with half=80 / float 0x42480000
 * (50.0f) and ctrl bytes +30/+31. INCLUDE_ASM keep. */
uint32_t tk5_meas_stage_arm_v50(volatile uint8_t *guard_r14,
                                volatile uint8_t *ctrl_r3,
                                volatile uint8_t *half_r9)
{
    if (guard_r14[252] == 0u) {                          /* .lst +0x0..+0x4 */
        tk5_meas_stage_arm_v50_bail();                   /* declare-only: goto +0x2F2 */
        return 0u;
    }

    {
        volatile uint8_t bit = ctrl_r3[28];               /* .lst +0x8 */
        bit ^= 1u;                                       /* .lst +0xa */
        *(volatile uint8_t *)(uintptr_t)(0x4400u + 337u) = bit; /* .lst +0xc..+0x12 */
    }

    *(volatile uint32_t *)((uintptr_t)ctrl_r3 + 100u) = 4u;         /* .lst +0x16..+0x18 */
    *(volatile uint16_t *)((uintptr_t)half_r9 + 96u) = 80u;         /* .lst +0x1a..+0x1c */
    *(volatile uint32_t *)((uintptr_t)ctrl_r3 + 96u) = 0x42480000u; /* .lst +0x20..+0x26 (==50.0f) */
    ctrl_r3[30] = 5u;                                              /* .lst +0x28..+0x2a */
    ctrl_r3[31] = 4u;                                              /* .lst +0x2c — r1 still 4 from +0x16 */
    tk5_meas_stage_arm_v50_cont();                                 /* .lst +0x2e goto +0x356 */
    return 0u;
}

/* Device-side draft of FUN_01e0c6a0 (Gate A stock_size=52 AUTHORITATIVE) — measure opcode-32
 * pack leaf, sibling of tk5_meas_gate / stage-arm family. .lst guards: opcode!=32 OR kind!=4 OR
 * b[src]!=1 → epilogue (+0x32 {pc,r4}=[sp++], no call). On success: r4=0xB38 literal; ROM copy
 * call (`97 f3` @+0x1e → VA 0x20FA844 = 0x1E00000+unsigned tag family, NOT app base+rel);
 * pack b[r4+1..+3] little-endian into r0 (insert p:8/l:8 then p:16/l:8); short call @+0x30
 * (`c9 17`, rel=-110 → target = call_site+2+rel = 0x1E0C6D2-0x6E = 0x1E0C664, NOT naive
 * base+rel). Both call targets are outside Gate A → declare-only stubs; register-context ABI
 * unresolved in Gate A → no invented addresses beyond the one observed literal (0xB38).
 * Matching-C not realistic (two out-of-Gate-A calls, retval unobservable); NON_MATCHING +
 * INCLUDE_ASM is success. Do NOT flip units.json kind to c. */
uint32_t tk5_meas_opcode32_pack_call(uint32_t opcode, uint32_t kind, volatile uint8_t *src)
{
    if ((opcode != 32u) || (kind != 4u) || (src[0] != 1u)) { /* .lst +0x4/+0x8/+0xe guards → epilogue */
        return 0u;                                           /* placeholder — bail-path ret not visible in Gate A */
    }

    volatile uint8_t *stage = (volatile uint8_t *)(uintptr_t)0xb38u; /* .lst +0x12: r4 = 2872 (0xB38) — only literal base in body */

    tk5_meas_rom_copy((uint32_t)(uintptr_t)stage, src, kind); /* .lst +0x18..+0x1e: r0=r4, r1=r2(src), r2=r3(kind) → ROM copy call (declare-only) */

    uint32_t packed = (uint32_t)stage[1]                      /* .lst +0x24: r0 = b[r4+1] */
                    | ((uint32_t)stage[2] << 8)               /* .lst +0x22/+0x28: insert(r1, p:8, l:8) */
                    | ((uint32_t)stage[3] << 16);             /* .lst +0x26/+0x2c: insert(r2, p:16, l:8) */

    tk5_meas_pack_emit();                                     /* .lst +0x30 short call → VA 0x1E0C664 (declare-only); r0=packed live at call site, callee ABI unresolved in Gate A */
    return packed;                                            /* readable placeholder — r0=packed is the last visible r0 write before the short call (+0x2c) */
}

/* Device-side draft of FUN_01e0c712 (Gate A stock_size=54 AUTHORITATIVE) — ROM-fill half,
 * map 12→mode4 / 17→mode5, then call if *[0x38B0+412] nonzero. Helpers declare-only:
 * ROM `@0x20FA7D2` (`97 f3` tag family); short `@0x1E0C3BA` (`FUN_01e0c3ba` size 22).
 * INCLUDE_ASM keep. */
void tk5_meas_half_mode_dispatch(uint32_t arg)
{
    uint16_t half;
    uint32_t mode;

    tk5_meas_rom_half_fill(&half, arg, 2u);                   /* .lst +0x6..+0xa: r0=sp+2 r1=arg r2=2 → ROM */
    if (half == 12u)                                          /* .lst +0x12 */
        mode = 4u;                                            /* .lst +0x1e */
    else if (half == 17u)                                     /* .lst +0x16 */
        mode = 5u;                                            /* .lst +0x1a */
    else
        return;                                               /* .lst +0x16 fail → +0x32 */

    /* .lst +0x20..+0x2a: r1=0x38B0; if ([r1+412]==0) epilogue — absolute base+412, not *[0x38B0]+412 */
    if (*(volatile uint32_t *)(uintptr_t)(0x38B0u + 412u) == 0u)
        return;
    tk5_meas_mode_call_c3ba(mode, 0u, 0u);                    /* .lst +0x2c..+0x30 → VA 0x1E0C3BA */
}

/* Device-side NON_MATCHING draft of FUN_01e0684c (Gate A stock_size=12 @ 0x1E0684C AUTHORITATIVE) —
 * LE 3-byte store leaf; fully inline closed rts. .lst: b[r1+0]=r0; r2=r0>>8; b[r1+1]=r2; r0>>=16;
 * b[r1+2]=r0; rts. Soft arity adds live-in r0 as `v` (prior declare-only was dest-only). INCLUDE_ASM keep. */
void tk5_meas_call_0684c(uint32_t v, volatile uint8_t *dst)
{
    dst[0] = (uint8_t)v;                               /* .lst +0x0: b[r1+0]=r0 */
    dst[1] = (uint8_t)(v >> 8);                        /* .lst +0x2/+0x4: r2=r0>>8; b[r1+1]=r2 */
    dst[2] = (uint8_t)(v >> 16);                       /* .lst +0x6/+0x8: r0>>=16; b[r1+2]=r0 */
}                                                      /* .lst +0xa: rts */

/* Device-side NON_MATCHING draft of FUN_01e0c668 (Gate A stock_size=56 AUTHORITATIVE) — measure B10-flag
 * then conditional pack-call leaf, sibling of tk5_meas_opcode32_pack_call / tk5_meas_half_mode_dispatch.
 * .lst: r3=0xB10 literal; b[r3+40]=1 (→ b[0xB38]=1); r1=r3+41 (0xB39); `bf f3` call rel=-24112 → VA
 * 0x1E0684C (next-insn rule: call_site+4+rel, NOT naive base+rel — verified with printf $((…)));
 * if b[0x38B0+404]==0 (u) → epilogue; else pack [sp+4]=2 / r4=4 / r3+=40 (→0xB38) / r0=10 / r1=4 /
 * r2=32 / [sp]=r4; `80 f3` call rel=+0x1FCD0 → VA 0x1E2C36C (next-insn rule — verified). Epilogue:
 * sp+=8; {pc,r4}=[sp++]. Helper 0684c deepened; 2c36c remains declare-only. Matching-C not
 * realistic (out-of-Gate-A call, retval unobservable); NON_MATCHING + INCLUDE_ASM is success. Do NOT
 * flip units.json kind to c. */
void tk5_meas_b10_flag_then_pack(void)
{
    volatile uint8_t *flag_base = (volatile uint8_t *)(uintptr_t)0xb10u; /* .lst +0x0: r3 = 2832 (0xB10) — only literal base in body */

    flag_base[40] = 1u;                                /* .lst +0x6..+0x8: r1=1; b[r3+40]=r1 → b[0xB38]=1 */
    /* .lst does not set r0 before call — live-in unmodeled; soft passes 0u */
    tk5_meas_call_0684c(0u, flag_base + 41);           /* .lst +0xc/+0x10: r1=r3+41 (0xB39); bf f3 -> VA 0x1E0684C */

    if (*(volatile uint8_t *)(uintptr_t)(0x38B0u + 404u) == 0u) /* .lst +0x14..+0x1e: r0=b[0x38B0+404] (u); ==0 → epilogue */
        return;                                        /* .lst +0x34 epilogue: sp+=8; {pc,r4}=[sp++] */

    tk5_meas_call_2c36c(4u, 2u, 10u, 4u, 32u, (uint32_t)(uintptr_t)(flag_base + 40), 4u);
    /* .lst +0x20..+0x2e: [sp]=r4(=4)→sp_slot0; [sp+4]=2→sp_slot1; r0=10; r1=4; r2=32; r3+=40 (0xB38);
       r4=4 — stack slots modeled as args; callee ABI unresolved in Gate A */
}

/* Declare-only / local-extern helpers for tk5_meas_soft_timer_arm_min100 (FUN_01e0e5f0).
 * next-insn AUTHORITATIVE: +0xa → VA 0x1E0B20C; +0x1a 81 f3 → VA 0x1E3253C (exact entry, not mid-32544).
 * No #include settime/rcsp/fatfs — local extern aliases only. */
extern void tk5_settime_half_flag_quiesce(void); /* .lst +0xa → VA 0x1E0B20C */
extern uint32_t tk5_meas_call_3253c(uint32_t z, uint32_t lit, uint32_t period); /* .lst +0x1a → VA 0x1E3253C */

/* Device-side NON_MATCHING draft of FUN_01e0e5f0 (Gate A stock_size=58 @ 0x1E0E5F0 AUTHORITATIVE) —
 * soft-timer arm neighbor of e5ee: guard cb!=0 && period>=100; quiesce @0x32E8 cluster via 0b20c;
 * install via @0x1E3253C; store half @0x32E8 / @0x32EC and word cb @0x32F0.
 * No Gate-A push; epi pops r6-r4 — caller-owned frame (do not invent push). INCLUDE_ASM keep. */
void tk5_meas_soft_timer_arm_min100(uint32_t cb, uint32_t period_ms)
{
    uint32_t r;

    if (cb == 0u)                                       /* .lst +0x4: if (r4 == 0) goto epi */
        return;
    if (period_ms < 100u)                               /* .lst +0x6: if (r5 < 100) goto epi */
        return;

    tk5_settime_half_flag_quiesce();                    /* .lst +0xa bf f3 → VA 0x1E0B20C */

    r = tk5_meas_call_3253c(0u, 0x1E11DC2u, period_ms); /* .lst +0xe r1=lit; +0x14 r0=0; +0x18 r2=r5; +0x1a → VA 0x1E3253C */
    *(volatile uint16_t *)(uintptr_t)0x32E8u = (uint16_t)r; /* .lst +0x1e..+0x24 h[0x32E8]=r0 */
    if (r == 0u)                                        /* .lst +0x26 */
        return;

    *(volatile uint16_t *)(uintptr_t)0x32ECu = 0u;      /* .lst +0x16 r6=0; +0x28..+0x2e h[0x32EC]=r6 */
    *(volatile uint32_t *)(uintptr_t)0x32F0u = cb;      /* .lst +0x30..+0x36 [0x32F0]=r4 */
}

/* Declare-only / local-extern helpers for tk5_meas_bank_slot_clear (FUN_01e10530).
 * next-insn AUTHORITATIVE (prep, Frame 2026-12-15): +0x0 `bf f3` → VA 0x1E09E5C (gap VA — no units
 * row; between FUN_01e09e26 end and 09e80); +0xe `ff f3` tail goto → VA 0x1E099B8 (gap VA — before
 * FUN_01e099e0); +0x20 `81 f3` → VA 0x1E32B90 REUSE free-ish as local extern tk5_meas_free_ish
 * (FUN_01e32b90, units.json stock_size=280 AUTHORITATIVE; ≠ #include sleep_evt_helper_fw.h).
 * Callee ABIs unresolved in Gate A → no invented params beyond the live-in r4 store. */
extern void tk5_meas_call_09e5c(void);          /* .lst +0x0 `bf f3` → VA 0x1E09E5C; declare-only gap VA */
extern void tk5_meas_tail_099b8(void);          /* .lst +0xe `ff f3` tail goto → VA 0x1E099B8; declare-only gap VA */
extern uint32_t tk5_meas_free_ish(void *p);     /* REUSE FUN_01e32b90 free-ish (stock_size=280); local extern alias only */

/* Device-side NON_MATCHING draft of FUN_01e10530 (Gate A stock_size=58 AUTHORITATIVE @ 0x1E10530) —
 * measure bank slot clear / bring-up leaf, DUAL-PATH Gate A window. Path A (entry +0x0): call
 * 09e5c; r0=0x844; [r0+56]=r4 live-in store; pop {rets,r4}; TAIL goto 099b8 — no push before first
 * call (caller-owned frame; do not invent one). Path B (+0x12 glued alternate entry): prologue push
 * {[--sp]={rets,r4}}; r4=0x306C literal base; if [r4+528]!=0 → free_ish([r4+528]) + clear to 0;
 * word copy [r4+516+4]→[r4+516]; byte zero b[r4+516+16]/b[+18]; epilogue {pc,r4}=[sp++].
 * Helpers outside Gate A → declare-only stubs; retval unobservable in Gate A → readable draft only.
 * Matching-C not realistic (gap-VA calls, dual entry). INCLUDE_ASM keep; do NOT flip units.json kind
 * to c. No flash/OTA/AE00. */
uint32_t tk5_meas_bank_slot_clear(uint32_t arg_r4)
{
    /* Path A — primary entry @+0x0 */
    tk5_meas_call_09e5c();                                          /* .lst +0x0 `bf f3` → VA 0x1E09E5C (declare-only gap; no setup regs visible at entry) */
    *(volatile uint32_t *)(uintptr_t)(0x844u + 56u) = arg_r4;       /* .lst +0x4..+0xa: r0=2116(0x844); [r0+56]=r4 live-in store */
    tk5_meas_tail_099b8();                                          /* .lst +0xc pop {rets,r4}; +0xe `ff f3` tail goto → VA 0x1E099B8 (declare-only) */
    return 0u;                                                      /* retval unobservable in Gate A — epilogue after tail call is framework-owned */
}

/* Path B — glued alternate entry @+0x12 of the same 58-byte window (see prep, Frame 2026-12-15).
 * Separate draft fn so the dual-entry does not fabricate a shared C body. */
void tk5_meas_bank_slot_clear_alt(void)
{
    uintptr_t r4 = 0x306Cu;                                         /* .lst +0x14: r4=12396(0x306C) literal base — register-context ABI unresolved in Gate A */
    uint32_t slot = *(volatile uint32_t *)(r4 + 528u);              /* .lst +0x1a: r0=[r4+528] (ptr field; bare word store/load, no h[]/b[] prefix in .lst) */
    if (slot != 0u) {                                               /* .lst +0x1e: if (r0==0) goto +0x2a */
        tk5_meas_free_ish((void *)(uintptr_t)slot);                 /* .lst +0x20 `81 f3` → VA 0x1E32B90 REUSE free-ish; r0=ptr live at call site */
        *(volatile uint32_t *)(r4 + 528u) = 0u;                     /* .lst +0x24..+0x26: r0=0; [r4+528]=r0 clear */
    }
    {
        uintptr_t r0 = r4 + 516u;                                   /* .lst +0x2a: r0=r4+516 */
        uint32_t nxt = *(volatile uint32_t *)(r0 + 4u);             /* .lst +0x2e: r1=[r0+4] */
        *(volatile uint32_t *)r0 = nxt;                              /* .lst +0x30: [r0]=r1 — slot-head word copy ([r4+516+4]→[r4+516]) */
        *(volatile uint8_t *)(r0 + 16u) = 0u;                       /* .lst +0x32..+0x34: r1=0; b[r0+16]=r1 (b[] byte store) */
        *(volatile uint8_t *)(r0 + 18u) = 0u;                       /* .lst +0x36: b[r0+18]=r1 */
    }
    /* .lst +0x38 epilogue {pc,r4}=[sp++] — caller-owned frame, no invented push/pop in C body */
}

/* Device-side NON_MATCHING draft of FUN_01e01020 (Gate A stock_size=32 @ 0x1E01020 AUTHORITATIVE) —
 * halfword table scan leaf, fully inline closed rts. .lst: r2=0x38EA; r1=0; goto check;
 * body: r3=h[r2++=2](u); if (r3==r0) → ret; r1+=1; check: r3=r1.b0(s); ifs(r3<=0) → body;
 * else r1=255; ret: r0=r1.b0(s); rts. Table walk is one slot under signed-byte bound
 * (idx 0 only; Ghidra: for (c=0; c<1; c++)). Miss path loads 255 then sign-extends via b0(s).
 * INCLUDE_ASM keep; do NOT flip units.json kind to c. No flash/OTA/AE00. */
uint32_t tk5_meas_half_scan_01020(uint32_t needle)
{
    volatile uint16_t *p = (volatile uint16_t *)(uintptr_t)0x38EAu; /* .lst +0x0: r2 = 14570 (0x38EA) */
    int8_t idx;

    /* .lst +0x6 r1=0; +0x8 goto +0x14 check; +0xa..+0x16 body/check loop */
    for (idx = 0; idx <= 0; idx++) {                          /* .lst +0x14/+0x16: r3=r1.b0(s); ifs(r3<=0) */
        uint16_t hv = *p++;                                   /* .lst +0xa: r3 = h[r2 ++= 2] (u) */
        if (hv == (uint16_t)needle)                           /* .lst +0xe: if (r3 == r0) goto +0x1c */
            return (uint32_t)(int8_t)idx;                     /* .lst +0x1c: r0 = r1.b0 (s); +0x1e rts */
    }
    return 255u;                                              /* .lst +0x1a: r1=255; +0x1c r0=r1.b0(s) */
}

/* Declare-only / local-extern helpers for tk5_meas_mode_pack_014e4 (FUN_01e014e4).
 * next-insn AUTHORITATIVE (printf verified): +0x6 `f0 17` rel=-32 → VA 0x1E014CC
 * (call_site+2+rel); +0x10 `a5 15` rel=-1206 → VA 0x1E01040 (call_site+2+rel);
 * +0x1a `81 f3 1b 57` rel=+0x2AE54 → VA 0x1E2C356 (call_site+4+rel, NOT base+rel).
 * Callee ABIs unresolved in Gate A beyond observed live-ins. No #include fatfs/settime. */
extern uint32_t tk5_meas_call_2c356(uint32_t r0, uint32_t r1, uint32_t r2, uint32_t r3); /* .lst +0x1a → VA 0x1E2C356; declare-only */

/* Device-side NON_MATCHING draft of FUN_01e014cc (Gate A stock_size=24 @ 0x1E014CC AUTHORITATIVE).
 * REUSE scan @0x1E01020; on miss return 0; else return b[0x38B0+idx+3]. .lst r0 live-in = needle
 * (soft void declare was wrong — widen + fix caller). INCLUDE_ASM keep. */
uint32_t tk5_meas_call_014cc(uint32_t needle)
{
    uint32_t r0;

    r0 = tk5_meas_half_scan_01020(needle);                    /* .lst +0x2 `a8 15` → VA 0x1E01020 */
    if (r0 == 0xFFFFFFFFu)                                    /* .lst +0x4: if (r0 == -1) → +0x14 */
        return 0u;                                            /* .lst +0x14: r0 = 0; +0x16 pc */
    r0 = r0 + 0x38B0u;                                        /* .lst +0x8 r1=0x38B0; +0xe r0+=r1 */
    return *(volatile uint8_t *)(uintptr_t)(r0 + 3u);         /* .lst +0x10: r0 = b[r0+3] (u); +0x12 pc */
}

/* Device-side NON_MATCHING draft of FUN_01e01040 (Gate A stock_size=22 @ 0x1E01040 AUTHORITATIVE).
 * REUSE deepened tk5_meas_half_scan_01020 @0x1E01020 (bare call next-insn). On scan!=-1,
 * store mode byte at [0x38B0 + scan + 3]. INCLUDE_ASM keep. */
uint32_t tk5_meas_call_01040(uint32_t arg_r0, uint32_t mode_r1)
{
    uint32_t r4 = mode_r1;                                    /* .lst +0x2: r4 = r1 */
    uint32_t r0;

    r0 = tk5_meas_half_scan_01020(arg_r0);                    /* .lst +0x4 `ed 17` → VA 0x1E01020 */
    if (r0 == 0xFFFFFFFFu)                                    /* .lst +0x6: if (r0 == -1) → +0x14 */
        return r0;
    r0 = r0 + 0x38B0u;                                        /* .lst +0xa r1=0x38B0; +0x10 r0+=r1 */
    *(volatile uint8_t *)(uintptr_t)(r0 + 3u) = (uint8_t)r4;  /* .lst +0x12: b[r0+3]=r4 */
    return r0;                                                /* .lst +0x14 epi; r0 live-out = addr */
}

/* Device-side NON_MATCHING draft of FUN_01e014e4 (Gate A stock_size=32 @ 0x1E014E4 AUTHORITATIVE) —
 * mode-pack leaf. .lst: {[--sp]={rets,r4}}; r4=r0; if (r4==0) → epi; call 014cc; if (r0==4) → epi;
 * else r1=4 / r0=r4 / call 01040; r0=31 / r1=2 / r3=19 / r2=r4 / call 2c356; epi {pc,r4}=[sp++].
 * Helpers outside Gate A → declare-only local externs. Matching-C not realistic (out-of-Gate-A
 * calls, retval of last call unobservable beyond r0 live-out). INCLUDE_ASM keep; do NOT flip
 * units.json kind to c. No flash/OTA/AE00. */
uint32_t tk5_meas_mode_pack_014e4(uint32_t arg)
{
    uint32_t r4 = arg;                                        /* .lst +0x2: r4 = r0 */
    uint32_t r;

    if (r4 == 0u)                                             /* .lst +0x4: if (r4 == 0) goto +0x1e */
        return 0u;                                            /* .lst +0x1e epi; soft models r0 live-out 0 */

    r = tk5_meas_call_014cc(r4);                              /* .lst +0x6: r0 live-in=r4; `f0 17` → VA 0x1E014CC */
    if (r == 4u)                                              /* .lst +0x8: if (r0 == 4) goto +0x1e */
        return 4u;                                            /* .lst +0x1e epi; soft models r0 live-out 4 */

    (void)tk5_meas_call_01040(r4, 4u);                        /* .lst +0xc r1=4; +0xe r0=r4; +0x10 → VA 0x1E01040 */
    return tk5_meas_call_2c356(31u, 2u, r4, 19u);             /* .lst +0x12..+0x1a: r0=31 r1=2 r3=19 r2=r4; 81 f3 → VA 0x1E2C356 */
}

/* Device-side NON_MATCHING draft of FUN_01e068be (Gate A stock_size=30 @ 0x1E068BE AUTHORITATIVE) —
 * exact single-bit mask → bit index (0..10), else 0x800. Fully inline zero-call closed rts.
 * .lst: r1=0; r2=1; r3=0; goto check; body: if (r2==r0) → found; r1+=1; r3+=1; r2<<=1;
 * check: ifs (r3<=10) → body; else r1=0x800; found: r0=r1.l(u); rts.
 * Live-in r0=mask. INCLUDE_ASM keep; do NOT flip units.json kind to c. No flash/OTA/AE00. */
uint32_t tk5_meas_bit_scan_68be(uint32_t mask)
{
    uint32_t idx = 0u;                                        /* .lst +0x0: r1 = 0 */
    uint32_t bit = 1u;                                        /* .lst +0x2: r2 = 1 */
    uint32_t i = 0u;                                          /* .lst +0x4: r3 = 0 */

    /* .lst +0x6 goto +0x12 check first */
    while (i <= 10u) {                                        /* .lst +0x12: ifs (r3 <= 10) goto +0x8 */
        if (bit == mask)                                      /* .lst +0x8: if (r2 == r0) goto +0x1a */
            return idx;                                       /* .lst +0x1a: r0 = r1.l (u); +0x1c rts */
        idx += 1u;                                            /* .lst +0xc: r1 += 1 */
        i += 1u;                                              /* .lst +0xe: r3 += 1 */
        bit <<= 1;                                            /* .lst +0x10: r2 = r2 << 1 */
    }
    return 0x800u;                                            /* .lst +0x16: r1 = 2048; +0x1a r0=r1.l(u) */
}

/* Device-side NON_MATCHING draft of FUN_01e11dc8 (Gate A stock_size=16 @ 0x1E11DC8 AUTHORITATIVE) —
 * halfword nonzero probe @0x32E8 (soft-timer half cluster; sibling of e5f0 store / 0b20c quiesce).
 * Fully inline zero-call closed rts. .lst: r0=0x32E8; r1=h[r0+0](u); r0=1; if (r1!=0) goto rts;
 * else r0=0; rts. INCLUDE_ASM keep; do NOT flip units.json kind to c. No flash/OTA/AE00. */
uint32_t tk5_meas_half_probe_11dc8(void)
{
    return *(volatile uint16_t *)(uintptr_t)0x32E8u != 0u ? 1u : 0u; /* .lst +0x0..+0xe */
}
