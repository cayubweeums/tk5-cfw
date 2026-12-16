/* NON_MATCHING — fuel path; FUN_01e0774a LUT interpolate + host helpers.
 *
 * Gate B: documentation-grade for device leaf. Stock owner remains
 * asm/FUN_01e0774a.s (kind=asm, INCLUDE_ASM, stock_size=80).
 * Do NOT flip units.json. LUT VA 0x1E38558 (11×8B segs).
 *
 * .lst: mv<330→0; mv>405→100; else walk segs [lo,pct_lo]/[hi,pct_hi] and lerp.
 */
#include "fuel_fw.h"

#include <stdint.h>

/* Same floors as parity/ycbt_battery.h — keep in sync. */
#define TK5_BAT_FLOOR_MV 0x014Au /* 330 */
#define TK5_BAT_CEIL_MV  0x0195u /* 405 — .lst uses >405 */

typedef struct {
    int32_t mv_lo;
    int32_t pct_lo;
    int32_t mv_hi;
    int32_t pct_hi;
} tk5_fuel_seg_t;

/* Cite-only: stock table lives at 0x1E38558 in app.bin — not copied here. */
extern const tk5_fuel_seg_t tk5_fuel_lut[11];
extern uint32_t tk5_adc_vbat_mv(void); /* .lst call @+0x2 */

int tk5_fuel_pct_in_range(uint16_t mv_units)
{
    if (mv_units < TK5_BAT_FLOOR_MV)
        return 0;
    if (mv_units > TK5_BAT_CEIL_MV)
        return 100;
    return -1; /* use 11-seg LUT */
}

int tk5_fuel_hysteresis_should_write(uint8_t stored, uint8_t new_pct)
{
    return stored != new_pct;
}

/* Device-side draft of FUN_01e0774a — NON_MATCHING; INCLUDE_ASM owns flash. */
uint8_t tk5_fuel_pct_from_mv(uint32_t mv)
{
    uint32_t i;
    int32_t  pct;

    if (mv < 330u)
        return 0;
    if (mv > 405u)
        return 100;

    for (i = 0; i <= 10u; i++) {
        const tk5_fuel_seg_t *s = &tk5_fuel_lut[i];
        if (mv < (uint32_t)s->mv_lo)
            continue;
        if (mv >= (uint32_t)s->mv_hi)
            continue;
        /* .lst 0x3e–0x4a: pct = pct_lo + (mv-lo)*(pct_hi-pct_lo)/(hi-lo) */
        pct = s->pct_lo
            + (int32_t)(((int32_t)mv - s->mv_lo) * (s->pct_hi - s->pct_lo)
                        / (s->mv_hi - s->mv_lo));
        return (uint8_t)pct;
    }
    return 0;
}

uint8_t tk5_fuel_pct_read(void)
{
    return tk5_fuel_pct_from_mv(tk5_adc_vbat_mv());
}

/* Device-side draft of FUN_01e075ea (10B) — read b[0xb11]. INCLUDE_ASM keep. */
uint8_t tk5_fuel_pct_ram(void)
{
    return *(volatile uint8_t *)(uintptr_t)(TK5_BATTERY_PCT_RAM); /* .lst: b[0xb10+1] */
}

/* Device-side draft of FUN_01e07940 (20B) — hysteresis write @0xb11.
 * .lst: call helper; [r1+204]=r0; call; r3=b[0x3cb0+200]. Fall-through/
 * ROM helpers declare-only. INCLUDE_ASM keep. */
extern uint8_t tk5_fuel_compute_pct(void); /* .lst call @+0 */

void tk5_fuel_pct_hysteresis_write(void)
{
    uint8_t stored = tk5_fuel_pct_ram();
    uint8_t neu = tk5_fuel_compute_pct();

    if (tk5_fuel_hysteresis_should_write(stored, neu))
        *(volatile uint8_t *)(uintptr_t)(TK5_BATTERY_PCT_RAM) = neu;
}

/* Device-side draft of FUN_01e07678 (210B) — filtered mV path.
 * .lst: sample→scale calls (declare-only); branch on % @0xb11 and
 * flags @0x3cb0+200/+44; writes filter state @0xb10+16. INCLUDE_ASM keep. */
extern uint32_t tk5_fuel_sample_raw(void);     /* .lst call @+0 */
extern uint32_t tk5_fuel_scale_mv(uint32_t r); /* .lst ROM helpers */

uint32_t tk5_fuel_filtered_mv(void)
{
    uint8_t  pct = tk5_fuel_pct_ram();
    uint32_t raw = tk5_fuel_sample_raw();
    uint32_t mv  = tk5_fuel_scale_mv(raw);

    /* Documentation-grade: stock applies %/flag-gated filter coeffs then
     * returns lo16. Exact coeff table + ROM calls stay INCLUDE_ASM. */
    (void)pct;
    return mv & 0xffffu;
}

/* Device-side draft of FUN_01e09590 (14B) — charge bit (b[0x1a1819]>>3)&1. */
#define TK5_CHARGE_FLAG_RAM 0x1a1819u

int tk5_charge_flag(void)
{
    uint8_t b = *(volatile uint8_t *)(uintptr_t)TK5_CHARGE_FLAG_RAM;
    return (int)((b >> 3) & 1u); /* .lst: uextra(b, p:3, l:1) */
}

/* Device-side draft of FUN_01e07650 (40B) — float EMA into *out.
 * .lst: f0=to_float(sample); f1=mul(1.0f, alpha); f2=to_float(*out);
 * *out = fma/combine(f0,f1,f2). ROM float helpers declare-only. INCLUDE_ASM. */
extern uint32_t tk5_fuel_f_from_u(uint32_t u);              /* .lst @+0x6 */
extern uint32_t tk5_fuel_f_mul(uint32_t a, uint32_t b);      /* .lst @+0x12 */
extern uint32_t tk5_fuel_f_combine(uint32_t a, uint32_t b);  /* .lst @+0x20 */

void tk5_fuel_float_ema(uint32_t sample, uint32_t alpha, uint32_t *out)
{
    uint32_t f0;
    uint32_t f1;
    uint32_t f2;

    f0 = tk5_fuel_f_from_u(sample);              /* .lst 0x6 */
    f1 = tk5_fuel_f_mul(0x3f800000u, alpha);     /* .lst 0xc–0x12 lit 1.0f */
    f2 = tk5_fuel_f_from_u(*out);                /* .lst 0x16–0x18 */
    *out = tk5_fuel_f_combine(f0, f1);           /* .lst 0x1c–0x24; f2 used in ROM */
    (void)f2;
}

/* Device-side draft of FUN_01e07954 (Gate A 42) — track byte @0xb10+1.
 * .lst: r3==0 → store when sample < stored (min); else store when sample >
 * stored (max); if changed arm helper (body past Gate A). INCLUDE_ASM keep. */
uint8_t tk5_fuel_min_track(uint8_t sample, uint32_t mode_ge)
{
    volatile uint8_t *base = (volatile uint8_t *)(uintptr_t)0xb10u;
    uint8_t stored = base[1]; /* .lst +0x6 */
    uint8_t neu = stored;

    if (mode_ge == 0u) {                 /* .lst +0x8 → +0x10: store if sample < stored */
        if (sample < stored)
            neu = sample;
    } else {                             /* .lst +0xa: store if sample > stored */
        if (sample > stored)
            neu = sample;
    }
    if (neu != stored) {
        base[1] = neu;                   /* .lst +0x14 */
        tk5_fuel_min_changed_arm(neu);   /* .lst +0x1c… Gate A truncates */
    }
    return neu;
}

/* Declare-only: .lst call + tail goto outside Gate A invent. */
void tk5_charge_bits_pre(void);
void tk5_charge_bits_post(void);

/* Device-side draft of FUN_01e0e380 (Gate A 44) — OR bit mask into @0x1A1850.
 * .lst: mask=1<<r0; hi=mask>>8; store b[+8]/b[+9]; OR into b[+0]/b[+1].
 * Near charge flag @0x1a1819. INCLUDE_ASM keep. */
void tk5_charge_bits_or(uint32_t bit)
{
    volatile uint8_t *base = (volatile uint8_t *)(uintptr_t)0x1A1850u;
    uint32_t mask = 1u << bit;                                   /* .lst r4 = 1<<r0 */
    uint32_t hi = mask >> 8;                                     /* .lst r5 = r4>>8 */

    tk5_charge_bits_pre();                                       /* .lst call + csync */
    base[9] = (uint8_t)hi;                                       /* .lst b[+9]=r5 */
    base[8] = (uint8_t)mask;                                     /* .lst b[+8]=r4 */
    base[1] = (uint8_t)(base[1] | (uint8_t)hi);                  /* .lst OR hi */
    base[0] = (uint8_t)(base[0] | (uint8_t)mask);                /* .lst OR lo */
    tk5_charge_bits_post();                                      /* .lst tail goto */
}

/* Device-side draft of FUN_01e261da (Gate A 44) — gate on [0x3AB0+304], else -127.
 * .lst: if [0x3AB0+304]==0 → r0=129 sx; else call *[0xB10+256](b[+236],62,arg,1); sx ret.
 * INCLUDE_ASM keep; units.json not flipped. */
int32_t tk5_fuel_bank_dispatch_or_129(uint32_t arg)
{
    volatile uint32_t *slot =
        (volatile uint32_t *)(uintptr_t)(0x3ab0u + 304u);
    volatile uint8_t *bank = (volatile uint8_t *)(uintptr_t)0xb10u;
    uint32_t (*cb)(uint32_t, uint32_t, uint32_t, uint32_t);
    uint32_t ret;

    if (*slot == 0u) {                                           /* .lst +0xe */
        ret = 129u;                                              /* .lst +0x26 */
        return (int32_t)(int8_t)(uint8_t)ret;                    /* .lst +0x28 sx */
    }
    cb = (uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))
        (uintptr_t)*(volatile uint32_t *)(bank + 256);           /* .lst +0x1a */
    if (cb == 0)
        return (int32_t)(int8_t)129;
    ret = cb((uint32_t)bank[236], 62u, arg, 1u);                 /* .lst +0x16..0x22 */
    return (int32_t)(int8_t)(uint8_t)ret;                        /* .lst +0x28 sx */
}

/* Device-side draft of FUN_01e0209e (Gate A stock_size=50 AUTHORITATIVE) —
 * slot table @0x4B70 indexed by bit1 of meta@0x4CD8+5; compare meta word vs
 * (slot[1]*meta[4])/100 + slot[0]. Fully inline; INCLUDE_ASM keep. */
uint32_t tk5_fuel_slot_thresh_gt(void)
{
    volatile uint8_t *meta = (volatile uint8_t *)(uintptr_t)(0x4b70u + 360u); /* .lst +0x0..+0x6: r0=0x4B70; r1=r0+360 */
    uint32_t idx = ((uint32_t)meta[5] >> 1) & 1u;                             /* .lst +0xa..+0xc: uextra(b[+5], p:1, l:1) */
    volatile uint32_t *slot =
        (volatile uint32_t *)(uintptr_t)(0x4b70u + idx * 12u);                /* .lst +0x10..+0x12: r0 += r2*12 */
    uint32_t scaled =
        (slot[1] * (uint32_t)meta[4]) / 100u + slot[0];                       /* .lst +0x16..+0x26 */
    uint32_t thresh = *(volatile uint32_t *)(uintptr_t)meta;                  /* .lst +0x1e: r1=[r1+0] */

    return (thresh > scaled) ? 1u : 0u;                                       /* .lst +0x28..+0x2e */
}

/* Device-side draft of FUN_01e03126 (Gate A stock_size=34 AUTHORITATIVE) —
 * .lst: r1=*[0x3EA0+44]; if null: if out_half then *out_half=0; ret 0.
 * Else: if out_half then *out_half=b[r1+9]; r1=[r1+4]; ret r1.
 * Fully inline rts; INCLUDE_ASM keep; units.json not flipped. */
uint32_t tk5_fuel_byte9_store_03126(uint16_t *out_half)
{
    volatile uint8_t *obj =
        (volatile uint8_t *)(uintptr_t)*(volatile uint32_t *)(uintptr_t)(0x3EA0u + 44u); /* .lst +0x0..+0x6 */

    if (obj == 0) {                                                          /* .lst +0x8 */
        if (out_half != 0)                                                   /* .lst +0x14 */
            *out_half = 0;                                                   /* .lst +0x16..+0x18 */
        return 0u;                                                           /* .lst +0x1c..+0x20 */
    }
    if (out_half != 0) {                                                     /* .lst +0xa */
        *out_half = (uint16_t)obj[9];                                        /* .lst +0xc..+0xe b[+9] → h[r0] */
    }
    return *(volatile uint32_t *)(uintptr_t)(obj + 4);                       /* .lst +0x10..+0x20 [r1+4] */
}

/* Device-side draft of FUN_01e0214e (Gate A stock_size=78 AUTHORITATIVE).
 * .lst: magic 0x55AAAA55 on stack; helpers @0x1E02040 (twice: base / base+12);
 * clear bit1 of meta@0x4B70+360+5; call @0x1E020D0(sp,4,[base]); idx=bit1;
 * meta[0]=slot[idx]+4; ROM memset @0x2104DA2(base+24,0,256). INCLUDE_ASM keep. */
extern void tk5_fuel_call_01f10(uint32_t r0, uint32_t r1); /* .lst +0x2a/+0x48 → VA 0x1E01F10 */
extern void tk5_fuel_call_020d0(uint32_t a, uint32_t b, uint32_t c); /* declare-only VA 0x1E020D0 */
extern void tk5_fuel_rom_memset_04da2(uint32_t dst, uint32_t val, uint32_t len); /* ROM VA 0x2104DA2 */

/* Device-side NON_MATCHING draft of FUN_01e02040 (Gate A stock_size=94 @ 0x1E02040).
 * Bit4 of b[0x4B70+365] selects >>8 vs >>12 walk over [obj]; each step calls @0x1E01F10
 * (next-insn both sites); then h[obj+8]=0. Helper declare-only. INCLUDE_ASM keep. */
void tk5_fuel_call_02040(uint32_t obj)
{
    uint32_t r0 = *(volatile uint32_t *)(uintptr_t)(obj + 4u); /* .lst +0x4 [r0+4] */
    uint32_t flag = *(volatile uint8_t *)(uintptr_t)(0x4B70u + 365u); /* .lst +0x6..+0xc */
    uint32_t cur = *(volatile uint32_t *)(uintptr_t)obj; /* .lst +0x10 [r8+0] */
    uint32_t n;
    uint32_t i;
    uint32_t prev;

    if ((flag & 4u) != 0u) { /* .lst +0x14 → +0x3a */
        n = (uint32_t)(uint16_t)(r0 >> 8); /* .lst +0x3a/+0x3c */
        if (n == 0u) /* .lst +0x3e */
            goto done;
        i = 1u; /* .lst +0x40 r4=1 */
        do {
            tk5_fuel_call_01f10(204u, cur & 0xFFFFFF00u); /* .lst +0x42..+0x48 → 0x1E01F10 */
            prev = (uint32_t)(uint16_t)i; /* .lst +0x4a r0=r4.l */
            i = prev + 1u; /* .lst +0x4c */
            cur += 256u; /* .lst +0x4e */
        } while (prev < n); /* .lst +0x52: if (r0 < r6) */
    } else {
        n = (uint32_t)(uint16_t)(r0 >> 12); /* .lst +0x18/+0x1a */
        if (n == 0u) /* .lst +0x1c */
            goto done;
        i = 1u; /* .lst +0x1e r7=1 */
        do {
            tk5_fuel_call_01f10(200u, cur & 0xFFFFF000u); /* .lst +0x20..+0x2a → 0x1E01F10 */
            prev = (uint32_t)(uint16_t)i; /* .lst +0x2c */
            i = prev + 1u; /* .lst +0x2e */
            cur += 4096u; /* .lst +0x30 */
        } while (prev < n); /* .lst +0x34: if (r0 < r6) */
    }

done:
    *(volatile uint16_t *)(uintptr_t)(obj + 8u) = 0u; /* .lst +0x56/+0x58 h[r8+8]=0 */
}

void tk5_fuel_slot_init_0214e(void)
{
    uint32_t magic = 0x55AAAA55u;                                            /* .lst +0x4..+0xa */
    volatile uint8_t *base = (volatile uint8_t *)(uintptr_t)0x4B70u;          /* .lst +0xc r4 */
    volatile uint8_t *meta = base + 360;                                     /* .lst +0x1a r5=r4+360 */
    uint32_t idx;
    uint32_t slot0;

    tk5_fuel_call_02040((uint32_t)(uintptr_t)base);                          /* .lst +0x12..+0x14 */
    tk5_fuel_call_02040((uint32_t)(uintptr_t)(base + 12));                   /* .lst +0x16..+0x18 */
    meta[5] = (uint8_t)((uint32_t)meta[5] & ~2u);                            /* .lst +0x1e..+0x22 */
    tk5_fuel_call_020d0((uint32_t)(uintptr_t)&magic, 4u,
                        *(volatile uint32_t *)(uintptr_t)base);              /* .lst +0x24..+0x2a */
    idx = ((uint32_t)meta[5] >> 1) & 1u;                                     /* .lst +0x2c..+0x2e */
    slot0 = *(volatile uint32_t *)(uintptr_t)(0x4B70u + idx * 12u);           /* .lst +0x32..+0x36 */
    *(volatile uint32_t *)(uintptr_t)meta = slot0 + 4u;                       /* .lst +0x3a..+0x3c */
    tk5_fuel_rom_memset_04da2((uint32_t)(uintptr_t)(base + 24), 0u, 256u);   /* .lst +0x3e..+0x46 */
}

/* Device-side draft of FUN_01e0779a (Gate A stock_size=28 AUTHORITATIVE).
 * .lst: r0=0xB10; r1=b[r0+1]; r0=0; if (r1<5) goto ret; else r0=(r1-5)/10 (s);
 * r0=r0.b0 (u); rts. Zero-call fully inline. INCLUDE_ASM keep. */
uint32_t tk5_fuel_b10_scaled_div(void)
{
    uint8_t v = *(volatile uint8_t *)(uintptr_t)(0xB10u + 1u); /* .lst +0x0..+0x6 */
    int32_t r0 = 0;                                            /* .lst +0x8 */

    if (!(v < 5u)) {                                           /* .lst +0xa */
        r0 = ((int32_t)v - 5) / 10;                            /* .lst +0xe..+0x14 signed / */
    }
    return (uint32_t)(uint8_t)r0;                              /* .lst +0x18 r0.b0 (u) */
}

/* Device-side NON_MATCHING draft of FUN_01e44612 (Gate A stock_size=28 @ 0x1E44612).
 * q starts 0; while dividend/(q+1) > thresh and q<=lim after bump: bump q; return q.b0.
 * Zero-call {pc,r4}. INCLUDE_ASM keep. */
uint32_t tk5_fuel_u8_quot_loop_4612(uint32_t dividend, uint32_t thresh, uint32_t lim)
{
    uint32_t q = 0u;                                           /* .lst +0x2: r3=0 */
    uint32_t quot;

    for (;;) {
        quot = dividend / ((q & 0xffu) + 1u);                  /* .lst +0x4..+0x8: r4=r3.b0+1; r4=r0/r4 */
        if (quot <= thresh)                                    /* .lst +0xc: if (r4<=r1) → done */
            break;
        q += 1u;                                               /* .lst +0x10 */
        if ((q & 0xffu) > (lim & 0xffu))                       /* .lst +0x12..+0x14: if (r3.b0<=r2) loop */
            break;
    }
    return q & 0xffu;                                          /* .lst +0x18: r0=r3.b0 */
}
