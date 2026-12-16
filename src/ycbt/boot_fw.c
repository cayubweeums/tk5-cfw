/* NON_MATCHING — task VA names + MATCHING sizes + factory evt filter.
 * Cite-only deepening (2026-12-14): boot entry 0x1E00120 is reached via stock
 * uboot.boot → app.bin, NOT an ELF _start link (BOOT-PATH.md; boot_fw.h
 * Cite-only — "_start" @0x1e374a2 string lead is fatfs_padding_auto_start).
 * Flash vehicle = packer-valid CDN UFW, not smoke ELF.
 */
#include "boot_fw.h"
#include <stddef.h>

const char *tk5_task_name_by_va(uint32_t va)
{
    if (va == TK5_TASK_MISC_VA)
        return "misc_task";
    if (va == TK5_TASK_BPHR_VA)
        return "bphr_task";
    if (va == TK5_TASK_GS_VA)
        return "gs_task";
    return 0;
}

uint32_t tk5_task_matching_size(uint32_t va)
{
    if (va == TK5_TASK_MISC_VA)
        return TK5_TASK_MISC_SIZE;
    if (va == TK5_TASK_BPHR_VA)
        return TK5_TASK_BPHR_SIZE;
    if (va == TK5_TASK_GS_VA)
        return TK5_TASK_GS_SIZE;
    if (va == TK5_BOOT_BRINGUP_VA)
        return 20u;
    if (va == TK5_BOOT_TASK_CREATE)
        return 18u;
    if (va == TK5_BOOT_MISC_CREATE)
        return 14u;
    if (va == TK5_BOOT_CONT_A)
        return 120u;
    if (va == TK5_BOOT_CONT_B)
        return 222u;
    if (va == TK5_BOOT_CONT_C)
        return 310u;
    if (va == TK5_APP_CORE_POST_A)
        return 24u;
    return 0;
}

int tk5_misc_evt_is_factory(uint32_t evt)
{
    return evt == TK5_MISC_EVT_PARSE_HIST || evt == TK5_MISC_EVT_PADDING;
}

/* Declare-only helpers outside Gate A (BPHR evt 0x8 / FUN_01e0d824). */
uint32_t tk5_bphr_evt8_pre(void);                                      /* .lst call @+0 */
uint32_t tk5_bphr_evt8_open(uint32_t a0, uint32_t a1, uint32_t a2,
                            uint32_t a3, uint32_t saved_r14);           /* .lst @+0x10 */
void     tk5_bphr_evt8_post(void);                                     /* .lst @+0x22 */
void     tk5_bphr_evt8_continue(void);                                 /* .lst goto outside Gate A */

/* Device-side draft of FUN_01e0d824 (Gate A 40) — BPHR evt 0x8 setup.
 * .lst: pre → open(0,1,0,0,r14); if open==0 and [*r13+8] call with r11; post; continue.
 * INCLUDE_ASM keep. */
void tk5_bphr_evt8_setup(void *r11_arg, volatile uint32_t *r13_slot,
                         uint32_t saved_r14)
{
    uint32_t st;
    uint32_t *obj;
    uint32_t (*cb)(void *);

    (void)tk5_bphr_evt8_pre();                                         /* .lst 0x0 */
    st = tk5_bphr_evt8_open(0u, 1u, 0u, 0u, saved_r14);                /* .lst 0x4–0x10 */
    if (st == 0u) {                                                    /* .lst if (r0 != 0) skip */
        obj = (uint32_t *)(uintptr_t)r13_slot[0];                      /* .lst [r13+0] */
        cb = (uint32_t (*)(void *))(uintptr_t)obj[2];                  /* .lst [r0+8] */
        if (cb != 0)
            (void)cb(r11_arg);                                         /* .lst r0=r11; call r1 */
    }
    tk5_bphr_evt8_post();                                              /* .lst 0x22 */
    tk5_bphr_evt8_continue();                                          /* declare-only tail */
}

/* Declare-only helpers outside Gate A (BPHR evt 0x16 / FUN_01e0d96c). */
uint32_t tk5_bphr_evt16_open(uint32_t a0, uint32_t a1, uint32_t a2,
                            uint32_t a3, uint32_t saved_r14);            /* .lst @+0x1e → FUN_01e0cc48 */
void     tk5_bphr_evt16_continue(void);                                  /* .lst goto outside Gate A */

/* Device-side NON_MATCHING draft of FUN_01e0d4de (Gate A stock_size=72 AUTHORITATIVE) —
 * BPHR evt16 prep: zero many fields under base 0x4400+280, then ROM memset(base+68,0,20)
 * and tail-goto ROM memset(base+98,0,12). Both ROM sites → REUSE tk5_boot_rom_memset
 * @0x2106EF0 (next+listing_dec). INCLUDE_ASM keep. */
void tk5_bphr_evt16_prep(void)
{
    volatile uint8_t *base = (volatile uint8_t *)(uintptr_t)0x4400u; /* .lst +0x2: r0=17408 */
    volatile uint8_t *r4 = base + 280u;                              /* .lst +0xa: r4=r0+280 */

    r4[0] = 0u;                                                      /* .lst +0xe */
    r4[15] = 0u;                                                     /* .lst +0x10 */
    r4[16] = 0u;                                                     /* .lst +0x12 */
    r4[19] = 0u;                                                     /* .lst +0x14 */
    r4[23] = 0u;                                                     /* .lst +0x16 */
    r4[28] = 0u;                                                     /* .lst +0x18 */
    r4[27] = 0u;                                                     /* .lst +0x1a */
    *(volatile uint32_t *)(r4 + 44u) = 0u;                           /* .lst +0x1c: [r4+44]=0 */
    base[344] = 0u;                                                  /* .lst +0x1e */
    base[341] = 0u;                                                  /* .lst +0x22 */
    *(volatile uint32_t *)(r4 + 36u) = 0u;                           /* .lst +0x26 */
    r4[14] = 0u;                                                     /* .lst +0x28 */
    *(volatile uint32_t *)(r4 + 88u) = 0u;                           /* .lst +0x2a */
    *(volatile uint16_t *)(r4 + 56u) = 0u;                           /* .lst +0x2c: h[r4+56] */
    *(volatile uint32_t *)(r4 + 52u) = 0u;                           /* .lst +0x2e */
    (void)tk5_boot_rom_memset((void *)(uintptr_t)(r4 + 68u), 0, 20u); /* .lst +0x30..+0x36 → 0x2106EF0 */
    (void)tk5_boot_rom_memset((void *)(uintptr_t)(r4 + 98u), 0, 12u); /* .lst +0x3a..+0x44 tail-goto → 0x2106EF0 */
}

/* Local declare-only aliases for FUN_01e0d462 helpers (homes owned elsewhere):
 * +0x26/+0x36/+0x4e bf f3 → VA 0x1E098F4 (algo release helper; printf next-15256/-15272/-15296);
 * +0x76 bf f3 → VA 0x1E04D88 (led clear bytes; printf next-34644). ROM 97 f3 → REUSE
 * tk5_boot_rom_memset @0x2106EF0 (next+listing_dec both sites). */
extern void tk5_bphr_guard_release_098f4(void *ptr); /* .lst → VA 0x1E098F4 declare-only */
extern void tk5_bphr_guard_led_clear_04d88(void);    /* .lst → VA 0x1E04D88 declare-only */

/* Device-side NON_MATCHING draft of FUN_01e0d462 (Gate A stock_size=124 AUTHORITATIVE) —
 * BPHR evt16 guard_a: if b[0x4400+335]==0 → return; else arm b[+341]=1, walk three
 * signed slots at [0xB10+28/+32/+36]: non-neg → release@0x1E098F4 + store −1; middle
 * path also memset(0x3EF4,0,44); then memset(0x3EF4+44,0,44) unless third slot was
 * already neg; clear bytes/words; call led-clear@0x1E04D88. INCLUDE_ASM keep. */
uint32_t tk5_bphr_evt16_guard_a(void)
{
    volatile uint8_t *r5 = (volatile uint8_t *)(uintptr_t)0x4400u; /* .lst +0x2: r5=17408 */
    uint32_t gate = r5[335];                                      /* .lst +0x8: b[r5+335] */

    if (gate == 0u)                                               /* .lst +0xc → epi */
        return 0u;

    {
        volatile uint32_t *r6 = (volatile uint32_t *)(uintptr_t)0xB10u; /* .lst +0xe: r6=2832 */
        uint32_t s28 = r6[7];                                     /* .lst +0x14: [r6+28] */
        volatile uint8_t *dst = (volatile uint8_t *)(uintptr_t)0x3EF4u; /* .lst +0x1c: r4=16116 */
        uint32_t skip_second_memset = 0u;

        r5[341] = 1u;                                             /* .lst +0x16/+0x18: b[r5+341]=1 */

        if ((int32_t)s28 >= 0) {                                  /* .lst +0x22: ifs <0 → +0x30 */
            tk5_bphr_guard_release_098f4((void *)(uintptr_t)s28); /* .lst +0x26 → 0x1E098F4 */
            r6[7] = 0xFFFFFFFFu;                                  /* .lst +0x2a: [r6+28]=−1 */
            /* .lst +0x2e goto +0x56 — skip slot32/36 handling */
        } else {
            uint32_t s32 = r6[8];                                  /* .lst +0x30: [r6+32] */
            if ((int32_t)s32 >= 0) {                              /* .lst +0x32 → +0x48 if <0 */
                tk5_bphr_guard_release_098f4((void *)(uintptr_t)s32); /* .lst +0x36 */
                r6[8] = 0xFFFFFFFFu;                              /* .lst +0x3a */
                (void)tk5_boot_rom_memset((void *)(uintptr_t)dst, 0, 44u); /* .lst +0x3e..+0x44 → 0x2106EF0 */
            }
            {
                uint32_t s36 = r6[9];                              /* .lst +0x48: [r6+36] */
                if ((int32_t)s36 >= 0) {                          /* .lst +0x4a → +0x62 if <0 */
                    tk5_bphr_guard_release_098f4((void *)(uintptr_t)s36); /* .lst +0x4e */
                    r6[9] = 0xFFFFFFFFu;                          /* .lst +0x52 */
                } else {
                    skip_second_memset = 1u;                      /* .lst +0x4a goto +0x62 */
                }
            }
        }

        if (!skip_second_memset)                                  /* .lst +0x56 path */
            (void)tk5_boot_rom_memset((void *)(uintptr_t)(dst + 44u), 0, 44u); /* .lst +0x56..+0x5e → 0x2106EF0 */

        {
            volatile uint8_t *p = r5 + 332u;                       /* .lst +0x64: r1=r5+332 */
            p[5] = 0u;                                            /* .lst +0x68 */
            p[4] = 0u;                                            /* .lst +0x6a */
            p[3] = 0u;                                            /* .lst +0x6c */
            *(volatile uint32_t *)(r5 + 316u) = 0u;               /* .lst +0x6e */
            *(volatile uint32_t *)(r5 + 276u) = 0u;               /* .lst +0x72 */
        }
        tk5_bphr_guard_led_clear_04d88();                         /* .lst +0x76 → 0x1E04D88 */
    }
    return 0u;                                                    /* .lst +0x7a epi; r0 soft 0 */
}

/* Device-side draft of FUN_01e0d96c (Gate A 44) — BPHR evt 0x16 setup.
 * .lst: if b[r4+335]!=0 and [r4+276]!=6 → guard_a; prep; open(6,1,72,1,r14);
 * if open!=0 → guard_a again and [r4+368]=r8; continue tail outside Gate A.
 * Open kind arg r0=6 matches BPHR-FINDINGS evt 0x16 → cc48(kind 6).
 * guard_a deepened (FUN_01e0d462); prep/open/continue stay declare-only. Matching-C often
 * impossible — NON_MATCHING + INCLUDE_ASM is success. */
void tk5_bphr_evt16_setup(volatile uint8_t *r4_state, uint32_t saved_r14)
{
    uint32_t st;

    if (r4_state[335] != 0u) {                                   /* .lst 0x0–0x4: b[r4+335]==0 → skip */
        if (*(volatile uint32_t *)(r4_state + 276) == 6u) {      /* .lst 0x6–0xa: [r4+276]==6 */
            tk5_bphr_evt16_continue();                           /* goto outside Gate A */
            return;
        }
        (void)tk5_bphr_evt16_guard_a();                           /* .lst 0xe → FUN_01e0d462 */
    }
    (void)tk5_bphr_evt16_prep();                                   /* .lst 0x10 → FUN_01e0d4de */
    st = tk5_bphr_evt16_open(6u, 1u, 72u, 1u, saved_r14);          /* .lst 0x12–0x1e → FUN_01e0cc48 */
    if (st != 0u) {                                                /* .lst 0x22: open==0 → continue tail */
        (void)tk5_bphr_evt16_guard_a();                            /* .lst 0x24 → FUN_01e0d462; callee sets r8 */
        *(volatile uint32_t *)(r4_state + 368u) = 0u;              /* .lst 0x26: [r4+368]=r8 (draft placeholder) */
    }
    tk5_bphr_evt16_continue();                                     /* .lst 0x2a → outside Gate A */
}

/* Declare-only helpers outside Gate A (BPHR evt kind 3 / FUN_01e0d8d4). */
void     tk5_bphr_evt3_pre_a(void);   /* .lst +0x6 → VA 0x1E0D45A */
void     tk5_bphr_evt3_pre_b(void);   /* .lst +0x8 → VA 0x1E0D4D4 */
uint32_t tk5_bphr_evt3_probe(void);   /* .lst +0xa → VA 0x1E080F8 */
void     tk5_bphr_evt3_continue(uint32_t a0, uint32_t a1, uint32_t mode,
                                uint32_t a3, uint32_t saved_r14); /* .lst +0x1e goto */

/* Device-side draft of FUN_01e0d8d4 (Gate A 32) — BPHR open kind 3.
 * .lst: if b[r4+335] pre_a; pre_b; st=probe; mode=(st!=0)?96:32; continue(3,1,mode,0,r14).
 * Gate A stock_size=32 AUTHORITATIVE; helpers declare-only. INCLUDE_ASM keep. */
void tk5_bphr_evt3_setup(volatile uint8_t *r4_state, uint32_t saved_r14)
{
    uint32_t st;
    uint32_t mode;

    if (r4_state[335] != 0u)                                   /* .lst 0x0–0x4 */
        tk5_bphr_evt3_pre_a();                                 /* .lst 0x6 */
    tk5_bphr_evt3_pre_b();                                     /* .lst 0x8 */
    st = tk5_bphr_evt3_probe();                                /* .lst 0xa */
    mode = (st != 0u) ? 96u : 32u;                             /* .lst 0x12–0x16 */
    tk5_bphr_evt3_continue(3u, 1u, mode, 0u, saved_r14);       /* .lst 0x18–0x1e */
}

/* Boot ctx fill @ absolute 0x3E10 (FUN_01e21940, Gate A stock_size=46 AUTHORITATIVE).
 * Helper outside Gate A → declare-only tk5_boot_rom_memset (VA 0x2106EF0 ROM memset-class;
 * next-insn PC-relative: base+0x14 + 3036572 = 0x2106EF0, NOT base+rel).
 * Matching-C unrealistic (absolute imm address 0x3E10 + ROM call) → NON_MATCHING + INCLUDE_ASM keep. */
void tk5_boot_ctx_fill_3e10(void *obj)
{
    volatile uint8_t *base = (volatile uint8_t *)(uintptr_t)TK5_BOOT_CTX_ADDR; /* .lst 0x4: imm 0x3E10 */
    void **slot8;                                                            /* [r4+8] ptr slot */
    uint32_t v;

    tk5_boot_rom_memset((void *)base, 0, 32u);                               /* .lst 0xe–0x10: memset(0x3E10,0,32) */

    slot8 = *(void ***)((volatile uint8_t *)obj + 8);                        /* .lst 0x14: r0=[r4+8] */
    v = *(volatile uint32_t *)((volatile uint8_t *)slot8 + 28);              /* .lst 0x16: [r0+28] */
    if (v == 0u)                                                              /* .lst 0x18: r0==0 → skip fill */
        return;
    *(volatile uint32_t *)base = v;                                          /* .lst 0x1a: [r5+0]=ptr */
    base[28] = 1u;                                                            /* .lst 0x1c–0x1e: b[r5+28]=1 */
    *(volatile uint32_t *)(base + 16) = 3u;                                   /* .lst 0x20–0x22: [r5+16]=3 */
    *(volatile uint32_t *)(base + 20) = 3u;                                   /* .lst 0x24: [r5+20]=3 */
    slot8 = *(void ***)((volatile uint8_t *)obj + 12);                        /* .lst 0x26: r0=[r4+12] */
    v = *(volatile uint32_t *)((volatile uint8_t *)slot8 + 16);              /* .lst 0x28: [r0+16] */
    *(volatile uint32_t *)(base + 24) = v;                                    /* .lst 0x2a: [r5+24]=v */
}

/* Device-side draft of FUN_01e00cc8 (Gate A stock_size=24 AUTHORITATIVE @ 0x1E00CC8).
 * .lst: r2<<=1; r2+=0x38B0; r3=r2+58; if (r1!=1) r2=r3; h[r2]=r0; rts.
 * Args: r0=value (u16 half store), r1=mode (1→base+2*idx path; else +58 path), r2=index.
 * Absolute [base+off] modeling — no helpers. MATCHING-C unrealistic (absolute imm 0x38B0)
 * → NON_MATCHING + INCLUDE_ASM keep; do not flip units.json kind. */
void tk5_boot_half_store_00cc8(uint16_t value, uint32_t mode, uint32_t index)
{
    uintptr_t addr = 0x38B0u + (index << 1); /* .lst 0x0–0x8: r2<<=1; r2+=0x38B0 */

    if (mode != 1u)                          /* .lst 0xe: if (r1 == 1) keep r2 */
        addr += 58u;                         /* .lst 0xa/0x12: r3=r2+58; r2=r3 */
    *(volatile uint16_t *)addr = value;      /* .lst 0x14: h[r2+0]=r0 */
}

/* Device-side NON_MATCHING draft of FUN_01e0028e (Gate A stock_size=76 @ 0x1E0028E AUTHORITATIVE) —
 * Helper declare-only @0x1E0025C. INCLUDE_ASM keep. */
void tk5_boot_mmio_pack_0028e(uint32_t packed)
{
    volatile uint16_t *half46 = (volatile uint16_t *)(uintptr_t)(0x38B0u + 46u);
    uint32_t nibble;
    uint32_t pack;
    uint32_t lo;
    uint32_t mode_byte;
    uint32_t out;
    volatile uint32_t *mmio;

    *half46 = 0xFFFFu;                                      /* .lst +0xa/+0x10: h[0x38B0+46]=0xFFFF */
    nibble = (packed << 8) & 0xF00u;                        /* .lst +0x12/+0x14: (r0<<8)&3840 */
    pack = nibble | 0xF06Eu;                                /* .lst +0x18/+0x20: |0xF06E */
    lo = (uint16_t)packed;                                  /* .lst +0x1e: r3=r0.l */
    out = pack;
    if (lo == 13u) {                                        /* .lst +0x24: if (r3!=13) skip */
        mode_byte = *(volatile uint8_t *)(uintptr_t)0x38B0u; /* .lst +0x28: r6=b[0x38B0] */
        tk5_boot_call_0025c(packed >> 16);                  /* .lst +0x2a/+0x2c → VA 0x1E0025C */
        out = nibble | 107u;                                /* .lst +0x2e: r0=r5|107 */
        if (mode_byte <= 1u)                                /* .lst +0x32: if (r6>1) keep out */
            out = pack;                                     /* .lst +0x36: r0=r4(pack) */
    }
    mmio = (volatile uint32_t *)(uintptr_t)0x1E3100u;       /* .lst +0x3a */
    *mmio = out;                                            /* .lst +0x40 */
    *mmio |= 16u;                                           /* .lst +0x42 */
    *mmio |= 64u;                                           /* .lst +0x46 */
}

/* Device-side draft of FUN_01e08106 (Gate A stock_size=30 AUTHORITATIVE @0x1E08106) —
 * BPHR evt 0xa probe. Absolute base 0x4A70; gate=b[+124]; ok=(gate<5); bit=uextra(b[+120],p:6,l:1);
 * return bit&ok. Fully inline zero-call; rts @+0x1c. uint32_t(void). INCLUDE_ASM keep. */
uint32_t tk5_bphr_evta_probe(void)
{
    volatile uint8_t *base = (volatile uint8_t *)(uintptr_t)0x4A70u; /* .lst +0x0: r0=19056 */
    uint32_t gate;
    uint32_t ok;
    uint32_t bit;

    gate = base[124];                                        /* .lst +0x6: r2=b[r0+124] → 0x4AEC */
    ok = 1u;                                                 /* .lst +0xa: r1=1 */
    if (gate >= 5u)                                          /* .lst +0xc: if (r2<5) skip */
        ok = 0u;                                             /* .lst +0x10: r1=0 */
    bit = ((uint32_t)base[120] >> 6) & 1u;                   /* .lst +0x12/+0x16: b[+120]; uextra(p:6,l:1) */
    return bit & ok;                                         /* .lst +0x1a: r0&=r1; +0x1c rts */
}

/* Declare-only helper outside Gate A (BPHR evt 0xa / FUN_01e0d84c).
 * continue joins evt3+0x1a shared open tail. */
void     tk5_bphr_evta_continue(uint32_t a0, uint32_t a1, uint32_t mode,
                                uint32_t a3, uint32_t sp_arg); /* .lst +0x36 goto → 0x1E0D8EE */

/* Device-side draft of FUN_01e0d84c (Gate A 56) — BPHR evt 0xa / open kind 1.
 * .lst: if b[r4+335] guard_a; prep; st=probe; pack mode from [r4+264]+probe bit;
 * continue(1,1,mode,0,0) via shared mid-body (r1=1,r3=0) outside Gate A.
 * Helper VAs next-insn AUTHORITATIVE (≠ naive entry+rel → 0x1E0D45A trap).
 * INCLUDE_ASM keep. */
void tk5_bphr_evta_setup(volatile uint8_t *r4_state)
{
    uint32_t st;
    uint32_t flags;
    uint32_t shifted;
    uint32_t lo;
    uint32_t mode;

    if (r4_state[335] != 0u)                                   /* .lst 0x0–0x4 */
        (void)tk5_bphr_evt16_guard_a();                        /* .lst 0x6 bare → 0x1E0D462 REUSE */
    tk5_bphr_evt16_prep();                                     /* .lst 0x8 bare → 0x1E0D4DE REUSE */
    st = tk5_bphr_evta_probe();                                /* .lst 0xa bf f3 → 0x1E08106 */
    flags = *(volatile uint32_t *)(r4_state + 264u);           /* .lst 0xe: [r4+264] */
    shifted = flags << 3;                                      /* .lst 0x14 */
    lo = shifted & 8u;                                         /* .lst 0x16 */
    if ((flags & 2u) != 0u)                                    /* .lst 0x1c */
        lo = 8u;                                               /* .lst 0x20 */
    mode = (shifted & 16u) | (((st != 0u) ? 1u : 0u) << 6) | lo; /* .lst 0x22–0x30 */
    tk5_bphr_evta_continue(1u, 1u, mode, 0u, 0u);              /* .lst 0x1a [sp]=0; 0x34 r0=1; 0x36 goto */
}

/* Device-side draft of FUN_01e0cbfa (Gate A stock_size=18 AUTHORITATIVE @0x1E0CBFA) —
 * absolute base 0x4A70; b[+33]=1; b[+113]=1; rts. Fully inline zero-call.
 * void(void). Inverse of tk5_led_clear_bytes_04d88 (same slots, clear→0). INCLUDE_ASM keep. */
void tk5_bphr_flags_arm_cbfa(void)
{
    volatile uint8_t *base = (volatile uint8_t *)(uintptr_t)0x4A70u; /* .lst +0x0: r0=19056 */

    base[33] = 1u;                                           /* .lst +0x6/+0x8: r1=1; b[r0+33]=r1 */
    base[113] = 1u;                                          /* .lst +0xc: b[r0+113]=r1 */
                                                             /* .lst +0x10: rts */
}

/* Device-side NON_MATCHING draft of FUN_01e32ca8 (Gate A stock_size=38 AUTHORITATIVE @0x1E32CA8) —
 * load b[p+0..3], pack LE→u32 via insert, ret 1 iff == 0x454C4448. Zero-call; {pc,r4} epilogue.
 * INCLUDE_ASM keep; units.json kind not flipped. */
uint32_t tk5_boot_magic_hdle_32ca8(const void *p)
{
    const volatile uint8_t *b = (const volatile uint8_t *)p;
    uint32_t b3;
    uint32_t b2;
    uint32_t b1;
    uint32_t b0;
    uint32_t hi;
    uint32_t lo;
    uint32_t packed;

    b3 = (uint32_t)b[3];                                     /* .lst +0x2: r1=b[r0+3] */
    b2 = (uint32_t)b[2];                                     /* .lst +0x4: r2=b[r0+2] */
    b1 = (uint32_t)b[1];                                     /* .lst +0x6: r3=b[r0+1] */
    b0 = (uint32_t)b[0];                                     /* .lst +0x8: r4=b[r0+0] */
    hi = b2 | (b3 << 8);                                     /* .lst +0xa: r2<=insert(r1,p:8,l:8) */
    lo = b0 | (b1 << 8);                                     /* .lst +0xe: r4<=insert(r3,p:8,l:8) */
    packed = lo | (hi << 16);                                /* .lst +0x12: r4<=insert(r2,p:16,l:16) */
    if (packed == 0x454C4448u)                               /* .lst +0x16/+0x1e: lit HDLE; if eq → +0x24 */
        return 1u;                                           /* .lst +0x1c/+0x24: r0=1 */
    return 0u;                                               /* .lst +0x22: r0=0 */
}
