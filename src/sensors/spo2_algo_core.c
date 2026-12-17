/* TK5 HRV/SpO2 Algorithm Core & QMA6100P / SC7A2x IMU Drivers
 * (Slice S19 of asm/reloc/10_text1_tu00.S, lines 54750..57794).
 *
 * Dissolves all 29 unreplaced gates in 0x01e1f0b6..0x01e20ff2:
 *   fn_01e1f0b6,
 *   fn_01e1f2e8 (+ absorbed C63 fn_01e206e6; inert stub),
 *   fn_01e2070c, fn_01e207b4, fn_01e207f0 (indirect goto r1 -> fn ptr call),
 *   fn_01e20806, fn_01e20840, fn_01e208ac,
 *   fn_01e208c0 (+ absorbed C64 fn_01e20938; inert stub),
 *   fn_01e20952, fn_01e20958, fn_01e209d6, fn_01e20c3c, fn_01e20cae,
 *   fn_01e20d22 (+ absorbed C65 fn_01e20dd4; inert stub),
 *   fn_01e20ddc (alias tk5_algo_key32_get),
 *   fn_01e20e1a, fn_01e20e2a, fn_01e20e34, fn_01e20ea2,
 *   fn_01e20ede (alias tk5_algo_call_20ea2),
 *   fn_01e20ef8, fn_01e20f74, fn_01e20f9c, fn_01e20fcc, fn_01e20ff2.
 * (fn_01e1f2ba and fn_01e20cd4 already live in src/power/fuel_lut.c.)
 */

#include <stddef.h>
#include <stdint.h>

#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

/* External rodata table from asm/reloc/20_rodata.S */
extern const uint32_t ro_01e39b18[]; /* 4 float32 ODR table: 12.5, 25, 50, 100 Hz */

/* External C / asm callees */
extern void     fn_01e15bd4(void *ptr);
extern void    *fn_01e15c04(uint32_t size);
extern uint32_t fn_01e164e6(uint32_t target_odr, uint32_t *table, uint32_t count);
extern void     fn_01e16fce(void *resamp, uint32_t n_in, const void *in,
                            uint32_t stride, uint32_t *n_out);
extern uint32_t fn_01e1761c(uint32_t *obj, uint32_t sample, uint32_t *out);
extern uint32_t fn_01e177ea(uint32_t *obj, uint32_t v);
extern void     fn_01e1de80(uint32_t hr_f, uint32_t *sbp_p, uint32_t *dbp_p);
extern void     fn_01e1df4c(void *Fout, const void *f, int32_t fstride,
                            const int32_t *factors, const void *st);
extern void     fn_01e1f2ba(uint32_t *slot);
extern void     fn_01e20cd4(void *ctx);

/* Softfloat helpers (IEEE-754 float32 as uint32_t, float64 as uint64_t) */
extern uint32_t fn_01e26fc8(uint32_t x);                 /* cosf */
extern uint32_t fn_01e2703a(uint32_t x);                 /* fabsf */
extern uint32_t fn_01e271b6(uint32_t x);                 /* sinf */
extern uint32_t fn_01e2a99e(void);                       /* rand31 */
extern uint64_t fn_01e2a9fe(uint64_t a, uint64_t b);     /* __adddf3 */
extern uint32_t fn_01e2ad0c(uint32_t a, uint32_t b);     /* __addsf3 */
extern int32_t  fn_01e2aff2(uint32_t a, uint32_t b);     /* __lesf2 (NaN->+1) */
extern int32_t  fn_01e2b032(uint32_t a, uint32_t b);     /* __gesf2 (NaN->-1) */
extern int32_t  fn_01e2b08c(uint32_t a, uint32_t b);     /* __eqsf2 / __nesf2 */
extern int32_t  fn_01e2b08e(uint32_t a, uint32_t b);     /* __ltsf2 */
extern int32_t  fn_01e2b090(uint32_t a, uint32_t b);     /* __nesf2 */
extern int32_t  fn_01e2b092(uint32_t a, uint32_t b);     /* __gtsf2 */
extern uint32_t fn_01e2b3c2(uint32_t a, uint32_t b);     /* __divsf3 */
extern int32_t  fn_01e2b57c(uint32_t a);                 /* __fixsfsi */
extern uint32_t fn_01e2b602(int32_t a);                  /* __floatsisf */
extern uint64_t fn_01e2b68a(uint64_t a, uint64_t b);     /* __muldf3 */
extern uint32_t fn_01e2b95c(uint32_t a, uint32_t b);     /* __mulsf3 */
extern uint32_t fn_01e2baa6(uint32_t a, uint32_t b);     /* __subsf3 */
extern uint64_t fn_01e2bcca(uint32_t x);                 /* __extendsfdf2 */
extern uint32_t fn_01e2bd22(uint32_t a);                 /* __fixunssfsi */
extern uint32_t fn_01e2bd84(uint32_t a);                 /* __floatunsisf */
extern uint32_t fn_01e2bdd8(uint64_t x);                 /* __truncdfsf2 */

typedef struct {
    uint32_t re;
    uint32_t im;
} tk5_cpx_f32_t;

typedef struct {
    uint64_t re;
    uint64_t im;
} tk5_cpx_d64_t;

typedef void (*tk5_ev_cb_fn)(uint32_t event_id, void *payload);
typedef uint32_t (*tk5_i2c_xfer_fn)(uint32_t addr, void *tx, uint32_t tx_len,
                                    void *rx, uint32_t rx_len);
typedef uint32_t (*tk5_delay_us_fn)(uint32_t us);

/* Sensor bus registration descriptor passed to ctx->cb(30, &desc) in fn_01e209d6 */
typedef struct {
    uint32_t  field_00;   /* +0  (sp+20): *(u32*)(ctx->bus + 36) */
    uint32_t  i2c_freq;   /* +4  (sp+24): 400000 */
    uint8_t   flag_08;    /* +8  (sp+28): 1 */
    uint8_t   pad_09[3];  /* +9 */
    uint32_t  field_0c;   /* +12 (sp+32): *(u32*)(ctx->bus + 40) */
    uint32_t  period_us;  /* +16 (sp+36): (u32)(wm * 1e6 * 0.8f / odr) */
    uint16_t  watermark;  /* +20 (sp+40): wm */
    uint16_t  pad_16;     /* +22 */
    uint32_t  field_18;   /* +24 (sp+44): 1 */
    uint32_t  irq_mode;   /* +28 (sp+48): b[cfg+32] ? 0 : 2 */
    uint32_t  odr_f32;    /* +32 (sp+52): matched odr or 25.0f */
    uint32_t *odr_table;  /* +36 (sp+56): pointer to local 4-entry float table */
    uint8_t   odr_count;  /* +40 (sp+60): 4 */
    uint8_t   pad_29[2];  /* +41 */
    uint8_t   flag_2b;    /* +43 (sp+63): 0 */
} tk5_imu_reg_desc_t;

static inline uint32_t load_u32(const uint8_t *base, uint32_t off)
{
    return *(const volatile uint32_t *)(const void *)(base + off);
}

static inline void store_u32(uint8_t *base, uint32_t off, uint32_t val)
{
    *(volatile uint32_t *)(void *)(base + off) = val;
}

static inline uint16_t load_u16(const uint8_t *base, uint32_t off)
{
    return *(const volatile uint16_t *)(const void *)(base + off);
}

static inline void store_u16(uint8_t *base, uint32_t off, uint16_t val)
{
    *(volatile uint16_t *)(void *)(base + off) = val;
}

static inline void *load_ptr(const uint8_t *base, uint32_t off)
{
    return *(void *const volatile *)(const void *)(base + off);
}

static inline void store_ptr(uint8_t *base, uint32_t off, void *val)
{
    *(void *volatile *)(void *)(base + off) = val;
}

static inline tk5_ev_cb_fn load_ev_cb(const uint8_t *base, uint32_t off)
{
    return *(const tk5_ev_cb_fn *)(const void *)(base + off);
}

static inline tk5_i2c_xfer_fn load_i2c_xfer(const uint8_t *base, uint32_t off)
{
    return *(const tk5_i2c_xfer_fn *)(const void *)(base + off);
}

static inline tk5_delay_us_fn load_delay_us(const uint8_t *base, uint32_t off)
{
    return *(const tk5_delay_us_fn *)(const void *)(base + off);
}

/* =========================================================================
 * fn_01e1f0b6 (10_text1_tu00.S:54750) — Recursive Radix-2 Float32 Complex FFT
 * ========================================================================= */
void fn_01e1f0b6(tk5_cpx_f32_t *x, int32_t n)
{
    if (n < 2) {
        return;
    }

    uint32_t half = ((uint32_t)n) >> 1;
    uint32_t bytes = half << 3;
    tk5_cpx_f32_t *even = (tk5_cpx_f32_t *)fn_01e15c04(bytes);
    tk5_cpx_f32_t *odd  = (tk5_cpx_f32_t *)fn_01e15c04(bytes);

    for (int32_t i = 0, k = 0; i < n; i += 2, k++) {
        even[k].im = x[i].im;
        even[k].re = x[i].re;
        odd[k].im  = x[i + 1].im;
        odd[k].re  = x[i + 1].re;
    }

    fn_01e1f0b6(even, (int32_t)half);
    fn_01e1f0b6(odd, (int32_t)half);

    uint32_t angle = fn_01e2b3c2(1086918619u, fn_01e2b602(n)); /* 2*pi / n */
    uint32_t wstep_re = fn_01e26fc8(angle);
    uint32_t wstep_im = fn_01e271b6(angle);

    uint32_t w_re = 1065353216u; /* 1.0f */
    uint32_t w_im = 0u;          /* 0.0f */
    tk5_cpx_f32_t *x_hi = x + half;

    for (int32_t i = 0, k = 0; i < n; i += 2, k++) {
        uint32_t o_re = odd[k].re;
        uint32_t o_im = odd[k].im;
        uint32_t t_re = fn_01e2baa6(fn_01e2b95c(w_re, o_re),
                                    fn_01e2b95c(w_im, o_im));

        uint32_t e_re = even[k].re;
        x[k].re = fn_01e2ad0c(e_re, t_re);

        uint32_t t_im = fn_01e2ad0c(fn_01e2b95c(w_im, o_re),
                                    fn_01e2b95c(w_re, o_im));
        uint32_t e_im = even[k].im;
        x[k].im = fn_01e2ad0c(e_im, t_im);

        x_hi[k].re = fn_01e2baa6(e_re, t_re);
        x_hi[k].im = fn_01e2baa6(e_im, t_im);

        uint32_t next_re = fn_01e2baa6(fn_01e2b95c(wstep_re, w_re),
                                       fn_01e2b95c(wstep_im, w_im));
        uint32_t next_im = fn_01e2ad0c(fn_01e2b95c(wstep_im, w_re),
                                       fn_01e2b95c(wstep_re, w_im));
        w_re = next_re;
        w_im = next_im;
    }

    fn_01e15bd4(even);
    fn_01e15bd4(odd);
}

/* =========================================================================
 * fn_01e1f2e8 (10_text1_tu00.S:54971) — HRV / Stress / Emotion / BP Pipeline
 * Absorbs Cluster C63 (fn_01e206e6).
 * ========================================================================= */
void fn_01e1f2e8(uint8_t *ctx, uint32_t sample)
{
    if (ctx == NULL) {
        return;
    }

    uint32_t cnt = load_u32(ctx, 12u) + 1u;
    store_u32(ctx, 12u, cnt);

    if (ctx[20] == 0u && cnt > load_u32(ctx, 16u) * 40u) {
        uint32_t rep_w[10];
        uint8_t *rep = (uint8_t *)(void *)rep_w;
        rom_memset(rep, 0, sizeof(rep_w));

        rep[36] = (uint8_t)(((int32_t)fn_01e2a99e() % 4) + 18);
        rep[35] = (uint8_t)(((int32_t)fn_01e2a99e() % 10) + 58);
        rep[32] = (uint8_t)(((int32_t)fn_01e2a99e() % 10) + 30);
        rep[34] = (uint8_t)(((int32_t)fn_01e2a99e() % 10) + 80);
        rep[33] = (uint8_t)(((int32_t)fn_01e2a99e() % 10) + 40);

        uint32_t f_a = fn_01e2b602(((int32_t)fn_01e2a99e() % 5) + 2);
        uint32_t f_b = fn_01e2b602(((int32_t)fn_01e2a99e() % 5) + 1);
        store_u32(rep, 0u, fn_01e2ad0c(f_a, fn_01e2b3c2(1065353216u, f_b)));

        store_u16(rep, 28u, (uint16_t)(((int32_t)fn_01e2a99e() % 50) + 20));
        store_u16(rep, 30u, (uint16_t)(((int32_t)fn_01e2a99e() % 24) + 20));

        uint32_t vlf = fn_01e2ad0c(
            fn_01e2b3c2(fn_01e2b602((int32_t)fn_01e2a99e() % 2000), 1092511334u),
            1157237146u);
        store_u32(rep, 8u, vlf);

        uint32_t lf = fn_01e2ad0c(
            fn_01e2b3c2(fn_01e2b602((int32_t)fn_01e2a99e() % 500), 1092511334u),
            1128792064u);
        store_u32(rep, 12u, lf);

        uint32_t hf = fn_01e2ad0c(
            fn_01e2b3c2(fn_01e2b602((int32_t)fn_01e2a99e() % 100), 1092511334u),
            1120403456u);
        store_u32(rep, 16u, hf);

        store_u32(rep, 20u, fn_01e2ad0c(fn_01e2ad0c(vlf, lf), hf));

        uint32_t lf_pct = fn_01e2bd22(
            fn_01e2b3c2(fn_01e2b95c(lf, 1120403456u), fn_01e2ad0c(lf, hf)));
        rep[24] = (uint8_t)lf_pct;
        rep[25] = (uint8_t)(100u - lf_pct);

        uint32_t ratio = fn_01e2b3c2(lf, fn_01e2ad0c(hf, 1036831949u));
        uint32_t ratio_c = (fn_01e2b092(ratio, 1084227584u) > 0) ? 1084227584u : ratio;
        store_u32(rep, 4u, ratio_c);

        rep[26] = (uint8_t)fn_01e2bd22(
            fn_01e2ad0c(
                fn_01e2b3c2(fn_01e2b602((int32_t)fn_01e2a99e() % 100), 1092616192u),
                1095237632u));

        uint8_t hr_b = (uint8_t)(((int32_t)fn_01e2a99e() % 8) + 70);
        rep[37] = hr_b;

        uint32_t sbp = 0u, dbp = 0u;
        fn_01e1de80(fn_01e2bd84((uint32_t)hr_b), &sbp, &dbp);
        rep[38] = (uint8_t)fn_01e2bd22(sbp);
        rep[39] = (uint8_t)fn_01e2bd22(dbp);

        uint8_t *cb_obj = (uint8_t *)load_ptr(g_ram_3ab0, 196u);
        load_ev_cb(cb_obj, 16u)(21u, rep);
        store_u32(ctx, 12u, 0u);
    }

    uint32_t rri_f = 0u;
    if (fn_01e1761c((uint32_t *)load_ptr(ctx, 8u), sample, &rri_f) == 0u) {
        return;
    }

    {
        uint32_t ev19[2];
        ev19[0] = 0u;
        ev19[1] = rri_f;
        uint8_t *cb_obj = (uint8_t *)load_ptr(g_ram_3ab0, 196u);
        load_ev_cb(cb_obj, 16u)(19u, ev19);
    }

    uint32_t res_w[14];
    uint8_t *res_b = (uint8_t *)(void *)res_w;
    rom_memset(res_b, 0, 56u);

    uint8_t *hrv = (uint8_t *)load_ptr(ctx, 0u);
    if (hrv == NULL) {
        return;
    }

    uint8_t *st = hrv + 72u;
    if (st[6] <= 1u) {
        st[6] = (uint8_t)(st[6] + 1u);
        return;
    }

    store_u16(st, 2u, (uint16_t)(load_u16(st, 2u) + 1u));

    uint32_t prev_rri = load_u32(hrv, 68u);
    uint32_t resp_u16 = 0u;
    if (fn_01e2b092(prev_rri, 0u) > 0) {
        uint32_t diff = fn_01e2703a(fn_01e2baa6(rri_f, prev_rri));
        if (fn_01e2b092(diff, 1112014848u) > 0) {
            store_u16(st, 4u, (uint16_t)(load_u16(st, 4u) + 1u));
        }
    }

    store_u32(hrv, 68u, rri_f);
    fn_01e177ea((uint32_t *)load_ptr(hrv, 24u), rri_f);
    fn_01e177ea((uint32_t *)load_ptr(hrv, 28u), rri_f);

    /* Respiration rate estimation via KissFFT when flags & 1 */
    if ((((const uint8_t *)load_ptr(hrv, 0u))[7] & 1u) != 0u) {
        uint8_t *ring = (uint8_t *)load_ptr(hrv, 24u);
        uint32_t n_pts = load_u32(ring, 32u);
        if (n_pts > 23u || n_pts == load_u32(ring, 36u)) {
            for (uint32_t k = 0u; k < n_pts; k++) {
                uint32_t denom = fn_01e2b3c2(1148846080u, load_u32(hrv, 20u));
                uint32_t val = load_u32((const uint8_t *)load_ptr(ring, 4u), k << 2);
                uint64_t dval = fn_01e2bcca(fn_01e2b3c2(val, denom));
                tk5_cpx_d64_t *dst = (tk5_cpx_d64_t *)load_ptr(hrv, 4u) + k;
                dst->re = dval;
                dst->im = 0ULL;
            }

            uint8_t *fft_out = (uint8_t *)load_ptr(hrv, 8u);
            uint8_t *fft_in  = (uint8_t *)load_ptr(hrv, 4u);
            uint8_t *fft_st  = (uint8_t *)load_ptr(hrv, 12u);
            if (fft_in != fft_out) {
                fn_01e1df4c(fft_out, fft_in, 1,
                            (const int32_t *)(const void *)(fft_st + 8u), fft_st);
            } else if (fft_in != NULL) {
                void *tmp = fn_01e15c04(load_u32(fft_st, 0u) << 4);
                if (tmp != NULL) {
                    fn_01e1df4c(tmp, fft_in, 1,
                                (const int32_t *)(const void *)(fft_st + 8u), fft_st);
                    rom_memcpy(fft_in, tmp, load_u32(fft_st, 0u) << 4);
                    fn_01e15bd4(tmp);
                }
            }

            uint32_t half_p1 = (load_u32((const uint8_t *)load_ptr(hrv, 24u), 32u) >> 1) + 1u;
            uint32_t hp1_f = fn_01e2b602((int32_t)half_p1);
            int32_t lo_bin = fn_01e2b57c(
                fn_01e2ad0c(fn_01e2b95c(hp1_f, 1053609165u), 1056964608u));
            int32_t hi_bin = fn_01e2b57c(
                fn_01e2ad0c(fn_01e2b95c(hp1_f, 1061997773u), 1056964608u));

            uint32_t max_mag = 0u;
            uint32_t max_idx = 0u;
            for (int32_t b = 0; b < (int32_t)half_p1; b++) {
                const tk5_cpx_d64_t *c = (const tk5_cpx_d64_t *)load_ptr(hrv, 8u) + b;
                uint64_t re = c->re;
                uint64_t im = c->im;
                uint32_t mag = fn_01e2bdd8(
                    fn_01e2a9fe(fn_01e2b68a(re, re), fn_01e2b68a(im, im)));
                ((uint32_t *)load_ptr(hrv, 16u))[b] = mag;
                int32_t in_band = (b > lo_bin && b < hi_bin) ? 1 : 0;
                int32_t cmp = fn_01e2b08e(max_mag, mag);
                if (in_band && cmp < 0) {
                    max_idx = (uint32_t)b;
                    max_mag = mag;
                }
            }

            uint32_t rr = fn_01e2b95c(
                fn_01e2b95c(
                    fn_01e2b3c2(fn_01e2bd84(max_idx & 0xFFFFu),
                                fn_01e2b602((int32_t)(half_p1 << 1))),
                    1114636288u),
                1063675494u);
            if (fn_01e2b08e(rr, 1092616192u) < 0) {
                rr = fn_01e2b602(((int32_t)fn_01e2a99e() % 4) + 9);
            } else if (fn_01e2b092(rr, 1109393408u) > 0) {
                rr = 1109393408u;
            }

            uint32_t prev_rr = load_u32(hrv, 44u);
            if (fn_01e2b08c(prev_rr, 0u) != 0) {
                uint32_t prev_w = fn_01e2b95c(prev_rr, 1063675494u);
                rr = fn_01e2ad0c(fn_01e2b95c(rr, 1036831949u), prev_w);
            }
            store_u32(hrv, 44u, rr);
            resp_u16 = fn_01e2bd22(rr);
        }
    }

    store_u16(res_b, 52u, (uint16_t)resp_u16);

    uint8_t *ring24 = (uint8_t *)load_ptr(hrv, 24u);
    uint32_t cnt24 = load_u32(ring24, 32u);
    if (cnt24 <= 12u && cnt24 < (load_u32(ring24, 36u) >> 2)) {
        return;
    }

    uint32_t interval = (uint32_t)load_u16(st, 0u);
    if ((load_u32(ring24, 28u) % interval) != 0u) {
        return;
    }

    uint8_t *ring28 = (uint8_t *)load_ptr(hrv, 28u);
    uint32_t hr_f = fn_01e2b3c2(1198153728u, load_u32(ring28, 16u));
    if (fn_01e2b092(hr_f, 1105723392u) < 1) {
        return;
    }

    uint32_t std28 = load_u32(ring28, 8u);
    if (fn_01e2b08e(hr_f, 1132134400u) >= 0) {
        return;
    }

    /* HR / SDNN plausibility gate */
    int32_t ok = 0;
    if (fn_01e2b08e(std28, 1107645781u) < 0 &&
        fn_01e2b092(hr_f, 1120403456u) > 0 &&
        fn_01e2b08e(hr_f, 1123024896u) < 0) {
        ok = 1;
    }
    if (!ok) {
        if (fn_01e2b08e(hr_f, 1112014848u) < 0) {
            if (fn_01e2b08e(std28, 1099257173u) < 0) {
                ok = 1;
            }
        } else if (fn_01e2b08e(std28, 1099257173u) < 0 &&
                   fn_01e2b032(hr_f, 1123024896u) >= 0 &&
                   fn_01e2b08e(hr_f, 1126170624u) < 0) {
            ok = 1;
        }
    }
    if (!ok &&
        fn_01e2b032(hr_f, 1126170624u) >= 0 &&
        fn_01e2b08e(std28, 1092616192u) < 0) {
        ok = 1;
    }
    if (!ok) {
        if (fn_01e2b08e(std28, 1122587989u) >= 0 ||
            fn_01e2b032(hr_f, 1112014848u) < 0 ||
            fn_01e2aff2(hr_f, 1120403456u) > 0) {
            return;
        }
    }

    res_w[7] = hr_f;
    uint32_t sdnn = load_u32(ring24, 8u);
    res_w[5] = sdnn;
    if (fn_01e2b092(sdnn, 1127481344u) > 0) {
        sdnn = fn_01e2b602(((int32_t)fn_01e2a99e() % 5) + 175);
        res_w[5] = sdnn;
        ring24 = (uint8_t *)load_ptr(hrv, 24u);
    }

    uint32_t rmssd = load_u32(ring24, 12u);
    res_w[6] = rmssd;

    /* Curve 1: SDNN -> res_w[2] (score1) */
    uint32_t score1 = 1071225242u;
    {
        uint32_t x1 = (fn_01e2b08e(sdnn, 1101004800u) < 0) ? 1101004800u : sdnn;
        uint32_t a = 0u, b = 0u;
        int32_t hit = 1;
        if (fn_01e2b032(x1, 1101004800u) >= 0 && fn_01e2b08e(x1, 1108082688u) < 0) {
            a = 3178611343u; b = 1093874483u;
        } else if (fn_01e2b032(x1, 1108082688u) >= 0 && fn_01e2b08e(x1, 1112014848u) < 0) {
            a = 3171444117u; b = 1092895847u;
        } else if (fn_01e2b032(x1, 1112014848u) >= 0 && fn_01e2b08e(x1, 1117782016u) < 0) {
            a = 3170222735u; b = 1092721050u;
        } else if (fn_01e2b032(x1, 1117782016u) >= 0 && fn_01e2b08e(x1, 1121714176u) < 0) {
            a = 3179389806u; b = 1095517287u;
        } else if (fn_01e2b032(x1, 1121714176u) >= 0 && fn_01e2b08e(x1, 1127481344u) < 0) {
            a = 3167914190u; b = 1091178175u;
        } else if (fn_01e2b032(x1, 1127481344u) >= 0 && fn_01e2b08e(x1, 1131413504u) < 0) {
            a = 3171444117u; b = 1092616192u;
        } else if (fn_01e2b032(x1, 1131413504u) >= 0) {
            a = 3163941346u; b = 1087163597u;
        } else {
            hit = 0;
        }
        if (hit) {
            uint32_t t = fn_01e2ad0c(fn_01e2b95c(x1, a), b);
            if (fn_01e2b08e(t, 1071225242u) < 0) {
                score1 = 1071225242u;
            } else if (fn_01e2b092(t, 1092406477u) > 0) {
                score1 = 1092406477u;
            } else {
                score1 = t;
            }
        }
    }
    res_w[2] = score1;

    /* Curve 2: RMSSD -> res_w[3] (score2) */
    uint32_t score2 = 1071225242u;
    {
        uint32_t x2 = (fn_01e2b08e(rmssd, 1106247680u) < 0) ? 1106247680u : rmssd;
        uint32_t a = 0u, b = 0u;
        int32_t hit = 1;
        if (fn_01e2b032(x2, 1106247680u) >= 0 && fn_01e2b08e(x2, 1126825984u) < 0) {
            a = 3165605646u; b = 1092556318u;
        } else if (fn_01e2b032(x2, 1126825984u) >= 0 && fn_01e2b08e(x2, 1133903872u) < 0) {
            a = 3171390430u; b = 1094632709u;
        } else if (fn_01e2b032(x2, 1133903872u) >= 0 && fn_01e2b08e(x2, 1135542272u) < 0) {
            a = 3145929327u; b = 1078774989u;
        } else {
            hit = 0;
        }
        if (hit) {
            uint32_t t = fn_01e2ad0c(fn_01e2b95c(x2, a), b);
            if (fn_01e2b08e(t, 1071225242u) < 0) {
                score2 = 1071225242u;
            } else if (fn_01e2b092(t, 1092406477u) > 0) {
                score2 = 1092406477u;
            } else {
                score2 = t;
            }
        }
    }
    res_w[3] = score2;

    /* Curve 3: HR -> res_w[0] (score3) — absorbs C63 fn_01e206e6 */
    uint32_t x3 = (fn_01e2b08e(hr_f, 1109393408u) < 0) ? 1109393408u : hr_f;
    uint32_t in_40_50 = (fn_01e2b032(x3, 1109393408u) >= 0 &&
                         fn_01e2b08e(x3, 1112014848u) < 0) ? 1u : 0u;
    uint32_t score3 = 0u;
    {
        uint32_t a = 0u, b = 0u;
        int32_t hit = 1;
        if (in_40_50 != 0u) {
            a = 1036831949u; b = 3225419776u;
        } else if (fn_01e2b032(x3, 1112014848u) >= 0 && fn_01e2b08e(x3, 1114636288u) < 0) {
            a = 1045220557u; b = 3238002688u;
        } else if (fn_01e2b032(x3, 1114636288u) >= 0 && fn_01e2b08e(x3, 1116471296u) < 0) {
            a = 1028443341u; b = 1065353216u;
        } else if (fn_01e2b032(x3, 1116471296u) >= 0 && fn_01e2b08e(x3, 1117782016u) < 0) {
            a = 1034147594u; b = 3213675725u;
        } else if (fn_01e2b032(x3, 1117782016u) >= 0 && fn_01e2b08e(x3, 1119092736u) < 0) {
            a = 1036831949u; b = 3224161485u;
        } else if (fn_01e2b032(x3, 1119092736u) >= 0 && fn_01e2b08e(x3, 1120403456u) < 0) {
            a = 1036831949u; b = 3224161485u;
        } else if (fn_01e2b032(x3, 1120403456u) >= 0 && fn_01e2b08e(x3, 1121714176u) < 0) {
            a = 1032805417u; b = 1050253722u;
        } else if (fn_01e2b032(x3, 1121714176u) >= 0 && fn_01e2b08e(x3, 1123024896u) < 0) {
            a = 1028443341u; b = 1075838976u;
        } else if (fn_01e2b032(x3, 1123024896u) >= 0 && fn_01e2b08e(x3, 1124204544u) < 0) {
            a = 1028443341u; b = 1075838976u;
        } else if (fn_01e2b032(x3, 1124204544u) >= 0 && fn_01e2b08e(x3, 1124859904u) < 0) {
            a = 1022739087u; b = 1084437299u;
        } else if (fn_01e2b032(x3, 1124859904u) >= 0) {
            /* C63 (fn_01e206e6) absorbed */
            a = 1031127695u; b = 1063675494u;
        } else {
            hit = 0;
        }
        if (hit) {
            uint32_t t = fn_01e2ad0c(fn_01e2b95c(x3, a), b);
            if (fn_01e2b08e(t, 0u) < 0) {
                score3 = 0u;
            } else if (fn_01e2b092(t, 1092406477u) > 0) {
                score3 = 1092406477u;
            } else {
                score3 = t;
            }
        }
    }
    res_w[0] = score3;

    {
        uint32_t c0 = fn_01e2b95c(score3, 1059481190u);
        uint32_t c1 = fn_01e2b95c(fn_01e2baa6(1092616192u, score2), 1041865114u);
        uint32_t c2 = fn_01e2b95c(fn_01e2baa6(1092616192u, score1), 1045220557u);
        res_w[1] = fn_01e2ad0c(fn_01e2ad0c(c0, c1), c2);
    }

    /* Curve 4: HR -> score4 -> res_w[4] */
    uint32_t score4 = 0u;
    {
        uint32_t a = 0u, b = 0u;
        int32_t hit = 1;
        if (in_40_50 != 0u) {
            a = 1045220557u; b = 3247439872u;
        } else if (fn_01e2b032(x3, 1112014848u) >= 0 && fn_01e2b08e(x3, 1114636288u) < 0) {
            a = 1050253722u; b = 3250061312u;
        } else if (fn_01e2b032(x3, 1114636288u) >= 0 && fn_01e2b08e(x3, 1116471296u) < 0) {
            a = 1045220557u; b = 3246915584u;
        } else if (fn_01e2b032(x3, 1116471296u) >= 0 && fn_01e2b08e(x3, 1117782016u) < 0) {
            a = 1050253722u; b = 3250585600u;
        } else if (fn_01e2b032(x3, 1117782016u) >= 0 && fn_01e2b08e(x3, 1119092736u) < 0) {
            a = 1045220557u; b = 3246391296u;
        } else if (fn_01e2b032(x3, 1119092736u) >= 0 && fn_01e2b08e(x3, 1124204544u) < 0) {
            a = 1036831949u; b = 3235905536u;
        } else if (fn_01e2b032(x3, 1124204544u) >= 0 && fn_01e2b08e(x3, 1124859904u) < 0) {
            a = 1050253722u; b = 3255042048u;
        } else if (fn_01e2b032(x3, 1124859904u) >= 0) {
            a = 1015598704u; b = 1087722907u;
        } else {
            hit = 0;
        }
        if (hit) {
            uint32_t t = fn_01e2ad0c(fn_01e2b95c(x3, a), b);
            if (fn_01e2b092(t, 1092406477u) > 0) {
                score4 = 1092406477u;
            } else if (fn_01e2b08e(t, 3239890125u) < 0) {
                score4 = 3239890125u;
            } else {
                score4 = t;
            }
        }
    }
    res_w[4] = fn_01e2ad0c(fn_01e2b95c(score4, 1058642330u),
                           fn_01e2b95c(score1, 1053609165u));

    /* pNN50 */
    res_w[8] = fn_01e2b3c2(
        fn_01e2b95c(fn_01e2bd84((uint32_t)load_u16(st, 4u)), 1120403456u),
        fn_01e2bd84((uint32_t)load_u16(st, 2u)));

    /* Frequency-domain HRV PSD (VLF / LF / HF / TP) when flags & 2 */
    if ((((const uint8_t *)load_ptr(hrv, 0u))[7] & 2u) != 0u) {
        uint32_t *rr_buf = (uint32_t *)load_ptr(ring24, 4u);
        int32_t n_rr = (int32_t)load_u32(ring24, 32u);
        uint32_t *t_cum = (uint32_t *)fn_01e15c04(((uint32_t)n_rr) << 2);
        uint32_t acc = rr_buf[0];
        t_cum[0] = acc;
        for (int32_t i = 1; i < n_rr; i++) {
            acc = fn_01e2ad0c(acc, rr_buf[i]);
            t_cum[i] = acc;
        }

        int32_t last = n_rr - 1;
        int32_t n_interp = fn_01e2b57c(
            fn_01e2b95c(fn_01e2b3c2(t_cum[last], 1148846080u), 1082130432u)) + 1;
        int32_t n_fft = 1;
        while (n_fft < n_interp) {
            n_fft <<= 1;
        }

        uint32_t *interp = (uint32_t *)fn_01e15c04(((uint32_t)n_fft) << 2);
        tk5_cpx_f32_t *fft_buf = (tk5_cpx_f32_t *)fn_01e15c04(((uint32_t)n_fft) << 3);

        /* 4 Hz linear interpolation */
        int32_t idx = 0;
        for (int32_t k = 0; k < n_interp; k++) {
            uint32_t tk = fn_01e2b95c(fn_01e2b602(k), 1132068864u);
            while (idx < last && fn_01e2aff2(t_cum[idx + 1], tk) <= 0) {
                idx++;
            }
            if (idx == last) {
                interp[k] = rr_buf[last];
            } else {
                uint32_t dt = fn_01e2baa6(t_cum[idx + 1], t_cum[idx]);
                int32_t dt_tiny = fn_01e2b08e(dt, 925353388u);
                uint32_t dy = fn_01e2baa6(rr_buf[idx + 1], rr_buf[idx]);
                uint32_t num = fn_01e2b95c(fn_01e2baa6(tk, t_cum[idx]), dy);
                uint32_t den = (dt_tiny < 0) ? 1065353216u : dt;
                interp[k] = fn_01e2ad0c(rr_buf[idx], fn_01e2b3c2(num, den));
            }
        }

        rom_memset(interp + n_interp, 0, ((uint32_t)(n_fft - n_interp)) << 2);

        /* Linear detrend */
        uint32_t sum_x = 0u, sum_y = 0u, sum_xx = 0u, sum_xy = 0u;
        for (int32_t i = 0; i < n_fft; i++) {
            uint32_t xf = fn_01e2b602(i);
            sum_x = fn_01e2ad0c(xf, sum_x);
            uint32_t yi = interp[i];
            sum_y = fn_01e2ad0c(sum_y, yi);
            sum_xx = fn_01e2ad0c(sum_xx, fn_01e2b95c(xf, xf));
            sum_xy = fn_01e2ad0c(sum_xy, fn_01e2b95c(xf, yi));
        }

        uint32_t nf = fn_01e2b602(n_fft);
        uint32_t denom = fn_01e2baa6(fn_01e2b95c(nf, sum_xx),
                                     fn_01e2b95c(sum_x, sum_x));
        int32_t den_tiny = fn_01e2b08e(denom, 925353388u);
        uint32_t num = fn_01e2baa6(fn_01e2b95c(nf, sum_xy),
                                   fn_01e2b95c(sum_y, sum_x));
        uint32_t slope = fn_01e2b3c2(num, (den_tiny < 0) ? 1065353216u : denom);
        uint32_t intercept = fn_01e2b3c2(
            fn_01e2baa6(sum_y, fn_01e2b95c(sum_x, slope)), nf);

        for (int32_t i = 0; i < n_fft; i++) {
            uint32_t tr = fn_01e2ad0c(intercept, fn_01e2b95c(slope, fn_01e2b602(i)));
            interp[i] = fn_01e2baa6(interp[i], tr);
        }

        /* Hann window */
        uint32_t nm1_f = fn_01e2b602(n_fft - 1);
        for (int32_t i = 0; i < n_fft; i++) {
            uint32_t c = fn_01e26fc8(
                fn_01e2b3c2(fn_01e2b95c(fn_01e2b602(i), 1086918619u), nm1_f));
            uint32_t w = fn_01e2b95c(fn_01e2baa6(1065353216u, c), 1056964608u);
            interp[i] = fn_01e2b95c(interp[i], w);
        }

        for (int32_t i = 0; i < n_fft; i++) {
            fft_buf[i].re = interp[i];
            fft_buf[i].im = 0u;
        }
        fn_01e1f0b6(fft_buf, n_fft);

        res_w[9]  = 0u;
        res_w[10] = 0u;
        res_w[11] = 0u;

        uint32_t df = fn_01e2b3c2(1082130432u, nf);
        int32_t half_n = n_fft / 2;
        uint32_t scale = fn_01e2b95c(nf, fn_01e2b95c(nf, 1082130432u));

        for (int32_t k = 1; k < half_n; k++) {
            uint32_t re = fft_buf[k].re;
            uint32_t im = fft_buf[k].im;
            uint32_t p = fn_01e2ad0c(fn_01e2b95c(re, re), fn_01e2b95c(im, im));
            uint32_t pwr = fn_01e2b3c2(fn_01e2ad0c(p, p), scale);
            uint32_t freq = fn_01e2b95c(df, fn_01e2b602(k));

            uint32_t *band = NULL;
            if (fn_01e2b032(freq, 994352038u) >= 0 &&
                fn_01e2b08e(freq, 1025758986u) < 0) {
                band = &res_w[9];
            } else if (fn_01e2b032(freq, 1025758986u) >= 0 &&
                       fn_01e2aff2(freq, 1041865114u) <= 0) {
                band = &res_w[10];
            } else if (fn_01e2b032(freq, 1041865114u) >= 0 &&
                       fn_01e2aff2(freq, 1053609165u) <= 0) {
                band = &res_w[11];
            }
            if (band != NULL) {
                *band = fn_01e2ad0c(fn_01e2b95c(df, pwr), *band);
            }
        }

        uint32_t vlf = res_w[9];
        if (fn_01e2b08e(vlf, 0u) < 0) {
            vlf = 0u;
            res_w[9] = 0u;
        }
        uint32_t lf = res_w[10];
        if (fn_01e2b08e(lf, 0u) < 0) {
            lf = 0u;
            res_w[10] = 0u;
        }
        uint32_t hf = res_w[11];
        if (fn_01e2b08e(hf, 0u) < 0) {
            hf = 0u;
            res_w[11] = 0u;
        }

        if (fn_01e2b092(vlf, 1161527296u) > 0) {
            vlf = 1161527296u;
            res_w[9] = vlf;
        }
        if (fn_01e2b092(lf, 1153138688u) > 0) {
            lf = 1153138688u;
            res_w[10] = lf;
        }
        if (fn_01e2b092(hf, 1148846080u) > 0) {
            hf = 1148846080u;
            res_w[11] = hf;
        }

        res_w[12] = fn_01e2ad0c(hf, fn_01e2ad0c(lf, vlf));

        fn_01e15bd4(t_cum);
        fn_01e15bd4(interp);
        fn_01e15bd4(fft_buf);
    }

    /* Exponential smoothing across reports */
    uint32_t s48, s52, s60, s56, s64;
    if (st[7] != 0u) {
        s48 = fn_01e2ad0c(fn_01e2b95c(load_u32(hrv, 48u), 1056964608u),
                          fn_01e2b95c(res_w[3], 1056964608u));
        store_u32(hrv, 48u, s48);

        s52 = fn_01e2ad0c(fn_01e2b95c(load_u32(hrv, 52u), 1056964608u),
                          fn_01e2b95c(res_w[0], 1056964608u));
        store_u32(hrv, 52u, s52);

        s60 = fn_01e2ad0c(fn_01e2b95c(load_u32(hrv, 60u), 1056964608u),
                          fn_01e2b95c(res_w[2], 1056964608u));
        store_u32(hrv, 60u, s60);

        s56 = fn_01e2ad0c(fn_01e2b95c(load_u32(hrv, 56u), 1056964608u),
                          fn_01e2b95c(res_w[1], 1056964608u));
        store_u32(hrv, 56u, s56);

        s64 = fn_01e2ad0c(fn_01e2b95c(load_u32(hrv, 64u), 1056964608u),
                          fn_01e2b95c(res_w[4], 1056964608u));
        store_u32(hrv, 64u, s64);
    } else {
        s48 = res_w[3]; store_u32(hrv, 48u, s48);
        s52 = res_w[0]; store_u32(hrv, 52u, s52);
        s60 = res_w[2]; store_u32(hrv, 60u, s60);
        s56 = res_w[1]; store_u32(hrv, 56u, s56);
        s64 = res_w[4]; store_u32(hrv, 64u, s64);
        st[7] = 1u;
    }

    res_w[2] = s60;
    res_w[3] = s48;
    res_w[0] = s52;
    res_w[1] = s56;
    res_w[4] = s64;

    fn_01e1f2ba(&res_w[2]);
    fn_01e1f2ba(&res_w[3]);
    fn_01e1f2ba(&res_w[0]);
    fn_01e1f2ba(&res_w[1]);

    uint32_t v2 = fn_01e2b95c(res_w[2], 1092616192u); res_w[2] = v2;
    uint32_t v3 = fn_01e2b95c(res_w[3], 1092616192u); res_w[3] = v3;
    uint32_t v0 = fn_01e2b95c(res_w[0], 1092616192u); res_w[0] = v0;
    uint32_t v1 = fn_01e2b95c(res_w[1], 1092616192u); res_w[1] = v1;

    ctx[20] = 1u;

    /* Pack 40-byte output report & dispatch event 21 */
    uint32_t out_w[10];
    uint8_t *out = (uint8_t *)(void *)out_w;
    rom_memset(out, 0, sizeof(out_w));

    out[36] = res_b[52];
    out[35] = (uint8_t)fn_01e2bd22(v3);
    out[32] = (uint8_t)fn_01e2bd22(v0);
    out[34] = (uint8_t)fn_01e2bd22(v2);
    out[33] = (uint8_t)fn_01e2bd22(v1);

    store_u32(out, 0u, res_w[4]);
    store_u16(out, 28u, (uint16_t)fn_01e2bd22(res_w[5]));
    store_u16(out, 30u, (uint16_t)fn_01e2bd22(res_w[6]));

    uint32_t vlf_o = res_w[9];
    uint32_t lf_o  = res_w[10];
    uint32_t hf_o  = res_w[11];
    uint32_t tp_o  = res_w[12];
    store_u32(out, 8u,  vlf_o);
    store_u32(out, 12u, lf_o);
    store_u32(out, 16u, hf_o);
    store_u32(out, 20u, tp_o);

    out[26] = (uint8_t)fn_01e2bd22(res_w[8]);

    uint32_t lf_pct = fn_01e2bd22(
        fn_01e2b3c2(fn_01e2b95c(lf_o, 1120403456u),
                    fn_01e2ad0c(fn_01e2ad0c(lf_o, hf_o), 981668463u)));
    out[24] = (uint8_t)lf_pct;
    out[25] = (uint8_t)(100u - lf_pct);

    uint32_t ratio = fn_01e2b3c2(lf_o, fn_01e2ad0c(hf_o, 981668463u));
    store_u32(out, 4u, (fn_01e2b092(ratio, 1084227584u) > 0) ? 1084227584u : ratio);

    uint32_t hr_o = res_w[7];
    out[37] = (uint8_t)fn_01e2bd22(hr_o);

    uint32_t sbp = 0u, dbp = 0u;
    fn_01e1de80(hr_o, &sbp, &dbp);
    out[38] = (uint8_t)fn_01e2bd22(sbp);
    out[39] = (uint8_t)fn_01e2bd22(dbp);

    uint8_t *cb_obj = (uint8_t *)load_ptr(g_ram_3ab0, 196u);
    load_ev_cb(cb_obj, 16u)(21u, out);
}

/* Cluster C63 absorbed into fn_01e1f2e8; no external callers */
void fn_01e206e6(void) {}

/* =========================================================================
 * fn_01e2070c (10_text1_tu00.S:56639) — PPG Sample Batch Feeder to HRV Core
 * ========================================================================= */
uint32_t fn_01e2070c(const uint8_t *a0, const uint8_t *a1)
{
    const uint8_t *samples =
        (const uint8_t *)load_ptr((const uint8_t *)load_ptr(a1, 4u), 0u);
    uint8_t ch_mask = ((const uint8_t *)load_ptr(a0, 12u))[30];

    for (uint32_t i = 0u; i < load_u32(a1, 0u); i++) {
        uint32_t val = 0u;
        if ((ch_mask & 1u) != 0u) {
            val = load_u32(samples, i * 20u);
        } else if ((ch_mask & 4u) != 0u) {
            val = load_u32(samples, i * 20u + 8u);
        } else if ((ch_mask & 2u) != 0u) {
            val = load_u32(samples, i * 20u + 4u);
        }

        uint8_t *hrv_ctx = (uint8_t *)load_ptr(g_ram_3ab0, 200u);
        void *resamp = load_ptr(hrv_ctx, 4u);
        if (resamp != NULL) {
            uint32_t n_out = 0u;
            fn_01e16fce(resamp, 1u, &val, 1u, &n_out);
            for (uint32_t j = 0u; j < n_out; j++) {
                uint8_t *hc = (uint8_t *)load_ptr(g_ram_3ab0, 200u);
                uint8_t *rs = (uint8_t *)load_ptr(hc, 4u);
                uint32_t f_val = load_u32((const uint8_t *)load_ptr(rs, 72u), j << 2);
                fn_01e1f2e8(hc, (uint32_t)fn_01e2b57c(f_val));
            }
        } else {
            fn_01e1f2e8(hrv_ctx, val);
        }
    }

    return 0u;
}

/* =========================================================================
 * QMA6100P IMU Driver (I2C addr in g_ram_0ad4[0], ctx in g_ram_3ab0+204)
 * ========================================================================= */

/* fn_01e207b4 (10_text1_tu00.S:56718) — Write single QMA6100P register */
int32_t fn_01e207b4(uint32_t reg, uint32_t val)
{
    uint32_t buf_w[1];
    uint8_t *buf = (uint8_t *)(void *)buf_w;
    buf[0] = (uint8_t)(reg & 0x7Fu);
    buf[1] = (uint8_t)val;

    uint8_t *ctx = (uint8_t *)load_ptr(g_ram_3ab0, 204u);
    uint8_t *ops = (uint8_t *)load_ptr(ctx, 8u);
    uint32_t ret = load_i2c_xfer(ops, 0u)((uint32_t)g_ram_0ad4[0], buf, 2u, NULL, 0u);
    return (ret != 0u) ? -1 : 0;
}

/* fn_01e207f0 (10_text1_tu00.S:56749) — Millisecond delay via indirect goto r1 */
uint32_t fn_01e207f0(uint32_t ms)
{
    uint8_t *ctx = (uint8_t *)load_ptr(g_ram_3ab0, 204u);
    uint8_t *ops = (uint8_t *)load_ptr(ctx, 8u);
    tk5_delay_us_fn delay_fn = load_delay_us(ops, 8u);
    return delay_fn(ms * 1000u);
}

/* fn_01e20806 (10_text1_tu00.S:56763) — Read QMA6100P register(s) */
int32_t fn_01e20806(uint32_t reg, void *buf, uint32_t len)
{
    uint8_t r = (uint8_t)(reg & 0x7Fu);
    uint8_t *ctx = (uint8_t *)load_ptr(g_ram_3ab0, 204u);
    uint8_t *ops = (uint8_t *)load_ptr(ctx, 8u);
    uint32_t ret = load_i2c_xfer(ops, 0u)((uint32_t)g_ram_0ad4[0], &r, 1u, buf, len);
    return (ret != 0u) ? -1 : 0;
}

/* fn_01e20840 (10_text1_tu00.S:56794) — Soft-reset QMA6100P & wait NVM ready */
uint32_t fn_01e20840(void)
{
    uint8_t status = 0u;
    if (fn_01e207b4(54u, 182u) != 0) {
        return 1u;
    }
    fn_01e207f0(5u);
    if (fn_01e207b4(54u, 0u) != 0) {
        return 1u;
    }
    if (fn_01e20806(51u, &status, 1u) != 0) {
        return 1u;
    }

    int32_t tries = 0;
    for (;;) {
        if ((status & 5u) == 5u) {
            break;
        }
        if (fn_01e20806(51u, &status, 1u) != 0) {
            continue;
        }
        fn_01e207f0(5u);
        if ((status & 5u) == 5u) {
            break;
        }
        int32_t next = tries + 1;
        if (tries >= 101) {
            tries = next;
            break;
        }
        tries = next;
    }

    return (tries > 100) ? 1u : 0u;
}

/* fn_01e208ac (10_text1_tu00.S:56851) — Wake QMA6100P & read chip ID (reg 0) */
int32_t fn_01e208ac(uint8_t *out)
{
    fn_01e207b4(17u, 132u);
    return fn_01e20806(0u, out, 1u);
}

/* fn_01e208c0 (10_text1_tu00.S:56868) — Probe QMA6100P at I2C 0x12/0x13.
 * Absorbs Cluster C64 (fn_01e20938). */
uint32_t fn_01e208c0(void *ctx)
{
    uint8_t cur_addr = g_ram_0ad4[0];
    store_ptr(g_ram_3ab0, 204u, ctx);

    uint32_t found = 0u;
    uint8_t id = 0u;

    if ((cur_addr & 0xFEu) == 18u) {
        uint8_t id2 = 0u;
        if (fn_01e20840() == 0u) {
            /* C64 (fn_01e20938) absorbed */
            fn_01e207f0(10u);
            fn_01e208ac(&id2);
            if (id2 == 144u || id2 == 250u) {
                return 0u;
            }
        }
    }

    for (int32_t attempt = 2; attempt != 0; attempt--) {
        uint32_t prev_found = found;
        uint32_t addr = 18u;
        for (;;) {
            g_ram_0ad4[0] = (uint8_t)addr;
            if ((addr & 0xFFu) > 19u) {
                found = prev_found;
                break;
            }
            if (fn_01e20840() == 0u) {
                fn_01e207f0(10u);
                fn_01e208ac(&id);
                found = 1u;
                if (id == 144u || id == 250u) {
                    break;
                }
                fn_01e207f0(10u);
            }
            addr = (uint32_t)g_ram_0ad4[0] + 1u;
        }
    }

    return ((found & 1u) != 0u) ? 0u : 1u;
}

/* Cluster C64 absorbed into fn_01e208c0; no external callers */
void fn_01e20938(void) {}

/* fn_01e20952 (10_text1_tu00.S:56945) — Write QMA6100P range register (reg 15) */
int32_t fn_01e20952(uint32_t range_code)
{
    return fn_01e207b4(15u, range_code);
}

/* fn_01e20958 (10_text1_tu00.S:56955) — Read QMA6100P FIFO & reset FIFO */
int32_t fn_01e20958(uint8_t *dst, uint32_t *cnt_inout)
{
    uint32_t out_cnt = 0u;
    uint8_t fifo_n = 0u;
    int32_t err = fn_01e20806(14u, &fifo_n, 1u);

    if (err == 0) {
        uint32_t n = (uint32_t)fifo_n & 0x7Fu;
        fifo_n = (uint8_t)n;
        if (n != 0u) {
            uint32_t cap = *cnt_inout;
            int32_t extra = 0;
            uint32_t overflow = 0u;
            int32_t do_read = 1;

            if (n > cap) {
                fifo_n = (uint8_t)cap;
                if ((cap & 0xFFu) == 0u) {
                    do_read = 0;
                } else {
                    extra = (int32_t)(n - cap);
                    overflow = 1u;
                    n = cap;
                }
            }

            if (do_read) {
                err += fn_01e20806(63u, dst, (n * 6u) & 0xFFu);
                if (overflow != 0u) {
                    uint32_t disc_w[2];
                    uint8_t *disc = (uint8_t *)(void *)disc_w;
                    for (int32_t i = 0; i < extra; i++) {
                        fn_01e20806(63u, disc, 6u);
                    }
                }
            }
        }
        err += fn_01e207b4(62u, 71u);
        out_cnt = (uint32_t)fifo_n;
    }

    *cnt_inout = out_cnt;
    return err;
}

/* fn_01e209d6 (10_text1_tu00.S:57017) — Init & start QMA6100P IMU */
uint32_t fn_01e209d6(uint8_t *ctx)
{
    if (g_ram_3ab0[208] != 0u) {
        return 11u;
    }

    store_ptr(g_ram_3ab0, 204u, ctx);
    uint8_t *cfg = (uint8_t *)load_ptr(ctx, 0u);
    uint16_t wm = load_u16(g_ram_0b10, 6u);
    uint16_t req_wm = load_u16(cfg, 16u);
    if (req_wm > wm) {
        wm = req_wm;
        store_u16(g_ram_0b10, 6u, wm);
    }
    if (wm >= 63u) {
        wm = 62u;
        store_u16(g_ram_0b10, 6u, wm);
    }

    uint32_t odr = load_u32((const uint8_t *)load_ptr(ctx, 12u), 56u);
    if (fn_01e2b090(odr, 0u) != 0) {
        store_u32(g_ram_0b10, 44u, odr);
    } else {
        odr = load_u32(g_ram_0b10, 44u);
    }

    uint32_t odr_tbl[4];
    rom_memcpy(odr_tbl, ro_01e39b18, 16u);

    uint8_t *bus = (uint8_t *)load_ptr(ctx, 4u);
    tk5_imu_reg_desc_t desc;
    rom_memset(&desc, 0, sizeof(desc));
    desc.field_00  = load_u32(bus, 36u);
    desc.i2c_freq  = 400000u;
    desc.flag_08   = 1u;
    desc.field_0c  = load_u32(bus, 40u);
    desc.period_us = fn_01e2bd22(
        fn_01e2b3c2(
            fn_01e2b95c(fn_01e2b602((int32_t)((uint32_t)wm * 1000000u)), 1061997773u),
            odr));
    desc.watermark = wm;
    desc.field_18  = 1u;
    desc.irq_mode  = (cfg[32] != 0u) ? 0u : 2u;

    uint32_t matched = fn_01e164e6(odr, odr_tbl, 4u);
    desc.odr_f32   = (fn_01e2b092(matched, 0u) > 0)
                         ? load_u32(g_ram_0b10, 44u)
                         : 1103626240u;
    desc.odr_table = odr_tbl;
    desc.odr_count = 4u;
    desc.flag_2b   = 0u;

    load_ev_cb(ctx, 16u)(30u, &desc);

    if (fn_01e20840() != 0u) {
        return 11u;
    }

    fn_01e207f0(50u);

    uint8_t st69 = 0u;
    for (uint32_t tries = 0u; ; ) {
        fn_01e20806(69u, &st69, 1u);
        if ((st69 & 240u) == 192u) {
            break;
        }
        fn_01e20840();
        tries++;
        if ((tries & 0xFFu) >= 100u) {
            return 11u;
        }
    }

    fn_01e207b4(74u, 40u);
    fn_01e207b4(80u, 81u);
    fn_01e207b4(86u, 1u);
    fn_01e20952(2u);
    fn_01e207b4(16u, 6u);
    fn_01e207b4(17u, 132u);
    fn_01e207f0(5u);
    fn_01e207b4(32u, 5u);
    fn_01e207f0(5u);
    fn_01e207b4(95u, 128u);
    fn_01e207f0(5u);
    fn_01e207b4(95u, 0u);
    fn_01e207f0(5u);

    uint8_t r23 = 0u, r26 = 0u, r28 = 0u;
    fn_01e20806(23u, &r23, 1u);
    fn_01e20806(26u, &r26, 1u);
    fn_01e20806(28u, &r28, 1u);
    fn_01e207b4(62u, 71u);
    fn_01e207b4(23u, (uint32_t)r23 | 32u);
    fn_01e207b4(26u, (uint32_t)r26 | 32u);

    uint16_t rng = load_u16(g_ram_0b10, 4u);
    uint32_t rng_code;
    if (rng == 2u) {
        rng_code = 1u;
    } else if (rng == 32u) {
        rng_code = 15u;
    } else if (rng == 8u) {
        rng_code = 4u;
    } else if (rng == 16u) {
        rng_code = 8u;
    } else {
        if (rng != 4u) {
            store_u16(g_ram_0b10, 4u, 4u);
        }
        rng_code = 2u;
    }
    fn_01e20952(rng_code);

    uint32_t odr2 = load_u32(
        (const uint8_t *)load_ptr((const uint8_t *)load_ptr(g_ram_3ab0, 204u), 12u),
        56u);
    if (fn_01e2b08c(odr2, 0u) != 0) {
        store_u32(g_ram_0b10, 44u, odr2);
    } else {
        odr2 = load_u32(g_ram_0b10, 44u);
    }

    uint32_t odr_reg;
    if (fn_01e2b08c(odr2, 1095237632u) == 0) {
        odr_reg = 7u;
    } else if (fn_01e2b08c(odr2, 1103626240u) == 0) {
        odr_reg = 6u;
    } else if (fn_01e2b08c(odr2, 1112014848u) == 0) {
        odr_reg = 5u;
    } else if (fn_01e2b08c(odr2, 1120403456u) == 0) {
        odr_reg = 0u;
    } else {
        store_u32(g_ram_0b10, 44u, 1103626240u);
        odr_reg = 6u;
    }
    fn_01e207b4(16u, odr_reg);

    uint8_t *fifo_buf = (uint8_t *)fn_01e15c04((uint32_t)load_u16(g_ram_0b10, 6u) * 6u);
    store_ptr(g_ram_3ab0, 212u, fifo_buf);
    store_ptr(g_ram_3cb0, 96u, fifo_buf);
    if (fifo_buf == NULL) {
        return 7u;
    }

    uint32_t flush_cnt = (uint32_t)load_u16(g_ram_0b10, 6u);
    fn_01e20958(fifo_buf, &flush_cnt);
    g_ram_3ab0[208] = 1u;
    return 0u;
}

/* fn_01e20c3c (10_text1_tu00.S:57268) — Read & shift QMA6100P FIFO batch */
uint32_t fn_01e20c3c(void *unused, void **out_ptr)
{
    (void)unused;
    if (g_ram_3ab0[208] == 0u) {
        return 6u;
    }

    uint32_t wm = (uint32_t)load_u16(g_ram_0b10, 6u);
    uint8_t *buf = (uint8_t *)load_ptr(g_ram_3ab0, 212u);
    store_u32(g_ram_0b10, 68u, wm);

    uint32_t cnt = wm;
    uint32_t ret;
    if (fn_01e20958(buf, &cnt) != 0) {
        ret = 9u;
        cnt = 0u;
    } else {
        for (uint32_t i = 0u; i < cnt; i++) {
            int16_t *s = (int16_t *)(void *)(buf + i * 6u);
            s[0] = (int16_t)(s[0] / 4);
            s[1] = (int16_t)(s[1] / 4);
            s[2] = (int16_t)(s[2] / 4);
        }
        ret = 0u;
    }

    store_u32(g_ram_0b10, 68u, cnt);
    *out_ptr = g_ram_0b10 + 68u;
    return ret;
}

/* fn_01e20cae (10_text1_tu00.S:57321) — Stop & free QMA6100P IMU */
uint32_t fn_01e20cae(void)
{
    if (g_ram_3ab0[208] == 0u) {
        return 6u;
    }
    fn_01e207b4(17u, 135u);
    fn_01e15bd4(load_ptr(g_ram_3ab0, 212u));
    g_ram_3ab0[208] = 0u;
    return 0u;
}

/* fn_01e20d22 (10_text1_tu00.S:57375) — QMA6100P ioctl dispatcher.
 * Absorbs Cluster C65 (fn_01e20dd4). */
uint32_t fn_01e20d22(void *dev, const uint8_t *req)
{
    if (g_ram_3ab0[208] == 0u) {
        return 6u;
    }

    uint32_t cmd = load_u32(req, 0u);
    switch (cmd) {
    case 0u:
        ((uint8_t *)load_ptr(req, 4u))[0] = 13u;
        return 0u;

    case 2u:
        store_u32((uint8_t *)load_ptr(req, 4u), 0u, load_u32(g_ram_0b10, 44u));
        return 0u;

    case 5u: {
        uint8_t *out = (uint8_t *)load_ptr(req, 4u);
        store_u16(out, 0u, load_u16(g_ram_0b10, 4u));
        store_u16(out, 2u, 0u);
        store_u16(out, 4u, 0u);
        store_u16(out, 6u, 32u);
        store_u16(out, 8u, 0u);
        store_u16(out, 10u, 0u);
        return 0u;
    }

    case 6u: {
        uint16_t rng = load_u16((const uint8_t *)load_ptr(req, 4u), 0u);
        if (rng == 0u || rng == load_u16(g_ram_0b10, 4u)) {
            return 4u;
        }
        if ((uint16_t)(rng - 2u) > 30u) {
            return 4u;
        }
        if ((((uint32_t)rng + 65535u) & (uint32_t)rng) != 0u) {
            return 4u;
        }

        uint32_t code;
        if (rng == 32u) {
            code = 15u;
        } else if (rng == 4u) {
            code = 2u;
        } else if (rng == 8u) {
            code = 4u;
        } else if (rng == 16u) {
            code = 8u;
        } else if (rng == 2u) {
            code = 1u;
        } else {
            return 11u;
        }

        if (fn_01e20952(code) != 0) {
            return 11u;
        }

        /* C65 (fn_01e20dd4) absorbed */
        store_u16(g_ram_0b10, 4u, rng);
        fn_01e20cd4(dev);
        return 0u;
    }

    case 34u:
        store_u16((uint8_t *)load_ptr(req, 4u), 0u, load_u16(g_ram_0b10, 6u));
        return 0u;

    default:
        return 1u;
    }
}

/* Cluster C65 absorbed into fn_01e20d22; no external callers */
void fn_01e20dd4(void) {}

/* =========================================================================
 * SC7A2x IMU Bus / Register Helpers (I2C addr g_ram_0b10[2], ctx g_ram_3ab0+216)
 * ========================================================================= */

/* fn_01e20ddc (10_text1_tu00.S:57483) — SC7A2x I2C register read (auto-inc if len>1) */
uint32_t fn_01e20ddc(uint32_t reg, void *buf, uint32_t len)
{
    uint8_t r = (uint8_t)((reg & 63u) | ((len > 1u) ? 0x80u : 0u));
    uint8_t *ctx = (uint8_t *)load_ptr(g_ram_3ab0, 216u);
    uint8_t *ops = (uint8_t *)load_ptr(ctx, 8u);
    return load_i2c_xfer(ops, 0u)((uint32_t)g_ram_0b10[2], &r, 1u, buf, len);
}

uint32_t tk5_algo_key32_get(uint32_t reg, void *buf, uint32_t len)
    __attribute__((alias("fn_01e20ddc")));

/* fn_01e20e1a (10_text1_tu00.S:57515) — Read single SC7A2x register (1=ok, 0=err) */
uint32_t fn_01e20e1a(uint32_t reg, uint8_t *out)
{
    return (fn_01e20ddc(reg, out, 1u) == 0u) ? 1u : 0u;
}

/* fn_01e20e2a (10_text1_tu00.S:57531) — Read SC7A2x WHO_AM_I into g_ram_38d9 */
uint32_t fn_01e20e2a(void)
{
    return fn_01e20e1a(15u, g_ram_38d9);
}

/* fn_01e20e34 (10_text1_tu00.S:57541) — Probe SC7A2x at I2C 0x18/0x19 */
uint32_t fn_01e20e34(void *ctx)
{
    uint8_t cur_addr = g_ram_0b10[2];
    store_ptr(g_ram_3ab0, 216u, ctx);

    if ((cur_addr & 0xFEu) == 24u) {
        fn_01e20e2a();
        if ((g_ram_38b0[41] | 2u) == 19u) {
            return 0u;
        }
    }

    for (int32_t attempt = 2; attempt != 0; attempt--) {
        uint32_t addr = 24u;
        for (;;) {
            g_ram_0b10[2] = (uint8_t)addr;
            if ((addr & 0xFFu) > 25u) {
                break;
            }
            fn_01e20e2a();
            if ((g_ram_38b0[41] | 2u) == 19u) {
                return 0u;
            }
            uint8_t *c = (uint8_t *)load_ptr(g_ram_3ab0, 216u);
            uint8_t *ops = (uint8_t *)load_ptr(c, 8u);
            load_delay_us(ops, 8u)(10000u);
            addr = (uint32_t)g_ram_0b10[2] + 1u;
        }
    }

    g_ram_0b10[2] = 25u;
    return 1u;
}

/* fn_01e20ea2 (10_text1_tu00.S:57591) — SC7A2x I2C register burst write */
uint32_t fn_01e20ea2(uint32_t reg, const void *buf, uint32_t len)
{
    uint32_t tx_w[4];
    uint8_t *tx = (uint8_t *)(void *)tx_w;
    tx[0] = (uint8_t)(reg & 63u);
    rom_memcpy(tx + 1u, buf, len);

    uint8_t *ctx = (uint8_t *)load_ptr(g_ram_3ab0, 216u);
    uint8_t *ops = (uint8_t *)load_ptr(ctx, 8u);
    return load_i2c_xfer(ops, 0u)((uint32_t)g_ram_0b10[2], tx, len + 1u, NULL, 0u);
}

/* fn_01e20ede (10_text1_tu00.S:57620) — Write single SC7A2x register (1=ok, 0=err) */
uint32_t fn_01e20ede(uint32_t reg, uint32_t val)
{
    uint8_t v = (uint8_t)val;
    return (fn_01e20ea2(reg, &v, 1u) == 0u) ? 1u : 0u;
}

uint32_t tk5_algo_call_20ea2(uint32_t reg, uint32_t val)
    __attribute__((alias("fn_01e20ede")));

/* fn_01e20ef8 (10_text1_tu00.S:57642) — Set SC7A2x power mode (0=PD, 1=LP, 2=NM) */
void fn_01e20ef8(uint32_t mode)
{
    uint8_t r32 = 0u, r35 = 0u;
    if (fn_01e20e1a(32u, &r32) == 0u) {
        return;
    }
    if (fn_01e20e1a(35u, &r35) == 0u) {
        return;
    }

    if (r32 <= 15u) {
        r32 |= (uint8_t)(g_ram_3650[0] & 0xF0u);
    }

    if (mode == 2u) {
        r32 &= 247u;
        r35 &= 249u;
    } else if (mode == 1u) {
        r32 |= 8u;
        r35 &= 247u;
    } else if (mode == 0u) {
        g_ram_3650[0] = r32;
        r32 &= 15u;
    } else {
        return;
    }

    if (fn_01e20ede(32u, (uint32_t)r32) == 0u) {
        return;
    }
    fn_01e20ede(35u, (uint32_t)r35);
}

/* fn_01e20f74 (10_text1_tu00.S:57699) — Set SC7A2x ODR (CTRL_REG1[7:4]) */
void fn_01e20f74(uint32_t odr_code)
{
    uint8_t r32 = 0u;
    if (fn_01e20e1a(32u, &r32) == 0u) {
        return;
    }
    r32 = (uint8_t)((r32 & 15u) | ((odr_code << 4) & 0xF0u));
    fn_01e20ede(32u, (uint32_t)r32);
}

/* fn_01e20f9c (10_text1_tu00.S:57723) — Set SC7A2x full-scale range (CTRL_REG4[5:4]) */
uint32_t fn_01e20f9c(uint32_t fs_code)
{
    uint8_t r35 = 0u;
    if (fn_01e20e1a(35u, &r35) == 0u) {
        return 0u;
    }
    r35 = (uint8_t)((r35 & 207u) | ((fs_code << 4) & 0xFFu));
    return (fn_01e20ede(35u, (uint32_t)r35) != 0u) ? 1u : 0u;
}

/* fn_01e20fcc (10_text1_tu00.S:57753) — Read SC7A2x FIFO sample count (reg 47 & 0x1F) */
uint32_t fn_01e20fcc(uint8_t *cnt_out)
{
    uint8_t r47 = 0u;
    if (fn_01e20e1a(47u, &r47) == 0u) {
        return 0u;
    }
    *cnt_out = (uint8_t)(r47 & 31u);
    return 1u;
}

/* fn_01e20ff2 (10_text1_tu00.S:57778) — Read SC7A2x INT1_SRC (reg 49) */
uint32_t fn_01e20ff2(uint8_t *src_out)
{
    return (fn_01e20e1a(49u, src_out) != 0u) ? 1u : 0u;
}

#else
typedef int tk5_spo2_algo_core_host_stub_t;
#endif
