/* TK5 HRM/HRV Signal Filter Constructors & Resampler Bank
 * (Slice S16 of asm/reloc/10_text1_tu00.S, lines 46373..48456).
 *
 * Dissolves all 11 remaining gates in 0x01e19aa8..0x01e1ad62 (1,689 insns):
 *   fn_01e19aa8, fn_01e19ac0, fn_01e19ad8, fn_01e19cd4, fn_01e19e9e,
 *   fn_01e19f56, fn_01e1a18a, fn_01e1aa06,
 *   fn_01e1aaf8 (+ absorbed C58 fn_01e1ad5e),
 *   fn_01e1ad62.
 * (fn_01e19b42, fn_01e19e6c, fn_01e19e96 already live in src/power/fuel_lut.c.)
 */

#include <stddef.h>
#include <stdint.h>

#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

typedef struct tk5_cpx_d64 {
    uint64_t re;
    uint64_t im;
} tk5_cpx_d64_t;

/* Rodata tables (asm/reloc/20_rodata.S) */
extern const uint8_t ro_01e391b4[]; /* biquad Q/gain table (16 B stride) */
extern const uint8_t ro_01e39b28[]; /* LP transform poly [2 x double] */
extern const uint8_t ro_01e39b38[]; /* bilinear num poly [2 x double] */
extern const uint8_t ro_01e39b48[]; /* bilinear den poly [2 x double] */

/* External C / asm callees */
extern void     fn_01e088ee(void);
extern void     fn_01e08902(void);
extern void     fn_01e15bd4(void *ptr);
extern void    *fn_01e15c04(uint32_t size);
extern void     fn_01e16d14(void *obj);
extern void    *fn_01e19a8e(uint32_t count, uint32_t elem_size);
extern void    *fn_01e19b42(uint32_t order, uint32_t cutoff_f, uint32_t fs_f);
extern uint32_t fn_01e19e6c(const void *cpx, int32_t count, void *real_out);

/* Softfloat IEEE-754 float32 (uint32_t) and float64 (uint64_t) helpers */
extern uint64_t fn_01e26eae(uint64_t x);              /* cos(double) */
extern uint32_t fn_01e26f3e(uint32_t x);              /* ceilf / truncf */
extern uint32_t fn_01e26fc8(uint32_t x);              /* cosf */
extern uint32_t fn_01e2703e(uint32_t x);              /* log2f */
extern uint32_t fn_01e271b6(uint32_t x);              /* sinf */
extern uint32_t fn_01e27226(uint32_t x);              /* tanf */
extern uint64_t fn_01e27330(uint64_t x);              /* sin(double) */
extern uint64_t fn_01e273b6(uint64_t x);              /* tan(double) */
extern uint64_t fn_01e27414(uint64_t x, uint64_t y);  /* pow(double, double) */
extern uint64_t fn_01e2a9fe(uint64_t a, uint64_t b);  /* d64 add */
extern uint32_t fn_01e2ad0c(uint32_t a, uint32_t b);  /* f32 add */
extern int32_t  fn_01e2ae9c(uint64_t a, uint64_t b);  /* d64 cmp (>0 if a>b) */
extern int32_t  fn_01e2afee(uint64_t a, uint64_t b);  /* d64 cmp ne */
extern int32_t  fn_01e2aff2(uint32_t a, uint32_t b);  /* f32 cmp */
extern int32_t  fn_01e2b08c(uint32_t a, uint32_t b);  /* f32 cmp ne */
extern int32_t  fn_01e2b08e(uint32_t a, uint32_t b);  /* f32 cmp lt */
extern int32_t  fn_01e2b092(uint32_t a, uint32_t b);  /* f32 cmp gt */
extern uint64_t fn_01e2b094(uint64_t a, uint64_t b);  /* d64 div */
extern uint32_t fn_01e2b3c2(uint32_t a, uint32_t b);  /* f32 div */
extern int32_t  fn_01e2b57c(uint32_t x);              /* f32 -> i32 */
extern uint64_t fn_01e2b5c8(int32_t x);               /* i32 -> d64 */
extern uint32_t fn_01e2b602(int32_t x);               /* i32 -> f32 */
extern uint64_t fn_01e2b68a(uint64_t a, uint64_t b);  /* d64 mul */
extern uint32_t fn_01e2b95c(uint32_t a, uint32_t b);  /* f32 mul */
extern uint64_t fn_01e2ba9e(uint64_t a, uint64_t b);  /* d64 sub */
extern uint32_t fn_01e2baa6(uint32_t a, uint32_t b);  /* f32 sub */
extern uint64_t fn_01e2bcca(uint32_t x);              /* f32 -> d64 */
extern uint32_t fn_01e2bd22(uint32_t x);              /* f32 -> u32 */
extern uint64_t fn_01e2bd58(uint32_t x);              /* u32 -> d64 */
extern uint32_t fn_01e2bd84(uint32_t x);              /* u32 -> f32 */

#define D64_ZERO      0x0000000000000000ULL
#define D64_NEG_ZERO  0x8000000000000000ULL
#define D64_ONE       0x3FF0000000000000ULL
#define D64_NEG_ONE   0xBFF0000000000000ULL
#define D64_HALF      0x3FE0000000000000ULL
#define D64_PI        0x400921FB54442D18ULL
#define D64_BUTTER_C  0x3FE04879CC118BE2ULL /* lo=3423757538, hi=1071663225 */

#define F32_ZERO      0x00000000u
#define F32_NEG_ZERO  0x80000000u
#define F32_HALF      0x3F000000u /* 1056964608 */
#define F32_ONE       0x3F800000u /* 1065353216 */
#define F32_NEG_ONE   0xBF800000u /* 3212836864 */
#define F32_TWO       0x40000000u /* 1073741824 */
#define F32_NEG_TWO   0xC0000000u /* 3221225472 */
#define F32_FOUR      0x40800000u /* 1082130432 */
#define F32_FIVE      0x40A00000u /* 1084227584 */
#define F32_PI        0x40490FDBu /* 1078530011 */
#define F32_256       0x43800000u /* 1132462080 */

/* sub_01e19aa8 (10_text1_tu00.S:46378) — reset interpolator state A */
void fn_01e19aa8(uint8_t *obj)
{
    uint8_t *st = *(uint8_t **)(void *)(obj + 48u);
    if (st != NULL) {
        st[4] = 0u;
        rom_memset(*(void **)(void *)(st + 24u), 0,
                   *(uint32_t *)(void *)(obj + 24u) << 2);
    }
}

/* sub_01e19ac0 (10_text1_tu00.S:46397) — reset interpolator state B */
void fn_01e19ac0(uint8_t *obj)
{
    uint8_t *st = *(uint8_t **)(void *)(obj + 48u);
    if (st != NULL) {
        st[4] = 0u;
        rom_memset(*(void **)(void *)(st + 24u), 0,
                   *(uint32_t *)(void *)(obj + 24u) << 2);
    }
}

/* sub_01e19ad8 (10_text1_tu00.S:46416) — create linear/cubic interpolator A */
void *fn_01e19ad8(uint32_t n_ch, uint32_t *err_out)
{
    uint8_t *obj = (uint8_t *)fn_01e19a8e(1u, 52u);
    if (obj == NULL) {
        *err_out = 1u;
        return NULL;
    }
    *(uint32_t *)(void *)(obj + 24u) = n_ch;
    *(uint32_t *)(void *)(obj + 28u) = 0u;

    uint8_t *st = (uint8_t *)fn_01e19a8e(1u, 28u);
    if (st == NULL) {
        *(void **)(void *)(obj + 48u) = NULL;
        fn_01e15bd4(obj);
        *err_out = 1u;
        return NULL;
    }
    *(uint32_t *)(void *)(st + 0u) = 126338300u;
    void *buf = fn_01e19a8e(n_ch, 4u);
    *(void **)(void *)(st + 24u) = buf;
    if (buf == NULL) {
        fn_01e15bd4(st);
        *(void **)(void *)(obj + 48u) = NULL;
        fn_01e15bd4(obj);
        *err_out = 1u;
        return NULL;
    }

    *(void **)(void *)(obj + 48u) = st;
    *(void **)(void *)(obj + 0u) = g_ram_0ae0;
    fn_01e19ac0(obj);
    *err_out = 0u;
    return obj;
}

/* sub_01e19cd4 (10_text1_tu00.S:46626) — expand complex roots to polynomial */
uint32_t fn_01e19cd4(const tk5_cpx_d64_t *roots, int32_t n_roots,
                     int32_t max_deg, tk5_cpx_d64_t *out)
{
    if (roots == NULL || out == NULL) {
        return 371202048u;
    }
    if (n_roots < 0) {
        return 420029957u;
    }
    if (n_roots > max_deg || max_deg < 1) {
        return 370480408u;
    }

    rom_memset(out, 0, ((uint32_t)max_deg + 1u) * 16u);
    out[0].re = D64_ONE;

    tk5_cpx_d64_t fac[2];
    fac[1].re = D64_ONE;
    fac[1].im = D64_ZERO;

    int32_t cur_len = 1;
    for (int32_t i = 0; i < n_roots; i++) {
        fac[0].re = fn_01e2ba9e(D64_NEG_ZERO, roots[i].re);
        fac[0].im = fn_01e2ba9e(D64_NEG_ZERO, roots[i].im);

        uint32_t bytes = ((uint32_t)cur_len + 1u) * 16u;
        tk5_cpx_d64_t *tmp = (tk5_cpx_d64_t *)fn_01e15c04(bytes);
        rom_memset(tmp, 0, bytes);

        for (int32_t j = 0; j < cur_len; j++) {
            uint64_t are = out[j].re;
            uint64_t aim = out[j].im;
            for (int32_t k = 0; k < 2; k++) {
                uint64_t fre = fac[k].re;
                uint64_t fim = fac[k].im;
                uint64_t rp = fn_01e2ba9e(fn_01e2b68a(are, fre),
                                          fn_01e2b68a(aim, fim));
                tmp[j + k].re = fn_01e2a9fe(tmp[j + k].re, rp);

                uint64_t ip = fn_01e2a9fe(fn_01e2b68a(are, fim),
                                          fn_01e2b68a(aim, fre));
                tmp[j + k].im = fn_01e2a9fe(tmp[j + k].im, ip);
            }
        }

        if (tmp != out) {
            rom_memcpy(out, tmp, bytes);
            fn_01e15bd4(tmp);
        }
        cur_len++;
    }

    return 0u;
}

/* sub_01e19e9e (10_text1_tu00.S:46836) — double real polynomial convolution */
uint32_t fn_01e19e9e(const uint64_t *a, int32_t na, const uint64_t *b,
                     int32_t nb, uint64_t *out)
{
    if (a == NULL || b == NULL || out == NULL) {
        return 371202048u;
    }
    if (na < 1 || nb < 1) {
        return 420029957u;
    }

    uint32_t bytes = (uint32_t)(na + nb - 1) * 8u;
    uint64_t *dst = (a == out || b == out) ? (uint64_t *)fn_01e15c04(bytes) : out;
    rom_memset(dst, 0, bytes);

    for (int32_t i = 0; i < na; i++) {
        for (int32_t j = 0; j < nb; j++) {
            uint64_t p = fn_01e2b68a(a[i], b[j]);
            dst[i + j] = fn_01e2a9fe(dst[i + j], p);
        }
    }

    if (dst != out) {
        rom_memcpy(out, dst, bytes);
        fn_01e15bd4(dst);
    }
    return 0u;
}

/* sub_01e19f56 (10_text1_tu00.S:46916) — rational polynomial substitution */
uint32_t fn_01e19f56(const uint64_t *b_in, const uint64_t *a_in, int32_t order,
                     const uint64_t *p1, const uint64_t *p2,
                     uint64_t *b_out, uint64_t *a_out)
{
    if (b_in == NULL || a_in == NULL || p1 == NULL || p2 == NULL ||
        b_out == NULL || a_out == NULL) {
        return 371202048u;
    }
    if (order < 1) {
        return 420029957u;
    }

    int32_t n = order + 1;
    uint32_t row_bytes = (uint32_t)n * 8u;
    uint32_t mat_bytes = row_bytes * (uint32_t)n;

    uint64_t *m1 = (uint64_t *)fn_01e15c04(mat_bytes);
    uint64_t *m2 = (uint64_t *)fn_01e15c04(mat_bytes);
    uint64_t *m3 = (uint64_t *)fn_01e15c04(mat_bytes);
    uint64_t *m4 = (uint64_t *)fn_01e15c04(mat_bytes);

    rom_memset(m1, 0, mat_bytes);
    rom_memset(m2, 0, mat_bytes);
    rom_memset(m3, 0, mat_bytes);
    rom_memset(m4, 0, mat_bytes);

    m1[0] = D64_ONE;
    m2[0] = D64_ONE;

    uint32_t err = 0u;
    for (int32_t k = 1; k < n; k++) {
        err = fn_01e19e9e(&m1[(k - 1) * n], k, p1, 2, &m1[k * n]);
        if (err != 0u) {
            goto cleanup;
        }
        err = fn_01e19e9e(&m2[(k - 1) * n], k, p2, 2, &m2[k * n]);
        if (err != 0u) {
            goto cleanup;
        }
    }

    for (int32_t k = 0; k < n; k++) {
        err = fn_01e19e9e(&m1[k * n], k + 1, &m2[(order - k) * n], n - k,
                          &m3[k * n]);
        if (err != 0u) {
            goto cleanup;
        }
    }

    for (int32_t k = 0; k < n; k++) {
        uint64_t ak = a_in[k];
        uint64_t bk = b_in[k];
        for (int32_t j = 0; j < n; j++) {
            uint64_t v = m3[k * n + j];
            m4[k * n + j] = fn_01e2b68a(v, ak);
            m3[k * n + j] = fn_01e2b68a(bk, v);
        }
    }

    rom_memset(a_out, 0, row_bytes);
    rom_memset(b_out, 0, row_bytes);

    for (int32_t j = 0; j < n; j++) {
        for (int32_t k = 0; k < n; k++) {
            b_out[j] = fn_01e2a9fe(m3[k * n + j], b_out[j]);
            a_out[j] = fn_01e2a9fe(m4[k * n + j], a_out[j]);
        }
    }

cleanup:
    if (m1 != NULL) {
        fn_01e15bd4(m1);
    }
    if (m2 != NULL) {
        fn_01e15bd4(m2);
    }
    if (m3 != NULL) {
        fn_01e15bd4(m3);
    }
    if (m4 != NULL) {
        fn_01e15bd4(m4);
    }
    return err;
}

/* sub_01e1a18a (10_text1_tu00.S:47162) — construct resampler & filter bank */
uint32_t fn_01e1a18a(void **out_handle, uint32_t mode, uint32_t fs_in,
                     uint32_t fs_out, uint32_t interp_type, int32_t n_ch,
                     uint32_t block_len, uint32_t filter_type,
                     uint32_t filter_order, uint32_t cutoff_f)
{
    if (fn_01e2b08c(fs_in, fs_out) == 0 || out_handle == NULL ||
        fn_01e2aff2(fs_in, F32_ZERO) < 1 ||
        fn_01e2aff2(fs_out, F32_ZERO) < 1) {
        if (out_handle != NULL) {
            *out_handle = NULL;
        }
        return 5u;
    }

    uint32_t ratio = fn_01e2b3c2(fs_out, fs_in);
    if (fn_01e2b092(ratio, F32_256) > 0 ||
        fn_01e2b092(fn_01e2b3c2(fs_in, fs_out), F32_256) > 0 ||
        n_ch < 1 || block_len == 0u) {
        *out_handle = NULL;
        return 5u;
    }

    uint8_t *ctx = (uint8_t *)fn_01e19a8e(1u, 104u);
    if (ctx == NULL) {
        *out_handle = NULL;
        return 7u;
    }

    *(uint32_t *)(void *)(ctx + 0u) = mode;
    *(uint32_t *)(void *)(ctx + 44u) = fs_in;
    *(uint32_t *)(void *)(ctx + 48u) = fs_out;
    *(uint32_t *)(void *)(ctx + 52u) = ratio;
    ctx[101] = (fn_01e2b092(ratio, F32_ONE) > 0) ? 1u : 0u;
    *(int32_t *)(void *)(ctx + 56u) = n_ch;

    uint32_t blk_f;
    if (fn_01e2b092(ratio, F32_ONE) >= 1) {
        uint32_t bl = (block_len > 2u) ? block_len : 2u;
        blk_f = fn_01e2bd84(bl);
    } else {
        uint32_t bl_f = fn_01e2bd84(block_len);
        uint32_t min_f = fn_01e2ad0c(ratio, F32_ONE);
        blk_f = (fn_01e2b08e(bl_f, min_f) < 0) ? min_f : bl_f;
    }

    uint32_t in_blk = fn_01e2bd22(blk_f);
    *(uint32_t *)(void *)(ctx + 60u) = in_blk;
    uint32_t out_blk = fn_01e2bd22(
        fn_01e2b95c(fn_01e2b95c(fn_01e2bd84(in_blk), ratio), 1066192077u));
    *(uint32_t *)(void *)(ctx + 64u) = out_blk;
    *(uint32_t *)(void *)(ctx + 96u) = filter_type;

    uint32_t interp_err = 0u;
    void *interp = NULL;
    if (interp_type == 3u) {
        uint8_t *obj = (uint8_t *)fn_01e19a8e(1u, 52u);
        if (obj != NULL) {
            *(int32_t *)(void *)(obj + 24u) = n_ch;
            *(uint32_t *)(void *)(obj + 28u) = 0u;
            uint8_t *st = (uint8_t *)fn_01e19a8e(1u, 28u);
            if (st != NULL) {
                *(uint32_t *)(void *)(st + 0u) = 116853395u;
                void *buf = fn_01e19a8e((uint32_t)n_ch, 4u);
                *(void **)(void *)(st + 24u) = buf;
                if (buf != NULL) {
                    *(void **)(void *)(obj + 48u) = st;
                    *(void **)(void *)(obj + 0u) = g_ram_0af4;
                    fn_01e19aa8(obj);
                    interp = obj;
                } else {
                    fn_01e15bd4(st);
                    *(void **)(void *)(obj + 48u) = NULL;
                    fn_01e15bd4(obj);
                }
            } else {
                *(void **)(void *)(obj + 48u) = NULL;
                fn_01e15bd4(obj);
            }
        }
    } else {
        interp = fn_01e19ad8((uint32_t)n_ch, &interp_err);
    }

    *(void **)(void *)(ctx + 4u) = interp;
    if (interp == NULL) {
        fn_01e15bd4(ctx);
        *out_handle = NULL;
        return 11u;
    }

    void *in_buf = fn_01e15c04(((uint32_t)n_ch * in_blk) << 2);
    *(void **)(void *)(ctx + 68u) = in_buf;
    if (in_buf == NULL) {
        fn_01e16d14(interp);
        fn_01e15bd4(ctx);
        *out_handle = NULL;
        return 7u;
    }

    void *out_buf = fn_01e15c04(((uint32_t)n_ch * out_blk) << 2);
    *(void **)(void *)(ctx + 72u) = out_buf;
    if (out_buf == NULL) {
        fn_01e15bd4(in_buf);
        fn_01e16d14(interp);
        fn_01e15bd4(ctx);
        *out_handle = NULL;
        return 7u;
    }

    *(uint32_t *)(void *)(ctx + 92u) = cutoff_f;
    if (fn_01e2b092(cutoff_f, F32_ZERO) >= 1 && filter_type != 0u) {
        uint64_t inv_neg_ord = fn_01e2b094(D64_NEG_ONE, fn_01e2bd58(filter_order));
        uint32_t nyq = fn_01e2b95c(fs_out, F32_HALF);
        uint32_t win_f = fn_01e2b3c2(nyq, cutoff_f);
        uint64_t half_pi_fc = fn_01e2b68a(
            fn_01e2b68a(fn_01e2bcca(fn_01e2b3c2(cutoff_f, nyq)), D64_PI),
            D64_HALF);
        uint64_t two_ord_d = fn_01e2b5c8((int32_t)(filter_order << 1));
        uint32_t ord_p1 = filter_order + 1u;
        uint32_t vec_bytes = ord_p1 * 8u;

        void **fslots = (void **)(void *)(ctx + 76u);
        int32_t ok_cnt = 0;

        for (int32_t ch = 0; ch < n_ch; ch++) {
            void *flt = NULL;
            if (filter_type == 1u) {
                flt = fn_01e19b42(filter_order, cutoff_f, fs_out);
                fslots[ch] = flt;
            } else if (filter_type == 2u) {
                uint8_t *iir = (uint8_t *)fn_01e15c04(24u);
                if (filter_order != 0u && fn_01e2aff2(cutoff_f, F32_ZERO) >= 1 &&
                    iir != NULL) {
                    uint64_t *a_z = (uint64_t *)fn_01e15c04(vec_bytes);
                    *(void **)(void *)(iir + 4u) = a_z;
                    if (a_z == NULL) {
                        fn_01e15bd4(iir);
                    } else {
                        uint64_t *b_z = (uint64_t *)fn_01e15c04(vec_bytes);
                        *(void **)(void *)(iir + 0u) = b_z;
                        if (b_z == NULL) {
                            fn_01e15bd4(a_z);
                            fn_01e15bd4(iir);
                        } else {
                            void *hist = fn_01e19a8e(ord_p1, 8u);
                            *(void **)(void *)(iir + 8u) = hist;
                            if (hist == NULL) {
                                fn_01e15bd4(b_z);
                                fn_01e15bd4(a_z);
                                fn_01e15bd4(iir);
                            } else {
                                uint64_t *num_s = (uint64_t *)fn_01e15c04(vec_bytes);
                                uint64_t *den_s = (uint64_t *)fn_01e15c04(vec_bytes);
                                uint64_t *num_lp = (uint64_t *)fn_01e15c04(vec_bytes);
                                uint64_t *den_lp = (uint64_t *)fn_01e15c04(vec_bytes);
                                uint32_t err = 371202048u;

                                if (num_s != NULL && den_s != NULL) {
                                    tk5_cpx_d64_t *zeros = (tk5_cpx_d64_t *)fn_01e15c04(filter_order * 16u);
                                    tk5_cpx_d64_t *poles = (tk5_cpx_d64_t *)fn_01e15c04(filter_order * 16u);
                                    if (zeros != NULL && poles != NULL) {
                                        uint64_t rad = fn_01e27414(D64_BUTTER_C, inv_neg_ord);
                                        uint64_t neg_rad = rad ^ D64_NEG_ZERO;
                                        uint32_t pidx = 0u;
                                        if ((filter_order & 1u) != 0u) {
                                            poles[0].re = neg_rad;
                                            poles[0].im = D64_ZERO;
                                            pidx = 1u;
                                        }
                                        uint32_t pairs = filter_order >> 1;
                                        int32_t m = 1;
                                        for (uint32_t k = 0u; k < pairs; k++, m += 2) {
                                            uint64_t ang = fn_01e2b094(
                                                fn_01e2b68a(fn_01e2b5c8(m), D64_PI),
                                                two_ord_d);
                                            uint64_t re = fn_01e2b68a(fn_01e27330(ang), neg_rad);
                                            uint64_t ip = fn_01e2b68a(rad, fn_01e26eae(ang));
                                            uint64_t in = fn_01e2b68a(fn_01e26eae(ang), neg_rad);
                                            poles[pidx].re = re;
                                            poles[pidx].im = ip;
                                            poles[pidx + 1u].re = re;
                                            poles[pidx + 1u].im = in;
                                            pidx += 2u;
                                        }

                                        tk5_cpx_d64_t *cpx_tmp =
                                            (tk5_cpx_d64_t *)fn_01e15c04(ord_p1 * 16u);
                                        err = fn_01e19cd4(zeros, 0, (int32_t)filter_order, cpx_tmp);
                                        if (err == 0u) {
                                            err = fn_01e19e6c(cpx_tmp, (int32_t)ord_p1, num_s);
                                        }
                                        if (err == 0u) {
                                            err = fn_01e19cd4(poles, (int32_t)filter_order,
                                                              (int32_t)filter_order, cpx_tmp);
                                        }
                                        if (err == 0u) {
                                            err = fn_01e19e6c(cpx_tmp, (int32_t)ord_p1, den_s);
                                        }
                                        if (cpx_tmp != NULL) {
                                            fn_01e15bd4(cpx_tmp);
                                        }
                                        if (err == 0u) {
                                            num_s[0] = den_s[0];
                                        }
                                    }
                                    if (zeros != NULL) {
                                        fn_01e15bd4(zeros);
                                    }
                                    if (poles != NULL) {
                                        fn_01e15bd4(poles);
                                    }

                                    if (err == 0u) {
                                        uint64_t w = fn_01e273b6(half_pi_fc);
                                        (void)fn_01e273b6(half_pi_fc);
                                        uint64_t p1[2];
                                        uint64_t p2[2] = { D64_ZERO, D64_ZERO };
                                        rom_memcpy(p1, ro_01e39b28, 16u);

                                        err = 371202048u;
                                        if (num_lp != NULL && den_lp != NULL) {
                                            if (fn_01e2ae9c(w, D64_ZERO) <= 0) {
                                                err = 101254688u;
                                            } else {
                                                p2[0] = w;
                                                err = fn_01e19f56(num_s, den_s,
                                                                  (int32_t)filter_order,
                                                                  p1, p2, num_lp, den_lp);
                                                if (err == 0u) {
                                                    rom_memcpy(p1, ro_01e39b38, 16u);
                                                    rom_memcpy(p2, ro_01e39b48, 16u);
                                                    err = fn_01e19f56(num_lp, den_lp,
                                                                      (int32_t)filter_order,
                                                                      p1, p2, b_z, a_z);
                                                    for (uint32_t k = 1u; k <= filter_order; k++) {
                                                        a_z[k] = fn_01e2b094(a_z[k], a_z[0]);
                                                        b_z[k] = fn_01e2b094(b_z[k], a_z[0]);
                                                    }
                                                    b_z[0] = fn_01e2b094(b_z[0], a_z[0]);
                                                    a_z[0] = D64_ONE;
                                                }
                                            }
                                        }
                                    }
                                }

                                if (num_s != NULL) {
                                    fn_01e15bd4(num_s);
                                }
                                if (den_s != NULL) {
                                    fn_01e15bd4(den_s);
                                }
                                if (num_lp != NULL) {
                                    fn_01e15bd4(num_lp);
                                }
                                if (den_lp != NULL) {
                                    fn_01e15bd4(den_lp);
                                }

                                if (err != 0u || fn_01e2afee(a_z[0], D64_ZERO) == 0) {
                                    fn_01e15bd4(hist);
                                    fn_01e15bd4(b_z);
                                    fn_01e15bd4(a_z);
                                    fn_01e15bd4(iir);
                                } else {
                                    *(uint32_t *)(void *)(iir + 16u) = ord_p1;
                                    *(uint32_t *)(void *)(iir + 12u) = 257u;
                                    iir[20] = 1u;
                                    for (uint32_t k = 0u; k < ord_p1; k++) {
                                        a_z[k] = fn_01e2b094(a_z[k], a_z[0]);
                                        b_z[k] = fn_01e2b094(b_z[k], a_z[0]);
                                    }
                                    flt = iir;
                                }
                            }
                        }
                    }
                }
                fslots[ch] = flt;
            } else if (filter_type == 3u) {
                int32_t win = fn_01e2b57c(fn_01e26f3e(win_f));
                uint32_t *med = (uint32_t *)fn_01e15c04(16u);
                if (med != NULL) {
                    int32_t odd_w = win + (~win & 1);
                    uint32_t sz = (uint32_t)odd_w << 2;
                    uint32_t *b0 = (uint32_t *)fn_01e15c04(sz);
                    med[0] = (uint32_t)(uintptr_t)b0;
                    if (b0 == NULL) {
                        fn_01e15bd4(med);
                    } else {
                        void *b1 = fn_01e15c04(sz);
                        med[1] = (uint32_t)(uintptr_t)b1;
                        if (b1 == NULL) {
                            fn_01e15bd4(b0);
                            fn_01e15bd4(med);
                        } else {
                            med[2] = 0u;
                            med[3] = (uint32_t)odd_w;
                            for (int32_t k = 0; k < odd_w; k++) {
                                b0[k] = 0u;
                            }
                            flt = med;
                        }
                    }
                }
                fslots[ch] = flt;
            } else if (filter_type == 4u) {
                uint32_t ce = fn_01e26f3e(win_f);
                uint32_t *ma = (uint32_t *)fn_01e19a8e(1u, 20u);
                int32_t win = fn_01e2b57c(ce);
                if (ma != NULL) {
                    ma[1] = (uint32_t)win;
                    void *buf = fn_01e19a8e((uint32_t)win, 4u);
                    ma[0] = (uint32_t)(uintptr_t)buf;
                    if (buf == NULL) {
                        fn_01e15bd4(ma);
                    } else {
                        flt = ma;
                    }
                }
                fslots[ch] = flt;
            } else {
                flt = fslots[ch];
            }

            if (flt != NULL) {
                ok_cnt++;
            }
        }

        if (ok_cnt == n_ch) {
            ctx[100] = 1u;
        }
    }

    *(void **)(void *)(ctx + 8u) = in_buf;
    *(void **)(void *)(ctx + 12u) = out_buf;
    *(uint32_t *)(void *)(ctx + 20u) = out_blk;
    *(uint64_t *)(void *)(ctx + 36u) = fn_01e2bcca(ratio);
    *out_handle = ctx;
    return 0u;
}

/* sub_01e1aa06 (10_text1_tu00.S:48016) — allocate ring slot & optional resampler */
uint32_t fn_01e1aa06(void **out_ring, uint32_t cap, uint8_t *opt_cfg)
{
    if (out_ring == NULL) {
        return 5u;
    }

    uint32_t sz = cap * 3u;
    if (sz == 0u || ((sz - 1u) & sz) != 0u) {
        uint32_t p = fn_01e2bd22(fn_01e26f3e(fn_01e2703e(fn_01e2bd84(sz))));
        sz = 1u << p;
    }

    uint8_t *slot = NULL;
    for (int32_t i = 0; i < 8; i++) {
        fn_01e088ee();
        uint8_t *cand = g_ram_48a8 - 24u + (uint32_t)i * 28u;
        if (cand[24] == 0u) {
            slot = cand;
            break;
        }
        fn_01e08902();
    }

    if (slot == NULL) {
        return 7u;
    }

    slot[24] = 1u;
    void *mem = fn_01e15c04(sz << 1);
    *(void **)(void *)(slot + 0u) = mem;
    if (mem == NULL) {
        slot[24] = 0u;
        fn_01e08902();
        return 7u;
    }

    *out_ring = slot + 4u;
    uint16_t sz16 = (uint16_t)sz;
    if (sz16 != 0u && (((sz16 - 1u) & sz16) == 0u)) {
        *(void **)(void *)(slot + 4u) = mem;
        *(uint16_t *)(void *)(slot + 16u) = (uint16_t)(sz16 - 1u);
        *(uint32_t *)(void *)(slot + 8u) = 0u;
        *(uint32_t *)(void *)(slot + 12u) = 0u;
    }

    if (opt_cfg != NULL) {
        opt_cfg[28] = 0u;
        uint32_t blk = fn_01e2bd22(
            fn_01e2b95c(fn_01e2bd84(sz / 3u), 1067030938u));
        uint32_t rc = fn_01e1a18a(
            (void **)(void *)(slot + 20u),
            *(uint32_t *)(void *)(opt_cfg + 0u),
            *(uint32_t *)(void *)(opt_cfg + 4u),
            *(uint32_t *)(void *)(opt_cfg + 8u),
            *(uint32_t *)(void *)(opt_cfg + 20u),
            3,
            blk,
            *(uint32_t *)(void *)(opt_cfg + 24u),
            *(uint16_t *)(void *)(opt_cfg + 16u),
            *(uint32_t *)(void *)(opt_cfg + 12u));
        if (rc == 0u) {
            opt_cfg[28] = 1u;
        }
    }

    fn_01e08902();
    return 0u;
}

/* sub_01e1aaf8 (10_text1_tu00.S:48117, absorbing C58 fn_01e1ad5e) — 2-stage BPF */
uint32_t fn_01e1aaf8(uint32_t fs_f)
{
    uint8_t *ctx = *(uint8_t **)(void *)(g_ram_3ab0 + 344u);
    if (ctx == NULL) {
        ctx = (uint8_t *)fn_01e19a8e(1u, 172u);
        *(uint8_t **)(void *)(g_ram_3ab0 + 344u) = ctx;
        if (ctx == NULL) {
            /* Absorbed fn_01e1ad5e */
            return 0u;
        }

        uint32_t *f = (uint32_t *)fn_01e15c04(48u);
        f[0] = 2u;
        f[2] = (uint32_t)(uintptr_t)fn_01e15c04(8u);
        f[3] = (uint32_t)(uintptr_t)fn_01e15c04(f[0] << 2);
        f[4] = (uint32_t)(uintptr_t)fn_01e15c04(f[0] << 2);
        f[5] = (uint32_t)(uintptr_t)fn_01e15c04(f[0] << 2);
        f[6] = (uint32_t)(uintptr_t)fn_01e15c04(f[0] << 2);
        f[7] = (uint32_t)(uintptr_t)fn_01e19a8e(f[0], 4u);
        f[8] = (uint32_t)(uintptr_t)fn_01e19a8e(f[0], 4u);
        f[9] = (uint32_t)(uintptr_t)fn_01e19a8e(f[0], 4u);
        f[10] = (uint32_t)(uintptr_t)fn_01e19a8e(f[0], 4u);
        f[11] = (uint32_t)(uintptr_t)fn_01e19a8e(f[0], 4u);

        uint32_t c0 = fn_01e26fc8(fn_01e2b3c2(1100072217u, fs_f));
        uint32_t w1 = fn_01e2b3c2(1095966066u, fs_f);
        uint32_t r = fn_01e2b3c2(c0, fn_01e26fc8(w1));
        uint32_t r4 = fn_01e2b95c(r, F32_FOUR);
        uint32_t r2x2 = fn_01e2ad0c(fn_01e2b95c(r, r), fn_01e2b95c(r, r));
        uint32_t t = fn_01e27226(w1);
        uint32_t t2 = fn_01e2b95c(t, t);
        uint32_t t2_add = fn_01e2ad0c(t, t);

        for (int32_t i = 0; i < (int32_t)f[0]; i++) {
            uint32_t fi = fn_01e2b602(i);
            uint32_t th = fn_01e2b95c(
                fn_01e2b95c(fn_01e2ad0c(fn_01e2ad0c(fi, fi), F32_ONE), F32_PI),
                1040187392u);
            uint32_t sr = fn_01e2b95c(fn_01e271b6(th), 1054399249u);
            uint32_t cr = fn_01e2b95c(fn_01e26fc8(th), 1066074619u);
            uint32_t m2 = fn_01e2b95c(
                t2, fn_01e2ad0c(fn_01e2b95c(sr, sr), fn_01e2b95c(cr, cr)));
            uint32_t t2sr = fn_01e2b95c(t2_add, sr);
            uint32_t den = fn_01e2ad0c(fn_01e2ad0c(t2sr, m2), F32_ONE);

            ((uint32_t *)(uintptr_t)f[2])[i] =
                fn_01e2b3c2(t2, fn_01e2b95c(den, F32_FOUR));
            uint32_t tsr = fn_01e2b95c(t, sr);
            ((uint32_t *)(uintptr_t)f[3])[i] =
                fn_01e2b3c2(fn_01e2b95c(r4, fn_01e2ad0c(tsr, F32_ONE)), den);
            uint32_t d1 = fn_01e2ad0c(fn_01e2baa6(m2, r2x2), F32_NEG_ONE);
            ((uint32_t *)(uintptr_t)f[4])[i] =
                fn_01e2b3c2(fn_01e2ad0c(d1, d1), den);
            ((uint32_t *)(uintptr_t)f[5])[i] =
                fn_01e2b3c2(fn_01e2b95c(r4, fn_01e2baa6(F32_ONE, tsr)), den);
            uint32_t d2 = fn_01e2ad0c(fn_01e2baa6(m2, t2sr), F32_ONE);
            ((uint32_t *)(uintptr_t)f[6])[i] =
                fn_01e2b3c2(fn_01e2baa6(F32_NEG_ZERO, d2), den);
        }

        f[1] = F32_FIVE;
        ctx = *(uint8_t **)(void *)(g_ram_3ab0 + 344u);
        *(void **)(void *)(ctx + 0u) = f;
        void *work = fn_01e15c04(160u);
        ctx = *(uint8_t **)(void *)(g_ram_3ab0 + 344u);
        *(void **)(void *)(ctx + 4u) = work;
    }

    *(uint32_t *)(void *)(ctx + 8u) = 0u;
    rom_memset(ctx + 12u, 0, 160u);
    return 1u;
}

/* Inert mid-entry stub suppressing absorbed C58 fragment fn_01e1ad5e */
void fn_01e1ad5e(void) {}

/* sub_01e1ad62 (10_text1_tu00.S:48347) — 2nd-order LP/HP biquad builder */
void fn_01e1ad62(uint32_t *out, uint32_t kind, uint32_t idx, uint32_t fs_f,
                 uint32_t fc_f)
{
    const uint32_t *tab =
        (const uint32_t *)(const void *)(ro_01e391b4 + (idx << 4) - 8u);
    uint32_t p0 = tab[0];
    uint32_t p1 = tab[1];

    out[0] = 2u;
    out[1] = 2u;
    out[2] = kind;
    if (kind != 0u && kind != 1u) {
        return;
    }

    uint32_t c = fn_01e27226(fn_01e2b95c(fn_01e2b3c2(F32_PI, fs_f), fc_f));
    if (kind == 0u) {
        c = fn_01e2b3c2(F32_ONE, c);
    }

    uint32_t c2 = fn_01e2b95c(c, c);
    uint32_t p1c = fn_01e2b95c(p1, c);
    uint32_t k = fn_01e2b3c2(F32_ONE, fn_01e2ad0c(c2, fn_01e2ad0c(p0, p1c)));

    uint32_t b0 = fn_01e2b95c(p0, k);
    out[3] = b0;
    out[5] = b0;

    uint32_t s2;
    if (kind == 0u) {
        out[4] = fn_01e2ad0c(b0, b0);
        s2 = F32_TWO;
    } else {
        s2 = F32_NEG_TWO;
        out[4] = fn_01e2b95c(b0, s2);
    }

    out[6] = fn_01e2b95c(fn_01e2b95c(fn_01e2baa6(c2, p0), s2), k);
    out[7] = fn_01e2baa6(
        F32_NEG_ZERO,
        fn_01e2b95c(fn_01e2ad0c(c2, fn_01e2baa6(p0, p1c)), k));
}

#else
typedef int tk5_sensors_hrm_filter_host_stub_t;
#endif /* !TK5_HOST_TEST */
