/* TK5 HRM PPG Pre-Filter, Multi-Band Peak Tracker, NLMS Motion Canceller & BP/SpO2 Pump
 * (Slice S15 of asm/reloc/10_text1_tu00.S, lines 43881..46372).
 *
 * Dissolves all 7 remaining gates in 0x01e181be..0x01e19a8e (2,085 insns):
 *   fn_01e181be,
 *   fn_01e18220 (+ absorbed fn_01e1828a, Cluster C57),
 *   fn_01e18332, fn_01e185c4, fn_01e199d8,
 *   fn_01e19a8e (+ alias tk5_algo_call_15c04).
 * (fn_01e1820a, fn_01e1821c, fn_01e182c6, fn_01e182d8, fn_01e182dc,
 *  fn_01e182ec, fn_01e18318, fn_01e185b8 already live in src/power/fuel_lut.c.)
 */

#include <stddef.h>
#include <stdint.h>

#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

/* External C / asm callees */
extern uint32_t fn_01e07650(uint32_t x, uint32_t alpha, uint32_t *state);
extern uint32_t fn_01e08286(uint32_t hr_f32, uint32_t *sbp_out, uint32_t *dbp_out);
extern void     fn_01e105b0(uint32_t sbp, uint32_t dbp);
extern void    *fn_01e15c04(uint32_t nbytes);
extern uint32_t fn_01e16f24(void *obj, uint32_t x);
extern void     fn_01e16fce(void *resamp, uint32_t n_in, const void *in_buf,
                            uint32_t stride, uint32_t *out_cnt);
extern uint32_t fn_01e1753e(void *ring);
extern void     fn_01e17546(void *ring, void *dst);
extern uint32_t fn_01e17566(void *st, const void *b, const void *a, uint32_t x);
extern uint32_t fn_01e1761c(void *obj, int32_t sample, uint32_t *out_f32);
extern void     fn_01e177ea(void *obj, uint32_t val_f32);
extern uint32_t fn_01e17996(void *band, uint32_t x_f32);
extern uint32_t fn_01e17c04(void);
extern void     fn_01e17dac(void *band, uint32_t lo_bpm, uint32_t span);
extern void    *fn_01e17e12(uint32_t lo_bpm, uint32_t span);
extern void    *fn_01e17e88(uint32_t lo_bpm, uint32_t span);
extern void     fn_01e17ea4(void *band);
extern void     fn_01e17ef0(void *band);
extern int32_t  fn_01e17f10(uint32_t op, uint32_t arg1, uint32_t arg2);
extern uint32_t fn_01e1820a(void);
extern uint32_t fn_01e182c6(void);
extern void     fn_01e18318(void);
extern uint32_t fn_01e185b8(void);
extern uint32_t fn_01e2703a(uint32_t f);
extern int32_t  fn_01e27166(uint32_t f);
extern uint32_t fn_01e2740c(uint32_t x, uint32_t y);
extern uint32_t fn_01e27410(uint32_t f);
extern void     fn_01e2a98a(int32_t seed);
extern int32_t  fn_01e2a99e(void);
extern uint32_t fn_01e2ad0c(uint32_t a, uint32_t b);
extern int32_t  fn_01e2b032(uint32_t a, uint32_t b);
extern int32_t  fn_01e2b08e(uint32_t a, uint32_t b);
extern int32_t  fn_01e2b092(uint32_t a, uint32_t b);
extern uint32_t fn_01e2b3c2(uint32_t a, uint32_t b);
extern int32_t  fn_01e2b57c(uint32_t f);
extern uint32_t fn_01e2b602(int32_t x);
extern uint32_t fn_01e2b95c(uint32_t a, uint32_t b);
extern uint32_t fn_01e2baa6(uint32_t a, uint32_t b);
extern uint32_t fn_01e2bd22(uint32_t f);

static inline uint8_t *hrm_ctx(void)
{
    return *(uint8_t **)(void *)(g_ram_3ab0 + 184u);
}

/* sub_01e181be (10_text1_tu00.S:43886) — trim band chain & optionally re-init head */
void fn_01e181be(uint32_t lo_bpm, uint32_t span)
{
    uint8_t *cur = *(uint8_t **)(void *)hrm_ctx();
    uint32_t left = 0u;
    for (uint8_t *p = *(uint8_t **)(void *)cur; p != NULL; p = *(uint8_t **)(void *)p) {
        left++;
    }
    uint32_t right = 0u;
    for (uint8_t *p = *(uint8_t **)(void *)(cur + 4u); p != NULL; p = *(uint8_t **)(void *)(p + 4u)) {
        right++;
    }
    (void)fn_01e17f10(3u, left & 0xFFFFu, 0u);
    (void)fn_01e17f10(4u, right & 0xFFFFu, 0u);
    if (lo_bpm != 0u) {
        fn_01e17dac(*(void **)(void *)hrm_ctx(), lo_bpm, span);
    }
}

/* sub_01e18220 (10_text1_tu00.S:43947, absorbing fn_01e1828a) — slide band window */
void fn_01e18220(uint8_t *target)
{
    if (target == NULL) {
        return;
    }
    uint8_t *ctx = hrm_ctx();
    uint8_t *cur = *(uint8_t **)(void *)ctx;
    int32_t diff = (int32_t)*(int16_t *)(void *)(target + 88u) -
                   (int32_t)*(int16_t *)(void *)(cur + 88u);
    int32_t steps = diff / (int32_t)ctx[196];
    uint8_t n_bands = ctx[190];

    if (steps >= 1) {
        if (n_bands >= 3u) {
            while (steps != 0) {
                if (fn_01e17f10(6u, 1u, 0u) < 1) {
                    return;
                }
                ctx = hrm_ctx();
                uint8_t *c = *(uint8_t **)(void *)ctx;
                *(void **)(void *)ctx = *(void **)(void *)(c + 4u);
                steps--;
            }
        } else if (n_bands == 2u) {
            if (fn_01e17f10(1u, 1u, 0u) >= 1) {
                ctx = hrm_ctx();
                uint8_t *c = *(uint8_t **)(void *)ctx;
                *(void **)(void *)ctx = *(void **)(void *)(c + 4u);
            }
        }
    } else if (steps <= -1) {
        /* Absorbed fn_01e1828a */
        if (n_bands >= 3u) {
            while (steps != 0) {
                if (fn_01e17f10(7u, 1u, 0u) < 1) {
                    return;
                }
                ctx = hrm_ctx();
                uint8_t *c = *(uint8_t **)(void *)ctx;
                *(void **)(void *)ctx = *(void **)(void *)c;
                steps++;
            }
        } else if (n_bands == 2u) {
            if (fn_01e17f10(0u, 1u, 0u) >= 1) {
                ctx = hrm_ctx();
                uint8_t *c = *(uint8_t **)(void *)ctx;
                *(void **)(void *)ctx = *(void **)(void *)c;
            }
        }
    }
}

/* sub_01e18332 (10_text1_tu00.S:44118) — cadence/motion-driven band mode switcher */
void fn_01e18332(uint8_t *obj, uint32_t cadence)
{
    uint8_t mode = obj[197];
    if (mode > 4u) {
        return;
    }

    int reinit_main = 0;
    int reinit_band12 = 0;
    uint32_t new_lo = 0u;
    uint32_t new_span = 0u;

    switch (mode) {
    case 0u:
        if (cadence > 60u) {
            obj[197] = 4u;
            obj[198] = 7u;
            reinit_main = 1;
        } else if (cadence > 40u) {
            obj[197] = 3u;
            obj[198] = 6u;
            reinit_main = 1;
        } else if (cadence != 0u) {
            obj[197] = 1u;
            obj[198] = 5u;
            uint8_t *ctx = hrm_ctx();
            ctx[246] = 0u;
            ctx[248] = 0u;
            fn_01e17ea4(*(void **)(void *)(ctx + 12u));
            *(void **)(void *)(ctx + 12u) = NULL;
            *(uint32_t *)(void *)(ctx + 136u) = 1073741824u;
            ctx[234] = 40u;
            ctx[196] = 6u;
            int32_t hr = *(int16_t *)(void *)(ctx + 232u);
            if (hr >= 121) {
                if (ctx[241] != 1u) {
                    ctx[234] = 5u;
                    *(uint32_t *)(void *)(obj + 136u) = 1073741824u;
                    obj[248] = 1u;
                    hr -= 3;
                }
            } else if (hr <= 69) {
                hr = (hr * 125) / 100;
            } else if (hr <= 89) {
                hr = (hr * 110) / 100;
            }
            new_lo = (uint32_t)hr & 0xFFu;
            new_span = 6u;
            goto finish_reband;
        } else {
            return;
        }
        break;

    case 1u:
        if (cadence > 60u) {
            obj[197] = 4u;
            obj[198] = 10u;
            reinit_main = 2;
        } else if (cadence > 40u) {
            obj[197] = 3u;
            obj[198] = 9u;
            reinit_main = 2;
        } else if (cadence == 0u) {
            obj[198] = 8u;
            obj[197] = 0u;
            uint8_t *ctx = hrm_ctx();
            ctx[246] = 0u;
            if (*(void **)(void *)(ctx + 16u) != NULL) {
                fn_01e17ea4(*(void **)(void *)(ctx + 16u));
                *(void **)(void *)(ctx + 16u) = NULL;
                ctx[247] = 0u;
            }
            ctx[248] = 0u;
            ctx[241] = 0u;
            ctx[196] = 20u;
            *(uint32_t *)(void *)(ctx + 136u) = 1073741824u;
            ctx[234] = 10u;
            reinit_band12 = 1;
        } else {
            return;
        }
        break;

    case 3u:
        if (cadence == 0u) {
            obj[198] = 11u;
            reinit_band12 = 2;
        } else if (cadence > 60u) {
            obj[197] = 4u;
            obj[198] = 13u;
            hrm_ctx()[246] = 0u;
            return;
        } else if (cadence < 28u) {
            obj[197] = 1u;
            obj[198] = 12u;
            goto drop_to_mode1;
        } else {
            return;
        }
        break;

    case 4u:
        if (cadence == 0u) {
            obj[198] = 14u;
            reinit_band12 = 2;
        } else if (cadence < 28u) {
            obj[197] = 1u;
            obj[198] = 16u;
            goto drop_to_mode1;
        } else if (cadence <= 49u) {
            obj[197] = 3u;
            obj[198] = 15u;
            hrm_ctx()[246] = 0u;
            return;
        } else {
            return;
        }
        break;

    default:
        return;
    }

    if (reinit_main == 1) {
        uint8_t *ctx = hrm_ctx();
        ctx[246] = 0u;
        ctx[247] = 1u;
        fn_01e17ea4(*(void **)(void *)(ctx + 12u));
        *(void **)(void *)(ctx + 12u) = NULL;
        obj[196] = 6u;
        *(uint32_t *)(void *)(obj + 136u) = 1073741824u;
        obj[234] = 3u;
        int32_t hr = *(int16_t *)(void *)(ctx + 232u);
        uint32_t span = ctx[196];
        new_lo = (uint32_t)(hr + (int32_t)(span << (hr < 100 ? 1u : 0u))) & 0xFFu;
        new_span = span;
        goto finish_reband;
    }

    if (reinit_main == 2) {
        uint8_t *ctx = hrm_ctx();
        ctx[246] = 0u;
        ctx[248] = 0u;
        if (*(void **)(void *)(ctx + 16u) != NULL) {
            fn_01e17ea4(*(void **)(void *)(ctx + 16u));
            *(void **)(void *)(ctx + 16u) = NULL;
        }
        ctx[247] = 1u;
        obj[196] = 6u;
        obj[234] = 3u;
        *(uint32_t *)(void *)(obj + 136u) = 1073741824u;
        int32_t hr = *(int16_t *)(void *)(ctx + 232u);
        uint32_t span = ctx[196];
        new_lo = (uint32_t)(hr + (int32_t)(span << (hr < 100 ? 1u : 0u))) & 0xFFu;
        new_span = span;
        goto finish_reband;
    }

    if (reinit_band12 != 0) {
        if (reinit_band12 == 2) {
            obj[197] = 0u;
            uint8_t *ctx = hrm_ctx();
            ctx[246] = 0u;
            if (*(void **)(void *)(ctx + 16u) != NULL) {
                fn_01e17ea4(*(void **)(void *)(ctx + 16u));
                *(void **)(void *)(ctx + 16u) = NULL;
                ctx[247] = 0u;
            }
            ctx[241] = 0u;
            obj[196] = 20u;
            obj[234] = 10u;
            *(uint32_t *)(void *)(ctx + 136u) = 1073741824u;
            ctx[243] = 0u;
            ctx[245] = 0u;
            ctx[199] = 0u;
        }
        uint32_t lo = (g_ram_3ab0[248] != 0u) ? 40u : 50u;
        uint32_t sp = (g_ram_3ab0[248] != 0u) ? 80u : 110u;
        uint8_t *b12 = (uint8_t *)fn_01e17e12(lo, sp);
        uint8_t *ctx = hrm_ctx();
        *(void **)(void *)(ctx + 12u) = b12;
        fn_01e18318();
        *(uint32_t *)(void *)(b12 + 120u) = 1087722837u;
        new_span = ctx[196];
        new_lo = ((uint32_t)ctx[232] - 10u) & 0xFFu;
        goto finish_reband;
    }

drop_to_mode1:
    {
        uint8_t *ctx = hrm_ctx();
        ctx[246] = 0u;
        if (ctx[241] == 1u) {
            return;
        }
        if (*(void **)(void *)(ctx + 16u) != NULL) {
            fn_01e17ea4(*(void **)(void *)(ctx + 16u));
            *(void **)(void *)(ctx + 16u) = NULL;
            ctx[247] = 0u;
        }
        obj[196] = 6u;
        obj[234] = 40u;
        *(uint32_t *)(void *)(obj + 136u) = 1073741824u;
        int32_t hr = *(int16_t *)(void *)(ctx + 232u);
        if (hr >= 121) {
            obj[234] = 5u;
            *(uint32_t *)(void *)(obj + 136u) = 1073741824u;
            obj[248] = 1u;
            hr -= 3;
        } else if (hr <= 69) {
            hr = (hr * 125) / 100;
        } else if (hr <= 89) {
            hr = (hr * 110) / 100;
        }
        ctx[243] = 0u;
        ctx[245] = 0u;
        ctx[199] = 0u;
        new_lo = (uint32_t)hr & 0xFFu;
        new_span = ctx[196];
    }

finish_reband:
    fn_01e181be(new_lo, new_span);
    (void)fn_01e17f10(2u, 1u, 0u);
}

/* Shared helper for Kalman / band seed reset in fn_01e185c4 */
static void hrm_init_kalman(uint8_t *ctx, uint32_t hr_f32)
{
    uint32_t *k = (uint32_t *)(void *)(ctx + 140u);
    k[0] = hr_f32;
    k[4] = hr_f32;
    k[5] = hr_f32;
    k[1] = 1092616192u; /* 10.0f */
    uint32_t q = 1020054733u; /* 0.025f */
    k[6] = q;
    uint32_t rq = fn_01e2b95c(hr_f32, q);
    rq = fn_01e2b95c(hr_f32, rq);
    k[2] = fn_01e2b95c(rq, q);
    k[3] = 1092616192u;
}

/* sub_01e185c4 (10_text1_tu00.S:44414) — main HRM PPG per-sample pipeline */
void fn_01e185c4(uint8_t *cb_obj, int32_t raw_sample)
{
    uint8_t *ctx = hrm_ctx();
    uint32_t filt_in;

    if (ctx[249] != 0u) {
        void *acc_ring = *(void **)(void *)(ctx + 216u);
        if (acc_ring != NULL && fn_01e1753e(acc_ring) >= 3u) {
            fn_01e17546(acc_ring, g_ram_3ab0 + 448u);
            fn_01e17546(acc_ring, g_ram_3ab0 + 450u);
            fn_01e17546(acc_ring, g_ram_3ab0 + 452u);
        }
        int32_t ax = *(int16_t *)(void *)(g_ram_3ab0 + 448u);
        int32_t ay = *(int16_t *)(void *)(g_ram_3ab0 + 450u);
        int32_t az = *(int16_t *)(void *)(g_ram_3ab0 + 452u);
        uint32_t mag = fn_01e27410(fn_01e2b602(ax * ax + ay * ay + az * az));

        ctx = hrm_ctx();
        if (ctx[250] == 0u && *(void **)(void *)(ctx + 220u) != NULL) {
            mag = fn_01e16f24(*(void **)(void *)(ctx + 220u), mag);
        }

        uint8_t *nlms = *(uint8_t **)(void *)(g_ram_3ab0 + 344u);
        uint32_t err_f = 0u;
        if (nlms != NULL) {
            uint8_t *sos = *(uint8_t **)(void *)nlms;
            uint32_t x = fn_01e2b602(raw_sample);
            int32_t n_sec = *(int32_t *)(void *)sos;
            for (int32_t i = 0; i < n_sec; i++) {
                uint32_t *b0 = *(uint32_t **)(void *)(sos + 8u);
                uint32_t *a1 = *(uint32_t **)(void *)(sos + 12u);
                uint32_t *a2 = *(uint32_t **)(void *)(sos + 16u);
                uint32_t *a3 = *(uint32_t **)(void *)(sos + 20u);
                uint32_t *a4 = *(uint32_t **)(void *)(sos + 24u);
                uint32_t *w0 = *(uint32_t **)(void *)(sos + 28u);
                uint32_t *w1 = *(uint32_t **)(void *)(sos + 32u);
                uint32_t *w2 = *(uint32_t **)(void *)(sos + 36u);
                uint32_t *w3 = *(uint32_t **)(void *)(sos + 40u);
                uint32_t *w4 = *(uint32_t **)(void *)(sos + 44u);

                uint32_t s = fn_01e2b95c(a1[i], w1[i]);
                s = fn_01e2ad0c(s, fn_01e2b95c(a2[i], w2[i]));
                s = fn_01e2ad0c(s, fn_01e2b95c(a3[i], w3[i]));
                s = fn_01e2ad0c(s, fn_01e2b95c(a4[i], w4[i]));
                uint32_t cur_w = fn_01e2ad0c(x, s);
                w0[i] = cur_w;

                uint32_t old_w4 = w4[i];
                uint32_t old_w2 = w2[i];
                w4[i] = w3[i];
                w3[i] = old_w2;
                w2[i] = w1[i];
                w1[i] = w0[i];

                uint32_t y = fn_01e2ad0c(cur_w, fn_01e2b95c(old_w2, 3221225472u /* -2.0f */));
                y = fn_01e2ad0c(y, old_w4);
                x = fn_01e2b95c(b0[i], y);
            }

            int32_t idx_cnt = *(int32_t *)(void *)(nlms + 8u);
            uint32_t *ring = *(uint32_t **)(void *)(nlms + 4u);
            int32_t pos = idx_cnt % 40;
            ring[pos] = mag;
            uint32_t target_d = fn_01e2b95c(x, *(uint32_t *)(void *)(sos + 4u));
            if (idx_cnt >= 39) {
                uint32_t *w = (uint32_t *)(void *)(nlms + 12u);
                uint32_t power = 0u;
                uint32_t pred = 0u;
                for (int32_t k = 0; k < 40; k++) {
                    uint32_t rv = ring[(pos + k) >= 40 ? (pos + k - 40) : (pos + k)];
                    power = fn_01e2ad0c(power, fn_01e2b95c(rv, rv));
                    pred = fn_01e2ad0c(pred, fn_01e2b95c(rv, w[k]));
                }
                err_f = fn_01e2baa6(target_d, pred);
                uint32_t step = fn_01e2b95c(err_f, 1058642330u /* 0.6f */);
                uint32_t denom = fn_01e2ad0c(power, 1056964608u /* 0.5f */);
                for (int32_t k = 0; k < 40; k++) {
                    ring = *(uint32_t **)(void *)(nlms + 4u);
                    uint32_t rv = ring[(pos + k) >= 40 ? (pos + k - 40) : (pos + k)];
                    uint32_t delta = fn_01e2b3c2(fn_01e2b95c(step, rv), denom);
                    w[k] = fn_01e2ad0c(w[k], delta);
                }
                idx_cnt = *(int32_t *)(void *)(nlms + 8u);
            }
            *(int32_t *)(void *)(nlms + 8u) = idx_cnt + 1;
        }
        filt_in = fn_01e2b602(fn_01e2b57c(err_f));
    } else {
        filt_in = fn_01e2b602(raw_sample);
    }

    if (ctx[251] == 0u) {
        filt_in = fn_01e17566(ctx + 84u, ctx + 68u, ctx + 76u, filt_in);
        ctx = hrm_ctx();
        filt_in = fn_01e17566(ctx + 36u, ctx + 20u, ctx + 28u, filt_in);
    }

    *(uint32_t *)(void *)(ctx + 128u) += 1u;

    /* Wideband initial/recovery detector (ctx+12) */
    if (*(void **)(void *)(ctx + 12u) != NULL) {
        uint32_t peak_val = 0u;
        int32_t peak_hr = 0;
        uint32_t peak_std = 1325400064u; /* 1e9f */
        uint32_t det_ok = fn_01e1761c(*(void **)(void *)(ctx + 252u), raw_sample, &peak_val);
        ctx = hrm_ctx();
        if (det_ok != 0u) {
            fn_01e177ea(*(void **)(void *)(ctx + 256u), peak_val);
            ctx = hrm_ctx();
            uint8_t *stats = *(uint8_t **)(void *)(ctx + 256u);
            if (*(uint32_t *)(void *)(stats + 32u) >= (*(uint32_t *)(void *)(stats + 36u) >> 1)) {
                uint32_t bpm_f = fn_01e2b3c2(1198153728u /* 60000.0f */,
                                             *(uint32_t *)(void *)(stats + 16u));
                peak_std = *(uint32_t *)(void *)(stats + 8u);
                int accept = 0;
                if (g_ram_3ab0[248] != 0u) {
                    uint32_t thresh = (fn_01e2b092(bpm_f, 1120403456u /* 100.0f */) > 0)
                                          ? 1099257173u
                                          : 1107645781u;
                    if (fn_01e2b08e(peak_std, thresh) < 0) {
                        accept = 1;
                    }
                } else if (fn_01e2b08e(peak_std, 1109830314u) < 0) {
                    accept = 1;
                }
                if (accept) {
                    peak_hr = fn_01e2b57c(bpm_f);
                    if (peak_hr >= 1) {
                        if (peak_hr < 30) {
                            peak_hr = 30;
                        } else if (peak_hr >= 250) {
                            peak_hr = 250;
                        }
                    }
                }
            }
        }

        int32_t wb_hr = 0;
        if (ctx[251] == 0u) {
            wb_hr = fn_01e2b57c(fn_01e17996(*(void **)(void *)(ctx + 12u), filt_in));
        }

        if (peak_hr > 0 || wb_hr >= 1) {
            ctx = hrm_ctx();
            if (ctx[240] != 0u) {
                uint32_t peak_conf = ((peak_hr > 0) &&
                                      (fn_01e2b08e(peak_std, 1106247679u) < 0))
                                         ? 1u
                                         : 0u;
                int trigger_reset = 0;
                int check_fast = 0;
                if (peak_conf == 1u) {
                    uint32_t cur_hr_f = *(uint32_t *)(void *)(*(uint8_t **)(void *)ctx + 112u);
                    if (fn_01e2b092(cur_hr_f, 0u) > 0) {
                        check_fast = 1;
                    }
                }
                if (!check_fast) {
                    uint8_t *b12 = *(uint8_t **)(void *)(ctx + 12u);
                    uint32_t b12_hr = *(uint32_t *)(void *)(b12 + 112u);
                    uint32_t need = 7u;
                    if (fn_01e2b08e(b12_hr, 1114636288u /* 60.0f */) >= 0) {
                        need = (fn_01e2b092(b12_hr, 1125515264u /* 150.0f */) > 0) ? 7u : 3u;
                    }
                    uint32_t c138 = *(uint16_t *)(void *)(b12 + 138u);
                    int ok_jump = (c138 >= need);
                    if (!ok_jump) {
                        uint32_t thr = (fn_01e2b08e(b12_hr, 1114636288u) < 0) ? 6u : 0u;
                        uint32_t cur_c136 = *(uint16_t *)(void *)(*(uint8_t **)(void *)ctx + 136u);
                        if (c138 > thr && cur_c136 >= 11u) {
                            ok_jump = 1;
                        } else if (cur_c136 >= 21u) {
                            ctx[240] = 0u;
                            ctx[246] = 0u;
                            fn_01e181be(0u, 0u);
                            ctx = hrm_ctx();
                            fn_01e17ea4(*(void **)(void *)ctx);
                            *(void **)(void *)(ctx + 4u) = NULL;
                            *(void **)(void *)(ctx + 8u) = NULL;
                            *(void **)(void *)ctx = NULL;
                            goto emit_output;
                        }
                    }
                    if (ok_jump && peak_conf != 0u) {
                        uint32_t cur_hr_f = *(uint32_t *)(void *)(*(uint8_t **)(void *)ctx + 112u);
                        if (fn_01e2b092(cur_hr_f, 0u) >= 1) {
                            check_fast = 1;
                        }
                    }
                }

                if (check_fast) {
                    uint32_t cur_hr_f = *(uint32_t *)(void *)(*(uint8_t **)(void *)ctx + 112u);
                    uint32_t diff = fn_01e2703a(fn_01e2baa6(fn_01e2b602(peak_hr), cur_hr_f));
                    if (fn_01e2b092(diff, 1084227584u /* 5.0f */) > 0) {
                        trigger_reset = 1;
                    }
                }

                if (!trigger_reset) {
                    ctx = hrm_ctx();
                    if (ctx[246] == 0u) {
                        uint32_t b12_hr = *(uint32_t *)(void *)(*(uint8_t **)(void *)(ctx + 12u) + 112u);
                        uint32_t cur_hr = *(uint32_t *)(void *)(*(uint8_t **)(void *)ctx + 112u);
                        if (fn_01e2b092(b12_hr, 0u) >= 1 && fn_01e2b092(cur_hr, 0u) >= 1) {
                            uint32_t diff = fn_01e2703a(fn_01e2baa6(b12_hr, cur_hr));
                            if (fn_01e2b092(diff, 1084227584u) >= 1 &&
                                *(uint16_t *)(void *)(*(uint8_t **)(void *)hrm_ctx() + 136u) >= 2u) {
                                trigger_reset = 1;
                            }
                        }
                    }
                }

                if (trigger_reset) {
                    uint32_t c17 = fn_01e17c04();
                    ctx = hrm_ctx();
                    uint8_t *b12 = *(uint8_t **)(void *)(ctx + 12u);
                    *(uint16_t *)(void *)(b12 + 138u) = 0u;
                    if ((peak_conf | (c17 < 100u ? 1u : 0u)) == 1u) {
                        *(uint32_t *)(void *)(b12 + 120u) = 1087722837u;
                        uint32_t seed_f = (peak_hr != 0)
                                              ? fn_01e2b602(peak_hr)
                                              : *(uint32_t *)(void *)(b12 + 112u);
                        uint32_t *k = (uint32_t *)(void *)(ctx + 140u);
                        k[0] = seed_f;
                        k[5] = seed_f;
                        k[4] = seed_f;
                        uint32_t q = k[6];
                        uint32_t rq = fn_01e2b95c(seed_f, q);
                        rq = fn_01e2b95c(seed_f, rq);
                        k[2] = fn_01e2b95c(rq, q);

                        int32_t tgt;
                        if (peak_hr != 0) {
                            tgt = peak_hr;
                        } else {
                            int32_t r = fn_01e27166(seed_f);
                            if (r <= 49) {
                                tgt = r + 15;
                            } else if (r > 150) {
                                tgt = r - 10;
                            } else {
                                tgt = r;
                            }
                        }
                        ctx = hrm_ctx();
                        int32_t half = (int32_t)(ctx[196] >> 1);
                        int32_t lo_c = (int32_t)ctx[194] + half;
                        int32_t hi_c = (int32_t)ctx[195] + half;
                        if (tgt < lo_c) {
                            tgt = lo_c;
                        } else if (tgt > hi_c) {
                            tgt = hi_c;
                        }
                        uint32_t out_f = (peak_hr != 0)
                                             ? fn_01e2b602(peak_hr)
                                             : *(uint32_t *)(void *)(*(uint8_t **)(void *)(ctx + 12u) + 112u);
                        *(int16_t *)(void *)(ctx + 232u) = (int16_t)fn_01e2b57c(out_f);
                        fn_01e181be((uint32_t)(tgt - 10) & 0xFFu, 20u);
                        (void)fn_01e17f10(2u, 1u, 0u);
                        ctx = hrm_ctx();
                        goto emit_output;
                    }
                }
            } else {
                /* Cold lock acquisition (ctx[240] == 0) */
                int lock_now = (peak_hr > 0);
                if (!lock_now) {
                    uint32_t secs = *(uint32_t *)(void *)(ctx + 128u) /
                                    *(uint16_t *)(void *)(ctx + 192u);
                    uint8_t *b12 = *(uint8_t **)(void *)(ctx + 12u);
                    uint32_t b12_hr = *(uint32_t *)(void *)(b12 + 112u);
                    uint32_t need = 6u;
                    if (fn_01e2b08e(b12_hr, 1114636288u) >= 0) {
                        need = (fn_01e2b092(b12_hr, 1123024896u /* 120.0f */) > 0) ? 6u : 2u;
                    }
                    uint32_t c138 = *(uint16_t *)(void *)(b12 + 138u);
                    if (c138 >= need &&
                        fn_01e2b092(*(uint32_t *)(void *)(b12 + 132u), 1120403456u) > 0) {
                        lock_now = 1;
                    } else {
                        uint32_t s_need = (fn_01e2b08e(b12_hr, 1114636288u) < 0) ? 4u : 1u;
                        if ((int32_t)secs >= 10 && c138 > s_need) {
                            lock_now = 1;
                        } else {
                            uint32_t cad = fn_01e1820a();
                            if (cad != 0u) {
                                ctx = hrm_ctx();
                                if (cad >= 61u) {
                                    ctx[197] = 4u;
                                    ctx[198] = 7u;
                                    *(uint16_t *)(void *)(ctx + 232u) = (uint16_t)((cad & 7u) | 120u);
                                    ctx[234] = 3u;
                                    ctx[196] = 6u;
                                    *(uint32_t *)(void *)(ctx + 136u) = 1073741824u;
                                    ctx[247] = 1u;
                                } else if (cad >= 41u) {
                                    ctx[197] = 3u;
                                    ctx[198] = 6u;
                                    *(uint16_t *)(void *)(ctx + 232u) = (uint16_t)((cad & 7u) + 100u);
                                    ctx[234] = 3u;
                                    ctx[196] = 6u;
                                    *(uint32_t *)(void *)(ctx + 136u) = 1073741824u;
                                    ctx[247] = 1u;
                                } else {
                                    ctx[197] = 1u;
                                    ctx[198] = 5u;
                                    *(uint16_t *)(void *)(ctx + 232u) = (uint16_t)((cad & 7u) | 80u);
                                    ctx[234] = 40u;
                                    ctx[196] = 6u;
                                    *(uint32_t *)(void *)(ctx + 136u) = 1073741824u;
                                }
                                if (*(void **)(void *)(ctx + 12u) != NULL) {
                                    fn_01e17ea4(*(void **)(void *)(ctx + 12u));
                                    ctx = hrm_ctx();
                                    *(void **)(void *)(ctx + 12u) = NULL;
                                }
                                ctx[240] = 1u;
                                int16_t seed_i = *(int16_t *)(void *)(ctx + 232u);
                                hrm_init_kalman(ctx, fn_01e2b602(seed_i));
                                void *b0 = fn_01e17e88((uint32_t)seed_i & 0xFFu, ctx[196]);
                                ctx = hrm_ctx();
                                *(void **)(void *)(ctx + 8u) = b0;
                                *(void **)(void *)ctx = b0;
                                *(void **)(void *)(ctx + 4u) = b0;
                                (void)fn_01e17f10(2u, 1u, 0u);
                            }
                        }
                    }
                }

                if (lock_now) {
                    if (ctx[251] != 0u) {
                        if (peak_hr >= 1) {
                            *(int16_t *)(void *)(ctx + 232u) = (int16_t)peak_hr;
                        }
                        goto emit_output;
                    }
                    uint8_t *b12 = *(uint8_t **)(void *)(ctx + 12u);
                    uint32_t seed_f = (peak_hr != 0)
                                          ? fn_01e2b602(peak_hr)
                                          : *(uint32_t *)(void *)(b12 + 112u);
                    *(uint32_t *)(void *)(ctx + 160u) = seed_f;
                    *(uint32_t *)(void *)(ctx + 140u) = seed_f;
                    *(uint32_t *)(void *)(ctx + 156u) = seed_f;
                    *(uint32_t *)(void *)(ctx + 136u) = 1073741824u;
                    *(uint32_t *)(void *)(b12 + 120u) = 1087722837u;
                    *(uint32_t *)(void *)(ctx + 144u) = 1092616192u;
                    uint32_t q = *(uint32_t *)(void *)(ctx + 164u);
                    uint32_t rq = fn_01e2b95c(seed_f, q);
                    rq = fn_01e2b95c(seed_f, rq);
                    *(uint32_t *)(void *)(ctx + 148u) = fn_01e2b95c(rq, q);
                    *(uint32_t *)(void *)(ctx + 152u) = 1092616192u;
                    ctx[196] = 20u;
                    ctx[234] = 10u;

                    if (peak_hr > 0 || fn_01e2b032(seed_f, 1114636288u /* 60.0f */) >= 0) {
                        *(int16_t *)(void *)(ctx + 232u) = (int16_t)fn_01e2b57c(seed_f);
                    }
                    int32_t r = fn_01e27166(seed_f);
                    int32_t tgt;
                    if (peak_hr != 0) {
                        tgt = r;
                    } else if (r <= 49) {
                        tgt = r + 15;
                    } else if (r > 150) {
                        tgt = r - 10;
                    } else {
                        tgt = r;
                    }
                    ctx = hrm_ctx();
                    int32_t half = (int32_t)(ctx[196] >> 1);
                    int32_t lo_c = (int32_t)ctx[194] + half;
                    int32_t hi_c = (int32_t)ctx[195] + half;
                    if (tgt < lo_c) {
                        tgt = lo_c;
                    } else if (tgt > hi_c) {
                        tgt = hi_c;
                    }
                    void *b0 = fn_01e17e88((uint32_t)(tgt - half) & 0xFFu, ctx[196]);
                    ctx = hrm_ctx();
                    *(void **)(void *)(ctx + 8u) = b0;
                    *(void **)(void *)ctx = b0;
                    *(void **)(void *)(ctx + 4u) = b0;
                    (void)fn_01e17f10(2u, 1u, 0u);
                    ctx = hrm_ctx();
                    ctx[240] = 1u;
                    goto emit_output;
                }
            }
        }
    }

    ctx = hrm_ctx();
    /* Auxiliary high-band probe (ctx+16) */
    uint8_t *b16 = *(uint8_t **)(void *)(ctx + 16u);
    if (b16 != NULL) {
        uint8_t *b0 = *(uint8_t **)(void *)ctx;
        if (*(int16_t *)(void *)(b0 + 88u) >= *(int16_t *)(void *)(b16 + 88u)) {
            fn_01e17ea4(b16);
            ctx = hrm_ctx();
            *(void **)(void *)(ctx + 16u) = NULL;
            ctx[247] = 0u;
            goto emit_output;
        }
        uint32_t aux_hr = fn_01e17996(b16, filt_in);
        if (fn_01e2b092(aux_hr, 0u) >= 1) {
            ctx = hrm_ctx();
            uint8_t mode = ctx[197];
            b16 = *(uint8_t **)(void *)(ctx + 16u);
            if ((uint32_t)(mode - 3u) < 2u) {
                if (*(uint16_t *)(void *)(b16 + 138u) >= 10u &&
                    fn_01e2b092(*(uint32_t *)(void *)(b16 + 132u),
                                *(uint32_t *)(void *)(*(uint8_t **)(void *)ctx + 132u)) >= 1) {
                    ctx[247] = 0u;
                    uint32_t nh = *(uint32_t *)(void *)(b16 + 112u);
                    *(uint32_t *)(void *)(ctx + 140u) = nh;
                    *(uint32_t *)(void *)(ctx + 160u) = nh;
                    uint32_t qv = fn_01e2b95c(nh, *(uint32_t *)(void *)(ctx + 164u));
                    uint32_t q2 = fn_01e2740c(qv, 1073741824u /* 2.0f */);
                    ctx = hrm_ctx();
                    *(uint32_t *)(void *)(ctx + 148u) = q2;
                    ctx[196] = 6u;
                    ctx[234] = 3u;
                    *(uint32_t *)(void *)(ctx + 136u) = 1073741824u;
                    fn_01e181be(0u, 0u);
                    ctx = hrm_ctx();
                    fn_01e17ef0(*(void **)(void *)ctx);
                    void *nb = *(void **)(void *)(ctx + 16u);
                    *(void **)(void *)ctx = nb;
                    *(void **)(void *)(ctx + 8u) = nb;
                    *(void **)(void *)(ctx + 4u) = nb;
                    ctx[190] = 1u;
                    *(void **)(void *)(ctx + 16u) = NULL;
                    (void)fn_01e17f10(2u, 1u, 0u);
                    ctx = hrm_ctx();
                    ctx[246] = 1u;
                    goto emit_output;
                }
            } else if (mode == 1u && *(uint16_t *)(void *)(b16 + 138u) >= 10u) {
                *(uint16_t *)(void *)(b16 + 138u) = 0u;
                uint32_t nh = *(uint32_t *)(void *)(b16 + 112u);
                *(uint32_t *)(void *)(ctx + 140u) = nh;
                *(uint32_t *)(void *)(ctx + 160u) = nh;
                uint32_t qv = fn_01e2b95c(nh, *(uint32_t *)(void *)(ctx + 164u));
                uint32_t q2 = fn_01e2740c(qv, 1073741824u);
                ctx = hrm_ctx();
                *(uint32_t *)(void *)(ctx + 148u) = q2;
                ctx[196] = 6u;
                ctx[234] = 4u;
                *(uint32_t *)(void *)(ctx + 136u) = 1073741824u;
                fn_01e181be(0u, 0u);
                ctx = hrm_ctx();
                fn_01e17ef0(*(void **)(void *)ctx);
                void *nb = *(void **)(void *)(ctx + 16u);
                *(void **)(void *)ctx = nb;
                *(void **)(void *)(ctx + 8u) = nb;
                *(void **)(void *)(ctx + 4u) = nb;
                ctx[190] = 1u;
                (void)fn_01e17f10(2u, 1u, 0u);
                ctx = hrm_ctx();
                *(void **)(void *)(ctx + 16u) = NULL;
                ctx[247] = 0u;
                ctx[246] = 1u;
                goto emit_output;
            }
        }
    } else if (ctx[197] != 0u && ctx[247] != 0u) {
        uint8_t mode = ctx[197];
        if ((uint32_t)(mode - 3u) < 2u) {
            int32_t top_lo = *(int16_t *)(void *)(*(uint8_t **)(void *)(ctx + 8u) + 88u);
            if (top_lo < (int32_t)ctx[195] - 18) {
                uint8_t *nb = (uint8_t *)fn_01e17e12((uint32_t)(top_lo + 12) & 0xFFu, 6u);
                *(void **)(void *)(hrm_ctx() + 16u) = nb;
                *(uint32_t *)(void *)(nb + 120u) = 1073741824u;
            } else {
                ctx[247] = 0u;
            }
        } else if (mode == 1u) {
            if (ctx[241] == 2u) {
                uint8_t *b0 = *(uint8_t **)(void *)ctx;
                if (*(int16_t *)(void *)(b0 + 88u) <= 79) {
                    fn_01e18220(*(uint8_t **)(void *)(b0 + 4u));
                }
            } else if (ctx[241] == 1u) {
                int32_t top_lo = *(int16_t *)(void *)(*(uint8_t **)(void *)(ctx + 8u) + 88u);
                if (top_lo < (int32_t)ctx[195] - 18) {
                    uint32_t base_lo;
                    if (*(int16_t *)(void *)(ctx + 232u) > 89) {
                        base_lo = (uint32_t)top_lo & 0xFFFFu;
                    } else {
                        uint8_t *b0 = *(uint8_t **)(void *)ctx;
                        *(void **)(void *)ctx = *(void **)(void *)(b0 + 4u);
                        (void)fn_01e17f10(6u, 1u, 0u);
                        base_lo = *(uint16_t *)(void *)(*(uint8_t **)(void *)(hrm_ctx() + 8u) + 88u);
                    }
                    uint8_t *nb = (uint8_t *)fn_01e17e12((base_lo + 12u) & 0xFFu, 6u);
                    ctx = hrm_ctx();
                    *(void **)(void *)(ctx + 16u) = nb;
                    *(uint32_t *)(void *)(nb + 120u) = 1073741824u;
                    ctx[234] = 4u;
                } else {
                    ctx[247] = 0u;
                }
            }
        }
    }

    ctx = hrm_ctx();
    if (ctx[240] != 0u) {
        uint32_t updated = 0u;
        for (uint8_t *b = *(uint8_t **)(void *)(ctx + 4u); b != NULL;
             b = *(uint8_t **)(void *)(b + 4u)) {
            if (fn_01e2b092(fn_01e17996(b, filt_in), 0u) > 0) {
                updated++;
            }
        }

        if (updated != 0u) {
            uint32_t cad = fn_01e1820a();
            uint32_t sf = fn_01e182c6();
            uint32_t sf_half = sf >> 1;
            ctx = hrm_ctx();

            if (cad != 0u) {
                if (ctx[235] == 0u) {
                    ctx[199]++;
                    if (ctx[199] >= 5u) {
                        ctx[199] = 0u;
                        ctx[235] = 1u;
                        fn_01e18332(ctx, cad);
                    }
                } else {
                    fn_01e18332(ctx, cad);
                }
            } else if (ctx[235] != 0u) {
                ctx[199]++;
                if (ctx[199] >= 5u) {
                    ctx[235] = 0u;
                    ctx[199] = 0u;
                    ctx[245] = 0u;
                    ctx[243] = 0u;
                    fn_01e18332(ctx, 0u);
                }
            }

            /* Step-frequency cadence harmonic rejection */
            ctx = hrm_ctx();
            if (sf_half != 0u && ctx[235] != 0u) {
                uint8_t *b0 = *(uint8_t **)(void *)ctx;
                int32_t lo = *(int16_t *)(void *)(b0 + 88u);
                int32_t hi = *(int16_t *)(void *)(b0 + 90u);
                uint32_t span = ctx[196];
                if (ctx[245] != 0u) {
                    int32_t lb = lo - (int32_t)span;
                    int32_t ub = hi + (int32_t)(span << 1);
                    if ((int32_t)sf < lb || (int32_t)sf_half > ub ||
                        (int32_t)sf_half < lb || (int32_t)sf > ub) {
                        ctx[243]++;
                        if (ctx[243] >= 9u) {
                            ctx[245] = 0u;
                            ctx[243] = 0u;
                            fn_01e181be(0u, 0u);
                            (void)fn_01e17f10(2u, 1u, 0u);
                        }
                    } else {
                        ctx[243] = 0u;
                    }
                } else {
                    uint8_t harm = 0u;
                    if ((int32_t)sf > lo && (int32_t)sf < hi + (int32_t)span) {
                        harm = 1u;
                    } else if ((int32_t)sf_half > lo &&
                               (int32_t)sf_half < hi + (int32_t)span) {
                        harm = 2u;
                    }
                    if (harm != 0u) {
                        ctx[244] = harm;
                        if (lo > 139) {
                            ctx[243] = 0u;
                        } else {
                            ctx[243]++;
                            if (ctx[243] >= 5u) {
                                ctx[243] = 0u;
                                uint8_t mcode = ctx[198];
                                if (mcode <= 16u) {
                                    uint32_t bit = 1u << mcode;
                                    if ((bit & 0xA6C0u) != 0u) {
                                        ctx[245] = 1u;
                                        fn_01e181be(0u, 0u);
                                        uint8_t sub = hrm_ctx()[241];
                                        if (sub == 2u || sub == 0u || sub == 1u) {
                                            (void)fn_01e17f10(1u, 2u, (sub == 1u) ? 4u : 3u);
                                            ctx = hrm_ctx();
                                            uint8_t *ab = *(uint8_t **)(void *)(ctx + 16u);
                                            if (ab != NULL) {
                                                uint8_t *tail = *(uint8_t **)(void *)(ctx + 8u);
                                                if (*(int16_t *)(void *)(ab + 88u) <
                                                    *(int16_t *)(void *)(tail + 88u)) {
                                                    fn_01e17dac(ab, tail[90], ctx[196]);
                                                }
                                            }
                                        }
                                    } else if ((bit & 0x11020u) != 0u) {
                                        if (ctx[241] == 1u) {
                                            (void)fn_01e17f10(6u, 2u, 0u);
                                        } else if (ctx[248] != 0u && harm == 1u) {
                                            if (sf >= 101u) {
                                                fn_01e181be((sf + 250u) & 0xFFu, 6u);
                                                (void)fn_01e17f10(2u, 1u, 0u);
                                            }
                                        } else if (sf <= 159u && harm == 2u) {
                                            fn_01e181be((sf_half + 18u) & 0xFFu, 6u);
                                            (void)fn_01e17f10(2u, 1u, 0u);
                                        }
                                    }
                                }
                            }
                        }
                    } else {
                        ctx[244] = 0u;
                        ctx[243] = 0u;
                    }
                }
            }

            /* Cross-band winner arbitration */
            ctx = hrm_ctx();
            uint8_t harm_lock = ctx[245];
            if (harm_lock != 0u) {
                *(uint16_t *)(void *)(*(uint8_t **)(void *)ctx + 138u) = 0u;
            }
            uint32_t ready_cnt = 0u;
            for (uint8_t *b = *(uint8_t **)(void *)(ctx + 4u); b != NULL;
                 b = *(uint8_t **)(void *)(b + 4u)) {
                if (*(uint16_t *)(void *)(b + 140u) != 0u) {
                    ready_cnt++;
                }
            }
            if (ready_cnt == ctx[190]) {
                for (uint8_t *b = *(uint8_t **)(void *)(ctx + 4u); b != NULL;
                     b = *(uint8_t **)(void *)(b + 4u)) {
                    *(uint16_t *)(void *)(b + 140u) = 0u;
                }
                uint32_t best_metric = *(uint32_t *)(void *)(ctx + 136u);
                uint8_t *winner = NULL;
                for (uint8_t *b = *(uint8_t **)(void *)(ctx + 4u); b != NULL;
                     b = *(uint8_t **)(void *)(b + 4u)) {
                    if (*(uint16_t *)(void *)(b + 138u) != 0u) {
                        uint32_t m = *(uint32_t *)(void *)(b + 116u);
                        if (fn_01e2b08e(m, best_metric) < 0) {
                            best_metric = m;
                            winner = b;
                        }
                    }
                }
                if (winner != NULL) {
                    for (uint8_t *p = *(uint8_t **)(void *)winner; p != NULL;
                         p = *(uint8_t **)(void *)p) {
                        p[148] = 0u;
                    }
                    for (uint8_t *p = *(uint8_t **)(void *)(winner + 4u); p != NULL;
                         p = *(uint8_t **)(void *)(p + 4u)) {
                        p[148] = 0u;
                    }
                    winner[148]++;
                    uint8_t *cur = *(uint8_t **)(void *)ctx;
                    if (winner[148] >= ctx[234] && winner != cur) {
                        int32_t cur_lo = *(int16_t *)(void *)(cur + 88u);
                        int32_t win_lo = *(int16_t *)(void *)(winner + 88u);
                        int32_t delta = win_lo - cur_lo;
                        if (ctx[235] != 0u) {
                            if (harm_lock != 0u) {
                                *(void **)(void *)ctx = winner;
                                fn_01e181be(0u, 0u);
                                (void)fn_01e17f10(2u, 1u, 0u);
                                ctx = hrm_ctx();
                                ctx[243] = 0u;
                                ctx[245] = 0u;
                            } else {
                                uint8_t mode = ctx[197];
                                int do_slide = 0;
                                if (delta <= -1) {
                                    if ((uint32_t)(mode - 3u) < 2u) {
                                        if (cur_lo >= 131 && ctx[241] != 1u &&
                                            fn_01e2b092(*(uint32_t *)(void *)(winner + 132u),
                                                        *(uint32_t *)(void *)(cur + 132u)) >= 1 &&
                                            *(uint16_t *)(void *)(winner + 138u) >= 11u) {
                                            do_slide = 1;
                                        }
                                    } else if (mode == 1u && cur_lo >= 81 &&
                                               ctx[241] != 1u &&
                                               fn_01e2b092(*(uint32_t *)(void *)(winner + 132u),
                                                           *(uint32_t *)(void *)(cur + 132u)) >= 1 &&
                                               ctx[246] == 0u) {
                                        if (win_lo <= 79 && ctx[248] != 0u) {
                                            ctx[248] = 0u;
                                            ctx[234] = 40u;
                                            *(uint32_t *)(void *)(ctx + 136u) = 1073741824u;
                                            for (uint8_t *b = *(uint8_t **)(void *)(ctx + 4u);
                                                 b != NULL; b = *(uint8_t **)(void *)(b + 4u)) {
                                                *(uint32_t *)(void *)(b + 120u) = 1073741824u;
                                                *(uint16_t *)(void *)(b + 138u) = 0u;
                                            }
                                        }
                                        do_slide = 1;
                                    }
                                } else {
                                    if ((uint32_t)(mode - 3u) < 2u) {
                                        if (win_lo < (int32_t)ctx[195] - 6 &&
                                            fn_01e2b092(*(uint32_t *)(void *)(winner + 132u),
                                                        *(uint32_t *)(void *)(cur + 132u)) >= 1) {
                                            do_slide = 1;
                                        }
                                    } else if (mode == 1u) {
                                        if (ctx[241] == 1u) {
                                            do_slide = 1;
                                        } else if (cur_lo < (int32_t)sf - 12 &&
                                                   fn_01e2b092(*(uint32_t *)(void *)(winner + 132u),
                                                               *(uint32_t *)(void *)(cur + 132u)) >= 1 &&
                                                   ctx[246] == 0u && ctx[248] == 0u) {
                                            do_slide = 1;
                                        }
                                    }
                                }
                                if (do_slide) {
                                    fn_01e18220(winner);
                                }
                            }
                        } else if (*(uint16_t *)(void *)(cur + 136u) >= 5u &&
                                   fn_01e2b092(*(uint32_t *)(void *)(winner + 132u),
                                               *(uint32_t *)(void *)(cur + 132u)) >= 1) {
                            if ((cur_lo >= 81 && delta < 0) ||
                                (delta >= 1 && *(int16_t *)(void *)(cur + 90u) <= 139)) {
                                fn_01e18220(winner);
                            }
                        }
                    }
                }
            }

            /* Edge-of-band drift slide */
            ctx = hrm_ctx();
            if (ctx[248] != 0u) {
                uint8_t *cur = *(uint8_t **)(void *)ctx;
                if (fn_01e2b08e(*(uint32_t *)(void *)(cur + 112u),
                                fn_01e2b602(*(int16_t *)(void *)(cur + 88u))) < 0) {
                    uint8_t *prev = *(uint8_t **)(void *)cur;
                    if (*(uint16_t *)(void *)(prev + 138u) >= 4u) {
                        if (*(int16_t *)(void *)(prev + 88u) <= 79) {
                            ctx[248] = 0u;
                            ctx[234] = 40u;
                            *(uint32_t *)(void *)(ctx + 136u) = 1073741824u;
                            for (uint8_t *b = *(uint8_t **)(void *)(ctx + 4u); b != NULL;
                                 b = *(uint8_t **)(void *)(b + 4u)) {
                                *(uint32_t *)(void *)(b + 120u) = 1073741824u;
                                *(uint16_t *)(void *)(b + 138u) = 0u;
                            }
                        }
                        fn_01e18220(prev);
                    }
                }
            } else if (ctx[245] == 0u &&
                       (((uint8_t)(ctx[197] - 3u) < 2u) || ctx[241] == 1u)) {
                uint8_t *cur = *(uint8_t **)(void *)ctx;
                if (fn_01e2b092(*(uint32_t *)(void *)(cur + 112u),
                                fn_01e2b602(*(int16_t *)(void *)(cur + 90u))) >= 1) {
                    uint8_t *nxt = *(uint8_t **)(void *)(cur + 4u);
                    if (*(uint16_t *)(void *)(nxt + 138u) >= 4u) {
                        fn_01e18220(nxt);
                    }
                }
            }

            /* 1-D Kalman filter + lock state update */
            ctx = hrm_ctx();
            uint8_t *cur = *(uint8_t **)(void *)ctx;
            if (cur != NULL && cur[149] != 0u) {
                cur[149] = 0u;
                uint32_t meas = *(uint32_t *)(void *)(cur + 112u);
                uint32_t c17 = fn_01e17c04();
                ctx = hrm_ctx();
                uint32_t *k = (uint32_t *)(void *)(ctx + 140u);
                if (c17 >= 21u && ctx[197] == 0u &&
                    fn_01e2b08e(*(uint32_t *)(void *)(cur + 112u), 1117782016u /* 80.0f */) < 0) {
                    *(uint32_t *)(void *)(cur + 112u) = k[5];
                }

                uint32_t innov = fn_01e2baa6(meas, k[5]);
                uint32_t R = fn_01e2b95c(innov, innov);
                k[3] = R;
                uint32_t P_pred = fn_01e2ad0c(k[1], k[2]);
                uint32_t K = fn_01e2b3c2(P_pred, fn_01e2ad0c(P_pred, R));
                uint32_t x_new = fn_01e2ad0c(k[0], fn_01e2b95c(fn_01e2baa6(meas, k[0]), K));
                k[0] = x_new;
                k[1] = fn_01e2b95c(P_pred, fn_01e2baa6(1065353216u /* 1.0f */, K));
                k[5] = x_new;

                uint32_t q_new = 1017370378u; /* 0.02f */
                if (ctx[235] != 0u && (ctx[241] == 1u || ctx[197] != 1u)) {
                    q_new = 1020054733u; /* 0.025f */
                }
                k[6] = q_new;

                if (*(uint16_t *)(void *)(cur + 138u) >= 3u) {
                    uint32_t d = fn_01e2703a(fn_01e2baa6(x_new, *(uint32_t *)(void *)(cur + 112u)));
                    ctx = hrm_ctx();
                    if (fn_01e2b092(d, 1084227584u /* 5.0f */) > 0) {
                        uint32_t m_cur = *(uint32_t *)(void *)(cur + 112u);
                        *(uint32_t *)(void *)(ctx + 140u) = m_cur;
                        *(uint32_t *)(void *)(ctx + 160u) = m_cur;
                    }
                }

                uint8_t mode = ctx[197];
                if (ctx[246] != 0u) {
                    if ((uint32_t)(mode - 3u) < 2u || (mode == 1u && ctx[241] == 1u)) {
                        if (*(uint16_t *)(void *)(*(uint8_t **)(void *)ctx + 136u) >= 21u) {
                            ctx[246] = 0u;
                            int32_t probe_lo = (int32_t)*(int16_t *)(void *)(ctx + 232u) + 12;
                            if (probe_lo < (int32_t)ctx[195] &&
                                *(void **)(void *)(ctx + 16u) == NULL) {
                                void *nb = fn_01e17e12((uint32_t)probe_lo & 0xFFu, 6u);
                                ctx = hrm_ctx();
                                *(void **)(void *)(ctx + 16u) = nb;
                            }
                        }
                    } else if (mode == 0u &&
                               *(uint16_t *)(void *)(*(uint8_t **)(void *)ctx + 136u) >= 21u) {
                        ctx[246] = 0u;
                    }
                } else {
                    if ((uint32_t)(mode - 3u) < 2u) {
                        if (*(uint16_t *)(void *)(cur + 138u) >= 11u) {
                            int32_t cur_lo = *(int16_t *)(void *)(*(uint8_t **)(void *)ctx + 88u);
                            uint32_t s_half = fn_01e182c6() >> 1;
                            ctx = hrm_ctx();
                            if (cur_lo - (int32_t)s_half >= 19) {
                                ctx[246] = 1u;
                            }
                        }
                    } else if (mode == 1u) {
                        if (ctx[241] != 1u && *(uint16_t *)(void *)(cur + 138u) >= 11u &&
                            ctx[248] == 0u) {
                            ctx[246] = 1u;
                        }
                    } else if (mode == 0u) {
                        if (*(uint16_t *)(void *)(cur + 138u) >= 6u &&
                            *(int16_t *)(void *)(ctx + 232u) <= 94) {
                            ctx[246] = 1u;
                            uint8_t *b12 = *(uint8_t **)(void *)(ctx + 12u);
                            *(uint32_t *)(void *)(b12 + 120u) = 1077936128u /* 3.0f */;
                            *(uint16_t *)(void *)(b12 + 138u) = 0u;
                        }
                    }
                }

                uint32_t smooth = fn_01e07650(*(uint32_t *)(void *)(ctx + 160u),
                                              1050253722u /* 0.3f */,
                                              (uint32_t *)(void *)(ctx + 156u));
                int32_t hr_i = fn_01e2b57c(smooth);
                ctx = hrm_ctx();
                *(int16_t *)(void *)(ctx + 232u) = (int16_t)hr_i;
                uint32_t rq = fn_01e2b95c(*(uint32_t *)(void *)(ctx + 160u),
                                          *(uint32_t *)(void *)(ctx + 164u));
                *(uint32_t *)(void *)(ctx + 148u) = fn_01e2b95c(rq, rq);
            }
        }
    }

    ctx = hrm_ctx();
    int16_t cur_hr = *(int16_t *)(void *)(ctx + 232u);
    if (cur_hr != 0) {
        uint32_t cnt = *(uint32_t *)(void *)(ctx + 128u);
        if (cnt - *(uint32_t *)(void *)(ctx + 132u) > *(uint16_t *)(void *)(ctx + 192u)) {
            *(uint32_t *)(void *)(ctx + 132u) = cnt;
        }
        int32_t min_hr = (ctx[251] != 0u) ? 30 : 40;
        int32_t max_hr = (ctx[251] != 0u) ? 250 : 220;
        if (cur_hr < min_hr) {
            *(int16_t *)(void *)(ctx + 232u) = (int16_t)min_hr;
        } else if (cur_hr > max_hr) {
            *(int16_t *)(void *)(ctx + 232u) = (int16_t)max_hr;
        }
    }

emit_output:
    {
        typedef void (*hrm_cb_t)(uint32_t evt, void *data);
        int16_t hr_s = *(int16_t *)(void *)(ctx + 232u);
        uint32_t prev_f = *(uint32_t *)(void *)(ctx + 224u);
        int32_t prev_lt10 = fn_01e2b08e(prev_f, 1092616192u /* 10.0f */);
        uint32_t hr_f = fn_01e2b602(hr_s);
        int do_emit = 0;

        if (prev_lt10 < 0) {
            uint16_t t = (uint16_t)(*(uint16_t *)(void *)(ctx + 230u) + 1u);
            *(uint16_t *)(void *)(ctx + 230u) = t;
            if ((uint32_t)t > (uint32_t)*(uint16_t *)(void *)(ctx + 192u) * 30u &&
                fn_01e185b8() != 0u) {
                hr_f = fn_01e2b602((fn_01e2a99e() % 8) + 70);
                ctx = hrm_ctx();
                *(uint32_t *)(void *)(ctx + 224u) = hr_f;
                *(uint16_t *)(void *)(ctx + 230u) = 0u;
                do_emit = 1;
            }
        }
        if (!do_emit && hr_s >= 1) {
            if (hr_s == fn_01e2b57c(prev_f)) {
                uint16_t t = (uint16_t)(*(uint16_t *)(void *)(ctx + 230u) + 1u);
                *(uint16_t *)(void *)(ctx + 230u) = t;
                if ((uint32_t)t > ((uint32_t)*(uint16_t *)(void *)(ctx + 192u) << 1)) {
                    *(uint16_t *)(void *)(ctx + 230u) = 0u;
                    do_emit = 1;
                }
            } else {
                *(uint32_t *)(void *)(ctx + 224u) = hr_f;
                fn_01e2a98a(raw_sample);
                do_emit = 1;
            }
        }

        if (do_emit) {
            if (fn_01e185b8() != 0u) {
                uint32_t evt_w[10];
                uint8_t *evt_b = (uint8_t *)(void *)evt_w;
                evt_b[10] = (uint8_t)fn_01e2bd22(hr_f);

                /* Synthetic SpO2 estimate rational polynomial */
                uint32_t num = fn_01e2b95c(hr_f, fn_01e2b95c(hr_f, 1117893427u));
                num = fn_01e2ad0c(num, fn_01e2b95c(hr_f, 3314939904u));
                num = fn_01e2ad0c(num, 1211231744u);
                uint32_t den = fn_01e2b95c(hr_f, hr_f);
                den = fn_01e2ad0c(den, fn_01e2b95c(hr_f, 3264844923u));
                den = fn_01e2ad0c(den, 1161261056u);
                uint32_t sp_f = fn_01e2ad0c(fn_01e2b3c2(num, den), 3221225472u);
                sp_f = fn_01e2ad0c(sp_f, fn_01e2b602(fn_01e2a99e() % 4));
                uint32_t sp_u = fn_01e2bd22(sp_f);
                uint32_t sp_base = (sp_u > 98u) ? 96u : 95u;
                int32_t sp_mod = (sp_u > 98u) ? 4 : 5;
                evt_b[13] = (uint8_t)((fn_01e2a99e() % sp_mod) + (int32_t)sp_base);

                ctx = hrm_ctx();
                uint8_t *b0 = *(uint8_t **)(void *)ctx;
                *(uint16_t *)(void *)(evt_b + 8u) = (b0 != NULL) ? *(uint16_t *)(void *)(b0 + 138u) : 0u;

                uint32_t div_r = fn_01e2ad0c(fn_01e2b3c2(fn_01e2b602(fn_01e2a99e() % 4), 1092616192u),
                                             1083179008u);
                uint32_t rr = fn_01e2bd22(fn_01e2b3c2(hr_f, div_r));
                evt_b[16] = (uint8_t)rr;
                if (rr >= 31u) {
                    evt_b[16] = (uint8_t)((fn_01e2a99e() % 4) + 25);
                } else if (rr <= 7u) {
                    evt_b[16] = 8u;
                }
                evt_w[0] = fn_01e2bd22(fn_01e2b3c2(1281679808u, hr_f));

                hrm_cb_t cb = *(hrm_cb_t *)(void *)(cb_obj + 16u);
                cb(0u, evt_w);
                if ((cb_obj[21] & 2u) != 0u) {
                    cb = *(hrm_cb_t *)(void *)(cb_obj + 16u);
                    cb(16u, evt_w);
                }
                ctx = hrm_ctx();
                *(uint16_t *)(void *)(ctx + 230u) = 0u;
            } else {
                ctx = hrm_ctx();
            }
        }

        /* Optional BP estimation callback */
        if ((ctx[120] & 16u) != 0u) {
            int16_t bp_hr = *(int16_t *)(void *)(ctx + 232u);
            if (bp_hr >= 1) {
                uint32_t bp_hr_f = fn_01e2b602(bp_hr);
                uint8_t *b0 = *(uint8_t **)(void *)ctx;
                uint16_t qual = (b0 != NULL) ? *(uint16_t *)(void *)(b0 + 138u) : 0u;
                uint8_t *bp = g_ram_0a88;
                if (bp[62] != 0u && bp_hr >= 30 &&
                    *(void **)(void *)(*(uint8_t **)(void *)bp + 16u) != NULL) {
                    bp[57] = (uint8_t)bp_hr;
                    if (fn_01e2b092(*(uint32_t *)(void *)(bp + 40u), 0u) >= 1) {
                        uint32_t sbp_f = 0u;
                        uint32_t dbp_f = 0u;
                        if (fn_01e08286(bp_hr_f, &sbp_f, &dbp_f) != 0u) {
                            *(uint32_t *)(void *)(bp + 4u) =
                                fn_01e07650(sbp_f, 1056964608u, (uint32_t *)(void *)(bp + 12u));
                            *(uint32_t *)(void *)(bp + 8u) =
                                fn_01e07650(dbp_f, 1056964608u, (uint32_t *)(void *)(bp + 16u));
                        }
                        uint32_t rem = *(uint32_t *)(void *)(bp + 20u);
                        *(uint32_t *)(void *)(bp + 20u) = rem - 1u;
                        if (rem == 0u) {
                            if (fn_01e185b8() != 0u) {
                                uint32_t bp_evt_w[8];
                                uint8_t *bp_evt_b = (uint8_t *)(void *)bp_evt_w;
                                bp_evt_b[11] = (uint8_t)fn_01e2bd22(*(uint32_t *)(void *)(bp + 4u));
                                bp_evt_b[12] = (uint8_t)fn_01e2bd22(*(uint32_t *)(void *)(bp + 8u));
                                *(uint16_t *)(void *)(bp_evt_b + 8u) = qual;
                                hrm_cb_t cb = *(hrm_cb_t *)(void *)(*(uint8_t **)(void *)bp + 16u);
                                cb(1u, bp_evt_w);
                            }
                            int32_t period = *(int32_t *)(void *)(bp + 28u);
                            *(int32_t *)(void *)(bp + 20u) =
                                (((fn_01e2a99e() % 1000) + 1000) * period) / 1000;
                        }
                    } else {
                        uint32_t sbp_f = 0u;
                        uint32_t dbp_f = 0u;
                        if (fn_01e08286(bp_hr_f, &sbp_f, &dbp_f) != 0u) {
                            if (bp[61] != 0u) {
                                fn_01e105b0(bp[52], bp[53]);
                            } else {
                                *(uint32_t *)(void *)(bp + 12u) = sbp_f;
                                *(uint32_t *)(void *)(bp + 4u) = sbp_f;
                                *(uint32_t *)(void *)(bp + 16u) = dbp_f;
                                *(uint32_t *)(void *)(bp + 8u) = dbp_f;
                                bp[55] = (uint8_t)bp_hr;
                                *(uint32_t *)(void *)(bp + 40u) = sbp_f;
                                *(uint32_t *)(void *)(bp + 44u) = dbp_f;
                                *(uint32_t *)(void *)(bp + 48u) =
                                    fn_01e2b95c(fn_01e2b95c(sbp_f, 1025758986u), 1048576000u);
                                int32_t period = *(int32_t *)(void *)(bp + 28u);
                                *(int32_t *)(void *)(bp + 20u) =
                                    (((fn_01e2a99e() % 1500) + 500) * period) / 1000;
                            }
                        }
                    }
                }
            }
        }
    }
}

/* sub_01e199d8 (10_text1_tu00.S:46273) — batch PPG frame feeder into HRM pipeline */
uint32_t fn_01e199d8(uint8_t *cb_obj, const uint32_t *frame)
{
    uint8_t *ctx = hrm_ctx();
    if (ctx == NULL || (ctx[120] & 8u) == 0u) {
        return 0u;
    }

    const uint8_t *samples = *(const uint8_t *const *)(const void *)frame[1];
    uint32_t count = frame[0];
    for (uint32_t i = 0u; i < count; i++) {
        ctx = hrm_ctx();
        int32_t val = 0;
        uint8_t ch_mask = ctx[239];
        if ((ch_mask & 1u) != 0u) {
            val = *(const int32_t *)(const void *)(samples + i * 20u);
        } else if ((ch_mask & 4u) != 0u) {
            val = *(const int32_t *)(const void *)(samples + i * 20u + 8u);
        } else if ((ch_mask & 2u) != 0u) {
            val = *(const int32_t *)(const void *)(samples + i * 20u + 4u);
        }

        void *resamp = *(void **)(void *)(ctx + 116u);
        if (resamp != NULL) {
            uint32_t out_n = 0u;
            fn_01e16fce(resamp, 1u, &val, 1u, &out_n);
            for (uint32_t k = 0u; k < out_n; k++) {
                uint8_t *rs = *(uint8_t **)(void *)(hrm_ctx() + 116u);
                const uint32_t *out_buf = *(const uint32_t *const *)(const void *)(rs + 72u);
                fn_01e185c4(cb_obj, fn_01e2b57c(out_buf[k]));
            }
        } else {
            fn_01e185c4(cb_obj, val);
        }
    }
    return 0u;
}

/* tk5_algo_call_15c04 / sub_01e19a8e (10_text1_tu00.S:46357) — zeroed calloc wrapper */
void *fn_01e19a8e(uint32_t count, uint32_t elem_size)
{
    uint32_t total = count * elem_size;
    void *p = fn_01e15c04(total);
    if (p != NULL) {
        rom_memset(p, 0, total);
    }
    return p;
}
extern void *tk5_algo_call_15c04(uint32_t count, uint32_t elem_size)
    __attribute__((alias("fn_01e19a8e")));

/* Inert mid-entry stub suppressing absorbed shared-frame gate (Cluster C57) */
void fn_01e1828a(void) {}

#else
typedef int tk5_hrm_algo_pre_host_stub_t;
#endif /* !TK5_HOST_TEST */
