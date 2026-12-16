/* NON_MATCHING — LIVE notify ftype names.
 *
 * Cite-only deepening (2026-12-14):
 * - Soft-timer LIVE CLOSED (e7c2→e5ee); ftypes here name 0x06xx notify wires — live_tx_fw.h.
 * - Not measure +0x104 (0x4504 CLOSED); not 0x010C auto-HR (hrmonitor_fw.h).
 */
#include "live_tx_fw.h"

const char *tk5_live_ftype_name(uint16_t ftype)
{
    switch (ftype) {
    case TK5_LIVE_HR:
        return "HR";
    case TK5_LIVE_SPO2:
        return "SpO2";
    case TK5_LIVE_BP_HRV:
        return "BP_or_HRV";
    case TK5_LIVE_STRESS:
        return "STRESS";
    default:
        return 0;
    }
}

/* --- tk5_live_arm — readable NON_MATCHING draft, Gate A prologue only.
 * Stock FUN_01e0e7c2(mtype,start) @0x1E0E7C2, stock_size=46 AUTHORITATIVE
 * (report.json: identical=true 46/46, sha 0653916489...4aff13aa8; units.json
 * kind=asm INCLUDE_ASM kept — do NOT flip).
 * Listing: q32s-out/matching/disasm/FUN_01e0e7c2.lst (tools/q32s_disasm_fun.py).
 * Case arms are OUTSIDE the Gate A slice → declare-only via header stubs. */
uint32_t tk5_live_arm(uint32_t mtype, uint32_t start)
{
    const uint32_t arm_flags_base = 0x4240u; /* .lst +0x20: r3 base loaded for arms */
    const uint32_t live_tx_base   = 0x38b0u; /* .lst +0x26: r5 base loaded for arms */

    if (start > 2u) {                    /* .lst +0x6: invalid start guard */
        tk5_live_arm_helper();           /* .lst +0xc: helper call, target outside slice */
        return 0u;                       /* .lst +0x16: early fail r0 = 0 */
    }
    if (start == 0u ||                   /* .lst +0xa: stop → skip arm gate */
        tk5_live_arm_helper() == 0u) {   /* .lst +0xc/+0x10: gate helper fail → skip */
        return 0u;                       /* .lst +0x1a/+0x16: early fail path r0 = 0 */
    }
    if (mtype > TK5_LIVE_ARM_MTYPE_MAX)  /* .lst +0x1c: r2 > 12 → fail */
        return 0u;
    (void)arm_flags_base;                /* loaded to r3 at +0x20; consumed by case arms */
    (void)live_tx_base;                  /* loaded to r5 at +0x26; consumed by case arms */
    return tk5_live_tbb_dispatch(mtype); /* .lst +0x2c: tbb [r2] head only —
                                          * case arms OUTSIDE Gate A 46 B, declare-only */
}

/* Tail-off still outside this bite — declare-only (bit5_set .lst +0x2c → VA 0x1E0F544). */
void tk5_live_flags_bit5_tail_off(void);

/* Local extern aliases for helpers outside Gate A 78 — do NOT #include i2c_fw.h /
 * power_events_fw.h (foreign homes). Arity from THIS .lst call site. */
uint32_t tk5_live_call_07fe0(uint32_t *out_slot, uint32_t field12, uint32_t a2_unused,
                             uint32_t field0, uint32_t field16_b, uint32_t field4);
                             /* .lst +0x40 bf f3 → VA 0x1E07FE0 (≠#include i2c) */
uint32_t tk5_live_call_06ed0(void *obj); /* .lst +0x46 bf f3 → VA 0x1E06ED0 (≠#include power) */

/* Device-side NON_MATCHING draft of FUN_01e0e774 (Gate A stock_size=78 @ 0x1E0E774
 * AUTHORITATIVE; dump_unit_report_rows identical=true 78/78). ff f3 goto target of
 * tk5_live_flags_bit5_set (+0x18). Gate h[0x4240+260]|h[+300]; else ensure slot@+236
 * then obj_setup. INCLUDE_ASM keep; units.json not flipped. */
void tk5_live_flags_bit5_tail_on(void)
{
    uint32_t gate;
    uint32_t *slot;

    gate = (uint32_t)*(volatile uint16_t *)(uintptr_t)(0x4240u + 260u); /* .lst +0x4/+0xa */
    gate |= (uint32_t)*(volatile uint16_t *)(uintptr_t)(0x4240u + 300u); /* .lst +0xe */
    if ((uint16_t)gate == 0u)                                           /* .lst +0x12..+0x16 */
        return;                                                         /* early out → +0x4a */

    slot = (uint32_t *)(uintptr_t)(0x4240u + 236u); /* .lst +0x18/+0x20: r4 = 0x4240+236 */
    if (*slot != 0u)                                /* .lst +0x18/+0x1c → +0x46 */
        goto do_setup;

    *(volatile uint32_t *)(uintptr_t)((uintptr_t)slot + 16u) = 0u; /* .lst +0x1e/+0x24: [r4+16]=0 */
    (void)tk5_live_call_07fe0(slot, 0x1E3764Eu, 0u, 1000u, 1u, 0x1E0F8B0u);
    /* .lst +0x26..+0x40: r0=slot; r1=0x1E3764E; r2=0; r3=1000; [sp]=1; [sp+4]=0x1E0F8B0 */

do_setup:
    (void)tk5_live_call_06ed0((void *)(uintptr_t)*slot); /* .lst +0x44/+0x46: r0=[r4]; call 06ed0 */
}

/* Device-side draft of FUN_01e0f582 (Gate A 46) — set/clear LIVE flag bit5 @0x4240.
 * .lst: r1=0x4240; if on: b[+292]=1, h[+260]|=32, tail_on; else b[+292]=0, h[+260]&=~32, tail_off.
 * INCLUDE_ASM keep; units.json not flipped. */
void tk5_live_flags_bit5_set(uint32_t on)
{
    volatile uint8_t *base = (volatile uint8_t *)(uintptr_t)0x4240u; /* .lst +0x0 */

    if (on != 0u) {                                          /* .lst +0x6 */
        base[292] = 1u;                                      /* .lst +0x8/+0xa */
        *(volatile uint16_t *)(uintptr_t)(0x4240u + 260u) |=
            32u;                                             /* .lst +0xe..+0x14 */
        tk5_live_flags_bit5_tail_on();                       /* .lst +0x18 goto → 0x1E0E774 */
        return;
    }
    base[292] = 0u;                                          /* .lst +0x1c/+0x1e */
    *(volatile uint16_t *)(uintptr_t)(0x4240u + 260u) &=
        (uint16_t)~32u;                                      /* .lst +0x22..+0x28 */
    tk5_live_flags_bit5_tail_off();                          /* .lst +0x2c goto */
}

/* Device-side NON_MATCHING draft of FUN_01e0f898 (Gate A stock_size=16 @ 0x1E0F898 AUTHORITATIVE) —
 * LIVE u32 LE store to dst. Fully inline; closed rts. INCLUDE_ASM keep. */
void tk5_live_store_u32(uint32_t v, uint8_t *dst)
{
    dst[0] = (uint8_t)v;               /* .lst +0x0: b[r1+0]=r0 */
    dst[1] = (uint8_t)(v >> 8);        /* .lst +0x2/+0x4: r2=r0>>8; b[r1+1]=r2 */
    dst[2] = (uint8_t)(v >> 16);       /* .lst +0x6/+0x8: r2=r0>>16; b[r1+2]=r2 */
    dst[3] = (uint8_t)(v >> 24);       /* .lst +0xa/+0xc: r0=r0>>24; b[r1+3]=r0 */
}

/* Device-side NON_MATCHING draft of FUN_01e0f8a8 (Gate A stock_size=8 @ 0x1E0F8A8 AUTHORITATIVE) —
 * LIVE u16 LE store to dst. Fully inline; closed rts. INCLUDE_ASM keep. */
void tk5_live_store_u16(uint32_t v, uint8_t *dst)
{
    dst[0] = (uint8_t)v;               /* .lst +0x0: b[r1+0]=r0 */
    dst[1] = (uint8_t)(v >> 8);        /* .lst +0x2/+0x4: r0=r0>>8; b[r1+1]=r0 */
}

/* Remaining helpers for tk5_live_pkt_fill (FUN_01e0f980). next-insn / ROM AUTHORITATIVE. */
void tk5_live_rom_20f7564(uint8_t *dst, uint32_t fill, uint32_t n); /* .lst +0x6 97 f3 → ROM 0x20F7564 */
void tk5_live_rom_20f7570(uint8_t *dst, uint32_t fill, uint32_t n); /* .lst +0x22 97 f3 → ROM 0x20F7570 ≠ */
void tk5_crc16_append(uint8_t *buf, int len);      /* .lst +0x2a → VA 0x1E09324 */

/* Declare-only helpers for tk5_ble_live_tx (FUN_01e0e9a2). next-insn AUTHORITATIVE. */
void tk5_live_tx_alt_09d3c(uint8_t *frame, uint32_t len); /* .lst +0x14 ff f3 → VA 0x1E09D3C (size 86) */
uint32_t tk5_live_free_ish(void *p); /* .lst +0x18 81 f3 → VA 0x1E32B90 REUSE free-ish; local extern ≠ measure_fw.h */

/* Device-side NON_MATCHING draft of FUN_01e0e9a2 (Gate A stock_size=30 @ 0x1E0E9A2 AUTHORITATIVE) —
 * BLE LIVE TX gate: null frame → return; len==0 or flag@0x4240+233(=0x4329) nonzero → free-ish(frame);
 * else tail-goto alt @0x1E09D3C (soft as call). INCLUDE_ASM keep; units.json not flipped. */
void tk5_ble_live_tx(uint8_t *frame, uint32_t len)
{
    volatile uint8_t *flag;

    if (frame == 0)
        return;                                              /* .lst +0x2: if (r0==0) goto epilogue */
    if (len == 0)
        goto do_free;                                        /* .lst +0x4: if (r1==0) goto +0x18 */
    flag = (volatile uint8_t *)(uintptr_t)(0x4240u + 233u);  /* .lst +0x6/+0xc: b[0x4240+233] */
    if (*flag != 0)
        goto do_free;                                        /* .lst +0x10: if (r2!=0) goto +0x18 */
    tk5_live_tx_alt_09d3c(frame, len);                       /* .lst +0x12/+0x14: pop then ff f3 → 0x1E09D3C */
    return;
do_free:
    (void)tk5_live_free_ish(frame);                          /* .lst +0x18 81 f3 → 0x1E32B90; r0=frame */
}

/* Device-side NON_MATCHING draft of FUN_01e0f980 (Gate A stock_size=58 @ 0x1E0F980 AUTHORITATIVE) —
 * LIVE pkt field fill: store first word, ROM-clear pkt+18 (3), store halfs/word from vals,
 * ROM-clear pkt+29 (6), CRC append len 37, BLE TX len 37. Live-ins r4=pkt r5=vals; caller-owned
 * frame (Gate A pops r7-r4 — C does not invent push). INCLUDE_ASM keep; units.json not flipped. */
void tk5_live_pkt_fill(uint32_t first, uint8_t *first_dst, uint8_t *pkt, const uint16_t *vals)
{
    tk5_live_store_u32(first, first_dst);                 /* .lst +0x0 bare call → VA 0x1E0F898 */

    tk5_live_rom_20f7564(pkt + 18, 0u, 3u);               /* .lst +0x2 r0=pkt+18; +0x4 r2=3; +0x6 → ROM 0x20F7564 */

    tk5_live_store_u16((uint32_t)vals[0], pkt + 21);      /* .lst +0xa h[r5+0]; +0xc r1=pkt+21; +0xe → VA 0x1E0F8A8 */
    tk5_live_store_u16((uint32_t)vals[2], pkt + 23);      /* .lst +0x10 h[r5+4]; +0x12 r1=pkt+23; +0x14 → same VA */

    tk5_live_store_u32(*(const uint32_t *)(const void *)(vals + 6),
                       pkt + 25);                         /* .lst +0x16 [r5+12]; +0x18 r1=pkt+25; +0x1a → VA 0x1E0F898 */

    tk5_live_rom_20f7570(pkt + 29, 0u, 6u);               /* .lst +0x1c r0=pkt+29; +0x1e r1=0; +0x20 r2=6; +0x22 → ROM 0x20F7570 */

    tk5_crc16_append(pkt, 37);                            /* .lst +0x26 r1=37; +0x28 r0=pkt; +0x2a → VA 0x1E09324 */
    tk5_ble_live_tx(pkt, 37u);                            /* .lst +0x2e r1=37; +0x30 r0=pkt; +0x32 → VA 0x1E0E9A2 */
}

/* Declare-only ROM helper for FUN_01e017ba — `98 f3` tag 305626 → ROM VA 0x2105626
 * (0x1E00000+tag). Arity from THIS .lst call site (r0/r1/r3; Gate A never loads r2). */
void tk5_live_rom_2105626(const void *name, uint32_t post, uint32_t a2_unused,
                          void *out_slot); /* .lst +0xc → ROM 0x2105626 */

/* Device-side NON_MATCHING draft of FUN_01e017ba (Gate A stock_size=24 @ 0x1E017BA
 * AUTHORITATIVE; dump_unit_report_rows identical=true 24/24). app_core-ish ROM pack:
 * r0=0x1E378A8, r1=0x300000, r3=sp+4 → ROM @0x2105626; then frame teardown + rts.
 * INCLUDE_ASM keep; units.json kind not flipped. */
void tk5_live_rom_pack_017ba(void)
{
    uint32_t out_slot; /* .lst +0x6: r3 = sp + 4 (host: one out slot) */

    tk5_live_rom_2105626((const void *)(uintptr_t)0x1E378A8u, /* .lst +0x0: r0 */
                         0x300000u,                          /* .lst +0x8: r1 */
                         0u,                                 /* Gate A does not load r2 */
                         &out_slot);                         /* .lst +0xc: ROM @0x2105626 */
    (void)out_slot; /* .lst +0x10..+0x16: sp+=36; pop {rets,r6-r4}; sp+=8; rts */
}

/* Device-side NON_MATCHING draft of FUN_01e0f500 (Gate A stock_size=22 @ 0x1E0F500
 * AUTHORITATIVE; dump_unit_report_rows identical=true 22/22). Store byte at pkt+4,
 * CRC append len 7, BLE TX len 7. Live-ins r0=v r4=pkt; caller-owned frame (Gate A
 * pops {pc,r7-r4} — C does not invent push). INCLUDE_ASM keep; units.json not flipped. */
void tk5_live_dual_call_f500(uint32_t v, uint8_t *pkt)
{
    pkt[4] = (uint8_t)v;                 /* .lst +0x0: b[r4+4]=r0 */
    tk5_crc16_append(pkt, 7);            /* .lst +0x2 r1=7; +0x4 r0=r4; +0x6 bf f3 → VA 0x1E09324 */
    tk5_ble_live_tx(pkt, 7u);            /* .lst +0xa r1=7; +0xc r0=r4; +0xe bf f3 → VA 0x1E0E9A2 REUSE */
}
