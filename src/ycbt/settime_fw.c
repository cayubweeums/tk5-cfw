/* NON_MATCHING — setTime control-flow notes from wave56.
 * MATCHING body: asm/FUN_01e10bc2.s (62 B).
 *
 * Cite-only deepening (2026-12-14):
 * - ACK via FUN_01e0f07c 1B (rom_sdk.h / history shared TX); settime_fw.h Cite-only.
 * - Flash vehicle = packer-valid CDN UFW, not smoke ELF (BOOT-PATH.md).
 *
 * Flow:
 *   FUN_01e04076() — read prior time
 *   pack 6 datetime bytes from frame payload
 *   FUN_01e03c56 — apply time
 *   FUN_01e0f07c ACK 1 byte
 *   if |Δt| > 0xe10 (1h) OR day-of-month changed → FUN_01e09220 clear day bank
 *
 * shortcut: RTC/ROM helpers not reimplemented — Gate B in parity/ycbt_settime.*
 */
#include "settime_fw.h"

int tk5_settime_day_jump(uint32_t abs_delta_secs)
{
    return abs_delta_secs > TK5_SETTIME_DAY_JUMP_SECS;
}

/* Device-side draft of FUN_01e04076 (24B) — prior-time cache @0x38B0+268.
 * .lst: r0=helper(); if r0!=0 store; else return cached. INCLUDE_ASM keep.
 * Helper FUN_01e03cf6 deepened below as tk5_settime_read_rom. */

uint32_t tk5_settime_prior(void)
{
    volatile uint32_t *slot = (volatile uint32_t *)(uintptr_t)(0x38b0u + 268u);
    uint32_t t;

    t = tk5_settime_read_rom();
    if (t != 0) {
        *slot = t;                           /* .lst 0xc */
        return t;
    }
    return *slot;                            /* .lst 0x12 */
}

/* Device-side draft of FUN_01e09220 (14B Gate A) — day-bank clear prologue.
 * .lst ends after load [0x253C+552]; clear body declare-only / outside nbytes. */
extern void tk5_settime_clear_day_bank(uint32_t *bank); /* outside Gate A */

void tk5_settime_day_bank_clear(void)
{
    /* .lst: r4=0x253C; r5=r4+552; r1=[r5]; clear body outside Gate A 14B */
    uint32_t *bank = (uint32_t *)(uintptr_t)
        (*(volatile uint32_t *)(uintptr_t)(0x253cu + 552u));

    tk5_settime_clear_day_bank(bank);
}

/* Device-side NON_MATCHING readable draft of stock FUN_01e03c56 (Gate A 160B).
 * CFG source: q32s-out/matching/disasm/FUN_01e03c56.lst — byte-match side stays
 * INCLUDE_ASM (asm/FUN_01e03c56.s, report.json identical=true 160/160). Do not
 * invent past Gate A nbytes; this C is semantic-only and does not feed the matcher.
 * Rel call at .lst +0x4e: declare-only. */
extern int32_t tk5_civil_days_before(int32_t leap_flag); /* .lst +0x4e, target -30B */

uint32_t tk5_civil_to_epoch(const uint8_t *dt) /* r0 = struct ptr (.lst prologue 0x0) */
{
    /* .lst +0x02..0x0a: mins_of_hour-ish; *[+4] *60 + *[+5]; then secs_of_day */
    int32_t mins = (int32_t)dt[5] + (int32_t)dt[4] * 60;
    /* .lst +0x12..0x38: leap = (y%4==0 && y%100!=0) || y%400==0.
     * Year is a HALFWORD at h[r0+0] (.lst +0x06) → low dt[0], high dt[1]. */
    int32_t y = (int32_t)((uint32_t)dt[0] | ((uint32_t)dt[1] << 8));
    int32_t leap = ((y & 3) == 0 && (y % 100) != 0) || (y % 400 == 0);

    /* .lst +0x3e..0x56: day-of-month loop, counter from dt[3]-1; helper declare-only */
    int32_t days = 0;
    for (int32_t i = (int32_t)dt[3] - 1; i > -1; i--) {
        days += tk5_civil_days_before(leap);
    }

    /* .lst +0x5a..0x8a: year loop counting down from y-1 while >= 2000;
     * each full prior year adds 365, or 366 when leap. */
    for (int32_t yr = y - 1; yr >= 2000; yr--) {
        int32_t yl = ((yr & 3) == 0 && (yr % 100) != 0) || (yr % 400 == 0);
        days += yl ? 366 : 365;
    }

    /* .lst +0x90..0x9a: r0 += dt[6]; r0 += days*86400; secs_of_day folded in
     * via the *60 chain at .lst +0x5e (r0 = r5*60). NON_MATCHING semantic form. */
    return (uint32_t)((int32_t)dt[6] + days * 86400 + mins * 60);
}

/* Declare-only: .lst call +0x27384 → VA 0x1E32590 (no units.json row). */
void tk5_settime_half_flag_pre(void);
/* Declare-only: .lst call rel −3264 → VA 0x1E0A54C (no units.json row). */
void tk5_settime_half_flag_post(uint32_t arg);

/* Device-side draft of FUN_01e0b20c (Gate A 46) — quiesce halfword cluster @0x32E8.
 * .lst: if h[0x32E8]==0 ret; else pre(); clear h[0x32E8], h[0x32EC], [0x32F0]; post(4096).
 * INCLUDE_ASM keep; units.json not flipped. */
void tk5_settime_half_flag_quiesce(void)
{
    volatile uint16_t *h0 = (volatile uint16_t *)(uintptr_t)0x32E8u;

    if (*h0 == 0u)                                         /* .lst +0x8/+0xa */
        return;
    tk5_settime_half_flag_pre();                           /* .lst +0xc call */
    *h0 = 0u;                                              /* .lst +0x10/+0x12 */
    *(volatile uint16_t *)(uintptr_t)0x32ECu = 0u;         /* .lst +0x14..+0x1a */
    *(volatile uint32_t *)(uintptr_t)0x32F0u = 0u;         /* .lst +0x1c..+0x22 */
    tk5_settime_half_flag_post(4096u);                     /* .lst +0x24/+0x28 */
}

/* Declare-only: .lst +0x4 call rel +0x1D3314 — next-insn PC-relative
 * (0x1E3254C + 1913620) → VA 0x2005860 ROM helper; no units.json row.
 * base+rel would give 0x2005858 (wrong) — 0c81e/2bd58/1f2ba/21940 lesson. */
extern void tk5_settime_list_rom_helper(void);

/* Device-side NON_MATCHING readable draft of stock FUN_01e32544 (Gate A 46B
 * @ 0x1E32544). .lst: r4=key; call ROM helper; r1=0xA78 list-head slot;
 * walk nodes while node != sentinel: if h[node+28]==key → [node+24] |=
 * 0x1000000 and stop; else node=[node]. Tail (+0x26..+0x2c) exits the Gate A
 * window — documented, not drafted. INCLUDE_ASM keep; units.json not flipped. */
void tk5_settime_list_flag_by_half(uint32_t half_key)
{
    const uint32_t head = 0xA78u;                            /* .lst +0x8: r1 = 2680 */

    tk5_settime_list_rom_helper();                           /* .lst +0x4 call */

    uint32_t node = *(volatile uint32_t *)(uintptr_t)head;   /* .lst +0xe: r0 = [r1] */
    while (node != head) {                                    /* .lst +0x10 / +0x1c sentinel test */
        if ((uint32_t)*(volatile uint16_t *)(uintptr_t)(node + 28u) == half_key) {
            *(volatile uint32_t *)(uintptr_t)(node + 24u) |= 0x1000000u; /* .lst +0x22 */
            break;                                            /* .lst +0x16 → +0x22 */
        }
        node = *(volatile uint32_t *)(uintptr_t)node;         /* .lst +0x1a: r0 = [r0] */
    }
    /* Tail outside Gate A (.lst +0x26..+0x2c): if node!=head and [node+16]!=0
     * → +0x34, beyond stock_size=46; stop at the window per size rule. */
}

/* Declare-only ROM unlock for tk5_settime_list_store_by_half's tail goto:
 * next-insn PC-relative (0x1E3291E + 0x28 + 1912604) → VA 0x2005862;
 * no units.json row — helpers outside Gate A stay declare-only. */
extern void tk5_settime_rom_unlock(void); /* .lst +0x26 tail goto → 0x2005862 */

/* Device-side NON_MATCHING readable draft of stock FUN_01e3291e (Gate A 42B
 * @ VA 0x1E3291E). Sibling of tk5_settime_list_flag_by_half. .lst: r5=r0 (key),
 * r4=r1 (val); call ROM lock; walk list-head slot @0xA78 while node != sentinel:
 * if h[node+28]==key → [node+12]=val, then ADVANCE regardless (no break — every
 * matching node is stored). Tail (+0x26) is a tail goto out of the function to
 * ROM unlock 0x2005862 — modeled declare-only per size rule. Byte-match side
 * stays INCLUDE_ASM (asm/FUN_01e3291e.s, report.json identical true 42/42). */
void tk5_settime_list_store_by_half(uint32_t key, uint32_t val) /* r0=key, r1=val (.lst prologue +0x2/+0x4) */
{
    const uint32_t head = 0xA78u;                            /* .lst +0xa: r0 = 2680 */

    tk5_settime_list_rom_helper();                           /* .lst +0x6 call → VA 0x2005860 ROM lock */

    uint32_t node = *(volatile uint32_t *)(uintptr_t)head;   /* .lst +0x10: r1 = [r0] */
    while (node != head) {                                    /* .lst +0x12 sentinel test → unlock */
        if ((uint32_t)*(volatile uint16_t *)(uintptr_t)(node + 28u) == key) { /* .lst +0x16/+0x18: h[node+28] (u) vs r5 */
            *(volatile uint32_t *)(uintptr_t)(node + 12u) = val;               /* .lst +0x1c: [r1+12]=r4 */
        }
        node = *(volatile uint32_t *)(uintptr_t)node;         /* .lst +0x1e/+0x20: r1=[r1]; loop while != sentinel */
    }
    tk5_settime_rom_unlock();                                 /* .lst +0x24..+0x26: pop; tail goto → VA 0x2005862 */
}

/* Declare-only stand-ins for FUN_01e09d0c's calls (size rule: helpers outside
 * Gate A stay declare-only; targets resolved next-insn PC-relative — AUTHORITATIVE):
 * - call1 .lst +0x4: 0x1E09D12 + (-28) = VA 0x1E09CF6 (FUN_01e09cf6, size 10);
 *   naive base+rel would give 0x1E09CF0 (wrong — 0c81e/2bd58/32544/05bec lesson).
 * - call2 .lst +0x12: 0x1E09D20 + (-156) = VA 0x1E09C84 (FUN_01e09c84, size 12);
 *   naive base+rel would give 0x1E09C70 (wrong).
 * - call3 .lst +0x2a: 0x1E09D3A + 3133866 = VA 0x2106EE4 ROM;
 *   naive base+rel would give 0x2106EB6 (wrong). */
extern int tk5_settime_slot_gate(void);                 /* .lst +0x4 call → 0x1E09CF6 */
extern void tk5_settime_rom_copy12(const void *src, void *dest, uint32_t len); /* .lst +0x2a call → 0x2106EE4 ROM */

/* Declare-only: FUN_01e03cf6 call1 .lst +0x8 bare next-insn → VA 0x1E03C00
 * (FUN_01e03c00 size 28; Gate A has tbb — opaque, stay declare-only). */
extern void tk5_settime_rtc_buf19(uint32_t mode, void *out); /* .lst +0x8 → 0x1E03C00 */

/* Device-side NON_MATCHING readable draft of stock FUN_01e03cf6 (Gate A stock_size=78
 * AUTHORITATIVE @ VA 0x1E03CF6 / stock_va 31472886). CFG: q32s-out/matching/disasm/FUN_01e03cf6.lst
 * — byte-match side stays INCLUDE_ASM (asm/FUN_01e03cf6.s, report identical 78/78).
 * Helpers (next-insn / ROM-tag AUTHORITATIVE):
 * - +0x8 bare call −256 → VA 0x1E03C00 declare-only (tbb opaque)
 * - +0x42 98 f3 tag 0x3031EE → ROM VA 0x21031EE (≠ kid naive next+dec 0x2106EE4; ≠ rom_copy12)
 * - +0x48 bare call −234 → VA 0x1E03C56 = tk5_civil_to_epoch (reuse this home)
 */
extern void tk5_settime_rom_031ee(const void *src, void *dest, uint32_t len); /* .lst +0x42 → 0x21031EE */

uint32_t tk5_settime_read_rom(void)
{
    uint8_t stk[24];
    uint8_t *raw = stk + 8;     /* .lst +0x4: r1 = sp+8 */
    uint8_t *packed = stk + 16; /* .lst +0x3c: r1 = sp+16 pack dst */
    uint8_t *out = stk + 0;     /* .lst +0x3a: r4 = sp+0 */

    tk5_settime_rtc_buf19(19u, raw); /* .lst +0x6 r0=19; +0x8 call → 0x1E03C00 */

    /* .lst +0xa..+0x36: rearrange raw RTC bytes into civil_to_epoch layout at sp+16 */
    packed[0] = raw[0];
    packed[1] = raw[1];                 /* .lst +0xa/+0x12: h[sp+8] → h[sp+16] */
    packed[2] = raw[2];                 /* .lst +0xe/+0x16: b[sp+10] → b[sp+18] */
    packed[3] = raw[3];                 /* .lst +0x1a/+0x2a: b[sp+11] → b[sp+19] */
    packed[4] = raw[4];                 /* .lst +0x1e/+0x2e: b[sp+12] → b[sp+20] */
    packed[5] = raw[5];                 /* .lst +0x22/+0x32: b[sp+13] → b[sp+21] */
    packed[6] = raw[6];                 /* .lst +0x26/+0x36: b[sp+14] → b[sp+22] */

    /* .lst +0x3e..+0x42: r0=out r1=packed r2=8; soft declare is (src,dest,len) */
    tk5_settime_rom_031ee(packed, out, 8u); /* → ROM @0x21031EE (98 f3 tag) */
    return tk5_civil_to_epoch(out);          /* .lst +0x46..+0x48 → VA 0x1E03C56 */
}

/* Device-side NON_MATCHING draft of FUN_01e09c84 (Gate A stock_size=12 AUTHORITATIVE) —
 * counter bump leaf: r1=r0; r0=r1+1; if (r1<20) rts else r0=0; rts. Fully inline closed
 * rts (zero helpers). Soft-only; INCLUDE_ASM keep; units.json kind not flipped. */
uint32_t tk5_settime_slot_bump(uint32_t cur)            /* .lst → VA 0x1E09C84 */
{
    if (cur < 20u)                                      /* .lst +0x4: if (r1 < 20) → +0xa rts */
        return cur + 1u;                                /* .lst +0x2: r0 = r1 + 1 */
    return 0u;                                          /* .lst +0x8: r0 = 0; +0xa rts */
}

/* Device-side NON_MATCHING readable draft of stock FUN_01e09d0c (Gate A 48B
 * @ VA 0x1E09D0C). CFG source: q32s-out/matching/disasm/FUN_01e09d0c.lst —
 * byte-match side stays INCLUDE_ASM (asm/FUN_01e09d0c.s, report.json identical
 * true 48/48, sha256 110047c9...ab09d87). Do not invent past Gate A nbytes. */
void tk5_settime_slot_store12(void *src) /* r0 = src (.lst prologue: r3=r0 @+0x2) */
{
    /* .lst +0x8: r2 = 0x3CB0 arena literal; counter slot at [arena+48] */
    volatile uint32_t *counter = (volatile uint32_t *)(uintptr_t)(0x3CB0u + 48u);

    if (tk5_settime_slot_gate() != 0)                  /* .lst +0x6: gate nonzero → epilogue */
        return;

    uint32_t idx = *counter;                           /* .lst +0xe/+0x10: r4=r0=[r2+48] (old count) */
    *counter = tk5_settime_slot_bump(idx);             /* .lst +0x12 call bump; +0x14: [r2+48]=r0 */

    /* .lst +0x16..+0x28: r1 = 0x4890 + r4*12 + 224 — table base literal @0x4890,
     * stride 12 (r0=12 multiplier at +0x16), fixed +224 header at +0x22 */
    void *dest = (void *)(uintptr_t)(0x4890u + idx * 12u + 224u);
    tk5_settime_rom_copy12(src, dest, 12u);            /* .lst +0x2a ROM copy(r3→dest, len=12) */
}

/* Declare-only for FUN_01e32b60: ROM lock reuse @0x2005860; mid @0x2106DB0; unlock @0x2005864
 * (distinct from list_store unlock @0x2005862). Next-insn AUTHORITATIVE. */
extern void tk5_settime_rom_unlock_5864(void);          /* .lst call → VA 0x2005864 */
extern uint32_t tk5_settime_rom_mid_db0(uint32_t a, uint32_t b, uint32_t c, uint32_t d,
                                        uint32_t e, uint32_t f); /* .lst → VA 0x2106DB0 ROM */

/* Device-side draft of FUN_01e32b60 (Gate A stock_size=48 AUTHORITATIVE) — ROM lock,
 * forward 4 regs + 2 stack args to mid, unlock, return mid result.
 * Helpers declare-only. INCLUDE_ASM keep. */
uint32_t tk5_settime_rom_locked_call(uint32_t a, uint32_t b, uint32_t c, uint32_t d,
                                     uint32_t e, uint32_t f)
{
    uint32_t ret;

    tk5_settime_list_rom_helper();                      /* .lst +0xc → VA 0x2005860 ROM lock */
    ret = tk5_settime_rom_mid_db0(a, b, c, d, e, f);    /* .lst +0x10..+0x20 → VA 0x2106DB0 */
    tk5_settime_rom_unlock_5864();                      /* .lst +0x26 → VA 0x2005864 */
    return ret;                                         /* .lst +0x2a r0=r4 */
}

/* Device-side draft of FUN_01e32314 (Gate A stock_size=50 AUTHORITATIVE) — sorted
 * intrusive list insert by ([node+24] & 0xffffff). Fully inline; INCLUDE_ASM keep. */
void tk5_settime_list_insert_key24(void *node, void *sentinel)
{
    uint32_t *n = (uint32_t *)node;
    uint32_t *s = (uint32_t *)sentinel;
    uint32_t *cur = (uint32_t *)(uintptr_t)s[0];        /* .lst +0x2: r2=[r1+0] */
    uint32_t *prev;
    uint32_t key;

    if (cur == s) {                                     /* .lst +0x4: empty → insert at head */
        prev = (uint32_t *)(uintptr_t)s[1];             /* .lst +0x1e: r3=[r1+4] */
        s[1] = (uint32_t)(uintptr_t)n;                  /* .lst +0x20: [r1+4]=r0 */
    } else {
        key = n[6] & 0x00ffffffu;                       /* .lst +0x8..+0xa: [r0+24]&0xffffff */
        for (;;) {
            uint32_t cur_key = cur[6] & 0x00ffffffu;     /* .lst +0xe..+0x10 */
            if (key < cur_key) {                        /* .lst +0x14: insert before cur */
                prev = (uint32_t *)(uintptr_t)cur[1];   /* .lst +0x24: r3=[r2+4] */
                cur[1] = (uint32_t)(uintptr_t)n;        /* .lst +0x26: [r2+4]=r0 */
                s = cur;                                /* .lst +0x28: r1=r2 (next side) */
                break;
            }
            cur = (uint32_t *)(uintptr_t)cur[0];        /* .lst +0x18: r2=[r2+0] */
            if (cur == s) {                             /* .lst +0x1a: reached sentinel */
                prev = (uint32_t *)(uintptr_t)s[1];     /* .lst +0x1e path */
                s[1] = (uint32_t)(uintptr_t)n;
                break;
            }
        }
    }
    n[0] = (uint32_t)(uintptr_t)s;                      /* .lst +0x2a: [r0+0]=r1 */
    n[1] = (uint32_t)(uintptr_t)prev;                   /* .lst +0x2c: [r0+4]=r3 */
    prev[0] = (uint32_t)(uintptr_t)n;                   /* .lst +0x2e: [r3+0]=r0 */
}

/* Device-side NON_MATCHING readable draft of stock FUN_01e008fc (Gate A stock_size=84
 * AUTHORITATIVE @ VA 0x1E008FC / stock_va 31459580). Fully inline (zero call/f3).
 * CFG: q32s-out/matching/disasm/FUN_01e008fc.lst — byte-match side stays INCLUDE_ASM
 * (asm/FUN_01e008fc.s, report.json identical 84/84). Absolute lits; host-safe casts.
 * Angle-bracket :7efc/:1400 are display artifacts — encodings are 0x7EFD / 0x1401. */
void tk5_settime_mode_pack_008fc(void)
{
    volatile uint8_t *st = (volatile uint8_t *)(uintptr_t)0x38B0u;
    volatile uint32_t *pack;
    volatile const uint32_t *table;
    uint32_t prod;
    uint32_t idx;
    uint32_t quot;
    uint32_t denom;

    if (st[496] == 0u)                                  /* .lst +0x8..+0xc: b[0x38B0+496]==0 → epilogue */
        return;

    prod = *(volatile uint32_t *)(uintptr_t)(0x38B0u + 484u); /* .lst +0xe: [0x38B0+484] */
    prod *= 12000u;                                     /* .lst +0x12..+0x16: r2 = r1 * 0x2EE0 */
    idx = 0u;                                           /* .lst +0x18 */
    table = (volatile const uint32_t *)(uintptr_t)0x1E38CA8u; /* .lst +0x1a: 16×u32 table */
    /* .lst +0x20: r4 = 32509 (0x7EFD) — clamp for (quot-257) */
    for (;;) {
        denom = *table++;                               /* .lst +0x24: r5 = [r3 ++= 4] */
        quot = prod / denom;                            /* .lst +0x28: r5 = r2 / r5 (u) */
        if ((int32_t)(quot - 257u) <= 32509)            /* .lst +0x2c..+0x30: if (r5-257)<=r4 → store */
            break;
        idx += 1u;                                      /* .lst +0x34 */
        if (idx > 15u)                                  /* .lst +0x36: if (idx<=15) goto loop */
            break;
    }

    pack = (volatile uint32_t *)(uintptr_t)0x1E0500u;   /* .lst +0x3e */
    pack[1] = *(volatile uint32_t *)(uintptr_t)(0x38B0u + 500u); /* .lst +0x3a/+0x44 */
    pack[2] = quot;                                     /* .lst +0x46: [pack+8]=quot */
    pack[0] = (idx << 4) | 5121u;                       /* .lst +0x48..+0x50: (idx<<4)|0x1401 */
}

/* Device-side NON_MATCHING draft of FUN_01e09c90 (Gate A stock_size=26 AUTHORITATIVE
 * @ VA 0x1E09C90 / stock_va 31497360). Ring gate: bump [0x3CB0+52] via REUSE
 * tk5_settime_slot_bump @0x1E09C84, compare to cap [0x3CB0+48]; return 1 if equal else 0.
 * Helper (next-insn AUTHORITATIVE): +0xc bare call rel −26 → 0x1E09C90+0xc+2-26 = 0x1E09C84.
 * CFG: q32s-out/matching/disasm/FUN_01e09c90.lst — closed {pc} @+0x18; nbytes=26.
 * Soft-only; INCLUDE_ASM keep; units.json kind not flipped. */
uint32_t tk5_settime_slot_ring_gate(void)              /* .lst → VA 0x1E09C90 */
{
    volatile uint32_t *arena = (volatile uint32_t *)(uintptr_t)0x3CB0u;
    uint32_t cap;
    uint32_t bumped;

    cap = arena[12];                                    /* .lst +0x8: r2 = [r0+48] */
    bumped = tk5_settime_slot_bump(arena[13]);          /* .lst +0xa/+0xc → bump @0x1E09C84 */
    if (bumped == cap)                                  /* .lst +0xe..+0x12: r1=r0; if (r1==r2) */
        return 1u;                                      /* .lst +0x10: r0=1; fall to {pc} */
    return 0u;                                          /* .lst +0x16: r0=0; +0x18 {pc} */
}

/* Device-side NON_MATCHING readable draft of stock FUN_01e09caa (Gate A stock_size=56
 * AUTHORITATIVE @ VA 0x1E09CAA / stock_va 31497386). Sibling of tk5_settime_slot_store12
 * but ring counter at [0x3CB0+52] (≠ +48). CFG: q32s-out/matching/disasm/FUN_01e09caa.lst
 * — byte-match side stays INCLUDE_ASM (asm/FUN_01e09caa.s, report identical 56/56).
 * Helpers (next-insn / ROM AUTHORITATIVE):
 * - +0x4 bare −32 → VA 0x1E09C90 = tk5_settime_slot_ring_gate (REUSE deepened)
 * - +0x12 bare −58 → VA 0x1E09C84 = tk5_settime_slot_bump (REUSE)
 * - +0x2a 97 f3 listing dec 3133964 → next+dec VA 0x2106EE4 ROM (= sibling rom_copy12;
 *   angle :2fd23a is entry-relative display of same target — not 0x1E00000+angle)
 * Tail +0x2e..+0x36: load cap/idx + compare; +0x36 `60 fb` overlaps FUN_01e09ce0
 * @0x1E09CE0 (size 14) watermark — outside Gate A, unmodeled. */
uint32_t tk5_settime_slot_store12_ring(void *src) /* r0=src; .lst +0x2: r3=r0 */
{
    volatile uint32_t *arena = (volatile uint32_t *)(uintptr_t)0x3CB0u;
    uint32_t gate;
    uint32_t idx;
    void *dest;

    gate = tk5_settime_slot_ring_gate();               /* .lst +0x4 → 0x1E09C90 */
    if (gate != 0u)                                    /* .lst +0x6: nonzero → early out */
        return gate;

    idx = arena[13];                                   /* .lst +0xe/+0x10: [r4+52] old idx */
    arena[13] = tk5_settime_slot_bump(idx);            /* .lst +0x12 call; +0x14: [r4+52]=r0 */

    /* .lst +0x16..+0x22: dest = 0x4890 + old*12 + 224; r0=dest (≠ sibling r1=dest) */
    dest = (void *)(uintptr_t)(0x4890u + idx * 12u + 224u);
    /* .lst +0x26 r2=12; +0x28 r1=r3(src); +0x2a ROM — soft declare (src,dest,len) */
    tk5_settime_rom_copy12(src, dest, 12u);            /* → ROM @0x2106EE4 */

    /* .lst +0x2e..+0x32: r0=[+48] cap; r1=[+52] idx; if (idx>=cap) goto +0x40.
     * +0x36 `60 fb` overlaps FUN_01e09ce0 @0x1E09CE0 watermark — unmodeled. */
    return arena[13];                                  /* Gate-A-visible: bumped idx */
}

/* Device-side NON_MATCHING draft of FUN_01e0a340 (Gate A stock_size=24 AUTHORITATIVE
 * @ VA 0x1E0A340 / stock_va 31499072). Fully inline zero-call rts: if (idx>7) return 7;
 * else [0x3CB0+(idx<<2)+288]=val; return 0. Live-ins: r1=val, r2=idx (r0 set then
 * overwritten). CFG: q32s-out/matching/disasm/FUN_01e0a340.lst — closed rts @+0x16;
 * nbytes=24. Soft-only; INCLUDE_ASM keep; units.json kind not flipped. */
uint32_t tk5_settime_slot_store_a340(uint32_t val, uint32_t idx)
{
    if (idx > 7u)                                       /* .lst +0x2: if (r2 > 7) → +0x16 */
        return 7u;                                      /* .lst +0x0: r0=7; +0x16 rts */
    /* .lst +0x6..+0x10: r0=r2<<2; r2=0x3CB0; r0+=r2; [r0+288]=r1 */
    *(volatile uint32_t *)(uintptr_t)(0x3CB0u + (idx << 2) + 288u) = val;
    return 0u;                                          /* .lst +0x14: r0=0; +0x16 rts */
}

/* Device-side NON_MATCHING draft of FUN_01e0a33e (Gate A stock_size=26 AUTHORITATIVE
 * @ VA 0x1E0A33E / stock_va 31499070). Sibling of a340 (≠merge): fully inline zero-call
 * rts; if (idx>7) return 7; else [0x3CB0+(idx<<2)+288]=val; return 0. Live-ins: r0=idx,
 * r1=val (r2=r0 then r0 overwritten). CFG: q32s-out/matching/disasm/FUN_01e0a33e.lst —
 * closed rts @+0x18; nbytes=26. Soft-only; INCLUDE_ASM keep; units.json kind not flipped. */
uint32_t tk5_settime_slot_store_a33e(uint32_t idx, uint32_t val)
{
    if (idx > 7u)                                       /* .lst +0x4: if (r2 > 7) → +0x18 */
        return 7u;                                      /* .lst +0x2: r0=7; +0x18 rts */
    /* .lst +0x0: r2=r0; +0x8..+0x12: r0=r2<<2; r2=0x3CB0; r0+=r2; [r0+288]=r1 */
    *(volatile uint32_t *)(uintptr_t)(0x3CB0u + (idx << 2) + 288u) = val;
    return 0u;                                          /* .lst +0x16: r0=0; +0x18 rts */
}

/* Device-side NON_MATCHING draft of FUN_01e09204 (Gate A stock_size=28 AUTHORITATIVE
 * @ VA 0x1E09204 / stock_va 31494660). Fully inline zero-call rts: load one word from
 * [0x253C+552], then copy it into 20 consecutive word slots [0x253C+560 + i] for
 * i=0,4,...,76 (r2!=80). No live-ins. CFG: q32s-out/matching/disasm/FUN_01e09204.lst —
 * closed rts @+0x1a; nbytes=28. Soft-only; INCLUDE_ASM keep; units.json kind not flipped. */
void tk5_settime_half_fill_9204(void)
{
    uint32_t v;
    uint32_t i;

    /* .lst +0x0: r0=0x253C; +0x6: r1=[r0+552] → absolute [0x253C+552] */
    v = *(volatile uint32_t *)(uintptr_t)(0x253Cu + 552u);
    /* .lst +0xa: r2=0; +0xc goto +0x16; body +0xe..+0x14; test +0x16 */
    for (i = 0u; i != 80u; i += 4u) {
        /* .lst +0xe: r3=r2+r0; +0x10: [r3+560]=r1 → [0x253C+i+560]=v */
        *(volatile uint32_t *)(uintptr_t)(0x253Cu + i + 560u) = v;
    }
    /* .lst +0x1a: rts */
}

/* Device-side NON_MATCHING draft of FUN_01e2c8dc (Gate A stock_size=32 AUTHORITATIVE
 * @ VA 0x1E2C8DC). Fully inline zero-call: max(v,23) unless v>517 then 517; store half
 * at absolute 0x10CC; return stored value. Soft-only; INCLUDE_ASM keep. */
uint32_t tk5_settime_half_clamp_store_c8dc(uint32_t v)
{
    uint32_t hi;
    uint32_t out;

    hi = v; /* .lst +0x0: r2=r0 */
    if (!(v > 23u)) /* .lst +0x2: if (r0 > 23) goto +0x8 */
        hi = 23u; /* .lst +0x6: r2=23 */
    out = 517u; /* .lst +0x8: r1=517 */
    if (!(v > 517u)) /* .lst +0xc: if (r0 > 517) goto +0x14 */
        out = hi; /* .lst +0x12: r1=r2 */
    *(volatile uint16_t *)(uintptr_t)0x10CCu = (uint16_t)out; /* .lst +0x14..+0x1a */
    return out; /* .lst +0x1c: r0=r1; +0x1e rts */
}
