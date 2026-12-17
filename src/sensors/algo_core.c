/*
 * TK5-CFW Phase 3 — TU00 Slice S14 (0x01e15c08..0x01e181ba, 40 unreplaced gates).
 *
 * Covers:
 *   - PPG wear-detection FFT/Goertzel state machine (fn_01e15c08, fn_01e15e08,
 *     fn_01e15ea4, fn_01e16376)
 *   - Goodix GH30xx/analog front-end I2C driver (fn_01e16384..fn_01e16b88,
 *     including C55 fn_01e164a4/fn_01e164e2 absorbed into fn_01e1645c, and
 *     fake literal 0x84DB in fn_01e167d4)
 *   - Resampler / DSP filter pipeline & teardown (fn_01e16cd8..fn_01e16fce +
 *     C56 fn_01e171a2 absorbed into fn_01e16fce)
 *   - Bandpass biquad & HRM candidate bank pool manager (fn_01e17c1a,
 *     fn_01e17dac, fn_01e17e12, fn_01e17e88, fn_01e17ef0, fn_01e17f10)
 *
 * Already-replaced gates in this address span (living in fuel_lut.c) are
 * intentionally omitted: fn_01e15e8c, fn_01e164e6, fn_01e1663c, fn_01e16690,
 * fn_01e16f24, fn_01e16f9e, fn_01e1753e..fn_01e17c16, fn_01e17ea4.
 */

#include <stddef.h>
#include <stdint.h>

#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

/* --------------------------------------------------------------------------
 * External firmware functions
 * -------------------------------------------------------------------------- */
extern void     fn_01e088ee(void);
extern void     fn_01e08902(void);
extern uint32_t fn_01e08916(void);
extern void     fn_01e0cc0c(void *ctx, uint32_t id, void *out);
extern void     fn_01e105b0(uint32_t a0, uint32_t a1);
extern void     fn_01e15bd4(void *ptr);
extern void     fn_01e15bd8(void);
extern void    *fn_01e15c04(uint32_t size);
extern uint32_t fn_01e15e8c(void);
extern uint32_t fn_01e164e6(uint32_t seed, uint32_t *vals, uint32_t n);
extern uint32_t fn_01e1663c(uint32_t n);
extern uint32_t fn_01e16690(uint32_t a, uint32_t b, uint32_t c);
extern uint32_t fn_01e16f24(void *obj, uint32_t v);
extern uint32_t fn_01e17ea4(void *slot);

/* Soft-float / math helpers (exact stock ABI) */
extern uint64_t fn_01e26f3a(uint64_t a);
extern uint32_t fn_01e26fc8(uint32_t f);
extern uint32_t fn_01e271b6(uint32_t f);
extern uint32_t fn_01e27226(uint32_t f);
extern uint32_t fn_01e27410(uint32_t f);
extern uint64_t fn_01e2a9fe(uint64_t a, uint64_t b);
extern uint32_t fn_01e2ad0c(uint32_t a, uint32_t b);
extern int32_t  fn_01e2afec(uint64_t a, uint64_t b);
extern int32_t  fn_01e2aff0(uint64_t a, uint64_t b);
extern int32_t  fn_01e2b08e(uint32_t a, uint32_t b);
extern int32_t  fn_01e2b090(uint32_t a, uint32_t b);
extern int32_t  fn_01e2b092(uint32_t a, uint32_t b);
extern uint32_t fn_01e2b3c2(uint32_t a, uint32_t b);
extern uint32_t fn_01e2b602(int32_t x);
extern uint64_t fn_01e2b68a(uint64_t a, uint64_t b);
extern uint32_t fn_01e2b95c(uint32_t a, uint32_t b);
extern uint64_t fn_01e2ba9e(uint64_t a, uint64_t b);
extern uint32_t fn_01e2baa6(uint32_t a, uint32_t b);
extern uint64_t fn_01e2bcca(uint32_t f);
extern uint32_t fn_01e2bd22(uint32_t f);
extern uint32_t fn_01e2bd84(uint32_t x);
extern uint32_t fn_01e2bdd8(uint64_t d);

/* --------------------------------------------------------------------------
 * External rodata symbols
 * -------------------------------------------------------------------------- */
extern const uint32_t ro_01e3919c[];
extern const uint32_t ro_01e393c4[];
extern const uint8_t  ro_01e393dc[];
extern const uint16_t ro_01e394dc[];
extern const uint16_t ro_01e39598[];

static inline uint64_t pack_df(uint32_t lo, uint32_t hi)
{
    return ((uint64_t)hi << 32) | (uint64_t)lo;
}

/* --------------------------------------------------------------------------
 * fn_01e15c08 / fn_01e15e08 / fn_01e15ea4 / fn_01e16376:
 * PPG wear-detection Goertzel/SNR analyzer
 * -------------------------------------------------------------------------- */
uint32_t fn_01e15c08(void *ctx_p, uint32_t *out_mask)
{
    uint8_t *ctx = (uint8_t *)ctx_p;
    uint8_t *cfg = *(uint8_t **)(void *)(ctx + 12u);
    if (cfg[28] == 0u || cfg[48] != 0u) {
        *out_mask = 0u;
        return 4u;
    }

    uint32_t fs_f = 0u;
    fn_01e0cc0c(ctx, 2u, &fs_f);
    uint16_t thr_i = 0u;
    fn_01e0cc0c(ctx, 41u, &thr_i);

    cfg = *(uint8_t **)(void *)(ctx + 12u);
    uint16_t cfg_thr = *(uint16_t *)(void *)(cfg + 24u);
    if (cfg_thr != 0u) {
        thr_i = cfg_thr;
    } else if (thr_i == 0u) {
        thr_i = 100u;
    }

    uint32_t thr_f = fn_01e2b3c2(fn_01e2bd84((uint32_t)thr_i), 1120403456u);
    uint32_t *g_thr = (uint32_t *)(void *)g_ram_0a84;
    *g_thr = thr_f;

    if ((cfg[30] & 1u) == 0u) {
        thr_f = fn_01e2b95c(thr_f, 1061997773u);
        *g_thr = thr_f;
    }

    uint8_t *s3a = g_ram_3ab0;
    uint8_t *host = *(uint8_t **)(void *)(s3a + 336u);
    if (host != NULL) {
        uint8_t *hc = *(uint8_t **)(void *)(host + 12u);
        uint32_t mode = *(uint32_t *)(void *)(hc + 16u);
        if ((uint32_t)(mode - 1u) < 2u) {
            thr_f = fn_01e2b95c(thr_f, 1061997773u);
            *g_thr = thr_f;
            uint8_t *h0 = *(uint8_t **)(void *)(ctx + 0u);
            if (*(uint32_t *)(void *)(h0 + 24u) == 2u) {
                *out_mask = 0u;
                return 4u;
            }
        } else if (mode == 3u) {
            uint32_t (*cb)(uint8_t *) =
                *(uint32_t (**)(uint8_t *))(void *)(hc + 12u);
            if (cb != NULL) {
                uint8_t flag = 0u;
                uint32_t r = cb(&flag);
                if (flag != 0u && (r ^ 1u) == 0u) {
                    *g_thr = fn_01e2b95c(*g_thr, 1060320051u);
                }
            }
            cfg = *(uint8_t **)(void *)(ctx + 12u);
        }
    }

    uint8_t *gain_p = *(uint8_t **)(void *)(cfg + 20u);
    if (gain_p != NULL && *(uint16_t *)(void *)(cfg + 24u) == 0u) {
        uint8_t idx = gain_p[0];
        if (idx > 4u) {
            return 4u;
        }
        *g_thr = fn_01e2b95c(ro_01e3919c[idx], *g_thr);
    }

    fn_01e15bd8();
    uint8_t *w = *(uint8_t **)(void *)(s3a + 168u);
    uint32_t ok = 0u;
    if (w == NULL) {
        w = (uint8_t *)fn_01e15c04(56u);
        *(uint8_t **)(void *)(s3a + 168u) = w;
        if (w == NULL) {
            goto done;
        }
        rom_memset(w, 0, 56u);
        w = *(uint8_t **)(void *)(s3a + 168u);
    }

    *(void **)(void *)(w + 0u) = ctx;
    *(uint32_t *)(void *)(w + 4u) = 0u;
    *(uint32_t *)(void *)(w + 8u) = 0u;
    uint16_t win = (uint16_t)fn_01e2bd22(fn_01e2ad0c(fs_f, fs_f));
    *(uint16_t *)(void *)(w + 16u) = win;

    void *ring = *(void **)(void *)(w + 12u);
    if (ring == NULL) {
        ring = fn_01e15c04((uint32_t)win << 2);
        w = *(uint8_t **)(void *)(s3a + 168u);
        *(void **)(void *)(w + 12u) = ring;
        if (ring == NULL) {
            fn_01e15bd4(w);
            *(void **)(void *)(s3a + 168u) = NULL;
            goto done;
        }
        win = *(uint16_t *)(void *)(w + 16u);
    }

    rom_memset(ring, 0, (uint32_t)win << 2);
    w = *(uint8_t **)(void *)(s3a + 168u);
    *(uint16_t *)(void *)(w + 18u) = 0u;
    *(uint16_t *)(void *)(w + 44u) = *(uint16_t *)(void *)(w + 16u);
    *(uint16_t *)(void *)(w + 46u) = 0u;
    *(uint16_t *)(void *)(w + 36u) = 1u;
    *(uint16_t *)(void *)(w + 38u) = 10u;
    uint16_t n_sig = 5u;
    *(uint16_t *)(void *)(w + 40u) = n_sig;
    *(uint16_t *)(void *)(w + 42u) = n_sig;

    uint8_t *b0 = *(uint8_t **)(void *)(w + 20u);
    if (b0 == NULL) {
        b0 = (uint8_t *)fn_01e15c04(80u);
        w = *(uint8_t **)(void *)(s3a + 168u);
        *(uint8_t **)(void *)(w + 20u) = b0;
        if (b0 == NULL) {
            fn_01e15bd4(*(void **)(void *)(w + 12u));
            fn_01e15bd4(*(void **)(void *)(s3a + 168u));
            *(void **)(void *)(s3a + 168u) = NULL;
            goto done;
        }
        n_sig = *(uint16_t *)(void *)(w + 40u);
    }
    *(uint8_t **)(void *)(w + 24u) = b0 + ((uint32_t)n_sig << 3);

    uint8_t *b1 = *(uint8_t **)(void *)(w + 28u);
    if (b1 == NULL) {
        uint16_t n_noi = *(uint16_t *)(void *)(w + 42u);
        b1 = (uint8_t *)fn_01e15c04((uint32_t)n_noi << 4);
        w = *(uint8_t **)(void *)(s3a + 168u);
        *(uint8_t **)(void *)(w + 28u) = b1;
        if (b1 == NULL) {
            fn_01e15bd4(*(void **)(void *)(w + 20u));
            w = *(uint8_t **)(void *)(s3a + 168u);
            fn_01e15bd4(*(void **)(void *)(w + 12u));
            fn_01e15bd4(*(void **)(void *)(s3a + 168u));
            *(void **)(void *)(s3a + 168u) = NULL;
            goto done;
        }
        n_sig = *(uint16_t *)(void *)(w + 40u);
    }
    uint16_t n_noi = *(uint16_t *)(void *)(w + 42u);
    *(uint8_t **)(void *)(w + 32u) = b1 + ((uint32_t)n_noi << 3);

    rom_memset(*(void **)(void *)(w + 20u), 0, (uint32_t)n_sig << 4);
    w = *(uint8_t **)(void *)(s3a + 168u);
    rom_memset(*(void **)(void *)(w + 28u), 0,
               (uint32_t)*(uint16_t *)(void *)(w + 42u) << 4);

    w = *(uint8_t **)(void *)(s3a + 168u);
    *(uint32_t *)(void *)(w + 52u) = 3u;
    w[51] = (*(uint8_t **)(void *)(ctx + 12u))[30];
    ok = 1u;

done:
    *out_mask = (ok != 0u) ? 64u : 0u;
    return (ok != 0u) ? 0u : 7u;
}

void fn_01e15e08(uint32_t kind, uint32_t val)
{
    uint8_t *s3c = g_ram_3cb0;
    if (s3c[380] == 0u) {
        return;
    }
    uint32_t (*get_ts)(void) = *(uint32_t (**)(void))(void *)(s3c + 352u);
    uint32_t ts = get_ts();
    uint32_t *slot;
    if (kind == 3u || kind == 0u) {
        uint32_t prev = *(uint32_t *)(void *)(s3c + 356u);
        uint16_t cnt = 1u;
        if (prev - 1u < ts && (ts - prev) <= 900u &&
            *(uint32_t *)(void *)(s3c + 368u) == val) {
            cnt = (uint16_t)(*(uint16_t *)(void *)(s3c + 364u) + 1u);
        }
        slot = (uint32_t *)(void *)(s3c + 356u);
        *(uint16_t *)(void *)(s3c + 364u) = cnt;
    } else {
        uint32_t prev = *(uint32_t *)(void *)(s3c + 360u);
        uint16_t cnt = 1u;
        if (prev - 1u < ts && (ts - prev) <= 600u &&
            *(uint32_t *)(void *)(s3c + 372u) == val) {
            cnt = (uint16_t)(*(uint16_t *)(void *)(s3c + 366u) + 1u);
        }
        slot = (uint32_t *)(void *)(s3c + 360u);
        *(uint16_t *)(void *)(s3c + 366u) = cnt;
    }
    slot[0] = ts;
    slot[3] = val;
}

static void tk5_wear_emit_evt(uint8_t *w, uint32_t snr_f, uint32_t state)
{
    uint32_t evt_w[11];
    uint8_t *evt = (uint8_t *)(void *)evt_w;
    *(uint32_t *)(void *)(evt + 20u) = state;
    *(uint16_t *)(void *)(evt + 8u) =
        (uint16_t)fn_01e2bd22(fn_01e2b95c(snr_f, 1120403456u));
    *(uint32_t *)(void *)(evt + 0u) = 0u;
    uint8_t *ctx = *(uint8_t **)(void *)(w + 0u);
    void (*cb)(uint32_t, void *) =
        *(void (**)(uint32_t, void *))(void *)(ctx + 16u);
    cb(13u, evt);
}

uint32_t fn_01e15ea4(void *ctx_p, void *pkt_p)
{
    uint8_t *s3a = g_ram_3ab0;
    uint8_t *w   = *(uint8_t **)(void *)(s3a + 168u);
    if (w == NULL) {
        return 6u;
    }

    uint8_t *ctx = (uint8_t *)ctx_p;
    uint8_t *pkt = (uint8_t *)pkt_p;
    uint8_t *samples = *(uint8_t **)(void *)(*(uint8_t **)(void *)(pkt + 4u));
    uint32_t ch_mask = (*(uint8_t **)(void *)(ctx + 12u))[30];

    for (uint32_t si = 0u; si < *(uint32_t *)(void *)(pkt + 0u); si++) {
        int32_t raw = 0;
        if ((ch_mask & 1u) != 0u) {
            raw = *(int32_t *)(void *)(samples + si * 20u);
        } else if ((ch_mask & 4u) != 0u) {
            raw = *(int32_t *)(void *)(samples + si * 20u + 8u);
        } else if ((ch_mask & 2u) != 0u) {
            raw = *(int32_t *)(void *)(samples + si * 20u + 4u);
        }

        uint32_t prev_f = *(uint32_t *)(void *)(w + 4u);
        int32_t  has_prev = fn_01e2b090(prev_f, 0u);
        uint32_t cur_f = fn_01e2b602(raw);
        uint32_t lp_f;
        uint32_t sub_rhs;
        if (has_prev == 0) {
            *(uint32_t *)(void *)(w + 4u) = cur_f;
            *(uint32_t *)(void *)(w + 8u) = cur_f;
            lp_f = cur_f;
            sub_rhs = cur_f;
        } else {
            uint32_t old_lp = *(uint32_t *)(void *)(w + 8u);
            uint32_t d = fn_01e2b95c(fn_01e2baa6(cur_f, old_lp), 1058642330u);
            lp_f = fn_01e2ad0c(old_lp, d);
            *(uint32_t *)(void *)(w + 8u) = lp_f;
            sub_rhs = prev_f;
        }
        *(uint32_t *)(void *)(w + 4u) = lp_f;

        uint32_t diff_f = fn_01e2baa6(lp_f, sub_rhs);
        uint16_t ridx   = *(uint16_t *)(void *)(w + 18u);
        uint32_t *ring  = *(uint32_t **)(void *)(w + 12u);
        uint32_t delta_f = fn_01e2baa6(diff_f, ring[ridx]);

        uint32_t ang_step = fn_01e2b3c2(
            fn_01e2b95c(fn_01e2bd84((uint32_t)ridx), 1086918619u),
            fn_01e2bd84((uint32_t)*(uint16_t *)(void *)(w + 16u)));

        for (int32_t k = 0; k < (int32_t)*(uint16_t *)(void *)(w + 40u); k++) {
            uint32_t ang = fn_01e2b95c(
                ang_step,
                fn_01e2b602((int32_t)*(uint16_t *)(void *)(w + 36u) + k));
            uint32_t c = fn_01e26fc8(ang);
            uint32_t s = fn_01e271b6(ang);
            w = *(uint8_t **)(void *)(s3a + 168u);
            uint32_t *bin = (*(uint32_t **)(void *)(w + 20u)) + (uint32_t)k * 2u;
            bin[0] = fn_01e2ad0c(fn_01e2b95c(delta_f, c), bin[0]);
            bin[1] = fn_01e2ad0c(fn_01e2b95c(delta_f, s), bin[1]);
        }

        for (int32_t k = 0; k < (int32_t)*(uint16_t *)(void *)(w + 42u); k++) {
            uint32_t ang = fn_01e2b95c(
                ang_step,
                fn_01e2b602((int32_t)*(uint16_t *)(void *)(w + 38u) + k));
            uint32_t c = fn_01e26fc8(ang);
            uint32_t s = fn_01e271b6(ang);
            w = *(uint8_t **)(void *)(s3a + 168u);
            uint32_t *bin = (*(uint32_t **)(void *)(w + 28u)) + (uint32_t)k * 2u;
            bin[0] = fn_01e2ad0c(fn_01e2b95c(delta_f, c), bin[0]);
            bin[1] = fn_01e2ad0c(fn_01e2b95c(delta_f, s), bin[1]);
        }

        ridx = *(uint16_t *)(void *)(w + 18u);
        (*(uint32_t **)(void *)(w + 12u))[ridx] = diff_f;
        uint16_t win = *(uint16_t *)(void *)(w + 16u);
        uint16_t nr = (uint16_t)(ridx + 1u);
        *(uint16_t *)(void *)(w + 18u) = (nr == win) ? 0u : nr;

        uint16_t warmup = *(uint16_t *)(void *)(w + 44u);
        if (warmup != 0u) {
            *(uint16_t *)(void *)(w + 44u) = (uint16_t)(warmup - 1u);
            continue;
        }
        uint16_t hop = *(uint16_t *)(void *)(w + 46u);
        if (hop != 0u) {
            *(uint16_t *)(void *)(w + 46u) = (uint16_t)(hop - 1u);
            continue;
        }

        uint32_t sig_sum = 0u;
        for (int32_t k = 0; k < (int32_t)*(uint16_t *)(void *)(w + 40u); k++) {
            uint32_t *bin = (*(uint32_t **)(void *)(w + 20u)) + (uint32_t)k * 2u;
            uint32_t mag = fn_01e27410(fn_01e2ad0c(
                fn_01e2b95c(bin[0], bin[0]), fn_01e2b95c(bin[1], bin[1])));
            sig_sum = fn_01e2ad0c(sig_sum, mag);
            w = *(uint8_t **)(void *)(s3a + 168u);
        }

        uint32_t noi_sum = 0u;
        uint16_t n_noi = *(uint16_t *)(void *)(w + 42u);
        for (int32_t k = 0; k < (int32_t)n_noi; k++) {
            uint32_t *bin = (*(uint32_t **)(void *)(w + 28u)) + (uint32_t)k * 2u;
            uint32_t mag = fn_01e27410(fn_01e2ad0c(
                fn_01e2b95c(bin[0], bin[0]), fn_01e2b95c(bin[1], bin[1])));
            noi_sum = fn_01e2ad0c(noi_sum, mag);
            w = *(uint8_t **)(void *)(s3a + 168u);
            n_noi = *(uint16_t *)(void *)(w + 42u);
        }

        uint32_t sig_avg = fn_01e2b3c2(
            sig_sum, fn_01e2bd84((uint32_t)*(uint16_t *)(void *)(w + 40u)));
        uint32_t noi_avg = fn_01e2ad0c(
            fn_01e2b3c2(noi_sum, fn_01e2bd84((uint32_t)n_noi)), 897988541u);
        uint32_t snr_f = fn_01e2b3c2(sig_avg, noi_avg);

        if (fn_01e2b092(snr_f, *(uint32_t *)(void *)g_ram_0a84) > 0) {
            w[49] = 0u;
            uint8_t c_hi = (uint8_t)(w[48] + 1u);
            w[48] = c_hi;
            if (c_hi >= 4u && *(uint32_t *)(void *)(w + 52u) != 0u) {
                *(uint32_t *)(void *)(w + 52u) = 0u;
                tk5_wear_emit_evt(w, snr_f, 0u);
                fn_01e15e08(0u, 0u);
                s3a[192] = 1u;
            } else {
                tk5_wear_emit_evt(w, snr_f, 4u);
            }
        } else {
            w[48] = 0u;
            uint8_t c_lo = (uint8_t)(w[49] + 1u);
            w[49] = c_lo;
            uint32_t st = *(uint32_t *)(void *)(w + 52u);
            uint32_t need = (st == 0u) ? 6u : 4u;
            if (c_lo < need) {
                tk5_wear_emit_evt(w, snr_f, 4u);
            } else if (st == 1u) {
                w[49] = 0u;
            } else {
                if (fn_01e15e8c() == 0u) {
                    uint32_t qual = fn_01e08916();
                    w = *(uint8_t **)(void *)(s3a + 168u);
                    if (qual > 99u) {
                        w[49] = 0u;
                        goto check_init;
                    }
                }
                *(uint32_t *)(void *)(w + 52u) = 1u;
                tk5_wear_emit_evt(w, snr_f, 1u);
                fn_01e15e08(0u, 1u);
                s3a[192] = 0u;
            }
        }

check_init:
        w = *(uint8_t **)(void *)(s3a + 168u);
        if (*(uint32_t *)(void *)(w + 52u) == 3u) {
            uint8_t ic = (uint8_t)(w[50] + 1u);
            w[50] = ic;
            int32_t use_off = 0;
            if (fn_01e15e8c() != 0u) {
                uint32_t qual = fn_01e08916();
                w = *(uint8_t **)(void *)(s3a + 168u);
                ic = w[50];
                if (qual < 101u) {
                    use_off = 1;
                }
            }
            if (use_off != 0) {
                if (ic >= 10u) {
                    *(uint32_t *)(void *)(w + 52u) = 1u;
                    w[50] = 0u;
                    tk5_wear_emit_evt(w, snr_f, 1u);
                    fn_01e15e08(0u, 1u);
                    s3a[192] = 0u;
                }
            } else if (ic >= 4u) {
                *(uint32_t *)(void *)(w + 52u) = 0u;
                w[50] = 0u;
                tk5_wear_emit_evt(w, snr_f, 0u);
                fn_01e15e08(0u, 0u);
                s3a[192] = 1u;
            }
        }

        w = *(uint8_t **)(void *)(s3a + 168u);
        uint32_t *s_src = *(uint32_t **)(void *)(w + 20u);
        uint32_t *s_dst = *(uint32_t **)(void *)(w + 24u);
        for (int32_t k = 0; k < (int32_t)*(uint16_t *)(void *)(w + 40u); k++) {
            s_dst[k * 2 + 1] = s_src[k * 2 + 1];
            s_dst[k * 2 + 0] = s_src[k * 2 + 0];
        }
        uint32_t *n_src = *(uint32_t **)(void *)(w + 28u);
        uint32_t *n_dst = *(uint32_t **)(void *)(w + 32u);
        for (int32_t k = 0; k < (int32_t)*(uint16_t *)(void *)(w + 42u); k++) {
            n_dst[k * 2 + 1] = n_src[k * 2 + 1];
            n_dst[k * 2 + 0] = n_src[k * 2 + 0];
        }
        *(uint16_t *)(void *)(w + 46u) =
            (uint16_t)(*(uint16_t *)(void *)(w + 16u) >> 1);
    }

    return 0u;
}

uint32_t fn_01e16376(void *a0, uint32_t *out_mask)
{
    (void)a0;
    fn_01e15bd8();
    *out_mask = 64u;
    return 0u;
}

/* --------------------------------------------------------------------------
 * fn_01e16384..fn_01e16b88: Goodix PPG AFE I2C driver
 * -------------------------------------------------------------------------- */
void fn_01e16384(uint32_t us)
{
    uint8_t *ops = *(uint8_t **)(void *)(g_ram_3ea0 + 264u);
    if (ops != NULL) {
        void (*delay_fn)(uint32_t) = *(void (**)(uint32_t))(void *)(ops + 8u);
        delay_fn(us);
    }
}

void fn_01e16398(uint32_t cmd)
{
    uint8_t tx[3];
    tx[0] = 221u;
    tx[1] = 221u;
    tx[2] = (uint8_t)cmd;
    uint8_t *ops = *(uint8_t **)(void *)(g_ram_3ea0 + 264u);
    uint32_t (*xfer)(uint32_t, const void *, uint32_t, void *, uint32_t) =
        *(uint32_t (**)(uint32_t, const void *, uint32_t, void *, uint32_t))(void *)(ops + 0u);
    (void)xfer((uint32_t)g_ram_0ac8[0], tx, 3u, NULL, 0u);
}

void fn_01e163ce(uint32_t do_reset)
{
    if (do_reset != 0u) {
        void (**ops_p)(uint32_t) = (void (**)(uint32_t))(void *)g_ram_3fa8;
        void (*rst)(uint32_t) =
            *(void (**)(uint32_t))(void *)((uint8_t *)(*(void **)(void *)ops_p) + 20u);
        rst(1u);
        fn_01e16384(30000u);
        rst = *(void (**)(uint32_t))(void *)((uint8_t *)(*(void **)(void *)ops_p) + 20u);
        rst(0u);
        fn_01e16384(500u);
        rst = *(void (**)(uint32_t))(void *)((uint8_t *)(*(void **)(void *)ops_p) + 20u);
        rst(1u);
        fn_01e16384(10000u);
    }
    fn_01e16398(192u);
    fn_01e16384(500u);
    fn_01e16398(194u);
    fn_01e16384(500u);
}

uint32_t fn_01e16418(uint32_t reg)
{
    uint8_t tx[2];
    uint8_t rx[2];
    tx[0] = (uint8_t)(reg >> 8);
    tx[1] = (uint8_t)reg;
    uint8_t *ops = *(uint8_t **)(void *)(g_ram_3ea0 + 264u);
    uint32_t (*xfer)(uint32_t, const void *, uint32_t, void *, uint32_t) =
        *(uint32_t (**)(uint32_t, const void *, uint32_t, void *, uint32_t))(void *)(ops + 0u);
    if (xfer((uint32_t)g_ram_0ac8[0], tx, 2u, rx, 2u) != 0u) {
        return 0u;
    }
    return ((uint32_t)rx[0] << 8) | (uint32_t)rx[1];
}

uint32_t tk5_algo_range_get(uint32_t reg)
    __attribute__((alias("fn_01e16418")));

uint32_t fn_01e1645c(void *ctx_p)
{
    uint8_t *ctx = (uint8_t *)ctx_p;
    uint8_t *s3e = g_ram_3ea0;
    *(void **)(void *)(s3e + 260u) = ctx;
    *(void **)(void *)(s3e + 264u) = *(void **)(void *)(ctx + 8u);
    fn_01e16384(30000u);

    uint8_t *addr_p = g_ram_0ac8;
    if ((addr_p[0] & 252u) == 20u) {
        uint8_t *ops = *(uint8_t **)(void *)(ctx + 8u);
        fn_01e163ce(*(uint32_t *)(void *)(ops + 20u));
        fn_01e16398(192u);
        fn_01e16384(500u);
        if (fn_01e16418(40u) == 49u) {
            return 0u;
        }
    }

    /* Absorbed C55 fn_01e164a4 + fn_01e164e2 */
    for (uint32_t attempt = 2u; attempt != 0u; attempt--) {
        uint8_t a = 20u;
        for (;;) {
            addr_p[0] = a;
            if (a > 23u) {
                break;
            }
            uint8_t *ops = *(uint8_t **)(void *)(ctx + 8u);
            fn_01e163ce(*(uint32_t *)(void *)(ops + 20u));
            fn_01e16398(192u);
            fn_01e16384(500u);
            if (fn_01e16418(40u) == 49u) {
                return 0u;
            }
            uint8_t *cur_ops = *(uint8_t **)(void *)(s3e + 264u);
            void (*delay_fn)(uint32_t) =
                *(void (**)(uint32_t))(void *)(cur_ops + 8u);
            delay_fn(10000u);
            a = (uint8_t)(addr_p[0] + 1u);
        }
    }
    return 1u;
}

void fn_01e164a4(void) {}
void fn_01e164e2(void) {}

void fn_01e1651c(uint32_t reg, uint32_t val)
{
    uint8_t tx[4];
    tx[0] = (uint8_t)(reg >> 8);
    tx[1] = (uint8_t)reg;
    tx[2] = (uint8_t)(val >> 8);
    tx[3] = (uint8_t)val;
    uint8_t *ops = *(uint8_t **)(void *)(g_ram_3ea0 + 264u);
    uint32_t (*xfer)(uint32_t, const void *, uint32_t, void *, uint32_t) =
        *(uint32_t (**)(uint32_t, const void *, uint32_t, void *, uint32_t))(void *)(ops + 0u);
    (void)xfer((uint32_t)g_ram_0ac8[0], tx, 4u, NULL, 0u);
}

void tk5_algo_range_put(uint32_t reg, uint32_t val)
    __attribute__((alias("fn_01e1651c")));

void fn_01e16558(uint32_t reg, uint32_t lo, uint32_t hi, uint32_t val)
{
    uint32_t mask = (1u << (1u - lo + hi)) - 1u;
    uint32_t bits = (mask & val) << lo;
    uint32_t sm   = mask << lo;
    uint32_t cur  = fn_01e16418(reg);
    fn_01e1651c(reg, ((cur & ~sm) | bits) & 0xffffu);
}

void tk5_algo_range_triple(uint32_t reg, uint32_t lo, uint32_t hi, uint32_t val)
    __attribute__((alias("fn_01e16558")));

void fn_01e16588(const uint16_t *tbl, int32_t count)
{
    for (int32_t i = 0; i < count; i++) {
        uint16_t r = tbl[i * 2 + 0];
        uint16_t v = tbl[i * 2 + 1];
        fn_01e1651c(r & 0x0fffu, v);
        if ((r & 4096u) == 0u) {
            if (fn_01e16418(r & 0x0fffu) != v) {
                break;
            }
        }
    }
}

void fn_01e165bc(uint32_t fs_f)
{
    uint32_t div = fn_01e2bd22(fn_01e2b3c2(1191182336u, fs_f));
    fn_01e1651c(22u, div);
}

void fn_01e165d4(uint32_t gain)
{
    fn_01e16558(310u, 4u, 6u, gain);
    fn_01e16558(310u, 7u, 9u, gain);
    fn_01e16558(310u, 10u, 12u, gain);
}

void fn_01e165fe(uint32_t ch0, uint32_t ch1, uint32_t ch2)
{
    if ((g_ram_3ea0[292] & 2u) == 0u) {
        fn_01e16558(280u, 0u, 7u, ch2);
        fn_01e16558(280u, 8u, 15u, ch1);
    } else {
        fn_01e16558(280u, 0u, 7u, ch1);
        fn_01e16558(280u, 8u, 15u, ch0);
    }
}

void fn_01e166a0(void *out_p, uint32_t *out_cnt)
{
    uint32_t fifo_n = fn_01e16418(74u) >> 1;
    uint8_t *s3e = g_ram_3ea0;
    uint8_t *buf = *(uint8_t **)(void *)(s3e + 272u);
    uint32_t max_n = *(uint16_t *)(void *)(s3e + 284u);
    if (fifo_n <= max_n) {
        max_n = fifo_n;
    }

    uint8_t cmd[2] = { 170u, 170u };
    uint32_t total_b = (max_n * 6u) & 0xffffu;
    uint32_t chunks  = total_b / 240u;
    uint32_t got_b   = 0u;
    uint8_t *dst     = buf;

    for (int32_t i = 0; i < (int32_t)chunks; i++) {
        uint8_t *ops = *(uint8_t **)(void *)(s3e + 264u);
        uint32_t (*xfer)(uint32_t, const void *, uint32_t, void *, uint32_t) =
            *(uint32_t (**)(uint32_t, const void *, uint32_t, void *, uint32_t))(void *)(ops + 0u);
        if (xfer((uint32_t)g_ram_0ac8[0], cmd, 2u, dst, 240u) == 0u) {
            got_b += 240u;
        }
        dst += 240u;
    }

    uint32_t rem = total_b - chunks * 240u;
    if (rem != 0u) {
        uint8_t *ops = *(uint8_t **)(void *)(s3e + 264u);
        uint32_t (*xfer)(uint32_t, const void *, uint32_t, void *, uint32_t) =
            *(uint32_t (**)(uint32_t, const void *, uint32_t, void *, uint32_t))(void *)(ops + 0u);
        if (xfer((uint32_t)g_ram_0ac8[0], cmd, 2u, buf + chunks * 240u, rem) == 0u) {
            got_b = (got_b & 0xffffu) + rem;
        }
    }

    uint32_t n_out = max_n;
    got_b &= 0xffffu;
    if (got_b >= 6u) {
        n_out = got_b / 6u;
        uint8_t *out = (uint8_t *)out_p;
        for (int32_t i = 0; i < (int32_t)n_out; i++) {
            uint8_t *raw = (*(uint8_t **)(void *)(s3e + 272u)) + (uint32_t)i * 6u;
            uint8_t  chm = s3e[292];
            uint32_t v0  = fn_01e16690(raw[0], raw[1], raw[2]) & 131071u;
            uint32_t *slot = (uint32_t *)(void *)(out + (uint32_t)i * 20u);
            if ((chm & 2u) == 0u) {
                slot[0] = v0;
                slot[2] = ((chm & 4u) != 0u)
                    ? (fn_01e16690(raw[3], raw[4], raw[5]) & 131071u)
                    : 0u;
                slot[3] = 0u;
                slot[1] = 0u;
            } else {
                slot[2] = v0;
                slot[1] = fn_01e16690(raw[3], raw[4], raw[5]) & 131071u;
                slot[0] = 0u;
                slot[3] = 0u;
            }
        }
    }
    *out_cnt = n_out;
}

uint32_t fn_01e167d4(void *ctx_p)
{
    uint8_t *s3a = g_ram_3ab0;
    if (s3a[172] != 0u) {
        return 11u;
    }

    uint8_t *ctx = (uint8_t *)ctx_p;
    uint8_t *s3e = g_ram_3ea0;
    uint8_t *st  = s3e + 260u;
    rom_memset(st, 0, 44u);

    *(void **)(void *)(st + 0u) = ctx;
    *(void **)(void *)(st + 4u) = *(void **)(void *)(ctx + 8u);
    uint8_t *hdr = *(uint8_t **)(void *)(ctx + 0u);
    *(uint32_t *)(void *)(st + 28u) = *(uint32_t *)(void *)(hdr + 24u);
    uint32_t fs_f = 1103626240u; /* 25.0f */
    *(uint32_t *)(void *)(st + 8u)  = fs_f;
    *(uint32_t *)(void *)(st + 24u) = 1638425u; /* h[+24]=25, h[+26]=25 */
    s3e[300] = hdr[33];

    uint32_t cfg_fs = *(uint32_t *)(void *)((*(uint8_t **)(void *)(ctx + 12u)) + 96u);
    if (fn_01e2b092(cfg_fs, 0u) >= 1) {
        *(uint32_t *)(void *)(s3e + 268u) = cfg_fs;
        fs_f = cfg_fs;
    }

    uint16_t fifo_n = 25u;
    uint16_t req_n  = *(uint16_t *)(void *)(hdr + 16u);
    if (req_n >= 26u) {
        if (req_n >= 96u) {
            req_n = 96u;
        }
        *(uint16_t *)(void *)(s3e + 284u) = req_n;
        fifo_n = req_n;
    }
    if (fn_01e2b092(fn_01e2bd84((uint32_t)fifo_n), fs_f) >= 1) {
        fifo_n = (uint16_t)fn_01e2bd22(fs_f);
        *(uint16_t *)(void *)(s3e + 284u) = fifo_n;
    }
    *(uint16_t *)(void *)(s3e + 286u) = fifo_n;

    uint32_t desc_w[11];
    uint8_t *desc = (uint8_t *)(void *)desc_w;
    uint8_t *bus = *(uint8_t **)(void *)(ctx + 4u);
    *(uint32_t *)(void *)(desc + 0u)  = *(uint32_t *)(void *)(bus + 36u);
    *(uint32_t *)(void *)(desc + 4u)  = 400000u;
    *(uint32_t *)(void *)(desc + 12u) = *(uint32_t *)(void *)(bus + 40u);
    *(uint16_t *)(void *)(desc + 20u) = fifo_n;
    *(uint32_t *)(void *)(desc + 24u) = 6u;
    *(uint32_t *)(void *)(desc + 28u) = 1u;
    desc[41] = 0u;
    desc[43] = 0u;
    desc[42] = 1u;
    *(uint32_t *)(void *)(desc + 16u) = 100u;

    uint32_t rates[6];
    rom_memcpy(rates, ro_01e393c4, 24u);
    desc[8] = 1u;

    uint32_t matched = fn_01e164e6(fs_f, rates, 6u);
    *(uint32_t *)(void *)(desc + 32u) =
        (fn_01e2b092(matched, 0u) > 0) ? *(uint32_t *)(void *)(s3e + 268u)
                                      : 1103626240u;
    *(void **)(void *)(desc + 36u) = rates;
    desc[40] = 6u;

    void (*cb)(uint32_t, void *) =
        *(void (**)(uint32_t, void *))(void *)(ctx + 16u);
    cb(30u, desc);

    s3e[292] = (*(uint8_t **)(void *)(ctx + 12u))[30];

    void *samp_buf = fn_01e15c04((uint32_t)*(uint16_t *)(void *)(s3e + 284u) * 20u + 80u);
    *(void **)(void *)(s3a + 176u) = samp_buf;
    *(void **)(void *)(g_ram_3cb0 + 16u) = samp_buf;
    if (samp_buf == NULL) {
        return 7u;
    }

    void *raw_buf = fn_01e15c04((uint32_t)*(uint16_t *)(void *)(s3e + 284u) * 6u + 24u);
    *(void **)(void *)(s3e + 272u) = raw_buf;
    if (raw_buf == NULL) {
        fn_01e15bd4(*(void **)(void *)(s3a + 176u));
        return 7u;
    }

    fn_01e16558(18u, 0u, 0u, 0u);
    fn_01e16558(70u, 15u, 15u, 0u);
    (void)fn_01e16418(8u);
    fn_01e1651c(386u, 0x84dbu);
    fn_01e1651c(384u, 141u);

    uint32_t otp_ver = fn_01e16418(228u);
    if (((otp_ver - 1u) & 0xffffu) <= 1u) {
        fn_01e1651c(100u, 32u);
        fn_01e1651c(106u, 1u);
        fn_01e16384(3u);
        fn_01e1651c(106u, 0u);
        uint32_t w0 = fn_01e16418(108u);

        fn_01e1651c(100u, 34u);
        fn_01e1651c(106u, 1u);
        fn_01e16384(3u);
        fn_01e1651c(106u, 0u);
        uint32_t w1 = fn_01e16418(108u);

        if (otp_ver == 2u) {
            fn_01e1651c(100u, 36u);
            fn_01e1651c(106u, 1u);
            fn_01e16384(3u);
            fn_01e1651c(106u, 0u);
            uint32_t w2 = fn_01e16418(108u);
            uint8_t b[5];
            b[0] = (uint8_t)w0;
            b[1] = (uint8_t)(w0 >> 8);
            b[2] = (uint8_t)w1;
            b[3] = (uint8_t)(w1 >> 8);
            b[4] = (uint8_t)w2;
            uint8_t crc = 0u;
            for (uint32_t i = 0u; i < 4u; i++) {
                crc = ro_01e393dc[(uint8_t)(b[i] ^ crc)];
            }
            if ((uint8_t)w2 != crc) {
                goto skip_otp;
            }
            uint32_t r404 = fn_01e16418(404u);
            fn_01e1651c(404u, (r404 & ~15u) | ((w1 >> 8) & 15u));
        }

        uint32_t r394 = fn_01e16418(394u);
        fn_01e1651c(394u, (r394 & 65024u) | (w0 & 0xffff01ffu));
        fn_01e1651c(396u, w1 & 127u);
    }

skip_otp:
    if ((s3e[292] & 2u) != 0u) {
        fn_01e16588(ro_01e394dc, 47);
    } else {
        fn_01e16588(ro_01e39598, 49);
    }
    fn_01e16398(192u);
    fn_01e16384(500u);
    fn_01e16558(302u, 0u, 2u, 0u);
    fn_01e16558(310u, 0u, 2u, 0u);
    fn_01e165bc(*(uint32_t *)(void *)(s3e + 268u));

    uint32_t g_idx = (*(uint32_t *)(void *)(s3e + 288u) == 2u) ? 0u : 2u;
    s3e[293] = (uint8_t)g_idx;
    fn_01e165d4(g_idx);
    fn_01e165fe(0u, 0u, 0u);
    uint32_t err = fn_01e1663c(1u);
    fn_01e1651c(72u, 1u);
    fn_01e16558(2u, 0u, 15u, 65062u);

    if (err != 0u) {
        fn_01e15bd4(*(void **)(void *)(s3a + 176u));
        fn_01e15bd4(*(void **)(void *)(s3e + 272u));
        return 11u;
    }

    int32_t rem = (int32_t)(fn_01e16418(74u) >> 1);
    uint32_t got = 0u;
    do {
        fn_01e166a0(*(void **)(void *)(s3a + 176u), &got);
        rem -= (int32_t)got;
    } while (rem > 0);

    s3a[172] = 1u;
    return 0u;
}

uint32_t fn_01e16ae8(void *a0, void **out_pkt)
{
    (void)a0;
    uint8_t *s3a = g_ram_3ab0;
    if (s3a[172] == 0u) {
        return 6u;
    }

    uint32_t *pkt = (uint32_t *)(void *)g_ram_0acc;
    *out_pkt = pkt;
    pkt[0] = 0u;

    uint32_t irq = fn_01e16418(8u);
    if ((irq & 4u) != 0u) {
        int32_t rem = (int32_t)(fn_01e16418(74u) >> 1);
        uint32_t got = 0u;
        do {
            fn_01e166a0(*(void **)(void *)(s3a + 176u), &got);
            rem -= (int32_t)got;
        } while (rem > 0);
        return 0u;
    }
    if ((irq & 2u) != 0u) {
        uint32_t got = 0u;
        fn_01e166a0(*(void **)(void *)(s3a + 176u), &got);
        pkt[0] = got;
    }
    return 0u;
}

uint32_t fn_01e16b46(void)
{
    uint8_t *s3a = g_ram_3ab0;
    if (s3a[172] == 0u) {
        return 6u;
    }
    fn_01e16398(192u);
    fn_01e16384(500u);
    fn_01e16398(196u);
    fn_01e16384(500u);
    fn_01e15bd4(*(void **)(void *)(s3a + 176u));
    fn_01e15bd4(*(void **)(void *)(g_ram_3ea0 + 272u));
    s3a[172] = 0u;
    return 0u;
}

uint32_t fn_01e16b88(void *a0, const uint32_t *req)
{
    (void)a0;
    if (g_ram_3ab0[172] == 0u) {
        return 6u;
    }
    uint32_t cmd = req[0];
    if (cmd > 49u) {
        return 1u;
    }
    uint8_t *s3e = g_ram_3ea0;
    uint8_t *arg = (uint8_t *)(uintptr_t)req[1];

    switch (cmd) {
    case 0u:
        arg[0] = 16u;
        return 0u;
    case 1u:
        *(uint16_t *)(void *)arg = 1600u;
        return 0u;
    case 2u:
        *(uint32_t *)(void *)arg = *(uint32_t *)(void *)(s3e + 268u);
        return 0u;
    case 7u:
        *(uint32_t *)(void *)arg = 65535u;
        return 0u;
    case 8u:
        *(uint32_t *)(void *)arg = 0u;
        return 0u;
    case 9u: {
        uint16_t *src = (uint16_t *)(void *)(s3e + 278u);
        uint16_t *dst = (uint16_t *)(void *)arg;
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        return 0u;
    }
    case 10u: {
        uint8_t chm = s3e[292];
        uint16_t *src = (uint16_t *)(void *)arg;
        if ((chm & 2u) != 0u) {
            *(uint16_t *)(void *)(s3e + 278u) = src[0];
        }
        if ((chm & 4u) != 0u) {
            *(uint16_t *)(void *)(s3e + 280u) = src[1];
        }
        uint16_t c2;
        if ((chm & 1u) != 0u) {
            c2 = src[2];
            *(uint16_t *)(void *)(s3e + 282u) = c2;
        } else {
            c2 = *(uint16_t *)(void *)(s3e + 282u);
        }
        fn_01e165fe(*(uint16_t *)(void *)(s3e + 278u),
                    *(uint16_t *)(void *)(s3e + 280u), c2);
        return 0u;
    }
    case 11u:
        *(uint16_t *)(void *)arg = 255u;
        return 0u;
    case 13u:
    case 18u:
        arg[0] = 0u;
        return 0u;
    case 17u: {
        uint32_t *dst = (uint32_t *)(void *)arg;
        dst[0] = 0u;
        dst[1] = 0u;
        dst[2] = 0u;
        return 0u;
    }
    case 19u:
        arg[0] = 7u;
        return 0u;
    case 20u:
        arg[0] = s3e[293];
        return 0u;
    case 21u: {
        uint8_t g = arg[0];
        if (g != s3e[293]) {
            s3e[293] = g;
            fn_01e165d4(g);
        }
        return 0u;
    }
    case 34u:
        *(uint16_t *)(void *)arg = *(uint16_t *)(void *)(s3e + 284u);
        return 0u;
    case 35u:
        (void)fn_01e1663c(*(uint16_t *)(void *)arg);
        return 0u;
    case 37u:
        fn_01e16398((arg[0] != 0u) ? 161u : 162u);
        fn_01e16384(500u);
        return 0u;
    case 40u:
        fn_01e165bc(*(uint32_t *)(void *)arg);
        return 0u;
    case 41u:
        *(uint16_t *)(void *)arg = 100u;
        return 0u;
    case 49u:
        *(uint32_t *)(void *)arg = 1112014848u;
        return 0u;
    default:
        return 1u;
    }
}

/* --------------------------------------------------------------------------
 * fn_01e16cd8..fn_01e16efc: DSP pipeline & HRM context teardown / realloc
 * -------------------------------------------------------------------------- */
void fn_01e16cd8(void)
{
    uint8_t *s0a = g_ram_0a88;
    if (s0a[61] != 0u) {
        fn_01e105b0(s0a[52], s0a[53]);
    }
    s0a[62] = 0u;
}

void fn_01e16cfa(void *obj_p)
{
    if (obj_p == NULL) {
        return;
    }
    void **obj = (void **)obj_p;
    fn_01e15bd4(obj[0]);
    fn_01e15bd4(obj[1]);
    fn_01e15bd4(obj);
}

void fn_01e16d14(void *obj_p)
{
    if (obj_p != NULL) {
        uint8_t *vt = *(uint8_t **)(void *)obj_p;
        void (*dtor)(void *) = *(void (**)(void *))(void *)(vt + 16u);
        dtor(obj_p);
    }
}

void fn_01e16d20(void *rs_p)
{
    if (rs_p == NULL) {
        return;
    }
    uint8_t *rs = (uint8_t *)rs_p;
    if (*(uint32_t *)(void *)(rs + 96u) != 0u &&
        fn_01e2b092(*(uint32_t *)(void *)(rs + 92u), 0u) >= 1) {
        void **flts = (void **)(void *)(rs + 76u);
        for (int32_t i = 0; i < *(int32_t *)(void *)(rs + 56u); i++) {
            uint32_t ft = *(uint32_t *)(void *)(rs + 96u);
            switch (ft) {
            case 1u:
                fn_01e16cfa(flts[i]);
                break;
            case 2u: {
                void **f = (void **)flts[i];
                if (f != NULL) {
                    fn_01e15bd4(f[2]);
                    fn_01e15bd4(f[1]);
                    fn_01e15bd4(f[0]);
                    fn_01e15bd4(f);
                }
                break;
            }
            case 3u:
                if (flts[i] != NULL) {
                    fn_01e15bd4(flts[i]);
                }
                break;
            case 4u: {
                void **f = (void **)flts[i];
                if (f != NULL) {
                    fn_01e15bd4(f[0]);
                    fn_01e15bd4(f);
                }
                break;
            }
            default:
                break;
            }
        }
    }
    fn_01e15bd4(*(void **)(void *)(rs + 72u));
    fn_01e15bd4(*(void **)(void *)(rs + 68u));
    fn_01e16d14(*(void **)(void *)(rs + 4u));
    fn_01e15bd4(rs);
}

void fn_01e16d9c(void *handle)
{
    if (handle == NULL) {
        return;
    }
    uint8_t *target = (uint8_t *)handle - 4u;
    uint8_t *slot   = g_ram_4890;
    for (int32_t i = 0; i < 8; i++) {
        fn_01e088ee();
        if (slot[24] != 0u && target == slot) {
            slot[24] = 0u;
            void *rs = *(void **)(void *)(slot + 20u);
            if (rs != NULL) {
                fn_01e16d20(rs);
                *(void **)(void *)(slot + 20u) = NULL;
            }
            fn_01e15bd4(*(void **)(void *)(slot + 0u));
            *(void **)(void *)(slot + 0u) = NULL;
            fn_01e08902();
            return;
        }
        fn_01e08902();
        slot += 28u;
    }
}

void fn_01e16de0(void)
{
    uint8_t *s3a = g_ram_3ab0;
    void **p = *(void ***)(void *)(s3a + 344u);
    if (p == NULL) {
        return;
    }
    void **inner = (void **)p[0];
    for (uint32_t i = 2u; i <= 11u; i++) {
        fn_01e15bd4(inner[i]);
    }
    fn_01e15bd4(inner);
    p = *(void ***)(void *)(s3a + 344u);
    fn_01e15bd4(p[1]);
    fn_01e15bd4(p);
    *(void **)(void *)(s3a + 344u) = NULL;
}

void fn_01e16e4a(void *obj_p)
{
    if (obj_p == NULL) {
        return;
    }
    void **obj = (void **)obj_p;
    fn_01e16cfa(obj[1]);
    fn_01e16cfa(obj[2]);
    fn_01e16cfa(obj[3]);
    fn_01e15bd4(obj[11]);
    fn_01e15bd4(obj);
}

void fn_01e16e6a(void *obj_p)
{
    if (obj_p == NULL) {
        return;
    }
    void **obj = (void **)obj_p;
    fn_01e15bd4(obj[1]);
    fn_01e15bd4(obj);
}

uint32_t fn_01e16e7e(void *a0, uint32_t *out_mask)
{
    (void)a0;
    uint8_t *s3a = g_ram_3ab0;
    uint8_t *hrm = *(uint8_t **)(void *)(s3a + 184u);
    uint32_t flags = *(uint32_t *)(void *)(hrm + 120u);
    uint32_t cleared = 0u;

    if ((flags & 16u) != 0u) {
        fn_01e16cd8();
        hrm = *(uint8_t **)(void *)(s3a + 184u);
        flags = *(uint32_t *)(void *)(hrm + 120u);
        cleared = 16u;
    }

    if ((flags & 8u) != 0u) {
        if (hrm[249] != 0u) {
            fn_01e16d9c(*(void **)(void *)(hrm + 216u));
            fn_01e16de0();
            hrm = *(uint8_t **)(void *)(s3a + 184u);
            void *f = *(void **)(void *)(hrm + 220u);
            if (f != NULL) {
                fn_01e16cfa(f);
                hrm = *(uint8_t **)(void *)(s3a + 184u);
            }
            if (hrm == NULL) {
                goto free_aux;
            }
        }
        fn_01e16d20(*(void **)(void *)(hrm + 116u));
        hrm = *(uint8_t **)(void *)(s3a + 184u);
        fn_01e16e4a(*(void **)(void *)(hrm + 252u));
        hrm = *(uint8_t **)(void *)(s3a + 184u);
        fn_01e16e6a(*(void **)(void *)(hrm + 256u));
        fn_01e15bd4(*(void **)(void *)(s3a + 184u));
        *(void **)(void *)(s3a + 184u) = NULL;

free_aux:
        cleared |= 8u;
        void *aux = *(void **)(void *)(s3a + 188u);
        if (aux != NULL) {
            fn_01e15bd4(aux);
            *(void **)(void *)(s3a + 188u) = NULL;
        }
    }

    *out_mask = cleared;
    return 0u;
}

void *fn_01e16efc(void *old_ptr, uint32_t new_size)
{
    if (old_ptr == NULL) {
        return NULL;
    }
    void *np = fn_01e15c04(new_size);
    if (np == NULL) {
        return NULL;
    }
    rom_memcpy(np, old_ptr, new_size);
    fn_01e15bd4(old_ptr);
    return np;
}

void *tk5_algo_temp_scoped(void *old_ptr, uint32_t new_size)
    __attribute__((alias("fn_01e16efc")));

/* --------------------------------------------------------------------------
 * fn_01e16fce (+ C56 fn_01e171a2): multi-channel resampler + post-filter
 * -------------------------------------------------------------------------- */
void fn_01e16fce(void *rs_p, uint32_t fmt, const void *src_p,
                 uint32_t n_in, uint32_t *out_n)
{
    if (n_in == 0u || src_p == NULL || rs_p == NULL || out_n == NULL) {
        return;
    }
    uint8_t *rs = (uint8_t *)rs_p;
    uint32_t cur_in = *(uint32_t *)(void *)(rs + 16u);
    uint32_t cap_in = *(uint32_t *)(void *)(rs + 60u);
    uint32_t need   = cur_in + n_in;

    if (need > cap_in) {
        uint32_t nch = *(uint32_t *)(void *)(rs + 56u);
        void *nb = fn_01e16efc(*(void **)(void *)(rs + 68u), (need * nch) << 2);
        if (nb != NULL) {
            uint32_t cap_out = *(uint32_t *)(void *)(rs + 64u);
            *(void **)(void *)(rs + 68u) = nb;
            *(uint32_t *)(void *)(rs + 60u) = need;

            uint32_t cap_out_f = fn_01e2bd84(cap_out);
            uint32_t need_f    = fn_01e2bd84(need);
            uint32_t est_f = fn_01e2b95c(
                fn_01e2b95c(need_f, *(uint32_t *)(void *)(rs + 52u)),
                1066192077u);
            if (fn_01e2b08e(cap_out_f, est_f) < 0) {
                uint32_t ch_f = fn_01e2b602(*(int32_t *)(void *)(rs + 56u));
                uint32_t out_bytes = fn_01e2bd22(
                    fn_01e2b95c(fn_01e2b95c(est_f, ch_f), 1082130432u));
                void *no = fn_01e16efc(*(void **)(void *)(rs + 72u), out_bytes);
                if (no != NULL) {
                    *(void **)(void *)(rs + 72u) = no;
                    uint32_t new_cap_out = fn_01e2bd22(
                        fn_01e2b95c(
                            fn_01e2b95c(need_f, *(uint32_t *)(void *)(rs + 52u)),
                            1066192077u));
                    *(uint32_t *)(void *)(rs + 64u) = new_cap_out;
                    *(uint32_t *)(void *)(rs + 20u) = new_cap_out;
                }
            }
        }
    }

    uint32_t base_i = *(uint32_t *)(void *)(rs + 16u);
    uint32_t end_i  = base_i + n_in;
    if (fmt == 0u) {
        const int16_t *sp = (const int16_t *)src_p;
        for (uint32_t i = base_i; i < end_i; i++) {
            int32_t nch = *(int32_t *)(void *)(rs + 56u);
            uint32_t off = (uint32_t)nch * i;
            for (int32_t c = 0; c < nch; c++) {
                uint32_t fv = fn_01e2b602((int32_t)*sp++);
                (*(uint32_t **)(void *)(rs + 68u))[off + (uint32_t)c] = fv;
            }
        }
    } else if (fmt == 1u) {
        const int32_t *sp = (const int32_t *)src_p;
        for (uint32_t i = base_i; i < end_i; i++) {
            int32_t nch = *(int32_t *)(void *)(rs + 56u);
            uint32_t off = (uint32_t)nch * i;
            for (int32_t c = 0; c < nch; c++) {
                uint32_t fv = fn_01e2b602(*sp++);
                (*(uint32_t **)(void *)(rs + 68u))[off + (uint32_t)c] = fv;
            }
        }
    } else if (fmt == 2u) {
        const uint32_t *sp = (const uint32_t *)src_p;
        for (uint32_t i = base_i; i < end_i; i++) {
            int32_t nch = *(int32_t *)(void *)(rs + 56u);
            uint32_t off = (uint32_t)nch * i;
            for (int32_t c = 0; c < nch; c++) {
                (*(uint32_t **)(void *)(rs + 68u))[off + (uint32_t)c] = *sp++;
            }
        }
    }

    int32_t total_in = (int32_t)(base_i + n_in);
    *(int32_t *)(void *)(rs + 16u) = total_in;

    if (rs[101] != 0u) {
        if (total_in <= 1) {
            *out_n = 0u;
            return;
        }
    } else {
        uint32_t tin_f = fn_01e2b602(total_in);
        uint32_t min_f = fn_01e2ad0c(*(uint32_t *)(void *)(rs + 52u), 1065353216u);
        if (fn_01e2b08e(tin_f, min_f) < 0) {
            *out_n = 0u;
            return;
        }
    }

    uint8_t *eng = *(uint8_t **)(void *)(rs + 4u);
    if (eng == NULL || *(uint32_t *)(void *)(eng + 28u) != 0u) {
        return;
    }

    /* Absorbed C56 fn_01e171a2 */
    uint32_t in_ptr = *(uint32_t *)(void *)(rs + 8u);
    if (in_ptr == 0u && total_in > 0) {
        return;
    }

    uint32_t out_ptr = *(uint32_t *)(void *)(rs + 12u);
    if (out_ptr == 0u && *(int32_t *)(void *)(rs + 20u) > 0) {
        return;
    }

    uint64_t ratio = pack_df(*(uint32_t *)(void *)(rs + 36u),
                             *(uint32_t *)(void *)(rs + 40u));
    if (fn_01e2afec(ratio, pack_df(0u, 1064304640u)) < 0) {
        return;
    }
    if (fn_01e2aff0(ratio, pack_df(0u, 1081081856u)) > 0) {
        return;
    }

    if (total_in < 0) {
        total_in = 0;
        *(int32_t *)(void *)(rs + 16u) = 0;
    }
    int32_t out_cap = *(int32_t *)(void *)(rs + 20u);
    if (out_cap < 0) {
        out_cap = 0;
        *(int32_t *)(void *)(rs + 20u) = 0;
    }

    uint32_t eng_ch = *(uint32_t *)(void *)(eng + 24u);
    if (in_ptr < out_ptr) {
        if (in_ptr + ((eng_ch * (uint32_t)total_in) << 2) > out_ptr) {
            return;
        }
    } else {
        if (out_ptr + ((eng_ch * (uint32_t)out_cap) << 2) > in_ptr) {
            return;
        }
    }

    *(uint32_t *)(void *)(rs + 24u) = 0u;
    *(uint32_t *)(void *)(rs + 28u) = 0u;

    uint64_t last_r = pack_df(*(uint32_t *)(void *)(eng + 4u),
                              *(uint32_t *)(void *)(eng + 8u));
    if (fn_01e2afec(last_r, pack_df(0u, 1064304640u)) < 0) {
        *(uint32_t *)(void *)(eng + 4u) = (uint32_t)ratio;
        *(uint32_t *)(void *)(eng + 8u) = (uint32_t)(ratio >> 32);
        last_r = ratio;
    }

    uint64_t rdiff = fn_01e26f3a(fn_01e2ba9e(last_r, ratio));
    int32_t  diff_ge = fn_01e2afec(rdiff, pack_df(2665960982u, 1020396463u));
    uint8_t *vt = *(uint8_t **)(void *)(eng + 0u);
    uint32_t (*proc)(void *, void *) =
        *(uint32_t (**)(void *, void *))(void *)(vt + ((diff_ge >= 0) ? 0u : 4u));
    if (proc(eng, rs + 8u) != 0u) {
        return;
    }

    int32_t n_out = *(int32_t *)(void *)(rs + 28u);
    if (rs[100] != 0u && n_out >= 1) {
        for (int32_t si = 0; si < n_out; si++) {
            int32_t nch = *(int32_t *)(void *)(rs + 56u);
            for (int32_t c = 0; c < nch; c++) {
                uint32_t ft = *(uint32_t *)(void *)(rs + 96u);
                if (ft - 1u > 3u) {
                    continue;
                }
                uint32_t *obuf = *(uint32_t **)(void *)(rs + 72u);
                uint32_t idx = (uint32_t)(nch * si + c);
                uint32_t val = obuf[idx];
                void *fp = *(void **)(void *)(rs + 76u + ((uint32_t)c << 2));

                switch (ft) {
                case 1u:
                    val = fn_01e16f24(fp, val);
                    obuf = *(uint32_t **)(void *)(rs + 72u);
                    nch  = *(int32_t *)(void *)(rs + 56u);
                    idx  = (uint32_t)(nch * si + c);
                    break;
                case 2u:
                    if (fp != NULL) {
                        uint8_t *iir = (uint8_t *)fp;
                        int32_t ord = *(int32_t *)(void *)(iir + 16u);
                        if (iir[20] != 0u) {
                            uint64_t dv = fn_01e2bcca(val);
                            uint32_t lo = (uint32_t)dv;
                            uint32_t hi = (uint32_t)(dv >> 32);
                            for (int32_t k = 0; k < ord; k++) {
                                uint32_t *st = (*(uint32_t **)(void *)(iir + 8u)) + (uint32_t)k * 2u;
                                st[1] = hi;
                                st[0] = lo;
                            }
                            iir[20] = 0u;
                        }
                        for (int32_t k = ord - 1; k > 0; k--) {
                            uint32_t *st = (*(uint32_t **)(void *)(iir + 8u)) + (uint32_t)k * 2u;
                            st[1] = st[-1];
                            st[0] = st[-2];
                        }
                        uint64_t acc = 0ull;
                        for (int32_t k = ord - 1; k > 0; k--) {
                            uint32_t *st = (*(uint32_t **)(void *)(iir + 8u)) + (uint32_t)k * 2u;
                            uint32_t *a  = (*(uint32_t **)(void *)(iir + 4u)) + (uint32_t)k * 2u;
                            acc = fn_01e2a9fe(acc, fn_01e2b68a(pack_df(st[0], st[1]),
                                                               pack_df(a[0], a[1])));
                        }
                        uint64_t w0 = fn_01e2ba9e(fn_01e2bcca(val), acc);
                        uint32_t *st0 = *(uint32_t **)(void *)(iir + 8u);
                        st0[1] = (uint32_t)(w0 >> 32);
                        st0[0] = (uint32_t)w0;

                        uint64_t y = 0ull;
                        for (int32_t k = 0; k < ord; k++) {
                            uint32_t *st = st0 + (uint32_t)k * 2u;
                            uint32_t *b  = (*(uint32_t **)(void *)(iir + 0u)) + (uint32_t)k * 2u;
                            y = fn_01e2a9fe(y, fn_01e2b68a(pack_df(st[0], st[1]),
                                                           pack_df(b[0], b[1])));
                        }
                        val = fn_01e2bdd8(y);
                    }
                    break;
                case 3u:
                    if (fp != NULL) {
                        uint8_t *med = (uint8_t *)fp;
                        uint32_t *rb = *(uint32_t **)(void *)(med + 0u);
                        int32_t pos = *(int32_t *)(void *)(med + 8u);
                        int32_t len = *(int32_t *)(void *)(med + 12u);
                        rb[pos] = val;
                        *(int32_t *)(void *)(med + 8u) = (pos + 1) % len;
                        uint32_t *sb = *(uint32_t **)(void *)(med + 4u);
                        for (int32_t k = 0; k < len; k++) {
                            sb[k] = rb[k];
                        }
                        for (int32_t i = 0; i < len - 1; i++) {
                            int32_t lim = len - 1 - i;
                            for (int32_t j = 0; j < lim; j++) {
                                sb = *(uint32_t **)(void *)(med + 4u);
                                uint32_t a = sb[j];
                                uint32_t b = sb[j + 1];
                                if (fn_01e2b092(a, b) >= 1) {
                                    sb[j]     = b;
                                    sb[j + 1] = a;
                                }
                            }
                        }
                        sb = *(uint32_t **)(void *)(med + 4u);
                        val = sb[len / 2];
                    }
                    break;
                case 4u:
                    if (fp != NULL) {
                        uint8_t *ma = (uint8_t *)fp;
                        uint32_t sum = fn_01e2ad0c(*(uint32_t *)(void *)(ma + 16u), val);
                        *(uint32_t *)(void *)(ma + 16u) = sum;
                        int32_t cap = *(int32_t *)(void *)(ma + 4u);
                        int32_t cnt = *(int32_t *)(void *)(ma + 12u);
                        uint32_t *rb = *(uint32_t **)(void *)(ma + 0u);
                        int32_t pos = *(int32_t *)(void *)(ma + 8u);
                        if (cnt < cap) {
                            cnt++;
                            *(int32_t *)(void *)(ma + 12u) = cnt;
                        } else {
                            sum = fn_01e2baa6(sum, rb[pos]);
                            *(uint32_t *)(void *)(ma + 16u) = sum;
                        }
                        rb[pos] = val;
                        *(int32_t *)(void *)(ma + 8u) = (pos + 1) % cap;
                        val = fn_01e2b3c2(*(uint32_t *)(void *)(ma + 16u),
                                          fn_01e2b602(cnt));
                    }
                    break;
                default:
                    break;
                }
                obuf[idx] = val;
            }
            n_out = *(int32_t *)(void *)(rs + 28u);
        }
    }

    *out_n = (uint32_t)n_out;
    *(uint32_t *)(void *)(rs + 16u) = 0u;
}

void fn_01e171a2(void) {}

/* --------------------------------------------------------------------------
 * fn_01e17c1a / fn_01e17dac / fn_01e17e12 / fn_01e17e88 / fn_01e17ef0 /
 * fn_01e17f10: Butterworth bandpass biquad & HRM candidate bank list
 * -------------------------------------------------------------------------- */
void fn_01e17c1a(uint32_t *out, uint32_t fs_f, uint32_t f_lo, uint32_t f_hi)
{
    uint32_t pi_over_fs = fn_01e2b3c2(1078530011u, fs_f);
    uint32_t t_hi = fn_01e27226(fn_01e2b95c(pi_over_fs, f_hi));
    uint32_t t_lo = fn_01e27226(fn_01e2b95c(pi_over_fs, f_lo));
    uint32_t t_mid = fn_01e27226(fn_01e2b95c(
        pi_over_fs, fn_01e2b95c(fn_01e2ad0c(f_lo, f_hi), 1056964608u)));

    out[0] = 2u;
    out[1] = 4u;

    uint32_t bw_inv = fn_01e2b3c2(1065353216u, fn_01e2baa6(t_hi, t_lo));
    uint32_t w0_m = fn_01e2b95c(t_mid, bw_inv);
    uint32_t w0_sq = fn_01e2b95c(w0_m, w0_m);
    uint32_t bw2 = fn_01e2b95c(bw_inv, bw_inv);
    uint32_t sum_sq = fn_01e2ad0c(bw2, w0_sq);
    uint32_t q = fn_01e2b3c2(sum_sq, bw_inv);
    uint32_t q2 = fn_01e2b95c(q, q);
    uint32_t q1 = fn_01e2b95c(q, 1066173071u);
    uint32_t denom_inv = fn_01e2b3c2(
        1065353216u, fn_01e2ad0c(fn_01e2ad0c(q2, q1), 1066213135u));

    uint32_t b0 = fn_01e2b95c(denom_inv, 1065061517u);
    out[2] = b0;
    out[3] = fn_01e2b95c(b0, 3221225472u);
    out[4] = b0;

    uint32_t diff_sq = fn_01e2baa6(bw2, w0_sq);
    uint32_t c_val = fn_01e2b3c2(fn_01e2ad0c(diff_sq, diff_sq), sum_sq);
    uint32_t two_q2 = fn_01e2ad0c(q2, q2);

    out[5] = fn_01e2b95c(
        fn_01e2ad0c(fn_01e2b95c(c_val, two_q2), fn_01e2b95c(c_val, q1)),
        denom_inv);
    out[6] = fn_01e2b95c(
        fn_01e2baa6(1074601743u,
                    fn_01e2b95c(q2, fn_01e2ad0c(fn_01e2b95c(c_val, c_val), 1073741824u))),
        denom_inv);
    out[7] = fn_01e2b95c(
        fn_01e2b95c(c_val, fn_01e2baa6(two_q2, q1)),
        denom_inv);
    out[8] = fn_01e2b95c(
        denom_inv, fn_01e2ad0c(fn_01e2baa6(q1, q2), 3213696783u));
}

void fn_01e17dac(void *bank_p, uint32_t lo_bpm, uint32_t span)
{
    uint8_t *bank = (uint8_t *)bank_p;
    rom_memset(bank, 0, 156u);
    bank[150] = 0u;
    *(uint32_t *)(void *)(bank + 8u) = 3212836864u; /* -1.0f */

    uint8_t *hrm = *(uint8_t **)(void *)(g_ram_3ab0 + 184u);
    *(uint32_t *)(void *)(bank + 120u) = *(uint32_t *)(void *)(hrm + 136u);
    *(uint16_t *)(void *)(bank + 88u)  = (uint16_t)lo_bpm;
    uint32_t hi_bpm = lo_bpm + span;
    *(uint16_t *)(void *)(bank + 90u)  = (uint16_t)hi_bpm;

    uint32_t f_lo = fn_01e2b3c2(fn_01e2bd84(lo_bpm), 1114636288u);
    uint32_t f_hi = fn_01e2b3c2(fn_01e2bd84(hi_bpm & 0xffu), 1114636288u);
    fn_01e17c1a((uint32_t *)(void *)(bank + 52u),
                *(uint32_t *)(void *)(hrm + 124u), f_lo, f_hi);
}

void *fn_01e17e12(uint32_t lo_bpm, uint32_t span)
{
    uint8_t *s3a = g_ram_3ab0;
    uint8_t *hrm = *(uint8_t **)(void *)(s3a + 184u);
    uint8_t cap = hrm[188];

    for (int32_t i = 0; i < (int32_t)cap; i++) {
        if (hrm[189] >= cap) {
            return NULL;
        }
        int32_t widx = i / 32;
        uint32_t bit = 1u << (i & 31);
        uint32_t *bm = (uint32_t *)(void *)(hrm + 168u + ((uint32_t)widx << 2));
        if ((*bm & bit) == 0u) {
            uint8_t *slot = (*(uint8_t **)(void *)(hrm + 184u)) + (uint32_t)i * 156u;
            fn_01e17dac(slot, lo_bpm, span);
            hrm = *(uint8_t **)(void *)(s3a + 184u);
            bm  = (uint32_t *)(void *)(hrm + 168u + ((uint32_t)widx << 2));
            *bm |= bit;
            hrm[189] = (uint8_t)(hrm[189] + 1u);
            return slot;
        }
    }
    return NULL;
}

void *fn_01e17e88(uint32_t lo_bpm, uint32_t span)
{
    void *slot = fn_01e17e12(lo_bpm, span);
    if (slot != NULL) {
        uint8_t *hrm = *(uint8_t **)(void *)(g_ram_3ab0 + 184u);
        hrm[190] = (uint8_t)(hrm[190] + 1u);
    }
    return slot;
}

void fn_01e17ef0(void *slot)
{
    uint8_t *hrm = *(uint8_t **)(void *)(g_ram_3ab0 + 184u);
    if (hrm[190] != 0u && fn_01e17ea4(slot) != 0u) {
        hrm[190] = (uint8_t)(hrm[190] - 1u);
    }
}

uint32_t fn_01e17f10(uint32_t op, uint32_t count, uint32_t gap)
{
    if (count == 0u || op > 7u) {
        return 0u;
    }
    uint8_t *s3a = g_ram_3ab0;
    uint32_t step_init = (gap + 1u) & 0xffffu;
    uint32_t done = 0u;

    switch (op) {
    case 0u: {
        uint32_t mult = step_init;
        for (int32_t i = 0; i < (int32_t)count; i++) {
            uint8_t *hrm = *(uint8_t **)(void *)(s3a + 184u);
            if (hrm[189] >= hrm[188]) {
                break;
            }
            uint8_t *head = *(uint8_t **)(void *)(hrm + 4u);
            uint8_t  bw   = hrm[196];
            int32_t  lo   = (int32_t)*(int16_t *)(void *)(head + 88u) -
                            (int32_t)((uint32_t)bw * mult);
            int32_t  lim  = (int32_t)hrm[194] - (int32_t)(bw >> 1);
            if (lo < lim) {
                break;
            }
            uint8_t *nb = (uint8_t *)fn_01e17e88((uint32_t)lo & 0xffu, bw);
            if (nb != NULL) {
                hrm  = *(uint8_t **)(void *)(s3a + 184u);
                head = *(uint8_t **)(void *)(hrm + 4u);
                *(void **)(void *)(nb + 4u)   = head;
                *(void **)(void *)(head + 0u) = nb;
                *(void **)(void *)(hrm + 4u)  = nb;
                done++;
            }
            mult = 1u;
        }
        return done;
    }
    case 1u: {
        uint32_t mult = step_init;
        for (int32_t i = 0; i < (int32_t)count; i++) {
            uint8_t *hrm = *(uint8_t **)(void *)(s3a + 184u);
            if (hrm[189] >= hrm[188]) {
                break;
            }
            uint8_t *tail = *(uint8_t **)(void *)(hrm + 8u);
            uint8_t  bw   = hrm[196];
            int32_t  hi   = (int32_t)*(int16_t *)(void *)(tail + 90u) +
                            (int32_t)((uint32_t)bw * mult);
            int32_t  lim  = (int32_t)hrm[195] + (int32_t)(bw >> 1);
            if (hi > lim) {
                break;
            }
            uint32_t lo = (*(uint16_t *)(void *)(tail + 88u) + (uint32_t)bw * mult) & 0xffu;
            uint8_t *nb = (uint8_t *)fn_01e17e88(lo, bw);
            if (nb != NULL) {
                hrm  = *(uint8_t **)(void *)(s3a + 184u);
                tail = *(uint8_t **)(void *)(hrm + 8u);
                *(void **)(void *)(nb + 0u)   = tail;
                *(void **)(void *)(tail + 4u) = nb;
                *(void **)(void *)(hrm + 8u)  = nb;
                done++;
            }
            mult = 1u;
        }
        return done;
    }
    case 2u: {
        uint32_t mult = step_init;
        for (int32_t i = 0; i < (int32_t)count; i++) {
            uint8_t *hrm = *(uint8_t **)(void *)(s3a + 184u);
            if (hrm[189] >= hrm[188]) {
                break;
            }
            uint8_t *head = *(uint8_t **)(void *)(hrm + 4u);
            uint8_t  bw   = hrm[196];
            int32_t  lo   = (int32_t)*(int16_t *)(void *)(head + 88u) -
                            (int32_t)((uint32_t)bw * mult);
            int32_t  lim  = (int32_t)hrm[194] - (int32_t)(bw >> 1);
            if (lo < lim) {
                break;
            }
            uint8_t *nb = (uint8_t *)fn_01e17e88((uint32_t)lo & 0xffu, bw);
            if (nb != NULL) {
                hrm  = *(uint8_t **)(void *)(s3a + 184u);
                head = *(uint8_t **)(void *)(hrm + 4u);
                *(void **)(void *)(nb + 4u)   = head;
                *(void **)(void *)(head + 0u) = nb;
                *(void **)(void *)(hrm + 4u)  = nb;
                done++;
            }
            mult = 1u;
        }
        mult = step_init;
        for (int32_t i = 0; i < (int32_t)count; i++) {
            uint8_t *hrm = *(uint8_t **)(void *)(s3a + 184u);
            if (hrm[189] >= hrm[188]) {
                break;
            }
            uint8_t *tail = *(uint8_t **)(void *)(hrm + 8u);
            uint8_t  bw   = hrm[196];
            int32_t  hi   = (int32_t)*(int16_t *)(void *)(tail + 90u) +
                            (int32_t)((uint32_t)bw * mult);
            int32_t  lim  = (int32_t)hrm[195] + (int32_t)(bw >> 1);
            if (hi > lim) {
                break;
            }
            uint32_t lo = (*(uint16_t *)(void *)(tail + 88u) + (uint32_t)bw * mult) & 0xffu;
            uint8_t *nb = (uint8_t *)fn_01e17e88(lo, bw);
            if (nb != NULL) {
                hrm  = *(uint8_t **)(void *)(s3a + 184u);
                tail = *(uint8_t **)(void *)(hrm + 8u);
                *(void **)(void *)(nb + 0u)   = tail;
                *(void **)(void *)(tail + 4u) = nb;
                *(void **)(void *)(hrm + 8u)  = nb;
                done++;
            }
            mult = 1u;
        }
        return done;
    }
    case 3u:
        while ((int32_t)done < (int32_t)count) {
            uint8_t *hrm = *(uint8_t **)(void *)(s3a + 184u);
            if (hrm[190] == 0u) {
                break;
            }
            uint8_t *head = *(uint8_t **)(void *)(hrm + 4u);
            uint8_t *next = *(uint8_t **)(void *)(head + 4u);
            if (*(uint8_t **)(void *)(hrm + 0u) == head) {
                *(void **)(void *)(hrm + 0u) = next;
            }
            *(void **)(void *)(hrm + 4u)  = next;
            *(void **)(void *)(next + 0u) = NULL;
            fn_01e17ef0(head);
            done++;
        }
        return done;
    case 4u:
        while ((int32_t)done < (int32_t)count) {
            uint8_t *hrm = *(uint8_t **)(void *)(s3a + 184u);
            if (hrm[190] == 0u) {
                break;
            }
            uint8_t *tail = *(uint8_t **)(void *)(hrm + 8u);
            uint8_t *prev = *(uint8_t **)(void *)(tail + 0u);
            if (*(uint8_t **)(void *)(hrm + 0u) == tail) {
                *(void **)(void *)(hrm + 0u) = prev;
            }
            *(void **)(void *)(hrm + 8u)  = prev;
            *(void **)(void *)(prev + 4u) = NULL;
            fn_01e17ef0(tail);
            done++;
        }
        return done;
    case 5u: {
        while ((int32_t)done < (int32_t)count) {
            uint8_t *hrm = *(uint8_t **)(void *)(s3a + 184u);
            if (hrm[190] == 0u) {
                break;
            }
            uint8_t *head = *(uint8_t **)(void *)(hrm + 4u);
            uint8_t *next = *(uint8_t **)(void *)(head + 4u);
            if (*(uint8_t **)(void *)(hrm + 0u) == head) {
                *(void **)(void *)(hrm + 0u) = next;
            }
            *(void **)(void *)(hrm + 4u)  = next;
            *(void **)(void *)(next + 0u) = NULL;
            fn_01e17ef0(head);
            done++;
        }
        uint32_t d2 = 0u;
        while ((int32_t)d2 < (int32_t)count) {
            uint8_t *hrm = *(uint8_t **)(void *)(s3a + 184u);
            if (hrm[190] == 0u) {
                break;
            }
            uint8_t *tail = *(uint8_t **)(void *)(hrm + 8u);
            uint8_t *prev = *(uint8_t **)(void *)(tail + 0u);
            if (*(uint8_t **)(void *)(hrm + 0u) == tail) {
                *(void **)(void *)(hrm + 0u) = prev;
            }
            *(void **)(void *)(hrm + 8u)  = prev;
            *(void **)(void *)(prev + 4u) = NULL;
            fn_01e17ef0(tail);
            d2++;
        }
        return done + d2;
    }
    case 6u: {
        uint8_t *hrm = *(uint8_t **)(void *)(s3a + 184u);
        if (hrm[190] < 2u) {
            return 0u;
        }
        uint8_t *tail = *(uint8_t **)(void *)(hrm + 8u);
        uint8_t  bw   = hrm[196];
        int32_t  hi   = (int32_t)*(int16_t *)(void *)(tail + 90u) +
                        (int32_t)((uint32_t)bw * step_init);
        int32_t  lim  = (int32_t)hrm[195] + (int32_t)(bw >> 1);
        if (hi > lim) {
            return 0u;
        }
        uint8_t *head = *(uint8_t **)(void *)(hrm + 4u);
        uint8_t *next = *(uint8_t **)(void *)(head + 4u);
        if (*(uint8_t **)(void *)(hrm + 0u) == head) {
            *(void **)(void *)(hrm + 0u) = next;
        }
        *(void **)(void *)(hrm + 4u)  = next;
        *(void **)(void *)(next + 0u) = NULL;

        hrm  = *(uint8_t **)(void *)(s3a + 184u);
        tail = *(uint8_t **)(void *)(hrm + 8u);
        bw   = hrm[196];
        uint32_t lo = (*(uint16_t *)(void *)(tail + 88u) + (uint32_t)bw * step_init) & 0xffu;
        fn_01e17dac(head, lo, bw);

        hrm  = *(uint8_t **)(void *)(s3a + 184u);
        tail = *(uint8_t **)(void *)(hrm + 8u);
        *(void **)(void *)(tail + 4u) = head;
        *(void **)(void *)(head + 0u) = tail;
        *(void **)(void *)(hrm + 8u)  = head;
        return 1u;
    }
    case 7u: {
        uint8_t *hrm = *(uint8_t **)(void *)(s3a + 184u);
        if (hrm[190] < 2u) {
            return 0u;
        }
        uint8_t *head = *(uint8_t **)(void *)(hrm + 4u);
        int32_t  h_lo = (int32_t)*(int16_t *)(void *)(head + 88u);
        uint8_t  bw   = hrm[196];
        int32_t  lo   = h_lo - (int32_t)((uint32_t)bw * step_init);
        int32_t  lim  = (int32_t)hrm[194] - (int32_t)(bw >> 1);
        if (lo < lim) {
            return 0u;
        }
        uint8_t *tail = *(uint8_t **)(void *)(hrm + 8u);
        uint8_t *prev = *(uint8_t **)(void *)(tail + 0u);
        *(void **)(void *)(hrm + 8u)  = prev;
        *(void **)(void *)(prev + 4u) = NULL;

        uint32_t nlo = (((uint32_t)h_lo & 0xffffu) - (uint32_t)bw * step_init) & 0xffu;
        fn_01e17dac(tail, nlo, bw);

        hrm  = *(uint8_t **)(void *)(s3a + 184u);
        head = *(uint8_t **)(void *)(hrm + 4u);
        *(void **)(void *)(head + 0u) = tail;
        *(void **)(void *)(tail + 4u) = head;
        *(void **)(void *)(hrm + 4u)  = tail;
        return 1u;
    }
    default:
        return 0u;
    }
}

#else /* TK5_HOST_TEST */
typedef int tk5_algo_core_host_stub_t;
#endif /* !TK5_HOST_TEST */
