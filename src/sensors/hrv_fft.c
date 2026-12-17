/* TK5 HRV Pipeline & Double-Precision KissFFT Core
 * (Slice S18 of asm/reloc/10_text1_tu00.S, lines 52663..54749).
 *
 * Dissolves all 6 remaining gates (1,954 insns):
 *   fn_01e1da40,
 *   fn_01e1dad8 (+ alias tk5_algo_obj_release_fields),
 *   fn_01e1db12, fn_01e1de44, fn_01e1de80, fn_01e1df4c.
 * (fn_01e1dac6 already lives in src/power/fuel_lut.c.)
 */

#include <stddef.h>
#include <stdint.h>

#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

/* Rodata strings & default HRV config (asm/reloc/20_rodata.S) */
extern const char    ro_01e379d2[]; /* "HRV0" */
extern const char    ro_01e379d7[]; /* "HRV1" */
extern const uint8_t ro_01e39690[]; /* default HRV config descriptor */

/* External C / asm callees */
extern uint32_t fn_01e07650(uint32_t sample_f, uint32_t alpha_f, uint32_t *state_f);
extern void     fn_01e081b2(void *cfg, uint32_t flag);
extern uint32_t fn_01e08286(uint32_t hr_f, uint32_t *sbp_p, uint32_t *dbp_p);
extern void     fn_01e0cc0c(void *cfg, uint32_t ch, uint32_t *out_fs);
extern void     fn_01e105b0(uint32_t a, uint32_t b);
extern void     fn_01e15bd4(void *ptr);
extern void    *fn_01e15c04(uint32_t size);
extern void     fn_01e16cd8(void);
extern void     fn_01e16d20(void *obj);
extern void     fn_01e16e4a(void *obj);
extern void     fn_01e16e6a(void *obj);
extern void    *fn_01e19a8e(uint32_t count, uint32_t elem_size);
extern uint32_t fn_01e1a18a(void *out_slot, const char *tag, uint32_t in_fs,
                            uint32_t out_fs, uint32_t a4, uint32_t a5,
                            uint32_t a6, uint32_t a7, uint32_t a8, uint32_t a9);
extern uint32_t fn_01e1aeb4(void *out_slot, uint32_t fs_f, uint32_t a2,
                            uint32_t a3, uint32_t a4, uint32_t a5,
                            uint32_t a6, uint32_t a7);
extern void    *fn_01e1af74(uint32_t count);
extern void     fn_01e1be66(const uint32_t *sample3);

/* Softfloat primitives (scalar uint32_t for f32, uint64_t for f64 ABI) */
extern uint32_t fn_01e26fc8(uint32_t x);              /* cosf */
extern uint64_t fn_01e27050(uint64_t x);              /* floor */
extern uint32_t fn_01e271b6(uint32_t x);              /* sinf */
extern uint32_t fn_01e27410(uint32_t x);              /* sqrtf */
extern uint64_t fn_01e2a9fe(uint64_t a, uint64_t b);  /* __adddf3 */
extern int32_t  fn_01e2b032(uint32_t a, uint32_t b);  /* __cmpf2 / __ltf2 */
extern int32_t  fn_01e2b08e(uint32_t a, uint32_t b);  /* __ltf2 */
extern int32_t  fn_01e2b092(uint32_t a, uint32_t b);  /* __gtf2 */
extern uint32_t fn_01e2b3c2(uint32_t a, uint32_t b);  /* __divsf3 */
extern uint32_t fn_01e2b57c(uint32_t x);              /* __fixsfsi */
extern uint32_t fn_01e2b602(uint32_t x);              /* __floatsisf */
extern uint64_t fn_01e2b68a(uint64_t a, uint64_t b);  /* __muldf3 */
extern uint32_t fn_01e2b95c(uint32_t a, uint32_t b);  /* __mulsf3 */
extern uint64_t fn_01e2ba9e(uint64_t a, uint64_t b);  /* __subdf3 */
extern uint32_t fn_01e2baa6(uint32_t a, uint32_t b);  /* __subsf3 */
extern uint64_t fn_01e2bcca(uint32_t x);              /* __extendsfdf2 */
extern uint32_t fn_01e2bd22(uint32_t x);              /* __fixunssfsi */
extern uint32_t fn_01e2bdd8(uint64_t x);              /* __truncdfsf2 */

typedef struct {
    uint64_t r;
    uint64_t i;
} tk5_cpx_d64_t;

static inline void cpx_mul(const tk5_cpx_d64_t *a, const tk5_cpx_d64_t *b,
                           tk5_cpx_d64_t *out)
{
    uint64_t ar = a->r, ai = a->i;
    uint64_t br = b->r, bi = b->i;
    out->r = fn_01e2ba9e(fn_01e2b68a(ar, br), fn_01e2b68a(ai, bi));
    out->i = fn_01e2a9fe(fn_01e2b68a(ar, bi), fn_01e2b68a(ai, br));
}

static inline void cpx_add(const tk5_cpx_d64_t *a, const tk5_cpx_d64_t *b,
                           tk5_cpx_d64_t *out)
{
    out->r = fn_01e2a9fe(a->r, b->r);
    out->i = fn_01e2a9fe(a->i, b->i);
}

static inline void cpx_sub(const tk5_cpx_d64_t *a, const tk5_cpx_d64_t *b,
                           tk5_cpx_d64_t *out)
{
    out->r = fn_01e2ba9e(a->r, b->r);
    out->i = fn_01e2ba9e(a->i, b->i);
}

/* sub_01e1da40 (10_text1_tu00.S:52668) — feed PPG/IMU sample batch into HRV */
uint32_t fn_01e1da40(void *unused, uint32_t *batch)
{
    (void)unused;
    uint8_t *hrv = g_ram_46f0;
    if (hrv[173] != 0u) {
        return 0u;
    }
    if (hrv[197] == 0u && hrv[151] != 0u) {
        uint8_t key = (uint8_t)((hrv[141] ^ hrv[133]) & hrv[142]);
        if (hrv[148] == 0u || hrv[140] != key) {
            batch[0] = 0u;
            return 0u;
        }
    }

    uint8_t *base = *(uint8_t **)(void *)(*(void **)(void *)(batch + 1u));
    uint32_t i = 0u;
    while (i < batch[0]) {
        uint32_t *s = (uint32_t *)(void *)(base + i * 20u);
        uint32_t v1, v2;
        if (hrv[160] != 0u) {
            v1 = *(uint32_t *)(void *)(hrv + 60u) + s[1];
            s[1] = v1;
            v2 = *(uint32_t *)(void *)(hrv + 56u) + s[2];
            s[2] = v2;
        } else {
            v1 = s[1];
            v2 = s[2];
        }
        uint32_t tmp[3];
        tmp[0] = s[0];
        tmp[1] = v2;
        tmp[2] = v1;
        fn_01e1be66(tmp);
        i++;
    }
    return 0u;
}

/* tk5_algo_obj_release_fields / sub_01e1dad8 (10_text1_tu00.S:52749) */
void fn_01e1dad8(void *obj_v)
{
    void **obj = (void **)obj_v;
    if (obj == NULL) {
        return;
    }
    const uint8_t *cfg = (const uint8_t *)obj[0];
    if ((cfg[7] & 1u) != 0u) {
        fn_01e15bd4(obj[4]);
        fn_01e15bd4(obj[2]);
        fn_01e15bd4(obj[1]);
        fn_01e15bd4(obj[3]);
    }
    fn_01e16e6a(obj[7]);
    fn_01e16e6a(obj[6]);
    fn_01e15bd4(obj);
}
extern void tk5_algo_obj_release_fields(void *obj_v)
    __attribute__((alias("fn_01e1dad8")));

/* sub_01e1db12 (10_text1_tu00.S:52781) — init HRV pipeline & KissFFT plan */
uint32_t fn_01e1db12(void *cfg_v, uint32_t *out_status)
{
    uint8_t *cfg = (uint8_t *)cfg_v;
    void **slot = (void **)(void *)(g_ram_3ab0 + 200u);

    if (*slot != NULL) {
        void **prev = (void **)*slot;
        fn_01e16e4a(prev[2]);
        fn_01e16d20(((void **)*slot)[1]);
        fn_01e1dad8(((void **)*slot)[0]);
        fn_01e15bd4(*slot);
        *slot = NULL;
    }

    uint8_t *ctx = (uint8_t *)fn_01e19a8e(1u, 24u);
    *slot = ctx;
    if (ctx == NULL) {
        return 7u;
    }

    uint32_t fs_f = 0u;
    fn_01e0cc0c(cfg, 2u, &fs_f);

    uint8_t *sub = *(uint8_t **)(void *)(*(uint8_t **)(void *)(cfg + 12u) + 8u);
    int did_high = 0;
    if (sub != NULL) {
        uint32_t sub_fs = *(uint32_t *)(void *)(sub + 20u);
        if (fn_01e2b092(sub_fs, fs_f) > 0) {
            uint32_t target =
                (fn_01e2b08e(sub_fs, 1103626240u) < 0) ? 1103626240u : sub_fs;
            uint8_t *c = (uint8_t *)*slot;
            if (fn_01e1a18a(c + 4u, ro_01e379d2, fs_f, target,
                            *(uint32_t *)(void *)(sub + 8u), 1u, 3u, 2u, 2u,
                            1077936128u) == 0u) {
                fs_f = target;
            }
            did_high = 1;
        }
    }
    if (!did_high && fn_01e2b08e(fs_f, 1103626240u) < 0) {
        uint8_t *c = (uint8_t *)*slot;
        if (fn_01e1a18a(c + 4u, ro_01e379d7, fs_f, 1103626240u, 4u, 1u, 3u, 2u,
                        2u, 1077936128u) == 0u) {
            fs_f = 1103626240u;
        }
    }

    *(void **)(void *)(g_ram_3ab0 + 196u) = cfg;
    uint8_t *c15 = (uint8_t *)*slot;
    if (c15 == NULL) {
        goto fail_ctx;
    }

    *(uint32_t *)(void *)(c15 + 16u) = fn_01e2b57c(fs_f);

    uint8_t *hrv_cfg =
        *(uint8_t **)(void *)(*(uint8_t **)(void *)(cfg + 12u) + 92u);
    uint32_t use_fft = 1u;
    uint32_t has_cfg = 0u;
    uint32_t step = 2u;
    uint32_t win_n = 24u;

    if (hrv_cfg != NULL && *(uint32_t *)(void *)hrv_cfg == 2u) {
        win_n = *(uint16_t *)(void *)(hrv_cfg + 4u);
        step = hrv_cfg[6];
        has_cfg = 1u;
        if (!(win_n >= 24u && step < win_n)) {
            step = 2u;
            win_n = 24u;
        }
        use_fft = hrv_cfg[7] & 1u;
    }

    if (win_n < 20u || (step - 1u) >= win_n) {
        goto fail_ctx;
    }

    uint8_t *obj = (uint8_t *)fn_01e19a8e(1u, 80u);
    if (obj == NULL) {
        goto fail_ctx;
    }

    void *buf24 = fn_01e1af74(win_n);
    *(void **)(void *)(obj + 24u) = buf24;
    if (buf24 == NULL) {
        goto fail_obj;
    }

    void *buf28 = fn_01e1af74(8u);
    *(void **)(void *)(obj + 28u) = buf28;
    if (buf28 == NULL) {
        goto fail_24;
    }

    if (use_fft != 0u) {
        uint32_t cpx_bytes = win_n << 4;
        void *b4 = fn_01e15c04(cpx_bytes);
        *(void **)(void *)(obj + 4u) = b4;
        if (b4 == NULL) {
            goto fail_28;
        }
        void *b8 = fn_01e15c04(cpx_bytes);
        *(void **)(void *)(obj + 8u) = b8;
        if (b8 == NULL) {
            goto fail_4;
        }
        void *b16 = fn_01e15c04(((win_n << 1) & 131068u) + 4u);
        *(void **)(void *)(obj + 16u) = b16;
        if (b16 == NULL) {
            goto fail_8;
        }
        uint8_t *st = (uint8_t *)fn_01e15c04(cpx_bytes + 264u);
        if (st == NULL) {
            *(void **)(void *)(obj + 12u) = NULL;
            goto fail_8;
        }

        *(uint32_t *)(void *)(st + 0u) = win_n;
        *(uint32_t *)(void *)(st + 4u) = 0u;
        uint32_t n_f = fn_01e2b602(win_n);
        tk5_cpx_d64_t *tw = (tk5_cpx_d64_t *)(void *)(st + 264u);
        for (int32_t k = 0; k < (int32_t)win_n; k++) {
            uint32_t ph = fn_01e2b3c2(
                fn_01e2b95c(fn_01e2b602((uint32_t)k), 3234402266u), n_f);
            uint32_t nph = fn_01e2baa6(0x80000000u, ph);
            if (*(uint32_t *)(void *)(st + 4u) != 0u) {
                ph = nph;
            }
            tw[k].r = fn_01e2bcca(fn_01e26fc8(ph));
            tw[k].i = fn_01e2bcca(fn_01e271b6(ph));
        }

        uint32_t fsqrt =
            fn_01e2bdd8(fn_01e27050(fn_01e2bcca(fn_01e27410(n_f))));
        int32_t *fac = (int32_t *)(void *)(st + 8u);
        int32_t rem = (int32_t)win_n;
        int32_t p = 4;
        do {
            while ((rem % p) != 0) {
                int32_t np = (p == 4) ? 2 : ((p == 2) ? 3 : (p + 2));
                p = (fn_01e2b092(fn_01e2b602((uint32_t)np), fsqrt) > 0) ? rem
                                                                        : np;
            }
            rem /= p;
            *fac++ = p;
            *fac++ = rem;
        } while (rem > 1);

        *(void **)(void *)(obj + 12u) = st;
    }

    *(uint32_t *)(void *)(obj + 20u) = fs_f;
    *(uint16_t *)(void *)(obj + 72u) = (uint16_t)step;
    *(void **)(void *)c15 = obj;

    if (has_cfg != 0u) {
        uint8_t *cur_cfg = *(uint8_t **)(void *)(g_ram_3ab0 + 196u);
        *(void **)(void *)obj =
            *(void **)(void *)(*(uint8_t **)(void *)(cur_cfg + 12u) + 92u);
    } else {
        *(const void **)(void *)obj = ro_01e39690;
    }

    if (fn_01e1aeb4(c15 + 8u, fs_f, 1082130432u, 1056964608u, 1077936128u,
                    1077936128u, 1134996139u, 1153138688u) != 0u) {
        fn_01e1dad8(*(void **)*slot);
        goto fail_ctx;
    }

    fn_01e081b2(cfg, 1u);
    *out_status = 2048u;
    return 0u;

fail_8:
    fn_01e15bd4(*(void **)(void *)(obj + 8u));
fail_4:
    fn_01e15bd4(*(void **)(void *)(obj + 4u));
fail_28:
    fn_01e16e6a(*(void **)(void *)(obj + 28u));
fail_24:
    fn_01e16e6a(*(void **)(void *)(obj + 24u));
fail_obj:
    fn_01e15bd4(obj);
fail_ctx:
    fn_01e16d20(((void **)*slot)[1]);
    fn_01e15bd4(*slot);
    *slot = NULL;
    return 11u;
}

/* sub_01e1de44 (10_text1_tu00.S:53096) — teardown HRV pipeline */
uint32_t fn_01e1de44(void *unused, uint32_t *out_status)
{
    (void)unused;
    void **slot = (void **)(void *)(g_ram_3ab0 + 200u);
    if (*slot != NULL) {
        fn_01e16d20(((void **)*slot)[1]);
        void **cur = (void **)*slot;
        fn_01e1dad8(cur[0]);
        fn_01e16e4a(cur[2]);
        fn_01e15bd4(*slot);
        *slot = NULL;
    }
    fn_01e16cd8();
    *out_status = 2048u;
    return 11u;
}

/* sub_01e1de80 (10_text1_tu00.S:53124) — HRV/BP baseline EMA updater */
void fn_01e1de80(uint32_t hr_f, uint32_t *sbp_p, uint32_t *dbp_p)
{
    if (fn_01e2b032(hr_f, 1106247680u) < 0) {
        return;
    }
    uint8_t *bp = g_ram_0a88;
    if (bp[62] == 0u) {
        return;
    }

    uint32_t hr_u = fn_01e2bd22(hr_f);
    bp[57] = (uint8_t)hr_u;
    uint32_t base_sbp = *(uint32_t *)(void *)(bp + 40u);
    uint32_t ok = fn_01e08286(hr_f, sbp_p, dbp_p);

    if (fn_01e2b092(base_sbp, 0u) > 0) {
        if (ok != 0u) {
            *(uint32_t *)(void *)(bp + 4u) =
                fn_01e07650(*sbp_p, 1056964608u, (uint32_t *)(void *)(bp + 12u));
            *(uint32_t *)(void *)(bp + 8u) =
                fn_01e07650(*dbp_p, 1056964608u, (uint32_t *)(void *)(bp + 16u));
        }
        return;
    }

    if (ok == 0u) {
        return;
    }
    if (bp[61] != 0u) {
        fn_01e105b0(bp[52], bp[53]);
        return;
    }

    *(uint32_t *)(void *)(bp + 12u) = *sbp_p;
    *(uint32_t *)(void *)(bp + 4u)  = *sbp_p;
    *(uint32_t *)(void *)(bp + 16u) = *dbp_p;
    *(uint32_t *)(void *)(bp + 8u)  = *dbp_p;
    bp[55] = (uint8_t)hr_u;
    *(uint32_t *)(void *)(bp + 40u) = *sbp_p;
    *(uint32_t *)(void *)(bp + 44u) = *dbp_p;
    *(uint32_t *)(void *)(bp + 48u) =
        fn_01e2b95c(fn_01e2b95c(*sbp_p, 1025758986u), 1048576000u);
}

/* sub_01e1df4c (10_text1_tu00.S:53195) — KissFFT double-precision kf_work */
void fn_01e1df4c(tk5_cpx_d64_t *Fout, const tk5_cpx_d64_t *f, int32_t fstride,
                 const int32_t *factors, const uint8_t *st)
{
    int32_t p = factors[0];
    int32_t m = factors[1];
    factors += 2;

    if (m == 1) {
        tk5_cpx_d64_t *dst = Fout;
        const tk5_cpx_d64_t *src = f;
        for (int32_t k = 0; k < p; k++) {
            rom_memcpy(dst, src, 16u);
            src += fstride;
            dst++;
        }
    } else {
        const tk5_cpx_d64_t *src = f;
        for (int32_t k = 0; k < p; k++) {
            fn_01e1df4c(Fout + k * m, src, fstride * p, factors, st);
            src += fstride;
        }
    }

    const tk5_cpx_d64_t *twiddles = (const tk5_cpx_d64_t *)(const void *)(st + 264u);

    switch (p) {
    case 2: {
        tk5_cpx_d64_t *f0 = Fout;
        const tk5_cpx_d64_t *tw1 = twiddles;
        for (int32_t k = m; k != 0; k--) {
            tk5_cpx_d64_t t;
            cpx_mul(&f0[m], tw1, &t);
            cpx_sub(f0, &t, &f0[m]);
            cpx_add(f0, &t, f0);
            tw1 += fstride;
            f0++;
        }
        break;
    }

    case 3: {
        uint64_t epi3_i = twiddles[fstride * m].i;
        tk5_cpx_d64_t *f0 = Fout;
        const tk5_cpx_d64_t *tw1 = twiddles;
        const tk5_cpx_d64_t *tw2 = twiddles;
        for (int32_t k = m; k != 0; k--) {
            tk5_cpx_d64_t s1, s2, s3, s0;
            cpx_mul(&f0[m], tw1, &s1);
            cpx_mul(&f0[2 * m], tw2, &s2);
            cpx_add(&s1, &s2, &s3);
            cpx_sub(&s1, &s2, &s0);

            f0[m].r = fn_01e2ba9e(f0->r, fn_01e2b68a(s3.r, 0x3FE0000000000000ULL));
            f0[m].i = fn_01e2ba9e(f0->i, fn_01e2b68a(s3.i, 0x3FE0000000000000ULL));
            cpx_add(f0, &s3, f0);

            uint64_t d_i = fn_01e2b68a(epi3_i, s0.i);
            uint64_t d_r = fn_01e2b68a(epi3_i, s0.r);

            f0[2 * m].r = fn_01e2a9fe(d_i, f0[m].r);
            f0[2 * m].i = fn_01e2ba9e(f0[m].i, d_r);
            f0[m].r = fn_01e2ba9e(f0[m].r, d_i);
            f0[m].i = fn_01e2a9fe(d_r, f0[m].i);

            tw1 += fstride;
            tw2 += 2 * fstride;
            f0++;
        }
        break;
    }

    case 4: {
        uint32_t inverse = *(const uint32_t *)(const void *)(st + 4u);
        tk5_cpx_d64_t *f0 = Fout;
        const tk5_cpx_d64_t *tw1 = twiddles;
        const tk5_cpx_d64_t *tw2 = twiddles;
        const tk5_cpx_d64_t *tw3 = twiddles;
        for (int32_t k = m; k != 0; k--) {
            tk5_cpx_d64_t s0, s1, s2, s3, s4, s5;
            cpx_mul(&f0[2 * m], tw2, &s1);
            cpx_sub(f0, &s1, &s5);
            cpx_add(f0, &s1, f0);

            cpx_mul(&f0[m], tw1, &s0);
            cpx_mul(&f0[3 * m], tw3, &s2);
            cpx_add(&s0, &s2, &s3);
            cpx_sub(&s0, &s2, &s4);

            cpx_sub(f0, &s3, &f0[2 * m]);
            cpx_add(f0, &s3, f0);

            if (inverse != 0u) {
                f0[m].r     = fn_01e2ba9e(s5.r, s4.i);
                f0[m].i     = fn_01e2a9fe(s5.i, s4.r);
                f0[3 * m].r = fn_01e2a9fe(s5.r, s4.i);
                f0[3 * m].i = fn_01e2ba9e(s5.i, s4.r);
            } else {
                f0[m].r     = fn_01e2a9fe(s5.r, s4.i);
                f0[m].i     = fn_01e2ba9e(s5.i, s4.r);
                f0[3 * m].r = fn_01e2ba9e(s5.r, s4.i);
                f0[3 * m].i = fn_01e2a9fe(s5.i, s4.r);
            }

            tw1 += fstride;
            tw2 += 2 * fstride;
            tw3 += 3 * fstride;
            f0++;
        }
        break;
    }

    case 5: {
        tk5_cpx_d64_t ya = twiddles[fstride * m];
        tk5_cpx_d64_t yb = twiddles[2 * fstride * m];
        tk5_cpx_d64_t *f0 = Fout;
        const tk5_cpx_d64_t *tw1 = twiddles;
        const tk5_cpx_d64_t *tw2 = twiddles;
        const tk5_cpx_d64_t *tw3 = twiddles;
        const tk5_cpx_d64_t *tw4 = twiddles;

        for (int32_t u = 0; u < m; u++) {
            tk5_cpx_d64_t s0 = *f0;
            tk5_cpx_d64_t s1, s2, s3, s4, s7, s8, s9, s10;
            cpx_mul(&f0[m], tw1, &s1);
            cpx_mul(&f0[4 * m], tw4, &s4);
            cpx_mul(&f0[2 * m], tw2, &s2);
            cpx_mul(&f0[3 * m], tw3, &s3);

            cpx_add(&s1, &s4, &s7);
            cpx_sub(&s1, &s4, &s10);
            cpx_add(&s2, &s3, &s8);
            cpx_sub(&s2, &s3, &s9);

            f0->r = fn_01e2a9fe(s0.r, fn_01e2a9fe(s8.r, s7.r));
            f0->i = fn_01e2a9fe(s0.i, fn_01e2a9fe(s8.i, s7.i));

            tk5_cpx_d64_t s5, s6;
            s5.r = fn_01e2a9fe(fn_01e2b68a(yb.r, s8.r),
                               fn_01e2a9fe(s0.r, fn_01e2b68a(ya.r, s7.r)));
            s5.i = fn_01e2a9fe(fn_01e2b68a(yb.r, s8.i),
                               fn_01e2a9fe(s0.i, fn_01e2b68a(ya.r, s7.i)));

            s6.r = fn_01e2a9fe(fn_01e2b68a(yb.i, s9.i),
                               fn_01e2b68a(ya.i, s10.i));
            s6.i = fn_01e2ba9e(
                fn_01e2ba9e(0x8000000000000000ULL, fn_01e2b68a(ya.i, s10.r)),
                fn_01e2b68a(yb.i, s9.r));

            cpx_sub(&s5, &s6, &f0[m]);
            cpx_add(&s6, &s5, &f0[4 * m]);

            tk5_cpx_d64_t s11, s12;
            s11.r = fn_01e2a9fe(fn_01e2b68a(ya.r, s8.r),
                                fn_01e2a9fe(s0.r, fn_01e2b68a(yb.r, s7.r)));
            s11.i = fn_01e2a9fe(fn_01e2b68a(ya.r, s8.i),
                                fn_01e2a9fe(s0.i, fn_01e2b68a(yb.r, s7.i)));

            s12.r = fn_01e2ba9e(fn_01e2b68a(ya.i, s9.i),
                                fn_01e2b68a(yb.i, s10.i));
            s12.i = fn_01e2ba9e(fn_01e2b68a(yb.i, s10.r),
                                fn_01e2b68a(ya.i, s9.r));

            cpx_add(&s12, &s11, &f0[2 * m]);
            cpx_sub(&s11, &s12, &f0[3 * m]);

            tw1 += fstride;
            tw2 += 2 * fstride;
            tw3 += 3 * fstride;
            tw4 += 4 * fstride;
            f0++;
        }
        break;
    }

    default: {
        int32_t Norig = *(const int32_t *)(const void *)st;
        tk5_cpx_d64_t *scratch = (tk5_cpx_d64_t *)fn_01e15c04((uint32_t)p << 4);
        if (scratch == NULL) {
            return;
        }
        for (int32_t u = 0; u < m; u++) {
            for (int32_t q1 = 0; q1 < p; q1++) {
                rom_memcpy(&scratch[q1], &Fout[u + q1 * m], 16u);
            }
            int32_t k = u;
            for (int32_t q1 = 0; q1 < p; q1++) {
                rom_memcpy(&Fout[k], &scratch[0], 16u);
                int32_t twidx = 0;
                for (int32_t q = 1; q < p; q++) {
                    twidx += fstride * k;
                    if (twidx >= Norig) {
                        twidx -= Norig;
                    }
                    tk5_cpx_d64_t t;
                    cpx_mul(&scratch[q], &twiddles[twidx], &t);
                    cpx_add(&Fout[k], &t, &Fout[k]);
                }
                k += m;
            }
        }
        fn_01e15bd4(scratch);
        break;
    }
    }
}

#else
typedef int tk5_sensors_hrv_fft_host_stub_t;
#endif /* !TK5_HOST_TEST */
