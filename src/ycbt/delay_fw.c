/* NON_MATCHING — delay helpers from FUN_01e095d6.
 *
 * Cite-only deepening (2026-12-14):
 * - delay ≠ ADV go-dark; soft-poweroff = POWER_LOW-only (delay_fw.h / power_events).
 * - Flash vehicle = packer-valid CDN UFW (BOOT-PATH.md), not smoke ELF.
 */
#include "delay_fw.h"

uint32_t tk5_delay_deadline(uint32_t ticks, uint32_t param)
{
    return (ticks / TK5_DELAY_TICKS_PER_SEC) * param;
}

uint32_t tk5_delay_coarse_units(uint32_t param)
{
    return ((param / 1000u) + 9u) / 10u;
}

int tk5_delay_use_os(uint32_t param)
{
    return param > TK5_DELAY_FINE_MAX;
}

/* Device-side draft of FUN_01e095d6 (80B). Fine: HW timer @0x1E0400;
 * coarse: (ms/1000+9)/10 then OS delay (declare-only). INCLUDE_ASM keep. */
extern void tk5_os_delay_units(uint32_t units); /* .lst coarse tail */

void tk5_delay_ms(uint32_t ms)
{
    volatile uint32_t *hw = (volatile uint32_t *)(uintptr_t)0x1e0400u;

    if (ms <= TK5_DELAY_FINE_MAX) {
        /* .lst fine path — spin on status word; exact IRQ wiring INCLUDE_ASM */
        hw[0] = 16384u;
        hw[1] = 0;
        hw[2] = tk5_delay_deadline(*(volatile uint32_t *)(uintptr_t)0x5610u, ms);
        hw[0] = 1u;
        while ((int16_t)(hw[0] & 0xffffu) >= 0)
            ;
        hw[0] = 16384u;
        return;
    }
    tk5_os_delay_units(tk5_delay_coarse_units(ms));
}

/* Declare-only: .lst call rel −126 after arming state. */
void tk5_delay_block_post(void);

/* Device-side draft of FUN_01e00950 (Gate A 44) — arm delay block if period changed.
 * WAVE66: arm delay @0x3a94 / state 0x4000 @1e0500.
 * .lst: if [0x38B0+484]==period early-out; else [0x1E0500]=0x4000; store period;
 *       b[+12]=1; [+16]=0; call post. INCLUDE_ASM keep. */
void tk5_delay_block_arm(uint32_t period)
{
    volatile uint32_t *st = (volatile uint32_t *)(uintptr_t)0x38B0u;
    volatile uint32_t *slot = (volatile uint32_t *)(uintptr_t)(0x38B0u + 484u);
    volatile uint32_t *hw = (volatile uint32_t *)(uintptr_t)0x1E0500u;
    volatile uint8_t *flag;

    if (*slot == period)                                   /* .lst if (r2 == r0) */
        return;
    *hw = 16384u;                                          /* .lst [0x1E0500]=0x4000 */
    *slot = period;                                        /* .lst [r1+0]=r0 */
    flag = (volatile uint8_t *)(uintptr_t)((uintptr_t)slot + 12u);
    *flag = 1u;                                            /* .lst b[r1+12]=1 */
    *(volatile uint32_t *)(uintptr_t)((uintptr_t)slot + 16u) = 0u; /* .lst [r1+16]=0 */
    (void)st;
    tk5_delay_block_post();                                /* .lst call declare-only */
}

/* Declare-only: .lst +0x20 `81 f3` tag → VA 0x1E32560; +0x2a → VA 0x1E325BE. */
uint32_t tk5_delay_half_arm_start(uint32_t zero, uint32_t cb_va, uint32_t period);
void     tk5_delay_half_arm_stop(void);

/* Device-side draft of FUN_01e06722 (Gate A stock_size=52 AUTHORITATIVE) — arm/disarm
 * halfword slot @0x253A. mode==1 starts when half==0 (cb VA 0x1E06858, period 2000);
 * mode==2 stops when half!=0 then clears. INCLUDE_ASM keep. */
void tk5_delay_half_arm_mode(uint32_t mode)
{
    volatile uint16_t *half = (volatile uint16_t *)(uintptr_t)0x253Au; /* .lst +0x2 r4=0x253A */

    if (mode == 2u) {                                    /* .lst +0x8 */
        if (*half == 0u)                                 /* .lst +0x26..+0x28 */
            return;
        tk5_delay_half_arm_stop();                       /* .lst +0x2a → VA 0x1E325BE */
        *half = 0u;                                      /* .lst +0x2e/+0x30 */
        return;
    }

    if (mode != 1u)                                      /* .lst +0xc */
        return;

    if (*half != 0u)                                     /* .lst +0x10..+0x12 */
        return;

    *half = (uint16_t)tk5_delay_half_arm_start(
        0u,                                              /* .lst +0x1a r0=0 */
        0x1E06858u,                                      /* .lst +0x14 r1 lit */
        2000u);                                          /* .lst +0x1c r2=2000; +0x20 → VA 0x1E32560 */
}

/* Device-side draft of FUN_01e06756 (Gate A stock_size=52 AUTHORITATIVE) — sibling of
 * tk5_delay_half_arm_mode @0x253A; this leaf arms halfword @0x2538. mode==1 starts when
 * half==0 (cb VA 0x1E06806, period 1000); mode==2 stops when half!=0 then clears.
 * Reuses declare-only start/stop @0x1E32560/@0x1E325BE. INCLUDE_ASM keep. */
void tk5_delay_half_arm_mode_2538(uint32_t mode)
{
    volatile uint16_t *half = (volatile uint16_t *)(uintptr_t)0x2538u; /* .lst +0x2 r4=0x2538 */

    if (mode == 2u) {                                    /* .lst +0x8 */
        if (*half == 0u)                                 /* .lst +0x26..+0x28 */
            return;
        tk5_delay_half_arm_stop();                       /* .lst +0x2a → VA 0x1E325BE */
        *half = 0u;                                      /* .lst +0x2e/+0x30 */
        return;
    }

    if (mode != 1u)                                      /* .lst +0xc */
        return;

    if (*half != 0u)                                     /* .lst +0x10..+0x12 */
        return;

    *half = (uint16_t)tk5_delay_half_arm_start(
        0u,                                              /* .lst +0x1a r0=0 */
        0x1E06806u,                                      /* .lst +0x14 r1 lit */
        1000u);                                          /* .lst +0x1c r2=1000; +0x20 → VA 0x1E32560 */
}

/* Device-side draft of FUN_01e06ad2 (Gate A stock_size=56 AUTHORITATIVE) — zero 16-byte
 * frame, probe `@0x1E359B6`; on hit pack [obj+12]+lit `0x0A1B2C00` via `@0x1E35B92`; always
 * pack (a,b) via `@0x1E35B9C`. Helpers declare-only (no units rows). INCLUDE_ASM keep. */
void tk5_delay_probe_dual_pack(uint32_t a, uint32_t b)
{
    uint32_t frame[4];
    void *obj;

    frame[3] = 0u;                                       /* .lst +0x8/+0xa: r0=0; [sp+12]=0 */
    frame[2] = 0u;                                       /* .lst +0xc: [sp+8]=0 */
    frame[1] = 0u;                                       /* .lst +0xe: [sp+4]=0 */
    frame[0] = 0u;                                       /* .lst +0x10: [sp]=0 */
    obj = tk5_delay_call_359b6(0u);                      /* .lst +0x12: call → VA 0x1E359B6 */
    if (obj != 0) {                                      /* .lst +0x16: if (r0==0) → +0x2A */
        frame[0] = *(uint32_t *)((uint8_t *)obj + 12);   /* .lst +0x18/+0x1a: r0=[r0+12]; [sp]=r0 */
        frame[1] = 0x0A1B2C00u;                          /* .lst +0x1c/+0x22: r0=0x0A1B2C00; [sp+4]=r0 */
        tk5_delay_call_35b92(frame);                     /* .lst +0x24/+0x26: r0=sp → VA 0x1E35B92 */
    }
    frame[0] = a;                                        /* .lst +0x2a: [sp]=r5 */
    frame[1] = b;                                        /* .lst +0x2c: [sp+4]=r4 */
    tk5_delay_call_35b9c(frame);                         /* .lst +0x2e/+0x30: r0=sp → VA 0x1E35B9C */
}

/* Device-side NON_MATCHING draft of FUN_01e03782 (Gate A stock_size=24 @ 0x1E03782 AUTHORITATIVE) —
 * mode half probe: return 1 iff h[0x38B0+152]==0x5A02 else 0. Fully inline rts. INCLUDE_ASM keep. */
uint32_t tk5_delay_mode_probe_5a02(void)
{
    volatile uint16_t *half =
        (volatile uint16_t *)(uintptr_t)(0x38B0u + 152u); /* .lst +0x0/+0x6: r0=0x38B0; r1=h[+152] */

    if (*half == 0x5A02u)                                 /* .lst +0xa r2=0x5A02; +0x10 if equal */
        return 1u;                                        /* .lst +0xe r0=1; +0x16 rts */
    return 0u;                                            /* .lst +0x14 r0=0; +0x16 rts */
}

/* Device-side draft of FUN_01e059fe (Gate A stock_size=38 AUTHORITATIVE) — set b[+376]=1;
 * if [+380]==0 early out; else teardown-ish call @0x1E00E0A then free-ish @0x1E059B0([+380]);
 * clear [+380]. Helpers declare-only local (power owns 00e0a body). INCLUDE_ASM keep. */
void tk5_delay_flag376_clear_059fe(void)
{
    volatile uint8_t *flag =
        (volatile uint8_t *)(uintptr_t)(0x38B0u + 376u);  /* .lst +0x2 r4=0x38B0; +0xa b[+376] */
    volatile uint32_t *slot =
        (volatile uint32_t *)(uintptr_t)(0x38B0u + 380u); /* .lst +0xe [+380] */
    void *obj;

    *flag = 1u;                                           /* .lst +0x8 r0=1; +0xa b[r4+376]=r0 */
    obj = (void *)(uintptr_t)*slot;                       /* .lst +0xe r0=[r4+380] */
    if (obj == 0)                                         /* .lst +0x12 if (r0==0) → +0x24 */
        return;
    (void)tk5_delay_call_00e0a(obj);                      /* .lst +0x14 bf f3 → VA 0x1E00E0A */
    obj = (void *)(uintptr_t)*slot;                       /* .lst +0x18 reload [+380] */
    (void)tk5_delay_call_059b0(obj);                      /* .lst +0x1c bare → VA 0x1E059B0 */
    *slot = 0u;                                           /* .lst +0x1e r0=0; +0x20 [+380]=0 */
}

/* Declare-only helpers for FUN_01e059b0 — next-insn AUTHORITATIVE (listing hex tags).
 * +0x14 `81 f3` tag 0x2C8AC → 0x1E32274 (mid +0x18 of FUN_01e3225c; ≠ entry 0x1E3225C).
 * +0x22/+0x3e `98 f3` tag 0x301540 → ROM 0x2101540 (same VA both sites).
 * +0x28 `81 f3` tag 0x2D1E0 → 0x1E32BBC (mid FUN_01e32b90; ≠ entry 0x1E32B90).
 * +0x34 `81 f3` tag 0x2CA90 → 0x1E32478 (mid FUN_01e32442; ≠ naive 0x1E32440).
 * +0x44 `81 f3` tag 0x2D1E0 → 0x1E32BD8 (≠ +0x28; mid FUN_01e32b90). */
uint32_t tk5_delay_call_32274(uint32_t lo16); /* .lst +0x14 → VA 0x1E32274 */
void *tk5_delay_rom_01540(void *dst, uint32_t fill, uint32_t n); /* .lst +0x22/+0x3e ROM */
uint32_t tk5_delay_call_32bbc(void *obj); /* .lst +0x28 → VA 0x1E32BBC */
uint32_t tk5_delay_call_32478(uint32_t lo16); /* .lst +0x34 → VA 0x1E32478 */
uint32_t tk5_delay_call_32bd8(void *obj); /* .lst +0x44 → VA 0x1E32BD8 ≠32bbc */

/* Device-side draft of FUN_01e059b0 (Gate A stock_size=78 AUTHORITATIVE) — deepen of
 * declare-only cited by tk5_delay_flag376_clear_059fe. Obj null → 0; else if b[+17]==0 or
 * [+8]==0 → rom_clear(obj,0,20) + call@0x1E32BBC → 0; else if b[+16]==0 → call@0x1E32478
 * then rom_clear + call@0x1E32BD8 → 1; else call@0x1E32274 then same → 1. INCLUDE_ASM keep. */
uint32_t tk5_delay_call_059b0(void *obj)
{
    uint32_t word;
    uint32_t lo16;
    uint32_t ret;

    if (obj == 0)                                         /* .lst +0x4 if (r4==0) → +0x2e */
        return 0u;                                        /* .lst +0x2e r5=0; +0x4a r0=r5 */

    if (*(volatile uint8_t *)((uint8_t *)obj + 17) == 0u) /* .lst +0x6 b[r4+17]; +0x8 → +0x1a */
        goto clear_path;

    word = *(volatile uint32_t *)((uint8_t *)obj + 8);    /* .lst +0xa [r4+8] */
    if (word == 0u)                                       /* .lst +0xc → +0x1a */
        goto clear_path;

    if (*(volatile uint8_t *)((uint8_t *)obj + 16) == 0u) { /* .lst +0xe b[r4+16]; +0x10 → +0x32 */
        lo16 = (uint32_t)(uint16_t)word;                  /* .lst +0x32 r0 = r0.l */
        (void)tk5_delay_call_32478(lo16);                 /* .lst +0x34 → VA 0x1E32478 */
        goto ok_tail;
    }

    lo16 = (uint32_t)(uint16_t)word;                      /* .lst +0x12 r0 = r0.l */
    (void)tk5_delay_call_32274(lo16);                     /* .lst +0x14 → VA 0x1E32274 */
    /* .lst +0x18 goto +0x38 */
ok_tail:
    (void)tk5_delay_rom_01540(obj, 0u, 20u);              /* .lst +0x38..+0x3e ROM @0x2101540 */
    (void)tk5_delay_call_32bd8(obj);                      /* .lst +0x44 → VA 0x1E32BD8 */
    return 1u;                                            /* .lst +0x48 r5=1; +0x4a */

clear_path:
    ret = 0u;                                             /* .lst +0x1e r5=0 */
    (void)tk5_delay_rom_01540(obj, 0u, 20u);              /* .lst +0x1a..+0x22 ROM @0x2101540 */
    (void)tk5_delay_call_32bbc(obj);                      /* .lst +0x28 → VA 0x1E32BBC */
    return ret;                                           /* .lst +0x4a */
}

/* Device-side NON_MATCHING draft of FUN_01e0b0fa (Gate A stock_size=26 AUTHORITATIVE) —
 * MMIO spin @0x1E3100: while signed b0 of [base] >= 0, loop; then load [base+4], OR bit6
 * into [base], return low-half of prior [base+4]. Fully inline zero-call; rts @+0x18.
 * INCLUDE_ASM keep. */
uint32_t tk5_delay_mmio_spin_b0fa(void)
{
    volatile uint32_t *base = (volatile uint32_t *)(uintptr_t)0x1E3100u; /* .lst +0x0: r0=0x1E3100 */
    int32_t sb;
    uint32_t saved;

    for (;;) {
        sb = (int32_t)(int8_t)(uint8_t)base[0];          /* .lst +0x6/+0x8: r1=[r0]; r1=r1.b0 (s) */
        if (!(sb > -1))                                   /* .lst +0xa: ifs (r1 > -1) goto +0x6 */
            break;
    }
    saved = base[1];                                      /* .lst +0xe: r1=[r0+4] */
    base[0] |= 64u;                                       /* .lst +0x12: [r0+0] |= 64 */
    return (uint32_t)(uint16_t)saved;                     /* .lst +0x16: r0=r1.l; +0x18 rts */
}

/* Device-side NON_MATCHING draft of FUN_01e31ba0 (Gate A stock_size=16 AUTHORITATIVE) —
 * store app VA 0x1E0109C into word slot [0x248C+52]. Fully inline zero-call; rts @+0xe.
 * Soft-only; INCLUDE_ASM keep; units.json kind not flipped. */
void tk5_delay_slot_cb_31ba0(void)
{
    /* .lst +0x0: r0=0x248C; +0x6: r1=0x1E0109C; +0xc: [r0+52]=r1; +0xe rts */
    *(volatile uint32_t *)(uintptr_t)(0x248Cu + 52u) = 0x1E0109Cu;
}

/* Device-side NON_MATCHING draft of FUN_01e31b46 (Gate A stock_size=16 AUTHORITATIVE) —
 * store app VA 0x1E38268 into word slot [0x248C+16]. Fully inline zero-call; rts @+0xe.
 * Sibling of tk5_delay_slot_cb_31ba0 (same base, different slot/cb). INCLUDE_ASM keep. */
void tk5_delay_slot_cb_31b46(void)
{
    /* .lst +0x0: r0=0x248C; +0x6: r1=0x1E38268; +0xc: [r0+16]=r1; +0xe rts */
    *(volatile uint32_t *)(uintptr_t)(0x248Cu + 16u) = 0x1E38268u;
}

/* Device-side NON_MATCHING draft of FUN_01e42710 (Gate A stock_size=16 AUTHORITATIVE) —
 * store app VA 0x1E440FE into word slot [0x16E0+0]. Fully inline zero-call; rts @+0xe.
 * Soft-only; INCLUDE_ASM keep; units.json kind not flipped. */
void tk5_delay_slot_store_42710(void)
{
    /* .lst +0x0: r0=0x16E0; +0x6: r1=0x1E440FE; +0xc: [r0+0]=r1; +0xe rts */
    *(volatile uint32_t *)(uintptr_t)0x16E0u = 0x1E440FEu;
}

/* Device-side NON_MATCHING draft of FUN_01e2cd1e (Gate A stock_size=16 AUTHORITATIVE) —
 * store app VA 0x1E0109C into word slot [0x21FC+0]. Fully inline zero-call; rts @+0xe.
 * Same cb VA as tk5_delay_slot_cb_31ba0, different absolute slot. INCLUDE_ASM keep. */
void tk5_delay_slot_store_cd1e(void)
{
    /* .lst +0x0: r0=0x21FC; +0x6: r1=0x1E0109C; +0xc: [r0+0]=r1; +0xe rts */
    *(volatile uint32_t *)(uintptr_t)0x21FCu = 0x1E0109Cu;
}

/* Device-side NON_MATCHING draft of FUN_01e427f0 (Gate A stock_size=88 AUTHORITATIVE) —
 * in-place 16-byte obj permute (zero-call). Saves b[0,1,2,3,4,5,7,8,10,11,12,13,14,15],
 * writes permute; b[6]/b[9] untouched. r0=obj live through {pc} epilogue. INCLUDE_ASM keep. */
void *tk5_delay_obj_nibble_shuffle_27f0(void *obj)
{
    uint8_t *b = (uint8_t *)obj;
    uint8_t t0, t1, t2, t3, t4, t5, t7, t8, t10, t11, t12, t13, t14, t15;

    /* .lst +0x2..+0x2a: load temps from b[r0+off] */
    t3 = b[3];
    t4 = b[4];
    t7 = b[7];
    t0 = b[0];
    t13 = b[13];
    t14 = b[14];
    t10 = b[10];
    t5 = b[5];
    t1 = b[1];
    t2 = b[2];
    t8 = b[8];
    t11 = b[11];
    t12 = b[12];
    t15 = b[15];

    /* .lst +0x2c..+0x52: store permute; offs 6/9 never touched */
    b[0] = t8;
    b[1] = t11;
    b[2] = t12;
    b[3] = t15;
    b[4] = t2;
    b[5] = t1;
    b[7] = t5;
    b[8] = t10;
    b[10] = t14;
    b[11] = t13;
    b[12] = t0;
    b[13] = t7;
    b[14] = t4;
    b[15] = t3;

    return obj; /* .lst +0x56: {pc,r14-r4}=[sp++]; r0 still obj */
}
