/* Battery fuel gauge pure logic: exact stock 12-point LUT, linear interpolation,
 * pure-integer EMA step, VBAT average step, and directional hysteresis.
 *
 * Verified against stock 1.20 app.bin (0x01E38550..0x01E385AF) and disassembly
 * (fn_01e0774a, fn_01e0779a, fn_01e077b6, fn_01e07922 / .L_01e07940).
 */
#include "tk5/power.h"

/* Exact 12-point battery voltage-to-percent table from stock 1.20 app.bin:
 *   0x01E38550..0x01E385AF (fn_01e0774a starts r2 at ro_01e38558 = index 1
 *   and reads [r2-8]/[r2-4] as segment low point, [r2+0]/[r2+4] as high point). */
const tk5_fuel_lut_point_t tk5_power_fuel_lut[TK5_POWER_LUT_POINTS] = {
    { 330,   0 },
    { 360,   5 },
    { 363,  10 },
    { 367,  20 },
    { 371,  30 },
    { 375,  40 },
    { 380,  50 },
    { 385,  60 },
    { 390,  70 },
    { 396,  80 },
    { 401,  90 },
    { 406, 100 }
};

uint8_t tk5_power_pct_from_mv(uint32_t mv_10mv)
{
    size_t i;

    if (mv_10mv < TK5_POWER_MV_FLOOR) {
        return 0u;
    }
    if (mv_10mv > TK5_POWER_MV_CEIL) {
        return 100u;
    }

    for (i = 0u; i < TK5_POWER_LUT_SEGS; ++i) {
        int32_t mv_lo  = tk5_power_fuel_lut[i].mv;
        int32_t mv_hi  = tk5_power_fuel_lut[i + 1u].mv;
        int32_t mv_s   = (int32_t)mv_10mv;

        if (mv_s < mv_lo || mv_s >= mv_hi) {
            continue;
        }
        {
            int32_t pct_lo = tk5_power_fuel_lut[i].pct;
            int32_t pct_hi = tk5_power_fuel_lut[i + 1u].pct;
            int32_t delta  = ((mv_s - mv_lo) * (pct_hi - pct_lo)) / (mv_hi - mv_lo);
            return (uint8_t)(pct_lo + delta);
        }
    }
    return 0u;
}

uint8_t tk5_power_scaled_level(uint8_t pct)
{
    if (pct < 5u) {
        return 0u;
    }
    return (uint8_t)(((int32_t)pct - 5) / 10);
}

int tk5_power_charge_from_status(uint8_t status_byte)
{
    return (int)((status_byte >> 3) & 1u);
}

#if defined(TK5_HOST_TEST)
/* Host-only filters — tip-dead (no fn_* reachability); keep out of tip TUs. */
uint32_t tk5_power_ema_step(uint32_t prev, uint32_t sample,
                            uint32_t alpha_num, uint32_t alpha_den)
{
    if (alpha_den == 0u || alpha_num == 0u) {
        return prev;
    }
    if (alpha_num >= alpha_den) {
        return sample;
    }
    if (sample >= prev) {
        uint32_t diff = sample - prev;
        return prev + (diff * alpha_num) / alpha_den;
    } else {
        uint32_t diff = prev - sample;
        return prev - (diff * alpha_num) / alpha_den;
    }
}

uint16_t tk5_power_vbat_avg_step(uint16_t prev_mv, uint16_t sample_mv)
{
    if (prev_mv == 0u) {
        return sample_mv;
    }
    return (uint16_t)(((uint32_t)prev_mv + (uint32_t)sample_mv) >> 1);
}

int tk5_power_hysteresis_should_write(uint8_t stored_pct,
                                      uint8_t new_pct,
                                      uint8_t is_charging)
{
    if (is_charging != 0u) {
        return (new_pct > stored_pct) ? 1 : 0;
    }
    return (new_pct < stored_pct) ? 1 : 0;
}

uint8_t tk5_power_hysteresis_step(uint8_t stored_pct,
                                  uint8_t new_pct,
                                  uint8_t is_charging)
{
    return tk5_power_hysteresis_should_write(stored_pct, new_pct, is_charging)
               ? new_pct
               : stored_pct;
}

int tk5_power_pct_in_range(uint16_t mv_10mv)
{
    if (mv_10mv < (uint16_t)TK5_POWER_MV_FLOOR) {
        return 0;
    }
    if (mv_10mv > (uint16_t)TK5_POWER_MV_CEIL) {
        return 100;
    }
    return -1;
}
#endif /* TK5_HOST_TEST */

/* Stock fn_01e0f01c / fn_01e0f068 word ops at g_ram_38b0+312. */
uint32_t tk5_power_mask_or(uint32_t word, uint32_t mask)
{
    return word | mask;
}

uint32_t tk5_power_mask_clear(uint32_t word, uint32_t mask)
{
    return word & ~mask;
}

/* Stock FUN_01e44612: bump q while dividend/(q+1) > thresh and q<=lim. */
uint8_t tk5_power_u8_quot_loop(uint32_t dividend, uint32_t thresh, uint32_t lim)
{
    uint32_t q = 0u;

    for (;;) {
        uint32_t quot = dividend / ((q & 0xffu) + 1u);
        if (quot <= thresh) {
            break;
        }
        q += 1u;
        if ((q & 0xffu) > (lim & 0xffu)) {
            break;
        }
    }
    return (uint8_t)(q & 0xffu);
}

#if !defined(TK5_HOST_TEST)
#include "tk5/ram_layout.h"
#include "ac632n/mmio.h"
#include "ac632n/rom_api.h"

/* Stock ABI: sample via fn_01e07678 then LUT (ignores any caller-prepared r0). */
uint32_t fn_01e07678(void);

uint8_t fn_01e0774a(void)
{
    return tk5_power_pct_from_mv(fn_01e07678());
}

/* Stock ABI: return batt % at g_ram_0b10+1 (alias tk5_fuel_pct_ram). */
uint8_t fn_01e075ea(void)
{
    return g_ram_0b10[1];
}
uint8_t tk5_fuel_pct_ram(void) __attribute__((alias("fn_01e075ea")));

/* Stock ABI: scaled bar from g_ram_0b10+1 (alias tk5_fuel_b10_scaled_div). */
uint8_t fn_01e0779a(void)
{
    return tk5_power_scaled_level(g_ram_0b10[1]);
}
uint8_t tk5_fuel_b10_scaled_div(void) __attribute__((alias("fn_01e0779a")));

/* Stock fn_01e09590: (b[0x1A1819] >> 3) & 1. Asm .set tk5_charge_flag drops under REPLACE. */
int fn_01e09590(void)
{
    const uint8_t status =
        *(const volatile uint8_t *)(uintptr_t)AC632N_MMIO_P33_CHG_STATUS;

    return tk5_power_charge_from_status(status);
}
int tk5_charge_flag(void) __attribute__((alias("fn_01e09590")));

/* Stock fn_01e00abc: [g_ram_24d0]=[g_ram_5610]. Asm .set drops under REPLACE. */
void fn_01e00abc(void)
{
    *(volatile uint32_t *)(void *)g_ram_24d0 =
        *(const volatile uint32_t *)(void *)g_ram_5610;
}
void tk5_pwr_word_mirror_00abc(void) __attribute__((alias("fn_01e00abc")));

/* Stock fn_01e0f01c: [g_ram_38b0+312] |= mask. */
void fn_01e0f01c(uint32_t mask)
{
    volatile uint32_t *slot =
        (volatile uint32_t *)(void *)(g_ram_38b0 + 312);

    *slot = tk5_power_mask_or(*slot, mask);
}

/* Stock fn_01e0f068: [g_ram_38b0+312] &= ~mask. */
void fn_01e0f068(uint32_t mask)
{
    volatile uint32_t *slot =
        (volatile uint32_t *)(void *)(g_ram_38b0 + 312);

    *slot = tk5_power_mask_clear(*slot, mask);
}

/* Stock fn_01e44612: bump q while dividend/(q+1) > thresh and q<=lim. */
uint8_t fn_01e44612(uint32_t dividend, uint32_t thresh, uint32_t lim)
{
    return tk5_power_u8_quot_loop(dividend, thresh, lim);
}
uint8_t tk5_fuel_u8_quot_loop_4612(uint32_t dividend, uint32_t thresh,
                                   uint32_t lim) __attribute__((alias("fn_01e44612")));

/* Stock fn_01e41a9a: [g_ram_161c+4]=0x3DBFF807; [g_ram_161c]=0xFFFBFFFF. */
void fn_01e41a9a(void)
{
    volatile uint32_t *base = (volatile uint32_t *)(void *)g_ram_161c;

    base[1] = 0x3dbff807u;
    base[0] = 0xfffbffffu;
}

/* Stock fn_01e42710: [g_ram_16e0] = &fn_01e440fe (reloc-safe, not stock VA). */
void fn_01e440fe(void);

void fn_01e42710(void)
{
    *(volatile uint32_t *)(void *)g_ram_16e0 =
        (uint32_t)(uintptr_t)fn_01e440fe;
}

/* Stock fn_01e2cd1e / fn_01e31ba0: store &fn_01e0109c into delay slots. */
void fn_01e0109c(void);

void fn_01e2cd1e(void)
{
    *(volatile uint32_t *)(void *)g_ram_21fc =
        (uint32_t)(uintptr_t)fn_01e0109c;
}
void tk5_delay_slot_store_cd1e(void) __attribute__((alias("fn_01e2cd1e")));

void fn_01e31ba0(void)
{
    *(volatile uint32_t *)(void *)(g_ram_248c + 52) =
        (uint32_t)(uintptr_t)fn_01e0109c;
}

/* Stock fn_01e1584c: fill n bytes from TRNG word @AC632N_MMIO_RAND_BASE. */
void fn_01e1584c(uint8_t *dst, uint32_t n)
{
    volatile uint32_t *src =
        (volatile uint32_t *)(uintptr_t)AC632N_MMIO_RAND_BASE;

    if (n == 0u)
        return;
    do {
        *dst++ = (uint8_t)*src;
        n--;
    } while (n != 0u);
}

/* Stock fn_01e2d414: [obj]=0; [obj+4]=src; [obj+8]=*src. */
void fn_01e2d414(uint32_t *obj, uint32_t *src)
{
    obj[0] = 0u;
    obj[1] = (uint32_t)(uintptr_t)src;
    obj[2] = src[0];
}
void tk5_obj_half_probe_arm(uint32_t *obj, uint32_t *src) __attribute__((alias("fn_01e2d414")));

/* Stock fn_01e069b4: if g_ram_3ab0[469]!=0 then g_ram_3ab0[468]=v. */
void fn_01e069b4(uint32_t v)
{
    volatile uint8_t *base = (volatile uint8_t *)(void *)g_ram_3ab0;

    if (base[469] == 0u)
        return;
    base[468] = (uint8_t)v;
}

/* Stock fn_01e0f898: LE u32 store (r0=v, r1=dst). */
void fn_01e0f898(uint32_t v, uint8_t *dst)
{
    dst[0] = (uint8_t)v;
    dst[1] = (uint8_t)(v >> 8);
    dst[2] = (uint8_t)(v >> 16);
    dst[3] = (uint8_t)(v >> 24);
}
void tk5_live_store_u32(uint32_t v, uint8_t *dst) __attribute__((alias("fn_01e0f898")));

/* Stock fn_01e0f8a8: LE u16 store (r0=v, r1=dst). */
void fn_01e0f8a8(uint32_t v, uint8_t *dst)
{
    dst[0] = (uint8_t)v;
    dst[1] = (uint8_t)(v >> 8);
}
void tk5_live_store_u16(uint32_t v, uint8_t *dst) __attribute__((alias("fn_01e0f8a8")));

/* Stock fn_01e05d82: return g_ram_4400[335]. */
uint32_t fn_01e05d82(void)
{
    return (uint32_t)g_ram_4400[335];
}
uint32_t tk5_led_ready_05d82(void) __attribute__((alias("fn_01e05d82")));

/* Stock fn_01e09c84: bump cur+1 if cur<20 else 0. */
uint32_t fn_01e09c84(uint32_t cur)
{
    if (cur < 20u)
        return cur + 1u;
    return 0u;
}
uint32_t tk5_settime_slot_bump(uint32_t cur) __attribute__((alias("fn_01e09c84")));

/* Stock fn_01e04d88: clear g_ram_4a70[33] and [113]. */
void fn_01e04d88(void)
{
    g_ram_4a70[33] = 0u;
    g_ram_4a70[113] = 0u;
}
void tk5_led_clear_bytes_04d88(void) __attribute__((alias("fn_01e04d88")));

/* Stock fn_01e0cbfa: set g_ram_4a70[33] and [113] to 1. */
void fn_01e0cbfa(void)
{
    g_ram_4a70[33] = 1u;
    g_ram_4a70[113] = 1u;
}

/* Stock fn_01e03782: return 1 iff h[g_ram_38b0+152]==0x5A02. */
uint32_t fn_01e03782(void)
{
    volatile uint16_t *half =
        (volatile uint16_t *)(void *)(g_ram_38b0 + 152);

    return (*half == 0x5A02u) ? 1u : 0u;
}
uint32_t tk5_delay_mode_probe_5a02(void) __attribute__((alias("fn_01e03782")));

/* Stock fn_01e0387a: return g_ram_3ab0[477]. */
uint32_t fn_01e0387a(void)
{
    return (uint32_t)g_ram_3ab0[477];
}
uint32_t tk5_adv_call_0387a(void) __attribute__((alias("fn_01e0387a")));

/* Stock fn_01e158ce: if g_ram_7020[50]!=0 then [48]=1. */
void fn_01e158ce(void)
{
    if (g_ram_7020[50] == 0u)
        return;
    g_ram_7020[48] = 1u;
}
void tk5_led_slot7020_arm_158ce(void) __attribute__((alias("fn_01e158ce")));

/* Stock fn_01e0684c: LE 3-byte store (r0=v, r1=dst). */
void fn_01e0684c(uint32_t v, uint8_t *dst)
{
    dst[0] = (uint8_t)v;
    dst[1] = (uint8_t)(v >> 8);
    dst[2] = (uint8_t)(v >> 16);
}
void tk5_meas_call_0684c(uint32_t v, uint8_t *dst) __attribute__((alias("fn_01e0684c")));

/* Stock fn_01e04396: pack 3 low bytes → u24 (r0|r1<<8|r2<<16).
 * Reloc .set tk5_load_u32 is misnamed — keep stock alias. */
uint32_t fn_01e04396(uint32_t b0, uint32_t b1, uint32_t b2)
{
    return (b0 & 0xffu) | ((b1 & 0xffu) << 8) | ((b2 & 0xffu) << 16);
}
uint32_t tk5_load_u32(uint32_t b0, uint32_t b1, uint32_t b2) __attribute__((alias("fn_01e04396")));

/* Stock fn_01e11dc8: return 1 iff h[g_ram_32e8]!=0. */
uint32_t fn_01e11dc8(void)
{
    volatile uint16_t *half =
        (volatile uint16_t *)(void *)g_ram_32e8;

    return (*half != 0u) ? 1u : 0u;
}
uint32_t tk5_meas_half_probe_11dc8(void) __attribute__((alias("fn_01e11dc8")));

/* Stock fn_01e16690: ((a&0xff)<<16)|((b&0xff)<<8)|(c&0xff). */
uint32_t fn_01e16690(uint32_t a, uint32_t b, uint32_t c)
{
    return ((a & 0xffu) << 16) | ((b & 0xffu) << 8) | (c & 0xffu);
}
uint32_t tk5_algo_pack3_16690(uint32_t a, uint32_t b, uint32_t c) __attribute__((alias("fn_01e16690")));

/* Stock fn_01e182dc: null-guard then clear obj fields. */
void fn_01e182dc(void *obj)
{
    uint8_t *o = (uint8_t *)obj;

    if (obj == 0)
        return;
    *(uint32_t *)(void *)(o + 16) = 0u;
    *(uint16_t *)(void *)(o + 40) = 0u;
    *(uint32_t *)(void *)(o + 32) = 0u;
    *(uint32_t *)(void *)(o + 28) = 0u;
    *(uint32_t *)(void *)(o + 24) = 0u;
}
void tk5_algo_obj_clear_fields_182dc(void *obj) __attribute__((alias("fn_01e182dc")));

/* Stock fn_01e24bf8: clear [obj+4]/[obj+8]; if (v<=1) v=0; [obj+0]=v. */
void fn_01e24bf8(void *obj, uint32_t v)
{
    uint32_t *o = (uint32_t *)obj;

    o[1] = 0u;
    o[2] = 0u;
    if (!(v > 1u))
        v = 0u;
    o[0] = v;
}
void tk5_wear_obj_fields_init_24bf8(void *obj, uint32_t v) __attribute__((alias("fn_01e24bf8")));

/* Stock fn_01e3ca18: [g_ram_1548] = &fn_01e033e6 (held asm). */
extern void fn_01e033e6(void);

void fn_01e3ca18(void)
{
    *(volatile uint32_t *)(void *)g_ram_1548 =
        (uint32_t)(uintptr_t)&fn_01e033e6;
}
void tk5_algo_slot_cb_3ca18(void) __attribute__((alias("fn_01e3ca18")));

/* Stock fn_01e3caf6: if *g_ram_4e6c != 255 then bump. */
void fn_01e3caf6(void)
{
    uint8_t v = g_ram_4e6c[0];

    if (v == 255u)
        return;
    g_ram_4e6c[0] = (uint8_t)(v + 1u);
}
void tk5_algo_byte_bump_caf6(void) __attribute__((alias("fn_01e3caf6")));

/* Stock fn_01e3c904: if g_ram_1148[12]==0 then h[+10]+=v.
 * Reloc .set tk5_algo_table1148_half_pack_emit — keep stock alias. */
void fn_01e3c904(uint32_t v)
{
    if (g_ram_1148[12] != 0u)
        return;
    {
        volatile uint16_t *half =
            (volatile uint16_t *)(void *)(g_ram_1148 + 10);

        *half = (uint16_t)(v + (uint32_t)*half);
    }
}
void tk5_algo_table1148_half_pack_emit(uint32_t v) __attribute__((alias("fn_01e3c904")));

/* Stock fn_01e2c2ec: singly-linked list unlink (r0=start, r1=needle). */
void fn_01e2c2ec(void *start, void *node)
{
    void *cur;
    void *nxt;

    if (node == 0)
        return;
    for (cur = start;; cur = nxt) {
        if (cur == 0)
            return;
        nxt = *(void **)cur;
        if (nxt == node) {
            *(void **)cur = *(void **)node;
            return;
        }
    }
}
void tk5_bt_list_unlink_c2ec(void *start, void *node) __attribute__((alias("fn_01e2c2ec")));

/* Stock fn_01e33b9c: span=word[obj+28]-word[obj+24]; 0 if !obj or span<lim. */
uint32_t fn_01e33b9c(void *obj, uint32_t lim)
{
    uint32_t lo;
    uint32_t hi;
    uint32_t span;

    if (obj == 0)
        return 0u;
    lo = *(uint32_t *)(void *)((uint8_t *)obj + 24);
    hi = *(uint32_t *)(void *)((uint8_t *)obj + 28);
    span = hi - lo;
    if (span < lim)
        return 0u;
    return span;
}
uint32_t tk5_algo_obj_span_ge_33b9c(void *obj, uint32_t lim) __attribute__((alias("fn_01e33b9c")));

/* Stock fn_01e40b34: if bit set in [obj+116] then clear it. */
void fn_01e40b34(void *obj, uint32_t bit)
{
    uint32_t *slot = (uint32_t *)(void *)((uint8_t *)obj + 116);
    uint32_t mask = 1u << bit;
    uint32_t v = *slot;

    if ((v & mask) == 0u)
        return;
    *slot = v & ~mask;
}
void tk5_algo_obj_method_mid(void *obj, uint32_t bit) __attribute__((alias("fn_01e40b34")));

/* Stock fn_01e153a0: reverse byte copy dst[n-1]=src[0] … dst[0]=src[n-1]. */
void fn_01e153a0(uint8_t *src, uint8_t *dst, uint32_t n)
{
    if ((int32_t)n < 1)
        return;
    n += (uint32_t)-1;
    do {
        dst[n] = *src++;
        n += (uint32_t)-1;
    } while (n != (uint32_t)-1);
}
void tk5_history_rev_copy_153a0(uint8_t *src, uint8_t *dst, uint32_t n) __attribute__((alias("fn_01e153a0")));

/* Stock fn_01e21bbc: if [g_ram_3ab0+300]==0 → 0 else word[obj+184]. */
uint32_t fn_01e21bbc(void)
{
    uint32_t obj =
        *(volatile uint32_t *)(void *)(g_ram_3ab0 + 300);

    if (obj == 0u)
        return 0u;
    return *(volatile uint32_t *)(uintptr_t)(obj + 184u);
}
uint32_t tk5_wear_obj_word184_load(void) __attribute__((alias("fn_01e21bbc")));

/* Stock fn_01e05e86: null-guard then fill ±INT_MAX pairs + 10. */
void fn_01e05e86(uint32_t *obj)
{
    if (obj == 0)
        return;
    obj[0] = 0x80000000u;
    obj[1] = 0x7FFFFFFFu;
    obj[2] = 0x80000000u;
    obj[3] = 0x7FFFFFFFu;
    obj[4] = 10u;
}
void tk5_adv_fill_bounds10_05e86(uint32_t *obj) __attribute__((alias("fn_01e05e86")));

/* Stock fn_01e1024c: LE pack obj[0..3] into one word. */
uint32_t fn_01e1024c(const uint8_t *obj)
{
    return (uint32_t)obj[0]
         | ((uint32_t)obj[1] << 8)
         | ((uint32_t)obj[2] << 16)
         | ((uint32_t)obj[3] << 24);
}
uint32_t tk5_history_be_pack_1024c(const uint8_t *obj) __attribute__((alias("fn_01e1024c")));

/* Stock fn_01e00cc8: half-store at g_ram_38b0+2*idx (+58 unless mode==1). */
void fn_01e00cc8(uint16_t value, uint32_t mode, uint32_t index)
{
    uint8_t *base = g_ram_38b0 + (index << 1);

    if (mode != 1u)
        base += 58u;
    *(volatile uint16_t *)(void *)base = value;
}
void tk5_boot_half_store_00cc8(uint16_t value, uint32_t mode, uint32_t index) __attribute__((alias("fn_01e00cc8")));

/* Stock fn_01e15e8c: 1 iff b[obj+228]!=0 via g_ram_3ab0[300]. */
uint32_t fn_01e15e8c(void)
{
    uint32_t obj =
        *(volatile uint32_t *)(void *)(g_ram_3ab0 + 300);

    if (obj == 0u)
        return 0u;
    if (*(volatile uint8_t *)(uintptr_t)(obj + 228u) != 0u)
        return 1u;
    return 0u;
}
uint32_t tk5_wear_obj_byte228_probe(void) __attribute__((alias("fn_01e15e8c")));

/* Stock fn_01e33b00: fill slot fields from (v, add). */
void fn_01e33b00(void *obj, uint32_t v, uint32_t add)
{
    uint8_t *b = (uint8_t *)obj;

    *(uint32_t *)(void *)(b + 24) = 0u;
    *(uint32_t *)(void *)(b + 20) = 0u;
    *(uint32_t *)(void *)(b + 0) = v;
    *(uint32_t *)(void *)(b + 8) = v;
    *(uint32_t *)(void *)(b + 12) = v;
    *(uint32_t *)(void *)(b + 16) = v;
    *(uint32_t *)(void *)(b + 4) = v + add;
    *(uint32_t *)(void *)(b + 28) = add;
    *(uint32_t *)(void *)(b + 32) = 0u;
}
void tk5_algo_slot_fill256(void *obj, uint32_t v, uint32_t add) __attribute__((alias("fn_01e33b00")));

/* Stock fn_01e0a33e: if idx>7 return 7 else store val @g_ram_3cb0+idx*4+288. */
uint32_t fn_01e0a33e(uint32_t idx, uint32_t val)
{
    if (idx > 7u)
        return 7u;
    *(volatile uint32_t *)(void *)(g_ram_3cb0 + (idx << 2) + 288) = val;
    return 0u;
}
uint32_t tk5_settime_slot_store_a33e(uint32_t idx, uint32_t val) __attribute__((alias("fn_01e0a33e")));

/* Stock fn_01e09204: copy word[g_ram_253c+552] into 20 slots @+560. */
void fn_01e09204(void)
{
    uint32_t v =
        *(volatile uint32_t *)(void *)(g_ram_253c + 552);
    uint32_t i;

    for (i = 0u; i != 80u; i += 4u)
        *(volatile uint32_t *)(void *)(g_ram_253c + i + 560) = v;
}
void tk5_settime_half_fill_9204(void) __attribute__((alias("fn_01e09204")));

/* Stock fn_01e3a5f8: clear +15; b[+6]=v/1e6; b[+7]=10 @g_ram_1148. */
void fn_01e3a5f8(uint32_t v)
{
    g_ram_1148[15] = 0u;
    g_ram_1148[6] = (uint8_t)(v / 1000000u);
    g_ram_1148[7] = 10u;
}
void tk5_algo_half1148_add_c904(uint32_t v) __attribute__((alias("fn_01e3a5f8")));

/* Stock fn_01e35576: return 1. */
uint32_t fn_01e35576(void)
{
    return 1u;
}

/* Stock fn_01e44926: b[g_ram_5600]=1. */
void fn_01e44926(void)
{
    g_ram_5600[0] = 1u;
}

/* Stock fn_01e068be: single-bit mask → index 0..10 else 0x800. */
uint32_t fn_01e068be(uint32_t mask)
{
    uint32_t idx = 0u;
    uint32_t bit = 1u;
    uint32_t i = 0u;

    while (i <= 10u) {
        if (bit == mask)
            return idx;
        idx += 1u;
        i += 1u;
        bit <<= 1;
    }
    return 0x800u;
}
uint32_t tk5_meas_bit_scan_68be(uint32_t mask) __attribute__((alias("fn_01e068be")));

/* Stock fn_01e08106: (b[g_ram_4a70+120]>>6)&1 when b[+124]<5. */
uint32_t fn_01e08106(void)
{
    uint32_t gate = g_ram_4a70[124];
    uint32_t ok = 1u;
    uint32_t bit;

    if (gate >= 5u)
        ok = 0u;
    bit = ((uint32_t)g_ram_4a70[120] >> 6) & 1u;
    return bit & ok;
}
uint32_t tk5_bphr_evta_probe(void) __attribute__((alias("fn_01e08106")));

/* Stock empty rts stubs — Gate A 2 B each. */
void fn_01e00b8e(void) {}
void fn_01e01d62(void) {}
void fn_01e01d64(void) {}
void fn_01e01d66(void) {}
void fn_01e01d90(void) {}
void fn_01e0362a(void) {}
void fn_01e0c4fe(void) {}
void fn_01e0e4f6(void) {}
void fn_01e11df8(void) {}
void fn_01e11dfa(void) {}
void fn_01e122a4(void) {}
void fn_01e123d2(void) {}
void fn_01e123d4(void) {}
void fn_01e26cc0(void) {}

/* Stock fn_01e01d92: return 0. */
uint32_t fn_01e01d92(void)
{
    return 0u;
}

void fn_01e2f570(void) {}
void fn_01e2f604(void) {}
void fn_01e33922(void) {}
void fn_01e33b7e(void) {}
void fn_01e3cd18(void) {}
void fn_01e40dd4(void) {}
void fn_01e426f6(void) {}

/* Return-imm stubs — only tip-wire when asm has no nearby short goto fn_*. */
uint32_t fn_01e00434(void) { return 1u; }
uint32_t fn_01e00b76(void) { return 1u; }
uint32_t fn_01e00b7a(void) { return 1u; }
uint32_t fn_01e015ba(void) { return 0u; }
uint32_t fn_01e015ca(void) { return 0u; }
uint32_t fn_01e07c58(void) { return 0u; }
uint32_t fn_01e07c5c(void) { return 0u; }
uint32_t fn_01e092dc(void) { return 0u; }
uint32_t fn_01e092e0(void) { return 0u; }
uint32_t fn_01e095d2(void) { return 9u; }
uint32_t fn_01e0cbde(void) { return 0u; }
uint32_t fn_01e0cbe2(void) { return 0u; }
uint32_t fn_01e0e4c0(void) { return 0u; }
uint32_t fn_01e0e4c4(void) { return 1u; }
uint32_t fn_01e12ae0(void) { return 1u; }
uint32_t fn_01e12b4c(void) { return 1u; }
uint32_t fn_01e12fb6(void) { return 0u; }
uint32_t fn_01e21f7e(void) { return 0u; }

uint32_t fn_01e2f532(void) { return 0u; }
uint32_t fn_01e2f536(void) { return 0u; }
uint32_t fn_01e2f53a(void) { return 0u; }
uint32_t fn_01e2f5f8(void) { return 0u; }
uint32_t fn_01e2f5fc(void) { return 0u; }
uint32_t fn_01e2f600(void) { return 0u; }
uint32_t fn_01e2f606(void) { return 0u; }
uint32_t fn_01e2f60a(void) { return 0u; }
uint32_t fn_01e2f60e(void) { return 0u; }
uint32_t fn_01e2f612(void) { return 0u; }
uint32_t fn_01e2f616(void) { return 0u; }
uint32_t fn_01e2f61a(void) { return 0u; }
uint32_t fn_01e2f61e(void) { return 0u; }
uint32_t fn_01e2f622(void) { return 0u; }
uint32_t fn_01e2f626(void) { return 0u; }
uint32_t fn_01e2f62a(void) { return 0u; }
uint32_t fn_01e2f62e(void) { return 0u; }
uint32_t fn_01e2f632(void) { return 0u; }
uint32_t fn_01e2f636(void) { return 0u; }
uint32_t fn_01e2f63a(void) { return 0u; }
uint32_t fn_01e2f63e(void) { return 0u; }
uint32_t fn_01e32d5a(void) { return 0u; }
uint32_t fn_01e3426e(void) { return 0u; }
uint32_t fn_01e3531c(void) { return 0u; }
uint32_t fn_01e3ccf6(void) { return 0u; }
uint32_t fn_01e3ccfa(void) { return 0u; }
uint32_t fn_01e3ccfe(void) { return 0u; }
uint32_t fn_01e3cd1a(void) { return 0u; }
uint32_t fn_01e3cd1e(void) { return 0u; }
uint32_t fn_01e3cd2c(void) { return 0u; }
uint32_t fn_01e42c90(void) { return 0u; }

/* Return-reg loads — goto-safe BSS half/byte/word reads. */
uint32_t fn_01e00d30(void)
{
    return (uint32_t)g_ram_3ea0[54];
}

uint32_t fn_01e2f40e(void)
{
    return *(volatile uint16_t *)(void *)g_ram_10cc;
}

uint32_t fn_01e410ba(void)
{
    return *(volatile uint16_t *)(void *)g_ram_1608;
}

uint32_t fn_01e42706(void)
{
    return *(volatile uint32_t *)(void *)g_ram_16dc;
}

uint32_t fn_01e41ab2(void)
{
    return *(volatile uint16_t *)(void *)(g_ram_161c + 66);
}

uint32_t fn_01e41abe(void)
{
    return (uint32_t)g_ram_161c[64];
}

uint32_t fn_01e2a7dc(void) { return 2143289344u; }
uint32_t fn_01e34540(void) { return 131072u; }

uint32_t fn_01e0c4ee(void) { return (uint32_t)g_ram_0b10[1]; }
uint32_t fn_01e0a56e(void)
{
    return *(volatile uint32_t *)(void *)(g_ram_3ab0 + 4);
}
uint32_t fn_01e015ce(void) { return (uint32_t)g_ram_3ab0[80]; }
uint32_t fn_01e185b8(void) { return (uint32_t)g_ram_3ab0[192]; }
uint32_t fn_01e092b8(void) { return (uint32_t)g_ram_3ab0[248]; }
uint32_t fn_01e13e62(void) { return (uint32_t)g_ram_4400[258]; }
uint32_t fn_01e02f82(void) { return (uint32_t)g_ram_38b0[136]; }
uint32_t fn_01e13e56(void) { return (uint32_t)g_ram_4400[259]; }
uint32_t fn_01e0443a(void) { return (uint32_t)g_ram_4240[273]; }
uint32_t fn_01e069a8(void) { return (uint32_t)g_ram_3ab0[468]; }
uint32_t fn_01e092e4(void) { return (uint32_t)g_ram_3ab0[476]; }

/* Stock fn_01e0f536: return b[g_ram_4240+292]. */
uint32_t fn_01e0f536(void) { return (uint32_t)g_ram_4240[292]; }

/* Stock fn_01e3c94e: return signed h[g_ram_1148+10]. */
uint32_t fn_01e3c94e(void)
{
    return (uint32_t)(int32_t)*(volatile int16_t *)(void *)(g_ram_1148 + 10);
}

/* Stock fn_01e0383a: return &g_ram_2534. */
uint32_t fn_01e0383a(void)
{
    return (uint32_t)(uintptr_t)g_ram_2534;
}

/* Stock fn_01e0a332: return b[g_ram_38b0+304]. */
uint32_t fn_01e0a332(void) { return (uint32_t)g_ram_38b0[304]; }

/* Stock fn_01e0a562: return h[g_ram_38b0+80]. */
uint32_t fn_01e0a562(void)
{
    return (uint32_t)*(volatile uint16_t *)(void *)(g_ram_38b0 + 80);
}

/* Stock fn_01e0e4b4: return [g_ram_29d8+248]. */
uint32_t fn_01e0e4b4(void)
{
    return *(volatile uint32_t *)(void *)(g_ram_29d8 + 248);
}

/* Stock fn_01e0ed6e: return b[g_ram_32cc]. */
uint32_t fn_01e0ed6e(void) { return (uint32_t)g_ram_32cc[0]; }

/* Stock fn_01e01994: rev8 then >>16 (byteswap low half). */
uint32_t fn_01e01994(uint32_t v)
{
    return (uint32_t)__builtin_bswap16((uint16_t)v);
}

/* Stock fn_01e043a6: LE u24 store (r0=v, r1=dst). */
void fn_01e043a6(uint32_t v, uint8_t *dst)
{
    dst[0] = (uint8_t)v;
    dst[1] = (uint8_t)(v >> 8);
    dst[2] = (uint8_t)(v >> 16);
}

/* Stock fn_01e043b2: LE u32 store (r0=v, r1=dst). */
void fn_01e043b2(uint32_t v, uint8_t *dst)
{
    dst[0] = (uint8_t)v;
    dst[1] = (uint8_t)(v >> 8);
    dst[2] = (uint8_t)(v >> 16);
    dst[3] = (uint8_t)(v >> 24);
}

/* Stock fn_01e06c1a: return 1 & ~b[g_ram_38b0+172]. */
uint32_t fn_01e06c1a(void)
{
    return 1u & ~(uint32_t)g_ram_38b0[172];
}

/* Stock fn_01e09b7a: return [r0+8] - [r0+4]. */
uint32_t fn_01e09b7a(uint32_t *obj)
{
    return obj[2] - obj[1];
}

/* Stock fn_01e09a12: h[g_ram_38b0+72] |= r0. */
void fn_01e09a12(uint32_t bits)
{
    volatile uint16_t *p = (volatile uint16_t *)(void *)(g_ram_38b0 + 72);
    *p = (uint16_t)((uint32_t)*p | bits);
}

/* Stock fn_01e09a24: h[g_ram_38b0+72] &= ~r0. */
void fn_01e09a24(uint32_t bits)
{
    volatile uint16_t *p = (volatile uint16_t *)(void *)(g_ram_38b0 + 72);
    *p = (uint16_t)((uint32_t)*p & ~bits);
}

/* Stock fn_01e0c574: clear b[g_ram_38b0+22]. */
void fn_01e0c574(void) { g_ram_38b0[22] = 0; }

/* Stock fn_01e137c8: clear b[g_ram_7020+52]. */
void fn_01e137c8(void) { g_ram_7020[52] = 0; }

/* Stock fn_01e02d9a: clear [g_ram_38b0+104]; return 1. */
uint32_t fn_01e02d9a(void)
{
    *(volatile uint32_t *)(void *)(g_ram_38b0 + 104) = 0;
    return 1u;
}

/* Stock fn_01e00518: b[g_ram_3344]=r0. */
void fn_01e00518(uint32_t v) { g_ram_3344[0] = (uint8_t)v; }

/* Stock fn_01e01516: [g_ram_3ea0+80]=r1; return 0. */
uint32_t fn_01e01516(uint32_t unused, uint32_t v)
{
    (void)unused;
    *(volatile uint32_t *)(void *)(g_ram_3ea0 + 80) = v;
    return 0u;
}

/* Stock fn_01e015a2: [g_ram_3ea0+76]=r1; return 0. */
uint32_t fn_01e015a2(uint32_t unused, uint32_t v)
{
    (void)unused;
    *(volatile uint32_t *)(void *)(g_ram_3ea0 + 76) = v;
    return 0u;
}

/* Stock fn_01e015ae: [g_ram_3ea0+72]=r1; return 0. */
uint32_t fn_01e015ae(uint32_t unused, uint32_t v)
{
    (void)unused;
    *(volatile uint32_t *)(void *)(g_ram_3ea0 + 72) = v;
    return 0u;
}

/* Stock fn_01e015be: [g_ram_2530]=r1; return 0. */
uint32_t fn_01e015be(uint32_t unused, uint32_t v)
{
    (void)unused;
    *(volatile uint32_t *)(void *)g_ram_2530 = v;
    return 0u;
}

/* Stock fn_01e3cd22: [g_ram_4e74]=r0. */
void fn_01e3cd22(uint32_t v)
{
    *(volatile uint32_t *)(void *)g_ram_4e74 = v;
}

/* Stock fn_01e00b7e: return g_ram_24d4[0]==0. */
uint32_t fn_01e00b7e(void) { return g_ram_24d4[0] == 0u ? 1u : 0u; }

/* Stock fn_01e036d8: return g_ram_38b0[7]==0. */
uint32_t fn_01e036d8(void) { return g_ram_38b0[7] == 0u ? 1u : 0u; }

/* Stock fn_01e042be: clear h[+2]/[+4] and b[+12]/[+0] of g_ram_4548. */
void fn_01e042be(void)
{
    volatile uint8_t *p = (volatile uint8_t *)(void *)g_ram_4548;

    *(volatile uint16_t *)(void *)(p + 2) = 0;
    *(volatile uint16_t *)(void *)(p + 4) = 0;
    p[12] = 0;
    p[0] = 0;
}
void tk5_crc_obj_clear_05700(void) __attribute__((alias("fn_01e042be")));

/* Stock fn_01e1271e: return ((uint16_t)(v-1) < 127). */
uint32_t fn_01e1271e(uint32_t v)
{
    return ((uint16_t)(v - 1u) < 127u) ? 1u : 0u;
}

/* Stock fn_01e028f6: return [g_ram_3ea0+412]==33. */
uint32_t fn_01e028f6(void)
{
    return (*(volatile uint32_t *)(void *)(g_ram_3ea0 + 412) == 33u) ? 1u : 0u;
}

/* Stock fn_01e0e2bc: return [g_ram_29d8+236]==1. */
uint32_t fn_01e0e2bc(void)
{
    return (*(volatile uint32_t *)(void *)(g_ram_29d8 + 236) == 1u) ? 1u : 0u;
}

/* Stock fn_01e0c5a0: if r0==24 store (r1&1) to g_ram_38b0[22]. */
void fn_01e0c5a0(uint32_t cmd, uint32_t bits)
{
    if (cmd != 24u)
        return;
    g_ram_38b0[22] = (uint8_t)(bits & 1u);
}

/* Stock fn_01e32676: return [g_ram_0a74]*10. */
uint32_t fn_01e32676(void)
{
    return (*(volatile uint32_t *)(void *)g_ram_0a74) * 10u;
}

/* Stock fn_01e42c7e: [g_ram_520c+8] = &g_ram_0b6c. */
void fn_01e42c7e(void)
{
    *(volatile uint32_t *)(void *)(g_ram_520c + 8) =
        (uint32_t)(uintptr_t)g_ram_0b6c;
}

/* Stock fn_01e2f438: clear b[g_ram_1fc0+533]. */
void fn_01e2f438(void) { g_ram_1fc0[533] = 0; }

/* Stock fn_01e0cbea: if r1!=0 init obj words/half. */
void fn_01e0cbea(uint32_t *obj, uint32_t v)
{
    if (v == 0u)
        return;
    obj[0] = v;
    *(volatile uint16_t *)(void *)((uint8_t *)(void *)obj + 12) = 127u;
    obj[1] = 0u;
    obj[2] = 0u;
}

/* Stock fn_01e02cf4: mode0 store r2; mode1 add into [g_ram_38b0+104]; return 0. */
uint32_t fn_01e02cf4(uint32_t unused, uint32_t mode, uint32_t addend)
{
    volatile uint32_t *p = (volatile uint32_t *)(void *)(g_ram_38b0 + 104);

    (void)unused;
    if (mode == 0u)
        *p = addend;
    else if (mode == 1u)
        *p = addend + *p;
    return 0u;
}

/* Stock fn_01e13d60: [g_ram_3ab0+12] = &fn_01e12304. */
extern void fn_01e12304(void);

void fn_01e13d60(void)
{
    *(volatile uint32_t *)(void *)(g_ram_3ab0 + 12) =
        (uint32_t)(uintptr_t)&fn_01e12304;
}

/* Stock fn_01e13d70: [g_ram_3ab0+8] = &fn_01e1235e. */
extern void fn_01e1235e(void);

void fn_01e13d70(void)
{
    *(volatile uint32_t *)(void *)(g_ram_3ab0 + 8) =
        (uint32_t)(uintptr_t)&fn_01e1235e;
}

/* Stock fn_01e2f984: b[[g_ram_1104]+320] = r0. */
void fn_01e2f984(uint32_t v)
{
    uint8_t *obj = *(uint8_t *volatile *)(void *)g_ram_1104;

    obj[320] = (uint8_t)v;
}

/* Stock fn_01e157ac: LE u16 from bytes at base+off. */
uint32_t fn_01e157ac(uint8_t *base, uint32_t off)
{
    const uint8_t *p = base + off;

    return (uint32_t)p[0] | ((uint32_t)p[1] << 8);
}

/* Stock fn_01e137a8: install three cbs into g_ram_7350. */
extern void fn_01e1229a(void);
extern void fn_01e122c4(void);

void fn_01e137a8(void)
{
    volatile uint32_t *t = (volatile uint32_t *)(void *)g_ram_7350;

    t[0] = (uint32_t)(uintptr_t)&fn_01e1229a;
    t[1] = (uint32_t)(uintptr_t)&fn_01e122a4;
    *(volatile uint32_t *)(void *)(g_ram_7350 + 16) =
        (uint32_t)(uintptr_t)&fn_01e122c4;
}

/* Stock fn_01e12e78: return bit5 of P11_SYS_1F53. */
uint32_t fn_01e12e78(void)
{
    const uint8_t v =
        *(const volatile uint8_t *)(uintptr_t)AC632N_MMIO_P11_SYS_1F53;

    return (uint32_t)((v >> 5) & 1u);
}

/* Stock fn_01e1302e: OR bit6 into P11_SYS_1F08. */
void fn_01e1302e(void)
{
    volatile uint8_t *p =
        (volatile uint8_t *)(uintptr_t)AC632N_MMIO_P11_SYS_1F08;

    *p = (uint8_t)(*p | 64u);
}

/* Stock fn_01e1303c: clear bit4 of P11_SYS_1F08. */
void fn_01e1303c(void)
{
    volatile uint8_t *p =
        (volatile uint8_t *)(uintptr_t)AC632N_MMIO_P11_SYS_1F08;

    *p = (uint8_t)(*p & (uint8_t)~16u);
}

/* Stock fn_01e130f2: store 28,0 into P11_SYS_1F08[+0/+1]. */
void fn_01e130f2(void)
{
    volatile uint8_t *p =
        (volatile uint8_t *)(uintptr_t)AC632N_MMIO_P11_SYS_1F08;

    p[0] = 28u;
    p[1] = 0u;
}

/* Stock fn_01e1378e: clear P33_REG_17C8. */
void fn_01e1378e(void)
{
    *(volatile uint8_t *)(uintptr_t)AC632N_MMIO_P33_REG_17C8 = 0u;
}

/* Stock fn_01e1379a: clear bit3 of P33_REG_1812. */
void fn_01e1379a(void)
{
    volatile uint8_t *p =
        (volatile uint8_t *)(uintptr_t)AC632N_MMIO_P33_REG_1812;

    *p = (uint8_t)(*p & (uint8_t)~8u);
}

/* Stock fn_01e1753e: return [obj+8]-[obj+4]. */
uint32_t fn_01e1753e(uint32_t *obj)
{
    return obj[2] - obj[1];
}

/* Stock fn_01e1bddc: return [obj+8]-[obj+4]. */
uint32_t fn_01e1bddc(uint32_t *obj)
{
    return obj[2] - obj[1];
}

/* Stock fn_01e1dac6: clear [g_ram_46f0] and b[+173]; return 0. */
uint32_t fn_01e1dac6(void)
{
    *(volatile uint32_t *)(void *)g_ram_46f0 = 0u;
    g_ram_46f0[173] = 0u;
    return 0u;
}

/* Stock fn_01e26e9e: clear [g_ram_3ab0+336]; return 0. */
uint32_t fn_01e26e9e(void)
{
    *(volatile uint32_t *)(void *)(g_ram_3ab0 + 336) = 0u;
    return 0u;
}

/* Stock fn_01e2703a: return r0 & 0x7fffffff. */
uint32_t fn_01e2703a(uint32_t v)
{
    return v & 0x7fffffffu;
}

/* Stock fn_01e2a97a: insert sign of r1 into bit31 of r0. */
uint32_t fn_01e2a97a(uint32_t a, uint32_t b)
{
    return (a & 0x7fffffffu) | ((b >> 31) << 31);
}

/* Stock fn_01e2a982: abs via (v+(v>>>31))^(v>>>31). */
uint32_t fn_01e2a982(uint32_t v)
{
    uint32_t s = v >> 31;

    return (v + s) ^ s;
}

/* Stock fn_01e2a98a: [obj+168]=0; [obj+164]=r0 via *g_ram_0c90. */
void fn_01e2a98a(uint32_t v)
{
    uint8_t *obj = *(uint8_t *volatile *)(void *)g_ram_0c90;

    *(volatile uint32_t *)(void *)(obj + 168) = 0u;
    *(volatile uint32_t *)(void *)(obj + 164) = v;
}
void tk5_fatfs_c90_store_a98a(uint32_t v) __attribute__((alias("fn_01e2a98a")));

/* Stock fn_01e2bfc4: LE u16 from bytes at base+off. */
uint32_t fn_01e2bfc4(uint8_t *base, uint32_t off)
{
    const uint8_t *p = base + off;

    return (uint32_t)p[0] | ((uint32_t)p[1] << 8);
}

/* Stock fn_01e2c5b6: BE store u32 into obj[+12..+15]. */
void fn_01e2c5b6(uint8_t *obj, uint32_t v)
{
    obj[12] = (uint8_t)(v >> 24);
    obj[13] = (uint8_t)(v >> 16);
    obj[14] = (uint8_t)(v >> 8);
    obj[15] = (uint8_t)v;
}

/* Stock fn_01e2c5c6: LE u16 store at base+off. */
void fn_01e2c5c6(void *base, uint32_t off, uint32_t v)
{
    uint8_t *b = (uint8_t *)base;

    b[off] = (uint8_t)v;
    b[off + 1u] = (uint8_t)(v >> 8);
}
void tk5_fatfs_half_fill_c5c6(void *pkt, uint32_t n, uint32_t arg)
    __attribute__((alias("fn_01e2c5c6")));

/* Stock fn_01e2c738: store halfword 16 at [r0]. */
void fn_01e2c738(uint16_t *p)
{
    *p = 16u;
}

/* Stock fn_01e2cab4: return 1 & ~g_ram_10c0[0]. */
uint32_t fn_01e2cab4(void)
{
    return 1u & ~(uint32_t)g_ram_10c0[0];
}

/* Stock fn_01e2cae2: clear low 3 bits of g_ram_23b4[181]. */
void fn_01e2cae2(void)
{
    g_ram_23b4[181] = (uint8_t)(g_ram_23b4[181] & 0xf8u);
}
void tk5_fatfs_flag_and_cae2(void) __attribute__((alias("fn_01e2cae2")));

/* Stock fn_01e2cfb2: LE u16 store twin of fn_01e2c5c6. */
void fn_01e2cfb2(void *base, uint32_t off, uint32_t v)
{
    uint8_t *b = (uint8_t *)base;

    b[off] = (uint8_t)v;
    b[off + 1u] = (uint8_t)(v >> 8);
}

/* Stock fn_01e2e4e0: OR bit8 into g_ram_2220[+274]; return 0. */
uint32_t fn_01e2e4e0(void)
{
    volatile uint16_t *p =
        (volatile uint16_t *)(void *)(g_ram_2220 + 274);

    *p = (uint16_t)(*p | 256u);
    return 0u;
}

/* Stock fn_01e2e4f6: clear bit8 of g_ram_2220[+274]; return 0. */
uint32_t fn_01e2e4f6(void)
{
    volatile uint16_t *p =
        (volatile uint16_t *)(void *)(g_ram_2220 + 274);

    *p = (uint16_t)(*p & (uint16_t)~256u);
    return 0u;
}

/* Stock fn_01e2e9aa: reverse-copy 16 bytes obj→buf[15..0]. */
void fn_01e2e9aa(void *obj, void *buf)
{
    uint8_t *o = (uint8_t *)obj;
    uint8_t *b = (uint8_t *)buf;
    uint32_t i = 15u;

    do {
        b[i] = *o++;
        i += (uint32_t)-1;
    } while (i != (uint32_t)-1);
}
void tk5_fatfs_obj_pack_e9aa(void *obj, void *buf)
    __attribute__((alias("fn_01e2e9aa")));

/* Stock fn_01e2e9bc: reverse-copy 6 bytes obj→buf[5..0]. */
void fn_01e2e9bc(void *obj, void *buf)
{
    uint8_t *o = (uint8_t *)obj;
    uint8_t *b = (uint8_t *)buf;
    uint32_t i = 5u;

    do {
        b[i] = *o++;
        i += (uint32_t)-1;
    } while (i != (uint32_t)-1);
}
void tk5_fatfs_obj_pack_e9bc(void *obj, void *buf)
    __attribute__((alias("fn_01e2e9bc")));

/* Stock fn_01e2e9ce: return 1 if arg==0 else 0. */
uint32_t fn_01e2e9ce(uint32_t arg)
{
    return arg == 0u ? 1u : 0u;
}

/* Stock fn_01e2ea54: reverse-copy 6 bytes twin of fn_01e2e9bc. */
void fn_01e2ea54(void *obj, void *buf)
{
    uint8_t *o = (uint8_t *)obj;
    uint8_t *b = (uint8_t *)buf;
    uint32_t i = 5u;

    do {
        b[i] = *o++;
        i += (uint32_t)-1;
    } while (i != (uint32_t)-1);
}

/* Stock fn_01e2eb08: reverse-copy 7 bytes obj→buf[6..0]. */
void fn_01e2eb08(void *obj, void *buf)
{
    uint8_t *o = (uint8_t *)obj;
    uint8_t *b = (uint8_t *)buf;
    uint32_t i = 6u;

    do {
        b[i] = *o++;
        i += (uint32_t)-1;
    } while (i != (uint32_t)-1);
}

/* Stock fn_01e2ec28: reverse-copy 8 bytes obj→buf[7..0]. */
void fn_01e2ec28(void *obj, void *buf)
{
    uint8_t *o = (uint8_t *)obj;
    uint8_t *b = (uint8_t *)buf;
    uint32_t i = 7u;

    do {
        b[i] = *o++;
        i += (uint32_t)-1;
    } while (i != (uint32_t)-1);
}

/* Stock fn_01e2f4be: reverse-copy 3 bytes obj→buf[2..0]. */
void fn_01e2f4be(void *obj, void *buf)
{
    uint8_t *o = (uint8_t *)obj;
    uint8_t *b = (uint8_t *)buf;
    uint32_t i = 2u;

    do {
        b[i] = *o++;
        i += (uint32_t)-1;
    } while (i != (uint32_t)-1);
}

/* Stock fn_01e2f4d0: BE u16 from bytes at base+off. */
uint32_t fn_01e2f4d0(uint8_t *base, uint32_t off)
{
    const uint8_t *p = base + off;

    return ((uint32_t)p[0] << 8) | (uint32_t)p[1];
}

/* Stock fn_01e2f6cc: return 0 if *table[0]==255 else 1. */
uint32_t fn_01e2f6cc(void)
{
    uint32_t *table = (uint32_t *)(void *)g_ram_246c;
    uint32_t *obj = (uint32_t *)(uintptr_t)table[0];

    return (*(volatile uint32_t *)obj == 255u) ? 0u : 1u;
}

/* Stock fn_01e2f874: if idx>=0 store 255 via g_ram_246c[idx]. */
void fn_01e2f874(int32_t idx)
{
    uint32_t *table;
    uint32_t *obj;

    if (idx < 0) {
        return;
    }
    table = (uint32_t *)(void *)g_ram_246c;
    obj = (uint32_t *)(uintptr_t)table[idx];
    *obj = 255u;
}

/* Stock fn_01e0437e: LE u32 from bytes[0..3]. */
uint32_t fn_01e0437e(const uint8_t *p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) |
           ((uint32_t)p[3] << 24);
}
uint32_t tk5_store_u24(const uint8_t *p) __attribute__((alias("fn_01e0437e")));

/* Stock fn_01e2ca9c: LE u32 from bytes at base+off. */
uint32_t fn_01e2ca9c(uint8_t *base, uint32_t off)
{
    const uint8_t *p = base + off;

    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) |
           ((uint32_t)p[3] << 24);
}

/* Stock fn_01e2eaf0: BE u32 from bytes at base+off. */
uint32_t fn_01e2eaf0(uint8_t *base, uint32_t off)
{
    const uint8_t *p = base + off;

    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
           ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}

/* Stock fn_01e2fafc: install bit14 of *g_ram_1104[+314] from r0. */
void fn_01e2fafc(uint32_t v)
{
    uint8_t *obj = *(uint8_t *volatile *)(void *)g_ram_1104;
    volatile uint16_t *p = (volatile uint16_t *)(void *)(obj + 314);
    uint16_t bit = (uint16_t)((v << 14) & 16384u);

    *p = (uint16_t)((*p & (uint16_t)~16384u) | bit);
}
void tk5_fatfs_head1104_half_rmw(uint32_t v)
    __attribute__((alias("fn_01e2fafc")));

/* Stock fn_01e2fb18: install bits8-11 of *g_ram_1104[+314] from r0. */
void fn_01e2fb18(uint32_t v)
{
    uint8_t *obj = *(uint8_t *volatile *)(void *)g_ram_1104;
    volatile uint16_t *p = (volatile uint16_t *)(void *)(obj + 314);
    uint16_t bits = (uint16_t)((v << 8) & 3840u);

    *p = (uint16_t)((*p & (uint16_t)~3840u) | bits);
}

/* Stock fn_01e2c8dc: clamp r0 to [23,517], store half at g_ram_10cc. */
uint32_t fn_01e2c8dc(uint32_t v)
{
    uint32_t out;

    if (v > 517u) {
        out = 517u;
    } else if (v > 23u) {
        out = v;
    } else {
        out = 23u;
    }
    *(volatile uint16_t *)(void *)g_ram_10cc = (uint16_t)out;
    return out;
}
void tk5_settime_half_clamp_store_c8dc(uint32_t v)
    __attribute__((alias("fn_01e2c8dc")));

/* Stock fn_01e2e68a: bit18 of LE u32 at g_ram_10d0[+17]. */
uint32_t fn_01e2e68a(void)
{
    const uint8_t *p = g_ram_10d0;
    uint32_t w = (uint32_t)p[17] | ((uint32_t)p[18] << 8) |
                 ((uint32_t)p[19] << 16) | ((uint32_t)p[20] << 24);

    return (w >> 18) & 1u;
}

/* Stock fn_01e2f992: RMW low byte of *g_ram_1104[+314] from v. */
void fn_01e2f992(uint32_t v)
{
    uint8_t *obj = *(uint8_t *volatile *)(void *)g_ram_1104;
    volatile uint16_t *p = (volatile uint16_t *)(void *)(obj + 314);
    uint16_t old = *p;

    *p = (uint16_t)((old & 0xff00u) | (v & 15u) | ((v << 4) & 0xffu));
}

/* Stock fn_01e3e840: scale -h(g_ram_1148+10)<<20 / 24000 into *[obj]+292. */
void fn_01e3e840(void *obj)
{
    uint8_t *inner = *(uint8_t *volatile *)obj;
    int32_t h =
        (int32_t)*(const volatile uint16_t *)(void *)(g_ram_1148 + 10);
    int32_t scaled = ((-h) << 20) / 24000;

    *(volatile int32_t *)(void *)(inner + 292) = scaled;
}
void tk5_algo_obj_scale_e840(void *obj) __attribute__((alias("fn_01e3e840")));

/* Stock fn_01e10228: clear g_ram_4240 half+232 and select bytes @+274. */
void fn_01e10228(void)
{
    uint8_t *b = g_ram_4240 + 274;

    *(volatile uint16_t *)(void *)(g_ram_4240 + 232) = 0u;
    b[0] = 0u;
    b[1] = 0u;
    b[5] = 0u;
    b[6] = 0u;
    b[7] = 0u;
    b[10] = 0u;
    b[11] = 0u;
    b[12] = 0u;
    b[15] = 0u;
}

/* Stock fn_01e0a640: pack b0 + LE u32 + LE u16 + 0 into dst[0..7]. */
void fn_01e0a640(uint8_t *dst, uint32_t b0, uint32_t w, uint32_t h)
{
    dst[0] = (uint8_t)b0;
    dst[1] = (uint8_t)w;
    dst[2] = (uint8_t)(w >> 8);
    dst[3] = (uint8_t)(w >> 16);
    dst[4] = (uint8_t)(w >> 24);
    dst[5] = (uint8_t)h;
    dst[6] = (uint8_t)(h >> 8);
    dst[7] = 0u;
}

/* Stock fn_01e2cce4: map sel {2→2,4→0,6→1} then store v @ g_ram_2208[idx<<3]. */
void fn_01e2cce4(uint32_t v, uint32_t sel)
{
    uint32_t idx;

    if (sel == 2u)
        idx = 2u;
    else if (sel == 4u)
        idx = 0u;
    else if (sel == 6u)
        idx = 1u;
    else
        return;

    *(volatile uint32_t *)(void *)(g_ram_2208 + (idx << 3)) = v;
}

/* Stock fn_01e444b8: first g_ram_1710 stride-20 slot >= thresh → index (else 5). */
uint32_t fn_01e444b8(uint32_t thresh)
{
    uint32_t i;
    uint32_t out;

    for (i = 0u; i < 6u; i++) {
        uint32_t v =
            *(const uint32_t *)(const void *)(g_ram_1710 + (i * 20u));

        if (v >= thresh)
            break;
    }
    out = (i == 6u) ? 5u : i;
    g_ram_5604[0] = (uint8_t)out;
    return out;
}

/* Stock fn_01e0c84c / tk5_meas_gate: (4a70[124]<5) & !(4400[264]&16). */
uint32_t fn_01e0c84c(void)
{
    uint32_t ok = (g_ram_4a70[124] < 5u) ? 1u : 0u;
    uint32_t clear = ((g_ram_4400[264] & 16u) == 0u) ? 1u : 0u;

    return ok & clear;
}
uint32_t tk5_meas_gate(void) __attribute__((alias("fn_01e0c84c")));

/* Stock fn_01e0eab6: g_ram_38b0[452] ? 3 : 0 (via 0x05A00003 gate). */
uint32_t fn_01e0eab6(void)
{
    uint32_t r0;

    if (g_ram_38b0[452] == 0u)
        r0 = 0u;
    else
        r0 = 94371843u; /* 0x05A00003 */
    if ((r0 & 94371840u) != 94371840u) /* 0x05A00000 */
        r0 = 0u;
    return r0 & 0xffu;
}

/* Stock fn_01e44126: mode0/1 update g_ram_3ab0[+124] + flag g_ram_38b0[37]. */
uint32_t fn_01e44126(uint32_t unused, uint32_t mode, uint32_t val)
{
    (void)unused;

    if (mode == 0u) {
        *(volatile uint32_t *)(void *)(g_ram_3ab0 + 124) = val;
        g_ram_38b0[37] = 1u;
    } else if (mode == 1u) {
        uint32_t cur =
            *(const uint32_t *)(const void *)(g_ram_3ab0 + 124);

        *(volatile uint32_t *)(void *)(g_ram_3ab0 + 124) = cur + val;
        g_ram_38b0[37] = 2u;
    }
    return 0u;
}

/* Stock fn_01e2c208: first non-zero (half>>6) across 8 slots @ *g_ram_2350+96. */
uint32_t fn_01e2c208(void)
{
    uint8_t *base = *(uint8_t *volatile *)(void *)g_ram_2350;
    uint32_t i;
    uint32_t v = 0u;

    if (base == 0)
        return 0u;
    base += 96;
    for (i = 0u; i < 8u; i++) {
        uint16_t h =
            *(const volatile uint16_t *)(const void *)(base + (i * 4u));

        v = (uint32_t)(h >> 6);
        if (v != 0u)
            break;
    }
    if (i == 8u)
        v = 0u;
    return v & 0xffffu;
}

/* Stock fn_01e01020: match key vs g_ram_38ea[0] → 0 else -1. */
int32_t fn_01e01020(uint32_t key)
{
    uint16_t slot =
        *(const volatile uint16_t *)(const void *)g_ram_38ea;

    if (slot == (uint16_t)key)
        return 0;
    return -1;
}

/* Stock fn_01e02e9c: if mode==3 and obj empty, set g_ram_38b0[136]=1. */
void fn_01e02e9c(uint32_t unused, uint32_t mode, uint8_t *obj)
{
    (void)unused;

    if (mode != 3u)
        return;
    if (*(const uint32_t *)(const void *)obj != 0u)
        return;
    if (obj[4] != 0u)
        return;
    g_ram_38b0[136] = 1u;
}

/* Stock fn_01e2cf44: prepend node onto *head if not already linked. */
void fn_01e2cf44(uint32_t **head, uint32_t *node)
{
    uint32_t *cur = *head;

    if (cur != 0) {
        uint32_t *walk = cur;

        for (;;) {
            if (walk == node)
                return;
            walk = *(uint32_t *volatile *)(void *)walk;
            if (walk == 0)
                break;
        }
    }
    *(volatile uint32_t *)(void *)node = (uint32_t)(uintptr_t)cur;
    *head = node;
}

/* Stock fn_01e2ceac: prepend node onto *g_ram_21f4 list if slot live. */
void fn_01e2ceac(uint32_t *node)
{
    uint32_t *head = *(uint32_t *volatile *)(void *)g_ram_21f4;
    uint32_t *first;

    if (head == 0)
        return;
    if (*(const uint32_t *)(const void *)(head + 2) == 0u)
        return;
    first = *(uint32_t *volatile *)(void *)head;
    if (first != 0) {
        uint32_t *walk = first;

        for (;;) {
            if (walk == node)
                return;
            walk = *(uint32_t *volatile *)(void *)walk;
            if (walk == 0)
                break;
        }
    }
    *(volatile uint32_t *)(void *)node = (uint32_t)(uintptr_t)first;
    *(volatile uint32_t *)(void *)head = (uint32_t)(uintptr_t)node;
}

/* Stock fn_01e2bfd2 / tk5_fatfs_half_probe: live half? → 0/1. */
uint32_t fn_01e2bfd2(uint32_t *stk)
{
    uint32_t r1;

    if (stk[0] == 0u) {
        r1 = stk[2];
    } else {
        r1 = *(const uint32_t *)(const void *)(uintptr_t)stk[1];
        if (r1 == stk[2])
            r1 = *(const uint32_t *)(const void *)(uintptr_t)r1;
    }
    return (r1 != 0u) ? 1u : 0u;
}
void *tk5_fatfs_half_probe(void *stk) __attribute__((alias("fn_01e2bfd2")));

/* Stock fn_01e2bfee / tk5_fatfs_half_open: advance half-open cursor. */
uint32_t fn_01e2bfee(uint32_t *stk)
{
    uint32_t r1;

    if (stk[0] == 0u) {
        stk[0] = 1u;
        r1 = stk[2];
    } else {
        r1 = *(const uint32_t *)(const void *)(uintptr_t)stk[1];
        if (r1 == stk[2]) {
            stk[1] = r1;
            r1 = *(const uint32_t *)(const void *)(uintptr_t)r1;
        }
        stk[2] = r1;
    }
    return r1;
}
void *tk5_fatfs_half_open(void *stk) __attribute__((alias("fn_01e2bfee")));

/* Stock fn_01e2b06c: softfloat NaN-ish abs(r0)|abs(r1) > 0x7F800000 → flags OR. */
uint32_t fn_01e2b06c(uint32_t a, uint32_t b)
{
    uint32_t f1 = ((b & 2147483647u) > 2139095040u) ? 1u : 0u;
    uint32_t f0 = ((a & 2147483647u) > 2139095040u) ? 1u : 0u;

    return f0 | f1;
}

/* Stock fn_01e03126 / tk5_fuel_byte9_store_03126: probe *g_ram_3ea0[+44]. */
uint32_t fn_01e03126(uint16_t *out_half)
{
    uint8_t *obj = *(uint8_t *volatile *)(void *)(g_ram_3ea0 + 44);

    if (obj == 0) {
        if (out_half != 0)
            *out_half = 0;
        return 0u;
    }
    if (out_half != 0)
        *out_half = (uint16_t)obj[9];
    return *(const uint32_t *)(const void *)(obj + 4);
}
void *tk5_fuel_byte9_store_03126(uint16_t *out_half)
    __attribute__((alias("fn_01e03126")));

/* Stock fn_01e03148: sibling of 03126; store b[+8], return [obj+0]. */
uint32_t fn_01e03148(uint16_t *out_half)
{
    uint8_t *obj = *(uint8_t *volatile *)(void *)(g_ram_3ea0 + 44);

    if (obj == 0) {
        if (out_half != 0)
            *out_half = 0;
        return 0u;
    }
    if (out_half != 0)
        *out_half = (uint16_t)obj[8];
    return *(const uint32_t *)(const void *)obj;
}

/* Stock fn_01e3a614: clamp low nibble into h[g_ram_1148], OR g_ram_8850. */
uint32_t fn_01e3a614(uint32_t v)
{
    volatile uint16_t *half = (volatile uint16_t *)(void *)g_ram_1148;
    uint32_t base = (uint32_t)(uintptr_t)g_ram_8850;
    uint32_t cur;

    if (v != 255u) {
        if (v >= 10u)
            v = 10u;
        cur = *half;
        cur = (v & 15u) | ((cur >> 4) << 4);
        *half = (uint16_t)cur;
        v = cur;
    } else {
        v = *half;
    }
    v = (v & 15u) | base;
    *half = (uint16_t)v;
    return v;
}

/* Stock fn_01e13e8a: find/claim slot in g_ram_4640[10×16]. */
void fn_01e13e8a(uint32_t key)
{
    uint8_t *slot = g_ram_4640;
    uint32_t i;

    for (i = 0; i <= 9u; i++) {
        uint32_t cur = *(const uint32_t *)(const void *)slot;

        if (cur == key)
            return;
        if (cur == 0xffffffffu) {
            *(volatile uint32_t *)(void *)slot = key;
            *(volatile uint16_t *)(void *)(slot + 4) = 1u;
            *(volatile uint32_t *)(void *)(slot + 8) = 0u;
            *(volatile uint32_t *)(void *)(slot + 12) = 0u;
            return;
        }
        slot += 16;
    }
}

/* Stock fn_01e0209e / tk5_fuel_slot_thresh_gt: meta thresh vs scaled slot. */
uint32_t fn_01e0209e(void)
{
    uint8_t *meta = g_ram_4b70 + 360;
    uint32_t idx = ((uint32_t)meta[5] >> 1) & 1u;
    uint32_t *slot = (uint32_t *)(void *)(g_ram_4b70 + idx * 12u);
    uint32_t scaled = (slot[1] * (uint32_t)meta[4]) / 100u + slot[0];
    uint32_t thresh = *(const uint32_t *)(const void *)meta;

    return (thresh > scaled) ? 1u : 0u;
}
void *tk5_fuel_slot_thresh_gt(void) __attribute__((alias("fn_01e0209e")));

/* Stock fn_01e300ec: compare derived flags vs *g_ram_1104[+25]. */
uint32_t fn_01e300ec(uint32_t mode)
{
    uint8_t *obj = *(uint8_t *volatile *)(void *)g_ram_1104;
    uint32_t off = ((mode & 255u) == 0u) ? 6u : 5u;
    uint32_t b = obj[off + 72u];
    uint32_t bit0 = b & 1u;
    uint32_t f = (0u - bit0) & 3u;
    uint32_t t = f | 12u;

    if ((b & 2u) != 0u)
        f = t;
    {
        uint32_t expect = f | ((b << 2) & 16u);
        uint32_t got = obj[25];

        return (expect == got) ? 1u : 0u;
    }
}

/* Stock fn_01e43faa: mode0/1 update g_ram_3ab0[+108] (sibling of 44126). */
uint32_t fn_01e43faa(uint32_t unused, uint32_t mode, uint32_t val)
{
    (void)unused;

    if (mode == 0u) {
        *(volatile uint32_t *)(void *)(g_ram_3ab0 + 108) = val;
    } else if (mode == 1u) {
        uint32_t cur =
            *(const uint32_t *)(const void *)(g_ram_3ab0 + 108);

        *(volatile uint32_t *)(void *)(g_ram_3ab0 + 108) = cur + val;
    }
    return 0u;
}

/* Stock fn_01e327ac: empty if [g_ram_3cb0+172] == &g_ram_3cb0[+172]. */
uint32_t fn_01e327ac(void)
{
    uint32_t *slot = (uint32_t *)(void *)(g_ram_3cb0 + 172);
    uint32_t cur = *slot;

    return (cur == (uint32_t)(uintptr_t)slot) ? 1u : 0u;
}

/* Stock fn_01e34d48: mode0/1/2 update *[obj+12]+0 cursor. */
uint32_t fn_01e34d48(uint32_t *obj, uint32_t val, uint32_t mode)
{
    uint32_t *inner;

    if (obj == 0)
        return 0u;
    inner = *(uint32_t *volatile *)(void *)(obj + 3);
    if (inner == 0)
        return 0u;
    if (mode == 2u) {
        uint32_t base = *(const uint32_t *)(const void *)(inner + 3);

        *(volatile uint32_t *)(void *)inner = base - val;
    } else if (mode == 1u) {
        uint32_t cur = *(const uint32_t *)(const void *)inner;

        *(volatile uint32_t *)(void *)inner = cur + val;
    } else if (mode == 0u) {
        *(volatile uint32_t *)(void *)inner = val;
    }
    return 0u;
}

/* Stock fn_01e34e12: copy vfs inner fields into out; maybe OR flag. */
uint32_t fn_01e34e12(uint32_t *obj, uint8_t *out)
{
    uint8_t *inner;

    if (obj == 0)
        return 0u;
    inner = *(uint8_t *volatile *)(void *)(obj + 3);
    if (inner == 0)
        return 0u;
    if ((((uint32_t)inner[16]) & 15u) == 3u)
        out[0] = (uint8_t)(out[0] | 4u);
    *(volatile uint32_t *)(void *)(out + 4) =
        *(const uint32_t *)(const void *)(inner + 12);
    *(volatile uint32_t *)(void *)(out + 8) =
        *(const uint32_t *)(const void *)(inner + 8);
    return 0u;
}

/* Stock fn_01e3ceee: clear b[obj+620] when obj non-null. */
void fn_01e3ceee(uint8_t *obj)
{
    if (obj == 0)
        return;
    obj[620] = 0;
}

/* Stock fn_01e2faea: store r0/r1 bytes at *g_ram_1104[+311/+310]. */
void fn_01e2faea(uint32_t lo, uint32_t hi)
{
    uint8_t *obj = *(uint8_t *volatile *)(void *)g_ram_1104;

    obj[311] = (uint8_t)lo;
    obj[310] = (uint8_t)hi;
}
void tk5_fatfs_head1104_byte_pair_faea(uint32_t lo, uint32_t hi)
    __attribute__((alias("fn_01e2faea")));

/* Stock fn_01e3cb7a: g_ram_1564[+8] and [+12] = 12. */
void fn_01e3cb7a(void)
{
    g_ram_1564[8] = 12;
    g_ram_1564[12] = 12;
}

/* Stock fn_01e426f8: clear bit1 of word at g_ram_16dc. */
void fn_01e426f8(void)
{
    uint32_t cur = *(volatile uint32_t *)(void *)g_ram_16dc;

    *(volatile uint32_t *)(void *)g_ram_16dc = cur & ~2u;
}

/* Stock fn_01e2fad6: mask bit3 of v; store to *g_ram_1104[+312/+313]. */
void fn_01e2fad6(uint32_t v)
{
    uint8_t *obj = *(uint8_t *volatile *)(void *)g_ram_1104;
    uint32_t masked = v & ~8u;

    obj[312] = (uint8_t)masked;
    obj[313] = (uint8_t)masked;
}
void tk5_fatfs_head1104_byte_clear_fad6(uint32_t v)
    __attribute__((alias("fn_01e2fad6")));

/* Stock fn_01e34d6a: return *[obj+12]+12 when both non-null. */
uint32_t fn_01e34d6a(uint32_t *obj)
{
    uint32_t *inner;

    if (obj == 0)
        return 0u;
    inner = *(uint32_t *volatile *)(void *)(obj + 3);
    if (inner == 0)
        return 0u;
    return *(const uint32_t *)(const void *)(inner + 3);
}

/* Stock fn_01e34d78: return *[obj+12]+0 when both non-null. */
uint32_t fn_01e34d78(uint32_t *obj)
{
    uint32_t *inner;

    if (obj == 0)
        return 0u;
    inner = *(uint32_t *volatile *)(void *)(obj + 3);
    if (inner == 0)
        return 0u;
    return *(const uint32_t *)(const void *)inner;
}

/* Stock fn_01e3fd84: claim *[obj+116]=1 when currently 0; return claimed. */
uint32_t fn_01e3fd84(uint32_t *obj)
{
    uint32_t cur = *(volatile uint32_t *)(void *)(obj + 29);

    if (cur != 0u)
        return 0u;
    *(volatile uint32_t *)(void *)(obj + 29) = 1u;
    return 1u;
}

/* Stock fn_01e2fb60: *[g_ram_1104]+408 = &fn_01e00c8c when head non-null. */
extern void fn_01e00c8c(void);

void fn_01e2fb60(void)
{
    uint8_t *obj = *(uint8_t *volatile *)(void *)g_ram_1104;

    if (obj == 0)
        return;
    *(volatile uint32_t *)(void *)(obj + 408) =
        (uint32_t)(uintptr_t)&fn_01e00c8c;
}

/* Stock fn_01e00304: store v at tbl[count]; clamp count to 16 then reset to 1. */
void fn_01e00304(uint16_t *tbl, uint32_t v)
{
    uint32_t n = tbl[0];
    uint32_t next = n + 1u;
    uint32_t count = (next > 16u) ? 1u : next;

    tbl[count] = (uint16_t)v;
    tbl[0] = (uint16_t)count;
}

/* Stock fn_01e32ca8: pack b[0..3] LE; return 1 iff == 0x454C4449. */
uint32_t fn_01e32ca8(const uint8_t *p)
{
    uint32_t b3 = p[3];
    uint32_t b2 = p[2];
    uint32_t b1 = p[1];
    uint32_t b0 = p[0];
    uint32_t packed = b0 | (b1 << 8) | (b2 << 16) | (b3 << 24);

    return (packed == 0x454C4449u) ? 1u : 0u;
}
uint32_t tk5_boot_magic_hdle_32ca8(const uint8_t *p)
    __attribute__((alias("fn_01e32ca8")));

/* Stock fn_01e2c590: store LE u32 v at base[off..off+3] (16-bit offs). */
void fn_01e2c590(uint8_t *base, uint32_t off, uint32_t v)
{
    base[(uint16_t)off] = (uint8_t)v;
    base[(uint16_t)(off + 1u)] = (uint8_t)(v >> 8);
    base[(uint16_t)(off + 2u)] = (uint8_t)(v >> 16);
    base[(uint16_t)(off + 3u)] = (uint8_t)(v >> 24);
}
void tk5_fatfs_pkt_tail_fbce(uint8_t *base, uint32_t off, uint32_t v)
    __attribute__((alias("fn_01e2c590")));

/* Stock fn_01e11dfc: clear bit in halfword bank (no-op if bit==-1). */
void fn_01e11dfc(uint8_t *base, int32_t bit)
{
    uint32_t off;
    uint16_t cur;
    uint32_t shift;

    if (bit == -1)
        return;
    off = ((uint32_t)bit >> 3) & 0x1ffffffeU;
    cur = *(volatile uint16_t *)(void *)(base + off);
    shift = (uint32_t)bit & 15u;
    *(volatile uint16_t *)(void *)(base + off) =
        (uint16_t)(cur & (uint16_t)~(1u << shift));
}

/* Stock fn_01e2c8fc: RMW bit18 of LE u32 at g_ram_10d0[+17]; keep [+21]. */
void fn_01e2c8fc(uint32_t v)
{
    uint8_t *p = g_ram_10d0;
    uint32_t w = (uint32_t)p[17] | ((uint32_t)p[18] << 8) |
                 ((uint32_t)p[19] << 16) | ((uint32_t)p[20] << 24);
    uint8_t b21 = p[21];

    w &= 0xfffbffffu;
    if (v != 0u)
        w |= ((v & 1u) << 18);
    p[17] = (uint8_t)w;
    p[18] = (uint8_t)(w >> 8);
    p[19] = (uint8_t)(w >> 16);
    p[20] = (uint8_t)(w >> 24);
    p[21] = b21;
}

/* Stock fn_01e3ab24: first g_ram_1148[+20..] > thresh → b[+50]-idx else 0. */
uint32_t fn_01e3ab24(uint32_t thresh)
{
    uint32_t idx = 0;
    uint32_t off = 20;

    for (;;) {
        if ((uint32_t)g_ram_1148[off] > thresh)
            return (uint32_t)(uint8_t)(g_ram_1148[50] - idx);
        {
            uint32_t span = off - 18u;

            off++;
            idx++;
            if (span >= 31u)
                return 0u;
        }
    }
}

/* Stock fn_01e3fd54: walk g_ram_4f28 list; match h[+116]==key → node-52. */
uint32_t fn_01e3fd54(uint32_t key)
{
    uintptr_t node;
    uintptr_t sentinel;

    if (g_ram_4f28[114] == 0u)
        return 0u;
    node = *(const uint32_t *)(const void *)(g_ram_4f28 + 116);
    sentinel = (uintptr_t)(g_ram_4f28 + 116);
    if (node == sentinel)
        return 0u;
    for (;;) {
        uint16_t half =
            *(const uint16_t *)(const void *)(node + 116);

        if (half == (uint16_t)key)
            return (uint32_t)(node - 52u);
        node = *(const uint32_t *)(const void *)node;
        if (node == sentinel)
            return 0u;
    }
}
uint32_t tk5_algo_list_find_by_half(uint32_t key)
    __attribute__((alias("fn_01e3fd54")));

/* Stock fn_01e2c5d6: clear *g_ram_2350 slots where (h[+2]>>4)==key. */
void fn_01e2c5d6(uint32_t key)
{
    uint8_t *tbl = *(uint8_t **)(void *)g_ram_2350;
    uint32_t off;

    if (tbl == 0)
        return;
    for (off = 0; off != 96u; off += 4u) {
        uint16_t hi = *(uint16_t *)(void *)(tbl + off + 2u);

        if ((uint32_t)(hi >> 4) != key)
            continue;
        *(uint16_t *)(void *)(tbl + off) = 0;
        *(uint16_t *)(void *)(tbl + off + 2u) = 0;
    }
}

/* Stock fn_01e426aa: scan g_ram_536d records for *ptr[+47]==key. */
uint32_t fn_01e426aa(uint32_t key)
{
    uint8_t *base = g_ram_536d;
    uint8_t *p = base;

    for (;;) {
        uint16_t half = *(const uint16_t *)(const void *)(p + 31);

        if (half != 0u) {
            uintptr_t ptr = *(const uint32_t *)(const void *)(p + 47);

            if (ptr != 0u &&
                *(const uint8_t *)(const void *)ptr == (uint8_t)key)
                return (uint32_t)(uintptr_t)p;
        }
        {
            uint8_t *mark = p + 99;

            p += 280;
            if (mark < base + 99)
                continue;
            return 0u;
        }
    }
}

/* Stock fn_01e00c9a: if arg==0 probe half@g_ram_38b0+58 else 255. */
int32_t fn_01e00c9a(uint32_t arg)
{
    int32_t idx = 0;
    int32_t limit = (arg == 0u) ? 1 : 0;
    uint8_t *base = g_ram_38b0;
    uint8_t *p = (arg == 0u) ? (base + 58) : base;

    while ((int8_t)idx < limit) {
        uint16_t half =
            *(const uint16_t *)(const void *)(p + ((uint32_t)(int8_t)idx << 1));

        if (half == 0u)
            return (int32_t)(int8_t)idx;
        idx++;
    }
    return (int32_t)(int8_t)255;
}

/* Stock fn_01e3d2c0: clamp v into obj[+471] vs g_ram_1148 caps; store word@+288. */
void *fn_01e3d2c0(void *obj, int32_t v)
{
    uint8_t *slot = (uint8_t *)obj + 468;
    int32_t cur = v;
    uint32_t maxb;
    int32_t hi;

    slot[3] = (uint8_t)cur;
    if (cur < 0) {
        cur = 0;
        slot[3] = 0;
    } else if (cur >= 11) {
        cur = 10;
        slot[3] = 10;
    }
    maxb = g_ram_1148[3];
    if (maxb != 255u && cur > (int32_t)maxb) {
        cur = (int32_t)maxb;
        slot[3] = (uint8_t)cur;
    }
    hi = (int32_t)((uint32_t)*(const uint16_t *)(const void *)g_ram_1148 >> 12);
    cur = (int32_t)(int8_t)(uint8_t)cur;
    if (cur >= hi)
        cur = hi;
    slot[3] = (uint8_t)cur;
    *(uint32_t *)(void *)((uint8_t *)obj + 288) = (uint32_t)cur;
    return obj;
}
void *tk5_algo_obj_clamp_store_d2c0(void *obj, int32_t v)
    __attribute__((alias("fn_01e3d2c0")));

/* Stock fn_01e17ea4: clear one bit in sleep bank under *g_ram_3ab0[+184]. */
void fn_01e17ea4(uint32_t ts)
{
    uint8_t *root;
    uint8_t *ctl;
    uint8_t cnt;
    int32_t diff;
    int32_t bit;
    int32_t woff;
    uint32_t *word;

    if (ts == 0u)
        return;
    root = *(uint8_t **)(void *)(g_ram_3ab0 + 184);
    ctl = root + 184;
    cnt = ctl[5];
    if (cnt == 0u)
        return;
    diff = (int32_t)ts - (int32_t)*(const uint32_t *)(const void *)ctl;
    ctl[5] = (uint8_t)(cnt - 1u);
    bit = diff / 156;
    woff = (diff / 4992) << 2;
    word = (uint32_t *)(void *)(root + woff + 168);
    bit &= 31;
    *word = *word & ~(1u << bit);
}

/* Stock fn_01e21f82: spo2/sleep window gate over g_ram_3cb0; 0=ok 1=block. */
uint32_t fn_01e21f82(uint32_t ts)
{
    uint8_t *b = g_ram_3cb0;
    uint32_t mode = *(const uint32_t *)(const void *)(b + 376);

    if (mode == 3u || mode == 0u) {
        uint32_t t0 = *(const uint32_t *)(const void *)(b + 356);

        if (t0 >= ts)
            return 1u;
        if (ts - t0 > 899u)
            return 1u;
        if (*(const uint32_t *)(const void *)(b + 368) != 1u)
            return 1u;
        if (*(const uint16_t *)(const void *)(b + 364) > 1u)
            return 0u;
        return 1u;
    }

    {
        uint32_t t1 = *(const uint32_t *)(const void *)(b + 360);

        if (t1 < ts && (ts - t1) <= 599u &&
            *(const uint32_t *)(const void *)(b + 372) == 1u &&
            *(const uint16_t *)(const void *)(b + 366) > 1u)
            return 0u;
    }

    {
        uint32_t t0 = *(const uint32_t *)(const void *)(b + 356);

        if (t0 >= ts)
            return 1u;
        if (ts - t0 > 899u)
            return 1u;
        if (*(const uint32_t *)(const void *)(b + 368) != 1u)
            return 1u;
        if (*(const uint16_t *)(const void *)(b + 364) > 2u)
            return 0u;
        return 1u;
    }
}

/* Stock fn_01e2a9d2: copy ≤n bytes; zeropad remainder after NUL. */
void fn_01e2a9d2(uint8_t *dst, const uint8_t *src, uint32_t n)
{
    uint32_t rem = n;

    if (rem == 0u)
        return;
    for (;;) {
        uint8_t c = *src++;
        uint32_t prev = rem;

        *dst++ = c;
        rem = prev - 1u;
        if (prev == 1u)
            return;
        if (c != 0u)
            continue;
        break;
    }
    while (rem != 0u) {
        *dst++ = 0;
        rem--;
    }
}
void tk5_fatfs_strncpy_zeropad(uint8_t *dst, const uint8_t *src, uint32_t n)
    __attribute__((alias("fn_01e2a9d2")));

/* Stock fn_01e34eee: parse decimal digits from *pp, advance *pp. */
int32_t fn_01e34eee(uint8_t **pp)
{
    uint8_t *p = *pp;
    uint32_t d0 = *p++;
    int32_t dig = (int32_t)d0 - 48;
    int32_t acc = 0;

    if ((uint32_t)dig > 9u)
        return 0;

    for (;;) {
        *pp = p;
        {
            int32_t ch = (int8_t)p[-1];
            uint32_t next = *p++;

            ch += acc * 10;
            dig = (int32_t)next - 48;
            acc = ch - 48;
            if ((uint32_t)dig >= 10u)
                break;
        }
    }
    return acc;
}
int32_t tk5_algo_parse_digits(uint8_t **pp)
    __attribute__((alias("fn_01e34eee")));

/* Stock fn_01e32314: intrusive sorted list insert by ([node+24] & 0xffffff). */
void fn_01e32314(void *node, void *sentinel)
{
    uint32_t *n = (uint32_t *)node;
    uint32_t *s = (uint32_t *)sentinel;
    uint32_t *cur = (uint32_t *)(uintptr_t)s[0];
    uint32_t *prev;
    uint32_t key;

    if (cur == s) {
        prev = (uint32_t *)(uintptr_t)s[1];
        s[1] = (uint32_t)(uintptr_t)n;
    } else {
        key = n[6] & 0x00ffffffu;
        for (;;) {
            uint32_t cur_key = cur[6] & 0x00ffffffu;

            if (key < cur_key) {
                prev = (uint32_t *)(uintptr_t)cur[1];
                cur[1] = (uint32_t)(uintptr_t)n;
                s = cur;
                break;
            }
            cur = (uint32_t *)(uintptr_t)cur[0];
            if (cur == s) {
                prev = (uint32_t *)(uintptr_t)s[1];
                s[1] = (uint32_t)(uintptr_t)n;
                break;
            }
        }
    }
    n[0] = (uint32_t)(uintptr_t)s;
    n[1] = (uint32_t)(uintptr_t)prev;
    prev[0] = (uint32_t)(uintptr_t)n;
}
void tk5_settime_list_insert_key24(void *node, void *sentinel)
    __attribute__((alias("fn_01e32314")));

/* Stock fn_01e21f10: hour-of-day window gate; secondary writes g_ram_3ab0 bank. */
uint32_t fn_01e21f10(uint32_t ts)
{
    uint8_t *cfg = g_ram_0ad5;
    uint32_t h0 = cfg[0];
    uint32_t h1 = cfg[1];
    uint32_t hour = (ts % 86400u) / 3600u;
    uint8_t *slot;
    uint32_t w0;
    uint32_t w1;
    uint32_t in;

    if (h1 > h0) {
        if (hour < h1 && hour >= h0)
            return 1u;
    } else {
        if (hour < h1 || hour >= h0)
            return 1u;
    }

    slot = *(uint8_t **)(void *)(g_ram_3ab0 + 236) + 239;
    if (slot[0] == 0u)
        return 0u;

    w0 = cfg[2];
    w1 = cfg[3];
    if (w1 > w0) {
        if (hour >= w1)
            in = 0u;
        else if (hour >= w0)
            in = 1u;
        else
            in = 0u;
    } else {
        if (hour < w1 || hour >= w0)
            in = 1u;
        else
            in = 0u;
    }
    slot[2] = (uint8_t)in;
    return in;
}

/* Stock fn_01e147ee: BLE glue status from obj bytes + flag nibbles. */
uint32_t fn_01e147ee(const uint8_t *obj, uint32_t flags)
{
    uint32_t nibble = (flags >> 12) & 15u;
    uint32_t rank = (nibble == 0u) ? 0u : (nibble + 1u);
    uint32_t need;

    if ((flags & 1024u) != 0u && obj[7] == 0u)
        return 5u;
    if ((flags & 2048u) != 0u && obj[8] == 0u)
        return 8u;

    need = (nibble != 0u) ? 1u : 0u;
    if (obj[6] == 0u) {
        if (need != 0u)
            return 15u;
    }
    if (rank > obj[6])
        return 12u;
    return 0u;
}

/* Stock fn_01e04474: CRC32 poly 0xEDB88320; seed_ptr NULL → ~0. */
uint32_t fn_01e04474(const uint8_t *buf, uint32_t len, const uint32_t *seed_ptr)
{
    uint32_t crc;
    uint32_t i;

    crc = (seed_ptr == 0) ? 0xffffffffu : ~(*seed_ptr);
    for (i = 0; i < len; i++) {
        int bit;

        crc ^= buf[i];
        for (bit = 0; bit < 8; bit++) {
            uint32_t mask = 0u - (crc & 1u);

            crc = (crc >> 1) ^ (mask & 0xedb88320u);
        }
    }
    return ~crc;
}
uint32_t tk5_fatfs_crc32(const uint8_t *buf, uint32_t len, const uint32_t *seed_ptr)
    __attribute__((alias("fn_01e04474")));

/* Stock fn_01e240d0: clamp/mod-25 index into word table. */
uint32_t fn_01e240d0(void *table, int32_t idx_in)
{
    int32_t r1 = idx_in;
    int32_t r2;
    int32_t r3;
    uint32_t r4;
    int32_t r4s;

    r2 = r1 + 10;
    r3 = (int32_t)(int16_t)r2;
    if (!(r3 > 0))
        r2 = 0;
    r2 += 14;
    r3 = r2 - r1;
    r4 = (uint32_t)(uint16_t)r3;
    r2 = 25;
    r4 = r4 % (uint32_t)r2;
    r3 = r3 - (int32_t)r4;
    r1 += r3;
    r3 = -11;
    r3 = r3 - r1;
    r4s = (int32_t)(int16_t)r3;
    if (!(r4s > -25))
        r3 = -25;
    r1 += 10;
    r3 += r1;
    r3 += 25;
    r4 = (uint32_t)(uint16_t)r3;
    r2 = (int32_t)(r4 % (uint32_t)r2);
    r2 = r2 - r3;
    r1 += r2;
    r1 = (int32_t)(int16_t)r1;
    return ((uint32_t *)table)[r1];
}
uint32_t tk5_wear_table_index_40d0(void *table, int32_t idx_in)
    __attribute__((alias("fn_01e240d0")));

/* Stock fn_01e079f0: civil date → weekday 1..7 (Sakamoto-style). */
uint32_t fn_01e079f0(uint32_t year, uint32_t month, uint32_t day)
{
    uint32_t r0 = year;
    uint32_t r1 = month;
    uint32_t r2 = day;
    uint32_t r3;
    uint32_t r4;

    r3 = (r1 - 1u) & 0xffu;
    if (!(r3 > 1u)) {
        r0 -= 1u;
        r1 += 12u;
    }
    r0 = r0 & 0xffffu;
    r3 = r0 / 100u;
    r2 = r2 & 0xffu;
    r1 = r1 & 0xffu;
    r4 = r1 << 1;
    r2 += r4;
    r2 += r0;
    r4 = r0 >> 2;
    r2 += r4;
    r2 = r2 - r3;
    r0 = r0 / 400u;
    r0 += r2;
    r1 = r1 * 3u;
    r1 += 3u;
    r1 = r1 / 5u;
    r0 += r1;
    r0 = (uint32_t)((int32_t)r0 % 7);
    r0 += 1u;
    return r0 & 0xffu;
}

/* Stock fn_01e01e18: LFSR-ish XOR stream over buf[len]. */
void fn_01e01e18(uint32_t seed, uint8_t *buf, uint32_t len, uint32_t flag)
{
    uint32_t r0 = seed;
    uint8_t *r1 = buf;
    uint32_t r2 = len;
    uint32_t r3 = flag;
    uint32_t r4;
    uint32_t r5;
    uint32_t r6;

    if (r3 != 0u) {
        r3 >>= 2;
        r0 ^= r3;
    }
    r3 = r1[0];
    r3 ^= r0;
    r2 -= 1u;
    *r1++ = (uint8_t)r3;
    if (r2 == 0u)
        return;
    r3 = (uint32_t)(int32_t)-4130;
    do {
        r4 = r0 << 1;
        r4 &= r3;
        r0 = r0 & 0xffffu;
        r5 = r0 >> 15;
        r4 |= r5;
        r6 = r0 >> 11;
        r6 ^= r5;
        r6 = (r6 << 12) & 4096u;
        r4 |= r6;
        r0 >>= 4;
        r0 ^= r5;
        r5 = r1[0];
        r0 = (r0 << 5) & 32u;
        r0 |= r4;
        r4 = r5 ^ r0;
        r2 -= 1u;
        *r1++ = (uint8_t)r4;
    } while (r2 != 0u);
}

/* Stock fn_01e3402e: align base, init arena header + free list. */
void fn_01e3402e(uint8_t *base, uint32_t size)
{
    uint32_t r2 = (uint32_t)(uintptr_t)base;
    uint32_t r0;
    uint32_t r1 = size;
    uint32_t r3 = 0;
    uint32_t r4;
    uint32_t r5;
    uint32_t r6;
    uint8_t *obj;
    uint8_t *blk;

    r0 = r2 & 3u;
    r0 = 4u - r0;
    if ((r2 & 3u) == 0u)
        r0 = 0;
    r0 += r2;
    r4 = r0 + 36u;
    r5 = r4 & 3u;
    r6 = 4u - r5;
    r5 = 0;
    if ((r4 & 3u) != 0u)
        r5 = r6;
    r4 += r5;
    r2 += r1;
    r2 = r2 - r4;

    obj = (uint8_t *)(uintptr_t)r0;
    blk = (uint8_t *)(uintptr_t)r4;
    *(uint32_t *)(blk + 8) = r2;
    obj[20] = 4;
    *(uint16_t *)(obj + 22) = (uint16_t)r3;
    *(uint32_t *)(obj + 28) = r3;
    *(uint32_t *)(obj + 24) = r1;
    *(uint32_t *)(obj + 16) = r3;
    *(uint32_t *)(obj + 0) = r0;
    *(uint32_t *)(obj + 4) = r0;
    *(uint32_t *)(obj + 12) = r4;
    *(uint32_t *)(blk + 0) = r0 + 8u;
    *(uint32_t *)(blk + 4) = r0 + 8u;
    *(uint32_t *)(obj + 8) = r4;
}
void tk5_userlog_obj_arena_init_402e(uint8_t *base, uint32_t size)
    __attribute__((alias("fn_01e3402e")));

/* Stock fn_01e09cf6: 1 iff [g_ram_3cb0+48]==[g_ram_3cb0+52]. */
uint32_t fn_01e09cf6(void)
{
    uint32_t a = *(const uint32_t *)(const void *)(g_ram_3cb0 + 48);
    uint32_t b = *(const uint32_t *)(const void *)(g_ram_3cb0 + 52);

    return (a == b) ? 1u : 0u;
}
uint32_t tk5_settime_rom_copy12(void)
    __attribute__((alias("fn_01e09cf6")));

/* Stock fn_01e2c940: probe/update 24 half-slots @ *g_ram_2350. */
void fn_01e2c940(uint32_t key4, uint32_t half, uint32_t mode)
{
    uint8_t *tbl = *(uint8_t **)(void *)g_ram_2350;
    uint8_t *p;
    uint32_t i;
    uint16_t hi;
    uint16_t lo;

    if (tbl == 0)
        return;
    p = tbl + 2;
    for (i = 0; i < 24u; i++) {
        hi = *(uint16_t *)(void *)p;
        if ((uint32_t)(hi >> 4) == key4) {
            lo = *(uint16_t *)(void *)(p - 2);
            if ((uint32_t)lo == half) {
                if (mode == 0u) {
                    *(uint16_t *)(void *)(p - 2) = 0;
                    *(uint16_t *)(void *)p = 0;
                } else {
                    uint16_t packed = (uint16_t)((hi & 0xfff0u) | (mode & 15u));

                    *(uint16_t *)(void *)p = packed;
                }
                return;
            }
        }
        p += 4;
    }
    if (mode == 0u)
        return;
    p = tbl + 2;
    for (i = 0; i < 24u; i++) {
        hi = *(uint16_t *)(void *)p;
        if (hi <= 15u) {
            *(uint16_t *)(void *)(p - 2) = (uint16_t)half;
            *(uint16_t *)(void *)p =
                (uint16_t)((mode & 15u) | ((key4 & 0xffffu) << 4));
            return;
        }
        p += 4;
    }
}

/* Stock fn_01e09b0c: PPG measure window — bump count, optional wrap reset,
 * then signed min/max track of sample into obj[+0/+4/+8/+12]; *flag=1 on wrap. */
int32_t fn_01e09b0c(uint32_t *obj, int32_t sample, uint8_t *flag)
{
    uint16_t count;
    uint16_t limit;
    int32_t ret;
    int32_t *hi_slot;
    int32_t *alt_hi;
    int32_t cur;

    if (obj == 0)
        return -1;
    *flag = 0;
    count = *(uint16_t *)(void *)((uint8_t *)obj + 18);
    count = (uint16_t)(count + 1u);
    *(uint16_t *)(void *)((uint8_t *)obj + 18) = count;
    limit = *(uint16_t *)(void *)((uint8_t *)obj + 16);
    if (count == limit) {
        int32_t old8 = (int32_t)obj[2];
        int32_t old12 = (int32_t)obj[3];

        obj[0] = 0x80000000u;
        obj[1] = 0x7FFFFFFFu;
        obj[2] = 0x80000000u;
        obj[3] = 0x7FFFFFFFu;
        *(uint16_t *)(void *)((uint8_t *)obj + 18) = 0;
        *flag = 1;
        ret = old8 - old12;
        hi_slot = (int32_t *)(void *)(obj + 3);
        alt_hi = (int32_t *)(void *)(obj + 1);
        cur = (int32_t)0x7FFFFFFF;
    } else {
        cur = (int32_t)obj[1];
        hi_slot = (int32_t *)(void *)(obj + 3);
        alt_hi = (int32_t *)(void *)(obj + 1);
        ret = -1;
    }

    if (cur > sample) {
        *hi_slot = cur;
        hi_slot = alt_hi;
        *hi_slot = sample;
    } else if (*hi_slot > sample) {
        *hi_slot = sample;
    }

    cur = (int32_t)obj[0];
    if (cur < sample) {
        obj[2] = (uint32_t)cur;
        obj[0] = (uint32_t)sample;
    } else {
        cur = (int32_t)obj[2];
        if (cur < sample)
            obj[2] = (uint32_t)sample;
    }
    return ret;
}

/* Stock fn_01e3e2ea: [obj+480]=a; [obj+484]=b. */
void fn_01e3e2ea(uint32_t *obj, uint32_t a, uint32_t b)
{
    obj[120] = a;
    obj[121] = b;
}

/* Stock fn_01e427f0: permute 16B obj (offsets 6/9 untouched). */
void fn_01e427f0(uint8_t *obj)
{
    uint8_t b0 = obj[0];
    uint8_t b1 = obj[1];
    uint8_t b2 = obj[2];
    uint8_t b3 = obj[3];
    uint8_t b4 = obj[4];
    uint8_t b5 = obj[5];
    uint8_t b7 = obj[7];
    uint8_t b8 = obj[8];
    uint8_t b10 = obj[10];
    uint8_t b11 = obj[11];
    uint8_t b12 = obj[12];
    uint8_t b13 = obj[13];
    uint8_t b14 = obj[14];
    uint8_t b15 = obj[15];

    obj[0] = b8;
    obj[1] = b11;
    obj[2] = b12;
    obj[3] = b15;
    obj[4] = b2;
    obj[5] = b1;
    obj[7] = b5;
    obj[8] = b10;
    obj[10] = b14;
    obj[11] = b13;
    obj[12] = b0;
    obj[13] = b7;
    obj[14] = b4;
    obj[15] = b3;
}
void tk5_delay_obj_nibble_shuffle_27f0(uint8_t *obj)
    __attribute__((alias("fn_01e427f0")));

/* Stock fn_01e01040: if fn_01e01020(key)!=-1, store val at g_ram_38b0[off+3]. */
void fn_01e01040(uint32_t key, uint32_t val)
{
    int32_t off = fn_01e01020(key);

    if (off == -1)
        return;
    g_ram_38b0[off + 3] = (uint8_t)val;
}

/* Stock fn_01e09bb0: ring push word via fn_01e09b7a depth. */
void fn_01e09bb0(uint32_t *obj, uint32_t val)
{
    uint32_t depth = fn_01e09b7a(obj);
    uint16_t mask = *(const uint16_t *)(const void *)((const uint8_t *)obj + 12);
    uint32_t *buf;
    uint32_t write;

    if (depth > mask)
        return;
    buf = (uint32_t *)(uintptr_t)obj[0];
    write = obj[2];
    buf[mask & write] = val;
    obj[2] = write + 1u;
}

/* Stock fn_01e09b90: ring pop word via fn_01e09b7a depth. */
void fn_01e09b90(uint32_t *obj, uint32_t *out)
{
    uint32_t depth = fn_01e09b7a(obj);
    uint32_t *buf;
    uint32_t read;
    uint16_t mask;

    if (depth == 0u)
        return;
    buf = (uint32_t *)(uintptr_t)obj[0];
    read = obj[1];
    mask = *(const uint16_t *)(const void *)((const uint8_t *)obj + 12);
    *out = buf[read & mask];
    obj[1] = read + 1u;
}

/* Stock fn_01e1be04: ring push word via fn_01e1bddc depth. */
void fn_01e1be04(uint32_t *obj, uint32_t val)
{
    uint32_t depth = fn_01e1bddc(obj);
    uint16_t mask = *(const uint16_t *)(const void *)((const uint8_t *)obj + 12);
    uint32_t *buf;
    uint32_t write;

    if (depth > mask)
        return;
    buf = (uint32_t *)(uintptr_t)obj[0];
    write = obj[2];
    buf[mask & write] = val;
    obj[2] = write + 1u;
}

/* Stock fn_01e1bde4: ring pop word via fn_01e1bddc depth. */
void fn_01e1bde4(uint32_t *obj, uint32_t *out)
{
    uint32_t depth = fn_01e1bddc(obj);
    uint32_t *buf;
    uint32_t read;
    uint16_t mask;

    if (depth == 0u)
        return;
    buf = (uint32_t *)(uintptr_t)obj[0];
    read = obj[1];
    mask = *(const uint16_t *)(const void *)((const uint8_t *)obj + 12);
    *out = buf[read & mask];
    obj[1] = read + 1u;
}

/* Stock fn_01e26d18: ring push half via fn_01e1753e depth. */
void fn_01e26d18(uint32_t *obj, uint32_t val)
{
    uint32_t depth = fn_01e1753e(obj);
    uint16_t mask = *(const uint16_t *)(const void *)((const uint8_t *)obj + 12);
    uint16_t *buf;
    uint32_t write;

    if (depth > mask)
        return;
    buf = (uint16_t *)(uintptr_t)obj[0];
    write = obj[2];
    buf[mask & write] = (uint16_t)val;
    obj[2] = write + 1u;
}

/* Stock fn_01e17546: ring pop half via fn_01e1753e depth. */
void fn_01e17546(uint32_t *obj, uint16_t *out)
{
    uint32_t depth = fn_01e1753e(obj);
    uint16_t *buf;
    uint32_t read;
    uint16_t mask;

    if (depth == 0u)
        return;
    buf = (uint16_t *)(uintptr_t)obj[0];
    read = obj[1];
    mask = *(const uint16_t *)(const void *)((const uint8_t *)obj + 12);
    *out = buf[read & mask];
    obj[1] = read + 1u;
}

/* Stock fn_01e09c90: bump g_ram_3cb0[+52] via 09c84; 1 iff ==[+48]. */
uint32_t fn_01e09c90(void)
{
    uint32_t *arena = (uint32_t *)(void *)g_ram_3cb0;
    uint32_t cap = arena[12];
    uint32_t bumped = fn_01e09c84(arena[13]);

    return bumped == cap ? 1u : 0u;
}
uint32_t tk5_settime_slot_ring_gate(void)
    __attribute__((alias("fn_01e09c90")));

/* Stock fn_01e42ea0: chunked XOR via fn_01e01e18. */
void fn_01e42ea0(uint32_t key, uint8_t *buf, uint32_t len, uint32_t off,
                 uint32_t chunk)
{
    while (len != 0u) {
        uint32_t n = len;
        uint32_t seed;

        if (n > chunk)
            n = chunk;
        seed = ((off >> 2) ^ key) & 0xffffu;
        fn_01e01e18(seed, buf, n, 0u);
        off += n;
        buf += n;
        len -= n;
    }
}

/* Stock fn_01e1be24: optional 3×pop then 3×push via tip ring helpers. */
void fn_01e1be24(uint32_t *obj, const uint32_t *triple)
{
    uint16_t mask;
    uint32_t depth;
    uint32_t tmp;

    if (obj == 0)
        return;
    mask = *(const uint16_t *)(const void *)((const uint8_t *)obj + 12);
    depth = fn_01e1bddc(obj);
    if ((1u - depth + (uint32_t)mask) <= 3u) {
        fn_01e1bde4(obj, &tmp);
        fn_01e1bde4(obj, &tmp);
        fn_01e1bde4(obj, &tmp);
    }
    fn_01e1be04(obj, triple[0]);
    fn_01e1be04(obj, triple[1]);
    fn_01e1be04(obj, triple[2]);
}

/* Stock fn_01e300aa: reverse-copy 7+7 into pad, append 2 bytes, XOR 16. */
void fn_01e300aa(uint8_t *xor_src, void *obj_b, void *obj_a, uint32_t tail_b,
                 uint32_t mid_b, uint8_t *dst)
{
    uint8_t pad[16];
    uint32_t i;

    fn_01e2eb08(obj_a, pad);
    fn_01e2eb08(obj_b, pad + 7);
    pad[14] = (uint8_t)mid_b;
    pad[15] = (uint8_t)tail_b;
    for (i = 0u; i < 16u; i++)
        dst[i] = (uint8_t)(xor_src[i] ^ pad[i]);
}

/* Stock fn_01e26d3a: halfword twin of 1be24 via 1753e/17546/26d18. */
void fn_01e26d3a(uint32_t *obj, const int16_t *triple)
{
    uint16_t mask;
    uint32_t depth;
    uint16_t tmp;

    if (obj == 0)
        return;
    mask = *(const uint16_t *)(const void *)((const uint8_t *)obj + 12);
    depth = fn_01e1753e(obj);
    if ((1u - depth + (uint32_t)mask) <= 3u) {
        fn_01e17546(obj, &tmp);
        fn_01e17546(obj, &tmp);
        fn_01e17546(obj, &tmp);
    }
    fn_01e26d18(obj, (uint32_t)(int32_t)triple[0]);
    fn_01e26d18(obj, (uint32_t)(int32_t)triple[1]);
    fn_01e26d18(obj, (uint32_t)(int32_t)triple[2]);
}

/* Stock fn_01e146e2: parse LE u16 header fields into obj slots via 2bfc4. */
void fn_01e146e2(uint32_t *obj)
{
    uint8_t *base = (uint8_t *)(uintptr_t)obj[0];
    uint32_t len = fn_01e2bfc4(base, 0u);
    uint32_t flags;
    uint32_t f4;
    uint32_t new_base;
    uint32_t adj;
    uint32_t p6;
    uint32_t p_end;

    *(uint16_t *)(void *)((uint8_t *)obj + 4) = (uint16_t)len;
    if (len == 0u) {
        *(uint16_t *)(void *)((uint8_t *)obj + 6) = 0;
        f4 = 0u;
        adj = 0u;
        p6 = 0u;
        p_end = 0u;
        new_base = 0u;
    } else {
        flags = fn_01e2bfc4(base, 2u);
        *(uint16_t *)(void *)((uint8_t *)obj + 6) = (uint16_t)flags;
        f4 = fn_01e2bfc4(base, 4u);
        new_base = (uint32_t)(uintptr_t)(base + len);
        if ((flags & 512u) == 0u) {
            p_end = (uint32_t)(uintptr_t)(base + 8);
            adj = len - 8u;
        } else {
            p_end = (uint32_t)(uintptr_t)(base + 22);
            adj = len - 22u;
        }
        p6 = (uint32_t)(uintptr_t)(base + 6);
    }
    *(uint16_t *)(void *)((uint8_t *)obj + 8) = (uint16_t)f4;
    obj[3] = p6;
    *(uint16_t *)(void *)((uint8_t *)obj + 16) = (uint16_t)adj;
    obj[5] = p_end;
    obj[0] = new_base;
}

/* Stock fn_01e148f6: seed obj[0] from g_ram_248c[+12]; match h[+8]==key. */
uint32_t fn_01e148f6(uint32_t *obj, uint32_t key)
{
    uint32_t found = 0u;

    if (key == 0u)
        return 0u;
    obj[0] = *(const uint32_t *)(const void *)(g_ram_248c + 12);
    if (obj[0] == 0u)
        return 0u;
    for (;;) {
        fn_01e146e2(obj);
        if ((uint32_t)*(const uint16_t *)(const void *)((const uint8_t *)obj + 8) ==
            key) {
            found = 1u;
            break;
        }
        if (obj[0] == 0u)
            break;
    }
    return found;
}

/* Stock fn_01e09b82: 1 - depth + mask (free ring slots). */
uint32_t fn_01e09b82(uint32_t *obj)
{
    uint16_t mask = *(const uint16_t *)(const void *)((const uint8_t *)obj + 12);
    uint32_t depth = fn_01e09b7a(obj);

    return 1u - depth + (uint32_t)mask;
}

/* Stock fn_01e080a0 / fn_01e080b0: if [468]==0 then set 1 via 069b4. */
void fn_01e080a0(void)
{
    if (fn_01e069a8() == 0u)
        fn_01e069b4(1u);
}
void fn_01e080b0(void) __attribute__((alias("fn_01e080a0")));

/* Stock fn_01e0959e: 1 iff 0443a!=0 and charge_flag==0. */
uint32_t fn_01e0959e(void)
{
    if (fn_01e0443a() == 0u)
        return 0u;
    return fn_01e09590() == 0 ? 1u : 0u;
}

/* Stock fn_01e14834: walk g_ram_24ac half-open list for h[+4]..h[+6] span. */
uint32_t fn_01e14834(uint32_t key)
{
    uint32_t stk[3];
    uint32_t node;

    fn_01e2d414(stk, (uint32_t *)(void *)g_ram_24ac);
    for (;;) {
        if (fn_01e2bfd2(stk) == 0u)
            return 0u;
        node = fn_01e2bfee(stk);
        if (*(const uint16_t *)(const void *)((const uint8_t *)(uintptr_t)node + 4) >
            key)
            continue;
        if (*(const uint16_t *)(const void *)((const uint8_t *)(uintptr_t)node + 6) <
            key)
            continue;
        return node;
    }
}

/* Stock fn_01e2c00e: walk *g_ram_1fc0 half-open list for h[+4]==key. */
uint32_t fn_01e2c00e(uint32_t key)
{
    uint32_t stk[3];
    uint32_t node;

    stk[0] = 0u;
    stk[1] = (uint32_t)(uintptr_t)g_ram_1fc0;
    stk[2] = *(const uint32_t *)(const void *)g_ram_1fc0;
    for (;;) {
        if (fn_01e2bfd2(stk) == 0u)
            return 0u;
        node = fn_01e2bfee(stk);
        if (*(const uint16_t *)(const void *)((const uint8_t *)(uintptr_t)node + 4) !=
            key)
            continue;
        return node;
    }
}

/* Stock fn_01e3100a: high nibble of b[+80] if low nibble nonzero. */
uint32_t fn_01e3100a(uint32_t key)
{
    uint32_t node = fn_01e2c00e(key);
    uint8_t b;

    if (node == 0u)
        return 0u;
    b = *(const uint8_t *)(const void *)((const uint8_t *)(uintptr_t)node + 80);
    if ((b & 15u) == 0u)
        return 0u;
    return (uint32_t)(b >> 4);
}

/* Stock fn_01e31b56: node+120 or 0. */
uint32_t fn_01e31b56(uint32_t key)
{
    uint32_t node = fn_01e2c00e(key);

    return (node == 0u) ? 0u : (node + 120u);
}
uint32_t tk5_algo_call_2c00e(uint32_t key) __attribute__((alias("fn_01e31b56")));

/* Stock fn_01e30fe8: b[+81] when (b[+80]&15)!=0. */
uint32_t fn_01e30fe8(uint32_t key)
{
    uint32_t node = fn_01e2c00e(key);
    const uint8_t *p;

    if (node == 0u)
        return 0u;
    p = (const uint8_t *)(uintptr_t)(node + 60u);
    if ((p[20] & 15u) == 0u)
        return 0u;
    return p[21];
}

/* Stock fn_01e31024: word[+92] when b[+80]>=16 and low nibble nonzero. */
uint32_t fn_01e31024(uint32_t key)
{
    uint32_t node = fn_01e2c00e(key);
    const uint8_t *p;
    uint8_t b;

    if (node == 0u)
        return 0u;
    p = (const uint8_t *)(uintptr_t)(node + 60u);
    b = p[20];
    if (b < 16u)
        return 0u;
    if ((b & 15u) == 0u)
        return 0u;
    return *(const uint32_t *)(const void *)(p + 32);
}

/* Stock fn_01e2ec3a: class from b[+33] when [+24]!=0. */
uint32_t fn_01e2ec3a(uint32_t key)
{
    uint32_t node = fn_01e2c00e(key);
    uint8_t b;
    uint32_t cls;

    if (node == 0u)
        return 0u;
    if (*(const uint32_t *)(const void *)((const uint8_t *)(uintptr_t)node + 24) == 0u)
        return 0u;
    b = *(const uint8_t *)(const void *)((const uint8_t *)(uintptr_t)node + 33);
    cls = (b > 191u) ? 1u : 2u;
    if ((b & 192u) == 64u)
        return 3u;
    return cls;
}

/* Stock fn_01e2c73e: first (half>>6) @*g_ram_2350+96 → 2c00e; 0 if live else 1. */
uint32_t fn_01e2c73e(void)
{
    uint8_t *base = *(uint8_t *volatile *)(void *)g_ram_2350;
    uint32_t i;
    uint32_t key = 0u;

    if (base == 0)
        return 1u;
    base += 96;
    for (i = 0u; i < 8u; i++) {
        uint16_t h =
            *(const volatile uint16_t *)(const void *)(base + (i * 4u));

        key = (uint32_t)(h >> 6);
        if (key != 0u)
            break;
    }
    if (i == 8u)
        return 1u;
    return (fn_01e2c00e(key & 0xffffu) == 0u) ? 1u : 0u;
}

/* Stock fn_01e31bfa: uextra(b[+579],p:2,l:3) via 31b56; clamp <3 else 0. */
uint32_t fn_01e31bfa(uint32_t key)
{
    uint32_t p;
    uint8_t b;
    uint32_t bits;

    if (key == 0u)
        return 0u;
    p = fn_01e31b56(key);
    if (p == 0u)
        return 0u;
    b = *(const uint8_t *)(const void *)((const uint8_t *)(uintptr_t)p + 579);
    bits = ((uint32_t)b >> 2) & 7u;
    return (bits < 3u) ? bits : 0u;
}

/* Stock fn_01e014cc: b[g_ram_38b0 + fn_01e01020(key) + 3]; 0 if miss. */
uint32_t fn_01e014cc(uint32_t key)
{
    int32_t off = fn_01e01020(key);

    if (off == -1)
        return 0u;
    return (uint32_t)g_ram_38b0[(uint32_t)off + 3u];
}

/* Stock fn_01e2c6f6: first (half>>6) @*g_ram_2350+96 → 2c00e; 1 if empty/clear. */
uint32_t fn_01e2c6f6(void)
{
    uint8_t *base = *(uint8_t *volatile *)(void *)g_ram_2350;
    uint32_t i;
    uint32_t key = 0u;
    uint32_t node;
    uint8_t flag;

    if (base == 0)
        return 1u;
    base += 96;
    for (i = 0u; i < 8u; i++) {
        uint16_t h =
            *(const volatile uint16_t *)(const void *)(base + (i * 4u));

        key = (uint32_t)(h >> 6);
        if (key != 0u)
            break;
    }
    if (i == 8u)
        return 1u;
    node = fn_01e2c00e(key & 0xffffu);
    if (node == 0u)
        return 1u;
    flag = *(const uint8_t *)(const void *)((const uint8_t *)(uintptr_t)node +
                                           1238);
    return (flag == 0u) ? 1u : 0u;
}

/* Stock month lengths: leap @ro_01e3910b / common @ro_01e39118. */
static const uint8_t k_month_leap[13] = {
    0, 31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
};
static const uint8_t k_month_common[13] = {
    0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
};

static uint32_t tk5_year_is_leap(uint32_t year)
{
    uint32_t by4 = ((year & 3u) == 0u) ? 1u : 0u;
    uint32_t not100 = ((year % 100u) != 0u) ? 1u : 0u;
    uint32_t by400 = ((year % 400u) == 0u) ? 1u : 0u;

    return by400 | (by4 & not100);
}

/* Stock fn_01e03924: ordinal days → year/month/day @out (half,y/m/d). */
uint32_t fn_01e03924(uint32_t days, uint16_t *out)
{
    uint32_t year_idx = 0u;
    uint32_t year;
    uint32_t leap;
    uint32_t ylen;
    uint32_t rem;
    uint32_t month;
    uint32_t mdays;
    uint32_t rem_save;
    const uint8_t *table;

    for (;;) {
        year = (year_idx & 0xffu) + 2000u;
        leap = tk5_year_is_leap(year);
        ylen = (leap != 0u) ? 366u : 365u;
        rem = days & 0xffffu;
        if (rem < ylen)
            break;
        days -= ylen;
        year_idx += 1u;
    }

    out[0] = (uint16_t)year;
    table = (leap != 0u) ? k_month_leap : k_month_common;

    month = 0u;
    do {
        month += 1u;
        mdays = (uint32_t)table[month & 0xffu];
        rem_save = days;
        rem = rem_save & 0xffffu;
        days = rem_save - mdays;
    } while (rem >= mdays);

    ((uint8_t *)out)[2] = (uint8_t)month;
    days = rem_save + 1u;
    ((uint8_t *)out)[3] = (uint8_t)days;
    return days;
}

/* Stock fn_01e03a9e: year/month/day @ymd → ordinal days since 2000-01-01. */
uint32_t fn_01e03a9e(const uint16_t *ymd)
{
    uint32_t year = (uint32_t)ymd[0];
    uint32_t days = 0u;
    uint32_t y;
    uint32_t month;
    uint32_t leap;
    uint32_t ylen;
    const uint8_t *table;
    uint32_t m;

    if (year >= 2001u) {
        for (y = 2000u; y != year; y++) {
            leap = tk5_year_is_leap(y);
            /* Stock: start 366; if !(y&3) keep else -1; if %100==0 force 365;
             * if %400!=0 use that else keep 366. Equivalent to Gregorian. */
            ylen = (leap != 0u) ? 366u : 365u;
            days += ylen;
        }
    }

    month = (uint32_t)((const uint8_t *)ymd)[2];
    if (month >= 2u) {
        leap = tk5_year_is_leap(year);
        table = (leap != 0u) ? k_month_leap : k_month_common;
        for (m = 2u; m <= month; m++)
            days += (uint32_t)table[(m - 1u) & 0xffu];
    }

    days += (uint32_t)((const uint8_t *)ymd)[3];
    days -= 1u;
    return days & 0xffffu;
}

/* Stock fn_01e079d8: if delta!=0, ymd ← days_to_ymd(ymd_to_days(ymd)+delta). */
void fn_01e079d8(uint16_t *ymd, uint32_t delta)
{
    uint32_t days;

    if (delta == 0u)
        return;
    days = (fn_01e03a9e(ymd) + delta) & 0xffffu;
    (void)fn_01e03924(days, ymd);
}

/* Stock fn_01e41a22: find via tip 3fd54; clear callback words @+328/+332. */
void fn_01e41a22(void)
{
    uint16_t key = *(const volatile uint16_t *)(const void *)g_ram_1608;
    uint32_t node = fn_01e3fd54((uint32_t)key);
    uint8_t *b;

    if (node == 0u)
        return;
    b = (uint8_t *)(uintptr_t)node;
    *(uint32_t *)(void *)(b + 328) = 0u;
    *(uint32_t *)(void *)(b + 332) = 0u;
}

/* Stock fn_01e07a3c: if mask>=2, weekday via 079f0; walk bits → 079d8. */
void fn_01e07a3c(uint16_t *ymd, uint32_t mask)
{
    uint32_t weekday;
    uint32_t packed;
    uint32_t r3;
    uint32_t r5 = 0u;
    uint32_t r6;
    uint32_t r7;

    if (mask < 2u)
        return;
    weekday = fn_01e079f0((uint32_t)ymd[0],
                          (uint32_t)((const uint8_t *)ymd)[2],
                          (uint32_t)((const uint8_t *)ymd)[3]);
    r3 = 1u - weekday;
    packed = ((mask << 7) & 32512u) | mask;
    r6 = 1u;
    for (;;) {
        r7 = r6;
        r5 = r3;
        if (r7 > 14u)
            break;
        r3 = r5 + 1u;
        r6 = r7 + 1u;
        if (r7 < weekday)
            continue;
        if (((1u << r7) & packed) == 0u)
            continue;
        break;
    }
    fn_01e079d8(ymd, r5 & 0xffffu);
}

/* Held asm callback installed by tip fn_01e41a3e. */
extern void fn_01e44246(void);

/* Stock fn_01e41a3e: find via tip 3fd54; install &44246 + ctx @+328/+332. */
void fn_01e41a3e(uint32_t ctx)
{
    uint16_t key = *(const volatile uint16_t *)(const void *)g_ram_1608;
    uint32_t node = fn_01e3fd54((uint32_t)key);
    uint8_t *b;

    if (node == 0u)
        return;
    b = (uint8_t *)(uintptr_t)node;
    *(uint32_t *)(void *)(b + 328) = (uint32_t)(uintptr_t)&fn_01e44246;
    *(uint32_t *)(void *)(b + 332) = ctx;
}

/* Stock fn_01e44290: clear g_ram_3ab0[+140] then tip-call 41a22. */
void fn_01e44290(void)
{
    *(uint32_t *)(void *)(g_ram_3ab0 + 140) = 0u;
    fn_01e41a22();
}

/* Stock fn_01e442a0: store a/b @g_ram_3ab0+152/+144 then tip-call 41a3e(a). */
void fn_01e442a0(uint32_t a, uint32_t b)
{
    *(uint32_t *)(void *)(g_ram_3ab0 + 152) = a;
    *(uint32_t *)(void *)(g_ram_3ab0 + 144) = b;
    fn_01e41a3e(a);
}

/* Pure goto trampolines → tip/asm targets (stock 1-insn). */
uint32_t fn_01e09d0a(void) __attribute__((alias("fn_01e09cf6")));

uint32_t fn_01e0c4ea(void) __attribute__((alias("fn_01e07678")));

/* Stock fn_01e2d420: r1=g_ram_1fc0; goto tip 2d414. */
void fn_01e2d420(uint32_t *obj)
{
    fn_01e2d414(obj, (uint32_t *)(void *)g_ram_1fc0);
}

/* Stock fn_01e2c2fe: unlink node from g_ram_10c8 list via tip 2c2ec. */
void fn_01e2c2fe(void *node)
{
    fn_01e2c2ec((void *)g_ram_10c8, node);
}

/* Stock fn_01e2f0e4: unlink node from g_ram_1fc4 list via tip 2c2ec. */
void fn_01e2f0e4(void *node)
{
    fn_01e2c2ec((void *)g_ram_1fc4, node);
}

/* Stock fn_01e3d304: if *(*g_ram_5204+20)[+620] then tip 3d2c0(obj, 10). */
void fn_01e3d304(void)
{
    uint8_t *root = *(uint8_t **)(void *)g_ram_5204;
    uint8_t *obj = *(uint8_t **)(void *)(root + 20);

    if (obj[620] != 0u)
        (void)fn_01e3d2c0(obj, 10);
}

/* Stock fn_01e3aa5a: store byte @g_ram_1148[+3] then tip-call 3d304. */
void fn_01e3aa5a(uint32_t v)
{
    g_ram_1148[3] = (uint8_t)v;
    fn_01e3d304();
}

/* Stock fn_01e091c4: PPG measure packs into g_ram_0b10 via tip 0684c. */
void fn_01e091c4(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    g_ram_0b10[102] = 7u;
    fn_01e0684c(a, g_ram_0b10 + 103);
    fn_01e0684c(b, g_ram_0b10 + 106);
    fn_01e0684c(c, g_ram_0b10 + 109);
    g_ram_0b10[40] = 1u;
    fn_01e0684c(d, g_ram_0b10 + 41);
}

/* Stock fn_01e0ed06: clear bit4 @g_ram_29d8[+56] then insert r0[0] at p:4. */
void fn_01e0ed06(uint32_t bit)
{
    uint32_t *slot = (uint32_t *)(void *)(g_ram_29d8 + 56);
    uint32_t v = *slot;

    v &= 4294967279u;
    v |= (bit & 1u) << 4;
    *slot = v;
}

/* Stock fn_01e0a578: halfword &= ~mask @g_ram_38b0[+70]; flag[+304]=empty. */
uint32_t fn_01e0a578(uint32_t mask)
{
    uint16_t *half = (uint16_t *)(void *)(g_ram_38b0 + 70);
    uint32_t v = (uint32_t)*half;
    uint32_t empty;

    v &= ~mask;
    *half = (uint16_t)v;
    empty = ((v & 65535u) == 0u) ? 1u : 0u;
    g_ram_38b0[304] = (uint8_t)empty;
    return empty;
}
uint32_t tk5_pwr_delay4096_decl(uint32_t mask)
    __attribute__((alias("fn_01e0a578")));

/* Stock fn_01e00438: mean of up to 16 nonzero halfwords @obj[+2]. */
uint32_t fn_01e00438(void *obj)
{
    const uint16_t *samples = (const uint16_t *)(void *)((uint8_t *)obj + 2);
    uint32_t sum = 0u;
    uint32_t n = 0u;
    uint32_t i;

    for (i = 0u; i < 16u; i++) {
        uint16_t v = samples[i];

        if (v != 0u) {
            sum += v;
            n += 1u;
        }
    }
    if (sum == 0u)
        return 1u;
    return (sum / n) & 0xffffu;
}
uint32_t tk5_adc_mean16(void *obj) __attribute__((alias("fn_01e00438")));

/* Stock fn_01e182ec: zero buf words then clear/+−1.0f float pair. */
void fn_01e182ec(void *obj)
{
    uint32_t *o;
    uint32_t n;
    uint32_t i;
    uint32_t *arr;

    if (obj == 0)
        return;
    o = (uint32_t *)obj;
    n = o[9];
    arr = (uint32_t *)(uintptr_t)o[1];
    i = 0u;
    while (n != 0u) {
        arr[i] = 0u;
        n -= 1u;
        i += 1u;
    }
    o[10] = 0u;
    o[0] = 0u;
    o[8] = 0u;
    o[2] = 0xBF800000u;
    o[3] = 0xBF800000u;
}
void tk5_algo_buf_reset(void *obj) __attribute__((alias("fn_01e182ec")));

/* Stock fn_01e18318: tip-call 182dc then 182ec on g_ram_3ab0[+184] kids. */
void fn_01e18318(void)
{
    uint8_t *ctl = *(uint8_t **)(void *)(g_ram_3ab0 + 184);

    fn_01e182dc(*(void **)(void *)(ctl + 252));
    fn_01e182ec(*(void **)(void *)(ctl + 256));
}

/* Stock fn_01e03c42: non-Feb month length via (base+idx)&1 ^ 31. */
uint32_t fn_01e03c42(uint32_t year, uint32_t month)
{
    uint32_t base = (month > 6u) ? 1u : 0u;

    (void)year;
    return ((base + month) & 1u) ^ 31u;
}

/* Stock fn_01e03c38: Feb → 28+leap; else tip-call 03c42. */
uint32_t fn_01e03c38(uint32_t year, uint32_t month)
{
    if (month == 1u)
        return (28u + (year & 0xffu)) & 0xffu;
    return fn_01e03c42(year, month);
}
uint32_t tk5_month_days(uint32_t year, uint32_t month)
    __attribute__((alias("fn_01e03c38")));

/* Stock fn_01e2cad0: node->next=0; *slot=node. */
void fn_01e2cad0(void **slot, void *node)
{
    *(void **)node = 0;
    *slot = node;
}

/* Stock fn_01e2cac4: walk *slot list; append via 2cad0 if missing. */
void fn_01e2cac4(void **slot, void *node)
{
    void *cur = *slot;

    if (cur == 0) {
        fn_01e2cad0(slot, node);
        return;
    }
    for (;;) {
        if (cur == node)
            return;
        {
            void *next = *(void **)cur;

            if (next == 0) {
                fn_01e2cad0((void **)cur, node);
                return;
            }
            cur = next;
        }
    }
}

/* Stock fn_01e2b926: 64-bit __muldi3 dual-out (r0=lo, r1=hi). */
uint64_t fn_01e2b926(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    uint32_t hi = b * c;

    hi += d * a;
    {
        uint32_t a_hi = a >> 16;
        uint32_t c_hi = c >> 16;

        hi += c_hi * a_hi;
        {
            uint32_t a_lo = a & 0xffffu;
            uint32_t c_lo = c & 0xffffu;
            uint32_t lo_prod = c_lo * a_lo;
            uint32_t mid = lo_prod >> 16;

            mid += c_lo * a_hi;
            hi += mid >> 16;
            {
                uint32_t mid2 = (mid & 0xffffu) + c_hi * a_lo;

                hi += mid2 >> 16;
                mid += c_hi * a_lo;
                return ((uint64_t)hi << 32) |
                       (uint64_t)((lo_prod & 0xffffu) | ((mid & 0xffffu) << 16));
            }
        }
    }
}
uint64_t tk5_fatfs_cross_mul_pack(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
    __attribute__((alias("fn_01e2b926")));

/* Stock fn_01e2cad8: tip-call 2cac4(g_ram_1fc4, node). */
void fn_01e2cad8(void *node)
{
    fn_01e2cac4((void **)(void *)g_ram_1fc4, node);
}

/* Stock fn_01e2cd08: [g_ram_21ec+4]=&fn_01e0109c; tip-call 2cac4. */
void fn_01e2cd08(void)
{
    *(uint32_t *)(void *)(g_ram_21ec + 4) =
        (uint32_t)(uintptr_t)fn_01e0109c;
    fn_01e2cac4((void **)(void *)g_ram_1fc4, (void *)g_ram_21ec);
}

/* Stock fn_01e21bce / fn_01e33bae: return 0 (tip-only inbound). */
uint32_t fn_01e21bce(void)
{
    return 0u;
}
uint32_t fn_01e33bae(void)
{
    return 0u;
}

/* Stock fn_01e2fb36: tip-call 2cac4(*g_ram_1104+396, node). */
void fn_01e2fb36(void *node)
{
    uint8_t *obj = *(uint8_t *volatile *)(void *)g_ram_1104;

    fn_01e2cac4((void **)(void *)(obj + 396), node);
}

/* Stock fn_01e2fb48: [obj+392]=&fn_01e00be6; tip-call 2fb36(obj+388). */
void fn_01e00be6(void);
void fn_01e2fb48(void)
{
    uint8_t *obj = *(uint8_t *volatile *)(void *)g_ram_1104;

    *(uint32_t *)(void *)(obj + 392) =
        (uint32_t)(uintptr_t)fn_01e00be6;
    fn_01e2fb36((void *)(obj + 388));
}

/* Stock fn_01e2bd84: integer→IEEE-ish float60 prep (soft draft). */
uint32_t fn_01e2bd84(uint32_t d)
{
    uint32_t r1, r2, r3, r4;

    if (d == 0u)
        return 0u;
    r1 = (uint32_t)__builtin_clz(d);
    r1 ^= 31u;
    if (r1 > 23u) {
        r2 = 55u - r1;
        r3 = d << r2;
        r2 = 1u;
        if (!(r3 > 0x80000000u))
            r2 = 0u;
        r4 = r1 - 23u;
        d >>= r4;
        r4 = (r2 + d) & 1u;
        if (r3 != 0x80000000u)
            r4 = 0u;
        d ^= 0x800000u;
        d = d + r2 + r4;
    } else {
        r2 = 23u - r1;
        d <<= r2;
        d ^= 0x800000u;
    }
    r1 <<= 23;
    return d + r1 + 0x3F800000u;
}
uint32_t tk5_algo_f60_prep(uint32_t d) __attribute__((alias("fn_01e2bd84")));

/* Stock fn_01e0cbd2: tip-call 32676 then tip-call 2bd84 (r0 from 32676). */
uint32_t fn_01e32676(void);
uint32_t fn_01e0cbd2(void)
{
    return fn_01e2bd84(fn_01e32676());
}

/* Stock fn_01e2b602: signed i32 → IEEE float (abs via ASR, keep sign bit). */
uint32_t fn_01e2b602(uint32_t d)
{
    uint32_t sign;
    uint32_t abs_v;
    uint32_t exp;
    uint32_t mant;
    uint32_t sh;
    uint32_t sticky;
    uint32_t roundb;
    uint32_t rem;

    if (d == 0u)
        return 0u;
    sign = (uint32_t)((int32_t)d >> 31); /* ASR → 0 or ~0 */
    abs_v = (d + sign) ^ sign;
    exp = (uint32_t)__builtin_clz(abs_v) ^ 31u;
    sign = d & 0x80000000u;
    if (exp > 23u) {
        sh = 55u - exp;
        rem = abs_v << sh;
        sticky = 1u;
        if (!(rem > 0x80000000u))
            sticky = 0u;
        sh = exp - 23u;
        mant = abs_v >> sh;
        roundb = (sticky + mant) & 1u;
        if (rem != 0x80000000u)
            roundb = 0u;
        mant ^= 0x800000u;
        mant = mant + sticky + roundb;
    } else {
        sh = 23u - exp;
        mant = abs_v << sh;
        mant ^= 0x800000u;
    }
    exp <<= 23;
    return sign | (exp + mant + 0x3F800000u);
}

/* Stock fn_01e2aff2: IEEE float cmp; NaN → +1 (softfloat). */
int32_t fn_01e2aff2(uint32_t a, uint32_t b)
{
    uint32_t abs_a = a & 0x7FFFFFFFu;
    int32_t r0 = 1;

    if (abs_a > 0x7F800000u)
        return r0;
    {
        uint32_t abs_b = b & 0x7FFFFFFFu;

        if (abs_b > 0x7F800000u)
            return r0;
        if ((abs_a | abs_b) == 0u)
            return 0;
    }
    if ((int32_t)(a & b) < 0) {
        r0 = -1;
        if ((int32_t)a > (int32_t)b)
            return r0;
    } else {
        r0 = -1;
        if (!((int32_t)a >= (int32_t)b))
            return r0;
    }
    r0 = 1;
    if (a != b)
        return r0;
    return 0;
}
int32_t fn_01e2b08c(uint32_t a, uint32_t b) __attribute__((alias("fn_01e2aff2")));
int32_t fn_01e2b08e(uint32_t a, uint32_t b) __attribute__((alias("fn_01e2aff2")));
int32_t fn_01e2b090(uint32_t a, uint32_t b) __attribute__((alias("fn_01e2aff2")));

/* Stock fn_01e2b032 / tk5_fatfs_ieee_cmp: IEEE float cmp; NaN → −1. */
int32_t fn_01e2b032(uint32_t a, uint32_t b)
{
    uint32_t abs_a = a & 0x7FFFFFFFu;
    int32_t r0 = -1;

    if (abs_a > 0x7F800000u)
        return r0;
    {
        uint32_t abs_b = b & 0x7FFFFFFFu;

        if (abs_b > 0x7F800000u)
            return r0;
        if ((abs_a | abs_b) == 0u)
            return 0;
    }
    if ((int32_t)(a & b) < 0) {
        if ((int32_t)a > (int32_t)b)
            return r0;
    } else {
        if (!((int32_t)a >= (int32_t)b))
            return r0;
    }
    r0 = 1;
    if (a != b)
        return r0;
    return 0;
}
int32_t tk5_fatfs_ieee_cmp(uint32_t a, uint32_t b)
    __attribute__((alias("fn_01e2b032")));
int32_t fn_01e2b092(uint32_t a, uint32_t b) __attribute__((alias("fn_01e2b032")));

/* Stock fn_01e03c56 / tk5_settime_day_jump: civil datetime → epoch secs. */
uint32_t fn_01e03c56(const uint8_t *dt)
{
    uint32_t year = (uint32_t)dt[0] | ((uint32_t)dt[1] << 8);
    uint32_t mins = (uint32_t)dt[5] + (uint32_t)dt[4] * 60u;
    uint32_t leap_div4 = ((year & 3u) == 0u) ? 1u : 0u;
    uint32_t leap_ncent = ((year % 100u) != 0u) ? 1u : 0u;
    uint32_t leap_400 = ((year % 400u) == 0u) ? 1u : 0u;
    uint32_t leap = (leap_div4 & leap_ncent) | leap_400;
    uint32_t month = dt[2];
    uint32_t day = dt[3];
    uint32_t sec = dt[6];
    int32_t mon_idx = (int32_t)month - 2;
    uint32_t days = (day - 1u) & 0xffu;
    uint32_t secs;
    uint32_t y;

    while (mon_idx > -1) {
        days += fn_01e03c38(leap, (uint32_t)mon_idx & 0xffu);
        mon_idx -= 1;
    }
    secs = mins * 60u;
    y = year - 1u;
    while (y >= 2000u) {
        uint32_t add;

        if ((y % 400u) == 0u)
            add = 366u;
        else if ((y % 100u) == 0u)
            add = 365u;
        else if ((y & 3u) != 0u)
            add = 365u;
        else
            add = 366u;
        days += add;
        y -= 1u;
    }
    return secs + sec + days * 86400u;
}
uint32_t tk5_settime_day_jump(const uint8_t *dt)
    __attribute__((alias("fn_01e03c56")));

/* Stock fn_01e2bd22: IEEE float → unsigned int trunc (neg/underflow → 0). */
uint32_t fn_01e2bd22(uint32_t f)
{
    uint32_t exp;
    uint32_t mant;
    int32_t sh;

    if ((int32_t)f < 0)
        return 0u;
    exp = (f >> 23) & 0xffu;
    if (exp < 127u)
        return 0u;
    sh = (int32_t)exp - 127;
    if (sh > 31)
        return 0xffffffffu;
    mant = (f & 0x7fffffu) | 0x800000u;
    if (sh <= 22)
        return mant >> (150 - (int32_t)exp);
    return mant << ((int32_t)exp - 150);
}

/* Stock fn_01e2b57c: IEEE float → signed int trunc. */
int32_t fn_01e2b57c(uint32_t f)
{
    uint32_t exp = (f >> 23) & 0xffu;
    int32_t sign;
    uint32_t mant;
    int32_t sh;

    if (exp < 127u)
        return 0;
    sh = (int32_t)exp - 127;
    sign = ((int32_t)f >> 31) | 1; /* ASR → 0/−1, then |1 → +1/−1 */
    if (sh >= 32) {
        if (sign == 1)
            return 0x7fffffff;
        return (int32_t)0x80000000;
    }
    mant = (f & 0x7fffffu) | 0x800000u;
    if (sh <= 22)
        mant >>= (150 - (int32_t)exp);
    else
        mant <<= ((int32_t)exp - 150);
    return (int32_t)(mant * (uint32_t)sign);
}

/* Dual-out of tipped fn_01e2b926 (r0 packed lo + r1 hi) — tip C cannot read r1. */
static void tk5_cross_mul_dual(uint32_t a, uint32_t b, uint32_t c, uint32_t d,
                               uint32_t *out_lo, uint32_t *out_hi)
{
    uint32_t hi = b * c;

    hi += d * a;
    {
        uint32_t a_hi = a >> 16;
        uint32_t c_hi = c >> 16;

        hi += c_hi * a_hi;
        {
            uint32_t a_lo = a & 0xffffu;
            uint32_t c_lo = c & 0xffffu;
            uint32_t lo_prod = c_lo * a_lo;
            uint32_t mid = lo_prod >> 16;

            mid += c_lo * a_hi;
            hi += mid >> 16;
            {
                uint32_t mid2 = (mid & 0xffffu) + c_hi * a_lo;

                hi += mid2 >> 16;
                mid += c_hi * a_lo;
                *out_lo = (lo_prod & 0xffffu) | ((mid & 0xffffu) << 16);
                *out_hi = hi;
            }
        }
    }
}

/* Stock fn_01e2a99e: 64×64 mul at *g_ram_0c90+164 by magics, then +1; return hi&0x7fffffff. */
uint32_t fn_01e2a99e(void)
{
    uint8_t *obj = *(uint8_t *volatile *)(void *)g_ram_0c90;
    volatile uint32_t *slot = (volatile uint32_t *)(void *)(obj + 164);
    uint32_t lo;
    uint32_t hi;
    uint32_t lo_new;
    uint32_t hi_new;

    tk5_cross_mul_dual(slot[0], slot[1], 1284865837u, 1481765933u, &lo, &hi);
    lo_new = lo + 1u;
    hi_new = hi + (lo_new < lo ? 1u : 0u);
    slot[1] = hi_new;
    slot[0] = lo_new;
    return hi_new & 0x7fffffffu;
}

/* Stock fn_01e1f2ba: clamp IEEE bits at *slot into [0x3F333333, 0x4119994D]. */
void fn_01e1f2ba(uint32_t *slot)
{
    uint32_t v = slot[0];
    const uint32_t hi = 1092406477u; /* 0x4119994D */
    const uint32_t lo = 1060320051u; /* 0x3F333333 */

    if (fn_01e2b092(v, hi) > 0)
        slot[0] = hi;
    else if (fn_01e2b08e(v, lo) < 0)
        slot[0] = lo;
}

/* Stock fn_01e2ad04: clz(lo)|32 (ISA clz(0)=32). */
uint32_t fn_01e2ad04(uint32_t lo)
{
    uint32_t n = lo ? (uint32_t)__builtin_clz(lo) : 32u;

    return n | 32u;
}

/* Stock fn_01e2acfc: 64-bit clz; same-TU with 2ad04 dissolves short goto. */
uint32_t fn_01e2acfc(uint32_t lo, uint32_t hi)
{
    if (hi != 0u)
        return (uint32_t)__builtin_clz(hi);
    return fn_01e2ad04(lo);
}
uint32_t tk5_fatfs_clz32(uint32_t lo, uint32_t hi)
    __attribute__((alias("fn_01e2acfc")));

/* Stock fn_01e27166: IEEE→i32 with round-near; |exp|>30 falls through to 2b57c. */
int32_t fn_01e27166(uint32_t f)
{
    uint32_t exp = (f >> 23) & 0xffu;
    int32_t sh = (int32_t)exp - 127;
    int32_t sign;
    uint32_t mant;

    if (sh > 30)
        return fn_01e2b57c(f);
    sign = ((int32_t)f >> 31) | 1;
    if (sh <= -1) {
        if (sh != -1)
            return 0;
        return sign;
    }
    mant = (f & 0x7fffffu) | 0x800000u;
    if (sh < 23) {
        mant += 4194304u >> (uint32_t)sh;
        mant >>= (150 - (int32_t)exp);
    } else {
        mant <<= ((int32_t)exp - 150);
    }
    return (int32_t)(mant * (uint32_t)sign);
}

/* Stock fn_01e05ae4: load float @ g_ram_253c+644 then tip-call 27166 (dissolves goto). */
int32_t fn_01e05ae4(void)
{
    uint32_t f = *(const volatile uint32_t *)(const void *)(g_ram_253c + 644);

    return fn_01e27166(f);
}

/* IEEE double NaN: abs(hi)>0x7FF00000 or (abs(hi)==0x7FF00000 && lo). */
static int tk5_ieee64_isnan(uint32_t lo, uint32_t hi)
{
    uint32_t abs_hi = hi & 0x7fffffffu;

    if (abs_hi > 0x7ff00000u)
        return 1;
    return (abs_hi == 0x7ff00000u && lo != 0u) ? 1 : 0;
}

/* Shared IEEE64 ordered cmp; nan_pos is +1 (2ae9c) or −1 (2af24). */
static int32_t tk5_ieee64_cmp(uint32_t a_lo, uint32_t a_hi,
                              uint32_t b_lo, uint32_t b_hi, int32_t nan_pos)
{
    uint32_t abs_a;
    uint32_t abs_b;
    int32_t lo_less;
    int32_t hi_less;
    int32_t less;

    if (tk5_ieee64_isnan(a_lo, a_hi) || tk5_ieee64_isnan(b_lo, b_hi))
        return nan_pos;

    abs_a = a_hi & 0x7fffffffu;
    abs_b = b_hi & 0x7fffffffu;
    if ((a_lo | b_lo | abs_a | abs_b) == 0u)
        return 0;

    if ((int32_t)(a_hi & b_hi) < 0) {
        lo_less = (a_lo > b_lo) ? 1 : 0;
        hi_less = ((int32_t)a_hi > (int32_t)b_hi) ? 1 : 0;
    } else {
        lo_less = (a_lo < b_lo) ? 1 : 0;
        hi_less = ((int32_t)a_hi < (int32_t)b_hi) ? 1 : 0;
    }
    less = (a_hi == b_hi) ? lo_less : hi_less;
    if (less)
        return -1;
    if ((a_lo ^ b_lo) | (a_hi ^ b_hi))
        return 1;
    return 0;
}

/* Stock fn_01e2ae9c: IEEE64 cmp; NaN → +1. */
int32_t fn_01e2ae9c(uint32_t a_lo, uint32_t a_hi, uint32_t b_lo, uint32_t b_hi)
{
    return tk5_ieee64_cmp(a_lo, a_hi, b_lo, b_hi, 1);
}
int32_t fn_01e2afea(uint32_t a_lo, uint32_t a_hi, uint32_t b_lo, uint32_t b_hi)
    __attribute__((alias("fn_01e2ae9c")));
int32_t fn_01e2afec(uint32_t a_lo, uint32_t a_hi, uint32_t b_lo, uint32_t b_hi)
    __attribute__((alias("fn_01e2ae9c")));
int32_t fn_01e2afee(uint32_t a_lo, uint32_t a_hi, uint32_t b_lo, uint32_t b_hi)
    __attribute__((alias("fn_01e2ae9c")));

/* Stock fn_01e2af24: IEEE64 cmp; NaN → −1. */
int32_t fn_01e2af24(uint32_t a_lo, uint32_t a_hi, uint32_t b_lo, uint32_t b_hi)
{
    return tk5_ieee64_cmp(a_lo, a_hi, b_lo, b_hi, -1);
}
int32_t fn_01e2aff0(uint32_t a_lo, uint32_t a_hi, uint32_t b_lo, uint32_t b_hi)
    __attribute__((alias("fn_01e2af24")));

/* Asm rtc→epoch helper kept until rom_memcpy path is tip-safe. */
uint32_t fn_01e03cf6(void);

/* Stock fn_01e03d44 / tk5_fmt_log_a: unix ts → 8B calendar window at out. */
uint32_t fn_01e03d44(uint8_t *out, uint32_t ts)
{
    uint32_t days = ts / 86400u;
    uint32_t rem = ts % 86400u;
    uint32_t hour = rem / 3600u;
    uint32_t sec = rem % 60u;
    uint32_t min = (rem % 3600u) / 60u;
    uint32_t year = 2000u;
    uint32_t leap;
    uint32_t mon = 13u;
    uint32_t mdays;
    uint32_t mon_idx;
    uint32_t day;
    uint32_t mon_store;
    uint32_t y_adj;
    uint32_t mon_adj;
    uint32_t wday;

    for (;;) {
        uint32_t y = year;
        uint32_t diy;

        if ((y % 400u) == 0u)
            diy = 366u;
        else if ((y % 100u) == 0u)
            diy = 365u;
        else if ((y & 3u) != 0u)
            diy = 365u;
        else
            diy = 366u;
        if ((days & 0xffffu) < diy)
            break;
        days = (days & 0xffffu) - diy;
        year++;
    }

    {
        uint32_t r0 = ((year % 400u) == 0u) ? 1u : 0u;
        uint32_t r1 = ((year % 100u) != 0u) ? 1u : 0u;
        uint32_t r2 = ((year & 3u) == 0u) ? 1u : 0u;

        leap = r0 | (r1 & r2);
    }

    for (;;) {
        mon_idx = (mon - 13u) & 0xffu;
        mdays = fn_01e03c38(leap, mon_idx);
        if ((days & 0xffffu) < mdays)
            break;
        days = (days & 0xffffu) - mdays;
        mon++;
    }

    mon_store = mon - 12u;
    day = days + 1u;
    mon_adj = mon_store;
    y_adj = year;
    if (mon_idx <= 1u) {
        y_adj = year - 1u;
        mon_adj = mon;
    }

    out[0] = (uint8_t)(year & 0xffu);
    out[1] = (uint8_t)((year >> 8) & 0xffu);
    out[2] = (uint8_t)mon_store;
    out[3] = (uint8_t)day;
    out[4] = (uint8_t)hour;
    out[5] = (uint8_t)min;
    out[6] = (uint8_t)sec;

    wday = (uint32_t)(int32_t)(
        (int32_t)((day & 0xffu) + (mon_adj & 0xffu) * 2u + y_adj
                  + (y_adj >> 2) - (y_adj / 100u) + (y_adj / 400u)
                  + ((mon_adj & 0xffu) * 3u + 3u) / 5u)
        % 7);
    out[7] = (uint8_t)wday;
    return wday;
}
uint32_t tk5_fmt_log_a(uint8_t *out, uint32_t ts)
    __attribute__((alias("fn_01e03d44")));

/* Stock fn_01e03e54: store rtc epoch @g_ram_38b0+268 then tip 03d44 (dissolves goto). */
void fn_01e03e54(uint8_t *out)
{
    uint32_t ts = fn_01e03cf6();

    *(volatile uint32_t *)(void *)(g_ram_38b0 + 268) = ts;
    fn_01e03d44(out, ts);
}

/* Stock fn_01e2ba9a: epilogue — return packed result in r4. */
uint32_t fn_01e2ba9a(uint32_t v)
{
    return v;
}

/* Stock fn_01e2b95c: IEEE float32 multiply (softfloat); co-ships 2ba9a. */
uint32_t fn_01e2b95c(uint32_t a, uint32_t b)
{
    const uint32_t mant_mask = 0x7fffffu;
    uint32_t mant_b = b & mant_mask;
    uint32_t mant_a = a & mant_mask;
    uint32_t sign = (b ^ a) & 0x80000000u;
    uint32_t exp_a = (a >> 23) & 0xffu;
    uint32_t exp_b = (b >> 23) & 0xffu;
    int32_t exp;
    uint32_t denorm_adj = 0;
    uint32_t lo;
    uint32_t hi;
    uint32_t abs_a;
    uint32_t abs_b;

    if ((exp_a - 1u) > 253u || (exp_b - 1u) >= 254u)
        goto special;

normal:
    mant_a |= 0x800000u;
    {
        uint32_t mul_a = (mant_b << 8) | 0x80000000u;

        tk5_cross_mul_dual(mul_a, 0u, mant_a, 0u, &lo, &hi);
    }
    exp = (int32_t)(exp_a + exp_b + denorm_adj) - 127;
    if ((hi & 0x800000u) != 0u) {
        exp += 1;
        if (exp >= 255)
            return sign | 0x7f800000u;
    } else {
        uint32_t t = (lo >> 31) | (hi << 1);

        lo <<= 1;
        hi = t;
        if (exp >= 255)
            return sign | 0x7f800000u;
    }
    if (exp <= 0) {
        uint32_t sh = (uint32_t)(1 - exp);

        if (sh > 31u)
            return sign;
        {
            uint32_t sticky_src = lo << (32u - sh);
            uint32_t sticky = sticky_src != 0u ? 1u : 0u;
            uint32_t frac = (lo >> sh) | (hi << (32u - sh));

            hi >>= sh;
            lo = frac | sticky;
        }
    } else {
        hi = (hi & mant_mask) | ((uint32_t)exp << 23);
    }
    {
        uint32_t result = sign | hi;

        if (lo < 0x80000001u)
            return result;
        if (lo != 0x80000000u)
            return result + 1u;
        return result + (hi & 1u);
    }

special:
    abs_a = a & 0x7fffffffu;
    if (abs_a >= 0x7f800001u)
        return a | 0x400000u;
    abs_b = b & 0x7fffffffu;
    if (abs_b >= 0x7f800001u)
        return b | 0x400000u;
    if (abs_a == 0x7f800000u) {
        if (abs_b == 0u)
            return 0x7fc00000u;
        return (b & 0x80000000u) ^ a;
    }
    if (abs_b == 0x7f800000u) {
        if (abs_a == 0u)
            return 0x7fc00000u;
        return (a & 0x80000000u) ^ b;
    }
    if (abs_a == 0u || abs_b == 0u)
        return sign;
    /* denorm path: normalize then rejoin normal mul */
    if ((abs_a >> 23) == 0u) {
        uint32_t lz = (uint32_t)__builtin_clz(mant_a);
        uint32_t sh = lz - 8u;

        mant_a <<= sh;
        denorm_adj = 9u - lz;
    }
    if ((abs_b >> 23) == 0u) {
        uint32_t lz = (uint32_t)__builtin_clz(mant_b);
        uint32_t sh = lz - 8u;

        denorm_adj += 9u - lz;
        mant_b <<= sh;
    }
    exp_a = (a >> 23) & 0xffu;
    exp_b = (b >> 23) & 0xffu;
    goto normal;
}
uint32_t tk5_algo_f60_op_7226(uint32_t a, uint32_t b)
    __attribute__((alias("fn_01e2b95c")));

/* Stock fn_01e2afae: 1 if either IEEE64 operand is NaN. */
uint32_t fn_01e2afae(uint32_t a_lo, uint32_t a_hi, uint32_t b_lo, uint32_t b_hi)
{
    return (uint32_t)(tk5_ieee64_isnan(a_lo, a_hi) | tk5_ieee64_isnan(b_lo, b_hi));
}

/* Stock fn_01e04088: return cached epoch @ g_ram_38b0+268. */
uint32_t fn_01e04088(void)
{
    return *(volatile uint32_t *)(void *)(g_ram_38b0 + 268);
}

/* Stock fn_01e04076 / tk5_settime_prior: store rtc epoch or fall through to 04088. */
uint32_t fn_01e04076(void)
{
    uint32_t ts = fn_01e03cf6();

    if (ts == 0u)
        return fn_01e04088();
    *(volatile uint32_t *)(void *)(g_ram_38b0 + 268) = ts;
    return ts;
}
uint32_t tk5_settime_prior(void) __attribute__((alias("fn_01e04076")));

/* Stock fn_01e0c47c: every 10 minutes of uptime, tip-call charge flag 09590. */
void fn_01e0c47c(void)
{
    uint32_t ts = fn_01e04076();
    uint8_t flag = *(const volatile uint8_t *)(const void *)(g_ram_29d8 + 1608);

    if (flag == 0u)
        return;
    if (((ts / 60u) % 10u) != 0u)
        return;
    fn_01e09590();
}

/* Stock fn_01e0d53a: tip 04076 minus [g_ram_4400+320]. */
uint32_t fn_01e0d53a(void)
{
    uint32_t ts = fn_01e04076();
    uint32_t base = *(const volatile uint32_t *)(const void *)(g_ram_4400 + 320);

    return ts - base;
}

/* Stock fn_01e0e2d0: hour-of-day window; stamp/clear half @g_ram_306c+546. */
uint32_t fn_01e0e2d0(uint32_t hour, uint32_t mode)
{
    uint8_t flags = *(const volatile uint8_t *)(const void *)(g_ram_29d8 + 56);
    uint32_t out = 0u;

    if ((flags & 64u) == 0u)
        return 0u;
    {
        uint8_t lo = *(const volatile uint8_t *)(const void *)(g_ram_29d8 + 240);
        uint8_t hi = *(const volatile uint8_t *)(const void *)(g_ram_29d8 + 241);

        /* Enter when lo < hour OR hi > hour; else skip. */
        if (!(lo < hour || hi > hour))
            return 0u;
    }
    {
        uint32_t ts = fn_01e04076();
        volatile int16_t *stamp =
            (volatile int16_t *)(void *)(g_ram_306c + 546);

        if (mode == 0u) {
            *stamp = (int16_t)ts;
        } else {
            uint32_t delta = ts - (uint32_t)(int32_t)(*stamp);

            if (delta >= 11u) {
                *stamp = 0;
                out = 1u;
            }
        }
    }
    return out;
}

/* Stock return-0 sinks — co-ship with indirect callers (dissolves short goto). */
uint32_t fn_01e17c16(void)
{
    return 0u;
}

uint32_t fn_01e1821c(void)
{
    return 0u;
}

uint32_t fn_01e182d8(void)
{
    return 0u;
}

/* Stock fn_01e17c04: tail-call [*[*g_ram_3ab0+184]+208] or return 0. */
uint32_t fn_01e17c04(void)
{
    uint8_t *mid = *(uint8_t **)(void *)(g_ram_3ab0 + 184);
    uint32_t (*fn)(void) = *(uint32_t (**)(void))(void *)(mid + 208);

    if (fn == 0)
        return fn_01e17c16();
    return fn();
}

/* Stock fn_01e1820a: tail-call [*[*g_ram_3ab0+184]+204] or return 0. */
uint32_t fn_01e1820a(void)
{
    uint8_t *mid = *(uint8_t **)(void *)(g_ram_3ab0 + 184);
    uint32_t (*fn)(void) = *(uint32_t (**)(void))(void *)(mid + 204);

    if (fn == 0)
        return fn_01e1821c();
    return fn();
}

/* Stock fn_01e182c6: tail-call [*[*g_ram_3ab0+184]+200] or return 0. */
uint32_t fn_01e182c6(void)
{
    uint8_t *mid = *(uint8_t **)(void *)(g_ram_3ab0 + 184);
    uint32_t (*fn)(void) = *(uint32_t (**)(void))(void *)(mid + 200);

    if (fn == 0)
        return fn_01e182d8();
    return fn();
}

/* Stock fn_01e2ad0c: IEEE float32 add (softfloat). Epilogue mid-entries folded. */
uint32_t fn_01e2ad0c(uint32_t a, uint32_t b)
{
    uint32_t abs_a = a & 0x7fffffffu;
    uint32_t abs_b = b & 0x7fffffffu;
    uint32_t larger;
    uint32_t smaller;
    uint32_t mant_l;
    uint32_t mant_s;
    uint32_t mant_l_raw;
    int32_t exp_l;
    int32_t exp_s;
    int32_t exp_diff;
    int32_t exp;
    uint32_t sign_xor;
    uint32_t aligned;
    uint32_t result_mant;
    uint32_t sign;
    uint32_t grs;
    uint32_t round_up;
    uint32_t packed;
    uint32_t tie;

    if ((abs_a - 1u) > 0x7f7ffffeu || (abs_b - 1u) >= 0x7f7fffffu) {
        if (abs_a >= 0x7f800001u)
            return a | 0x400000u;
        if (abs_b >= 0x7f800001u)
            return b | 0x400000u;
        if (abs_a == 0x7f800000u) {
            if ((a ^ b) == 0x80000000u)
                return 0x7fc00000u;
            return a;
        }
        if (abs_b == 0x7f800000u)
            return b;
        if (abs_a == 0u) {
            if (abs_b != 0u)
                return b;
            return a & b;
        }
        return a;
    }

    if (abs_b > abs_a) {
        larger = b;
        smaller = a;
    } else {
        larger = a;
        smaller = b;
    }

    mant_s = smaller & 0x7fffffu;
    mant_l = larger & 0x7fffffu;
    exp_l = (int32_t)((larger >> 23) & 0xffu);
    exp_s = (int32_t)((smaller >> 23) & 0xffu);

    if (exp_l == 0) {
        uint32_t lz = (uint32_t)__builtin_clz(mant_l);

        mant_l <<= lz - 8u;
        exp_l = (int32_t)(9u - lz);
        if (exp_s == 0) {
            lz = (uint32_t)__builtin_clz(mant_s);
            mant_s <<= lz - 8u;
            exp_s = (int32_t)(9u - lz);
        }
    } else if (exp_s == 0) {
        uint32_t lz = (uint32_t)__builtin_clz(mant_s);

        mant_s <<= lz - 8u;
        exp_s = (int32_t)(9u - lz);
    }

    exp_diff = exp_l - exp_s;
    sign_xor = smaller ^ larger;
    mant_s = (mant_s << 3) | 0x4000000u;
    mant_l_raw = mant_l << 3;

    if (exp_diff == 0)
        aligned = mant_s;
    else if (exp_diff > 31)
        aligned = 1u;
    else {
        uint32_t shifted_out = mant_s << (uint32_t)(32 - exp_diff);
        uint32_t sticky = (shifted_out != 0u) ? 1u : 0u;

        aligned = (mant_s >> (uint32_t)exp_diff) | sticky;
    }

    mant_l = mant_l_raw | 0x4000000u;
    exp = exp_l;

    if ((sign_xor & 0x80000000u) != 0u) {
        uint32_t diff = mant_l - aligned;

        if (diff == 0u)
            return 0u;
        if ((diff >> 26) == 0u) {
            uint32_t lz = (uint32_t)__builtin_clz(diff);
            uint32_t sh = lz - 5u;

            exp -= (int32_t)sh;
            diff <<= sh;
        }
        result_mant = diff;
    } else {
        uint32_t s = mant_l + aligned;

        if ((s & 0x8000000u) != 0u) {
            uint32_t sticky = (mant_l_raw + aligned) & 1u;

            s = (s >> 1) | sticky;
            exp += 1;
        }
        result_mant = s;
    }

    sign = larger & 0x80000000u;
    if (exp >= 255)
        return sign | 0x7f800000u;
    if (exp <= 0) {
        uint32_t sh = (uint32_t)(1 - exp);

        if (sh >= 32u)
            result_mant = (result_mant != 0u) ? 1u : 0u;
        else {
            uint32_t sticky_src = result_mant << (32u - sh);
            uint32_t sticky = (sticky_src != 0u) ? 1u : 0u;

            result_mant = (result_mant >> sh) | sticky;
        }
        exp = 0;
    }

    grs = result_mant & 7u;
    round_up = (grs > 4u) ? 1u : 0u;
    packed = ((uint32_t)exp << 23) | sign | ((result_mant >> 3) & 0x7fffffu);
    packed += round_up;
    tie = (grs == 4u) ? (packed & 1u) : 0u;
    return packed + tie;
}

/* Stock fn_01e2baa6: negate b then tip-add (float sub). */
uint32_t fn_01e2baa6(uint32_t a, uint32_t b)
{
    return fn_01e2ad0c(a, b ^ 0x80000000u);
}

/* Mid-entry helpers folded into fn_01e2ad0c; REPLACE symbols only. */
uint32_t fn_01e2ae64(uint32_t a, uint32_t b)
{
    (void)a;
    (void)b;
    return 0u;
}

uint32_t fn_01e2ae6c(uint32_t a, uint32_t b)
{
    (void)a;
    (void)b;
    return 0u;
}

/* Stock fn_01e164e6: for each vals[i], sub from seed, abs, cmp vs 0x358637BD; keep seed if all >=. */
uint32_t fn_01e164e6(uint32_t seed, uint32_t *vals, uint32_t n)
{
    int32_t i;
    const uint32_t bound = 897988541u; /* 0x358637BD */

    for (i = 0; (uint32_t)i < n; i++) {
        uint32_t v = vals[i];
        uint32_t diff = fn_01e2baa6(v, seed);
        uint32_t absv = fn_01e2703a(diff);
        int32_t cmp = fn_01e2b08e(absv, bound);

        if (cmp <= -1)
            return seed;
    }
    return 0u;
}

/* Stock fn_01e07650 / tk5_fuel_f_from_u: *slot = a*b + (1-b)*(*slot). */
void fn_01e07650(uint32_t a, uint32_t b, uint32_t *slot)
{
    uint32_t ab = fn_01e2b95c(a, b);
    uint32_t one_minus_b = fn_01e2baa6(0x3f800000u, b);
    uint32_t rest = fn_01e2b95c(one_minus_b, *slot);

    *slot = fn_01e2ad0c(ab, rest);
}
void tk5_fuel_f_from_u(uint32_t a, uint32_t b, uint32_t *slot)
    __attribute__((alias("fn_01e07650")));

/* Stock fn_01e26f3e: OEM float trunc/round; magic 0x7149F74A + tip 2ad0c/2b092. */
uint32_t fn_01e26f3e(uint32_t f)
{
    uint32_t absf = f & 0x7fffffffu;
    int32_t exp = (int32_t)(absf >> 23) - 127;
    const uint32_t magic = 1900671690u; /* 0x7149F74A */

    if (exp > 22) {
        uint32_t sum = fn_01e2ad0c(f, f);

        if (absf >= 0x7f800000u)
            return sum;
        return f;
    }
    if (exp <= -1) {
        uint32_t sum = fn_01e2ad0c(f, magic);

        if (fn_01e2b092(sum, 0u) < 1)
            return f;
        if ((int32_t)f < 0)
            return 0x80000000u;
        if (absf == 0u)
            return f;
        return 0x3f800000u;
    }
    {
        uint32_t mask = 0x7fffffu >> (uint32_t)exp;

        if ((mask & f) == 0u)
            return f;
        {
            uint32_t sum = fn_01e2ad0c(f, magic);

            if (fn_01e2b092(sum, 0u) < 1)
                return f;
        }
        {
            uint32_t ulp = 0x800000u >> (uint32_t)exp;

            if ((int32_t)f <= 0)
                ulp = 0u;
            return (f + ulp) & ~mask;
        }
    }
}

/* Stock fn_01e2a750: libgcc twin of 26f3e (sign handling mirrored). */
uint32_t fn_01e2a750(uint32_t f)
{
    uint32_t absf = f & 0x7fffffffu;
    int32_t exp = (int32_t)(absf >> 23) - 127;
    const uint32_t magic = 1900671690u; /* 0x7149F74A */
    uint32_t out = f;

    if (exp > 22) {
        uint32_t sum = fn_01e2ad0c(f, f);

        if (absf >= 0x7f800000u)
            return sum;
        return f;
    }
    if (exp <= -1) {
        uint32_t sum = fn_01e2ad0c(f, magic);

        out = 0u;
        if (fn_01e2b092(sum, 0u) < 1)
            return f;
        if ((int32_t)f > -1)
            return 0u;
        if (absf == 0u)
            return f;
        return 0xbf800000u;
    }
    {
        uint32_t mask = 0x7fffffu >> (uint32_t)exp;

        if ((mask & f) == 0u)
            return f;
        {
            uint32_t sum = fn_01e2ad0c(f, magic);

            if (fn_01e2b092(sum, 0u) < 1)
                return f;
        }
        {
            uint32_t ulp = (0x800000u >> (uint32_t)exp) & (f >> 31);

            out = (f + ulp) & ~mask;
        }
    }
    return out;
}

/* Stock fn_01e178dc: poly slot walk via tip mul/add; shift history; return -acc. */
uint32_t fn_01e178dc(uint32_t *obj, uint32_t *a, uint32_t *b, uint32_t v)
{
    uint32_t slot = obj[1];
    uint32_t acc = 0u;
    uint32_t n;
    uint32_t i;

    if (slot != 0u) {
        slot -= 1u;
        obj[1] = slot;
        a[slot] = 0u;
        b[slot] = 0u;
        return acc ^ 0x80000000u;
    }

    acc = fn_01e2b95c(obj[2], v);
    n = obj[0];
    for (i = 1u; i <= n; i++) {
        uint32_t term = fn_01e2b95c(obj[3 + (i - 1u)], a[(i - 1u) * 2u]);

        acc = fn_01e2ad0c(acc, term);
    }
    {
        uint32_t *tail = &obj[3 + n];
        uint32_t lim = n * 2u;

        for (i = 0u; i < lim; i++) {
            uint32_t term = fn_01e2b95c(tail[i], b[i]);

            acc = fn_01e2ad0c(acc, term);
        }
        {
            int32_t k = (int32_t)lim - 1;
            int32_t off = (int32_t)(n * 8u);

            while (k >= 1) {
                off -= 4;
                a[off / 4] = a[(off / 4) - 1];
                b[off / 4] = b[(off / 4) - 1];
                k -= 1;
            }
        }
        a[0] = v;
        b[0] = acc;
    }
    return acc ^ 0x80000000u;
}

/* Stock fn_01e17566: twin walk; when slot!=0 and flag==0 store v into both arrays. */
uint32_t fn_01e17566(uint32_t *obj, uint32_t *a, uint32_t *b, uint32_t v)
{
    uint32_t slot = obj[1];
    uint32_t acc = v;
    uint32_t n;
    uint32_t i;

    if (slot != 0u) {
        slot -= 1u;
        obj[1] = slot;
        if (obj[2] == 0u) {
            b[slot] = v;
            a[slot] = v;
            return v;
        }
        a[slot] = 0u;
        b[slot] = 0u;
        return 0u;
    }

    n = obj[0];
    {
        uint32_t *hi = &obj[n];

        acc = fn_01e2b95c(obj[3], v);
        for (i = 1u; i <= n; i++) {
            uint32_t term_a = fn_01e2b95c(obj[4 + (i - 1u)], a[i - 1u]);
            uint32_t sum = fn_01e2ad0c(acc, term_a);
            uint32_t term_b = fn_01e2b95c(hi[4 + (i - 1u)], b[i - 1u]);

            acc = fn_01e2ad0c(sum, term_b);
        }
    }
    {
        int32_t k = (int32_t)n - 1;
        int32_t off = (int32_t)(n * 4u) - 4;

        while (k >= 1) {
            a[off / 4] = a[(off / 4) - 1];
            b[off / 4] = b[(off / 4) - 1];
            off -= 4;
            k -= 1;
        }
        a[0] = v;
        b[0] = acc;
    }
    return acc;
}

/* Stock fn_01e297e0: softfloat poly via tip mul/add/sub; mode selects branch. */
uint32_t fn_01e297e0(uint32_t x, uint32_t y, uint32_t mode)
{
    uint32_t x2;
    uint32_t x3;
    uint32_t p;
    uint32_t out = x;

    if (fn_01e2b57c(x) == 0) {
        if ((x & 2113929216u) < 838860800u)
            return x;
    }

    x2 = fn_01e2b95c(x, x);
    x3 = fn_01e2b95c(x2, x);
    p = fn_01e2b95c(x2, 791595475u);
    p = fn_01e2ad0c(p, 3000446772u);
    p = fn_01e2b95c(x2, p);
    p = fn_01e2ad0c(p, 909700891u);
    p = fn_01e2b95c(x2, p);
    p = fn_01e2ad0c(p, 3109031169u);
    p = fn_01e2b95c(x2, p);
    p = fn_01e2ad0c(p, 1007192201u);

    if (mode != 0u) {
        uint32_t t = fn_01e2b95c(y, 1056964608u); /* 0.5f */
        uint32_t u = fn_01e2b95c(x3, p);

        u = fn_01e2baa6(t, u);
        u = fn_01e2b95c(x2, u);
        u = fn_01e2baa6(u, y);
        t = fn_01e2b95c(x3, 1042983595u);
        t = fn_01e2ad0c(t, u);
        out = fn_01e2baa6(x, t);
    } else {
        uint32_t t = fn_01e2b95c(x2, p);

        t = fn_01e2ad0c(t, 3190467243u);
        t = fn_01e2b95c(x3, t);
        out = fn_01e2ad0c(t, x);
    }
    return out;
}

/* Stock fn_01e29154: softfloat poly twin; early 1.0f when trunc==0 and |x| small. */
uint32_t fn_01e29154(uint32_t x, uint32_t y)
{
    uint32_t absx = x & 0x7fffffffu;
    uint32_t x2;
    uint32_t p;
    uint32_t t;
    uint32_t u;

    if (fn_01e2b57c(x) == 0) {
        if (absx < 838860800u)
            return 0x3f800000u;
    }

    x2 = fn_01e2b95c(x, x);
    p = fn_01e2b95c(x2, 2907166542u);
    p = fn_01e2ad0c(p, 823096566u);
    p = fn_01e2b95c(x2, p);
    p = fn_01e2ad0c(p, 3029594748u);
    p = fn_01e2b95c(x2, p);
    p = fn_01e2ad0c(p, 936381697u);
    p = fn_01e2b95c(x2, p);
    p = fn_01e2ad0c(p, 3132492641u);
    p = fn_01e2b95c(x2, p);
    p = fn_01e2ad0c(p, 1026206379u);
    p = fn_01e2b95c(x2, p);

    if (absx <= 1050253721u) {
        t = fn_01e2b95c(x2, 1056964608u); /* 0.5 * x2 */
        u = fn_01e2b95c(x2, p);
        u = fn_01e2baa6(u, fn_01e2b95c(x, y));
        u = fn_01e2baa6(t, u);
        return fn_01e2baa6(0x3f800000u, u);
    }

    {
        uint32_t adj = absx + 4278190080u;

        if (absx > 1061683200u)
            adj = 1049624576u;
        t = fn_01e2baa6(fn_01e2b95c(x2, 1056964608u), adj);
        u = fn_01e2baa6(0x3f800000u, adj);
        {
            uint32_t v = fn_01e2b95c(x2, p);

            v = fn_01e2baa6(v, fn_01e2b95c(x, y));
            v = fn_01e2baa6(t, v);
            return fn_01e2baa6(u, v);
        }
    }
}

/* Stock fn_01e23f70: IMU/sleep SpO2 float rings + g_ram_3ab0 table walk. */
void fn_01e23f70(uint32_t *obj, uint8_t *opt, uint32_t v)
{
    uint8_t *base = (uint8_t *)(void *)obj;
    int16_t idx;
    uint16_t uidx;
    uint32_t *slot;
    uint32_t t;
    uint32_t prev64;
    uint32_t old68;
    uint32_t old72;
    uint32_t *p;
    int k;
    uint32_t *tbl;
    uint32_t *hdr;
    uint32_t off;
    uint32_t acc;
    uint32_t rhs;

    idx = *(volatile int16_t *)(void *)(base + 20);
    slot = (uint32_t *)(void *)(base + ((uint32_t)idx << 2));
    t = fn_01e2baa6(v, slot[1]);
    obj[0] = fn_01e2ad0c(obj[0], t);
    slot[1] = v;
    uidx = *(volatile uint16_t *)(void *)(base + 20);
    {
        uint32_t next = (uint32_t)uidx + 1u;
        uint32_t wrap = (uint32_t)uidx + (uint32_t)-3;

        if ((int16_t)(uint16_t)next > 3)
            *(volatile uint16_t *)(void *)(base + 20) = (uint16_t)wrap;
        else
            *(volatile uint16_t *)(void *)(base + 20) = (uint16_t)next;
    }

    idx = *(volatile int16_t *)(void *)(base + 60);
    slot = (uint32_t *)(void *)(base + ((uint32_t)idx << 2));
    t = fn_01e2baa6(obj[0],
                    *(uint32_t *)(void *)((uint8_t *)(void *)slot + 28));
    obj[6] = fn_01e2ad0c(obj[6], t);
    t = fn_01e2b95c(obj[6], 1023410176u);
    t = fn_01e2ad0c(t, 925353388u);
    obj[16] = t;
    *(uint32_t *)(void *)((uint8_t *)(void *)slot + 28) = obj[0];
    uidx = *(volatile uint16_t *)(void *)(base + 60);
    {
        uint32_t next = (uint32_t)uidx + 1u;
        uint32_t wrap = (uint32_t)uidx + (uint32_t)-7;

        if ((int16_t)(uint16_t)next > 7)
            *(volatile uint16_t *)(void *)(base + 60) = (uint16_t)wrap;
        else
            *(volatile uint16_t *)(void *)(base + 60) = (uint16_t)next;
    }

    prev64 = obj[16];
    old72 = obj[18];
    old68 = obj[17];
    obj[17] = prev64;
    p = (uint32_t *)(void *)(base + 92);
    for (k = 2; k > 0; k--) {
        p = (uint32_t *)(void *)((uint8_t *)(void *)p - 16);
        p[1] = p[0];
        p[4] = p[3];
        p = (uint32_t *)(void *)((uint8_t *)(void *)p + 12);
    }
    t = fn_01e2b95c(old72, 1064834800u);
    t = fn_01e2ad0c(fn_01e2baa6(prev64, old68), t);
    obj[18] = t;

    hdr = *(uint32_t **)(void *)(g_ram_3ab0 + 280);
    tbl = *(uint32_t **)(void *)((uint8_t *)(void *)hdr + 4);
    obj[21] = 0u;
    acc = 0u;
    /* Mid-entry first mul uses leftover obj[18] as r1 (just stored). */
    rhs = obj[18];
    off = 0u;
    for (;;) {
        t = fn_01e2b95c(*(uint32_t *)(void *)((uint8_t *)(void *)tbl + off), rhs);
        acc = fn_01e2ad0c(acc, t);
        obj[21] = acc;
        if (off == 8u)
            break;
        rhs = *(uint32_t *)(void *)(base + 76 + off);
        off += 4u;
    }

    tbl = (uint32_t *)(void *)((uint8_t *)(void *)tbl + 12);
    for (off = 0u; off != 8u; ) {
        t = fn_01e2b95c(*(uint32_t *)(void *)((uint8_t *)(void *)tbl + off),
                        *(uint32_t *)(void *)(base + 88 + off));
        acc = fn_01e2baa6(acc, t);
        off += 4u;
        obj[21] = acc;
    }

    if (opt != 0) {
        int16_t oi = *(volatile int16_t *)(void *)(opt + 100);
        uint16_t ou;

        *(uint32_t *)(void *)(opt + ((uint32_t)oi << 2)) = acc;
        ou = *(volatile uint16_t *)(void *)(opt + 100);
        {
            uint32_t next = (uint32_t)ou + 1u;

            *(volatile uint16_t *)(void *)(opt + 100) = (uint16_t)next;
            if ((int16_t)(uint16_t)next >= 25) {
                uint32_t wrap = (uint32_t)ou + (uint32_t)-24;

                *(volatile uint16_t *)(void *)(opt + 100) = (uint16_t)wrap;
            }
        }
    }
}

/* Stock fn_01e2a7e4: libgcc-like float scale (ldexp); folds mid-entry frags. */
uint32_t fn_01e2a7e4(uint32_t f, int32_t scale)
{
    uint32_t absf = f & 0x7fffffffu;
    int32_t exp;
    uint32_t bits = f;

    if (absf == 0u)
        return f;

    if (absf >= 2139095040u) /* 0x7f800000 */
        return fn_01e2ad0c(f, f);

    exp = (int32_t)(absf >> 23);
    if (exp == 0) {
        bits = fn_01e2b95c(f, 1275068416u);
        if (scale <= -50001) /* signed compare vs 0xFFFEFCAF */
            return fn_01e2b95c(bits, 228737632u);
        exp = (int32_t)((bits >> 23) & 0xffu) - 25;
    }

    exp += scale;
    if (exp < 255) {
        if (exp < 1) {
            if (exp > -23) {
                uint32_t mant = bits & 2155872255u;
                uint32_t packed = ((uint32_t)exp << 23) + 209715200u;

                return fn_01e2b95c(packed | mant, 855638016u);
            }
            if (scale >= 0xc351) {
                uint32_t magic = 1900671690u;

                return fn_01e2b95c(fn_01e2a97a(magic, bits), magic);
            }
            {
                uint32_t tiny = 228737632u;

                return fn_01e2b95c(fn_01e2a97a(tiny, bits), tiny);
            }
        }
        {
            uint32_t mant = bits & 2155872255u;

            return ((uint32_t)exp << 23) | mant;
        }
    }

    {
        uint32_t magic = 1900671690u;

        return fn_01e2b95c(fn_01e2a97a(magic, bits), magic);
    }
}

/* Mid-entry frags: only reached via short goto from 2a7e4 (now inlined). */
uint32_t fn_01e2a856(uint32_t exp, uint32_t f)
{
    (void)exp;
    (void)f;
    return 0u;
}

uint32_t fn_01e2a866(int32_t exp, uint32_t f, int32_t scale)
{
    (void)exp;
    (void)f;
    (void)scale;
    return 0u;
}

uint32_t fn_01e2a87c(int32_t exp, uint32_t f)
{
    (void)exp;
    (void)f;
    return 0u;
}

/* Stock fn_01e0b0e2: store val/10 and +[g_ram_0a74] into matched slot. */
void fn_01e0b0e2(uint32_t val, uint32_t *slot)
{
    uint32_t q = val / 10u;

    slot[0] = q;
    *(uint32_t *)(void *)((uint8_t *)(void *)slot - 4) =
        q + *(uint32_t *)(void *)g_ram_0a74;
}

/* Stock fn_01e0b0c4: scan 10×16B slots @g_ram_464c for key; co-ships 0b0e2. */
void fn_01e0b0c4(uint32_t key, uint32_t val)
{
    uint8_t *cursor = g_ram_464c;
    uint32_t i;

    for (i = 0u; i <= 9u; i++) {
        uint32_t *keyp =
            (uint32_t *)(void *)(cursor - 12);

        if (*keyp == key) {
            fn_01e0b0e2(val, (uint32_t *)(void *)cursor);
            return;
        }
        cursor += 16;
    }
}

/* Stock fn_01e16f24: BLE glue float ring accumulate; folds mid-entry 16f9e. */
uint32_t fn_01e16f24(uint32_t *obj, uint32_t v)
{
    uint8_t *base;
    uint16_t idx;
    uint16_t lim;
    uint32_t *ring;
    uint32_t acc = 0u;
    uint32_t filled; /* r7 after idx++ */

    if (obj == 0)
        return 0u;
    base = (uint8_t *)(void *)obj;
    if (*(uint8_t *)(void *)(base + 13) == 0u)
        return 0u;

    idx = *(uint16_t *)(void *)(base + 8);
    ring = *(uint32_t **)(void *)(base + 4);
    ring[idx] = v;
    idx = (uint16_t)(idx + 1u);
    *(uint16_t *)(void *)(base + 8) = idx;
    lim = *(uint16_t *)(void *)(base + 10);
    filled = (uint32_t)idx;
    if ((uint32_t)idx == (uint32_t)lim) {
        *(uint16_t *)(void *)(base + 8) = 0u;
        *(uint8_t *)(void *)(base + 12) = 1u;
        filled = 0u;
    } else if (*(uint8_t *)(void *)(base + 12) == 0u) {
        /* 16f9e: mul tbl[k] * ring[k % filled] for k in [0, lim). */
        uint32_t *tbl = *(uint32_t **)(void *)obj;
        uint32_t k;

        for (k = 0u; k != (uint32_t)lim; k++) {
            uint32_t term =
                fn_01e2b95c(tbl[k], ring[k % filled]);

            acc = fn_01e2ad0c(acc, term);
        }
        return acc;
    }

    ring = (uint32_t *)(void *)((uint8_t *)(void *)ring + (filled << 2));
    {
        uint32_t left = (uint32_t)lim;
        uint32_t off = 0u;
        uint32_t w = filled;

        while (left != 0u) {
            uint32_t adj = (w < (uint32_t)lim) ? 0u : (uint32_t)lim;
            uint32_t *tbl = *(uint32_t **)(void *)obj;
            uint32_t a = tbl[off / 4u];
            uint32_t b = *(uint32_t *)(void *)((uint8_t *)(void *)ring +
                                               off - (adj << 2));

            acc = fn_01e2ad0c(acc, fn_01e2b95c(a, b));
            left -= 1u;
            w += 1u;
            off += 4u;
        }
    }
    return acc;
}

/* Mid-entry only from 16f24; logic folded above. */
uint32_t fn_01e16f9e(void)
{
    return 0u;
}

/* Stock fn_01e2b3c2: IEEE float32 divide (softfloat); flushes underflow to ±0. */
uint32_t fn_01e2b3c2(uint32_t a, uint32_t b)
{
    const uint32_t mant_mask = 0x7fffffu;
    uint32_t mant_b = b & mant_mask;
    uint32_t mant_a = a & mant_mask;
    uint32_t sign = (b ^ a) & 0x80000000u;
    uint32_t exp_a = (a >> 23) & 0xffu;
    uint32_t exp_b = (b >> 23) & 0xffu;
    int32_t denorm_adj = 0;
    uint32_t denom;
    uint32_t scaled;
    uint32_t recip;
    uint32_t lo;
    uint32_t hi;
    uint32_t quot;
    uint32_t rem;
    int32_t exp;
    uint32_t round_bit;
    uint32_t packed;

    if ((exp_a - 1u) > 253u || (exp_b - 1u) >= 254u) {
        uint32_t abs_a = a & 0x7fffffffu;
        uint32_t abs_b;

        if (abs_a >= 0x7f800001u)
            return a | 0x400000u;
        abs_b = b & 0x7fffffffu;
        if (abs_b >= 0x7f800001u)
            return b | 0x400000u;
        if (abs_a == 0x7f800000u) {
            if (abs_b == 0x7f800000u)
                return 0x7fc00000u;
            return (b & 0x80000000u) ^ a;
        }
        if (abs_b == 0x7f800000u)
            return sign;
        if (abs_a == 0u) {
            if (abs_b == 0u)
                return 0x7fc00000u;
            return sign;
        }
        if (abs_b == 0u)
            return sign | 0x7f800000u;
        if ((abs_a >> 23) == 0u) {
            uint32_t lz = (uint32_t)__builtin_clz(mant_a);
            uint32_t sh = lz - 8u;

            mant_a <<= sh;
            denorm_adj = (int32_t)(9u - lz);
        }
        if ((abs_b >> 23) == 0u) {
            uint32_t lz = (uint32_t)__builtin_clz(mant_b);
            uint32_t sh = lz - 8u;

            mant_b <<= sh;
            denorm_adj = (int32_t)lz + denorm_adj - 9;
        }
        exp_a = (a >> 23) & 0xffu;
        exp_b = (b >> 23) & 0xffu;
    }

    denom = mant_b | 0x800000u;
    scaled = denom << 8;
    recip = 1963258675u - scaled;
    {
        uint32_t i;

        for (i = 0u; i < 3u; i++) {
            uint32_t nlo;
            uint32_t nhi;

            tk5_cross_mul_dual(recip, 0u, scaled, 0u, &lo, &hi);
            tk5_cross_mul_dual((0u - hi), 0u, recip, 0u, &nlo, &nhi);
            recip = (nlo >> 31) | ((nhi & 0x7fffffffu) << 1);
        }
    }
    recip -= 2u;

    tk5_cross_mul_dual(recip, 0u, (mant_a << 1) | 0x1000000u, 0u, &lo, &hi);
    exp = (int32_t)exp_a - (int32_t)exp_b + denorm_adj;
    if ((hi >> 24) != 0u) {
        quot = hi >> 1;
        rem = (mant_a << 23) - quot * denom;
    } else {
        quot = hi;
        rem = (mant_a << 24) - hi * denom;
        exp -= 1;
    }
    exp += 127;
    if (!(exp < 255))
        return sign | 0x7f800000u;
    if (!(exp > 0))
        return sign;
    round_bit = (((rem << 1) > denom) ? 1u : 0u);
    packed = (quot & mant_mask) | ((uint32_t)exp << 23);
    return sign | (packed + round_bit);
}

/* Mid-entry from 2b3c2 only; zero-dividend path folded above. */
uint32_t fn_01e2b534(uint32_t a, uint32_t b)
{
    (void)a;
    (void)b;
    return 0u;
}

/* Stock fn_01e2803e: IEEE float sqrt; neg → 0/0 via tip 2b3c2. */
uint32_t fn_01e2803e(uint32_t f)
{
    uint32_t absf = f & 0x7fffffffu;
    int32_t exp;
    uint32_t mant;
    uint32_t bits = f;
    uint32_t rem;
    uint32_t trial;
    uint32_t acc;
    uint32_t bit;
    uint32_t sticky;

    if (absf >= 2139095040u) { /* Inf/NaN */
        uint32_t t = fn_01e2b95c(f, f);

        return fn_01e2ad0c(t, f);
    }
    if (absf == 0u)
        return f;
    if ((int32_t)f < 0) {
        uint32_t z = fn_01e2baa6(f, f); /* 0.0 */

        return fn_01e2b3c2(z, z); /* 0/0 → NaN */
    }

    exp = (int32_t)(absf >> 23);
    if (exp == 0) {
        exp = 1;
        while ((bits & 0x800000u) == 0u) {
            exp -= 1;
            bits <<= 1;
        }
    }
    mant = (bits & 0x7fffffu) | 0x800000u;
    exp -= 127;
    rem = mant << (uint32_t)(exp & 1);
    trial = 0x1000000u;
    acc = 0u;
    bit = 0u;
    while (trial != 0u) {
        uint32_t sum = trial + acc;

        rem <<= 1;
        if (!((int32_t)rem < (int32_t)sum)) {
            bit += trial;
            rem -= sum;
            acc = sum + trial;
        }
        trial >>= 1;
    }
    sticky = bit & 1u;
    {
        uint32_t nz = 0u;

        if (rem != 0u)
            nz = sticky;
        bit += nz;
    }
    bit >>= 1;
    {
        uint32_t e = ((uint32_t)exp << 22) & 0xff800000u; /* 4286578688 */

        return e + bit + 1056964608u;
    }
}

/* Mid-entry from 2803e only; neg path folded above. */
uint32_t fn_01e280c8(uint32_t f)
{
    (void)f;
    return 0u;
}

uint32_t fn_01e27410(uint32_t f) __attribute__((alias("fn_01e2803e")));

/* Stock fn_01e24110: blend float slots @obj via tip softfloat. */
uint32_t fn_01e24110(uint32_t *obj, uint32_t x)
{
    uint32_t s8 = obj[2];
    uint32_t t = fn_01e2ad0c(s8, obj[1]);
    uint32_t q = fn_01e2b3c2(s8, t);
    uint32_t s12;
    uint32_t one_m;

    obj[4] = q;
    s12 = obj[3];
    s12 = fn_01e2ad0c(s12, fn_01e2b95c(q, fn_01e2baa6(x, s12)));
    obj[3] = s12;
    one_m = fn_01e2baa6(1065353216u, q); /* 1.0f - q */
    obj[2] = fn_01e2ad0c(fn_01e2b95c(one_m, s8), obj[0]);
    return s12;
}

/* Stock fn_01e08124: PPG poly then tip-trunc 2bd22. */
uint32_t fn_01e08124(uint32_t n)
{
    uint32_t f = fn_01e2bd84(n);
    uint32_t a = fn_01e2b95c(f, 1117893427u);
    uint32_t num = fn_01e2b95c(f, a);
    uint32_t t = fn_01e2b602(n * 4799u);
    uint32_t acc = fn_01e2ad0c(fn_01e2baa6(num, t), 1211231744u);
    uint32_t ns = fn_01e2b602(n * n);
    uint32_t den = fn_01e2ad0c(fn_01e2ad0c(ns, fn_01e2b95c(f, 3264844923u)),
                               1161261056u);

    return fn_01e2bd22(fn_01e2b3c2(acc, den));
}

/* Stock fn_01e24166: mean then mean-square via tip softfloat. */
void fn_01e24166(uint32_t *arr, uint32_t n, uint32_t *out_var, uint32_t *out_mean)
{
    uint32_t sum = 0u;
    uint32_t i;
    uint32_t nf;
    uint32_t mean;
    uint32_t *p;
    uint32_t acc;

    p = arr;
    for (i = 0u; i < n; i++) {
        sum = fn_01e2ad0c(sum, *p);
        p += 1;
    }
    nf = fn_01e2b602(n);
    mean = fn_01e2b3c2(sum, nf);
    *out_mean = mean;
    *out_var = 0u;
    acc = 0u;
    p = arr;
    for (i = 0u; i < n; i++) {
        uint32_t d = fn_01e2baa6(mean, *p);

        acc = fn_01e2ad0c(acc, fn_01e2b95c(d, d));
        *out_var = acc;
        p += 1;
    }
    *out_var = fn_01e2b3c2(acc, nf);
}

/* Stock fn_01e177ea: push sample into float ring + mean/var via tip softfloat. */
uint32_t fn_01e177ea(uint32_t *obj, uint32_t v)
{
    uint32_t *ring;
    uint32_t cap;
    uint32_t fill;
    uint32_t head;
    uint32_t cnt;
    uint32_t cnt_old;
    uint32_t acc;
    uint32_t i;
    uint32_t nf;
    uint32_t mean;

    if (obj == 0)
        return 0u;
    obj[0] = fn_01e2ad0c(obj[0], v);
    cap = obj[9];
    fill = obj[8];
    ring = (uint32_t *)(void *)obj[1];
    if (fill < cap) {
        fill += 1u;
        obj[8] = fill;
        ring[fill - 1u] = v;
    } else {
        head = obj[10];
        obj[0] = fn_01e2baa6(obj[0], ring[head]);
        ring[head] = v;
        head += 1u;
        if (!(head < cap))
            head = 0u;
        obj[10] = head;
    }
    cnt_old = obj[7];
    cnt = cnt_old + 1u;
    obj[7] = cnt;
    if (cnt == 1u) {
        obj[5] = v;
        obj[6] = 0u;
    } else {
        uint32_t d = fn_01e2baa6(v, obj[5]);

        acc = fn_01e2ad0c(obj[6], fn_01e2b95c(d, d));
        obj[6] = acc;
        obj[5] = v;
        obj[3] = fn_01e27410(fn_01e2b3c2(acc, fn_01e2bd84(cnt_old)));
        fill = obj[8];
    }
    if (fill < 2u) {
        obj[2] = 3212836864u;
        obj[3] = 3212836864u;
        return 0u;
    }
    nf = fn_01e2bd84(fill);
    mean = fn_01e2b3c2(obj[0], nf);
    obj[4] = mean;
    acc = 0u;
    obj[2] = 0u;
    for (i = 0u; i < fill; i++) {
        uint32_t d = fn_01e2baa6(ring[i], mean);

        acc = fn_01e2ad0c(acc, fn_01e2b95c(d, d));
        obj[2] = acc;
    }
    obj[2] = fn_01e27410(fn_01e2b3c2(acc, nf));
    return 1u;
}

/* Stock fn_01e07638: ADC helper via asm 0049e then /10. */
uint32_t fn_01e07638(void)
{
    uint32_t v = fn_01e0049e(327693u);

    return ((v << 2) / 10u) & 0xffffu;
}

/* Stock fn_01e07678 / tk5_fuel_sample_raw: fuel mV sample + EMA. */
uint32_t fn_01e07678(void)
{
    uint32_t raw = fn_01e07638();
    uint32_t f = fn_01e2bd84(raw);
    uint32_t scaled = fn_01e2b95c(f, 1065428713u);
    int32_t trunc = fn_01e2b57c(scaled);
    uint8_t batt = g_ram_0b10[1];
    uint32_t alpha = 981668463u;
    uint32_t out_f = scaled;

    *(volatile uint32_t *)(void *)(g_ram_3cb0 + 40) = (uint32_t)trunc;
    *(volatile uint32_t *)(void *)(g_ram_0b10 + 16) = alpha;
    if (g_ram_3cb0[200] != 0u) {
        if (batt >= 51u) {
            uint32_t t = fn_01e2b602((uint32_t)(((int32_t)batt - 50) / 10));

            alpha = fn_01e2ad0c(fn_01e2b95c(t, alpha), 1001666904u);
        } else if (batt > 30u) {
            alpha = alpha + 16777216u;
        } else if (batt > 10u) {
            alpha = 994352038u;
        } else {
            alpha = 1008981770u;
        }
        *(volatile uint32_t *)(void *)(g_ram_0b10 + 16) = alpha;
    }
    if (g_ram_3cb0[44] != 0u) {
        uint32_t a = fn_01e2b602((uint32_t)trunc);

        fn_01e07650(a, alpha, (uint32_t *)(void *)(g_ram_3cb0 + 36));
        out_f = fn_01e2b602((uint32_t)fn_01e27166(
            *(const uint32_t *)(const void *)(g_ram_3cb0 + 36)));
    } else {
        g_ram_3cb0[44] = 1u;
        *(volatile uint32_t *)(void *)(g_ram_3cb0 + 36) =
            fn_01e2b602((uint32_t)trunc);
    }
    return fn_01e2bd22(out_f) & 0xffffu;
}

/* Stock fn_01e1761c: BLE float ring window + gate (tip softfloat). */
uint32_t fn_01e1761c(uint32_t *obj, uint32_t sample, uint32_t *out)
{
    uint8_t *b;
    uint32_t f_a;
    uint32_t f_b;
    uint32_t f_c;
    uint32_t f_sample;
    uint32_t *ring;
    uint16_t wr;
    uint16_t fill;
    uint32_t cap;
    int32_t trunc;
    uint32_t maxb;
    uint32_t minb;
    uint32_t range;
    uint32_t ctr;
    uint32_t sum;
    uint32_t sum2;
    int32_t cmp;
    uint32_t nf;
    uint32_t ok = 0u;
    uint16_t i;
    uint32_t prev;

    if (obj == 0)
        return 0u;
    b = (uint8_t *)(void *)obj;
    obj[6] = obj[6] + 1u; /* +24 */
    f_sample = fn_01e2b602(sample);
    f_a = fn_01e16f24((uint32_t *)(void *)obj[1], f_sample);
    f_b = fn_01e16f24((uint32_t *)(void *)obj[2], f_sample);
    f_c = fn_01e16f24((uint32_t *)(void *)obj[3],
                      fn_01e2baa6(f_a, f_b));

    wr = *(volatile uint16_t *)(void *)(b + 48);
    ring = (uint32_t *)(void *)obj[11]; /* +44 */
    {
        uint16_t wr_next = (uint16_t)(wr + 1u);

        *(volatile uint16_t *)(void *)(b + 48) = wr_next;
        trunc = fn_01e2b57c(f_c);
        ring[wr] = (uint32_t)trunc;
        cap = obj[13]; /* +52 */
        if ((uint32_t)wr_next == cap)
            *(volatile uint16_t *)(void *)(b + 48) = 0u;
    }
    fill = *(volatile uint16_t *)(void *)(b + 50);
    if (fill < (uint16_t)cap) {
        fill = (uint16_t)(fill + 1u);
        *(volatile uint16_t *)(void *)(b + 50) = fill;
    }

    maxb = 2147483648u;
    minb = 2147483647u; /* 0x80000000 - 1 */
    obj[14] = maxb; /* +56 */
    obj[15] = minb; /* +60 */
    ring = (uint32_t *)(void *)obj[11];
    for (i = fill; i != 0u; i--) {
        uint32_t v = ring[0];

        if (!((int32_t)v <= (int32_t)maxb)) {
            obj[14] = v;
            maxb = v;
        }
        if (!((int32_t)v >= (int32_t)minb)) {
            obj[15] = v;
            minb = v;
        }
        ring += 1;
    }
    range = maxb - minb;
    obj[16] = range; /* +64 */

    ctr = obj[6];
    nf = fn_01e2bd84(ctr);
    sum = obj[0];
    sum2 = fn_01e2ad0c(sum, sum);
    cmp = fn_01e2b032(nf, sum2);
    nf = fn_01e2bd84((uint32_t)fill);
    ok = 0u;
    if (cmp < 0)
        goto store_prev;
    cmp = fn_01e2b032(nf, sum2);
    if (cmp < 0)
        goto store_prev;

    prev = obj[4]; /* +16 */
    if (fn_01e2b092(f_c, prev) < 1) {
        /* falling / not rising */
        if (!(fn_01e2b08e(f_c, prev) > -1)) {
            uint16_t lo = *(volatile uint16_t *)(void *)(b + 34);

            lo = (uint16_t)(lo + 1u);
            *(volatile uint16_t *)(void *)(b + 34) = lo;
            {
                uint16_t lo_lim = *(volatile uint16_t *)(void *)(b + 38);

                if (lo < lo_lim)
                    goto store_prev;
            }
            {
                uint16_t hi_lim = *(volatile uint16_t *)(void *)(b + 36);
                uint16_t hi = *(volatile uint16_t *)(void *)(b + 32);

                if (hi < hi_lim) {
                    *(volatile uint16_t *)(void *)(b + 32) = 0u;
                    goto store_prev;
                }
                if (*(volatile uint16_t *)(void *)(b + 40) == 0u) {
                    obj[7] = ctr - (uint32_t)*(volatile uint16_t *)(void *)(b + 38);
                    *(volatile uint16_t *)(void *)(b + 40) = 1u;
                    *(volatile uint16_t *)(void *)(b + 32) = 0u;
                    goto store_prev;
                }
                {
                    uint32_t t_hi = fn_01e2b602(obj[5]); /* +20 */
                    uint32_t t_min = fn_01e2b602(minb);
                    uint32_t t_rng = fn_01e2b602(range);
                    uint32_t blend =
                        fn_01e2ad0c(t_min, fn_01e2b95c(t_rng, 1058642330u));

                    if (fn_01e2b092(t_hi, blend) < 1) {
                        *(volatile uint16_t *)(void *)(b + 32) = 0u;
                        goto store_prev;
                    }
                    {
                        uint32_t delta = ctr -
                            (uint32_t)*(volatile uint16_t *)(void *)(b + 38);
                        uint32_t gap = delta - obj[7];
                        uint32_t score =
                            fn_01e2b3c2(fn_01e2b95c(fn_01e2b602(gap),
                                                    1148846080u),
                                       sum);

                        if (fn_01e2b032(score, obj[17]) < 0)
                            goto score_hi_check;
                        if (fn_01e2aff2(score, obj[18]) <= 0) {
                            if (out != 0)
                                out[0] = score;
                            ok = 1u;
                            obj[7] = delta;
                            *(volatile uint16_t *)(void *)(b + 32) = 0u;
                            goto store_prev;
                        }
score_hi_check:
                        if (fn_01e2b092(score, 1157713779u) >= 1) {
                            obj[7] = delta;
                            *(volatile uint16_t *)(void *)(b + 32) = 0u;
                            goto store_prev;
                        }
                        *(volatile uint16_t *)(void *)(b + 32) = 0u;
                        goto store_prev;
                    }
                }
            }
        }
        goto store_prev;
    }

    /* rising */
    {
        uint16_t hi = *(volatile uint16_t *)(void *)(b + 32);

        hi = (uint16_t)(hi + 1u);
        *(volatile uint16_t *)(void *)(b + 32) = hi;
        obj[5] = (uint32_t)trunc;
        {
            uint16_t hi_lim = *(volatile uint16_t *)(void *)(b + 36);

            if (hi < hi_lim)
                goto store_prev;
            *(volatile uint16_t *)(void *)(b + 34) = 0u;
        }
    }

store_prev:
    obj[4] = f_c;
    return ok != 0u ? 1u : 0u;
}

/* Stock fn_01e298c8: softfloat atan-like poly (tip softfloat). */
uint32_t fn_01e298c8(uint32_t x, uint32_t y, uint32_t mode)
{
    uint32_t absx = x & 0x7fffffffu;
    uint32_t xx = x;
    uint32_t yy = y;
    uint32_t x2;
    uint32_t x4;
    uint32_t p;
    uint32_t q;
    uint32_t x3;
    uint32_t acc;
    uint32_t t;
    const uint32_t thresh = 1059889472u;

    if (fn_01e2b57c(x) == 0) {
        if ((absx >> 23) <= 98u) {
            if (((mode + 1u) | absx) == 0u) {
                return fn_01e2b3c2(0x3f800000u, fn_01e2703a(x));
            }
            t = fn_01e2b3c2(3212836864u, xx);
            if (mode == 1u)
                return xx;
            return t;
        }
    }

    if (absx >= thresh) {
        if ((int32_t)x <= -1) {
            yy ^= 0x80000000u;
            xx ^= 0x80000000u;
        }
        t = fn_01e2baa6(1061752794u, xx);
        xx = fn_01e2ad0c(t, fn_01e2baa6(857874792u, yy));
        yy = 0u;
    }

    x2 = fn_01e2b95c(xx, xx);
    x4 = fn_01e2b95c(x2, x2);
    p = fn_01e2b95c(x4, 3080433247u);
    p = fn_01e2ad0c(p, 950268997u);
    p = fn_01e2b95c(x4, p);
    p = fn_01e2ad0c(p, 974792392u);
    p = fn_01e2b95c(x4, p);
    p = fn_01e2ad0c(p, 996894998u);
    p = fn_01e2b95c(x4, p);
    p = fn_01e2ad0c(p, 1018374052u);
    p = fn_01e2b95c(x4, p);
    p = fn_01e2ad0c(p, 1040746633u);

    q = fn_01e2b95c(x4, 936989572u);
    q = fn_01e2ad0c(q, 949338234u);
    q = fn_01e2b95c(x4, q);
    q = fn_01e2ad0c(q, 964769721u);
    q = fn_01e2b95c(x4, q);
    q = fn_01e2ad0c(q, 985587272u);
    q = fn_01e2b95c(x4, q);
    q = fn_01e2ad0c(q, 1007761183u);
    q = fn_01e2b95c(x4, q);
    q = fn_01e2ad0c(q, 1029508561u);
    q = fn_01e2b95c(x2, q);

    x3 = fn_01e2b95c(xx, x2);
    t = fn_01e2ad0c(p, q);
    t = fn_01e2b95c(x3, t);
    t = fn_01e2ad0c(yy, t);
    t = fn_01e2b95c(x2, t);
    t = fn_01e2ad0c(yy, t);
    t = fn_01e2ad0c(fn_01e2b95c(x3, 1051372203u), t);
    acc = fn_01e2ad0c(xx, t);

    if (absx >= thresh) {
        uint32_t mf = fn_01e2b602(mode);
        uint32_t sf = fn_01e2b602(1u - ((x >> 30) & 2u));
        uint32_t a2 = fn_01e2b95c(acc, acc);
        uint32_t u = fn_01e2b3c2(a2, fn_01e2ad0c(mf, acc));

        u = fn_01e2baa6(u, t);
        u = fn_01e2baa6(xx, u);
        u = fn_01e2b95c(u, 3221225472u);
        u = fn_01e2ad0c(mf, u);
        return fn_01e2b95c(sf, u);
    }

    if (mode == 1u)
        return acc;

    {
        uint32_t mask = 0xfffff000u;
        uint32_t lo = acc & mask;
        uint32_t d1 = fn_01e2baa6(lo, xx);
        uint32_t d2 = fn_01e2baa6(t, d1);
        uint32_t inv = fn_01e2b3c2(3212836864u, acc);
        uint32_t hi = inv & mask;
        uint32_t n = fn_01e2ad0c(fn_01e2b95c(lo, hi), 0x3f800000u);

        n = fn_01e2ad0c(n, fn_01e2b95c(hi, d2));
        n = fn_01e2b95c(inv, n);
        return fn_01e2ad0c(hi, n);
    }
}

/* Stock fn_01e17996: BLE float gate via tip 178dc + softfloat. */
uint32_t fn_01e17996(uint32_t *obj, uint32_t v)
{
    uint8_t *base = (uint8_t *)(void *)obj;
    uint8_t *r14 = base + 8;
    uint8_t *r11;
    uint8_t *ctx;
    uint32_t r10;
    uint32_t r7;
    uint32_t r6;
    uint32_t r8;
    uint32_t r9 = 0u;
    uint32_t ctr;
    uint32_t t;
    uint32_t t2;
    uint32_t t3;
    uint32_t t4;
    uint32_t t5;
    uint32_t t6;
    uint32_t t7;
    uint8_t *outp;
    uint16_t h16;
    uint16_t lim;
    uint8_t b8;
    uint8_t b10;
    uint8_t b14;
    uint8_t b15;

    r10 = fn_01e178dc((uint32_t *)(void *)(r14 + 44),
                      (uint32_t *)(void *)(r14 + 12),
                      (uint32_t *)(void *)(r14 + 28), v);
    ctx = (uint8_t *)(void *)*(volatile uint32_t *)(void *)(g_ram_3ab0 + 184);
    r11 = base + 136;
    lim = *(volatile uint16_t *)(void *)(ctx + 192);
    lim = (uint16_t)((uint32_t)lim << 2);
    h16 = *(volatile uint16_t *)(void *)(r11 + 16);
    if (h16 < lim) {
        *(volatile uint16_t *)(void *)(r11 + 16) = (uint16_t)(h16 + 1u);
        return 0u;
    }

    ctr = (uint32_t)*(volatile uint8_t *)(void *)(r11 + 11) + 1u;
    *(volatile uint8_t *)(void *)(r11 + 11) = (uint8_t)ctr;
    r7 = *(volatile uint32_t *)(void *)(r14 + 120);
    if (fn_01e2b092(r10, r7) >= 1) {
        *(volatile uint32_t *)(void *)(r14 + 120) = r10;
        r7 = r10;
    }
    r6 = *(volatile uint32_t *)(void *)(r14 + 116);
    if (!(fn_01e2b08e(r10, r6) > -1)) {
        *(volatile uint32_t *)(void *)(r14 + 116) = r10;
        r6 = r10;
    }
    r9 = 0u;
    if (fn_01e2b08e(r10, 0u) > -1)
        goto store_r10;
    r8 = *(volatile uint32_t *)(void *)(r14 + 0);
    if (fn_01e2b032(r8, 0u) < 0)
        goto store_r10;

    t = fn_01e2baa6(r7, r6);
    t = fn_01e2b95c(
        t, fn_01e2bd84(
               (uint32_t)*(volatile uint16_t *)(void *)(ctx + 236)));
    r9 = 1u;
    t = fn_01e2b3c2(
        t, fn_01e2bd84(r9 << *(volatile uint8_t *)(void *)(ctx + 238)));
    t = fn_01e2b95c(t, 1148846080u);
    *(volatile uint32_t *)(void *)(r14 + 124) = t;
    *(volatile uint32_t *)(void *)(r14 + 120) = 3472883712u;
    *(volatile uint32_t *)(void *)(r14 + 116) = 1325400064u;

    t2 = fn_01e2b3c2(0x3f800000u,
                     *(volatile uint32_t *)(void *)(ctx + 124));
    t3 = fn_01e2baa6(2147483648u, fn_01e2b95c(r10, t2));
    t4 = fn_01e2b3c2(t3, fn_01e2baa6(r8, r10));
    *(volatile uint32_t *)(void *)(r14 + 8) = t4;

    b14 = *(volatile uint8_t *)(void *)(r11 + 14);
    if (b14 == 0u) {
        *(volatile uint8_t *)(void *)(r11 + 14) = (uint8_t)r9;
        outp = r14 + 4;
        r9 = 0u;
        goto clear_b11;
    }

    t5 = fn_01e2b3c2(
        1114636288u,
        fn_01e2ad0c(*(volatile uint32_t *)(void *)(r14 + 4),
                    fn_01e2baa6(fn_01e2b95c(fn_01e2bd84((uint32_t)(uint8_t)ctr),
                                           t2),
                               t4)));
    outp = r14 + 4;
    b15 = *(volatile uint8_t *)(void *)(r11 + 15);
    if (b15 == 0u) {
        *(volatile uint8_t *)(void *)(r11 + 15) = 1u;
        r9 = 0u;
        goto clear_b11;
    }

    {
        uint16_t h4 = *(volatile uint16_t *)(void *)(r11 + 4);

        *(volatile uint16_t *)(void *)(r11 + 4) = (uint16_t)(h4 + 1u);
    }
    *(volatile uint8_t *)(void *)(r11 + 13) =
        (uint8_t)(*(volatile uint8_t *)(void *)(r11 + 13) + 1u);
    t6 = fn_01e2ad0c(*(volatile uint32_t *)(void *)(r14 + 100), t5);
    *(volatile uint32_t *)(void *)(r14 + 100) = t6;

    b8 = *(volatile uint8_t *)(void *)(r11 + 8);
    if (b8 <= 3u) {
        *(volatile uint8_t *)(void *)(r11 + 8) = (uint8_t)(b8 + 1u);
        *(volatile uint32_t *)(void *)(base + 92 + ((uint32_t)b8 << 2)) = t5;
    } else {
        b10 = *(volatile uint8_t *)(void *)(r11 + 10);
        {
            uint32_t *slot =
                (uint32_t *)(void *)(base + 92 + ((uint32_t)b10 << 2));

            t6 = fn_01e2baa6(t6, slot[0]);
            *(volatile uint32_t *)(void *)(r14 + 100) = t6;
            *(volatile uint8_t *)(void *)(r11 + 10) = (uint8_t)(b10 + 1u);
            slot[0] = t5;
            if (*(volatile uint8_t *)(void *)(r11 + 10) == 4u)
                *(volatile uint8_t *)(void *)(r11 + 10) = 0u;
        }
    }

    b8 = *(volatile uint8_t *)(void *)(r11 + 8);
    t7 = fn_01e2bd84((uint32_t)b8);
    {
        uint32_t mean = fn_01e2b3c2(
            *(volatile uint32_t *)(void *)(r14 + 100), t7);
        uint32_t var = 0u;
        uint32_t *p = (uint32_t *)(void *)(r14 + 84);
        uint32_t n = b8;

        *(volatile uint32_t *)(void *)(r14 + 104) = mean;
        *(volatile uint32_t *)(void *)(r14 + 108) = 0u;
        while (n != 0u) {
            uint32_t d = fn_01e2baa6(*p++, mean);

            d = fn_01e2b95c(d, d);
            var = fn_01e2ad0c(var, d);
            *(volatile uint32_t *)(void *)(r14 + 108) = var;
            n -= 1u;
        }
        var = fn_01e27410(fn_01e2b3c2(var, t7));
        *(volatile uint32_t *)(void *)(r14 + 108) = var;
        if (b8 > 1u) {
            if (fn_01e2b092(
                    var, *(volatile uint32_t *)(void *)(r14 + 112)) >= 1) {
                *(volatile uint16_t *)(void *)(r11 + 2) = 0u;
                *(volatile uint8_t *)(void *)(r11 + 12) = 0u;
                {
                    uint16_t h0 = *(volatile uint16_t *)(void *)(r11 + 0);

                    *(volatile uint16_t *)(void *)(r11 + 0) =
                        (uint16_t)(h0 + 1u);
                }
            } else {
                uint16_t h2 = *(volatile uint16_t *)(void *)(r11 + 2);

                *(volatile uint16_t *)(void *)(r11 + 2) = (uint16_t)(h2 + 1u);
                *(volatile uint16_t *)(void *)(r11 + 0) = 0u;
            }
        }
    }

clear_b11:
    *(volatile uint8_t *)(void *)(r11 + 11) = 0u;
    *(volatile uint32_t *)(void *)outp =
        *(volatile uint32_t *)(void *)(r14 + 8);

store_r10:
    *(volatile uint32_t *)(void *)(r14 + 0) = r10;
    return r9;
}

/* Stock fn_01e20cd4: scale key via asm 0cc0c → store float @g_ram_3ab0[+340]. */
uint32_t fn_01e20cd4(uint32_t key)
{
    uint8_t b;
    uint16_t h;
    uint32_t t;

    fn_01e0cc0c(key, 0u, &b);
    fn_01e0cc0c(key, 5u, &h);
    t = fn_01e2b95c(fn_01e2bd84((uint32_t)h), 1148846080u);
    t = fn_01e2b3c2(t, fn_01e2bd84(1u << b));
    *(volatile uint32_t *)(void *)(g_ram_3ab0 + 340) = t;
    return t;
}

/* Stock fn_01e26cc2: twin of 20cd4; also stores key @g_ram_3ab0[+336]; returns 0. */
uint32_t fn_01e26cc2(uint32_t key)
{
    uint8_t b;
    uint16_t h;
    uint32_t t;

    *(volatile uint32_t *)(void *)(g_ram_3ab0 + 336) = key;
    fn_01e0cc0c(key, 0u, &b);
    fn_01e0cc0c(key, 5u, &h);
    t = fn_01e2b95c(fn_01e2bd84((uint32_t)h), 1148846080u);
    t = fn_01e2b3c2(t, fn_01e2bd84(1u << b));
    *(volatile uint32_t *)(void *)(g_ram_3ab0 + 340) = t;
    return 0u;
}

/* Stock fn_01e1663c: clamp n vs float@g_ram_3ea0; store via asm 1651c. */
uint32_t fn_01e1663c(uint32_t n)
{
    uint32_t ret = 11u;
    uint16_t lim;
    uint32_t f;
    int32_t trunc_f;
    uint32_t pick;

    if (n == 0u)
        return ret;
    lim = *(volatile uint16_t *)(void *)(g_ram_3ea0 + 284);
    if (lim < (uint16_t)n)
        return ret;
    f = *(volatile uint32_t *)(void *)(g_ram_3ea0 + 268);
    trunc_f = fn_01e2bd22(fn_01e2b3c2(f, 1112014848u));
    pick = (uint32_t)trunc_f;
    if (!(pick > n))
        pick = n; /* stock: max(trunc, n) */
    if (lim < (uint16_t)trunc_f)
        pick = n;
    if (!(fn_01e2b57c(f) > 99))
        pick = n;
    fn_01e1651c(68u, (pick << 1) & 0xffffu);
    *(volatile uint16_t *)(void *)(g_ram_3ea0 + 286) = (uint16_t)pick;
    return 0u;
}

/* Stock fn_01e1ae8a: scale d via tip softfloat then asm 1ad62. */
uint32_t fn_01e1ae8a(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    uint32_t e = fn_01e2b3c2(fn_01e2bd84(d), 1114636288u);

    return fn_01e1ad62(a, b, 10u, c, e);
}

/* Stock fn_01e26fc8: softfloat range dispatch (leave 27d7a asm). */
uint32_t fn_01e26fc8(uint32_t x)
{
    uint32_t absx = x & 0x7fffffffu;
    uint32_t out[2];
    uint32_t cls;

    if (absx <= 1061752792u)
        return fn_01e29154(x, 0u);
    if (absx >= 2139095040u)
        return fn_01e2baa6(x, x);
    cls = fn_01e27d7a(x, out) & 3u;
    if (cls == 0u)
        return fn_01e29154(out[0], out[1]);
    if (cls == 2u)
        return fn_01e29154(out[0], out[1]) ^ 0x80000000u;
    if (cls == 1u)
        return fn_01e297e0(out[0], out[1], 1u) ^ 0x80000000u;
    return fn_01e297e0(out[0], out[1], 1u);
}

/* Stock fn_01e271b6: twin range dispatch (leave 27d7a asm). */
uint32_t fn_01e271b6(uint32_t x)
{
    uint32_t absx = x & 0x7fffffffu;
    uint32_t out[2];
    uint32_t cls;

    if (absx <= 1061752792u)
        return fn_01e297e0(x, 0u, 0u);
    if (absx >= 2139095040u)
        return fn_01e2baa6(x, x);
    cls = fn_01e27d7a(x, out) & 3u;
    if (cls == 0u)
        return fn_01e297e0(out[0], out[1], 1u);
    if (cls == 2u)
        return fn_01e297e0(out[0], out[1], 1u) ^ 0x80000000u;
    if (cls == 1u)
        return fn_01e29154(out[0], out[1]);
    return fn_01e29154(out[0], out[1]) ^ 0x80000000u;
}

/* Stock fn_01e2741c: softfloat log-like poly (all tip softfloat). */
uint32_t fn_01e2741c(uint32_t x)
{
    uint32_t r4 = x;
    uint32_t r5;
    uint32_t r6 = 0u;
    uint32_t r7;
    uint32_t r8;
    uint32_t r9;
    uint32_t r10;
    uint32_t r11;
    int32_t exp;
    uint32_t t;
    uint32_t u;
    uint32_t v;
    uint32_t w;

    if ((r4 & 2147483647u) == 0u) {
        r6 = 4286578688u;
        return r6;
    }
    if ((int32_t)r4 <= -1) {
        return fn_01e2b3c2(fn_01e2baa6(r4, r4), 0u);
    }
    if ((int32_t)r4 >= 2139095040) {
        return fn_01e2ad0c(r4, r4);
    }

    r5 = 8388607u;
    exp = -127;
    if (!((int32_t)r4 > (int32_t)r5)) {
        r4 = fn_01e2b95c(r4, 1275068416u);
        exp = -152;
    }
    exp += (int32_t)(r4 >> 23);
    r5 &= r4;
    t = 4913952u + r5;
    r10 = (uint32_t)(exp + (int32_t)(t >> 23));
    u = ((t & 8388608u) | r5) ^ 1065353216u;
    r11 = fn_01e2ad0c(u, 3212836864u);
    if (((r4 + 15u) & 8388592u) <= 15u) {
        r6 = 0u;
        if (fn_01e2b090(r11, 0u) != 0) {
            /* .L_01e275f6 */
            v = fn_01e2b95c(r11, r11);
            w = fn_01e2ad0c(fn_01e2b95c(r11, 3198855851u), 1056964608u);
            v = fn_01e2b95c(v, w);
            if (r10 == 0u)
                return fn_01e2baa6(r11, v);
            {
                uint32_t e = fn_01e2b602(r10);

                r7 = fn_01e2b95c(e, 1060204928u);
                w = fn_01e2ad0c(v, fn_01e2b95c(e, 3071801297u));
                return fn_01e2baa6(r7, fn_01e2baa6(w, r11));
            }
        }
        if (r10 == 0u)
            return r6;
        r7 = fn_01e2b602(r10);
        v = fn_01e2b95c(r7, 1060204928u);
        w = fn_01e2b95c(r7, 924317649u);
        return fn_01e2ad0c(v, w);
    }

    /* .L_01e274da poly */
    r8 = fn_01e2b3c2(r11, fn_01e2ad0c(r11, 1073741824u));
    r7 = fn_01e2b95c(r8, r8);
    r6 = fn_01e2b95c(r7, r7);
    u = fn_01e2b95c(r6, 1042075727u);
    u = fn_01e2ad0c(u, 1046711849u);
    u = fn_01e2b95c(r6, u);
    u = fn_01e2ad0c(u, 1053609165u);
    u = fn_01e2b95c(r6, u);
    v = u;
    u = fn_01e2b95c(r6, 1041729687u);
    u = fn_01e2ad0c(u, 1044001573u);
    u = fn_01e2b95c(r6, u);
    u = fn_01e2ad0c(u, 1049774373u);
    u = fn_01e2b95c(r6, u);
    u = fn_01e2ad0c(u, 1059760811u);
    u = fn_01e2b95c(r7, u);
    r9 = fn_01e2ad0c(v, u);

    t = (3523208u - r5) | (4291779632u + r5);
    r7 = fn_01e2b602(r10);
    if ((int32_t)t < 1) {
        /* .L_01e27656 */
        if (r10 == 0u) {
            w = fn_01e2b95c(r8, fn_01e2baa6(r11, r9));
            return fn_01e2baa6(r11, w);
        }
        v = fn_01e2b95c(r7, 1060204928u);
        w = fn_01e2b95c(r8, fn_01e2baa6(r11, r9));
        w = fn_01e2ad0c(w, fn_01e2b95c(r7, 3071801297u));
        return fn_01e2baa6(v, fn_01e2baa6(w, r11));
    }

    /* r6/v = (0.5*r11)*r11 */
    v = fn_01e2b95c(fn_01e2b95c(r11, 1056964608u), r11);
    if (r10 == 0u) {
        /* .L_01e27698 */
        w = fn_01e2baa6(v, fn_01e2b95c(r8, fn_01e2ad0c(v, r9)));
        return fn_01e2baa6(r11, w);
    }
    u = fn_01e2b95c(r7, 1060204928u);
    w = fn_01e2b95c(r8, fn_01e2ad0c(v, r9));
    w = fn_01e2ad0c(fn_01e2b95c(r7, 924317649u), w);
    w = fn_01e2baa6(v, w);
    w = fn_01e2baa6(w, r11);
    return fn_01e2baa6(u, w);
}

uint32_t fn_01e27408(uint32_t x) __attribute__((alias("fn_01e2741c")));

/* Stock fn_01e0cc2a: index→g_ram_3654 slot, then leave-asm 0cc0c. */
void fn_01e0cc2a(uint32_t idx, uint32_t mode, void *out)
{
    uint8_t *slot;

    if (idx > 15u)
        return;
    slot = g_ram_3654 + idx * 36u;
    if (slot[32] == 0u)
        return;
    fn_01e0cc0c((uint32_t)(uintptr_t)slot, mode, out);
}

/* Stock fn_01e2703e: tip 27408 then divide by const (inline tail goto 2b3c2). */
uint32_t fn_01e2703e(uint32_t x)
{
    return fn_01e2b3c2(fn_01e27408(x), 1060205080u);
}

/* Stock fn_01e24da6: IMU sleep SpO2 window gate via leave-asm 1ad62. */
void fn_01e24da6(void)
{
    uint32_t obj = *(volatile uint32_t *)(void *)(g_ram_3ab0 + 300);
    uint8_t *flag;
    int16_t h;
    uint32_t *vt;
    uint32_t a164;
    uint32_t arg;

    flag = (uint8_t *)(uintptr_t)(obj + 228u);
    h = *(volatile int16_t *)(uintptr_t)(obj + 168u);
    if (flag[1] != 0u) {
        /* stock: ifs (h > 129) → early out */
        if (h > 129)
            return;
        flag[1] = 0u;
        vt = (uint32_t *)(uintptr_t)(*(volatile uint32_t *)(uintptr_t)(obj + 4u));
        a164 = *(volatile uint32_t *)(uintptr_t)(obj + 164u);
        arg = vt[1];
        (void)fn_01e1ad62(obj + 8u, 1u, 5u, a164, arg);
        obj = *(volatile uint32_t *)(void *)(g_ram_3ab0 + 300);
        vt = (uint32_t *)(uintptr_t)(*(volatile uint32_t *)(uintptr_t)(obj + 4u));
        a164 = *(volatile uint32_t *)(uintptr_t)(obj + 164u);
        arg = vt[0];
    } else {
        /* stock: ifs (h < 141) → early out */
        if (h < 141)
            return;
        flag[1] = 1u;
        vt = (uint32_t *)(uintptr_t)(*(volatile uint32_t *)(uintptr_t)(obj + 4u));
        a164 = *(volatile uint32_t *)(uintptr_t)(obj + 164u);
        arg = vt[3];
        (void)fn_01e1ad62(obj + 8u, 1u, 5u, a164, arg);
        obj = *(volatile uint32_t *)(void *)(g_ram_3ab0 + 300);
        vt = (uint32_t *)(uintptr_t)(*(volatile uint32_t *)(uintptr_t)(obj + 4u));
        a164 = *(volatile uint32_t *)(uintptr_t)(obj + 164u);
        arg = vt[2];
    }
    (void)fn_01e1ad62(obj + 68u, 0u, 5u, a164, arg);
}

/* Stock fn_01e2babe: unsigned 64-bit divmod (libgcc softfloat helper).
 * Gate asm/reloc/10_text1_tu10.S:3. Dual-return quot in r0:r1 via tk5_u32x2;
 * optional rem[0]/rem[1]. No uint64_t/libgcc. */
static uint32_t tip_clz32(uint32_t x)
{
    return x ? (uint32_t)__builtin_clz(x) : 32u;
}

static uint32_t tip_ctz_pow2(uint32_t d)
{
    return 32u - tip_clz32((d - 1u) & ~d);
}

static tk5_u32x2 tip_u32x2(uint32_t lo, uint32_t hi)
{
    return ((uint64_t)hi << 32) | (uint64_t)lo;
}

static uint32_t tip_lo(tk5_u32x2 v)
{
    return (uint32_t)v;
}

static uint32_t tip_hi(tk5_u32x2 v)
{
    return (uint32_t)(v >> 32);
}

static void tip_store_rem(uint32_t *rem, uint32_t lo, uint32_t hi)
{
    if (rem) {
        rem[0] = lo;
        rem[1] = hi;
    }
}

tk5_u32x2 fn_01e2babe(uint32_t n_lo, uint32_t n_hi,
                      uint32_t d_lo, uint32_t d_hi,
                      uint32_t *rem)
{
    uint32_t q_lo;
    uint32_t q_hi;
    uint32_t r_lo;
    uint32_t r_hi;
    uint32_t sr;
    uint32_t sh;
    uint32_t carry;
    uint32_t sr0;

    if (n_hi == 0u) {
        if (d_hi == 0u) {
            if (d_lo == 0u) {
                tip_store_rem(rem, 0u, 0u);
                return tip_u32x2(0u, 0u);
            }
            tip_store_rem(rem, n_lo % d_lo, 0u);
            return tip_u32x2(n_lo / d_lo, 0u);
        }
        tip_store_rem(rem, n_lo, 0u);
        return tip_u32x2(0u, 0u);
    }

    if (d_lo == 0u) {
        if (d_hi == 0u) {
            tip_store_rem(rem, 0u, 0u);
            return tip_u32x2(0u, 0u);
        }
        if (n_lo == 0u) {
            tip_store_rem(rem, 0u, n_hi % d_hi);
            return tip_u32x2(n_hi / d_hi, 0u);
        }
        if ((d_hi & (d_hi - 1u)) == 0u) {
            tip_store_rem(rem, n_lo, n_hi & (d_hi - 1u));
            return tip_u32x2(n_hi >> tip_ctz_pow2(d_hi), 0u);
        }
        sr0 = tip_clz32(d_hi) - tip_clz32(n_hi);
        if ((int32_t)sr0 >= 31) {
            tip_store_rem(rem, n_lo, n_hi);
            return tip_u32x2(0u, 0u);
        }
        sr = sr0 + 1u;
        sh = 32u - sr;
        q_lo = 0u;
        q_hi = n_lo << sh;
        r_hi = n_hi >> sr;
        r_lo = (n_hi << sh) | (n_lo >> sr);
    } else if (d_hi == 0u) {
        if ((d_lo & (d_lo - 1u)) == 0u) {
            tip_store_rem(rem, n_lo & (d_lo - 1u), 0u);
            if (d_lo == 1u)
                return tip_u32x2(n_lo, n_hi);
            sr = tip_ctz_pow2(d_lo);
            sh = 32u - sr;
            q_hi = n_hi >> sr;
            q_lo = (n_hi << sh) | (n_lo >> sr);
            return tip_u32x2(q_lo, q_hi);
        }
        sr = 1u + 32u + tip_clz32(d_lo) - tip_clz32(n_hi);
        if (sr == 32u) {
            q_lo = 0u;
            q_hi = n_lo;
            r_hi = 0u;
            r_lo = n_hi;
        } else if (sr < 32u) {
            sh = 32u - sr;
            q_lo = 0u;
            q_hi = n_lo << sh;
            r_hi = n_hi >> sr;
            r_lo = (n_hi << sh) | (n_lo >> sr);
        } else {
            sh = 64u - sr;
            q_lo = n_lo << sh;
            q_hi = (n_hi << sh) | (n_lo >> (sr - 32u));
            r_hi = 0u;
            r_lo = n_hi >> (sr - 32u);
        }
    } else {
        sr0 = tip_clz32(d_hi) - tip_clz32(n_hi);
        if ((int32_t)sr0 >= 32) {
            tip_store_rem(rem, n_lo, n_hi);
            return tip_u32x2(0u, 0u);
        }
        sr = sr0 + 1u;
        q_lo = 0u;
        if (sr == 32u) {
            q_hi = n_lo;
            r_hi = 0u;
            r_lo = n_hi;
        } else {
            sh = 32u - sr;
            q_hi = n_lo << sh;
            r_hi = n_hi >> sr;
            r_lo = (n_hi << sh) | (n_lo >> sr);
        }
    }

    carry = 0u;
    while (sr > 0u) {
        uint32_t new_r_hi = (r_hi << 1) | (r_lo >> 31);
        uint32_t new_r_lo = (r_lo << 1) | (q_hi >> 31);
        uint32_t new_q_hi = (q_hi << 1) | (q_lo >> 31);
        uint32_t new_q_lo = (q_lo << 1) | carry;
        uint32_t d1_lo = d_lo - 1u;
        uint32_t d1_hi = d_hi - (d_lo == 0u ? 1u : 0u);
        uint32_t sub_borrow = d1_lo < new_r_lo ? 1u : 0u;
        uint32_t sub_hi = d1_hi - new_r_hi - sub_borrow;
        uint32_t s = sub_hi >> 31;
        uint32_t sub_d_lo = s ? d_lo : 0u;
        uint32_t sub_d_hi = s ? d_hi : 0u;
        uint32_t rb = new_r_lo < sub_d_lo ? 1u : 0u;

        r_lo = new_r_lo - sub_d_lo;
        r_hi = new_r_hi - sub_d_hi - rb;
        q_lo = new_q_lo;
        q_hi = new_q_hi;
        carry = s;
        sr -= 1u;
    }

    {
        uint32_t out_lo = (q_lo << 1) | carry;
        uint32_t out_hi = (q_hi << 1) | (q_lo >> 31);

        tip_store_rem(rem, r_lo, r_hi);
        return tip_u32x2(out_lo, out_hi);
    }
}

/* Stock fn_01e2bcb6: rem pair via tip 2babe (gate tu11.S:3). Leave 2baae asm
 * (inbound goto 12ef8 → abs-addr 12f1a/12fba chain). */
tk5_u32x2 fn_01e2bcb6(uint32_t n_lo, uint32_t n_hi, uint32_t d_lo, uint32_t d_hi)
{
    uint32_t rem[2];

    (void)fn_01e2babe(n_lo, n_hi, d_lo, d_hi, rem);
    return tip_u32x2(rem[0], rem[1]);
}

/* Stock fn_01e12fe8: ceil(cross_mul([g_ram_7020+800],0,arg,0) / 1e6).
 * Gate tu00.S:34416. One tip 2babe = stock 2bcb6 rem + 2baae quot. */
uint32_t fn_01e12fe8(uint32_t arg)
{
    uint32_t lo;
    uint32_t hi;
    uint32_t rem[2];
    tk5_u32x2 q;
    uint32_t slot = *(volatile uint32_t *)(void *)(g_ram_7020 + 800);

    tk5_cross_mul_dual(slot, 0u, arg, 0u, &lo, &hi);
    q = fn_01e2babe(lo, hi, 1000000u, 0u, rem);
    return tip_lo(q) + (((rem[0] | rem[1]) != 0u) ? 1u : 0u);
}

/* Stock fn_01e2fc0a: type-14 pkt build then leave 2fbce (gate tu12.S:38). */
void fn_01e2fc0a(uint32_t b0, uint32_t u16, uint32_t b4, void *obj6)
{
    uint8_t pkt[16];

    pkt[0] = (uint8_t)b0;
    pkt[1] = 14u;
    fn_01e2c5c6(pkt, 2u, u16);
    pkt[4] = (uint8_t)b4;
    fn_01e2e9bc(obj6, pkt + 5);
    fn_01e2fbce(pkt, 16u);
}

/* Stock fn_01e2ffd0: 2fc0a + LE u32 at +11 then leave 2fbce (gate tu12.S:516). */
void fn_01e2ffd0(uint32_t b0, uint32_t u16, uint32_t b4, void *obj6, uint32_t word11)
{
    uint8_t pkt[16];

    pkt[0] = (uint8_t)b0;
    pkt[1] = 14u;
    fn_01e2c5c6(pkt, 2u, u16);
    pkt[4] = (uint8_t)b4;
    fn_01e2e9bc(obj6, pkt + 5);
    fn_01e2c590(pkt, 11u, word11);
    fn_01e2fbce(pkt, 16u);
}

/* Stock fn_01e3000a: *g_ram_1104 state demux → tip 2fc0a/2ffd0 (gate tu12.S:546).
 * Asm uses tbb; tip C is an equivalent switch (no emb .byte table). */
void fn_01e3000a(uint8_t *pkt)
{
    uint8_t *obj = *(uint8_t *volatile *)(void *)g_ram_1104;
    uint32_t st = *(volatile uint32_t *)(void *)(obj + 28);
    uint32_t b5;
    uint32_t h0;
    uint32_t b2;
    uint32_t word;

    obj[21] = 0u;
    if (st > 4u)
        return;

    switch (st) {
    case 0u:
        obj[21] = 1u;
        fn_01e2fc0a(208u,
                    (uint32_t)pkt[6] | ((uint32_t)pkt[7] << 8),
                    pkt[5], pkt + 6);
        break;
    case 1u:
    case 2u:
        b5 = pkt[5];
        b2 = pkt[2];
        h0 = (uint32_t)pkt[0] | ((uint32_t)pkt[1] << 8);
        if ((st == 1u && b2 != 0u) || (st == 2u && b2 == 0u)) {
            obj[21] = 1u;
            fn_01e2fc0a(212u, h0, b5, pkt + 6);
        } else {
            word = fn_01e2eaf0(obj + 32, 12u);
            fn_01e2ffd0(210u, h0, b5, pkt + 6, word);
        }
        break;
    case 3u:
        obj[21] = 1u;
        fn_01e2fc0a(212u,
                    (uint32_t)pkt[6] | ((uint32_t)pkt[7] << 8),
                    pkt[5], pkt + 6);
        break;
    case 4u:
        obj[21] = 1u;
        word = fn_01e2eaf0(obj + 32, 12u);
        fn_01e2ffd0(214u,
                    (uint32_t)pkt[6] | ((uint32_t)pkt[7] << 8),
                    pkt[5], pkt + 6, word);
        break;
    default:
        break;
    }
}

/* Stock fn_01e2ae76: 64-bit ashldi (soft tk5_fatfs_pair_ieee76). Gate tu04.S:3.
 * Dual-out via tk5_u32x2 (r0/r1). Soft .set name preserved as alias. */
tk5_u32x2 fn_01e2ae76(uint32_t lo, uint32_t hi, uint32_t count)
{
    uint32_t r0 = lo;
    uint32_t r1 = hi;

    if ((count & 32u) != 0u) {
        r1 = r0 << (count - 32u);
        r0 = 0u;
    } else if (count != 0u) {
        uint32_t t = 32u - count;

        r1 = (r1 << count) | (r0 >> t);
        r0 <<= count;
    }
    return tip_u32x2(r0, r1);
}

tk5_u32x2 tk5_fatfs_pair_ieee76(uint32_t lo, uint32_t hi, uint32_t count)
    __attribute__((alias("fn_01e2ae76")));

/* Stock fn_01e2b662: 64-bit lshrdi (soft tk5_fatfs_u64_shr). Gate tu06.S:3. */
tk5_u32x2 fn_01e2b662(uint32_t lo, uint32_t hi, uint32_t count)
{
    uint32_t r0 = lo;
    uint32_t r1 = hi;

    if ((count & 32u) != 0u) {
        r0 = r1 >> (count - 32u);
        r1 = 0u;
    } else if (count != 0u) {
        uint32_t t = 32u - count;

        r0 = (r0 >> count) | (r1 << t);
        r1 >>= count;
    }
    return tip_u32x2(r0, r1);
}

/* Stock fn_01e2acd4: obj renorm12 via tip 2acfc + 2ae76 (gate tu03.S:429). */
uint32_t fn_01e2acd4(uint32_t *obj)
{
    uint32_t a = obj[0];
    uint32_t b = obj[1];
    uint32_t n = fn_01e2acfc(a, b);
    tk5_u32x2 sh = fn_01e2ae76(a, b, n - 11u);

    obj[1] = tip_hi(sh);
    obj[0] = tip_lo(sh);
    return 12u - n;
}

/* Stock fn_01e2b396 / fn_01e2b8fa: same renorm12 with inlined clz ≡ tip 2acfc.
 * Gates tu05.S:315 / tu07.S:264. Soft names clz_normalize / clz_normalize_b. */
uint32_t fn_01e2b396(uint32_t *obj) __attribute__((alias("fn_01e2acd4")));
uint32_t fn_01e2b8fa(uint32_t *obj) __attribute__((alias("fn_01e2acd4")));
uint32_t tk5_fatfs_clz_normalize(uint32_t *obj)
    __attribute__((alias("fn_01e2acd4")));
uint32_t tk5_fatfs_clz_normalize_b(uint32_t *obj)
    __attribute__((alias("fn_01e2acd4")));

/* Stock fn_01e2bd7e: zero pair epilogue (gate tu11.S:109). Same-TU with 2bd58. */
tk5_u32x2 fn_01e2bd7e(void)
{
    return tip_u32x2(0u, 0u);
}

/* Stock fn_01e2bd58: u32→IEEE64 mant/exp pair via tip 2ae76 (gate tu11.S:89).
 * Soft tk5_fatfs_u32_to_ieee_hi; zero path ≡ 2bd7e. */
tk5_u32x2 fn_01e2bd58(uint32_t v)
{
    uint32_t nz;
    uint32_t msb;
    uint32_t lo;
    uint32_t hi;
    tk5_u32x2 sh;

    if (v == 0u)
        return fn_01e2bd7e();
    nz = tip_clz32(v);
    msb = nz ^ 31u;
    sh = fn_01e2ae76(v, 0u, 52u - msb);
    lo = tip_lo(sh);
    hi = tip_hi(sh);
    hi ^= 1048576u;
    hi += msb << 20;
    hi += 0x3FF00000u;
    return tip_u32x2(lo, hi);
}

/* Stock fn_01e2b5fc: zero pair epilogue (gate tu05.S:588). Same-TU with 2b5c8. */
tk5_u32x2 fn_01e2b5fc(void)
{
    return tip_u32x2(0u, 0u);
}

/* Stock fn_01e2b5c8: signed i32→IEEE64 pair via tip 2ae76 (gate tu05.S:562).
 * Soft tk5_fatfs_i32_to_ieee64; zero path ≡ 2b5fc. */
tk5_u32x2 fn_01e2b5c8(int32_t v)
{
    uint32_t r4 = (uint32_t)v;
    uint32_t sign;
    uint32_t absv;
    uint32_t nz;
    uint32_t msb;
    uint32_t lo;
    uint32_t hi;
    tk5_u32x2 sh;

    if (r4 == 0u)
        return fn_01e2b5fc();
    sign = (uint32_t)((int32_t)r4 >> 31);
    absv = (r4 + sign) ^ sign;
    nz = tip_clz32(absv);
    msb = nz ^ 31u;
    sh = fn_01e2ae76(absv, 0u, 52u - msb);
    lo = tip_lo(sh);
    hi = tip_hi(sh);
    hi ^= 1048576u;
    hi += msb << 20;
    hi += 0x3FF00000u;
    hi |= r4 & 0x80000000u;
    return tip_u32x2(lo, hi);
}

/* Stock fn_01e2bcca: float32→IEEE64 pair via tip 2ae76 (gate tu11.S:19). */
tk5_u32x2 fn_01e2bcca(uint32_t f32)
{
    uint32_t absv = f32 & 2147483647u;
    uint32_t sign = f32 & 2147483648u;
    uint32_t exp_chk = (absv - 8388608u) >> 24;
    uint32_t lo;
    uint32_t hi;
    uint32_t nz;
    tk5_u32x2 sh;

    if (exp_chk > 126u) {
        if (absv < 2139095040u) {
            if (absv == 0u) {
                lo = 0u;
                hi = 0u;
            } else {
                nz = tip_clz32(absv);
                sh = fn_01e2ae76(absv, 0u, nz + 21u);
                lo = tip_lo(sh);
                hi = (tip_hi(sh) ^ 1048576u) | ((905u - nz) << 20);
            }
        } else {
            lo = f32 << 29;
            hi = (f32 >> 3) | 2146435072u;
        }
    } else {
        lo = absv << 29;
        hi = (absv >> 3) + 939524096u;
    }
    hi |= sign;
    return tip_u32x2(lo, hi);
}

/* Stock fn_01e2b538: IEEE64→i32 via tip 2b662 + 2b926 (gate tu05.S:494). */
int32_t fn_01e2b538(uint32_t lo, uint32_t hi)
{
    uint32_t exp = (hi >> 20) & 0x7FFu;
    int32_t adj = (int32_t)exp - 1023;
    uint32_t mant_hi;
    uint32_t sign;
    tk5_u32x2 sh;

    if (adj < 0)
        return 0;
    if (adj >= 32) {
        if ((int32_t)hi < 0)
            return (int32_t)2147483648u;
        return 2147483647;
    }
    mant_hi = (hi & 1048575u) | 1048576u;
    sh = fn_01e2b662(lo, mant_hi, (uint32_t)(52 - adj));
    sign = (uint32_t)((int32_t)hi >> 31);
    return (int32_t)tip_lo(fn_01e2b926(tip_lo(sh), tip_hi(sh), sign | 1u, sign));
}

/* Stock fn_01e2bdd8: IEEE64→IEEE32 via tip 2b662/2ae76 (gate tu11.S:162). */
static uint32_t tip_insert(uint32_t dst, uint32_t src, unsigned p, unsigned l)
{
    uint32_t mask = ((1u << l) - 1u) << p;

    return (dst & ~mask) | ((src & ((1u << l) - 1u)) << p);
}

uint32_t fn_01e2bdd8(uint32_t lo, uint32_t hi)
{
    uint32_t r4 = hi;
    uint32_t r1 = r4 & 2147483647u;
    uint32_t r2 = 3088056320u + r1;
    uint32_t r3 = 3354394624u + r1;
    uint32_t r5 = lo;
    uint32_t r0;
    uint32_t r6;
    uint32_t r7;
    uint32_t r8;
    uint32_t r9;
    tk5_u32x2 sh;

    if (r3 < r2) {
        r0 = r5 >> 29;
        r1 = r5 & 536870911u;
        r2 = 268435457u;
        r0 = tip_insert(r0, r4, 3u, 29u);
        if (r1 < r2) {
            r1 ^= 268435456u;
            r6 = r0 + 1073741824u;
            if (r1 == 0u) {
                r0 = r6 & 1u;
                r6 += r0;
            }
        } else {
            r1 = r2 + 805306368u;
            r6 = r0 + r1;
        }
    } else {
        r3 = 1u;
        r2 = (r5 == 0u) ? 1u : 0u;
        r0 = r1 >> 20;
        if (r0 >= 2047u)
            r3 = 0u;
        r6 = 2146435072u;
        if (r1 != r6)
            r2 = r3;
        if (r2 == 0u) {
            r0 = r5 >> 29;
            r0 = tip_insert(r0, r4, 3u, 29u);
            r0 &= 4194303u;
            r6 = r0 | 2143289344u;
        } else {
            r6 = 2139095040u;
            if (r0 <= 1150u) {
                r7 = 896u - r0;
                r6 = 0u;
                if ((int32_t)r7 <= 51) {
                    r9 = (r4 & 1048575u) | 1048576u;
                    sh = fn_01e2b662(r5, r9, r7 + 1u);
                    r8 = tip_lo(sh);
                    r6 = tip_insert(tip_lo(sh) >> 29, tip_hi(sh), 3u, 29u);
                    sh = fn_01e2ae76(r5, r9, 63u - r7);
                    r0 = ((tip_hi(sh) | tip_lo(sh)) != 0u) ? 1u : 0u;
                    r0 = (r0 | r8) & 536870911u;
                    if (r0 < 268435457u) {
                        r0 ^= 268435456u;
                        if (r0 == 0u) {
                            r0 = r6 & 1u;
                            r6 += r0;
                        }
                    } else {
                        r6 += 1u;
                    }
                }
            }
        }
    }
    return (r4 & 2147483648u) | r6;
}

/* Stock fn_01e26f3a: IEEE64 fabs (gate tu00.S:67399). */
tk5_u32x2 fn_01e26f3a(uint32_t lo, uint32_t hi)
{
    return tip_u32x2(lo, hi & 2147483647u);
}

/* Stock fn_01e2a88e: IEEE64 +qNaN (gate tu02.S:5115). */
tk5_u32x2 fn_01e2a88e(void)
{
    return tip_u32x2(0u, 2146959360u);
}

/* Stock fn_01e2a972: IEEE64 copysign(x, y) (gate tu03.S:3). */
tk5_u32x2 fn_01e2a972(uint32_t x_lo, uint32_t x_hi, uint32_t y_lo, uint32_t y_hi)
{
    (void)y_lo;
    return tip_u32x2(x_lo, (x_hi & 2147483647u) | (y_hi & 2147483648u));
}

/* Stock fn_01e2ba9e: IEEE64 sub(a, b) via asm add fn_01e2a9fe (gate tu09.S:132). */
extern tk5_u32x2 fn_01e2a9fe(uint32_t a_lo, uint32_t a_hi, uint32_t b_lo, uint32_t b_hi);

tk5_u32x2 fn_01e2ba9e(uint32_t a_lo, uint32_t a_hi, uint32_t b_lo, uint32_t b_hi)
{
    return fn_01e2a9fe(a_lo, a_hi, b_lo, b_hi ^ 2147483648u);
}

/* Stock fn_01e33c9e + epilogue fn_01e33cc2 (gates tu14.S:3, :21). */
int32_t fn_01e33cc2(void)
{
    return -12;
}

int32_t fn_01e33c9e(void)
{
    void *p = fn_01e32b3a(292u);

    *(void **)(void *)(g_ram_0a48 + 16) = p;
    if (!p)
        return -12;
    fn_01e33b00(p, (uint32_t)(uintptr_t)((uint8_t *)p + 36), 256u);
    return 0;
}

/* Stock fn_01e2fc3c: build 19B FatFS pkt via leave 2f6e2 + tip 2c5c6/2e9bc -> 2fbce
 * (gate tu12.S:65). */
void fn_01e2fc3c(uint32_t b0, uint32_t u16, uint32_t b4, void *obj6, uint32_t idx)
{
    uint32_t addr_type;
    uint8_t addr6[6];
    uint8_t pkt[19];

    fn_01e2f6e2((int32_t)idx, &addr_type, addr6, (void *)0);
    pkt[0] = (uint8_t)b0;
    pkt[1] = 17u;
    fn_01e2c5c6(pkt, 2u, u16);
    pkt[4] = (uint8_t)b4;
    fn_01e2e9bc(obj6, pkt + 5);
    pkt[11] = (uint8_t)addr_type;
    fn_01e2e9bc(addr6, pkt + 12);
    pkt[18] = (uint8_t)idx;
    fn_01e2fbce(pkt, 19u);
}

/* Stock fn_01e19e6c + epilogue fn_01e19e96: stride-16 -> stride-8 pair copy
 * (gates tu00.S:46795, :46822). */
uint32_t fn_01e19e96(void)
{
    return 420029957u;
}

uint32_t fn_01e19e6c(const uint32_t *src, int32_t n, uint32_t *dst)
{
    if (!src)
        return 371202048u;
    if (n < 1)
        return 420029957u;
    if (dst) {
        while (n != 0) {
            dst[1] = src[1];
            dst[0] = src[0];
            dst += 2;
            src += 4;
            n -= 1;
        }
    }
    return 0u;
}

/* Stock fn_01e35c3a + epilogue fn_01e35c6c: wildcard ('*'/'?') byte-walk cmp
 * (gates tu16.S:1847, :1875). */
uint32_t fn_01e35c6c(void)
{
    return 0u;
}

uint32_t fn_01e35c3a(const uint8_t *a, const uint8_t *b)
{
    uint32_t i = 0u;

    for (;;) {
        uint8_t ca = a[i];
        uint8_t cb = b[i];

        if (ca == 0u) {
            if (cb == 0u)
                return 0u;
            return i + 1u;
        }
        if (cb == 0u)
            return i + 1u;
        if (ca != 42u && ca != 63u && cb != 42u && ca != cb && cb != 63u)
            return i + 1u;
        i += 1u;
        if (i == 0xFFFFFFFFu)
            return 0u;
    }
}

/* Stock fn_01e2fc96: head1104 state transition + notify via tip 2fc3c/2fc0a
 * (gate tu12.S:108). */
void fn_01e2fc96(uint32_t status)
{
    uint8_t *head = *(uint8_t **)(void *)g_ram_1104;
    uint8_t *slot = head + 340;
    uint8_t *obj = *(uint8_t **)(void *)(slot + 16);
    uint32_t mode = *(uint32_t *)(void *)(slot + 20);
    uint32_t idx = *(uint32_t *)(void *)(slot + 0);
    uint32_t u16 = 0u;

    *(uint32_t *)(void *)(slot + 20) = 0u;
    *(uint32_t *)(void *)(slot + 16) = 0u;
    *(uint32_t *)(void *)(slot + 0) = 0xFFFFFFFFu;
    if (mode == 2u) {
        u16 = *(uint16_t *)(void *)(obj + 0);
        if (status == 1u) {
            *(uint32_t *)(void *)(obj + 16) = 4u;
            if (obj[2] != 0u) {
                if (*(uint32_t *)(void *)(obj + 12) == 38u)
                    *(uint32_t *)(void *)(obj + 12) = 39u;
            } else if (obj[4] != 0u || obj[3] != 0u) {
                obj[3] = 0u;
                obj[4] = 0u;
                *(uint32_t *)(void *)(obj + 12) = 56u;
            }
        } else if (status == 0u) {
            *(uint32_t *)(void *)(obj + 16) = 3u;
            *(uint32_t *)(void *)(obj + 48) = idx;
            if (obj[2] != 0u) {
                if (*(uint32_t *)(void *)(obj + 12) == 38u)
                    *(uint32_t *)(void *)(obj + 12) = 37u;
            } else if (obj[4] != 0u || obj[3] != 0u) {
                uint8_t key16[16];
                int32_t i;
                uint32_t st = 56u;

                obj[3] = 0u;
                obj[4] = 0u;
                fn_01e2f742((int32_t)idx, (void *)0, (void *)0, key16,
                            (void *)0, (void *)0, (void *)0);
                for (i = 0; i <= 15; i++) {
                    if (key16[i] != 0u) {
                        st = 53u;
                        break;
                    }
                }
                *(uint32_t *)(void *)(obj + 12) = st;
            }
        }
    }
    if (status == 1u) {
        head = *(uint8_t **)(void *)g_ram_1104;
        fn_01e2fc0a(217u, u16, head[348], head + 349);
    } else if (status == 0u) {
        head = *(uint8_t **)(void *)g_ram_1104;
        fn_01e2fc3c(218u, u16, head[348], head + 349, idx & 0xFFFFu);
    }
}

/* Stock fn_01e2fd74 / tk5_fatfs_pkt_sp_fill14: build 16B FatFS pkt -> 2fbce
 * (gate tu12.S:212). */
void fn_01e2fd74(uint32_t u16, uint32_t b4, void *obj6, uint32_t w11)
{
    uint8_t pkt[16];

    pkt[0] = 223u;
    pkt[1] = 14u;
    fn_01e2c5c6(pkt, 2u, u16);
    pkt[4] = (uint8_t)b4;
    fn_01e2e9bc(obj6, pkt + 5);
    fn_01e2c590(pkt, 11u, w11);
    fn_01e2fbce(pkt, 16u);
}

void tk5_fatfs_pkt_sp_fill14(uint32_t u16, uint32_t b4, void *obj6, uint32_t w11)
    __attribute__((alias("fn_01e2fd74")));

/* Stock fn_01e2b8cc: internal subnormal block folded into fn_01e2b68a (gate tu07.S:239). */
void fn_01e2b8cc(void) {}

/* Stock fn_01e2b68a: IEEE64 multiply (__muldf3) via tipped 2b926/2ae76/2b662/2acd4
 * (gate tu07.S:3; dissolves whole 10_text1_tu07.S). */
tk5_u32x2 fn_01e2b68a(uint32_t a_lo, uint32_t a_hi, uint32_t b_lo, uint32_t b_hi)
{
    uint32_t a_frac_lo = a_lo;
    uint32_t a_frac_hi = a_hi & 1048575u;
    uint32_t b_frac_lo = b_lo;
    uint32_t b_frac_hi = b_hi & 1048575u;
    uint32_t sign = (a_hi ^ b_hi) & 2147483648u;
    uint32_t b_exp = (b_hi >> 20) & 2047u;
    uint32_t a_exp = (a_hi >> 20) & 2047u;
    int32_t norm_adj = 0;

    if ((a_exp - 1u) > 2045u || (b_exp - 1u) >= 2046u) {
        uint32_t a_abs_hi = a_hi & 2147483647u;
        uint32_t a_e = a_abs_hi >> 20;
        uint32_t b_abs_hi = b_hi & 2147483647u;
        uint32_t b_e = b_abs_hi >> 20;
        const uint32_t inf_hi = 2146435072u;

        if (a_e >= 2047u && !(a_abs_hi == inf_hi && a_lo == 0u))
            return tip_u32x2(a_lo, a_hi | 524288u);
        if (b_e >= 2047u && !(b_abs_hi == inf_hi && b_lo == 0u))
            return tip_u32x2(b_lo, b_hi | 524288u);
        if (a_abs_hi == inf_hi && a_lo == 0u) {
            if ((b_lo | b_abs_hi) == 0u)
                return tip_u32x2(0u, 2146959360u);
            return tip_u32x2(a_lo, (b_hi & 2147483648u) ^ a_hi);
        }
        if (b_abs_hi == inf_hi && b_lo == 0u) {
            if ((a_lo | a_abs_hi) == 0u)
                return tip_u32x2(0u, 2146959360u);
            return tip_u32x2(b_lo, (a_hi & 2147483648u) ^ b_hi);
        }
        if ((a_lo | a_abs_hi) == 0u || (b_lo | b_abs_hi) == 0u)
            return tip_u32x2(0u, sign);
        if (a_e == 0u) {
            uint32_t pair[2] = { a_frac_lo, a_frac_hi };
            norm_adj = fn_01e2acd4(pair);
            a_frac_lo = pair[0];
            a_frac_hi = pair[1];
        }
        if (b_e == 0u) {
            uint32_t pair[2] = { b_frac_lo, b_frac_hi };
            norm_adj += fn_01e2acd4(pair);
            b_frac_lo = pair[0];
            b_frac_hi = pair[1];
        }
    }

    {
        uint32_t a_m_hi = a_frac_hi | 1048576u;
        uint32_t b_m_hi = b_frac_hi | 1048576u;
        uint32_t b64_lo = b_frac_lo << 11;
        uint32_t b64_hi = (b_frac_lo >> 21) | (b_m_hi << 11);

        tk5_u32x2 p0 = fn_01e2b926(a_frac_lo, 0u, b64_lo, 0u);
        tk5_u32x2 p1 = fn_01e2b926(a_m_hi, 0u, b64_lo, 0u);
        tk5_u32x2 p2 = fn_01e2b926(b64_hi, 0u, a_frac_lo, 0u);
        tk5_u32x2 p3 = fn_01e2b926(a_m_hi, 0u, b64_hi, 0u);

        uint32_t p0_lo = tip_lo(p0), p0_hi = tip_hi(p0);
        uint32_t p1_lo = tip_lo(p1), p1_hi = tip_hi(p1);
        uint32_t p2_lo = tip_lo(p2), p2_hi = tip_hi(p2);
        uint32_t p3_lo = tip_lo(p3), p3_hi = tip_hi(p3);

        uint32_t s0 = p2_lo + p0_hi;
        uint32_t c0 = (s0 < p2_lo) ? 1u : 0u;
        uint32_t r13 = s0 + (p1_lo & 0xFFFFF800u);
        uint32_t carry_mid = c0 + ((r13 < s0) ? 1u : 0u);

        uint32_t r5 = p3_lo + p2_hi;
        uint32_t r7 = p3_hi + ((r5 < p3_lo) ? 1u : 0u);
        uint32_t t = r5 + p1_hi;
        r7 += (t < r5) ? 1u : 0u;
        r5 = t + carry_mid;
        r7 += (r5 < t) ? 1u : 0u;
        uint32_t r6 = p0_lo & 0xFFFFF800u;

        int32_t exp = (int32_t)(a_exp + b_exp) + norm_adj - 1023;
        if ((r7 & 1048576u) != 0u) {
            exp += 1;
        } else {
            uint32_t n13 = (r6 >> 31) | (r13 << 1);
            uint32_t n7 = (r5 >> 31) | (r7 << 1);
            uint32_t n5 = (r13 >> 31) | (r5 << 1);
            r6 <<= 1;
            r13 = n13;
            r5 = n5;
            r7 = n7;
        }

        if (exp >= 2047)
            return tip_u32x2(0u, sign | 2146435072u);

        uint32_t hi_part, lo_part, rem_hi, rem_lo;
        if (exp > 0) {
            hi_part = (r7 & 1048575u) | ((uint32_t)exp << 20);
            lo_part = r5;
            rem_hi = r13;
            rem_lo = r6;
        } else {
            uint32_t shift = (uint32_t)(1 - exp);
            uint32_t lshift;
            tk5_u32x2 sh, rb, st, out;

            if (shift > 63u)
                return tip_u32x2(0u, sign);
            lshift = 64u - shift;
            sh = fn_01e2ae76(r5, r7, lshift);
            rb = fn_01e2b662(r6, r13, shift);
            rem_hi = tip_hi(sh) | tip_hi(rb);
            st = fn_01e2ae76(r6, r13, lshift);
            rem_lo = (tip_lo(sh) | tip_lo(rb)) | (((tip_lo(st) | tip_hi(st)) != 0u) ? 1u : 0u);
            out = fn_01e2b662(r5, r7, shift);
            lo_part = tip_lo(out);
            hi_part = tip_hi(out);
        }

        {
            uint32_t res_hi = sign | hi_part;
            uint32_t res_lo = lo_part;
            uint32_t inc = 0u;

            if (rem_hi > 2147483648u || (rem_hi == 2147483648u && rem_lo != 0u))
                inc = 1u;
            else if (rem_hi == 2147483648u)
                inc = res_lo & 1u;
            if (inc != 0u) {
                res_lo += 1u;
                if (res_lo == 0u)
                    res_hi += 1u;
            }
            return tip_u32x2(res_lo, res_hi);
        }
    }
}

/* Stock fn_01e2acac / fn_01e2acc0: internal zero-handling blocks folded into
 * fn_01e2a9fe (gates tu03.S:401, :415). */
void fn_01e2acac(void) {}
void fn_01e2acc0(void) {}

/* Stock fn_01e2a9fe: IEEE64 add (__adddf3) via tipped 2acd4/2b662/2ae76/2acfc
 * (gate tu03.S:101; dissolves whole 10_text1_tu03.S). */
tk5_u32x2 fn_01e2a9fe(uint32_t a_lo, uint32_t a_hi, uint32_t b_lo, uint32_t b_hi)
{
    uint32_t a_abs_hi = a_hi & 2147483647u;
    uint32_t b_abs_hi = b_hi & 2147483647u;
    const uint32_t inf_hi = 2146435072u;

    if (((a_abs_hi | a_lo) == 0u) || a_abs_hi >= inf_hi ||
        ((b_abs_hi | b_lo) == 0u) || b_abs_hi >= inf_hi) {
        if (a_abs_hi >= inf_hi && !(a_abs_hi == inf_hi && a_lo == 0u))
            return tip_u32x2(a_lo, a_hi | 524288u);
        if (b_abs_hi >= inf_hi && !(b_abs_hi == inf_hi && b_lo == 0u))
            return tip_u32x2(b_lo, b_hi | 524288u);
        if (a_abs_hi == inf_hi && a_lo == 0u) {
            if (b_lo == a_lo && (b_hi ^ a_hi) == 2147483648u)
                return tip_u32x2(0u, 2146959360u);
            return tip_u32x2(a_lo, a_hi);
        }
        if (b_abs_hi == inf_hi && b_lo == 0u)
            return tip_u32x2(b_lo, b_hi);
        if ((a_lo | a_abs_hi) == 0u) {
            if ((b_lo | b_abs_hi) != 0u)
                return tip_u32x2(b_lo, b_hi);
            return tip_u32x2(b_lo & a_lo, b_hi & a_hi);
        }
        if ((b_lo | b_abs_hi) == 0u)
            return tip_u32x2(a_lo, a_hi);
    }

    {
        uint32_t big_lo, big_hi, small_lo, small_hi;
        uint32_t big_frac_hi, small_frac_hi;
        int32_t big_exp, small_exp;
        uint32_t b_s_lo, b_s_hi, s_s_lo, s_s_hi;
        uint32_t ediff, sign_diff;
        uint32_t res_lo, res_hi, res_sign;

        if (b_abs_hi > a_abs_hi || (b_abs_hi == a_abs_hi && b_lo > a_lo)) {
            big_lo = b_lo;
            big_hi = b_hi;
            small_lo = a_lo;
            small_hi = a_hi;
        } else {
            big_lo = a_lo;
            big_hi = a_hi;
            small_lo = b_lo;
            small_hi = b_hi;
        }

        big_frac_hi = big_hi & 1048575u;
        small_frac_hi = small_hi & 1048575u;
        big_exp = (int32_t)((big_hi >> 20) & 2047u);
        small_exp = (int32_t)((small_hi >> 20) & 2047u);

        if (big_exp == 0) {
            uint32_t pair[2] = { big_lo, big_frac_hi };
            big_exp = (int32_t)fn_01e2acd4(pair);
            big_lo = pair[0];
            big_frac_hi = pair[1];
        }
        if (small_exp == 0) {
            uint32_t pair[2] = { small_lo, small_frac_hi };
            small_exp = (int32_t)fn_01e2acd4(pair);
            small_lo = pair[0];
            small_frac_hi = pair[1];
        }

        b_s_lo = big_lo << 3;
        b_s_hi = ((big_lo >> 29) | (big_frac_hi << 3)) | 8388608u;
        s_s_lo = small_lo << 3;
        s_s_hi = ((small_lo >> 29) | (small_frac_hi << 3)) | 8388608u;

        ediff = (uint32_t)(big_exp - small_exp);
        sign_diff = (big_hi ^ small_hi) & 2147483648u;

        if (ediff != 0u) {
            if (ediff > 63u) {
                s_s_hi = 0u;
                s_s_lo = 1u;
            } else {
                tk5_u32x2 sr = fn_01e2b662(s_s_lo, s_s_hi, ediff);
                tk5_u32x2 st = fn_01e2ae76(s_s_lo, s_s_hi, 64u - ediff);
                s_s_lo = tip_lo(sr) | (((tip_lo(st) | tip_hi(st)) != 0u) ? 1u : 0u);
                s_s_hi = tip_hi(sr);
            }
        }

        if (sign_diff == 0u) {
            res_lo = b_s_lo + s_s_lo;
            res_hi = b_s_hi + s_s_hi + ((res_lo < b_s_lo) ? 1u : 0u);
            if ((res_hi & 16777216u) != 0u) {
                uint32_t sticky = res_lo & 1u;
                res_lo = (res_lo >> 1) | (res_hi << 31) | sticky;
                res_hi >>= 1;
                big_exp += 1;
            }
        } else {
            uint32_t borrow = (b_s_lo < s_s_lo) ? 1u : 0u;
            res_lo = b_s_lo - s_s_lo;
            res_hi = b_s_hi - s_s_hi - borrow;
            if ((res_lo | res_hi) == 0u)
                return tip_u32x2(0u, 0u);
            if ((res_hi >> 23) == 0u) {
                uint32_t sh = fn_01e2acfc(res_lo, res_hi) - 8u;
                tk5_u32x2 norm = fn_01e2ae76(res_lo, res_hi, sh);
                res_lo = tip_lo(norm);
                res_hi = tip_hi(norm);
                big_exp -= (int32_t)sh;
            }
        }

        res_sign = big_hi & 2147483648u;
        if (big_exp >= 2047)
            return tip_u32x2(0u, res_sign | inf_hi);
        if (big_exp <= 0) {
            uint32_t shift = (uint32_t)(1 - big_exp);
            tk5_u32x2 sr = fn_01e2b662(res_lo, res_hi, shift);
            tk5_u32x2 st = fn_01e2ae76(res_lo, res_hi, 64u - shift);
            res_lo = tip_lo(sr) | (((tip_lo(st) | tip_hi(st)) != 0u) ? 1u : 0u);
            res_hi = tip_hi(sr);
            big_exp = 0;
        }

        {
            uint32_t grs = res_lo & 7u;
            uint32_t out_lo = (res_lo >> 3) | (res_hi << 29);
            uint32_t out_hi = res_sign | ((uint32_t)big_exp << 20) | ((res_hi >> 3) & 1048575u);

            if (grs > 4u || (grs == 4u && (out_lo & 1u) != 0u)) {
                out_lo += 1u;
                if (out_lo == 0u)
                    out_hi += 1u;
            }
            return tip_u32x2(out_lo, out_hi);
        }
    }
}

/* Stock fn_01e2b356 / fn_01e2b390: internal special/subnormal blocks folded into
 * fn_01e2b094 (gates tu05.S:279, :311). */
void fn_01e2b356(void) {}
void fn_01e2b390(void) {}

/* Stock fn_01e2b094: IEEE64 div (__divdf3) with OEM flush-underflow via tipped
 * fn_01e2acd4 (gate tu05.S:8; dissolves whole 10_text1_tu05.S). */
tk5_u32x2 fn_01e2b094(uint32_t a_lo, uint32_t a_hi, uint32_t b_lo, uint32_t b_hi)
{
    uint32_t sign = (a_hi ^ b_hi) & 2147483648u;
    uint32_t a_abs_hi = a_hi & 2147483647u;
    uint32_t b_abs_hi = b_hi & 2147483647u;
    int32_t a_exp = (int32_t)((a_hi >> 20) & 2047u);
    int32_t b_exp = (int32_t)((b_hi >> 20) & 2047u);
    const uint32_t inf_hi = 2146435072u;
    uint32_t a_frac_lo = a_lo;
    uint32_t a_frac_hi = a_hi & 1048575u;
    uint32_t b_frac_lo = b_lo;
    uint32_t b_frac_hi = b_hi & 1048575u;

    if (a_exp == 0 || a_exp == 2047 || b_exp == 0 || b_exp == 2047) {
        if (a_abs_hi > inf_hi || (a_abs_hi == inf_hi && a_lo != 0u))
            return tip_u32x2(a_lo, a_hi | 524288u);
        if (b_abs_hi > inf_hi || (b_abs_hi == inf_hi && b_lo != 0u))
            return tip_u32x2(b_lo, b_hi | 524288u);
        if (a_abs_hi == inf_hi && a_lo == 0u) {
            if (b_abs_hi == inf_hi && b_lo == 0u)
                return tip_u32x2(0u, 2146959360u);
            return tip_u32x2(0u, sign | inf_hi);
        }
        if (b_abs_hi == inf_hi && b_lo == 0u)
            return tip_u32x2(0u, sign);
        if ((a_lo | a_abs_hi) == 0u) {
            if ((b_lo | b_abs_hi) == 0u)
                return tip_u32x2(0u, 2146959360u);
            return tip_u32x2(0u, sign);
        }
        if ((b_lo | b_abs_hi) == 0u)
            return tip_u32x2(0u, sign | inf_hi);
        if (a_exp == 0) {
            uint32_t pair[2] = { a_frac_lo, a_frac_hi };
            a_exp = (int32_t)fn_01e2acd4(pair);
            a_frac_lo = pair[0];
            a_frac_hi = pair[1];
        }
        if (b_exp == 0) {
            uint32_t pair[2] = { b_frac_lo, b_frac_hi };
            b_exp = (int32_t)fn_01e2acd4(pair);
            b_frac_lo = pair[0];
            b_frac_hi = pair[1];
        }
    }

    {
        uint32_t rem_lo = a_frac_lo;
        uint32_t rem_hi = a_frac_hi | 1048576u;
        uint32_t bm_lo = b_frac_lo;
        uint32_t bm_hi = b_frac_hi | 1048576u;
        int32_t out_exp = a_exp - b_exp + 1023;
        uint32_t q_lo = 0u, q_hi = 0u;
        uint32_t i;

        if (rem_hi < bm_hi || (rem_hi == bm_hi && rem_lo < bm_lo)) {
            rem_hi = (rem_hi << 1) | (rem_lo >> 31);
            rem_lo <<= 1;
            out_exp -= 1;
        }
        if (out_exp >= 2047)
            return tip_u32x2(0u, sign | inf_hi);
        if (out_exp <= 0)
            return tip_u32x2(0u, sign);

        for (i = 0u; i < 53u; i++) {
            q_hi = (q_hi << 1) | (q_lo >> 31);
            q_lo <<= 1;
            if (rem_hi > bm_hi || (rem_hi == bm_hi && rem_lo >= bm_lo)) {
                uint32_t borrow = (rem_lo < bm_lo) ? 1u : 0u;
                rem_lo -= bm_lo;
                rem_hi -= bm_hi + borrow;
                q_lo |= 1u;
            }
            rem_hi = (rem_hi << 1) | (rem_lo >> 31);
            rem_lo <<= 1;
        }

        {
            uint32_t inc = (rem_hi > bm_hi || (rem_hi == bm_hi && rem_lo > bm_lo)) ? 1u : 0u;
            uint32_t out_hi = (q_hi & 1048575u) | ((uint32_t)out_exp << 20);
            uint32_t out_lo = q_lo + inc;
            if (out_lo < q_lo)
                out_hi += 1u;
            return tip_u32x2(out_lo, sign | out_hi);
        }
    }
}

/* Stock fn_01e2a926/2a93a/2a956: internal blocks folded into fn_01e2a898. */
void fn_01e2a926(void) {}
void fn_01e2a93a(void) {}
void fn_01e2a956(void) {}

/* Stock fn_01e2a898: fdlibm scalbn(double x, int n) via tipped 2b68a/2a9fe/2a972
 * (gate tu02.S:5130). */
tk5_u32x2 fn_01e2a898(uint32_t x_lo, uint32_t x_hi, int32_t n)
{
    int32_t k = (int32_t)((x_hi >> 20) & 2047u);

    if (k == 2047)
        return fn_01e2a9fe(x_lo, x_hi, x_lo, x_hi);
    if (k == 0) {
        tk5_u32x2 scaled;
        if (((x_hi & 2147483647u) | x_lo) == 0u)
            return tip_u32x2(x_lo, x_hi);
        scaled = fn_01e2b68a(x_lo, x_hi, 0u, 1129316352u);
        x_lo = tip_lo(scaled);
        x_hi = tip_hi(scaled);
        if (n <= -50001)
            return fn_01e2b68a(x_lo, x_hi, 3271095129u, 27618847u);
        k = (int32_t)((x_hi >> 20) & 2047u) - 54;
    }
    k += n;
    if (k >= 2047) {
        tk5_u32x2 h = fn_01e2a972(2281731484u, 2117592124u, x_lo, x_hi);
        return fn_01e2b68a(tip_lo(h), tip_hi(h), 2281731484u, 2117592124u);
    }
    if (k >= 1)
        return tip_u32x2(x_lo, (x_hi & 2148532223u) | ((uint32_t)k << 20));
    if (k <= -54) {
        if (n >= 50001) {
            tk5_u32x2 h = fn_01e2a972(2281731484u, 2117592124u, x_lo, x_hi);
            return fn_01e2b68a(tip_lo(h), tip_hi(h), 2281731484u, 2117592124u);
        }
        {
            tk5_u32x2 t = fn_01e2a972(3271095129u, 27618847u, x_lo, x_hi);
            return fn_01e2b68a(tip_lo(t), tip_hi(t), 3271095129u, 27618847u);
        }
    }
    x_hi = (x_hi & 2148532223u) | (((uint32_t)k << 20) + 56623104u);
    return fn_01e2b68a(x_lo, x_hi, 0u, 1016070144u);
}

/* Stock fn_01e28f94: internal neg-input block folded into fn_01e28e5e. */
void fn_01e28f94(void) {}

/* Stock fn_01e28e5e (+ trampoline alias fn_01e27418): fdlibm ieee754_sqrt(double)
 * via tipped 2b68a/2a9fe/2ba9e/2b094 (gates tu02.S:2488, tu01.S:35). */
tk5_u32x2 fn_01e28e5e(uint32_t x_lo, uint32_t x_hi)
{
    int32_t m;
    uint32_t ix0, ix1, q, q1, s0, s1, r;

    if ((x_hi & 2146435072u) == 2146435072u) {
        tk5_u32x2 p = fn_01e2b68a(x_lo, x_hi, x_lo, x_hi);
        return fn_01e2a9fe(tip_lo(p), tip_hi(p), x_lo, x_hi);
    }
    if ((int32_t)x_hi <= 0) {
        if (((x_hi & 2147483647u) | x_lo) == 0u)
            return tip_u32x2(x_lo, x_hi);
        if ((int32_t)x_hi < 0) {
            tk5_u32x2 d = fn_01e2ba9e(x_lo, x_hi, x_lo, x_hi);
            return fn_01e2b094(tip_lo(d), tip_hi(d), tip_lo(d), tip_hi(d));
        }
    }

    m = (int32_t)(x_hi >> 20);
    if (m == 0) {
        int32_t m_adj = 0;
        uint32_t i = 0u;
        ix0 = x_hi;
        ix1 = x_lo;
        while (ix0 == 0u) {
            ix0 = ix1 >> 11;
            ix1 <<= 21;
            m_adj -= 21;
        }
        while ((ix0 & 1048576u) == 0u) {
            i += 1u;
            ix0 <<= 1;
        }
        x_hi = (i != 0u) ? ((ix1 >> (32u - i)) | ix0) : ix0;
        x_lo = ix1 << i;
        m = m_adj - (int32_t)i + 1;
    }

    m -= 1023;
    ix0 = (x_hi & 1048575u) | 1048576u;
    ix1 = x_lo;
    if ((m & 1) != 0) {
        ix0 = (ix0 << 1) | (ix1 >> 31);
        ix1 <<= 1;
    }
    m >>= 1;
    ix0 = (ix0 << 1) | (ix1 >> 31);
    ix1 <<= 1;

    q = 0u;
    s0 = 0u;
    for (r = 2097152u; r != 0u; r >>= 1) {
        uint32_t t = s0 + r;
        if ((int32_t)ix0 >= (int32_t)t) {
            q += r;
            ix0 -= t;
            s0 = t + r;
        }
        ix0 = (ix0 << 1) | (ix1 >> 31);
        ix1 <<= 1;
    }

    q1 = 0u;
    s1 = 0u;
    for (r = 2147483648u; r != 0u; r >>= 1) {
        uint32_t t1 = s1 + r;
        if ((int32_t)ix0 > (int32_t)s0 || (ix0 == s0 && ix1 >= t1)) {
            uint32_t borrow = (ix1 < t1) ? 1u : 0u;
            ix0 = ix0 - s0 - borrow;
            ix1 -= t1;
            q1 += r;
            s1 = t1 + r;
            if ((t1 & 2147483648u) != 0u && (s1 & 2147483648u) == 0u)
                s0 += 1u;
        }
        ix0 = (ix0 << 1) | (ix1 >> 31);
        ix1 <<= 1;
    }

    if ((ix0 | ix1) != 0u) {
        if (q1 == 4294967295u) {
            q += 1u;
            q1 = 0u;
        } else {
            q1 += (q1 & 1u);
        }
    }

    return tip_u32x2((q1 >> 1) | (q << 31),
                     (q >> 1) + ((uint32_t)m << 20) + 1071644672u);
}
tk5_u32x2 fn_01e27418(uint32_t x_lo, uint32_t x_hi)
    __attribute__((alias("fn_01e28e5e")));

/* Stock fn_01e28fce: internal poly block folded into fn_01e28faa. */
void fn_01e28fce(void) {}

/* Stock fn_01e28faa: fdlibm __kernel_cos(double x, double y) via tipped
 * 2b538/2b68a/2a9fe/2ba9e (gate tu02.S:2649). */
tk5_u32x2 fn_01e28faa(uint32_t x_lo, uint32_t x_hi, uint32_t y_lo, uint32_t y_hi)
{
    uint32_t ix = x_hi & 2147483647u;
    tk5_u32x2 z, r, t1, t2, t3, hz;

    if (fn_01e2b538(x_lo, x_hi) == 0 && ix < 1044381696u)
        return tip_u32x2(0u, 1072693248u);

    z = fn_01e2b68a(x_lo, x_hi, x_lo, x_hi);
    r = fn_01e2b68a(tip_lo(z), tip_hi(z), 3196598484u, 3181968105u);
    r = fn_01e2a9fe(tip_lo(r), tip_hi(r), 3182735812u, 1042411166u);
    r = fn_01e2b68a(tip_lo(z), tip_hi(z), tip_lo(r), tip_hi(r));
    r = fn_01e2a9fe(tip_lo(r), tip_hi(r), 2157728429u, 3197271631u);
    r = fn_01e2b68a(tip_lo(z), tip_hi(z), tip_lo(r), tip_hi(r));
    r = fn_01e2a9fe(tip_lo(r), tip_hi(r), 432739728u, 1056571808u);
    r = fn_01e2b68a(tip_lo(z), tip_hi(z), tip_lo(r), tip_hi(r));
    r = fn_01e2a9fe(tip_lo(r), tip_hi(r), 381768055u, 3210133868u);
    r = fn_01e2b68a(tip_lo(z), tip_hi(z), tip_lo(r), tip_hi(r));
    r = fn_01e2a9fe(tip_lo(r), tip_hi(r), 1431655756u, 1067799893u);
    r = fn_01e2b68a(tip_lo(z), tip_hi(z), tip_lo(r), tip_hi(r));

    t1 = fn_01e2b68a(tip_lo(z), tip_hi(z), tip_lo(r), tip_hi(r));
    t2 = fn_01e2b68a(x_lo, x_hi, y_lo, y_hi);
    t3 = fn_01e2ba9e(tip_lo(t1), tip_hi(t1), tip_lo(t2), tip_hi(t2));
    hz = fn_01e2b68a(tip_lo(z), tip_hi(z), 0u, 1071644672u);

    if (ix <= 1070805810u) {
        tk5_u32x2 t4 = fn_01e2ba9e(tip_lo(hz), tip_hi(hz), tip_lo(t3), tip_hi(t3));
        return fn_01e2ba9e(0u, 1072693248u, tip_lo(t4), tip_hi(t4));
    }
    {
        uint32_t qx_hi = (ix > 1072234496u) ? 1070727168u : (ix - 2097152u);
        tk5_u32x2 t4 = fn_01e2ba9e(tip_lo(hz), tip_hi(hz), 0u, qx_hi);
        tk5_u32x2 t5 = fn_01e2ba9e(tip_lo(t4), tip_hi(t4), tip_lo(t3), tip_hi(t3));
        tk5_u32x2 t6 = fn_01e2ba9e(0u, 1072693248u, 0u, qx_hi);
        return fn_01e2ba9e(tip_lo(t6), tip_hi(t6), tip_lo(t5), tip_hi(t5));
    }
}

/* Stock fn_01e2a23c: fdlibm __kernel_sin(double x, double y, int iy) via tipped
 * 2b538/2b68a/2a9fe/2ba9e (gate tu02.S:4487). */
tk5_u32x2 fn_01e2a23c(uint32_t x_lo, uint32_t x_hi, uint32_t y_lo, uint32_t y_hi, uint32_t iy)
{
    tk5_u32x2 z, r, v;

    if (fn_01e2b538(x_lo, x_hi) == 0 && (x_hi & 2143289344u) < 1044381696u)
        return tip_u32x2(x_lo, x_hi);

    z = fn_01e2b68a(x_lo, x_hi, x_lo, x_hi);
    r = fn_01e2b68a(tip_lo(z), tip_hi(z), 1523570044u, 1038473530u);
    r = fn_01e2a9fe(tip_lo(r), tip_hi(r), 2318114027u, 3193628134u);
    r = fn_01e2b68a(tip_lo(z), tip_hi(z), tip_lo(r), tip_hi(r));
    r = fn_01e2a9fe(tip_lo(r), tip_hi(r), 1471282813u, 1053236707u);
    r = fn_01e2b68a(tip_lo(z), tip_hi(z), tip_lo(r), tip_hi(r));
    r = fn_01e2a9fe(tip_lo(r), tip_hi(r), 432103893u, 3207201184u);
    r = fn_01e2b68a(tip_lo(z), tip_hi(z), tip_lo(r), tip_hi(r));
    r = fn_01e2a9fe(tip_lo(r), tip_hi(r), 286324902u, 1065423121u);
    v = fn_01e2b68a(tip_lo(z), tip_hi(z), x_lo, x_hi);

    if (iy == 0u) {
        tk5_u32x2 t = fn_01e2b68a(tip_lo(z), tip_hi(z), tip_lo(r), tip_hi(r));
        t = fn_01e2a9fe(tip_lo(t), tip_hi(t), 1431655753u, 3217380693u);
        t = fn_01e2b68a(tip_lo(v), tip_hi(v), tip_lo(t), tip_hi(t));
        return fn_01e2a9fe(tip_lo(t), tip_hi(t), x_lo, x_hi);
    }
    {
        tk5_u32x2 hy = fn_01e2b68a(y_lo, y_hi, 0u, 1071644672u);
        tk5_u32x2 t1 = fn_01e2b68a(tip_lo(v), tip_hi(v), tip_lo(r), tip_hi(r));
        tk5_u32x2 t2 = fn_01e2ba9e(tip_lo(hy), tip_hi(hy), tip_lo(t1), tip_hi(t1));
        tk5_u32x2 t3 = fn_01e2b68a(tip_lo(z), tip_hi(z), tip_lo(t2), tip_hi(t2));
        tk5_u32x2 t4 = fn_01e2ba9e(tip_lo(t3), tip_hi(t3), y_lo, y_hi);
        tk5_u32x2 t5 = fn_01e2b68a(tip_lo(v), tip_hi(v), 1431655753u, 1069897045u);
        tk5_u32x2 t6 = fn_01e2a9fe(tip_lo(t5), tip_hi(t5), tip_lo(t4), tip_hi(t4));
        return fn_01e2ba9e(x_lo, x_hi, tip_lo(t6), tip_hi(t6));
    }
}

static tk5_u32x2 tip_horner_d64(tk5_u32x2 w, const uint32_t *c, uint32_t pairs)
{
    tk5_u32x2 acc = tip_u32x2(c[0], c[1]);
    uint32_t i;
    for (i = 2u; i < pairs * 2u; i += 2u) {
        acc = fn_01e2b68a(tip_lo(w), tip_hi(w), tip_lo(acc), tip_hi(acc));
        acc = fn_01e2a9fe(tip_lo(acc), tip_hi(acc), c[i], c[i + 1u]);
    }
    return acc;
}

/* Stock fn_01e2a3a2: fdlibm __kernel_tan(double x, double y, int iy) via tipped
 * 2b538/2b094/26f3a/2ba9e/2a9fe/2b68a/2b5c8 (gate tu02.S:4618). */
tk5_u32x2 fn_01e2a3a2(uint32_t x_lo, uint32_t x_hi, uint32_t y_lo, uint32_t y_hi, int32_t iy)
{
    static const uint32_t k_tan_even[12] = {
        3680523123u, 3203626443u, 2687996582u, 1058307720u,
        4075971841u, 1061373144u, 3377857320u, 1064135970u,
        2215040567u, 1066820852u,  286326394u, 1069617425u
    };
    static const uint32_t k_tan_odd[12] = {
        1958705876u, 1056647792u,  854632425u, 1058191375u,
         445452392u, 1060120311u, 4276126485u, 1062722504u,
        3916334227u, 1065494243u,  464732670u, 1068212666u
    };
    uint32_t ix = x_hi & 2147483647u;
    tk5_u32x2 ax, ay, z, w, e, o, r, s, t, u, res, wsum;

    if (fn_01e2b538(x_lo, x_hi) == 0 && (ix >> 20) <= 994u) {
        if ((((uint32_t)(iy + 1)) | x_lo | ix) == 0u) {
            tk5_u32x2 fx = fn_01e26f3a(x_lo, x_hi);
            return fn_01e2b094(0u, 1072693248u, tip_lo(fx), tip_hi(fx));
        }
        {
            tk5_u32x2 inv = fn_01e2b094(0u, 3220176896u, x_lo, x_hi);
            return (iy == 1) ? tip_u32x2(x_lo, x_hi) : inv;
        }
    }

    if (ix >= 1072010280u) {
        uint32_t x_mag_hi = x_hi;
        uint32_t y_adj_hi = y_hi;
        tk5_u32x2 p1, p2;
        if ((int32_t)x_hi < 0) {
            y_adj_hi ^= 2147483648u;
            x_mag_hi ^= 2147483648u;
        }
        p1 = fn_01e2ba9e(1413754136u, 1072243195u, x_lo, x_mag_hi);
        p2 = fn_01e2ba9e(856972295u, 1015129638u, y_lo, y_adj_hi);
        ax = fn_01e2a9fe(tip_lo(p2), tip_hi(p2), tip_lo(p1), tip_hi(p1));
        ay = tip_u32x2(0u, 0u);
    } else {
        ax = tip_u32x2(x_lo, x_hi);
        ay = tip_u32x2(y_lo, y_hi);
    }

    z = fn_01e2b68a(tip_lo(ax), tip_hi(ax), tip_lo(ax), tip_hi(ax));
    w = fn_01e2b68a(tip_lo(z), tip_hi(z), tip_lo(z), tip_hi(z));
    e = tip_horner_d64(w, k_tan_even, 6u);
    o = tip_horner_d64(w, k_tan_odd, 6u);
    o = fn_01e2b68a(tip_lo(z), tip_hi(z), tip_lo(o), tip_hi(o));
    r = fn_01e2a9fe(tip_lo(e), tip_hi(e), tip_lo(o), tip_hi(o));

    s = fn_01e2b68a(tip_lo(ax), tip_hi(ax), tip_lo(z), tip_hi(z));
    t = fn_01e2b68a(tip_lo(s), tip_hi(s), tip_lo(r), tip_hi(r));
    t = fn_01e2a9fe(tip_lo(ay), tip_hi(ay), tip_lo(t), tip_hi(t));
    t = fn_01e2b68a(tip_lo(z), tip_hi(z), tip_lo(t), tip_hi(t));
    t = fn_01e2a9fe(tip_lo(ay), tip_hi(ay), tip_lo(t), tip_hi(t));

    u = fn_01e2b68a(tip_lo(s), tip_hi(s), 1431655779u, 1070945621u);
    res = fn_01e2a9fe(tip_lo(u), tip_hi(u), tip_lo(t), tip_hi(t));
    wsum = fn_01e2a9fe(tip_lo(ax), tip_hi(ax), tip_lo(res), tip_hi(res));

    if (ix >= 1072010280u) {
        tk5_u32x2 f_iy = fn_01e2b5c8(iy);
        tk5_u32x2 f_sgn = fn_01e2b5c8((int32_t)(1u - ((x_hi >> 30) & 2u)));
        tk5_u32x2 w2 = fn_01e2b68a(tip_lo(wsum), tip_hi(wsum), tip_lo(wsum), tip_hi(wsum));
        tk5_u32x2 denom = fn_01e2a9fe(tip_lo(f_iy), tip_hi(f_iy), tip_lo(wsum), tip_hi(wsum));
        tk5_u32x2 q = fn_01e2b094(tip_lo(w2), tip_hi(w2), tip_lo(denom), tip_hi(denom));
        q = fn_01e2ba9e(tip_lo(q), tip_hi(q), tip_lo(res), tip_hi(res));
        q = fn_01e2ba9e(tip_lo(ax), tip_hi(ax), tip_lo(q), tip_hi(q));
        q = fn_01e2b68a(tip_lo(q), tip_hi(q), 0u, 3221225472u);
        q = fn_01e2a9fe(tip_lo(f_iy), tip_hi(f_iy), tip_lo(q), tip_hi(q));
        return fn_01e2b68a(tip_lo(f_sgn), tip_hi(f_sgn), tip_lo(q), tip_hi(q));
    }

    if (iy == 1)
        return wsum;

    {
        uint32_t w_hi = tip_hi(wsum);
        tk5_u32x2 d1 = fn_01e2ba9e(0u, w_hi, tip_lo(ax), tip_hi(ax));
        tk5_u32x2 v = fn_01e2ba9e(tip_lo(res), tip_hi(res), tip_lo(d1), tip_hi(d1));
        tk5_u32x2 sc = fn_01e2b094(0u, 3220176896u, tip_lo(wsum), w_hi);
        uint32_t a_hi = tip_hi(sc);
        tk5_u32x2 av = fn_01e2b68a(0u, a_hi, tip_lo(v), tip_hi(v));
        tk5_u32x2 wa = fn_01e2b68a(0u, w_hi, 0u, a_hi);
        tk5_u32x2 wa1 = fn_01e2a9fe(tip_lo(wa), tip_hi(wa), 0u, 1072693248u);
        tk5_u32x2 num = fn_01e2a9fe(tip_lo(wa1), tip_hi(wa1), tip_lo(av), tip_hi(av));
        tk5_u32x2 corr = fn_01e2b68a(tip_lo(sc), a_hi, tip_lo(num), tip_hi(num));
        return fn_01e2a9fe(0u, a_hi, tip_lo(corr), tip_hi(corr));
    }
}

static uint32_t tip_horner_f32(uint32_t w, const uint32_t *c, uint32_t n)
{
    uint32_t acc = c[0];
    uint32_t i;
    for (i = 1u; i < n; ++i)
        acc = fn_01e2ad0c(fn_01e2b95c(w, acc), c[i]);
    return acc;
}

/* Inert mid-entry REPLACE stubs for 276d4 (zero external callers; gates tu02.S:345, :803). */
void fn_01e277b0(void) {}
void fn_01e27ce6(void) {}

/* Stock fn_01e276d4 (and alias fn_01e2740c): newlib/fdlibm __ieee754_powf
 * via tipped float32 ops (gates tu02.S:253, tu01.S:16). */
uint32_t fn_01e276d4(uint32_t x, uint32_t y)
{
    static const uint32_t k_log_c[6] = {
        1045688642u, 1047278165u, 1049338629u,
        1051372203u, 1054567863u, 1058642330u
    };
    static const uint32_t k_exp_c[5] = {
         858897228u, 3051219470u,  948613973u,
        3140881249u, 1042983595u
    };
    uint32_t ix, iy, ax, t_h, t_l, y_h, p_l, p_h, z, iz, sn;
    uint32_t t, u, v, z2, w, t1, r2, w2, r3, scaled;
    uint32_t yisint = 0u;
    int32_t k_exp = 0;
    int skip_iz_check = 0;

    if ((y & 0x7fffffffu) == 0u)
        return 0x3f800000u;

    ix = x & 0x7fffffffu;
    iy = y & 0x7fffffffu;
    if (ix > 0x7f800000u || iy >= 0x7f800001u)
        return (ix == 0x3f800000u) ? 0x3f800000u : fn_01e2a7dc();

    if ((int32_t)x < 0) {
        uint32_t ek = iy >> 23;
        if (ek > 150u) {
            yisint = 2u;
        } else if (iy >= 0x3f800000u) {
            uint32_t sh = 150u - ek;
            uint32_t j = iy >> sh;
            if ((j << sh) == iy)
                yisint = 2u - (j & 1u);
        }
    }

    if (iy == 0x3f800000u)
        return ((int32_t)y < 0) ? fn_01e2b3c2(0x3f800000u, x) : x;
    if (iy == 0x7f800000u) {
        if (ix == 0x3f800000u)
            return 0x3f800000u;
        if (ix < 0x3f800001u)
            return ((int32_t)y < 0) ? (y ^ 0x80000000u) : 0u;
        return ((int32_t)y >= 0) ? y : 0u;
    }
    if (y == 0x40000000u)
        return fn_01e2b95c(x, x);
    if ((int32_t)x >= 0 && y == 0x3f000000u)
        return fn_01e2803e(x);

    ax = fn_01e2703a(x);
    if (ix == 0u || (ix | 0x40000000u) == 0x7f800000u) {
        uint32_t r = ((int32_t)y < 0) ? fn_01e2b3c2(0x3f800000u, ax) : ax;
        if ((int32_t)x < 0) {
            if (((ix - 0x3f800000u) | yisint) == 0u) {
                uint32_t d = fn_01e2baa6(r, r);
                return fn_01e2b3c2(d, d);
            }
            if (yisint == 1u)
                return fn_01e2baa6(0x80000000u, r);
        }
        return r;
    }

    if ((int32_t)x < 0 && yisint == 0u) {
        uint32_t d = fn_01e2baa6(x, x);
        return fn_01e2b3c2(d, d);
    }

    if (iy >= 1291845633u) {
        uint32_t dt, dt2, dw, du, dv;
        if (ix <= 0x3f7ffff7u)
            return ((int32_t)y < 0) ? 0x7f800000u : 0u;
        if (ix >= 0x3f800008u)
            return ((int32_t)y > 0) ? 0x7f800000u : 0u;
        dt = fn_01e2ad0c(ax, 0xbf800000u);
        dt2 = fn_01e2b95c(dt, dt);
        dw = fn_01e2ad0c(fn_01e2b95c(dt, 3196059648u), 1051372203u);
        dw = fn_01e2b95c(dt2, fn_01e2baa6(1056964608u, fn_01e2b95c(dt, dw)));
        du = fn_01e2b95c(dt, 1069066752u);
        dv = fn_01e2ad0c(fn_01e2b95c(dt, 921478512u), fn_01e2b95c(dw, 3216550459u));
        t_h = fn_01e2ad0c(du, dv) & 0xfffff000u;
        t_l = fn_01e2baa6(dv, fn_01e2baa6(t_h, du));
    } else {
        int32_t n = 0;
        uint32_t j, ix_norm, k = 0u, bp, lu, lv, ss, t_h0, t_l0, ss_h, ss_l;
        uint32_t lr, s2, poly, s2_h, t_h2, t_l2, u_l, u_h, p_h0, p_l0;
        uint32_t lt1, dp_l, dp_h, q_l, p_h1, lt2, fn_n;
        if ((ix >> 23) == 0u) {
            ix = fn_01e2b95c(ax, 1266679808u);
            n = -24;
        }
        n += (int32_t)(ix >> 23) - 127;
        j = ix & 0x007fffffu;
        ix_norm = j | 0x3f800000u;
        if (j >= 1885298u) {
            if (j < 6140887u) {
                k = 1u;
            } else {
                ix_norm -= 0x00800000u;
                n += 1;
            }
        }
        bp = k ? 0x3fc00000u : 0x3f800000u;
        lu = fn_01e2baa6(ix_norm, bp);
        lv = fn_01e2b3c2(0x3f800000u, fn_01e2ad0c(ix_norm, bp));
        ss = fn_01e2b95c(lu, lv);
        t_h0 = (k << 21) + ((ix_norm >> 1) | 0x20000000u) + 0x00040000u;
        t_l0 = fn_01e2baa6(ix_norm, fn_01e2baa6(t_h0, bp));
        ss_h = ss & 0xfffff000u;
        ss_l = fn_01e2b95c(lv, fn_01e2baa6(fn_01e2baa6(lu, fn_01e2b95c(t_h0, ss_h)),
                                           fn_01e2b95c(t_l0, ss_h)));
        lr = fn_01e2b95c(fn_01e2ad0c(ss, ss_h), ss_l);
        s2 = fn_01e2b95c(ss, ss);
        poly = tip_horner_f32(s2, k_log_c, 6u);
        lr = fn_01e2ad0c(lr, fn_01e2b95c(fn_01e2b95c(s2, s2), poly));
        s2_h = fn_01e2b95c(ss_h, ss_h);
        t_h2 = fn_01e2ad0c(fn_01e2ad0c(s2_h, 1077936128u), lr) & 0xfffff000u;
        t_l2 = fn_01e2baa6(lr, fn_01e2baa6(fn_01e2ad0c(t_h2, 3225419776u), s2_h));
        u_l = fn_01e2ad0c(fn_01e2b95c(ss_l, t_h2), fn_01e2b95c(ss, t_l2));
        u_h = fn_01e2b95c(ss_h, t_h2);
        p_h0 = fn_01e2ad0c(u_h, u_l) & 0xfffff000u;
        p_l0 = fn_01e2baa6(u_l, fn_01e2baa6(p_h0, u_h));
        lt1 = fn_01e2ad0c(fn_01e2b95c(p_h0, 916308896u), fn_01e2b95c(p_l0, 1064712271u));
        dp_l = k ? 0x35d1cfdcu : 0u;
        dp_h = k ? 0x3f15c000u : 0u;
        q_l = fn_01e2ad0c(dp_l, lt1);
        p_h1 = fn_01e2b95c(p_h0, 1064712192u);
        lt2 = fn_01e2ad0c(dp_h, fn_01e2ad0c(p_h1, q_l));
        fn_n = fn_01e2b602(n);
        t_h = fn_01e2ad0c(fn_n, lt2) & 0xfffff000u;
        t_l = fn_01e2baa6(q_l, fn_01e2baa6(fn_01e2baa6(fn_01e2baa6(t_h, fn_n), dp_h), p_h1));
    }

    y_h = y & 0xfffff000u;
    p_l = fn_01e2ad0c(fn_01e2b95c(fn_01e2baa6(y, y_h), t_h), fn_01e2b95c(t_l, y));
    p_h = fn_01e2b95c(y_h, t_h);
    z = fn_01e2ad0c(p_h, p_l);
    iz = z & 0x7fffffffu;
    sn = ((int32_t)x < 0 && yisint == 1u) ? 0xbf800000u : 0x3f800000u;

    if ((int32_t)z > 0) {
        if (iz >= 1124073473u)
            return fn_01e2b95c(fn_01e2b95c(sn, 1900671690u), 1900671690u);
        if (iz == 1124073472u) {
            if (fn_01e2b092(fn_01e2ad0c(p_l, 859351612u), fn_01e2baa6(z, p_h)) > 0)
                return fn_01e2b95c(fn_01e2b95c(sn, 1900671690u), 1900671690u);
            skip_iz_check = 1;
        }
    } else {
        if (iz >= 1125515265u ||
            (iz == 1125515264u && fn_01e2aff2(p_l, fn_01e2baa6(z, p_h)) <= 0))
            return fn_01e2b95c(fn_01e2b95c(sn, 228737632u), 228737632u);
    }

    if (skip_iz_check || iz >= 1056964609u) {
        uint32_t t_rnd = z + (0x00800000u >> ((iz >> 23) - 126u));
        uint32_t e = (t_rnd >> 23) & 0xffu;
        uint32_t m = ((t_rnd & 0x007fffffu) | 0x00800000u) >> (150u - e);
        uint32_t t_int = t_rnd & ~(0x007fffffu >> (e - 127u));
        k_exp = ((int32_t)z < 0) ? -(int32_t)m : (int32_t)m;
        p_h = fn_01e2baa6(p_h, t_int);
    }

    t = fn_01e2ad0c(p_l, p_h) & 0xfffff000u;
    u = fn_01e2b95c(t, 1060205056u);
    v = fn_01e2ad0c(fn_01e2b95c(t, 901758604u),
                    fn_01e2b95c(fn_01e2baa6(p_l, fn_01e2baa6(t, p_h)), 1060205080u));
    z2 = fn_01e2ad0c(u, v);
    w = fn_01e2b95c(z2, z2);
    t1 = fn_01e2baa6(z2, fn_01e2b95c(w, tip_horner_f32(w, k_exp_c, 5u)));
    r2 = fn_01e2b3c2(fn_01e2b95c(z2, t1), fn_01e2ad0c(t1, 3221225472u));
    w2 = fn_01e2baa6(v, fn_01e2baa6(z2, u));
    r3 = fn_01e2baa6(0x3f800000u,
                     fn_01e2baa6(fn_01e2baa6(r2, fn_01e2ad0c(w2, fn_01e2b95c(z2, w2))), z2));
    scaled = r3 + ((uint32_t)k_exp << 23);
    if (((int32_t)scaled >> 23) <= 0)
        scaled = fn_01e2a7e4(r3, k_exp);
    return fn_01e2b95c(sn, scaled);
}

uint32_t fn_01e2740c(uint32_t x, uint32_t y) __attribute__((alias("fn_01e276d4")));

/* Inert mid-entry REPLACE stubs for 280d8 (zero external callers; gates tu02.S:1231, :2112). */
void fn_01e28126(void) {}
void fn_01e28a5a(void) {}

/* Stock fn_01e280d8 (and alias fn_01e27414): newlib/fdlibm __ieee754_pow
 * via tipped IEEE64 ops (gates tu02.S:1189, tu01.S:27 — dissolves 100% of tu01.S). */
tk5_u32x2 fn_01e280d8(uint32_t x_lo, uint32_t x_hi, uint32_t y_lo, uint32_t y_hi)
{
    static const uint32_t k_pow_log[12] = {
        1246056175u, 1070235176u, 2479479653u, 1070433866u,
        2837266689u, 1070691424u, 1368335949u, 1070945621u,
        3681528831u, 1071345078u,  858993411u, 1071854387u
    };
    static const uint32_t k_pow_exp[10] = {
        1925096656u, 1046886249u, 3318901745u, 3199974721u,
        2938494508u, 1058100842u,  381599123u, 3211182444u,
        1431655742u, 1069897045u
    };
    uint32_t iy = y_hi & 0x7fffffffu;
    uint32_t ix, yisint = 0u, sn_hi, iz, t_hi, sc_hi;
    int32_t k_exp = 0;
    tk5_u32x2 ax, t_h, t_l, p_l, p_h, z, v, u, z2, w, t1, r2, w2, r3, scaled;

    if ((iy | y_lo) == 0u)
        return tip_u32x2(0u, 0x3ff00000u);

    ix = x_hi & 0x7fffffffu;
    if (ix > 0x7ff00000u || (ix == 0x7ff00000u && x_lo != 0u) ||
        iy > 0x7ff00000u || (iy == 0x7ff00000u && y_lo != 0u))
        return (((ix - 0x3ff00000u) | x_lo) == 0u) ? tip_u32x2(0u, 0x3ff00000u) : fn_01e2a88e();

    if ((int32_t)x_hi < 0) {
        if ((iy >> 22) > 268u) {
            yisint = 2u;
        } else {
            uint32_t ek = iy >> 20;
            if (ek >= 1023u) {
                if ((ek - 1023u) >= 21u) {
                    uint32_t sh = 1075u - ek;
                    uint32_t j = y_lo >> sh;
                    if ((j << sh) == y_lo)
                        yisint = 2u - (j & 1u);
                } else if (y_lo == 0u) {
                    uint32_t sh = 1043u - ek;
                    uint32_t j = iy >> sh;
                    if ((j << sh) == iy)
                        yisint = 2u - (j & 1u);
                }
            }
        }
    }

    if (y_lo == 0u) {
        if (iy == 0x7ff00000u) {
            if (((ix - 0x3ff00000u) | x_lo) == 0u)
                return tip_u32x2(0u, 0x3ff00000u);
            if ((ix >> 20) >= 1023u)
                return ((int32_t)y_hi >= 0) ? tip_u32x2(y_lo, y_hi) : tip_u32x2(0u, 0u);
            return ((int32_t)y_hi < 0) ? tip_u32x2(y_lo, y_hi ^ 0x80000000u) : tip_u32x2(0u, 0u);
        }
        if (iy == 0x3ff00000u)
            return ((int32_t)y_hi < 0) ? fn_01e2b094(0u, 0x3ff00000u, x_lo, x_hi)
                                       : tip_u32x2(x_lo, x_hi);
        if (y_hi == 0x40000000u)
            return fn_01e2b68a(x_lo, x_hi, x_lo, x_hi);
        if ((int32_t)x_hi >= 0 && y_hi == 0x3fe00000u)
            return fn_01e28e5e(x_lo, x_hi);
    }

    ax = fn_01e26f3a(x_lo, x_hi);
    if (x_lo == 0u && (ix == 0u || (ix | 0x40000000u) == 0x7ff00000u)) {
        tk5_u32x2 r = ((int32_t)y_hi < 0)
                          ? fn_01e2b094(0u, 0x3ff00000u, tip_lo(ax), tip_hi(ax))
                          : ax;
        if ((int32_t)x_hi < 0) {
            if (((ix - 0x3ff00000u) | yisint) == 0u) {
                tk5_u32x2 d = fn_01e2ba9e(tip_lo(r), tip_hi(r), tip_lo(r), tip_hi(r));
                return fn_01e2b094(tip_lo(d), tip_hi(d), tip_lo(d), tip_hi(d));
            }
            if (yisint == 1u)
                return fn_01e2ba9e(0u, 0x80000000u, tip_lo(r), tip_hi(r));
        }
        return r;
    }

    if ((int32_t)x_hi < 0 && yisint == 0u) {
        tk5_u32x2 d = fn_01e2ba9e(x_lo, x_hi, x_lo, x_hi);
        return fn_01e2b094(tip_lo(d), tip_hi(d), tip_lo(d), tip_hi(d));
    }

    if (iy >= 1105199105u) {
        tk5_u32x2 dt, a, b, dw, dv, du, sum;
        if (iy >= 1139802113u) {
            if ((ix >> 20) <= 1022u)
                return tip_u32x2(0u, ((int32_t)y_hi < 0) ? 0x7ff00000u : 0u);
            return tip_u32x2(0u, ((int32_t)y_hi > 0) ? 0x7ff00000u : 0u);
        }
        if (ix <= 0x3feffffeu)
            return tip_u32x2(0u, ((int32_t)y_hi < 0) ? 0x7ff00000u : 0u);
        if (ix >= 0x3ff00001u)
            return tip_u32x2(0u, ((int32_t)y_hi > 0) ? 0x7ff00000u : 0u);
        dt = fn_01e2a9fe(tip_lo(ax), tip_hi(ax), 0u, 0xbff00000u);
        a = fn_01e2b68a(tip_lo(dt), tip_hi(dt), 0u, 3218079744u);
        a = fn_01e2a9fe(tip_lo(a), tip_hi(a), 1431655765u, 1070945621u);
        b = fn_01e2b68a(tip_lo(dt), tip_hi(dt), tip_lo(a), tip_hi(a));
        b = fn_01e2ba9e(0u, 1071644672u, tip_lo(b), tip_hi(b));
        dw = fn_01e2b68a(tip_lo(dt), tip_hi(dt), tip_lo(dt), tip_hi(dt));
        dw = fn_01e2b68a(tip_lo(dw), tip_hi(dw), tip_lo(b), tip_hi(b));
        dv = fn_01e2b68a(tip_lo(dw), tip_hi(dw), 1697350398u, 3220641095u);
        a = fn_01e2b68a(tip_lo(dt), tip_hi(dt), 4166901572u, 1045736971u);
        dv = fn_01e2a9fe(tip_lo(a), tip_hi(a), tip_lo(dv), tip_hi(dv));
        du = fn_01e2b68a(tip_lo(dt), tip_hi(dt), 1610612736u, 1073157447u);
        sum = fn_01e2a9fe(tip_lo(du), tip_hi(du), tip_lo(dv), tip_hi(dv));
        t_h = tip_u32x2(0u, tip_hi(sum));
        a = fn_01e2ba9e(0u, tip_hi(t_h), tip_lo(du), tip_hi(du));
        t_l = fn_01e2ba9e(tip_lo(dv), tip_hi(dv), tip_lo(a), tip_hi(a));
    } else {
        int32_t n = 0;
        uint32_t ax_lo = tip_lo(ax), j, ix_norm, k = 0u, bp_hi, th0_hi, ssh_hi, th2_hi, ph0_hi;
        uint32_t dpl_lo, dpl_hi, dph_lo, dph_hi;
        tk5_u32x2 lu, lv, ss, tl0, ssl, s2, poly, lr, s2h, tl2, ul, uh, pl0, lt1, ql, ph1, lt2, fn_n, tmp;
        if ((ix >> 20) == 0u) {
            tmp = fn_01e2b68a(ax_lo, tip_hi(ax), 0u, 0x43400000u);
            ax_lo = tip_lo(tmp);
            ix = tip_hi(tmp);
            n = -53;
        }
        n += (int32_t)(ix >> 20) - 1023;
        j = ix & 0x000fffffu;
        ix_norm = j | 0x3ff00000u;
        if (j >= 235663u) {
            if (j < 767610u) {
                k = 1u;
            } else {
                ix_norm -= 0x00100000u;
                n += 1;
            }
        }
        bp_hi = k ? 0x3ff80000u : 0x3ff00000u;
        lu = fn_01e2ba9e(ax_lo, ix_norm, 0u, bp_hi);
        tmp = fn_01e2a9fe(0u, bp_hi, ax_lo, ix_norm);
        lv = fn_01e2b094(0u, 0x3ff00000u, tip_lo(tmp), tip_hi(tmp));
        ss = fn_01e2b68a(tip_lo(lu), tip_hi(lu), tip_lo(lv), tip_hi(lv));
        ssh_hi = tip_hi(ss);
        th0_hi = (k << 18) + ((ix_norm >> 1) | 0x20000000u) + 0x00080000u;
        tmp = fn_01e2ba9e(0u, th0_hi, 0u, bp_hi);
        tl0 = fn_01e2ba9e(ax_lo, ix_norm, tip_lo(tmp), tip_hi(tmp));
        tl0 = fn_01e2b68a(tip_lo(tl0), tip_hi(tl0), 0u, ssh_hi);
        tmp = fn_01e2b68a(0u, th0_hi, 0u, ssh_hi);
        tmp = fn_01e2ba9e(tip_lo(lu), tip_hi(lu), tip_lo(tmp), tip_hi(tmp));
        tmp = fn_01e2ba9e(tip_lo(tmp), tip_hi(tmp), tip_lo(tl0), tip_hi(tl0));
        ssl = fn_01e2b68a(tip_lo(lv), tip_hi(lv), tip_lo(tmp), tip_hi(tmp));
        s2 = fn_01e2b68a(tip_lo(ss), ssh_hi, tip_lo(ss), ssh_hi);
        poly = tip_horner_d64(s2, k_pow_log, 6u);
        tmp = fn_01e2b68a(tip_lo(s2), tip_hi(s2), tip_lo(s2), tip_hi(s2));
        tmp = fn_01e2b68a(tip_lo(tmp), tip_hi(tmp), tip_lo(poly), tip_hi(poly));
        lr = fn_01e2a9fe(tip_lo(ss), ssh_hi, 0u, ssh_hi);
        lr = fn_01e2b68a(tip_lo(lr), tip_hi(lr), tip_lo(ssl), tip_hi(ssl));
        lr = fn_01e2a9fe(tip_lo(lr), tip_hi(lr), tip_lo(tmp), tip_hi(tmp));
        s2h = fn_01e2b68a(0u, ssh_hi, 0u, ssh_hi);
        tmp = fn_01e2a9fe(tip_lo(s2h), tip_hi(s2h), 0u, 1074266112u);
        tmp = fn_01e2a9fe(tip_lo(tmp), tip_hi(tmp), tip_lo(lr), tip_hi(lr));
        th2_hi = tip_hi(tmp);
        tmp = fn_01e2a9fe(0u, th2_hi, 0u, 3221749760u);
        tmp = fn_01e2ba9e(tip_lo(tmp), tip_hi(tmp), tip_lo(s2h), tip_hi(s2h));
        tl2 = fn_01e2ba9e(tip_lo(lr), tip_hi(lr), tip_lo(tmp), tip_hi(tmp));
        tl2 = fn_01e2b68a(tip_lo(ss), ssh_hi, tip_lo(tl2), tip_hi(tl2));
        ul = fn_01e2b68a(tip_lo(ssl), tip_hi(ssl), 0u, th2_hi);
        ul = fn_01e2a9fe(tip_lo(ul), tip_hi(ul), tip_lo(tl2), tip_hi(tl2));
        uh = fn_01e2b68a(0u, ssh_hi, 0u, th2_hi);
        tmp = fn_01e2a9fe(tip_lo(uh), tip_hi(uh), tip_lo(ul), tip_hi(ul));
        ph0_hi = tip_hi(tmp);
        tmp = fn_01e2ba9e(0u, ph0_hi, tip_lo(uh), tip_hi(uh));
        pl0 = fn_01e2ba9e(tip_lo(ul), tip_hi(ul), tip_lo(tmp), tip_hi(tmp));
        lt1 = fn_01e2b68a(tip_lo(pl0), tip_hi(pl0), 3694789629u, 1072613129u);
        tmp = fn_01e2b68a(0u, ph0_hi, 341508597u, 3191746528u);
        lt1 = fn_01e2a9fe(tip_lo(lt1), tip_hi(lt1), tip_lo(tmp), tip_hi(tmp));
        dpl_lo = k ? 0x43cfd006u : 0u;
        dpl_hi = k ? 0x3e4cfdebu : 0u;
        dph_lo = k ? 0x40000000u : 0u;
        dph_hi = k ? 0x3fe2b803u : 0u;
        ql = fn_01e2a9fe(dpl_lo, dpl_hi, tip_lo(lt1), tip_hi(lt1));
        ph1 = fn_01e2b68a(0u, ph0_hi, 3758096384u, 1072613129u);
        tmp = fn_01e2a9fe(tip_lo(ph1), tip_hi(ph1), tip_lo(ql), tip_hi(ql));
        lt2 = fn_01e2a9fe(dph_lo, dph_hi, tip_lo(tmp), tip_hi(tmp));
        fn_n = fn_01e2b5c8(n);
        tmp = fn_01e2a9fe(tip_lo(fn_n), tip_hi(fn_n), tip_lo(lt2), tip_hi(lt2));
        t_h = tip_u32x2(0u, tip_hi(tmp));
        tmp = fn_01e2ba9e(0u, tip_hi(t_h), tip_lo(fn_n), tip_hi(fn_n));
        tmp = fn_01e2ba9e(tip_lo(tmp), tip_hi(tmp), dph_lo, dph_hi);
        tmp = fn_01e2ba9e(tip_lo(tmp), tip_hi(tmp), tip_lo(ph1), tip_hi(ph1));
        t_l = fn_01e2ba9e(tip_lo(ql), tip_hi(ql), tip_lo(tmp), tip_hi(tmp));
    }

    u = fn_01e2ba9e(y_lo, y_hi, 0u, y_hi);
    u = fn_01e2b68a(tip_lo(u), tip_hi(u), 0u, tip_hi(t_h));
    v = fn_01e2b68a(tip_lo(t_l), tip_hi(t_l), y_lo, y_hi);
    p_l = fn_01e2a9fe(tip_lo(u), tip_hi(u), tip_lo(v), tip_hi(v));
    p_h = fn_01e2b68a(0u, y_hi, 0u, tip_hi(t_h));
    z = fn_01e2a9fe(tip_lo(p_h), tip_hi(p_h), tip_lo(p_l), tip_hi(p_l));
    sn_hi = ((int32_t)x_hi < 0 && yisint == 1u) ? 0xbff00000u : 0x3ff00000u;

    if ((int32_t)tip_hi(z) >= 1083179008) {
        tk5_u32x2 pl_ov = fn_01e2a9fe(tip_lo(p_l), tip_hi(p_l), 1697350398u, 1016534343u);
        tk5_u32x2 dz = fn_01e2ba9e(tip_lo(z), tip_hi(z), tip_lo(p_h), tip_hi(p_h));
        if ((((tip_hi(z) - 1083179008u) | tip_lo(z)) != 0u) ||
            fn_01e2aff0(tip_lo(pl_ov), tip_hi(pl_ov), tip_lo(dz), tip_hi(dz)) > 0) {
            tk5_u32x2 h = fn_01e2b68a(0u, sn_hi, 2281731484u, 2117592124u);
            return fn_01e2b68a(tip_lo(h), tip_hi(h), 2281731484u, 2117592124u);
        }
    } else if ((tip_hi(z) & 2147482624u) >= 1083231232u) {
        tk5_u32x2 dz = fn_01e2ba9e(tip_lo(z), tip_hi(z), tip_lo(p_h), tip_hi(p_h));
        if ((((tip_hi(z) + 1064252416u) | tip_lo(z)) != 0u) ||
            fn_01e2ae9c(tip_lo(p_l), tip_hi(p_l), tip_lo(dz), tip_hi(dz)) <= 0) {
            tk5_u32x2 ti = fn_01e2b68a(0u, sn_hi, 3271095129u, 27618847u);
            return fn_01e2b68a(tip_lo(ti), tip_hi(ti), 3271095129u, 27618847u);
        }
    }

    iz = tip_hi(z) & 0x7fffffffu;
    if (iz >= 1071644673u) {
        uint32_t t_rnd = tip_hi(z) + (0x00100000u >> ((iz >> 20) - 1022u));
        uint32_t e = (t_rnd >> 20) & 0x7ffu;
        uint32_t m = ((t_rnd & 0x000fffffu) | 0x00100000u) >> (1043u - e);
        uint32_t t_int_hi = t_rnd & ~(0x000fffffu >> (e - 1023u));
        k_exp = ((int32_t)tip_hi(z) < 0) ? -(int32_t)m : (int32_t)m;
        p_h = fn_01e2ba9e(tip_lo(p_h), tip_hi(p_h), 0u, t_int_hi);
    }

    t_hi = tip_hi(fn_01e2a9fe(tip_lo(p_l), tip_hi(p_l), tip_lo(p_h), tip_hi(p_h)));
    v = fn_01e2ba9e(0u, t_hi, tip_lo(p_h), tip_hi(p_h));
    v = fn_01e2ba9e(tip_lo(p_l), tip_hi(p_l), tip_lo(v), tip_hi(v));
    v = fn_01e2b68a(tip_lo(v), tip_hi(v), 4277811695u, 1072049730u);
    u = fn_01e2b68a(0u, t_hi, 212364345u, 3189791841u);
    v = fn_01e2a9fe(tip_lo(v), tip_hi(v), tip_lo(u), tip_hi(u));
    u = fn_01e2b68a(0u, t_hi, 0u, 1072049731u);
    z2 = fn_01e2a9fe(tip_lo(u), tip_hi(u), tip_lo(v), tip_hi(v));
    w = fn_01e2b68a(tip_lo(z2), tip_hi(z2), tip_lo(z2), tip_hi(z2));
    t1 = tip_horner_d64(w, k_pow_exp, 5u);
    t1 = fn_01e2b68a(tip_lo(w), tip_hi(w), tip_lo(t1), tip_hi(t1));
    t1 = fn_01e2ba9e(tip_lo(z2), tip_hi(z2), tip_lo(t1), tip_hi(t1));
    r2 = fn_01e2b68a(tip_lo(z2), tip_hi(z2), tip_lo(t1), tip_hi(t1));
    w2 = fn_01e2a9fe(tip_lo(t1), tip_hi(t1), 0u, 3221225472u);
    r2 = fn_01e2b094(tip_lo(r2), tip_hi(r2), tip_lo(w2), tip_hi(w2));
    w2 = fn_01e2ba9e(tip_lo(z2), tip_hi(z2), tip_lo(u), tip_hi(u));
    w2 = fn_01e2ba9e(tip_lo(v), tip_hi(v), tip_lo(w2), tip_hi(w2));
    r3 = fn_01e2b68a(tip_lo(z2), tip_hi(z2), tip_lo(w2), tip_hi(w2));
    r3 = fn_01e2a9fe(tip_lo(w2), tip_hi(w2), tip_lo(r3), tip_hi(r3));
    r3 = fn_01e2ba9e(tip_lo(r2), tip_hi(r2), tip_lo(r3), tip_hi(r3));
    r3 = fn_01e2ba9e(tip_lo(r3), tip_hi(r3), tip_lo(z2), tip_hi(z2));
    r3 = fn_01e2ba9e(0u, 0x3ff00000u, tip_lo(r3), tip_hi(r3));
    sc_hi = tip_hi(r3) + ((uint32_t)k_exp << 20);
    if (((int32_t)sc_hi >> 20) <= 0)
        scaled = fn_01e2a898(tip_lo(r3), tip_hi(r3), k_exp);
    else
        scaled = tip_u32x2(tip_lo(r3), sc_hi);
    return fn_01e2b68a(0u, sn_hi, tip_lo(scaled), tip_hi(scaled));
}

tk5_u32x2 fn_01e27414(uint32_t x_lo, uint32_t x_hi, uint32_t y_lo, uint32_t y_hi)
    __attribute__((alias("fn_01e280d8")));

extern void *fn_01e15c04(uint32_t size);

/* Stock fn_01e27050: newlib/fdlibm floor(double) via tipped 2a9fe/2aff0 (gate tu00.S:67535). */
tk5_u32x2 fn_01e27050(uint32_t x_lo, uint32_t x_hi)
{
    uint32_t e = (x_hi >> 20) & 0x7ffu;
    int32_t j0 = (int32_t)e - 1023;
    tk5_u32x2 t;

    if (j0 < 20) {
        if (j0 < 0) {
            t = fn_01e2a9fe(x_lo, x_hi, 2281731484u, 2117592124u);
            if (fn_01e2aff0(tip_lo(t), tip_hi(t), 0u, 0u) > 0) {
                if ((int32_t)x_hi >= 0)
                    return tip_u32x2(0u, 0u);
                if (((x_hi & 0x7fffffffu) | x_lo) != 0u)
                    return tip_u32x2(0u, 3220176896u);
            }
            return tip_u32x2(x_lo, x_hi);
        }
        {
            uint32_t i = 0x000fffffu >> j0;
            if (((x_hi & i) | x_lo) == 0u)
                return tip_u32x2(x_lo, x_hi);
            t = fn_01e2a9fe(x_lo, x_hi, 2281731484u, 2117592124u);
            if (fn_01e2aff0(tip_lo(t), tip_hi(t), 0u, 0u) > 0) {
                if ((int32_t)x_hi < 0)
                    x_hi += (0x00100000u >> j0);
                return tip_u32x2(0u, x_hi & ~i);
            }
            return tip_u32x2(x_lo, x_hi);
        }
    }
    if (j0 > 51) {
        t = fn_01e2a9fe(x_lo, x_hi, x_lo, x_hi);
        return (j0 == 1024) ? t : tip_u32x2(x_lo, x_hi);
    }
    {
        uint32_t i = 0xffffffffu >> (j0 - 20);
        if ((x_lo & i) == 0u)
            return tip_u32x2(x_lo, x_hi);
        t = fn_01e2a9fe(x_lo, x_hi, 2281731484u, 2117592124u);
        if (fn_01e2aff0(tip_lo(t), tip_hi(t), 0u, 0u) > 0) {
            if ((int32_t)x_hi < 0) {
                if (j0 == 20) {
                    x_hi += 1u;
                } else {
                    uint32_t add = 1u << (1075u - e);
                    uint32_t j = x_lo + add;
                    if (j < add)
                        x_hi += 1u;
                    x_lo = j;
                }
            }
            x_lo &= ~i;
        }
        return tip_u32x2(x_lo, x_hi);
    }
}

/* Shared quadrant dispatcher for IEEE64 sin (bias=0) and cos (bias=1). */
static tk5_u32x2 tip_trig_d64(uint32_t x_lo, uint32_t x_hi, uint32_t bias)
{
    uint32_t ix = x_hi & 0x7fffffffu;
    uint32_t y[4];
    uint32_t q;
    tk5_u32x2 r;

    if (ix <= 1072243195u)
        return bias ? fn_01e28faa(x_lo, x_hi, 0u, 0u)
                    : fn_01e2a23c(x_lo, x_hi, 0u, 0u, 0u);
    if ((ix >> 20) >= 2047u)
        return fn_01e2ba9e(x_lo, x_hi, x_lo, x_hi);
    q = ((uint32_t)fn_01e28a66(x_lo, x_hi, y) + bias) & 3u;
    r = (q & 1u) ? fn_01e28faa(y[0], y[1], y[2], y[3])
                 : fn_01e2a23c(y[0], y[1], y[2], y[3], 1u);
    return (q & 2u) ? tip_u32x2(tip_lo(r), tip_hi(r) ^ 0x80000000u) : r;
}

/* Stock fn_01e26eae / fn_01e27330 / fn_01e273b6: IEEE64 cos / sin / tan
 * via tipped 28faa/2a23c/2a3a2/2ba9e + extern 28a66 (gates tu00.S:67334, :67857, :67923). */
tk5_u32x2 fn_01e26eae(uint32_t x_lo, uint32_t x_hi)
{
    return tip_trig_d64(x_lo, x_hi, 1u);
}

tk5_u32x2 fn_01e27330(uint32_t x_lo, uint32_t x_hi)
{
    return tip_trig_d64(x_lo, x_hi, 0u);
}

tk5_u32x2 fn_01e273b6(uint32_t x_lo, uint32_t x_hi)
{
    uint32_t ix = x_hi & 0x7fffffffu;
    uint32_t y[4];
    int32_t n;

    if (ix <= 1072243195u)
        return fn_01e2a3a2(x_lo, x_hi, 0u, 0u, 1);
    if ((ix >> 20) >= 2047u)
        return fn_01e2ba9e(x_lo, x_hi, x_lo, x_hi);
    n = fn_01e28a66(x_lo, x_hi, y);
    return fn_01e2a3a2(y[0], y[1], y[2], y[3], 1 - ((n << 1) & 2));
}

/* Stock fn_01e19b42: HRM/HRV Hamming-windowed sinc FIR filter constructor
 * via tipped float32 ops + extern malloc wrapper 15c04 (gate tu00.S:46468). */
void *fn_01e19b42(int32_t order, uint32_t cutoff_f32, uint32_t fs_f32)
{
    typedef struct {
        uint32_t *coeff;
        uint32_t *hist;
        uint16_t idx;
        uint16_t taps;
        uint8_t full;
        uint8_t ok;
        uint16_t pad;
    } tk5_fir_t;

    tk5_fir_t *f;
    uint16_t taps;
    uint32_t wc, half, denom, sum, i;

    if (order < 1)
        return (void *)0;
    f = (tk5_fir_t *)fn_01e15c04(16u);
    if (!f)
        return (void *)0;
    f->ok = 0u;
    taps = (uint16_t)((order & 1) + order + 1);
    f->taps = taps;
    f->coeff = (uint32_t *)fn_01e15c04((uint32_t)taps * 4u);
    f->hist = (uint32_t *)fn_01e15c04((uint32_t)taps * 4u);
    f->idx = 0u;
    f->full = 0u;
    if (f->coeff && f->hist)
        f->ok = 1u;
    else if (!f->ok)
        return f;

    wc = fn_01e2b95c(fn_01e2b3c2(cutoff_f32, fs_f32), 1086918619u);
    half = fn_01e2bd84((uint32_t)(taps >> 1));
    for (i = 0u; i < (uint32_t)taps; ++i) {
        uint32_t fi = fn_01e2b602((int32_t)i);
        uint32_t d = fn_01e2baa6(fi, half);
        uint32_t ad = (fn_01e2b032(d, 0u) < 0) ? fn_01e2baa6(half, fi) : d;
        f->coeff[i] = (fn_01e2b08e(ad, 897988541u) < 0)
                          ? wc
                          : fn_01e2b3c2(fn_01e271b6(fn_01e2b95c(wc, d)), d);
    }

    denom = fn_01e2ad0c(fn_01e2bd84((uint32_t)taps), 3212836864u);
    for (i = 0u; i < (uint32_t)taps; ++i) {
        uint32_t t = fn_01e2ad0c(fn_01e2b3c2(fn_01e2b602((int32_t)i), denom), 3204448256u);
        uint32_t w = fn_01e2ad0c(fn_01e2b95c(fn_01e26fc8(fn_01e2b95c(t, 1086918619u)), 1055622431u),
                                 1057635697u);
        f->coeff[i] = fn_01e2b95c(f->coeff[i], w);
    }

    sum = 0u;
    for (i = 0u; i < (uint32_t)taps; ++i)
        sum = fn_01e2ad0c(sum, f->coeff[i]);
    if (fn_01e2b08c(sum, 0u) != 0) {
        for (i = 0u; i < (uint32_t)taps; ++i)
            f->coeff[i] = fn_01e2b3c2(f->coeff[i], sum);
    }
    return f;
}

extern const uint32_t ro_01e39ba8[];
extern const int32_t ro_01e39c28[];
extern const uint32_t ro_01e39f70[];
extern const int32_t ro_01e39ff0[];
extern const int32_t ro_01e3a0f8[];
extern const uint32_t ro_01e3a104[];
extern const int32_t ro_01e3a130[];
extern const uint32_t ro_01e3a140[];

/* Stock fn_01e27d7a: newlib/fdlibm __ieee754_rem_pio2f (gate tu02.S:852). */
int32_t fn_01e27d7a(uint32_t x, uint32_t *y)
{
    uint32_t ix = x & 0x7fffffffu;
    int32_t n;

    if (ix <= 1061752792u) {
        y[0] = x;
        y[1] = 0u;
        return 0;
    }
    if (ix <= 1075235811u) {
        uint32_t s = ((int32_t)x > 0) ? 0x80000000u : 0u;
        uint32_t z = fn_01e2ad0c(x, 1070141312u ^ s);
        uint32_t t;
        if ((x & 2147483632u) == 1070141392u) {
            z = fn_01e2ad0c(z, 926237696u ^ s);
            t = 780509960u ^ s;
        } else {
            t = 926237763u ^ s;
        }
        y[0] = fn_01e2ad0c(z, t);
        y[1] = fn_01e2ad0c(t, fn_01e2baa6(z, y[0]));
        return ((int32_t)x > 0) ? 1 : -1;
    }
    if (ix <= 1128861568u) {
        uint32_t t = fn_01e2703a(x);
        uint32_t fn, r, w;
        n = fn_01e2b57c(fn_01e2ad0c(fn_01e2b95c(t, 1059256708u), 1056964608u));
        fn = fn_01e2b602(n);
        r = fn_01e2ad0c(t, fn_01e2b95c(fn, 3217624960u));
        w = fn_01e2b95c(fn, 926237763u);
        y[0] = fn_01e2baa6(r, w);
        if (n > 31 || (x & 2147483392u) == ro_01e39ba8[n - 1]) {
            uint32_t j = ix >> 23;
            if ((int32_t)(j - ((y[0] >> 23) & 0xffu)) >= 9) {
                uint32_t w1 = fn_01e2b95c(fn, 926237696u);
                uint32_t r1 = fn_01e2baa6(r, w1);
                w = fn_01e2baa6(fn_01e2b95c(fn, 780509960u),
                                fn_01e2baa6(fn_01e2baa6(r, r1), w1));
                y[0] = fn_01e2baa6(r1, w);
                r = r1;
                if ((int32_t)(j - ((y[0] >> 23) & 0xffu)) >= 26) {
                    uint32_t w2 = fn_01e2b95c(fn, 780509952u);
                    uint32_t r2 = fn_01e2baa6(r, w2);
                    w = fn_01e2baa6(fn_01e2b95c(fn, 613232946u),
                                    fn_01e2baa6(fn_01e2baa6(r, r2), w2));
                    y[0] = fn_01e2baa6(r2, w);
                    r = r2;
                }
            }
        }
        y[1] = fn_01e2baa6(fn_01e2baa6(r, y[0]), w);
    } else if (ix >= 2139095040u) {
        uint32_t nanv = fn_01e2baa6(x, x);
        y[0] = nanv;
        y[1] = nanv;
        return 0;
    } else {
        uint32_t tx[3];
        int32_t e0 = (int32_t)(ix >> 23) - 134;
        uint32_t z = ix - ((uint32_t)e0 << 23);
        int32_t i, nx;
        for (i = 0; i < 2; ++i) {
            tx[i] = fn_01e2b602(fn_01e2b57c(z));
            z = fn_01e2b95c(fn_01e2baa6(z, tx[i]), 1132462080u);
        }
        tx[2] = z;
        nx = 3;
        while (fn_01e2b08c(tx[nx - 1], 0u) == 0)
            --nx;
        n = fn_01e2927c(tx, y, e0, nx, 2, ro_01e39c28);
    }
    if ((int32_t)x < 0) {
        y[0] = fn_01e2baa6(0x80000000u, y[0]);
        y[1] = fn_01e2baa6(0x80000000u, y[1]);
        n = -n;
    }
    return n;
}

/* Stock fn_01e28a66: newlib/fdlibm __ieee754_rem_pio2 (gate tu02.S:2124). */
int32_t fn_01e28a66(uint32_t x_lo, uint32_t x_hi, uint32_t *y)
{
    uint32_t ix = x_hi & 0x7fffffffu;
    int32_t n;

    if (ix <= 1072243195u) {
        y[0] = x_lo;
        y[1] = x_hi;
        y[2] = 0u;
        y[3] = 0u;
        return 0;
    }
    if (ix <= 1073928571u) {
        uint32_t s = ((int32_t)x_hi > 0) ? 0x80000000u : 0u;
        tk5_u32x2 z = fn_01e2a9fe(x_lo, x_hi, 1413480448u, 1073291771u ^ s);
        tk5_u32x2 t, y0, y1;
        if (ix == 1073291771u) {
            z = fn_01e2a9fe(tip_lo(z), tip_hi(z), 442499072u, 1037087841u ^ s);
            t = tip_u32x2(771977331u, 1000544650u ^ s);
        } else {
            t = tip_u32x2(442655537u, 1037087841u ^ s);
        }
        y0 = fn_01e2a9fe(tip_lo(z), tip_hi(z), tip_lo(t), tip_hi(t));
        y[0] = tip_lo(y0);
        y[1] = tip_hi(y0);
        y1 = fn_01e2ba9e(tip_lo(z), tip_hi(z), tip_lo(y0), tip_hi(y0));
        y1 = fn_01e2a9fe(tip_lo(t), tip_hi(t), tip_lo(y1), tip_hi(y1));
        y[2] = tip_lo(y1);
        y[3] = tip_hi(y1);
        return ((int32_t)x_hi > 0) ? 1 : -1;
    }
    if (ix <= 1094263291u) {
        tk5_u32x2 t = fn_01e26f3a(x_lo, x_hi);
        tk5_u32x2 q = fn_01e2b68a(tip_lo(t), tip_hi(t), 1841940611u, 1071931184u);
        tk5_u32x2 fn, p, r, w, y0, y1;
        q = fn_01e2a9fe(tip_lo(q), tip_hi(q), 0u, 1071644672u);
        n = fn_01e2b538(tip_lo(q), tip_hi(q));
        fn = fn_01e2b5c8(n);
        p = fn_01e2b68a(tip_lo(fn), tip_hi(fn), 1413480448u, 3220775419u);
        r = fn_01e2a9fe(tip_lo(t), tip_hi(t), tip_lo(p), tip_hi(p));
        w = fn_01e2b68a(tip_lo(fn), tip_hi(fn), 442655537u, 1037087841u);
        y0 = fn_01e2ba9e(tip_lo(r), tip_hi(r), tip_lo(w), tip_hi(w));
        y[0] = tip_lo(y0);
        y[1] = tip_hi(y0);
        if (n > 31 || ix == ro_01e39f70[n - 1]) {
            uint32_t j = ix >> 20;
            if ((int32_t)(j - ((tip_hi(y0) >> 20) & 0x7ffu)) >= 17) {
                tk5_u32x2 w1 = fn_01e2b68a(tip_lo(fn), tip_hi(fn), 442499072u, 1037087841u);
                tk5_u32x2 r1 = fn_01e2ba9e(tip_lo(r), tip_hi(r), tip_lo(w1), tip_hi(w1));
                tk5_u32x2 d1 = fn_01e2ba9e(tip_lo(r), tip_hi(r), tip_lo(r1), tip_hi(r1));
                d1 = fn_01e2ba9e(tip_lo(d1), tip_hi(d1), tip_lo(w1), tip_hi(w1));
                w = fn_01e2b68a(tip_lo(fn), tip_hi(fn), 771977331u, 1000544650u);
                w = fn_01e2ba9e(tip_lo(w), tip_hi(w), tip_lo(d1), tip_hi(d1));
                y0 = fn_01e2ba9e(tip_lo(r1), tip_hi(r1), tip_lo(w), tip_hi(w));
                y[0] = tip_lo(y0);
                y[1] = tip_hi(y0);
                r = r1;
                if ((int32_t)(j - ((tip_hi(y0) >> 20) & 0x7ffu)) >= 50) {
                    tk5_u32x2 w2 = fn_01e2b68a(tip_lo(fn), tip_hi(fn), 771751936u, 1000544650u);
                    tk5_u32x2 r2 = fn_01e2ba9e(tip_lo(r), tip_hi(r), tip_lo(w2), tip_hi(w2));
                    tk5_u32x2 d2 = fn_01e2ba9e(tip_lo(r), tip_hi(r), tip_lo(r2), tip_hi(r2));
                    d2 = fn_01e2ba9e(tip_lo(d2), tip_hi(d2), tip_lo(w2), tip_hi(w2));
                    w = fn_01e2b68a(tip_lo(fn), tip_hi(fn), 622873025u, 964395930u);
                    w = fn_01e2ba9e(tip_lo(w), tip_hi(w), tip_lo(d2), tip_hi(d2));
                    y0 = fn_01e2ba9e(tip_lo(r2), tip_hi(r2), tip_lo(w), tip_hi(w));
                    y[0] = tip_lo(y0);
                    y[1] = tip_hi(y0);
                    r = r2;
                }
            }
        }
        y1 = fn_01e2ba9e(tip_lo(r), tip_hi(r), y[0], y[1]);
        y1 = fn_01e2ba9e(tip_lo(y1), tip_hi(y1), tip_lo(w), tip_hi(w));
        y[2] = tip_lo(y1);
        y[3] = tip_hi(y1);
    } else if ((ix >> 20) >= 2047u) {
        tk5_u32x2 nanv = fn_01e2ba9e(x_lo, x_hi, x_lo, x_hi);
        y[0] = tip_lo(nanv);
        y[1] = tip_hi(nanv);
        y[2] = tip_lo(nanv);
        y[3] = tip_hi(nanv);
        return 0;
    } else {
        uint32_t tx[6];
        int32_t e0 = (int32_t)(ix >> 20) - 1046;
        uint32_t z_lo = x_lo;
        uint32_t z_hi = ix - ((uint32_t)e0 << 20);
        int32_t i, nx;
        for (i = 0; i < 2; ++i) {
            tk5_u32x2 ti = fn_01e2b5c8(fn_01e2b538(z_lo, z_hi));
            tk5_u32x2 zn;
            tx[2 * i] = tip_lo(ti);
            tx[2 * i + 1] = tip_hi(ti);
            zn = fn_01e2ba9e(z_lo, z_hi, tip_lo(ti), tip_hi(ti));
            zn = fn_01e2b68a(tip_lo(zn), tip_hi(zn), 0u, 1097859072u);
            z_lo = tip_lo(zn);
            z_hi = tip_hi(zn);
        }
        tx[4] = z_lo;
        tx[5] = z_hi;
        nx = 3;
        while (fn_01e2afea(tx[2 * (nx - 1)], tx[2 * (nx - 1) + 1], 0u, 0u) == 0)
            --nx;
        n = fn_01e29b40(tx, y, e0, nx, 2, ro_01e39ff0);
    }
    if ((int32_t)x_hi < 0) {
        tk5_u32x2 ny0 = fn_01e2ba9e(0u, 0x80000000u, y[0], y[1]);
        tk5_u32x2 ny1 = fn_01e2ba9e(0u, 0x80000000u, y[2], y[3]);
        y[0] = tip_lo(ny0);
        y[1] = tip_hi(ny0);
        y[2] = tip_lo(ny1);
        y[3] = tip_hi(ny1);
        n = -n;
    }
    return n;
}

/* Stock fn_01e2927c: newlib/fdlibm __kernel_rem_pio2f (gate tu02.S:2908). */
int32_t fn_01e2927c(const uint32_t *x, uint32_t *y, int32_t e0, int32_t nx, int32_t prec,
                    const int32_t *ipio2)
{
    int32_t jk = ro_01e3a0f8[prec];
    int32_t jp = jk;
    int32_t jx = nx - 1;
    int32_t jv = (e0 - 3) / 8;
    int32_t q0, j, m, i, k, jz, n, ih;
    uint32_t f[20], q[20], fq[20];
    int32_t iq[20];
    uint32_t z, fw;

    if (jv < 0)
        jv = 0;
    q0 = e0 - 8 * (jv + 1);
    j = jv - jx;
    m = jx + jk;
    for (i = 0; i <= m; ++i, ++j)
        f[i] = (j < 0) ? 0u : fn_01e2b602(ipio2[j]);

    for (i = 0; i <= jk; ++i) {
        fw = 0u;
        for (j = 0; j <= jx; ++j)
            fw = fn_01e2ad0c(fw, fn_01e2b95c(x[j], f[jx + i - j]));
        q[i] = fw;
    }
    jz = jk;

recompute:
    for (i = 0, j = jz, z = q[jz]; j > 0; --j, ++i) {
        fw = fn_01e2b602(fn_01e2b57c(fn_01e2b95c(z, 998244352u)));
        iq[i] = fn_01e2b57c(fn_01e2ad0c(z, fn_01e2b95c(fw, 3279945728u)));
        z = fn_01e2ad0c(fw, q[j - 1]);
    }

    z = fn_01e2a7e4(z, q0);
    z = fn_01e2ad0c(z, fn_01e2b95c(fn_01e2a750(fn_01e2b95c(z, 1040187392u)), 3238002688u));
    n = fn_01e2b57c(z);
    z = fn_01e2baa6(z, fn_01e2b602(n));
    ih = 0;
    if (q0 > 0) {
        i = iq[jz - 1] >> (8 - q0);
        n += i;
        iq[jz - 1] -= i << (8 - q0);
        ih = iq[jz - 1] >> (7 - q0);
    } else if (q0 == 0) {
        ih = iq[jz - 1] >> 8;
    } else if (fn_01e2b032(z, 1056964608u) >= 0) {
        ih = 2;
    }

    if (ih > 0) {
        int32_t carry = 0;
        n += 1;
        for (i = 0; i < jz; ++i) {
            j = iq[i];
            if (carry == 0) {
                if (j != 0) {
                    carry = 1;
                    iq[i] = 256 - j;
                }
            } else {
                iq[i] = 255 - j;
            }
        }
        if (q0 > 0) {
            if (q0 == 1)
                iq[jz - 1] &= 127;
            else if (q0 == 2)
                iq[jz - 1] &= 63;
        }
        if (ih == 2) {
            z = fn_01e2baa6(1065353216u, z);
            if (carry != 0)
                z = fn_01e2baa6(z, fn_01e2a7e4(1065353216u, q0));
        }
    }

    if (fn_01e2b090(z, 0u) == 0) {
        j = 0;
        for (i = jz - 1; i >= jk; --i)
            j |= iq[i];
        if (j == 0) {
            for (k = 1; iq[jk - k] == 0; ++k) {
            }
            for (i = jz + 1; i <= jz + k; ++i) {
                f[jx + i] = fn_01e2b602(ipio2[jv + i]);
                fw = 0u;
                for (j = 0; j <= jx; ++j)
                    fw = fn_01e2ad0c(fw, fn_01e2b95c(x[j], f[jx + i - j]));
                q[i] = fw;
            }
            jz += k;
            goto recompute;
        }
        jz -= 1;
        q0 -= 8;
        while (iq[jz] == 0) {
            jz -= 1;
            q0 -= 8;
        }
    } else {
        z = fn_01e2a7e4(z, -q0);
        if (fn_01e2b032(z, 1132462080u) >= 0) {
            fw = fn_01e2b602(fn_01e2b57c(fn_01e2b95c(z, 998244352u)));
            iq[jz] = fn_01e2b57c(fn_01e2ad0c(z, fn_01e2b95c(fw, 3279945728u)));
            jz += 1;
            q0 += 8;
            iq[jz] = fn_01e2b57c(fw);
        } else {
            iq[jz] = fn_01e2b57c(z);
        }
    }

    fw = fn_01e2a7e4(1065353216u, q0);
    for (i = jz; i >= 0; --i) {
        q[i] = fn_01e2b95c(fw, fn_01e2b602(iq[i]));
        fw = fn_01e2b95c(fw, 998244352u);
    }

    for (i = jz; i >= 0; --i) {
        fw = 0u;
        for (k = 0; k <= jp && k <= jz - i; ++k)
            fw = fn_01e2ad0c(fw, fn_01e2b95c(ro_01e3a104[k], q[i + k]));
        fq[jz - i] = fw;
    }

    switch (prec) {
    case 0:
        fw = 0u;
        for (i = jz; i >= 0; --i)
            fw = fn_01e2ad0c(fw, fq[i]);
        y[0] = (ih == 0) ? fw : fn_01e2baa6(0x80000000u, fw);
        break;
    case 1:
    case 2:
        fw = 0u;
        for (i = jz; i >= 0; --i)
            fw = fn_01e2ad0c(fw, fq[i]);
        y[0] = (ih == 0) ? fw : fn_01e2baa6(0x80000000u, fw);
        fw = fn_01e2baa6(fq[0], fw);
        for (i = 1; i <= jz; ++i)
            fw = fn_01e2ad0c(fw, fq[i]);
        y[1] = (ih == 0) ? fw : fn_01e2baa6(0x80000000u, fw);
        break;
    case 3:
        for (i = jz; i > 0; --i) {
            fw = fn_01e2ad0c(fq[i - 1], fq[i]);
            fq[i] = fn_01e2ad0c(fq[i], fn_01e2baa6(fq[i - 1], fw));
            fq[i - 1] = fw;
        }
        for (i = jz; i > 1; --i) {
            fw = fn_01e2ad0c(fq[i - 1], fq[i]);
            fq[i] = fn_01e2ad0c(fq[i], fn_01e2baa6(fq[i - 1], fw));
            fq[i - 1] = fw;
        }
        fw = 0u;
        for (i = jz; i >= 2; --i)
            fw = fn_01e2ad0c(fw, fq[i]);
        if (ih == 0) {
            y[0] = fq[0];
            y[1] = fq[1];
            y[2] = fw;
        } else {
            y[0] = fq[0] ^ 0x80000000u;
            y[1] = fn_01e2baa6(0x80000000u, fq[1]);
            y[2] = fw ^ 0x80000000u;
        }
        break;
    default:
        break;
    }
    return n & 7;
}

/* Stock fn_01e29b40: newlib/fdlibm __kernel_rem_pio2 (gate tu02.S:3762). */
int32_t fn_01e29b40(const uint32_t *x, uint32_t *y, int32_t e0, int32_t nx, int32_t prec,
                    const int32_t *ipio2)
{
    int32_t jk = ro_01e3a130[prec];
    int32_t jp = jk;
    int32_t jx = nx - 1;
    int32_t jv = (e0 - 3) / 24;
    int32_t q0, j, m, i, k, jz, n, ih;
    tk5_u32x2 f[20], q[20], fq[20];
    int32_t iq[20];
    tk5_u32x2 z, fw;

    if (jv < 0)
        jv = 0;
    q0 = e0 - 24 * (jv + 1);
    j = jv - jx;
    m = jx + jk;
    for (i = 0; i <= m; ++i, ++j)
        f[i] = (j < 0) ? tip_u32x2(0u, 0u) : fn_01e2b5c8(ipio2[j]);

    for (i = 0; i <= jk; ++i) {
        fw = tip_u32x2(0u, 0u);
        for (j = 0; j <= jx; ++j) {
            tk5_u32x2 p = fn_01e2b68a(x[2 * j], x[2 * j + 1],
                                      tip_lo(f[jx + i - j]), tip_hi(f[jx + i - j]));
            fw = fn_01e2a9fe(tip_lo(fw), tip_hi(fw), tip_lo(p), tip_hi(p));
        }
        q[i] = fw;
    }
    jz = jk;

recompute:
    for (i = 0, j = jz, z = q[jz]; j > 0; --j, ++i) {
        tk5_u32x2 t = fn_01e2b68a(tip_lo(z), tip_hi(z), 0u, 1047527424u);
        fw = fn_01e2b5c8(fn_01e2b538(tip_lo(t), tip_hi(t)));
        t = fn_01e2b68a(tip_lo(fw), tip_hi(fw), 0u, 3245342720u);
        t = fn_01e2a9fe(tip_lo(z), tip_hi(z), tip_lo(t), tip_hi(t));
        iq[i] = fn_01e2b538(tip_lo(t), tip_hi(t));
        z = fn_01e2a9fe(tip_lo(fw), tip_hi(fw), tip_lo(q[j - 1]), tip_hi(q[j - 1]));
    }

    z = fn_01e2a898(tip_lo(z), tip_hi(z), q0);
    {
        tk5_u32x2 t = fn_01e2b68a(tip_lo(z), tip_hi(z), 0u, 1069547520u);
        t = fn_01e27050(tip_lo(t), tip_hi(t));
        t = fn_01e2b68a(tip_lo(t), tip_hi(t), 0u, 3223322624u);
        z = fn_01e2a9fe(tip_lo(z), tip_hi(z), tip_lo(t), tip_hi(t));
    }
    n = fn_01e2b538(tip_lo(z), tip_hi(z));
    {
        tk5_u32x2 fn = fn_01e2b5c8(n);
        z = fn_01e2ba9e(tip_lo(z), tip_hi(z), tip_lo(fn), tip_hi(fn));
    }
    ih = 0;
    if (q0 > 0) {
        i = iq[jz - 1] >> (24 - q0);
        n += i;
        iq[jz - 1] -= i << (24 - q0);
        ih = iq[jz - 1] >> (23 - q0);
    } else if (q0 == 0) {
        ih = iq[jz - 1] >> 23;
    } else if (fn_01e2af24(tip_lo(z), tip_hi(z), 0u, 1071644672u) >= 0) {
        ih = 2;
    }

    if (ih > 0) {
        int32_t carry = 0;
        n += 1;
        for (i = 0; i < jz; ++i) {
            j = iq[i];
            if (carry == 0) {
                if (j != 0) {
                    carry = 1;
                    iq[i] = 16777216 - j;
                }
            } else {
                iq[i] = 16777215 - j;
            }
        }
        if (q0 > 0) {
            if (q0 == 1)
                iq[jz - 1] &= 8388607;
            else if (q0 == 2)
                iq[jz - 1] &= 4194303;
        }
        if (ih == 2) {
            z = fn_01e2ba9e(0u, 1072693248u, tip_lo(z), tip_hi(z));
            if (carry != 0) {
                tk5_u32x2 s = fn_01e2a898(0u, 1072693248u, q0);
                z = fn_01e2ba9e(tip_lo(z), tip_hi(z), tip_lo(s), tip_hi(s));
            }
        }
    }

    if (fn_01e2afee(tip_lo(z), tip_hi(z), 0u, 0u) == 0) {
        j = 0;
        for (i = jz - 1; i >= jk; --i)
            j |= iq[i];
        if (j == 0) {
            for (k = 1; iq[jk - k] == 0; ++k) {
            }
            for (i = jz + 1; i <= jz + k; ++i) {
                f[jx + i] = fn_01e2b5c8(ipio2[jv + i]);
                fw = tip_u32x2(0u, 0u);
                for (j = 0; j <= jx; ++j) {
                    tk5_u32x2 p = fn_01e2b68a(x[2 * j], x[2 * j + 1],
                                              tip_lo(f[jx + i - j]), tip_hi(f[jx + i - j]));
                    fw = fn_01e2a9fe(tip_lo(fw), tip_hi(fw), tip_lo(p), tip_hi(p));
                }
                q[i] = fw;
            }
            jz += k;
            goto recompute;
        }
        jz -= 1;
        q0 -= 24;
        while (iq[jz] == 0) {
            jz -= 1;
            q0 -= 24;
        }
    } else {
        z = fn_01e2a898(tip_lo(z), tip_hi(z), -q0);
        if (fn_01e2af24(tip_lo(z), tip_hi(z), 0u, 1097859072u) >= 0) {
            tk5_u32x2 t = fn_01e2b68a(tip_lo(z), tip_hi(z), 0u, 1047527424u);
            fw = fn_01e2b5c8(fn_01e2b538(tip_lo(t), tip_hi(t)));
            t = fn_01e2b68a(tip_lo(fw), tip_hi(fw), 0u, 3245342720u);
            t = fn_01e2a9fe(tip_lo(z), tip_hi(z), tip_lo(t), tip_hi(t));
            iq[jz] = fn_01e2b538(tip_lo(t), tip_hi(t));
            jz += 1;
            q0 += 24;
            iq[jz] = fn_01e2b538(tip_lo(fw), tip_hi(fw));
        } else {
            iq[jz] = fn_01e2b538(tip_lo(z), tip_hi(z));
        }
    }

    fw = fn_01e2a898(0u, 1072693248u, q0);
    for (i = jz; i >= 0; --i) {
        tk5_u32x2 fi = fn_01e2b5c8(iq[i]);
        q[i] = fn_01e2b68a(tip_lo(fw), tip_hi(fw), tip_lo(fi), tip_hi(fi));
        fw = fn_01e2b68a(tip_lo(fw), tip_hi(fw), 0u, 1047527424u);
    }

    for (i = jz; i >= 0; --i) {
        fw = tip_u32x2(0u, 0u);
        for (k = 0; k <= jp && k <= jz - i; ++k) {
            tk5_u32x2 p = fn_01e2b68a(ro_01e3a140[2 * k], ro_01e3a140[2 * k + 1],
                                      tip_lo(q[i + k]), tip_hi(q[i + k]));
            fw = fn_01e2a9fe(tip_lo(fw), tip_hi(fw), tip_lo(p), tip_hi(p));
        }
        fq[jz - i] = fw;
    }

    switch (prec) {
    case 0:
        fw = tip_u32x2(0u, 0u);
        for (i = jz; i >= 0; --i)
            fw = fn_01e2a9fe(tip_lo(fw), tip_hi(fw), tip_lo(fq[i]), tip_hi(fq[i]));
        if (ih != 0)
            fw = fn_01e2ba9e(0u, 0x80000000u, tip_lo(fw), tip_hi(fw));
        y[0] = tip_lo(fw);
        y[1] = tip_hi(fw);
        break;
    case 1:
    case 2: {
        tk5_u32x2 y0;
        fw = tip_u32x2(0u, 0u);
        for (i = jz; i >= 0; --i)
            fw = fn_01e2a9fe(tip_lo(fw), tip_hi(fw), tip_lo(fq[i]), tip_hi(fq[i]));
        y0 = (ih == 0) ? fw : fn_01e2ba9e(0u, 0x80000000u, tip_lo(fw), tip_hi(fw));
        y[0] = tip_lo(y0);
        y[1] = tip_hi(y0);
        fw = fn_01e2ba9e(tip_lo(fq[0]), tip_hi(fq[0]), tip_lo(fw), tip_hi(fw));
        for (i = 1; i <= jz; ++i)
            fw = fn_01e2a9fe(tip_lo(fw), tip_hi(fw), tip_lo(fq[i]), tip_hi(fq[i]));
        if (ih != 0)
            fw = fn_01e2ba9e(0u, 0x80000000u, tip_lo(fw), tip_hi(fw));
        y[2] = tip_lo(fw);
        y[3] = tip_hi(fw);
        break;
    }
    case 3:
        for (i = jz; i > 0; --i) {
            tk5_u32x2 d;
            fw = fn_01e2a9fe(tip_lo(fq[i - 1]), tip_hi(fq[i - 1]), tip_lo(fq[i]), tip_hi(fq[i]));
            d = fn_01e2ba9e(tip_lo(fq[i - 1]), tip_hi(fq[i - 1]), tip_lo(fw), tip_hi(fw));
            fq[i] = fn_01e2a9fe(tip_lo(fq[i]), tip_hi(fq[i]), tip_lo(d), tip_hi(d));
            fq[i - 1] = fw;
        }
        for (i = jz; i > 1; --i) {
            tk5_u32x2 d;
            fw = fn_01e2a9fe(tip_lo(fq[i - 1]), tip_hi(fq[i - 1]), tip_lo(fq[i]), tip_hi(fq[i]));
            d = fn_01e2ba9e(tip_lo(fq[i - 1]), tip_hi(fq[i - 1]), tip_lo(fw), tip_hi(fw));
            fq[i] = fn_01e2a9fe(tip_lo(fq[i]), tip_hi(fq[i]), tip_lo(d), tip_hi(d));
            fq[i - 1] = fw;
        }
        fw = tip_u32x2(0u, 0u);
        for (i = jz; i >= 2; --i)
            fw = fn_01e2a9fe(tip_lo(fw), tip_hi(fw), tip_lo(fq[i]), tip_hi(fq[i]));
        y[0] = tip_lo(fq[0]);
        y[1] = tip_hi(fq[0]) ^ ((ih != 0) ? 0x80000000u : 0u);
        y[2] = tip_lo(fq[1]);
        y[3] = tip_hi(fq[1]) ^ ((ih != 0) ? 0x80000000u : 0u);
        y[4] = tip_lo(fw);
        y[5] = tip_hi(fw) ^ ((ih != 0) ? 0x80000000u : 0u);
        break;
    default:
        break;
    }
    return n & 7;
}

/* __udivdi3 wrapper -> fn_01e2babe (dissolves final gate in 10_text1_tu09.S). */
tk5_u32x2 fn_01e2baae(uint32_t n_lo, uint32_t n_hi, uint32_t d_lo, uint32_t d_hi)
{
    return fn_01e2babe(n_lo, n_hi, d_lo, d_hi, (uint32_t *)0);
}

/* System init table & task loop (dissolves 100% of 10_text1_tu17.S). */
extern const uint8_t ro_01e35e24[];
extern const uint8_t ro_01e35e28[];
extern const uint8_t ro_01e35e30[];
extern const uint8_t ro_01e35e40[];
extern const uint8_t ro_01e35e44[];
extern const char ro_01e37836[];
extern void fn_01e13f40(void);
extern void fn_01e33faa(void);
extern void fn_01e14340(void);
extern void fn_01e35c20(int *msg);

static void tip_run_init_table(uintptr_t start, uintptr_t end)
{
    typedef void (*init_fn_t)(void);
    while (start < end) {
        (*(const init_fn_t *)start)();
        start += 4u;
    }
}

void fn_01e35cc2(void)
{
    uintptr_t p;

    tip_run_init_table((uintptr_t)ro_01e35e28, (uintptr_t)ro_01e35e30);
    tip_run_init_table((uintptr_t)ro_01e35e40, (uintptr_t)ro_01e35e44);
    fn_01e13f40();
    tip_run_init_table((uintptr_t)ro_01e35e24, (uintptr_t)ro_01e35e28);
    tip_run_init_table((uintptr_t)ro_01e35e30, (uintptr_t)ro_01e35e40);

    {
        uintptr_t head = (uintptr_t)g_ram_0a40;
        ((uintptr_t *)head)[0] = head;
        ((uintptr_t *)head)[1] = head;
    }
    rom_os_mutex_create(g_ram_334c);

    for (p = (uintptr_t)g_ram_1108; p < (uintptr_t)g_ram_1148; p += 32u) {
        void **node = (void **)(p + 16u);
        node[0] = node;
        node[1] = node;
    }

    fn_01e33faa();
    fn_01e14340();
}

void fn_01e35d8a(void)
{
    int msg[32];

    fn_01e35cc2();
    for (;;) {
        if (rom_os_taskq_pend(ro_01e37836, msg, 32) == 13)
            fn_01e35c20(msg);
    }
}

/* Crypto slot copy & MMIO control (dissolves 100% of 30_text2_tu02.S). */
extern void fn_02005860(void);
extern void fn_02005864(void);

void fn_01e42baa(const uint8_t *src, uint8_t *dst)
{
    const uint8_t *s = src + 92;
    const uint32_t *tbl = (const uint32_t *)g_ram_4ce0;
    uint32_t key;
    uint32_t i;

    dst[8] = (uint8_t)((dst[8] & 0x80u) | (s[0] & 0x7Fu));
    dst[9] = s[1];
    dst[10] = s[2];
    *(uint16_t *)(dst + 12) = *(const uint16_t *)(s + 4);
    *(uint32_t *)(dst + 16) = *(const uint32_t *)(s + 20);
    key = *(const uint32_t *)(s + 116);
    for (i = 0u; i < 8u; ++i) {
        if (tbl[i] == key) {
            rom_memcpy(g_ram_4ce0 + 64, dst, 20u);
            g_ram_4ce0[65] = (uint8_t)i;
            return;
        }
    }
}

void fn_01e42c0c(void) {}

void fn_01e42c1c(void)
{
    volatile uint32_t *reg = (volatile uint32_t *)0x1c0000u;

    reg[1] &= ~1u;
    reg[0] |= 132u;
    while ((reg[0] & 256u) != 0u)
        ;
}

void fn_01e42c32(const uint8_t *ctx)
{
    fn_02005860();
    if (((*(volatile uint32_t *)0x1c0004u >> 12) & 0xFu) == (uint32_t)ctx[564])
        fn_01e42c1c();
    fn_02005864();
}

void fn_01e42c56(const uint8_t *ctx)
{
    volatile uint32_t *reg = (volatile uint32_t *)0x1c0004u;

    fn_02005860();
    *reg = ((uint32_t)ctx[564] << 12) | ((uint32_t)(*(const uint16_t *)(ctx + 566)) << 1);
    *reg |= 1u;
    fn_02005864();
}

/* BLE format-string length calculator (CLOSED 94i leaf in 10_text1_tu00.S). */
int32_t fn_01e15452(const char *fmt, const uint32_t *args)
{
    int32_t len = 0;

    if (!fmt || *fmt == '\0')
        return 0;
    for (;;) {
        int32_t ch = (int8_t)*fmt;
        if (ch > 'a') {
            if (ch == 'b') {
                len = (int32_t)(int8_t)fmt[1] * 10 + (int32_t)(int8_t)fmt[2] - 528;
                fmt += 2;
                if (len != 0)
                    args += (uint32_t)len;
            } else if (ch == 'c') {
                args++;
                len += (int32_t)(int8_t)fmt[1] * 10 + (int32_t)(int8_t)fmt[2] - 528;
                fmt += 2;
            } else if (ch == 'l') {
                len += (int32_t)(*args++) + 1;
            }
        } else {
            switch (ch) {
            case 'A':
                args++;
                len += 6;
                break;
            case 'B':
                args++;
                break;
            case 'C':
                args++;
                len += (int32_t)(int8_t)fmt[1] * 100 + (int32_t)(int8_t)fmt[2] * 10
                       + (int32_t)(int8_t)fmt[3] - 5328;
                fmt += 3;
                break;
            case 'H':
                args++;
                len += 2;
                break;
            case 'L':
                len += (int32_t)(*args++);
                break;
            default:
                if ((uint32_t)(ch - '1') < 4u) {
                    args++;
                    len += ch - '0';
                }
                break;
            }
        }
        if (*++fmt == '\0')
            break;
    }
    return len;
}

/* Free 4 algo context buffers stored at g_ram_3ab0+168 via fn_01e15bd4. */
extern void fn_01e15bd4(void *ptr);

void fn_01e15bd8(void)
{
    void **slot = (void **)(g_ram_3ab0 + 168);

    if (*slot != (void *)0) {
        fn_01e15bd4(*(void **)((uint8_t *)(*slot) + 28));
        fn_01e15bd4(*(void **)((uint8_t *)(*slot) + 20));
        fn_01e15bd4(*(void **)((uint8_t *)(*slot) + 12));
        fn_01e15bd4(*slot);
        *slot = (void *)0;
    }
}

/* System event hub & arena allocator (dissolves 100% of 10_text1_tu14.S). */
extern const uint8_t ro_01e35e60[];
extern const uint8_t ro_01e35e68[];
extern const char ro_01e377fb[];
extern void fn_01e32b90(void *ptr);
extern uint32_t fn_01e33b18(void *cbuf, const void *buf, uint32_t len);
extern uint32_t fn_01e33c2c(void *cbuf, void *buf, uint32_t len);
extern void fn_01e34224(void (*entry)(void), void *arg, const char *name);
extern void fn_01e35c02(void *event);
extern const char *fn_020056a8(void);
extern void fn_0200587e(void);
extern uint32_t fn_0200588e(void);

void fn_01e33cc6(const uint8_t *ev)
{
    uint8_t *hub = g_ram_0a48;

    if (*(void **)(hub + 16) == (void *)0) {
        if (fn_01e33c9e() != 0)
            return;
    }
    if (*(const uint16_t *)(ev + 0) == 1u) {
        uint16_t sub = *(const uint16_t *)(ev + 10);
        fn_02005860();
        if (hub[3] != 0u) {
            if (sub == 3u) {
                if ((uint32_t)hub[5] != *(const uint32_t *)(ev + 12)) {
                    hub[5] = 0xFFu;
                    fn_02005864();
                    goto post_ev;
                }
            } else if (sub == 1u) {
                hub[5] = (uint8_t)(*(const uint32_t *)(ev + 12));
            }
            fn_02005864();
            return;
        } else {
            if (hub[4] == 0u || sub == 3u) {
                hub[5] = 0xFFu;
                fn_02005864();
                goto post_ev;
            } else if (sub == 1u) {
                hub[5] = (uint8_t)(*(const uint32_t *)(ev + 12));
                fn_02005864();
                return;
            } else if ((uint32_t)hub[5] != *(const uint32_t *)(ev + 12)) {
                hub[5] = 0xFFu;
                fn_02005864();
                goto post_ev;
            }
            fn_02005864();
            return;
        }
    }
post_ev:
    if (fn_01e42c90() != 0u)
        return;
    if (fn_01e33b18(*(void **)(hub + 16), ev, 24u) != 24u) {
        uint8_t tries = 246u;
        while ((uint8_t)(++tries) != 0u) {
            uint32_t icfg_val;
            __asm__ volatile("%0 = icfg" : "=r"(icfg_val));
            if ((icfg_val & 0xFFu) != 0u)
                break;
            if (fn_0200588e() != 0u)
                break;
            rom_os_time_dly(1u);
            if (fn_01e33b18(*(void **)(hub + 16), ev, 24u) == 24u)
                break;
        }
    }
    if (*(void **)(hub + 20) != (void *)0)
        rom_os_sem_post(*(void **)(hub + 20));
}

void tk5_fatfs_pkt16_tail_33cc6(const uint8_t *ev)
    __attribute__((alias("fn_01e33cc6")));

void fn_01e33d70(void)
{
    fn_02005860();
    g_ram_0a48[3] = 0u;
    fn_02005864();
}

int32_t fn_01e33d86(void)
{
    uint8_t *hub = g_ram_0a48;
    uint8_t *head;
    uint8_t *pool;
    uint8_t *n1;

    if (hub[0] != 0u)
        return 0;
    hub[0] = 1u;
    hub[5] = 0xFFu;
    *(uint32_t *)(hub + 12) = 0u;
    *(uint32_t *)(hub + 24) = 0u;
    head = hub + 28;
    *(void **)(hub + 28) = head;
    *(void **)(hub + 32) = head;
    pool = (uint8_t *)fn_01e32b3a(56u);
    if (pool == (uint8_t *)0)
        return -12;
    pool[20] = 1u;
    *(uint32_t *)(pool + 12) = 0u;
    *(void **)(hub + 32) = pool;
    *(void **)(pool + 0) = head;
    *(void **)(pool + 4) = head;
    *(void **)(hub + 28) = pool;

    n1 = pool + 28;
    pool[48] = 1u;
    *(uint32_t *)(pool + 40) = 0u;
    *(void **)(n1 + 0) = head;
    *(void **)(n1 + 4) = pool;
    *(void **)(pool + 0) = n1;
    *(void **)(hub + 32) = n1;

    if (*(void **)(hub + 16) == (void *)0)
        fn_01e33c9e();
    fn_01e34224(fn_01e33df0, (void *)0, ro_01e377fb);
    return 0;
}

void fn_01e33df0(void)
{
    uint8_t *hub = g_ram_0a48;
    uint8_t *ev = g_ram_33ac;
    void *hub_sem;

    hub_sem = fn_01e32b3a(80u);
    if (hub_sem == (void *)0)
        fn_0200587e();
    rom_os_sem_create(hub_sem, 0);
    *(void **)(hub + 20) = hub_sem;

    for (;;) {
        void *wait_sem;
        int consumed = 0;
        uintptr_t tp;

        fn_02005860();
        if (fn_01e33c2c(*(void **)(hub + 16), ev, 24u) == 0u) {
            fn_02005864();
            rom_os_sem_pend(*(void **)(hub + 20), 0);
            continue;
        }
        if (*(uint16_t *)(ev + 0) == 1u)
            hub[4] = hub[6];
        fn_02005864();

        wait_sem = fn_01e32b3a(80u);
        if (wait_sem == (void *)0)
            fn_0200587e();
        ev[2] = 0u;

        for (tp = (uintptr_t)ro_01e35e60; tp < (uintptr_t)ro_01e35e68; tp += 8u) {
            uint32_t mask = *(const uint32_t *)tp;
            if ((*(uint16_t *)(ev + 0) & mask) != 0u) {
                typedef void (*ev_cb_t)(void *);
                (*(const ev_cb_t *)(tp + 4u))(ev);
                if (ev[2] != 0u) {
                    consumed = 1;
                    break;
                }
            }
        }

        if (consumed) {
            fn_01e32b90(wait_sem);
        } else {
            const char *target = *(const char **)(hub + 12);
            uint8_t *head = hub + 28;
            uint8_t *cur;

            fn_02005860();
            cur = *(uint8_t **)(hub + 28);
            while (cur != head) {
                uint16_t ev_type = *(uint16_t *)(ev + 0);
                uint32_t ev_arg = *(uint32_t *)(ev + 4);
                int bypass = ((hub[1] & ev_type) == 0u) || (hub[2] != 0u) || (target == (const char *)0);
                uint8_t *node = (uint8_t *)0;

                while (cur != head) {
                    uint8_t *cand = cur;
                    cur = *(uint8_t **)(cand + 0);
                    if (cand[20] != 0u)
                        continue;
                    if (*(void **)(cand + 12) == (void *)0)
                        continue;
                    if ((*(uint16_t *)(cand + 22) & ev_type) == 0u)
                        continue;
                    if (*(uint32_t *)(cand + 24) != 0u && *(uint32_t *)(cand + 24) != ev_arg)
                        continue;
                    if (!bypass && rom_strcmp(*(const char **)(cand + 16), target) != 0)
                        continue;
                    node = cand;
                    break;
                }
                if (node == (uint8_t *)0)
                    break;

                fn_02005864();
                rom_os_sem_create(wait_sem, 0);
                {
                    int msg[5];
                    msg[0] = (int)(uintptr_t)(*(void **)(node + 12));
                    msg[1] = 514;
                    msg[2] = (int)(uintptr_t)ev;
                    msg[3] = *(int *)(node + 8);
                    msg[4] = (int)(uintptr_t)wait_sem;
                    while (node[20] == 0u) {
                        int rc = rom_os_taskq_post_type(*(const char **)(node + 16), 3145728, 5, msg);
                        if (rc == 21) {
                            rom_os_time_dly(2u);
                            continue;
                        }
                        if (rc == 0) {
                            int timeout = (*(int32_t *)(hub + 8)) / 10;
                            if (rom_os_sem_pend(wait_sem, timeout) == 11)
                                fn_0200587e();
                        }
                        break;
                    }
                }
                if (hub[2] != 0u) {
                    ev[2] = 0u;
                } else if (ev[2] != 0u) {
                    consumed = 1;
                    break;
                }
                fn_02005860();
                if (*(uint8_t **)(node + 0) != cur)
                    cur = *(uint8_t **)(node + 0);
                if (target == (const char *)0)
                    target = *(const char **)(hub + 12);
            }
            if (consumed) {
                fn_01e32b90(wait_sem);
            } else {
                fn_01e32b90(wait_sem);
                hub[2] = 0u;
                fn_02005864();
            }
        }

        fn_02005860();
        if (*(uint16_t *)(ev + 0) == 1u)
            hub[4] = 0u;
        fn_02005864();
    }
}

void fn_01e33fa2(void) {}

void fn_01e33faa(void)
{
    uint8_t *hub = g_ram_0a48;
    uint8_t *head = hub + 28;
    uint8_t *node = (uint8_t *)0;
    uint8_t *cur;
    const char *task;

    if (hub[0] == 0u) {
        if (fn_01e33d86() != 0)
            return;
    }
    for (cur = *(uint8_t **)(hub + 28); cur != head; cur = *(uint8_t **)(cur + 0)) {
        if (cur[20] != 0u) {
            node = cur;
            break;
        }
    }
    if (node != (uint8_t *)0) {
        uint8_t *nxt;
        uint8_t *prv;
        fn_02005860();
        nxt = *(uint8_t **)(node + 0);
        prv = *(uint8_t **)(node + 4);
        *(uint8_t **)(nxt + 4) = prv;
        *(uint8_t **)(prv + 0) = nxt;
        fn_02005864();
    } else {
        node = (uint8_t *)fn_01e32b3a(28u);
        if (node == (uint8_t *)0)
            return;
    }
    node[20] = 0u;
    *(uint32_t *)(node + 24) = 0u;
    *(void (**)(void *))(node + 12) = fn_01e35c02;
    *(uint16_t *)(node + 22) = 0xFFFFu;
    node[21] = 0u;
    task = fn_020056a8();
    *(const char **)(node + 16) = task;
    if (task == (const char *)0)
        fn_0200587e();
    fn_02005860();
    {
        uint8_t *tail = *(uint8_t **)(hub + 32);
        *(uint8_t **)(hub + 32) = node;
        *(uint8_t **)(node + 0) = head;
        *(uint8_t **)(node + 4) = tail;
        *(uint8_t **)(tail + 0) = node;
    }
    fn_02005864();
}

void fn_01e34080(uint8_t *ptr)
{
    uint8_t *hdr;
    uint8_t *arena;
    uint32_t extra;
    uint32_t align;
    uint32_t blk_size;
    uint32_t rem;
    int32_t back;
    uint8_t ref;

    if (ptr == (uint8_t *)0)
        return;
    hdr = ptr - 20;
    arena = hdr - *(uint16_t *)(hdr + 10);
    extra = *(uint16_t *)(arena + 22);
    align = arena[20];
    blk_size = *(uint16_t *)(hdr + 8);
    fn_02005860();
    ref = (uint8_t)(hdr[12] - 1u);
    hdr[12] = ref;
    rem = (align + 131071u) & (extra + 20u);
    back = (rem != 0u) ? (int32_t)(rem - align) : 0;
    if (ref == 0u) {
        uint8_t *nxt = *(uint8_t **)(hdr + 0);
        uint8_t *prv = *(uint8_t **)(hdr + 4);
        uint8_t *blk = hdr + back;
        uint8_t *free_head = arena + 8;
        uint8_t *cur = *(uint8_t **)(arena + 8);
        uint8_t *ins_next = free_head;
        uint8_t *prev;
        uint8_t *next;

        *(uint8_t **)(nxt + 4) = prv;
        *(uint8_t **)(prv + 0) = nxt;
        *(uint32_t *)(blk + 8) = blk_size;

        while (cur != free_head) {
            if ((uintptr_t)cur <= (uintptr_t)arena
                || (uintptr_t)cur > (uintptr_t)arena + *(uint32_t *)(arena + 24)) {
                __asm__ volatile("trigger");
                goto unlock;
            }
            if ((uintptr_t)cur > (uintptr_t)blk) {
                ins_next = cur;
                break;
            }
            if ((uintptr_t)cur + *(uint32_t *)(cur + 8) > (uintptr_t)blk) {
                __asm__ volatile("trigger");
                goto unlock;
            }
            cur = *(uint8_t **)(cur + 0);
        }

        prev = *(uint8_t **)(ins_next + 4);
        *(uint8_t **)(ins_next + 4) = blk;
        *(uint8_t **)(blk + 0) = ins_next;
        *(uint8_t **)(blk + 4) = prev;
        *(uint8_t **)(prev + 0) = blk;

        next = *(uint8_t **)(blk + 0);
        if ((uintptr_t)prev + *(uint32_t *)(prev + 8) == (uintptr_t)blk) {
            blk_size += *(uint32_t *)(prev + 8);
            *(uint32_t *)(prev + 8) = blk_size;
            *(uint8_t **)(next + 4) = prev;
            *(uint8_t **)(prev + 0) = next;
            blk = prev;
        }
        if ((uintptr_t)blk + blk_size == (uintptr_t)next) {
            uint8_t *nn = *(uint8_t **)(next + 0);
            uint8_t *np = *(uint8_t **)(next + 4);
            *(uint32_t *)(blk + 8) = blk_size + *(uint32_t *)(next + 8);
            *(uint8_t **)(nn + 4) = np;
            *(uint8_t **)(np + 0) = nn;
        }
    }
unlock:
    fn_02005864();
}

void fn_01e340c6(void) {}
void fn_01e34140(void) {}

void fn_01e34146(void **head)
{
    uint8_t *cur;

    fn_02005860();
    cur = (uint8_t *)head[0];
    while (cur != (uint8_t *)head) {
        uint8_t *next = *(uint8_t **)(cur + 0);
        fn_01e34080(cur + 20);
        cur = next;
    }
    fn_02005864();
}

void *fn_01e34166(uint8_t *arena, uint32_t size)
{
    uint32_t hdr_sz = (uint32_t)(*(uint16_t *)(arena + 22)) + 20u;
    uint32_t align = arena[20];
    uint32_t amask = align - 1u;
    uint32_t pad = ((hdr_sz & amask) != 0u) ? (align - (hdr_sz & amask)) : 0u;
    uint32_t req = size + hdr_sz + pad;
    uint32_t tail_pad = ((req & amask) != 0u) ? (align - (req & amask)) : 0u;
    uint32_t need = req + tail_pad;
    uint8_t *head = arena + 8;
    uint8_t *cur;
    uint8_t *best = (uint8_t *)0;
    uint8_t *pick = (uint8_t *)0;
    uint8_t *ret = (uint8_t *)0;

    fn_02005860();
    cur = *(uint8_t **)(arena + 8);
    while (cur != head) {
        uint32_t csz;
        if ((uintptr_t)cur <= (uintptr_t)arena
            || (uintptr_t)cur > (uintptr_t)arena + *(uint32_t *)(arena + 24)) {
            __asm__ volatile("trigger");
        }
        csz = *(uint32_t *)(cur + 8);
        if (csz >= need) {
            if (best == (uint8_t *)0 || *(uint32_t *)(best + 8) > csz)
                best = cur;
            if ((uintptr_t)cur > (uintptr_t)(*(uint8_t **)(arena + 28))) {
                pick = cur;
                break;
            }
        }
        cur = *(uint8_t **)(cur + 0);
    }
    if (pick == (uint8_t *)0)
        pick = best;
    if (pick != (uint8_t *)0) {
        uint32_t psz = *(uint32_t *)(pick + 8);
        uint8_t *nxt = *(uint8_t **)(pick + 0);
        uint8_t *prv = *(uint8_t **)(pick + 4);
        uint8_t *hdr;

        *(uint8_t **)(arena + 28) = pick;
        if (psz > need + 12u) {
            uint8_t *rem_blk = pick + need;
            *(uint32_t *)(rem_blk + 8) = psz - need;
            *(uint8_t **)(nxt + 4) = rem_blk;
            *(uint8_t **)(rem_blk + 0) = nxt;
            *(uint8_t **)(rem_blk + 4) = prv;
            *(uint8_t **)(prv + 0) = rem_blk;
        } else {
            *(uint8_t **)(nxt + 4) = prv;
            *(uint8_t **)(prv + 0) = nxt;
            need = psz;
        }
        hdr = pick + pad;
        *(uint16_t *)(hdr + 8) = (uint16_t)need;
        *(uint16_t *)(hdr + 10) = (uint16_t)(hdr - arena);
        hdr[13] = 0u;
        hdr[12] = 1u;
        *(void **)(hdr + 0) = hdr;
        *(void **)(hdr + 4) = hdr;
        ret = hdr + 20;
    }
    fn_02005864();
    return ret;
}
#endif /* !TK5_HOST_TEST */
