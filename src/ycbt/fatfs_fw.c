/* NON_MATCHING — FatFS paths from app.bin strings.
 *
 * Cite-only deepening (2026-12-14):
 * - USERLOG/USERSLEEP paths; 0x0208 FatFS journal ≠ ADV (fatfs_fw.h / getdevicelog).
 * - Flash vehicle = packer-valid CDN UFW (BOOT-PATH.md), not smoke ELF.
 */
#include "fatfs_fw.h"

#include <string.h>

const tk5_fatfs_path_t TK5_FATFS_PATHS[] = {
    { "USERIF",      "mnt/sdfile/app/USERIF",               -1 },
    { "USERSLEEP",   "mnt/sdfile/app/USERSLEEP",             5 }, /* FUN_01e048f4 */
    { "USERBP",      "mnt/sdfile/EXT_RESERVED/USERBP",       2 },
    { "USERLOG",     "mnt/sdfile/EXT_RESERVED/USERLOG",     -1 },
    { "USERSPORT",   "mnt/sdfile/EXT_RESERVED/USERSPORT",    4 },
    { "RESET",       "mnt/sdfile/EXT_RESERVED/RESET",       -1 },
    { "SLEEPBACKUP", "mnt/sdfile/EXT_RESERVED/SLEEPBACKUP", -1 },
    { "POWER",       "mnt/sdfile/EXT_RESERVED/POWER",       -1 },
    { "BODY",        "mnt/sdfile/EXT_RESERVED/BODY",         8 },
    { "config.dat",  "mnt/sdfile/res/config.dat",           -1 },
    { "exif",        "mnt/sdfile/app/exif",                 -1 },
    { "md5.bin",     "mnt/sdfile/res/md5.bin",              -1 },
    { "p11_code",    "mnt/sdfile/res/p11_code.bin",         -1 },
    { "cfg_tool",    "mnt/sdfile/app/cfg_tool.bin",         -1 },
    { "btif",        "mnt/sdfile/app/btif",                 -1 },
};

const size_t TK5_FATFS_PATH_COUNT =
    sizeof(TK5_FATFS_PATHS) / sizeof(TK5_FATFS_PATHS[0]);

const tk5_fatfs_path_t *tk5_fatfs_lookup(const char *name)
{
    size_t i;

    if (name == 0)
        return 0;
    for (i = 0; i < TK5_FATFS_PATH_COUNT; i++) {
        if (strcmp(TK5_FATFS_PATHS[i].name, name) == 0)
            return &TK5_FATFS_PATHS[i];
    }
    return 0;
}

/* Device-side draft of FUN_01e044b0 (Gate A 24B prologue).
 * .lst: slot-=1; if slot>7 fail; tbb dispatch. Case arms live outside
 * Gate A nbytes — INCLUDE_ASM owns flash; this is demux gate only. */
int tk5_fatfs_history_slot_ok(int slot)
{
    int idx = slot - 1;

    if (idx < 0 || idx > 7)
        return 0; /* .lst if (r0 > 7) fail path */
    return 1;
}

const tk5_fatfs_path_t *tk5_fatfs_history_by_slot(int slot)
{
    size_t i;

    if (!tk5_fatfs_history_slot_ok(slot))
        return 0;
    for (i = 0; i < TK5_FATFS_PATH_COUNT; i++) {
        if (TK5_FATFS_PATHS[i].history_slot == slot)
            return &TK5_FATFS_PATHS[i];
    }
    return 0;
}

/* Device-side draft of FUN_01e04474 (Gate A 60B) — CRC32 (poly 0xEDB88320).
 * .lst: seed = seed_ptr ? ~*seed_ptr : ~0; for each byte bit-reflect CRC; return ~crc.
 * INCLUDE_ASM keep. */
uint32_t tk5_fatfs_crc32(const uint8_t *buf, uint32_t len, const uint32_t *seed_ptr)
{
    uint32_t crc;
    uint32_t i;
    int bit;

    crc = (seed_ptr == 0) ? 0xffffffffu : ~(*seed_ptr); /* .lst 0x2–0xa */
    for (i = 0; i < len; i++) {
        crc ^= buf[i];
        for (bit = 0; bit < 8; bit++) {
            if (crc & 1u)
                crc = (crc >> 1) ^ 0xedb88320u;
            else
                crc >>= 1;
        }
    }
    return ~crc; /* .lst 0x38 */
}

/* Device-side draft of FUN_01e04446 (Gate A 46B) — FatFS lock + xfer + unlock.
 * .lst: lock [0x3CB0+132]; call ROM xfer(r1.l, r0, r2.l); unlock; return status.
 * Callees declare-only. INCLUDE_ASM keep. */
extern uint32_t tk5_fatfs_lock(uint32_t *slot);   /* .lst call @+0x14 */
extern uint32_t tk5_fatfs_unlock(uint32_t *slot); /* .lst call @+0x28 */
extern uint32_t tk5_fatfs_xfer(uint32_t a0, uint32_t a1, uint32_t a2); /* @+0x1c */

uint32_t tk5_fatfs_locked_xfer(uint32_t a0, uint32_t a1, uint32_t a2)
{
    volatile uint32_t *base = (volatile uint32_t *)(uintptr_t)0x3cb0u;
    uint32_t st;

    (void)tk5_fatfs_lock((uint32_t *)(uintptr_t)&base[132 / 4]);
    st = tk5_fatfs_xfer(a1 & 0xffffu, a0, a2 & 0xffffu); /* .lst r0=r5.l r1=r6 r2=r4.l */
    (void)tk5_fatfs_unlock((uint32_t *)(uintptr_t)&base[132 / 4]);
    return st;
}

/* Device-side draft of FUN_01e04164 (Gate A 40B) — sibling locked op @0x3CB0+132.
 * WAVE60: mounted → FUN_01e04164(0x22, 0x2b24, 8). Tail unlock is outside Gate A
 * (goto after pop) — declare-only via tk5_fatfs_unlock; INCLUDE_ASM keep. */
uint32_t tk5_fatfs_locked_op(uint32_t a0, uint32_t a1, uint32_t a2)
{
    volatile uint32_t *base = (volatile uint32_t *)(uintptr_t)0x3cb0u;
    uint32_t *slot = (uint32_t *)(uintptr_t)&base[132 / 4]; /* .lst [r7+132] */
    uint32_t st;

    (void)tk5_fatfs_lock(slot);                              /* .lst 0x12–0x14 */
    st = tk5_fatfs_xfer(a0 & 0xffffu, a1, a2 & 0xffffu);     /* .lst 0x16–0x1c */
    (void)slot;                                              /* .lst 0x20 reload */
    (void)tk5_fatfs_unlock(slot);                            /* tail goto outside Gate A */
    return st;
}

/* Declare-only: WAVE62 FUN_01e01f10(table[bank], mask&masktab). */
uint32_t tk5_fatfs_flash_mark_apply(uint32_t dest, uint32_t mask);

/* Device-side draft of FUN_01e023bc (Gate A 40) — bank∈1..3 flash mark.
 * .lst: bank-1∈0..2; load ptrtab@0x1E390A0 + masktab@0x1E39094; call apply; ret 1.
 * INCLUDE_ASM keep. */
uint32_t tk5_fatfs_flash_mark_bank(uint32_t bank, uint32_t mask)
{
    uint32_t idx = bank - 1u;                                /* .lst r2 = r0 + -1 */
    const uint32_t *ptrtab = (const uint32_t *)(uintptr_t)0x1E390A0u;
    const uint32_t *masktab = (const uint32_t *)(uintptr_t)0x1E39094u;
    uint32_t dest;
    uint32_t m;

    if (idx > 2u)                                            /* .lst if (r2 > 2) */
        return 0u;
    dest = ptrtab[idx];                                      /* .lst [r0+r2<<2] */
    m = mask & masktab[idx];                                 /* .lst r1 &= [r3+r2<<2] */
    (void)tk5_fatfs_flash_mark_apply(dest, m);               /* .lst call rel */
    return 1u;
}

/* Declare-only helper called by FUN_01e024f2 (.lst call rel −306). */
uint32_t tk5_fatfs_mode_mask_apply(uint32_t unused_r0, uint32_t mask);

/* Device-side draft of FUN_01e024f2 (Gate A 40) — state mode → flash mask.
 * .lst: b[0x38B0+40]==16 → bit12; ==1 → 0x100; else 0; call apply; return mask.
 * INCLUDE_ASM keep. */
uint32_t tk5_fatfs_mode_mask_from_state(void)
{
    volatile uint8_t *st = (volatile uint8_t *)(uintptr_t)0x38B0u;
    uint8_t mode = st[40];                                   /* .lst b[r1+40] */
    uint32_t bit12 = (mode == 16u) ? 1u : 0u;                /* .lst r2 */
    uint32_t mask;

    bit12 <<= 12;                                            /* .lst r2 << 12 */
    mask = 0x100u;                                           /* .lst r4 = 256 */
    if (mode != 1u)                                          /* .lst if (r1 == 1) keep */
        mask = bit12;
    (void)tk5_fatfs_mode_mask_apply(0u, mask);               /* .lst call; r0 junk */
    return mask;
}

/* Declare-only helper @ VA 0x1E2AE56 (call rel −1344 from FUN_01e2b396; no units.json
 * row — outside Gate A → declare-only forever). ABI not pinned by .lst; modeled as
 * in-place pair rewrite keyed on the shift count. */
extern void tk5_fatfs_clz_shift_pair(uint32_t *obj, uint32_t count);

/* Portable mirror of the q32s clz instruction (.lst +0xa / +0x10): count leading zero bits.
 * ISA semantics for v==0 not pinned by .lst; convention here: return 32. */
static int tk5_fatfs_clz32(uint32_t v)
{
    uint32_t mask = 0x80000000u;
    int n = 0;

    while (n < 32 && (v & mask) == 0u) {
        n++;
        mask >>= 1;
    }
    return n; /* v==0 → 32 */
}

/* Device-side draft of FUN_01e2b396 (Gate A 44) — clz normalize leaf.
 * .lst: r4=obj; hi=[obj+4] (+0x4); lo=[obj+0] (+0x6); if hi!=0 → r5=clz(hi) (+0xa),
 * else r2=clz(lo), r5=r2|32 (+0x10..+0x14); r2=r5−11 (+0x18); call helper rel −1344
 * → VA 0x1E2AE56 (+0x1c, declare-only, no units.json row); [obj+4]=r1 (+0x20);
 * r1=12−r5 (+0x22); [obj+0]=r0 (+0x26); return r0=12−r5 (+0x28).
 * Matching-C unrealistic → NON_MATCHING; INCLUDE_ASM keep; units.json kind unchanged. */
uint32_t tk5_fatfs_clz_normalize(uint32_t *obj)
{
    uint32_t lo = obj[0];                                  /* .lst +0x6 r0=[r4+0] */
    uint32_t hi = obj[1];                                  /* .lst +0x4 r1=[r4+4] */
    uint32_t nz;

    if (hi != 0u)                                          /* .lst +0x8 */
        nz = (uint32_t)tk5_fatfs_clz32(hi);                /* .lst +0xa r5=clz(r1) */
    else
        nz = (uint32_t)tk5_fatfs_clz32(lo) | 32u;          /* .lst +0x10..+0x14 r5=r2|32 */

    tk5_fatfs_clz_shift_pair(obj, nz - 11u);               /* .lst +0x18 r2=r5−11; +0x1c call rel −1344 */
    return 12u - nz;                                       /* .lst +0x22/+0x28 r0=12−r5 */
}

/* Device-side draft of FUN_01e2b8fa (Gate A 44) — sibling of 2b396; same helper @0x1E2AE56.
 * .lst call rel −2724 → VA 0x1E2AE56 (identical target; declare-only).
 * INCLUDE_ASM keep; units.json not flipped. */
uint32_t tk5_fatfs_clz_normalize_b(uint32_t *obj)
{
    uint32_t lo = obj[0];                                  /* .lst +0x6 */
    uint32_t hi = obj[1];                                  /* .lst +0x4 */
    uint32_t nz;

    if (hi != 0u)                                          /* .lst +0x8 */
        nz = (uint32_t)tk5_fatfs_clz32(hi);                /* .lst +0xa */
    else
        nz = (uint32_t)tk5_fatfs_clz32(lo) | 32u;          /* .lst +0x10..+0x14 */

    tk5_fatfs_clz_shift_pair(obj, nz - 11u);               /* .lst +0x18/+0x1c call rel −2724 */
    return 12u - nz;                                       /* .lst +0x22/+0x28 */
}

/* Device-side draft of FUN_01e2a9d2 (Gate A 44) — copy bytes until NUL, then zero-fill rest.
 * .lst: if n==0 ret; copy while n and *src; on NUL pad remaining with 0.
 * INCLUDE_ASM keep; units.json not flipped. */
void tk5_fatfs_strncpy_zeropad(uint8_t *dst, const uint8_t *src, uint32_t n)
{
    uint8_t b;

    if (n == 0u)                                             /* .lst +0x8 if (r2 == 0) */
        return;
    do {
        b = *src++;                                          /* .lst +0xc post-inc load */
        *dst++ = b;                                          /* .lst +0x12 post-inc store */
        n--;                                                 /* .lst +0x16 */
        if (n == 0u)                                         /* .lst +0x1a if remaining was 1 */
            return;
        if (b == 0u)                                         /* .lst +0x1e if NUL → pad */
            break;
    } while (1);
    while (n != 0u) {                                        /* .lst +0x22..0x28 zero pad */
        *dst++ = 0u;
        n--;
    }
}

/* FUN_01e2ae76 deepened as tk5_fatfs_pair_ieee76 (see below). Prior soft alias
 * tk5_fatfs_ieee_funnel collapsed — same VA; callers pass b=0 (r1=0 at call). */

/* Device-side draft of FUN_01e2bd58 (Gate A 44) — u32→IEEE-ish hi leaf.
 * .lst: if r0==0 → (r0,r1)=(0,0), ret (+0x02/+0x26..+0x2a); else r1=clz(r0)
 * (+0x04), r4=r1^31 (+0x08), r2=52−r4 (+0x0c), r1=0 (+0x10), call rel −3832 →
 * VA 0x1E2AE76 = FUN_01e2ae76 (+0x12, declare-only); then hi(r1)^=1<<20
 * (+0x16), hi += r4<<20 (+0x18..+0x1a), hi += 0x3FF00000 literal (+0x1c..+0x22);
 * ret pair via r0/r1 (+0x24). Matching-C unrealistic → NON_MATCHING;
 * INCLUDE_ASM keep; units.json kind not flipped. */
void tk5_fatfs_u32_to_ieee_hi(uint32_t v, uint32_t *lo_out, uint32_t *hi_out)
{
    uint32_t lo;
    uint32_t hi;

    if (v == 0u) {                                          /* .lst +0x02 if (r0==0) */
        *lo_out = 0u;                                       /* .lst +0x26 r0=0 */
        *hi_out = 0u;                                       /* .lst +0x28 r1=0 */
        return;                                             /* .lst +0x2a {pc,r4}=[sp++] */
    }

    uint32_t nz  = (uint32_t)tk5_fatfs_clz32(v);            /* .lst +0x04 r1=clz(r0) */
    uint32_t msb = nz ^ 31u;                                /* .lst +0x08 r4=r1^31 */
    uint32_t cnt = 52u - msb;                               /* .lst +0x0c r2=52−r4 */

    tk5_fatfs_pair_ieee76(v, 0u, cnt, &lo, &hi);            /* .lst +0x10..+0x12: r1=0; call → VA 0x1E2AE76 REUSE deepened */

    hi ^= (1u << 20);                                       /* .lst +0x16 r1^=1048576 */
    hi += (msb << 20);                                      /* .lst +0x18..+0x1a r2=r4<<20; r1+=r2 */
    hi += 0x3FF00000u;                                      /* .lst +0x1c..+0x22 r2=0x3FF00000 (literal); r1+=r2 */

    *lo_out = lo;                                           /* .lst +0x24 ret pair via r0/r1 */
    *hi_out = hi;
}

/* Device-side draft of FUN_01e2b5c8 (Gate A 58) — signed i32→IEEE-ish hi leaf.
 * Sibling of tk5_fatfs_u32_to_ieee_hi: adds signed abs (sign=r4>>31;
 * abs=(r4+sign)^sign, .lst +0x06..+0x0a) before the funnel, and restores
 * the sign bit into hi at the end (+0x2c r2=r4&0x80000000; +0x30 r1|=r2).
 * if r4==0 → (r0,r1)=(0,0), ret (+0x04/+0x34..+0x38); else msb=clz(abs)^31
 * (+0x0c..+0x10), cnt=52−msb (+0x14), r1=0 (+0x18), call rel −1904 →
 * VA 0x1E2AE76 = FUN_01e2ae76 (+0x1a, declare-only reuse of
 * tk5_fatfs_ieee_funnel; NOT base+rel — next-insn PC-relative AUTHORITATIVE,
 * same VA as 2bd58/2acd4); then hi^=1<<20 (+0x1e), hi+=msb<<20 (+0x20..+0x22),
 * hi+=0x3FF00000 literal (+0x24..+0x2a), hi|=sign bit (+0x2c..+0x30);
 * ret pair via r0/r1 (+0x32). Matching-C unrealistic → NON_MATCHING;
 * INCLUDE_ASM keep; units.json kind not flipped. */
void tk5_fatfs_i32_to_ieee64(int32_t v, uint32_t *lo_out, uint32_t *hi_out)
{
    uint32_t r4   = (uint32_t)v;                             /* .lst +0x02 r4=r0 */
    uint32_t lo;
    uint32_t hi;

    if ((int32_t)r4 == 0) {                                   /* .lst +0x04 if (r4==0) */
        *lo_out = 0u;                                         /* .lst +0x34 r0=0 */
        *hi_out = 0u;                                         /* .lst +0x36 r1=0 */
        return;                                               /* .lst +0x38 ret */
    }

    uint32_t sign = (uint32_t)((int32_t)r4 >> 31);            /* .lst +0x06 r0=r4>>>31 (arith) */
    uint32_t abs  = ((r4 + sign) ^ sign);                     /* .lst +0x08 r1=r4+r0; +0x0a r0^=r1 */
    uint32_t nz   = (uint32_t)tk5_fatfs_clz32(abs);           /* .lst +0x0c r1=clz(r0) */
    uint32_t msb  = nz ^ 31u;                                 /* .lst +0x10 r5=r1^31 */
    uint32_t cnt  = 52u - msb;                                /* .lst +0x14 r2=52−r5 */

    tk5_fatfs_pair_ieee76(abs, 0u, cnt, &lo, &hi);            /* .lst +0x18 r1=0; +0x1a → VA 0x1E2AE76 REUSE deepened */

    hi ^= (1u << 20);                                         /* .lst +0x1e r1^=1048576 */
    hi += (msb << 20);                                        /* .lst +0x20..+0x22 r2=r5<<20; r1+=r2 */
    hi += 0x3FF00000u;                                        /* .lst +0x24..+0x2a r2=0x3FF00000 (lit); r1+=r2 */
    hi |= (r4 & 0x80000000u);                                 /* .lst +0x2c..+0x30 r2=r4&0x80000000; r1|=r2 — restore sign into hi */

    *lo_out = lo;                                             /* .lst +0x32 ret pair via r0/r1 */
    *hi_out = hi;
}

/* Declare-only ROM compare @ next-insn+2992344 → VA 0x2106EEC (outside app). */
extern int tk5_fatfs_slot_cmp6(const void *key, const void *slot, uint32_t n);

/* Device-side draft of FUN_01e2c5fe (Gate A 44) — walk 24 B slots @0x22A8 for key match + flag.
 * .lst: r6=0x22A8; r5=key; r4=cursor; loop call cmp6(key,slot,6); on equal and ([slot+12]&0x20000000)
 * return slot; else cursor+=24 while cursor < base+24; else return 0.
 * INCLUDE_ASM keep; units.json not flipped. */
void *tk5_fatfs_slot_find_flag(const void *key)
{
    uint8_t *base = (uint8_t *)(uintptr_t)0x22A8u;          /* .lst +0x2 r6 */
    uint8_t *end  = base + 24u;                             /* .lst +0x20 end = r6+24 */
    uint8_t *slot = base;                                   /* .lst +0xa r4=r6 */

    for (; slot < end; slot += 24u) {                       /* .lst +0x1e..+0x22 */
        if (tk5_fatfs_slot_cmp6(key, slot, 6u) != 0)        /* .lst +0xc..+0x16 */
            continue;                                       /* .lst +0x16 fail → advance */
        if ((*(volatile uint32_t *)(uintptr_t)(slot + 12u) &
             0x20000000u) != 0u)                            /* .lst +0x18/+0x1a */
            return slot;                                    /* .lst +0x28 r0=r4 */
    }
    return 0;                                               /* .lst +0x26 r4=0 */
}

/* Device-side NON_MATCHING draft of FUN_01e2bfd2 (Gate A stock_size=28 AUTHORITATIVE) —
 * fatfs half_probe leaf; soft-only, fully inline closed CFG (zero helpers, size rule honored).
 * INCLUDE_ASM keeps asm/FUN_01e2bfd2.s owning flash (report.json identical 28/28, kind=asm);
 * units.json kind NOT flipped. Deepens the EXISTING declare-only symbol in-place — no second
 * alias; caller tk5_fatfs_slot_find_by_half @+0x16 keeps `== 0` test untouched (next-insn
 * PC-relative AUTHORITATIVE: 0x1E2C00E+0x18+2−86 = 0x1E2BFD2, printf-verified).
 * Stale-comment fix: a units.json row DOES exist for this VA (stock_size=28) — the previous
 * "no units rows" note was wrong. Sibling half_open @0x1E2BFEE was declare-only when this bite
 * landed; it is deepened in-place further down this file (FUN_01e2bfee draft, stock_size=32). .lst (q32s-out/matching/disasm/FUN_01e2bfd2.lst, nbytes=28) branch targets
 * cross-check: +0x2 if(r1==0)→+0x10; +0xa if(r1!=r0)→+0x14 (skip extra deref); +0xe goto→+0x12;
 * +0x16 if(r1!=0)→+0x1a. Retval: live r0 is 0/1 — kept as void* per existing signature
 * (caller ==0). */
void *tk5_fatfs_half_probe(void *stk)
{
    uint32_t *w = (uint32_t *)stk;
    uint32_t r1;

    if (*w == 0u) {                                        /* .lst +0x0/+0x2: r1=[r0+0]; if(r1==0) */
        r1 = w[2];                                         /* .lst +0x10/+0x12: r1=r0+8 (address arith); r1=[r1+0] — word at stk+8 */
    } else {
        r1 = *(uint32_t *)(uintptr_t)w[1];                 /* .lst +0x4/+0x6: r1=[r0+4] (ptr); r1=[r1+0] — [[stk+4]] */
        if (r1 == w[2])                                    /* .lst +0x8/+0xa: r0=[r0+8]; if(r1!=r0) skip extra deref */
            r1 = *(uint32_t *)(uintptr_t)r1;               /* .lst +0xe→+0x12: equal → one more deref r1=[r1] */
    }
    return (r1 != 0u) ? (void *)(uintptr_t)1u : 0;         /* .lst +0x14..+0x1a: r0=1; if(r1!=0) goto ret; r0=0; rts */
}

/* Device-side NON_MATCHING draft of FUN_01e2bfee (Gate A stock_size=32 AUTHORITATIVE) —
 * fatfs half_open leaf; soft-only, fully inline closed CFG (zero helpers, size rule honored).
 * INCLUDE_ASM keeps asm/FUN_01e2bfee.s owning flash (report.json identical 32/32, kind=asm);
 * units.json kind NOT flipped. Deepens the EXISTING declare-only symbol in-place — no second
 * alias; caller tk5_fatfs_slot_find_by_half @+0x1c..+0x1e bare call untouched (next-insn
 * PC-relative AUTHORITATIVE: 0x1E2C00E+0x1e+2−64 = 0x1E2BFEE, printf-verified; see promote doc).
 * .lst (q32s-out/matching/disasm/FUN_01e2bfee.lst, nbytes=32): +0x0 r1=[r0]; +0x2 if(r1==0)→+0x16;
 * else +0x4 r1=[r0+4] (ptr), +0x6 r1=[r1] ([[stk+4]]), +0x8 r2=[r0+8], +0xa if(r1!=r2)→+0x12,
 * equal → +0xe [r0+4]=r1 (store back) and +0x10 r1=[r1] (one more deref); +0x12 always
 * [r0+8]=r1; +0x16 [r0+0]=1, +0x1a r1=[r0+8]; +0x1c r0=r1; +0x1e rts. Retval: live r0 = r1
 * object ptr — kept as void* per existing signature (caller 2c00e uses it as found object). */
void *tk5_fatfs_half_open(void *stk)
{
    uint32_t *w = (uint32_t *)stk;
    uint32_t r1;

    if (*w == 0u) {                                        /* .lst +0x0/+0x2: r1=[r0+0]; if(r1==0) */
        w[0] = 1u;                                         /* .lst +0x16: [r0+0]=1 */
        r1 = w[2];                                         /* .lst +0x1a: r1=[r0+8] — word at stk+8 */
    } else {
        r1 = *(uint32_t *)(uintptr_t)w[1];                 /* .lst +0x4/+0x6: [[stk+4]] */
        if (r1 == w[2]) {                                  /* .lst +0xa: cmp to [stk+8]; equal → below */
            w[1] = r1;                                     /* .lst +0xe: [r0+4]=r1 store-back */
            r1 = *(uint32_t *)(uintptr_t)r1;               /* .lst +0x10: one more deref r1=[r1] */
        }
        w[2] = r1;                                         /* .lst +0x12: always [r0+8]=r1 on this path */
    }
    return (void *)(uintptr_t)r1;                          /* .lst +0x1c/+0x1e: r0=r1; rts — void* per signature */
}

/* Device-side NON_MATCHING draft of FUN_01e2c00e (Gate A 46) — find object whose h[+4] == half_key.
 * .lst: r3=key; r0=0x1FC0; build {0, 0x1FC0, *[0x1FC0]} on stack; loop probe→open;
 * match h[ret+4]==key else retry; probe fail → 0. INCLUDE_ASM keep; units.json not flipped. */
void *tk5_fatfs_slot_find_by_half(uint32_t half_key)
{
    uint32_t stk[3];
    void *base = (void *)(uintptr_t)0x1FC0u;                /* .lst +0x6 r0=0x1FC0 */
    void *got;

    for (;;) {
        stk[0] = 0u;                                        /* .lst +0xe/+0x10 */
        stk[1] = (uint32_t)(uintptr_t)base;                 /* .lst +0x12 */
        stk[2] = *(volatile uint32_t *)base;                /* .lst +0xc/+0x14 */
        if (tk5_fatfs_half_probe(stk) == 0)                 /* .lst +0x16..+0x1a */
            return 0;                                       /* .lst +0x28 */
        got = tk5_fatfs_half_open(stk);                     /* .lst +0x1c..+0x1e */
        if ((uint32_t)*(volatile uint16_t *)((uint8_t *)got + 4u) ==
            half_key)                                       /* .lst +0x20..+0x22 */
            return got;                                     /* .lst +0x26 → ret r0 */
        /* .lst +0x22 miss → back to +0x16 */
    }
}

/* Declare-only helpers for FUN_01e2ec64 (next-insn; bodies outside this Gate A);
 * copy e9aa precedent: half_copy_into DEEPENED in-place below. INCLUDE_ASM keep. */
extern void tk5_fatfs_half_scratch(void *stk);              /* VA 0x1E41A8A size 12 */
/* Device-side NON_MATCHING draft of FUN_01e2ea54 (Gate A stock_size=18 AUTHORITATIVE) —
 * fatfs half_copy leaf; fully inline closed CFG (zero calls), epilogue rts (+0x10).
 * Soft-only; INCLUDE_ASM owns flash (asm/FUN_01e2ea54.s, report.json identical 18/18);
 * units.json kind stays asm — not flipped. Deepens the EXISTING declare-only symbol in-place
 * (no second alias; caller 2ec64 +0x1e bare −560 keeps (stk, dst6) untouched — next-insn
 * PC-relative rule printf-verified: 0x1E2EC64+0x1e+2−560 = 0x1E2EA54; see promote doc).
 * .lst (q32s-out/matching/disasm/FUN_01e2ea54.lst, nbytes=18): r2=5 (+0x0); loop:
 * r3=b[r0++=1] (+0x2, load *stk into r3 and advance stk by 1 — MUST advance each iter,
 * e9bc ABSORB precedent); b[r1+r2]=r3 (+0x6, store at dst+r2); r2+=-1 (+0xa); if (r2!=-1)
 * goto +0x2 (+0xc) — 6 iterations writing indices 5..0 descending: dst[5]=stk[0], …,
 * dst[0]=stk[5]; rts (+0x10). Twin of tk5_fatfs_obj_pack_e9bc @0x1E2E9BC (r2=5) — siblings
 * 2e9aa/2e9bc NOT deepened again here. Retval: .lst never sets r0 after the stores and
 * caller discards — soft model stays void per existing signature. Byte-exact store sequence
 * → NON_MATCHING; zero helpers (size rule honored, fully inline). */
void tk5_fatfs_half_copy_into(void *stk, void *dst)
{
    uint8_t *o = (uint8_t *)stk;
    uint8_t *b = (uint8_t *)dst;
    uint32_t r2 = 5u;                                 /* .lst +0x0: r2=5 */

    do {
        b[r2] = *o++;                                 /* .lst +0x2/+0x6: r3=b[r0++=1]; b[r1+r2]=r3 — stk byte → dst[r2], stk advances 1 each iter (*o++) */
        r2 += -1u;                                    /* .lst +0xa: r2+=-1 (descend 5→0) */
    } while (r2 != (uint32_t)-1);                     /* .lst +0xc/+0x10: if (r2!=-1) goto +0x2 — exits after dst[0] written, then rts */
}
extern void *tk5_fatfs_rom_memset(void *dst, int c, uint32_t n); /* VA 0x2106EF0 ROM */

/* Device-side draft of FUN_01e2ec64 (Gate A 46) — find-by-half then fill dst or zero 6B.
 * .lst: r4=dst; r5=flag; call 2c00e(half); *flag=0; miss→memset(dst,0,6); hit→scratch+copy.
 * INCLUDE_ASM keep; units.json not flipped. */
void tk5_fatfs_half_find_fill6(uint32_t half_key, uint8_t *flag_out, void *dst6)
{
    uint8_t stk[2];
    void *got;

    got = tk5_fatfs_slot_find_by_half(half_key);            /* .lst +0x8 → 0x1E2C00E */
    *flag_out = 0u;                                         /* .lst +0xc/+0xe */
    if (got == 0) {                                         /* .lst +0x10 */
        (void)tk5_fatfs_rom_memset(dst6, 0, 6u);            /* .lst +0x22..+0x26 */
        return;                                             /* .lst +0x2a */
    }
    tk5_fatfs_half_scratch(stk);                            /* .lst +0x12..+0x16 */
    tk5_fatfs_half_copy_into(stk, dst6);                    /* .lst +0x1a..+0x1e */
}

/* Device-side draft of FUN_01e2c5d6 (Gate A stock_size=40 AUTHORITATIVE) — clear slots by nibble.
 * .lst: r1=[0x2350]; if r1==0 return; r2=0; r3=0; loop: r4=r1+r3; r5=h[r4+2]>>4;
 * if r5==arg → h[r1+r3]=0, h[r4+2]=0; r3+=4; if r3!=96 continue; epilogue.
 * Fully inline; INCLUDE_ASM keep; units.json not flipped. */
void tk5_fatfs_slot_clear_by_nibble(uint32_t nibble)
{
    volatile uint16_t *head;
    uint32_t off;

    head = *(volatile uint16_t *volatile *)(uintptr_t)0x2350u; /* .lst +0x2/+0x8: r1=[lit 0x2350] */
    if (head == 0)                                          /* .lst +0xa */
        return;                                             /* .lst +0x26 epilogue */
    for (off = 0u; off != 96u; off += 4u) {                 /* .lst +0xe r3=0; +0x20/+0x22 */
        volatile uint16_t *entry = (volatile uint16_t *)((uintptr_t)head + off); /* .lst +0x10 */
        uint32_t nib = ((uint32_t)entry[1]) >> 4;           /* .lst +0x12/+0x14: h[r4+2]>>4 */
        if (nib == nibble) {                                /* .lst +0x16 */
            entry[0] = 0u;                                  /* .lst +0x1a: h[r1+r3]=0 */
            entry[1] = 0u;                                  /* .lst +0x1e: h[r4+2]=0 */
        }
    }
}

/* Device-side draft of FUN_01e2ca72 (Gate A stock_size=42 AUTHORITATIVE) — mode flag set.
 * .lst: if mode==2 → code=2; elif mode==4 → code=0; elif mode==6 → code=1; else return;
 * else b[0x2208 + code*8 + 4]=1; call helper → VA 0x1E2CA0E. INCLUDE_ASM keep. */
extern void tk5_fatfs_mode_tail(void);

void tk5_fatfs_mode_flag_set(uint32_t mode)
{
    uint32_t code;

    if (mode == 2u)                                       /* .lst +0x2 */
        code = 2u;                                        /* .lst +0x12 */
    else if (mode == 4u)                                  /* .lst +0x6 */
        code = 0u;                                        /* .lst +0x16 */
    else if (mode == 6u) {                                /* .lst +0xa (neq → epilogue) */
        code = 1u;                                        /* .lst +0xe */
    } else {
        return;                                           /* .lst +0xa → +0x28 epilogue, no call */
    }
    {
        volatile uint8_t *p =
            (volatile uint8_t *)(uintptr_t)(0x2208u + (code << 3) + 4u); /* .lst +0x18..+0x24 */
        *p = 1u;
    }
    tk5_fatfs_mode_tail();                                /* .lst +0x26 → VA 0x1E2CA0E */
}

/* Device-side draft of FUN_01e2b662 (Gate A stock_size=40 AUTHORITATIVE) — u64 right shift.
 * .lst ABI: r0=lo, r1=hi, r2=sh. Fully inline. INCLUDE_ASM keep; units.json not flipped. */
uint32_t tk5_fatfs_u64_shr(uint32_t lo, uint32_t hi, uint32_t sh, uint32_t *hi_out)
{
    uint32_t r0 = lo;
    uint32_t r1 = hi;
    uint32_t r2 = sh;
    uint32_t r3;

    if ((r2 & 32u) != 0u) {                               /* .lst +0x0 */
        r0 = r1 >> (r2 - 32u);                            /* .lst +0x18/+0x1c */
        r2 = 0u;                                          /* .lst +0x20 */
        r1 = 0u;                                          /* .lst +0x22 */
    } else if (r2 == 0u) {                                /* .lst +0x4 */
        /* fall through to +0x24 with r0/r1 unchanged; r2 still 0 */
    } else {
        r0 >>= r2;                                        /* .lst +0x6 */
        r3 = 32u - r2;                                    /* .lst +0x8 */
        r3 = r1 << r3;                                    /* .lst +0xc */
        r0 |= r3;                                         /* .lst +0x10 */
        r1 >>= r2;                                        /* .lst +0x12 */
        r2 = 0u;                                          /* .lst +0x14 */
    }
    r0 |= r2;                                             /* .lst +0x24 */
    if (hi_out)
        *hi_out = r1;
    return r0;                                            /* .lst +0x26 rts */
}

/* Device-side NON_MATCHING draft of FUN_01e2ae76 (Gate A stock_size=38 AUTHORITATIVE) —
 * fully inline pair IEEE funnel; zero calls; rts @+0x24. Arity from .lst: r0=a, r1=b,
 * r2=count (no prologue saves). Outs model live r0/r1. INCLUDE_ASM keep.
 * Collapsed prior soft alias tk5_fatfs_ieee_funnel (same VA). */
void tk5_fatfs_pair_ieee76(uint32_t a, uint32_t b, uint32_t count,
                           uint32_t *lo_out, uint32_t *hi_out)
{
    uint32_t r0 = a;
    uint32_t r1 = b;

    if ((count & 32u) != 0u) {                          /* .lst +0x0: if ((r2 & 32) != 0) goto wide */
        r1 = r0 << (count - 32u);                       /* .lst +0x16..+0x1a */
        r0 = 0u;                                        /* .lst +0x1e */
    } else if (count != 0u) {                           /* .lst +0x4: if (r2==0) goto +0x24 */
        uint32_t t = 32u - count;                       /* .lst +0x8 */
        r1 = (r1 << count) | (r0 >> t);                 /* .lst +0x6..+0x10 */
        r0 <<= count;                                   /* .lst +0x12 */
    }
    /* .lst +0x20..+0x22: r2=0; r1|=r2 — no-op tail */
    if (lo_out)
        *lo_out = r0;
    if (hi_out)
        *hi_out = r1;
}

/* Device-side draft of FUN_01e2acd4 (Gate A stock_size=40 AUTHORITATIVE) — obj renorm12.
 * .lst: r4=obj; r5=[obj+4]; r6=[obj+0]; r7=norm16(r6,r5); r2=r7-11 live into ieee76;
 * ieee76(r6,r5,r2)→(lo,hi); [obj+4]=hi; [obj+0]=lo; return 12-r7.
 * Helpers @0x1E2ACFC + @0x1E2AE76 deepened. INCLUDE_ASM keep. */

/* Device-side NON_MATCHING draft of FUN_01e2acfc (Gate A stock_size=16 AUTHORITATIVE) —
 * 16-bit-pair clz normalize leaf; fully inline closed dual-rts body (zero external helpers,
 * size rule honored). Soft-only under this repo: INCLUDE_ASM owns flash (asm/FUN_01e2acfc.s,
 * report identical 16/16); units.json kind stays asm — not flipped.
 * .lst (q32s-out/matching/disasm/FUN_01e2acfc.lst): +0x0 if(r1==0) goto +0x8;
 * +0x2 r0=clz(r1), +0x6 rts (r1!=0 path); +0x8 r0=clz(r0), +0xc r0|=32,
 * +0xe rts (both-zero → 32 sentinel via clz(0)=32 convention… see note).
 * Portable clz reuses the existing in-file static tk5_fatfs_clz32 (no second clz;
 * in-file static OK — size rule is about out-of-Gate-A calls, not static inlines).
 * Caller tk5_fatfs_obj_renorm12 keeps n = tk5_fatfs_pair_norm16(a, b) unchanged. */
uint32_t tk5_fatfs_pair_norm16(uint32_t a, uint32_t b)
{
    if (b != 0u)                                     /* .lst +0x0: if(r1==0) goto +0x8 */
        return (uint32_t)tk5_fatfs_clz32(b);         /* .lst +0x2: r0=clz(r1); +0x6 rts */
    return ((uint32_t)tk5_fatfs_clz32(a)) | 32u;     /* .lst +0x8: r0=clz(r0); +0xc r0|=32; +0xe rts */
}

uint32_t tk5_fatfs_obj_renorm12(uint32_t *obj)
{
    uint32_t a = obj[0];                                  /* .lst +0x6 r6=[r4+0] */
    uint32_t b = obj[1];                                  /* .lst +0x4 r5=[r4+4] */
    uint32_t n;
    uint32_t lo;
    uint32_t hi;

    n = tk5_fatfs_pair_norm16(a, b);                      /* .lst +0x8..+0xe → VA 0x1E2ACFC */
    tk5_fatfs_pair_ieee76(a, b, n - 11u, &lo, &hi);       /* .lst +0x10 r2=r7-11; +0x14..+0x18 → VA 0x1E2AE76 */
    obj[1] = hi;                                          /* .lst +0x1c [r4+4]=r1 */
    obj[0] = lo;                                          /* .lst +0x22 [r4+0]=r0 */
    return 12u - n;                                       /* .lst +0x1e/+0x24: r0=12-r7 */
}

/* Device-side draft of FUN_01e2ff84 (Gate A stock_size=42 AUTHORITATIVE) — arm slot via @0x1104.
 * .lst: save arg; call helper → VA 0x1E2FF6A; load slot ptr from *[0x1104]; zero [0]/[4];
 * [8]=30; [12]=0x1E31062; [16]=arg; r1=131; tail goto → VA 0x1E2EAB4.
 * Helpers declare-only (outside Gate A). INCLUDE_ASM keep. */
/* Device-side NON_MATCHING draft of FUN_01e2FF6A (Gate A stock_size=26 AUTHORITATIVE) — slot_arm prep leaf.
 * .lst: r4=0x1104; r0=[r4+0]; r0=[r0+4]; if(r0==0) → epilogue {pc,r4}; else call helper, reload
 * [r4+0], [r0+4]=0. Helper outside this leaf's Gate A → declare-only extern alias (do NOT deepen).
 * INCLUDE_ASM keep; units.json kind not flipped. */
extern void tk5_fatfs_call_e50c(uint32_t half); /* .lst +0xe `bf f3` call (4-byte) → VA 0x1E2E50C = printf $((0x1E2FF6A+0xe+4-6768)); FUN_01e2e50c size 6, body is c0 f3 trampoline — declare-only */

void tk5_fatfs_slot_arm_prep(void)
{
    volatile uint32_t *const headp = (volatile uint32_t *)(uintptr_t)0x1104u; /* .lst +0x2 r4=0x1104 */
    uint32_t *slot = (uint32_t *)(uintptr_t)headp[0];                           /* .lst +0x8 r0=[r4+0]; +0xa r0=[r0+4] head slot ptr */
    uint32_t half = slot[1];                                                    /* live-in arm value */

    if (half == 0u)
        return;                                                                  /* .lst +0xc if(r0==0) → +0x18 epilogue */
    tk5_fatfs_call_e50c(half);                                                   /* .lst +0xe call r0=half → VA 0x1E2E50C (declare-only) */
    slot = (uint32_t *)(uintptr_t)headp[0];                                      /* .lst +0x12 reload r0=[r4+0] */
    slot[1] = 0u;                                                                /* .lst +0x14..+0x16 [r0+4]=0 */
}
/* Device-side NON_MATCHING draft of FUN_01e2EAB4 (Gate A stock_size=60 AUTHORITATIVE) — soft-only.
 * .lst: r4=r0(slot); r2=[slot+8]; nibble=code&15; pack nibble into bits 16..19 via mask
 * 0xFFF0FFFF then store [slot+8]; scale=(uint16_t)r2 → nibble==3→*1000 / ==2→keep / ==1→10 / else 0;
 * [slot+4]=helper(slot,[slot+12],scale). Helper declare-only (outside Gate A): +0x34 `80 f3`
 * next-insn → VA 0x1E3253C = 0x1E2EAB4+0x34+4+14928 (FUN_01e3253c stock_size=8). rcsp names the same
 * VA tk5_rcsp_ota_half_install — do NOT #include rcsp_ota_fw.h; local extern only. INCLUDE_ASM keep. */
extern uint32_t tk5_fatfs_call_3253c(uint32_t *slot, uint32_t v12, uint32_t scale); /* .lst +0x34 call → VA 0x1E3253C (declare-only) */

void tk5_fatfs_slot_arm_tail(uint32_t *slot, uint32_t code)
{
    uint32_t w = slot[2];                                   /* .lst +0x4 r2=[r4+8] */
    uint32_t nibble = code & 15u;                           /* .lst +0x6 r0=r1&15 */
    uint32_t scale;

    slot[2] = (w & 0xFFF0FFFFu) | (nibble << 16);           /* .lst +0xa..+0xe mask-insert bits 16..19 → +0x12 [r4+8]=r1 */
    w &= 0xFFFFu;                                           /* .lst +0x14 r2=r2.l(u) low halfword */
    if (nibble == 3u)      scale = w * 1000u;               /* .lst +0x16 →+0x26 r0=1000; +0x2a r2=r2*r0 */
    else if (nibble == 2u) scale = w;                       /* .lst +0x1a: keep as-is */
    else if (nibble == 1u) scale = 10u;                     /* .lst +0x1e →+0x22 r2=10 */
    else                   scale = 0u;                      /* .lst +0x2e r2=0 */
    slot[1] = tk5_fatfs_call_3253c(slot, slot[3], scale);   /* .lst +0x30..+0x38: r1=[r4+12]; r0=r4; call → [r4+4]=r0 */
}

void tk5_fatfs_slot_arm_131(uint32_t arg)
{
    uint32_t *slot;

    tk5_fatfs_slot_arm_prep();                            /* .lst +0x4 → VA 0x1E2FF6A (next-insn) */
    slot = *(uint32_t **)(uintptr_t)0x1104u;              /* .lst +0x6..+0xc: r0=0x1104; r0=[r0+0] */
    slot[1] = 0u;                                         /* .lst +0x10 [r0+4]=0 */
    slot[0] = 0u;                                         /* .lst +0x12 [r0+0]=0 */
    slot[2] = 30u;                                        /* .lst +0x14 [r0+8]=30 */
    slot[3] = 0x1E31062u;                                 /* .lst +0x18..+0x1e [r0+12]=lit */
    slot[4] = arg;                                        /* .lst +0x20 [r0+16]=r4 */
    tk5_fatfs_slot_arm_tail(slot, 131u);                  /* .lst +0x22..+0x26 → VA 0x1E2EAB4 */
}

/* Device-side draft of FUN_01e2ea2a (Gate A stock_size=42 AUTHORITATIVE) — gated xfer via @0x1FD0.
 * .lst: save r0/r1/r2; call gate → VA 0x1E2D0E8; if 0 return; call mid → VA 0x1E2D10A;
 * rom_copy(0x1FD0, r1, r2) → VA 0x2106EE4; call tail(r0,6,r2) → VA 0x1E2E9DC.
 * Gate DEEPENED in-place below (single definition; the two duplicate externs of
 * tk5_fatfs_xfer_gate_d0e8 collapsed). ROM/tail helpers declare-only (outside Gate A). INCLUDE_ASM keep. */
extern void tk5_fatfs_rom_copy(void *dst, const void *src, uint32_t n); /* .lst → VA 0x2106EE4 ROM */
extern uint32_t tk5_fatfs_xfer_helper_d0d6(uint32_t arg); /* .lst → VA 0x1E2D0D6 declare-only */
/* Device-side NON_MATCHING draft of FUN_01e2e9dc (Gate A stock_size=78 AUTHORITATIVE) —
 * xfer tail: flag @0x1FC0+533; REUSE d0d6 / half_fill_c5c6×4 / d1c8. INCLUDE_ASM keep.
 * Local stub used a0+533 + void helpers — Frame .lst wins (base 0x1FC0; REUSE real arities). */
uint32_t tk5_fatfs_xfer_tail_e9dc(uint32_t a0, uint32_t a1, uint32_t a2)
{
    volatile uint8_t *flag = (volatile uint8_t *)(uintptr_t)(0x1FC0u + 533u); /* .lst +0x2/+0x8 */
    void *pkt = (void *)(uintptr_t)(0x1FC0u + 8u); /* .lst +0x1e: r0=r5+8 → 0x1FC8 */
    uint32_t ret = 87u; /* .lst +0x12 r7=87 */
    int32_t hret;

    if (*flag == 0u) /* .lst +0x14 */
        return ret;
    hret = (int32_t)tk5_fatfs_xfer_helper_d0d6(a0); /* .lst +0x16 → 0x1E2D0D6; r0=a0 live-in */
    if (hret < 1) /* .lst +0x1a ifs(r0<1) */
        return ret;
    tk5_fatfs_half_fill_c5c6(pkt, 0u, a0); /* .lst +0x1e..+0x24 → 0x1E2C5C6 */
    tk5_fatfs_half_fill_c5c6(pkt, 2u, (uint32_t)(uint16_t)(a2 + 4u)); /* .lst +0x28..+0x2e */
    tk5_fatfs_half_fill_c5c6(pkt, 4u, a2); /* .lst +0x32..+0x36 */
    tk5_fatfs_half_fill_c5c6(pkt, 6u, a1); /* .lst +0x3a..+0x3e */
    return tk5_fatfs_xfer_d1c8(a2 + 8u); /* .lst +0x42..+0x48 → 0x1E2D1C8; r7=r0 */
}

/* Device-side NON_MATCHING draft of FUN_01e2D10A (Gate A stock_size=22 AUTHORITATIVE) — soft-only
 * flag-arm leaf; fully inline, zero helpers. .lst: r1=0x1FC0; r2=b[r1+533] (abs flag @0x1FC0+533
 * =0x21D5); r0=0; if(r2!=0) rts (leave r0=0, already armed); r0=1; b[r1+533]=r0; rts.
 * Both callers (FUN_01e2EA2A +0xe `bf f3` −6450; FUN_01e2D21A +0x10 bare −290) resolve to
 * VA 0x1E2D10A via call_site+next-insn rule — callers keep tk5_fatfs_xfer_mid_d10a() untouched.
 * INCLUDE_ASM owns flash; units.json kind untouched. */
void tk5_fatfs_xfer_mid_d10a(void)
{
    volatile uint8_t *flag = (volatile uint8_t *)(uintptr_t)(0x1FC0u + 533u); /* .lst +0x0: r1=0x1FC0; +0x6/+0x10: b[r1+533] @0x21D5 */
    if (*flag != 0u)                                                        /* .lst +0xa: r0=0; +0xc if(r2!=0) →rts (armed: leave as-is) */
        return;
    *flag = 1u;                                                              /* .lst +0xe: r0=1; +0x10 b[r1+533]=r0; +0x14 rts */
}

/* Declare-only helper for FUN_01e2d0e8 (.lst +0x14 bare call `ec 17` rel −40; next-insn rule
 * AUTHORITATIVE → VA = 0x1E2D0E8+0x14+2−40 = 0x1E2D0D6, printf-verified). A units.json row DOES
 * exist (FUN_01e2d0d6, kind=asm stock_size=18, report identical 18/18) but it lies OUTSIDE this
 * leaf's Gate A — stock_size=34 AUTHORITATIVE covers only d0e8 → declare-only here; do NOT
 * deepen in this bite (size rule). ABI from call-site setup (.lst +0x0c..+0x12): r0 = current
 * arg; no other registers set before the call. */
/* Device-side NON_MATCHING draft of FUN_01e2d0e8 (Gate A stock_size=34 AUTHORITATIVE) —
 * fatfs xfer-gate leaf; soft-only. Deepens the EXISTING declare-only symbol in-place — no second
 * alias/primary name; the two duplicate externs (2ea2a block + 2d21a block) collapse to this ONE
 * definition; callers tk5_fatfs_xfer_via_1fd0 / tk5_fatfs_xfer_pack_1fc8 keep `gate() == 0u`
 * untouched. INCLUDE_ASM keeps asm/FUN_01e2d0e8.s owning flash (report.json identical 34/34,
 * match_pct=100.0); units.json kind NOT flipped. .lst (q32s-out/matching/disasm/FUN_01e2d0e8.lst,
 * nbytes=34): +0x2 r1=0x1FC0; +0x8 r2=b[r1+533] flag @abs 0x21D5 (printf-verified); +0xc r1=r0
 * (save live-in); +0xe r0=0; +0x10 if(r2!=0) goto call (skip restore); +0x12 r0=r1 (restore
 * live-in); +0x14 call helper rel −40 → VA 0x1E2D0D6; +0x16 r1=r0 (helper_ret); +0x18 r0=1;
 * +0x1a ifs(r1>0) SIGNED keep → +0x20 epilogue; +0x1e r0=0; +0x20 pc=[sp++] rts. Prologue/epilogue
 * frame mechanics ({[--sp]=rets} / {pc,r4}) not modeled in host C (sibling-consistent). Void arity
 * KEPT per existing signature: entry live-in r0 has no caller-visible carrier → treated as 0, so
 * both paths converge on helper(0) (prep note); .lst wins over inventing an arg. */
uint32_t tk5_fatfs_xfer_gate_d0e8(void)
{
    volatile uint8_t *flag = (volatile uint8_t *)(uintptr_t)(0x1FC0u + 533u); /* .lst +0x2/+0x8: r1=lit 0x1FC0; b[r1+533] @abs 0x21D5 */
    uint32_t live = 0u;      /* void arity: entry live-in r0 treated as 0 (prep note); .lst +0xc saves it into r1 */
    uint32_t arg;
    int32_t helper_ret;

    if (*flag != 0u) {                                       /* .lst +0x10: if(r2!=0) goto call — flag set → skip restore */
        arg = 0u;                                            /* .lst +0xe: r0=0 (held across the branch) */
    } else {
        arg = live;                                          /* .lst +0x12: r0=r1 — restore live-in (0 under void arity) */
    }

    helper_ret = (int32_t)tk5_fatfs_xfer_helper_d0d6(arg);   /* .lst +0x14 call rel −40 → VA 0x1E2D0D6; +0x16 r1=r0 */
    return ((helper_ret > 0) ? 1u : 0u);                     /* .lst +0x18/+0x1a/+0x1e: r0=1; ifs(r1>0) SIGNED keep, else r0=0; +0x20 rts */
}

void tk5_fatfs_xfer_via_1fd0(uint32_t a, uint32_t b, uint32_t c)
{
    if (tk5_fatfs_xfer_gate_d0e8() == 0u)                 /* .lst +0x8 → VA 0x1E2D0E8; +0xc beq epilogue */
        return;
    tk5_fatfs_xfer_mid_d10a();                            /* .lst +0xe → VA 0x1E2D10A */
    tk5_fatfs_rom_copy((void *)(uintptr_t)0x1FD0u,
                       (const void *)(uintptr_t)b, c);    /* .lst +0x12..+0x1c → VA 0x2106EE4 */
    tk5_fatfs_xfer_tail_e9dc(a, 6u, c);                   /* .lst +0x20..+0x26 → VA 0x1E2E9DC */
}

/* Device-side NON_MATCHING draft of FUN_01e2d21a (Gate A stock_size=52 AUTHORITATIVE) — soft-only;
 * INCLUDE_ASM owns flash, units.json kind untouched. Sibling of tk5_fatfs_xfer_via_1fd0: same
 * gate/if0-epilogue/mid spine, then pack-helper + tail-call instead of rom_copy+tail.
 * .lst (q32s-out/matching/disasm/FUN_01e2d21a.lst): prologue saves r3 + {rets,r6-r4}, sp+=-12;
 * entry stashes r5=r0(a), r4=r1(b), r6=r2(c). Helpers outside Gate A = declare-only/reuse:
 *   +0x0C call (short; next=call_site+2+signed rel, NOT naive base+rel) → VA 0x1E2D0E8 = gate
 *        (tk5_fatfs_xfer_gate_d0e8, REUSE name from 2ea2a; stock_size=34 AUTHORITATIVE);
 *   +0x0E if(r0==0) goto +0x2C epilogue (sp+=12; pop rets/r6-r4; sp+=4; rts);
 *   +0x10 call (short; same next-insn rule) → VA 0x1E2D10A = mid (tk5_fatfs_xfer_mid_d10a,
 *        REUSE — now deepened in-file above this block, single definition, duplicate extern removed);
 *   pack stack: [sp+8]=[sp+4]=sp+28 (frame ptr mirrored), lit r0=0x1FC8, n=r2=5, [sp]=r6.b0=b0(c),
 *        r1=r5=a, r3=r4=b;
 *   +0x28 call (bf form) → VA 0x1E2CFC2 = FUN_01e2cfc2 (stock_size=188 AUTHORITATIVE) — declare-only;
 *   +0x2A call (short) → VA 0x1E2D1C8 = FUN_01e2d1c8 (stock_size=82 AUTHORITATIVE) — DEEPENED
 *        in-file below as tk5_fatfs_xfer_d1c8 (arity uint32_t(uint32_t); cfc2's r0 return passed).
 * All four targets cross-checked vs units.json stock_va (31641832 / 31641866 / 31641538 / 31642056);
 * no function exists at the naive bf mis-target 0x1E2CFC4. Gate deepened in-file above (single
 * definition — duplicate extern collapsed). */
/* Collapse: duplicate externs removed — d1c8 now has ONE in-place definition below (no second
 * alias/primary); cfc2's declare-only alias lives in fatfs_fw.h (included above; arity updated to
 * uint32_t there — stock leaves its r0=r3.l live at return into the d1c8 tail-call). Declare-only
 * helper for the +0x3a bare call (local extern per guardrail, no foreign header include): */
extern void tk5_fatfs_xfer_helper_d120(void); /* .lst +0x3a bare call rel −228 → VA 0x1E2D120 (FUN_01e2d120 units.json row size 168 kind=asm — declare-only, do NOT deepen; printf $((0x1E2D1C8+0x3a+2-228)) verified) */

/* Device-side NON_MATCHING draft of FUN_01e2d1c8 (Gate A stock_size=82 AUTHORITATIVE) — fatfs
 * xfer leaf; soft-only. Deepens the EXISTING declare-only symbol in-place — no second primary/alias
 * name. Arity RE-DERIVED from .lst (prep flagged void(void) as wrong): +0xc r5=r0 saves the live-in
 * arg and epilogue +0x4e r0=r4 → uint32_t(uint32_t); caller tk5_fatfs_xfer_pack_1fc8 updated below
 * to pass the prior pack helper's return (stock leaves r0 live into the +0x2a call). Helpers:
 * +0x22 REUSE declare-only tk5_fatfs_xfer_helper_d0d6 (VA 0x1E2D0D6; printf $((0x1E2D1C8+0x22+2-278))
 * verified; do NOT deepen); +0x2a REUSE deepened tk5_fatfs_slot_find_by_half (VA 0x1E2C00E; printf
 * $((0x1E2D1C8+0x2a+4-4584)) verified — arity void*(uint32_t) matched); +0x3a declare-only
 * tk5_fatfs_xfer_helper_d120 (VA 0x1E2D120; do NOT deepen). INCLUDE_ASM keep; units.json kind
 * untouched. .lst (q32s-out/matching/disasm/FUN_01e2d1c8.lst) wins over prep where they disagree. */
uint32_t tk5_fatfs_xfer_d1c8(uint32_t arg)
{
    volatile uint8_t *flag = (volatile uint8_t *)(uintptr_t)(0x1FC0u + 533u); /* .lst +0x2/+0x8: r7=lit 0x1FC0; b[r7+533] @abs 0x21D5 */
    volatile uint16_t *h536 = (volatile uint16_t *)(uintptr_t)(0x1FC0u + 536u); /* .lst +0x30: h[r7+536]=r5 @abs 0x21D8 */
    volatile uint16_t *h534 = (volatile uint16_t *)(uintptr_t)(0x1FC0u + 534u); /* .lst +0x36: h[r7+534]=r1 @abs 0x21D6 */
    uint32_t ret;

    ret = 87u;                                        /* .lst +0xe: r4=87 default return (live across both failure paths) */
    if (*flag == 0u)                                  /* .lst +0x10: if(r1==0) → epilogue */
        return ret;                                   /* .lst +0x4e/+0x50: r0=r4; {pc,r7-r4}=[sp++] → 87 */

    {
        uint32_t hi = *(volatile uint8_t *)(uintptr_t)(0x1FC0u + 9u);   /* .lst +0x12: b[r7+9] @abs 0x1FC9 */
        uint32_t lo = *(volatile uint8_t *)(uintptr_t)(0x1FC0u + 8u);   /* .lst +0x14: b[r7+8] @abs 0x1FC8 */
        uint32_t half = ((hi << 8) & 0xF00u) | lo;                      /* .lst +0x16..+0x1c: r0<<=8; r0&=3840(0xF00); r6=r0|r1 */
        int32_t hret = (int32_t)tk5_fatfs_xfer_helper_d0d6(half);       /* .lst +0x20..+0x22: r0=r6; call rel −278 → VA 0x1E2D0D6 */
        void *got;

        if (hret <= 0) {                               /* .lst +0x24: ifs(r0<=0) SIGNED keep → +0x40 block */
            *flag = 0u;                                /* .lst +0x40..+0x42: r0=0; b[r7+533]=r0 — skip Path-B block (goto +0x46→epilogue) */
            return ret;                                /* .lst +0x4e: r0=r4 → default 87 (NOT 0; the +0x46 goto skips r4=0) */
        }
        got = tk5_fatfs_slot_find_by_half(half & 0xFFFFu); /* .lst +0x28..+0x2a: r0=r6.l(u); call rel −4584 → VA 0x1E2C00E (REUSE) */
        if (got == ((void *)0)) {                      /* .lst +0x2e: if(r0==0) → +0x48 block */
            *flag = 0u;                                /* .lst +0x48..+0x4a: r4=0; b[r7+533]=r4 — fall through to epilogue */
            return 0u;                                 /* .lst +0x4e: r0=r4 → 0 */
        }
        *h536 = (uint16_t)arg;                         /* .lst +0xc/+0x30: r5=r0 saved at entry; h[r7+536]=r5 on success path */
        *h534 = 4u;                                    /* .lst +0x34..+0x36: r1=4; h[r7+534]=r1 */
        tk5_fatfs_xfer_helper_d120();                  /* .lst +0x3a: bare call rel −228 → VA 0x1E2D120 (declare-only) */
        ret = 0u;                                      /* .lst +0x3c: r4=0 */
        return ret;                                    /* .lst +0x3e goto→epilogue: r0=r4 → 0 */
    }
}

void tk5_fatfs_xfer_pack_1fc8(uint32_t a, uint32_t b, uint32_t c)
{
    (void)c;                                              /* .lst +0x18/+0x22: b0(c)=[r6.b0]→[sp] stack pack */
    if (tk5_fatfs_xfer_gate_d0e8() == 0u)                 /* .lst +0x0C gate → VA 0x1E2D0E8; +0x0E beq epilogue */
        return;
    tk5_fatfs_xfer_mid_d10a();                            /* .lst +0x10 mid → VA 0x1E2D10A */
    /* pack: lit dest 0x1FC8, n=5, b0(c) at [sp]; frame ptr sp+28 mirrored to [sp+8]/[sp+4]. */
    tk5_fatfs_xfer_d1c8(tk5_fatfs_xfer_cfc2(0x1FC8u, a, 5u, b)); /* .lst +0x2A tail-call → VA 0x1E2D1C8; stock leaves cfc2's r0 live into the call — pass that return (d1c8 arity uint32_t(uint32_t) per re-derived .lst) */
}

/* Device-side draft of FUN_01e2f7c2 (Gate A stock_size=48 AUTHORITATIVE) — fill slot via *[0x246c].
 * .lst: head=*[0x246c]; if [head]!=255 return -1; [head]=key; rom_copy(head+4,src6,6);
 * rom_copy(head+10,src16,16); return 0. ROM helper declare-only @0x2106EE4 (reuse).
 * INCLUDE_ASM keep. */
int32_t tk5_fatfs_slot_fill6_16(uint32_t key, const void *src6, const void *src16)
{
    uint32_t *head;

    head = *(uint32_t **)(uintptr_t)0x246cu;              /* .lst +0x2..+0x8: r3=0x246c; r5=[r3] */
    if (*(uint32_t *)head != 255u)                        /* .lst +0xa/+0x12: [r5]!=255 → ret -1 */
        return -1;                                        /* .lst +0x10 r0=-1 */
    *head = key;                                          /* .lst +0x18 [r5]=r2 (saved key) */
    tk5_fatfs_rom_copy((void *)((uintptr_t)head + 4u),
                       src6, 6u);                         /* .lst +0x1a..+0x1e → VA 0x2106EE4 */
    tk5_fatfs_rom_copy((void *)((uintptr_t)head + 10u),
                       src16, 16u);                       /* .lst +0x22..+0x28 → VA 0x2106EE4 */
    return 0;                                             /* .lst +0x2c */
}

/* Device-side draft of FUN_01e2c308 (Gate A stock_size=48 AUTHORITATIVE) — OR nibble|0xA0 into
 * flag byte at base+180 (@0x23B4), call prep, wait-until-zero via ROM, then cleanup.
 * Helpers declare-only @0x1E2C2DC (16) / ROM @0x2106DB8 / @0x1E2C2FE (10). INCLUDE_ASM keep. */
extern void tk5_fatfs_flag_prep_c2dc(void);               /* .lst call → VA 0x1E2C2DC (size 16) */
extern void tk5_fatfs_rom_yield1(uint32_t one);           /* .lst call → VA 0x2106DB8 ROM */
extern void tk5_fatfs_flag_tail_c2fe(uint32_t *base);     /* .lst call → VA 0x1E2C2FE (size 10) */

void tk5_fatfs_flag_or160_wait(uint32_t nibble)
{
    uint8_t *base;
    uint32_t flag;

    base = (uint8_t *)(uintptr_t)0x23B4u;                 /* .lst +0x2 r4=0x23B4 */
    flag = base[180];                                     /* .lst +0x8 b[r4+180] */
    if (flag == 0u)                                       /* .lst +0xc beq epilogue */
        return;
    base[180] = (uint8_t)((nibble & 15u) | 160u);         /* .lst +0xe..+0x16 */
    tk5_fatfs_flag_prep_c2dc();                           /* .lst +0x1a → VA 0x1E2C2DC */
    do {
        tk5_fatfs_rom_yield1(1u);                         /* .lst +0x1e..+0x20 → VA 0x2106DB8 */
        flag = base[180];                                 /* .lst +0x24 */
    } while (flag != 0u);                                 /* .lst +0x28 bne wait */
    tk5_fatfs_flag_tail_c2fe((uint32_t *)base);           /* .lst +0x2a..+0x2c → VA 0x1E2C2FE */
}

/* Device-side draft of FUN_01e2c7a8 (Gate A stock_size=50 AUTHORITATIVE) — build 24B stack
 * pkt (half len=16 at [sp]; optional ROM copy of 6B from src into sp+9), then tail call.
 * Helpers: ROM copy @0x2106EE4 reuse; declare-only tail @0x1E33CC6 (size 170). INCLUDE_ASM keep. */
extern uint32_t tk5_fatfs_pkt16_tail_33cc6(void *pkt); /* .lst call → VA 0x1E33CC6 (size 170) */

uint32_t tk5_fatfs_pkt16_build_call(uint32_t src6, uint32_t w4, uint32_t b8, uint32_t w16)
{
    uint8_t pkt[24];

    memset(pkt, 0, sizeof(pkt));
    *(uint16_t *)pkt = 16u;                               /* .lst +0xc..+0xe: h[sp]=16 */
    if (src6 != 0u) {                                     /* .lst +0x14: if (r1==0) skip copy */
        tk5_fatfs_rom_copy(pkt + 9,                       /* .lst +0x16..+0x1c → VA 0x2106EE4 */
                           (const void *)(uintptr_t)src6,
                           6u);
    }
    *(uint32_t *)(pkt + 4) = w4;                          /* .lst +0x20: [sp+4]=r6 */
    pkt[8] = (uint8_t)b8;                                 /* .lst +0x22: b[sp+8]=r5 */
    *(uint32_t *)(pkt + 16) = w16;                        /* .lst +0x26: [sp+16]=r4 */
    return tk5_fatfs_pkt16_tail_33cc6(pkt);               /* .lst +0x28..+0x2a → VA 0x1E33CC6 */
}

/* Device-side draft of FUN_01e2fb9c (Gate A stock_size=50 AUTHORITATIVE) — arm *[0x1104]
 * (+368=1, +372=tag), pack two objs into stack bufs, then tail.
 * Helpers declare-only @0x1E2E9AA (18) / @0x1E41EC2 (294). INCLUDE_ASM keep. */
/* Device-side NON_MATCHING draft of FUN_01e41ec2 (Gate A stock_size=294 AUTHORITATIVE) —
 * dual-buffer tail: reads b[r0+0..15] AND b[r1+0..15]; prologue saves rets+r15-r4 only
 * ⇒ r0/r1 caller-saved INPUTS (prior 1-arg soft decl wrong — Frame absorb fixes + caller).
 * Straight-line; single Gate A call bf f3 @+0x11e → next 0x122 + tag −21722 ⇒ VA 0x1E3CB0A
 * (FUN_01e3cb0a size 112) declare-only. Insert-pair mix UNVERIFIED — placeholder only.
 * INCLUDE_ASM keep; units.json kind stays asm. */
extern uint32_t tk5_fatfs_btctrler_post_3cb0a(uint32_t code, uint32_t count,
                                              uint32_t w3, uint32_t w4); /* .lst +0x11e → VA 0x1E3CB0A */

/* UNVERIFIED single swap: r14 insert-chain (.lst +0x76..+0x10c). Byte-exact stays Gate A asm. */
static uint32_t tk5_fatfs_mix_r14_unverified(const uint8_t *a, const uint8_t *b)
{
    (void)a;
    (void)b;
    return 0u;
}

uint32_t tk5_fatfs_dual_tail_41ec2(const void *buf_a, const void *buf_b)
{
    const uint8_t *a = (const uint8_t *)buf_a; /* r0 — .lst +0x4..+0x40 */
    const uint8_t *b = (const uint8_t *)buf_b; /* r1 — .lst +0x44..+0x74; unsaved ⇒ input */

    return tk5_fatfs_btctrler_post_3cb0a(0x400006u, 9u, 0x2017u,
                                         tk5_fatfs_mix_r14_unverified(a, b));
    /* .lst +0x10e..+0x11a: r0=0x400006 r1=9 r2=0x2017; [sp]=r14 */
}

/* Device-side NON_MATCHING draft of FUN_01e2e9aa (Gate A stock_size=18 AUTHORITATIVE) —
 * fatfs 16-byte obj pack leaf; fully inline closed CFG (zero calls), epilogue rts (+0x10).
 * Soft-only under this repo; INCLUDE_ASM owns flash (asm/FUN_01e2e9aa.s, report.json
 * identical 18/18); units.json kind stays asm — not flipped. Deepens the EXISTING
 * declare-only symbol in-place (no second alias; existing callers — e.g.
 * tk5_fatfs_head1104_dual_pack — keep arity/type untouched; next-insn PC-relative
 * AUTHORITATIVE, sibling e9bc pattern). .lst (q32s-out/matching/disasm/FUN_01e2e9aa.lst,
 * nbytes=18): r2=15 (+0x0); loop: r3=b[r0++=1] (+0x2, load *obj and ADVANCE obj by 1 —
 * MUST advance each iter, per Frame's sibling-e9bc absorb fix); b[r1+r2]=r3 (+0x6, store
 * at buf+r2); r2+=-1 (+0xa); if (r2!=-1) goto +0x2 (+0xc) — 16 iterations writing indices
 * 15..0 descending: buf[15]=obj[0], buf[14]=obj[1], …, buf[0]=obj[15]; rts (+0x10).
 * Sibling @0x1E2E9BC is r2=5 (6 bytes) — do NOT confuse. Retval: .lst never sets r0 after
 * the stores — soft model stays void per existing signature. Byte-exact store sequence →
 * NON_MATCHING; zero helpers (size rule honored, fully inline). */
void tk5_fatfs_obj_pack_e9aa(void *obj, void *buf)
{
    uint8_t *o = (uint8_t *)obj;
    uint8_t *b = (uint8_t *)buf;
    uint32_t r2 = 15u;                               /* .lst +0x0: r2=15 */

    do {
        b[r2] = *o++;                                 /* .lst +0x2/+0x6: r3=b[r0++=1]; b[r1+r2]=r3 — obj byte → buf[r2], obj advances 1 each iter (*o++) */
        r2 += -1u;                                    /* .lst +0xa: r2+=-1 (descend 15→0) */
    } while (r2 != (uint32_t)-1);                     /* .lst +0xc/+0x10: if (r2!=-1) goto +0x2 — exits after buf[0] written, then rts */
}

uint32_t tk5_fatfs_head1104_dual_pack(void *a, void *b, uint32_t tag)
{
    uint8_t *head;
    uint8_t buf_b[16];
    uint8_t buf_a[16];

    head = *(uint8_t **)(uintptr_t)0x1104u;               /* .lst +0x4..+0xa: r3=0x1104; r3=[r3] */
    *(uint32_t *)(head + 368) = 1u;                       /* .lst +0xe..+0x10: [r3+368]=1 */
    *(uint32_t *)(head + 372) = tag;                      /* .lst +0x14: [r3+372]=r2 */
    tk5_fatfs_obj_pack_e9aa(a, buf_a);                    /* .lst +0x18..+0x1c: r0=a r1=sp+16 → VA 0x1E2E9AA */
    tk5_fatfs_obj_pack_e9aa(b, buf_b);                    /* .lst +0x20..+0x24: r0=b r1=sp+0 → VA 0x1E2E9AA */
    return tk5_fatfs_dual_tail_41ec2(buf_a, buf_b);        /* .lst +0x28..+0x2a → VA 0x1E41EC2; r0+r1 inputs */
}

/* Device-side draft of FUN_01e2fc0a (Gate A stock_size=50 AUTHORITATIVE) — build 16B stack
 * pkt (b0=a, b1=14), half-fill helper, store c at +4, pack d into +5, then tail(pkt,16).
 * Helpers: half-fill DEEPENED in-place below; pack DEEPENED in-place below (@0x1E2E9BC, 18);
 * tail remains declare-only @0x1E2FBCE (60). INCLUDE_ASM keep. */
/* Device-side draft of FUN_01e2c5c6 (Gate A stock_size=16 AUTHORITATIVE) — fatfs half-word
 * LE store leaf; fully inline closed CFG (zero calls), epilogue rts (+0xe). Soft-only;
 * INCLUDE_ASM owns flash (asm/FUN_01e2c5c6.s, report.json identical 16/16); units.json kind
 * stays asm — not flipped. Deepens the EXISTING declare-only symbol in-place (no second
 * alias; sibling callers keep arity/type: 2fc0a +0x18 / 2ffd0 +0x18 / 2fd74 +0x1a, all
 * printf-verified to resolve to VA 0x1E2C5C6 — see promote doc).
 * .lst (q32s-out/matching/disasm/FUN_01e2c5c6.lst, nbytes=16): b[r0+r1]=r2 → arg low byte
 * at [pkt+n] (+0x0); r2=r2>>8 (+0x4); r1+=1(u) zero-extended r1.l (u) (+0x6..+0x8);
 * b[r0+r1]=r2 → arg next byte at [pkt+(n+1)] (+0xa). Retval: .lst never sets r0 after the
 * stores and callers discard — soft model stays void per existing extern signature.
 * Byte-exact store sequence → NON_MATCHING; zero helpers (size rule honored). */
void tk5_fatfs_half_fill_c5c6(void *pkt, uint32_t n, uint32_t arg)
{
    uint8_t *b = (uint8_t *)pkt;

    b[n]      = (uint8_t)(arg);       /* .lst +0x0: b[r0+r1]=r2 — LE low byte at [pkt+n] */
    b[n + 1u] = (uint8_t)(arg >> 8);  /* .lst +0x4..+0xa: r2=r2>>8; r1+=1(u) then b[r0+r1]=r2 — LE next byte at [pkt+(n+1)] */
}
/* Device-side NON_MATCHING draft of FUN_01e2e9bc (Gate A stock_size=18 AUTHORITATIVE) —
 * fatfs 6-byte obj pack leaf; fully inline closed CFG (zero calls), epilogue rts (+0x10).
 * Soft-only; INCLUDE_ASM owns flash (asm/FUN_01e2e9bc.s, report.json identical 18/18);
 * units.json kind stays asm — not flipped. Deepens the EXISTING declare-only symbol in-place
 * (no second alias; callers 2fc0a +0x20 / 2ffd0 +0x24 / 2fd74 +0x26 keep (d|obj, pkt+5)
 * untouched — next-insn PC-relative rule printf-verified to resolve to VA 0x1E2E9BC; see
 * promote doc). .lst (q32s-out/matching/disasm/FUN_01e2e9bc.lst, nbytes=18): r2=5 (+0x0);
 * loop: r3=b[r0++=1] (+0x2, load *obj into r3 and advance obj by 1); b[r1+r2]=r3 (+0x6,
 * store at buf+r2); r2+=-1 (+0xa); if (r2!=-1) goto +0x2 (+0xc) — 6 iterations writing
 * indices 5..0 descending: buf[5]=obj[0], buf[4]=obj[1], …, buf[0]=obj[5]; rts (+0x10).
 * Sibling @0x1E2E9AA is r2=15 (do NOT deepen here). Retval: .lst never sets r0 after the
 * stores — soft model stays void per existing signature. Byte-exact store sequence →
 * NON_MATCHING; zero helpers (size rule honored, fully inline). */
void tk5_fatfs_obj_pack_e9bc(void *obj, void *buf)
{
    uint8_t *o = (uint8_t *)obj;
    uint8_t *b = (uint8_t *)buf;
    uint32_t r2 = 5u;                                 /* .lst +0x0: r2=5 */

    do {
        b[r2] = *o++;                                 /* .lst +0x2/+0x6: r3=b[r0++=1]; b[r1+r2]=r3 — obj byte → buf[r2], obj advances 1 each iter */
        r2 += -1u;                                    /* .lst +0xa: r2+=-1 (descend 5→0) */
    } while (r2 != (uint32_t)-1);                     /* .lst +0xc/+0x10: if (r2!=-1) goto +0x2 — exits after buf[0] written, then rts */
}
extern uint32_t tk5_fatfs_pkt_tail_fbce(void *pkt, uint32_t n); /* .lst → VA 0x1E2FBCE (size 60) */

uint32_t tk5_fatfs_pkt14_build_call(uint8_t a, uint32_t b, uint8_t c, void *d)
{
    uint8_t pkt[16];

    memset(pkt, 0, sizeof(pkt));
    pkt[0] = a;                                           /* .lst +0x8: b[sp]=r0 */
    pkt[1] = 14u;                                         /* .lst +0xc..+0xe: b[sp+1]=14 */
    tk5_fatfs_half_fill_c5c6(pkt, 2u, b);                 /* .lst +0x12..+0x18 → VA 0x1E2C5C6 */
    pkt[4] = c;                                           /* .lst +0x1c: b[sp+4]=r4 */
    tk5_fatfs_obj_pack_e9bc(d, pkt + 5);                  /* .lst +0x20..+0x24 → VA 0x1E2E9BC */
    return tk5_fatfs_pkt_tail_fbce(pkt, 16u);             /* .lst +0x28..+0x2c → VA 0x1E2FBCE */
}

/* Device-side NON_MATCHING draft of FUN_01e2ffd0 (Gate A stock_size=58 AUTHORITATIVE) —
 * soft-only; INCLUDE_ASM owns flash (asm/FUN_01e2ffd0.s, report.json identical 58/58);
 * units.json kind stays asm — not flipped. Sibling of tk5_fatfs_pkt14_build_call (2fc0a)
 * / 2fd74: same 16B stack-pkt spine PLUS one extra middle helper call before tail(pkt,16).
 * .lst (q32s-out/matching/disasm/FUN_01e2ffd0.lst): prologue [--sp]={rets,r5,r4}; sp−=16;
 * r4=r2(c) saved (+0x4); r2=r1(b) (+0x6). Next-insn rule AUTHORITATIVE (printf-verified):
 *   +0x18 bf f3 → 0x1E2FFD0+0x18+4−14886 = 0x1E2C5C6 (REUSE tk5_fatfs_half_fill_c5c6, size 16);
 *   +0x24 bf f3 → 0x1E2FFD0+0x24+4−5692  = 0x1E2E9BC (REUSE tk5_fatfs_obj_pack_e9bc, size 18);
 *   +0x2e bf f3 → 0x1E2FFD0+0x2e+4−14962 = 0x1E2C590 (NEW declare-only tk5_fatfs_call_2c590,
 *        units.json FUN_01e2c590 stock_size=38 → outside this Gate A unit = declare-only);
 *   +0x34 bare  → 0x1E2FFD0+0x34+2−1080  = 0x1E2FBCE (REUSE tk5_fatfs_pkt_tail_fbce, size 60).
 * r2 for the middle call is a stack load: .lst +0x28 `72 02` = r2=[sp+28] — caller-stack
 * slot beyond the frame; modeled as pass-through param per tk5_algo_xor_chunk_xfer precedent
 * (algo_fw.c max_chunk). The bare tail call at +0x34 leaves r0 unset in .lst (sibling-consistent
 * soft model passes pkt explicitly). Helper signature approximate (no helper .lst bodies —
 * declare-only forever, size rule). */
/* Device-side NON_MATCHING draft of FUN_01e2c590 (Gate A stock_size=38 AUTHORITATIVE) —
 * fatfs pkt u32 LE store leaf; fully inline closed CFG (zero calls), epilogue {pc,r4}.
 * Soft-only; INCLUDE_ASM owns flash (asm/FUN_01e2c590.s, report.json identical 38/38);
 * units.json kind stays asm — not flipped. Deepens the EXISTING declare-only symbol
 * in-place (no second alias; fill14/fill_ede callers keep arity/type pkt,11u,…).
 * .lst (q32s-out/matching/disasm/FUN_01e2c590.lst, nbytes=38=0x26): r0=pkt base, r1=n,
 * r2=value; four byte stores LE — b[pkt+n]=r2.l (+0x2); r3=r2>>8 → b[pkt+(n+1)] via
 * r4=r1+1(u) (+0x6..+0xc); r3=r2>>16 → b[pkt+(n+2)] via r4=r1+2(u) (+0x10..+0x16);
 * r2>>24 → b[pkt+(n+3)] after r1+=3(u) then store (+0x1a..+0x20). Prologue
 * {[--sp]={rets,r4}} / epilogue {pc,r4}=[sp++] frame mechanics not modeled in host C
 * (sibling-consistent). Retval: Gate A never sets r0 after stores — callers discard;
 * soft model returns 0 (cite: no r0 write anywhere in .lst past the base-register use
 * at +0x2..+0x20). */
uint32_t tk5_fatfs_call_2c590(void *pkt, uint32_t n, uint32_t stk_r2)
{
    uint8_t *b = (uint8_t *)pkt;

    b[n]        = (uint8_t)(stk_r2);       /* .lst +0x2: b[r0+r1]=r2 — LE byte 0 */
    b[n + 1u]   = (uint8_t)(stk_r2 >> 8);  /* .lst +0x6..+0xc: r3=r2>>8; r4=r1+1(u); b[r0+r4]=r3 — LE byte 1 */
    b[n + 2u]   = (uint8_t)(stk_r2 >> 16); /* .lst +0x10..+0x16: r3=r2>>16; r4=r1+2(u); b[r0+r4]=r3 — LE byte 2 */
    b[n + 3u]   = (uint8_t)(stk_r2 >> 24); /* .lst +0x1a..+0x20: r2>>24; r1+=3(u) then store b[r0+r1]=r2 — LE byte 3 */
    return 0u;                             /* .lst +0x24 epilogue {pc,r4}=[sp++]; r0 never set after stores — callers discard retval; soft model returns 0 (cite above) */
}

uint32_t tk5_fatfs_pkt_sp_fill14(uint8_t a, uint32_t b, uint8_t c, void *d, uint32_t stk_r2)
{
    uint8_t pkt[16];

    memset(pkt, 0, sizeof(pkt));
    pkt[0] = a;                                           /* .lst +0x8: b[sp]=r0 */
    pkt[1] = 14u;                                         /* .lst +0xc..+0xe: r0=14; b[sp+1]=r0 */
    tk5_fatfs_half_fill_c5c6(pkt, 2u, b);                 /* .lst +0x12..+0x18: r5=pkt; r1=2; r0=r5 → VA 0x1E2C5C6 (REUSE) */
    pkt[4] = c;                                           /* .lst +0x1c: b[sp+4]=r4 (saved r2=c) */
    tk5_fatfs_obj_pack_e9bc(d, pkt + 5);                  /* .lst +0x20..+0x24: r1=r5+5; r0=r3=d → VA 0x1E2E9BC (REUSE) */
    tk5_fatfs_call_2c590(pkt, 11u, stk_r2);               /* .lst +0x28..+0x2e: r2=[sp+28] pass-through; r1=11; r0=r5 → VA 0x1E2C590 (NEW declare-only) */
    return tk5_fatfs_pkt_tail_fbce(pkt, 16u);             /* .lst +0x32..+0x34: r1=16; bare call → VA 0x1E2FBCE (REUSE). .lst does not re-set r0 here — codegen detail, soft model mirrors sibling */
}

/* Device-side NON_MATCHING draft of FUN_01e2fd74 (Gate A stock_size=60 AUTHORITATIVE) —
 * soft-only; INCLUDE_ASM owns flash (asm/FUN_01e2fd74.s, report identical 60/60); units.json
 * kind stays asm — not flipped. Third sibling of the pkt spine: tk5_fatfs_pkt14_build_call
 * (2fc0a) / tk5_fatfs_pkt_sp_fill14 (2ffd0). Same 16B stack-pkt spine; differences vs fill14:
 * pkt head is a LITERAL halfword h[sp]=0x0EDE (not arg bytes), and the middle call's r2 is
 * orig r3 (4th param c) — NOT [sp+28] pass-through. .lst prologue [--sp]={rets,r6-r4}; sp−=16;
 * register shuffle +0x4..+0xa: r4=r3(c), r3=r2(obj), r5=r1(b), r2=r0(a). Next-insn rule
 * AUTHORITATIVE (printf-verified):
 *   +0x1a bf f3 → 0x1E2FD74+0x1a+4−14284 = 0x1E2C5C6 (REUSE tk5_fatfs_half_fill_c5c6, size 16);
 *   +0x26 bf f3 → 0x1E2FD74+0x26+4−5090  = 0x1E2E9BC (REUSE tk5_fatfs_obj_pack_e9bc, size 18);
 *   +0x30 bf f3 → 0x1E2FD74+0x30+4−14360 = 0x1E2C590 (REUSE declare-only tk5_fatfs_call_2c590 —
 *        declared by sibling fill14; do NOT invent a second alias);
 *   +0x36 bare  → 0x1E2FD74+0x36+2−478   = 0x1E2FBCE (REUSE tk5_fatfs_pkt_tail_fbce, size 60).
 * The bare tail call at +0x36 leaves r0 unset in .lst — sibling-consistent soft model passes
 * pkt explicitly. Helper signatures approximate (declare-only; size rule). */
uint32_t tk5_fatfs_pkt_sp_fill_ede(uint32_t a, uint8_t b, void *obj, uint32_t c)
{
    uint8_t pkt[16];

    memset(pkt, 0, sizeof(pkt));
    *(uint16_t *)pkt = 0x0EDEu;                           /* .lst +0xc..+0x10: r0=3807 (lit); h[sp]=r0 */
    tk5_fatfs_half_fill_c5c6(pkt, 2u, a);                 /* .lst +0x14..+0x1a: r6=pkt; r1=2; r0=r6; r2=a → VA 0x1E2C5C6 (REUSE) */
    pkt[4] = b;                                           /* .lst +0x1e: b[sp+4]=r5 (saved r1=b) */
    tk5_fatfs_obj_pack_e9bc(obj, pkt + 5);                /* .lst +0x22..+0x26: r1=r6+5; r0=r3=obj → VA 0x1E2E9BC (REUSE) */
    tk5_fatfs_call_2c590(pkt, 11u, c);                    /* .lst +0x2a..+0x30: r2=r4=orig r3 (NOT [sp+28] — ≠fill14); r1=11; r0=r6 → VA 0x1E2C590 (REUSE declare-only) */
    return tk5_fatfs_pkt_tail_fbce(pkt, 16u);             /* .lst +0x34..+0x36: r1=16; bare call → VA 0x1E2FBCE (REUSE). .lst does not re-set r0 here — codegen detail, soft model mirrors sibling */
}

/* Device-side draft of FUN_01e2c03c (Gate A stock_size=52 AUTHORITATIVE) — walk 24×4B
 * entries from head lit @0x2350; match (h[entry+2]>>4)==nibble AND h[entry]==half_lo;
 * return low nibble of h[entry+2] or 0. Fully inline. INCLUDE_ASM keep. */
uint32_t tk5_fatfs_slot_nibble_half_match(uint32_t nibble, uint32_t half_lo)
{
    volatile uint16_t *head;
    volatile uint16_t *p;
    uint32_t i;

    head = *(volatile uint16_t *volatile *)(uintptr_t)0x2350u; /* .lst +0x2..+0x8 */
    if (head == 0)                                          /* .lst +0xa */
        return 0u;                                          /* .lst +0x28 */
    p = head + 1u;                                          /* .lst +0xc: r2+=2 → +2B */
    for (i = 0u; i < 24u; i++) {                            /* .lst +0xe r3=0; +0x24 ifs */
        uint32_t hi = p[0];                                 /* .lst +0x10: h[r2] */
        if ((hi >> 4) == nibble) {                          /* .lst +0x12..+0x14 */
            uint32_t lo = p[-1];                            /* .lst +0x18: h[r2-2] */
            if (lo == half_lo)                              /* .lst +0x1c */
                return hi & 15u;                            /* .lst +0x2c..+0x30 */
        }
        p += 2u;                                            /* .lst +0x22: r2+=4 */
    }
    return 0u;
}

/* Device-side draft of FUN_01e2c6f6 (Gate A stock_size=52 AUTHORITATIVE) — hi6 slot probe.
 * .lst: r0=[lit 0x2350]; r0+=96B; counter r1=0; walk halfwords h[r0++=4] (byte stride +4),
 * 8 iterations (+0x16 r1+=1, +0x18 ifs(r1<=7)); first h with hi6=(h>>6)!=0 → reuse
 * tk5_fatfs_slot_find_by_half @ VA 0x1E2C00E (call site +0x20, next-insn rule:
 * 0x1E2C6F6+0x20+2-1802=0x1E2C00E; NOT naive base+rel); null handle → return 1; else
 * return (b[handle+1238]==0)?1:0. No match in 8 → return 1 (+0x1c→+0x30).
 * Fully inline except callee reuse; INCLUDE_ASM keep; units.json not flipped. */
uint32_t tk5_fatfs_slot_hi6_probe(void)
{
    volatile uint16_t *head;
    volatile uint16_t *p;
    uint32_t i;

    head = *(volatile uint16_t *volatile *)(uintptr_t)0x2350u; /* .lst +0x2..+0x8: r0=[lit 0x2350] */
    p = head + 48u;                            /* .lst +0xa: r0 += 96 → byte add (+48 halfwords) */
    for (i = 0u; i < 8u; i++) {                /* .lst +0xc r1=0; +0x16/+0x18: 8 iterations */
        uint32_t h = p[0];                      /* .lst +0xe: r2 = h[r0] (u) — halfword load */
        p += 2u;                                /* .lst +0xe writeback ++=4 → advance +4B (+2 halfwords) */
        uint32_t hi6 = h >> 6;                  /* .lst +0x12: r2 = r2 >> 6 */
        if (hi6 != 0u) {                        /* .lst +0x14: if (r2 != 0) goto +0x1e */
            void *got = tk5_fatfs_slot_find_by_half(hi6); /* .lst +0x1e r0=r2.l (low-halfword arg, no-op here); +0x20 call -1802 → VA 0x1E2C00E */
            if (got == 0)                       /* .lst +0x22: null handle */
                return 1u;                      /* .lst +0x30..+0x32: r0=1; pc=[sp++] */
            return (*(volatile uint8_t *)((uint8_t *)got + 1238u) == 0u) ? 1u : 0u; /* .lst +0x24..+0x2c: b[r0+1238]; r0=1; if(r1==0) ret else r0=0 */
        }
    }
    return 1u;                                  /* .lst +0x1c→+0x30: no match in 8 → r0=1 */
}

/* Device-side NON_MATCHING draft of FUN_01e2a99e (Gate A stock_size=52 AUTHORITATIVE) — fatfs
 * 64-bit slot-bump leaf; soft-only. INCLUDE_ASM owns flash (asm/FUN_01e2a99e.s, report.json
 * identical 52/52); units.json kind stays asm — not flipped.
 * .lst (q32s-out/matching/disasm/FUN_01e2a99e.lst): head=*[0xC90]; slot=head+164; lo=[slot];
 * hi=[slot+4]; call with r2=0x4C957F2D / r3=0x5851F42D → helper VA 0x1E2B948.
 * Next-insn rule AUTHORITATIVE: target = call_site+4 + unsigned tag = 0x1E2A9BC+4+0xF88 =
 * 0x1E2B948 (NOT naive base+rel, which would give 0x1E2B926); no units.json row at the target
 * → declare-only extern. Post-call per .lst: r3=r0−4294967295 (≡ ret+1 mod 2^32, i.e. ret−(−1));
 * r0=r1+r2+c with r2=0 — renderer shows a "+c" carry operand that the soft draft does not model
 * (visible addends hi+0 encoded); stores [slot+4]=hi', [slot]=ret−(−1); returns hi'&0x7FFFFFFF.
 * Helper signature approximate (no helper .lst / units row — declare-only forever, size rule). */
extern uint32_t tk5_fatfs_call_b948(uint32_t lo, uint32_t hi, uint32_t magic_a, uint32_t magic_b); /* .lst +0x1e call → VA 0x1E2B948 (no units row — declare-only) */

uint32_t tk5_fatfs_slot_c90_bump64(void)
{
    uint32_t *head = *(uint32_t **)(uintptr_t)0xC90u;        /* .lst +0x2..+0x8: r0=lit 0xC90; r0=[r0+0] */
    uint32_t *slot = (uint32_t *)((uintptr_t)head + 164u);   /* .lst +0xa: r4=r0+164 */
    uint32_t lo = slot[0];                                   /* .lst +0xe: r0=[r4+0] */
    uint32_t hi = slot[1];                                   /* .lst +0x10: r1=[r4+4] */

    uint32_t ret = tk5_fatfs_call_b948(lo, hi, 0x4C957F2Du, 0x5851F42Du); /* .lst +0x12..+0x1e: magics in r2/r3; call → VA 0x1E2B948 */

    uint32_t lo_new = ret - 0xFFFFFFFFu;                     /* .lst +0x24: r3=r0−4294967295 (ret−(−1)) */
    uint32_t hi_new = hi + 0u;                               /* .lst +0x22/+0x28: r2=0; r0=r1+r2+c ("+c" carry operand unmodeled — soft draft) */
    slot[1] = hi_new;                                        /* .lst +0x2c: [r4+4]=r0 */
    uint32_t ret_masked = hi_new & 0x7FFFFFFFu;              /* .lst +0x2e: r0&=2147483647 */
    slot[0] = lo_new;                                        /* .lst +0x30: [r4+0]=r3 */
    return ret_masked;                                       /* .lst +0x32 epilogue {pc,r4}=[sp++]; returns masked hi' in r0 per CFG sketch */
}

/* Device-side draft of FUN_01e2b926 (Gate A stock_size=54 AUTHORITATIVE) — fully inline
 * cross-mul pack leaf (no calls). Args r0/r1/r2/r3; returns packed mid in r0 (r1 holds
 * accumulated hi sum at epilogue — soft host returns r0 only). INCLUDE_ASM keep. */
uint32_t tk5_fatfs_cross_mul_pack(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    uint32_t r1 = b * c;                                      /* .lst +0x2 */
    r1 += d * a;                                              /* .lst +0x4 */
    {
        uint32_t r3 = a >> 16;                                /* .lst +0x8 */
        uint32_t r4 = c >> 16;                                /* .lst +0xa */
        r1 += r4 * r3;                                        /* .lst +0xc */
        {
            uint32_t r0l = a & 0xffffu;                       /* .lst +0x10 */
            uint32_t r2l = c & 0xffffu;                       /* .lst +0x12 */
            uint32_t r5 = r2l * r0l;                          /* .lst +0x14 */
            uint32_t r6 = r5 >> 16;                           /* .lst +0x16 */
            r6 += r2l * r3;                                   /* .lst +0x18 */
            {
                uint32_t r2 = r6 >> 16;                       /* .lst +0x1c */
                r1 += r2;                                     /* .lst +0x1e */
                r2 = r6 & 0xffffu;                            /* .lst +0x20 */
                r2 += r4 * r0l;                               /* .lst +0x22 */
                r2 >>= 16;                                    /* .lst +0x26 */
                r1 += r2;                                     /* .lst +0x28 */
                r6 += r4 * r0l;                               /* .lst +0x2a */
                (void)r1; /* hi live in r1 at epilogue */
                return (r5 & 0xffffu) | ((r6 & 0xffffu) << 16); /* .lst +0x2e/+0x30 insert */
            }
        }
    }
}

/* Device-side NON_MATCHING draft of FUN_01e2bd22 (Gate A stock_size=54 AUTHORITATIVE) —
 * IEEE float→u32 extract leaf; fully inline (no helpers/calls). Soft-only under this repo:
 * INCLUDE_ASM owns flash (asm/FUN_01e2bd22.s); units.json kind stays asm — not flipped.
 * .lst (q32s-out/matching/disasm/FUN_01e2bd22.lst, nbytes=54): r1=a0; r0=0; if(r1<0) ret 0;
 * exp=uextra(r1,p:23,l:8); if(exp<127) ret 0; e=exp+(−127); r0=−1; if(e>31) ret −1;
 * mant=((a0&0x7FFFFF)|0x800000) via the .lst sequence r0=−1+0x800000 (≡0x7FFFFF), &=a0, |=0x800000;
 * if(e>22) → left-shift path r1=exp+(−150); r0<<=r1; rts; else right-shift path
 * r1=150−exp; r0>>=r1; rts. Host C shifts ≥32 are implementation-defined — the single q32s
 * shift insn is mirrored as-is (soft draft, NON_MATCHING). */
uint32_t tk5_fatfs_ieee_to_u32(uint32_t bits)
{
    uint32_t exp;                                     /* .lst +0x8 r2 = uextra(r1,p:23,l:8) */
    int32_t  e;                                       /* .lst +0x10 r3 = r2 + -127 (signed) */
    uint32_t r0;                                      /* .lst +0x2 r0 = 0 */

    r0 = 0u;                                          /* .lst +0x2 r0=0 */
    if ((int32_t)bits < 0)                            /* .lst +0x4 ifs (r1 < 0) → ret 0 */
        return 0u;
    exp = (bits >> 23) & 0xFFu;                       /* .lst +0x8 uextra(r1, p:23, l:8) */
    if (exp < 127u)                                   /* .lst +0xc if (r2 < 127) → ret 0 */
        return 0u;
    e = (int32_t)exp - 127;                           /* .lst +0x10 r3 = r2 + -127 */
    r0 = 0xFFFFFFFFu;                                 /* .lst +0x14 r0 = -1 */
    if (e > 31)                                       /* .lst +0x16 ifs (r3 > 31) → ret -1 */
        return 0xFFFFFFFFu;
    r0 = 0xFFFFFFFFu + 0x800000u;                     /* .lst +0x1a r0 = r0 + 8388608 (≡0x7FFFFF) */
    r0 &= bits;                                       /* .lst +0x1e r0 &= r1 */
    r0 |= 0x800000u;                                  /* .lst +0x20 r0 |= 8388608 → implicit leading bit */
    if (e > 22) {                                     /* .lst +0x22 ifs (r3 > 22) → left-shift path */
        uint32_t sh = exp - 150u;                     /* .lst +0x2e r1 = r2 + -150 */
        return (r0 << sh);                            /* .lst +0x32 r0 <<= r1; +0x34 rts */
    }
    {
        uint32_t sh = 150u - exp;                     /* .lst +0x26 r1 = 150 - r2 */
        r0 >>= sh;                                    /* .lst +0x2a r0 >>= r1 */
    }
    return r0;                                        /* .lst +0x2c/+0x34 rts */
}

/* Device-side draft of FUN_01e2b032 (Gate A stock_size=58 AUTHORITATIVE) — IEEE float
 * bit-pattern compare (−1/0/1). Fully inline. Abs > 0x7F800000 → −1; both zero → 0;
 * both-neg branch uses signed > ; else signed >= then equal→0 / unequal→1. INCLUDE_ASM keep. */
int32_t tk5_fatfs_ieee_cmp(uint32_t a, uint32_t b)
{
    uint32_t abs_a = a & 0x7FFFFFFFu;                 /* .lst +0x4: r3 = r2 & 0x7FFFFFFF */
    int32_t r0 = -1;                                  /* .lst +0x8: r0 = -1 */

    if (abs_a > 0x7F800000u)                          /* .lst +0xa: if (r3 > 2139095040) → +0x38 */
        return r0;
    {
        uint32_t abs_b = b & 0x7FFFFFFFu;             /* .lst +0x10: r4 = r1 & 0x7FFFFFFF */
        if (abs_b > 0x7F800000u)                      /* .lst +0x14: if (r4 > 2139095040) → +0x38 */
            return r0;
        if ((abs_a | abs_b) == 0u)                    /* .lst +0x1a/+0x1c: r3|=r4; if ==0 → +0x36 */
            return 0;
    }
    if ((int32_t)(a & b) < 0) {                       /* .lst +0x1e/+0x22: r3=r1&r2; ifs <0 → +0x2C */
        if ((int32_t)a > (int32_t)b)                  /* .lst +0x2c: ifs (r2 > r1) → +0x38 */
            return r0;
    } else {
        if (!((int32_t)a >= (int32_t)b))              /* .lst +0x26: ifs (r2 >= r1) → +0x30 else +0x2a */
            return r0;                                /* .lst +0x2a: early pop with r0=-1 */
    }
    r0 = 1;                                           /* .lst +0x30: r0 = 1 */
    if (a != b)                                       /* .lst +0x32: if (r2 != r1) → +0x38 */
        return r0;
    return 0;                                         /* .lst +0x36: r0 = 0; +0x38 epilogue */
}

/* Declare-only helper for FUN_01e2caf6 (.lst +0x1e enc `80 f3`, tag unsigned 34976):
 * next-insn rule AUTHORITATIVE → call_site+4+tag = 0x1E2CAF6+0x1e+4+34976 =
 * 0x1E353B8 (printf-verified); units.json row FUN_01e353b8 stock_va=31675320
 * (=0x1E353B8) stock_size=202 → outside Gate A of this leaf = declare-only.
 * ABI from .lst arg setup: r0=lim+118 (idx), r1=r4=slot ptr, r2=59 (magic). */
extern uint32_t tk5_fatfs_call_353b8(uint32_t idx, uint32_t *slot, uint32_t magic59);

/* Device-side NON_MATCHING draft of FUN_01e2caf6 (Gate A stock_size=58 AUTHORITATIVE) —
 * nibble mode probe leaf; soft-only. INCLUDE_ASM owns flash (asm/FUN_01e2caf6.s, report.json
 * identical 58/58); units.json kind stays asm — not flipped. Prologue +0x0 {[--sp]={rets,r4}}
 * and r4=r0 (+0xa) frame mechanics not modeled in host C (consistent with sibling drafts). */
uint32_t tk5_fatfs_nibble_mode_probe(uint32_t *slot, uint32_t lim)
{
    volatile uint8_t *b = (volatile uint8_t *)(uintptr_t)0x10F6u; /* .lst +0x2: r2=lit 4342=0x10F6 */
    uint32_t nibble = ((uint32_t)b[1]) & 15u;           /* .lst +0x8 b[r2+1]; +0xc r2=r2&15 */

    if (nibble <= lim)                                  /* .lst +0x10 r0=0; +0x12 if(r2<=r1) goto epilogue → ret 0 */
        return 0u;

    uint32_t r = tk5_fatfs_call_353b8(lim + 118u, slot, 59u); /* .lst +0x16 r0=r1+118; +0x1a r2=59; +0x1c r1=r4(slot); +0x1e call → VA 0x1E353B8 */
    if (r != 59u)                                       /* .lst +0x22: if(r0!=59) goto r0=0 (+0x36) → ret 0 */
        return 0u;

    {
        volatile uint8_t *sb = (volatile uint8_t *)(uintptr_t)slot;
        uint32_t flag = sb[38];                         /* .lst +0x26: r0=b[r4+38] (u) */
        flag &= 0xF0u;                                  /* .lst +0x2a: r1=r0&240 */
        return (flag == 0xA0u) ? 1u : 0u;               /* .lst +0x2e r0=1; +0x30 if(r1==160) goto epilogue; else fallthrough +0x36 r0=0 */
    }
}

/* Device-side NON_MATCHING draft of FUN_01e2c9a6 (Gate A stock_size=74 AUTHORITATIVE) —
 * slot-list walk leaf; fully inline closed CFG (zero calls), triple epilogue {pc,r5,r4}
 * at +0x3c/+0x40/+0x48. Arity from .lst prologue save set ({rets,r5,r4} only ⇒ r5/r4 are
 * callee-saved scratch; r1/r3 zero-init in-function, r2=0x1FC0 RAM base set in-function):
 * r0 is the SOLE live-in (tested at +0x2e/+0x34 before any write) ⇒ arity 1. Returns r0.
 * Byte-exact sequence stays in Gate A asm (asm/FUN_01e2c9a6.s); INCLUDE_ASM keep;
 * units.json kind not flipped. Semantics of the 254/255 arg tests UNVERIFIED —
 * immediates evidenced from .lst only. */
uint32_t tk5_fatfs_slot_walk_c9a6(uint32_t arg)
{
    const uintptr_t base = 0x1FC0u;                                   /* .lst +0x2: r2=8128(0x1FC0) */
    uint32_t total = 0u;                                              /* .lst +0xc: r3=0 */
    uint32_t node = *(volatile uint32_t *)(uintptr_t)(base + 0u);     /* .lst +0x8: r4=[r2+0] head */

    while (node != 0u) {                                              /* .lst +0xe entry / +0x20 bottom-test loop */
        uint32_t f12 = *(volatile uint32_t *)(uintptr_t)(node + 12u); /* .lst +0x10: r5=[r4+12] */
        if (f12 != 255u)                                              /* .lst +0x12: if(r5==255) goto +0x1E — skip this node's byte */
            total += *(volatile uint8_t *)(uintptr_t)(node + 1238u);  /* .lst +0x18..+0x1c: r5=b[r4+1238]; r3+=r5 */
        node = *(volatile uint32_t *)(uintptr_t)(node + 0u);          /* .lst +0x1e: r4=[r4+0] next */
    }

    uint32_t cap = *(volatile uint8_t *)(uintptr_t)(base + 538u);     /* .lst +0x22: r2=b[r2+538] */
    uint32_t remaining = 0u;                                          /* .lst +0xa: r1=0 init (cap==0 path keeps it) */
    uint32_t negative = 0u;
    if (cap != 0u) {                                                  /* .lst +0x26: if(r2==0) goto +0x2E — skip math */
        remaining = cap - total;                                      /* .lst +0x28: r1=r2-r3 (u32 wrap) */
        negative = ((int32_t)remaining < 0) ? 1u : 0u;                /* .lst +0x2a: ifs(r1<0) signed test */
    }

    if (negative || arg == 254u)                                      /* .lst +0x2e→+0x3E / +0x2a→+0x3E fail paths */
        return 0u;                                                    /* .lst +0x3e..+0x40: r0=0; epi */
    if (arg == 255u)                                                  /* .lst +0x34 */
        return 1u;                                                    /* .lst +0x3a..+0x3c: r0=1; epi */
    return (cap != 0u) ? remaining : 1u;                              /* .lst +0x42..+0x48: r0=1; if(r2==0) keep 1; else r0=r1 (+0x46) */
}

/* Device-side NON_MATCHING draft of FUN_01e2fafc (Gate A stock_size=28 AUTHORITATIVE —
 * census all-fns-ge1.txt:876 size=28 IDENTICAL to .lst nbytes) — head RMW leaf; zero calls,
 * fully inline, bare rts epilogue @+0x1a. Arity from .lst: NO prologue saves ⇒ r0/r1/r2 all
 * caller-saved scratch; r0 live-in (read at +0xc before any write), r1/r2 built in-function.
 * Returns reconstructed r0 — LIVE at rts (+0x14 merge result), so uint32_t return per bite
 * rule "(void) only if r0 dead"; stock exit state preserved exactly. Byte-exact sequence
 * stays in Gate A asm (asm/FUN_01e2fafc.s); INCLUDE_ASM keep; units.json kind not flipped. */
uint32_t tk5_fatfs_head1104_half_rmw(uint32_t bit14_src)
{
    volatile uint32_t *const headp = (volatile uint32_t *)(uintptr_t)0x1104u;      /* .lst +0x0..+0x6: r1=0x1104; r1=[r1+0] */
    volatile uint16_t *const hp = (volatile uint16_t *)(uintptr_t)(*headp + 314u); /* .lst +0x8/+0x16: h[r1+314] load AND store share one base read, as stock does */

    uint32_t r2 = *hp;                                    /* .lst +0x8: r2 = h[r1+314] (u), zero-extended */
    uint32_t r0 = (bit14_src << 14) & 0x4000u;            /* .lst +0xc/+0xe: r0=r0<<14; r0&=16384 — only input bit 0 can reach bit 14 */
    r2 &= ~0x4000u;                                       /* .lst +0x12: r2 &= 4294950911 (0xFFFFBFFF) — clear stored bit 14 */
    r0 |= r2;                                             /* .lst +0x14: r0 |= r2 */
    *hp = (uint16_t)r0;                                   /* .lst +0x16: h[r1+314]=r0 — halfword store truncates to 16 bits, as stock does */
    return r0;                                            /* .lst +0x1a: bare rts — live-out r0 = merged value */
}

/* Device-side NON_MATCHING draft of FUN_01e2faea (Gate A stock_size=18 AUTHORITATIVE —
 * census all-fns-ge1.txt:1071 size=18 IDENTICAL to .lst nbytes; byte-count cross-check
 * 6+2+4+4+2 = 18 ✓) — head byte-pair store leaf; zero calls, fully inline, bare rts @+0x10.
 * Arity RE-DERIVED from .lst per brief: NO prologue saves ⇒ all regs caller-saved scratch;
 * r0 AND r1 live-in (read at +0x8/+0xc before any write), neither rebuilt ⇒ void(uint32_t,
 * uint32_t) faithful — no live-out to model. Byte-store truncation modeled via (uint8_t) cast.
 * Byte-exact sequence stays in Gate A asm (asm/FUN_01e2faea.s); INCLUDE_ASM keep;
 * units.json kind not flipped. */
void tk5_fatfs_head1104_byte_pair_faea(uint32_t lo_r0, uint32_t hi_r1)
{
    volatile uint32_t *const headp = (volatile uint32_t *)(uintptr_t)0x1104u;    /* .lst +0x0..+0x6: r2=0x1104; r2=[r2+0] */
    volatile uint8_t *const head = (volatile uint8_t *)(uintptr_t)*headp;        /* one head read, as stock does — byte-store base */

    head[311] = (uint8_t)lo_r0;                                                   /* .lst +0x8: b[r2+311]=r0 */
    head[310] = (uint8_t)hi_r1;                                                   /* .lst +0xc: b[r2+310]=r1 */
}                                                                                 /* .lst +0x10: bare rts — regs untouched, memory written only */

/* Device-side NON_MATCHING draft of FUN_01e2fad6 (Gate A stock_size=20 AUTHORITATIVE —
 * census all-fns-ge1.txt:1027 size=20 IDENTICAL to .lst nbytes; byte-count cross-check
 * 6+2+2+4+4+2 = 20 ✓) — head bit-clear byte-pair store leaf; zero calls, fully inline,
 * bare rts @+0x12. Arity RE-DERIVED from .lst per brief: NO prologue saves ⇒ all regs
 * caller-saved scratch; r0 live-in (masked at +0x8 before stores), r1 built in-function
 * (+0x0/+0x6); regs not rebuilt ⇒ void(uint32_t v) faithful — no live-out. Byte-store
 * truncation modeled via (uint8_t) casts. Byte-exact sequence stays in Gate A asm
 * (asm/FUN_01e2fad6.s); INCLUDE_ASM keep; units.json kind not flipped. */
void tk5_fatfs_head1104_byte_clear_fad6(uint32_t v)
{
    volatile uint32_t *const headp = (volatile uint32_t *)(uintptr_t)0x1104u;    /* .lst +0x0..+0x6: r1=0x1104; r1=[r1+0] */
    volatile uint8_t *const head = (volatile uint8_t *)(uintptr_t)*headp;        /* one head read, as stock does — byte-store base */

    uint32_t r0 = v & ~8u;                                                        /* .lst +0x8: r0 &= 4294967287 (0xFFFFFFF7) — clear bit 3 */
    head[312] = (uint8_t)r0;                                                      /* .lst +0xa: b[r1+312]=r0 */
    head[313] = (uint8_t)r0;                                                      /* .lst +0xe: b[r1+313]=r0 — same masked r0, both stores as stock does */
}                                                                                 /* .lst +0x12: bare rts — regs untouched, memory written only */

/* Device-side NON_MATCHING draft of FUN_01e2cae2 (Gate A stock_size=20 AUTHORITATIVE —
 * census all-fns-ge1.txt:1025 size=20 IDENTICAL to .lst nbytes; byte-count cross-check
 * 6+4+4+4+2 = 20 ✓) — flag mask-and-writeback leaf; zero calls, fully inline, bare rts
 * @+0x12. Arity from .lst: NO prologue saves, no live-in args (r0 base imm +0x0, r1 built
 * in-function via load +0x6), regs not rebuilt ⇒ void(void) faithful. Stock does one byte
 * load → mask (&= 248/0xF8, clear low 3 bits) → writeback to the SAME absolute address
 * b[0x23B4+181]; modeled verbatim with volatile (stock re-reads RAM). Byte-exact sequence
 * stays in Gate A asm (asm/FUN_01e2cae2.s); INCLUDE_ASM keep; units.json kind not flipped. */
void tk5_fatfs_flag_and_cae2(void)
{
    volatile uint8_t *const flag = (volatile uint8_t *)(uintptr_t)(0x23B4u + 181u); /* .lst +0x0: r0=0x23B4; +0x6/+0xe: b[r0+181] load AND store share this one address */
    *flag &= 0xF8u;                                                               /* .lst +0xa/+0xe: r1&=248 (clear low 3 bits); b[r0+181]=r1 */
}                                                                                 /* .lst +0x12: bare rts — regs untouched, memory written only */

/* Device-side NON_MATCHING draft of FUN_01e2a98a (Gate A stock_size=20 AUTHORITATIVE —
 * census all-fns-ge1.txt:1023 size=20 IDENTICAL to .lst nbytes; byte-count cross-check
 * 6+2+2+4+4+2 = 20 ✓) — head clear+store leaf; zero calls, fully inline, bare rts @+0x12.
 * Arity RE-DERIVED from .lst per brief: NO prologue saves ⇒ all regs caller-saved scratch;
 * r0 live-in (stored at +0xe, never written in-function), r1/r2 built in-function (+0x0/+0x6/+0x8);
 * regs not rebuilt ⇒ void(uint32_t v) faithful — no live-out. BOTH stores are WORD stores
 * ([] opcode, 4B encodings at +0xa/+0xe) — modeled as volatile uint32_t lvalues, byte offsets
 * 168/164 verbatim (both 4-aligned). One head read feeds both stores, as stock does.
 * Byte-exact sequence stays in Gate A asm (asm/FUN_01e2a98a.s); INCLUDE_ASM keep; units.json kind not flipped. */
void tk5_fatfs_c90_store_a98a(uint32_t v)
{
    volatile uint32_t *const headp = (volatile uint32_t *)(uintptr_t)0xC90u;      /* .lst +0x0..+0x6: r1=0xC90; r1=[r1+0] */
    uintptr_t head = *headp;                                                      /* one head read, as stock does */

    *(volatile uint32_t *)(uintptr_t)(head + 168u) = 0u;                          /* .lst +0x8/+0xa: r2=0; [r1+168]=r2 — word clear */
    *(volatile uint32_t *)(uintptr_t)(head + 164u) = v;                           /* .lst +0xe: [r1+164]=r0 — live-in word store */
}                                                                                 /* .lst +0x12: bare rts — regs untouched, memory written only */

/* Device-side NON_MATCHING draft of FUN_01e2e99a (Gate A stock_size=16 AUTHORITATIVE —
 * census all-fns-ge1.txt:1123 size=16 IDENTICAL to .lst nbytes; byte-count cross-check
 * 2+4+2+2+4+2 = 16 ✓) — big-endian byte-pair store leaf; zero calls, fully inline, bare
 * rts @+0xe. Arity RE-DERIVED from .lst: NO prologue saves ⇒ r0/r1/r2 ALL live-in (base
 * pointer read at +0x2/+0xa, index incremented at +0x6, value split at +0x0/+0xa — none
 * written before first use), r3 built in-function; regs not rebuilt ⇒ void(...) faithful.
 * Caller-provided base ptr per brief (repo precedent: dual_tail_41ec2 takes caller bufs).
 * Byte-exact sequence stays in Gate A asm (asm/FUN_01e2e99a.s); INCLUDE_ASM keep; units.json kind not flipped. */
void tk5_fatfs_be_store16_e99a(uint8_t *base, uint32_t idx, uint32_t v)
{
    base[idx] = (uint8_t)(v >> 8);            /* .lst +0x0/+0x2: r3=r2>>8; b[r0+r1]=r3 — hi byte first, (uint8_t) models byte-store truncation */
    uint32_t at = idx + 1u;                   /* .lst +0x6/+0x8: r1+=1; r1=r1.l(u) — extension semantics UNVERIFIED, modeled as plain +1 per brief */
    base[at] = (uint8_t)v;                    /* .lst +0xa: b[r0+r1]=r2 — lo byte at idx+1 */
}                                            /* .lst +0xe: bare rts — regs untouched, memory written only */
