/* TK5 HRM/PPG Algorithm Core, AGC Controller & ACC Resampler Feeder
 * (Slice S17 of asm/reloc/10_text1_tu00.S, lines 48481..52662).
 *
 * Dissolves all 15 unreplaced gates (3,610 insns):
 *   fn_01e1aeb4, fn_01e1af74,
 *   fn_01e1afaa (+ absorbed C59 fn_01e1b3fc),
 *   fn_01e1b406 (+ absorbed C60 fn_01e1b9ec),
 *   fn_01e1ba04, fn_01e1baa6,
 *   fn_01e1bd5c (+ absorbed C61 fn_01e1bdd4),
 *   fn_01e1be66,
 *   fn_01e1beec (+ absorbed C62 fn_01e1bf2c, fn_01e1bf52, fn_01e1da28).
 * (fn_01e1bddc, fn_01e1bde4, fn_01e1be04, fn_01e1be24 already live in
 *  src/power/fuel_lut.c.)
 */

#include <stddef.h>
#include <stdint.h>

#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

/* IEEE-754 float32 bit-pattern constants */
#define F32_ZERO      0x00000000u /* 0.0f */
#define F32_0P005     0x3BA3D70Au /* 0.005f (1000593162) */
#define F32_0P01      0x3C23D70Au /* 0.01f  (1008981770) */
#define F32_0P02      0x3CA3D70Au /* 0.02f  (1017370378) */
#define F32_0P1       0x3DCCCCCDu /* 0.1f   (1036831949) */
#define F32_0P2       0x3E4CCCCDu /* 0.2f   (1045220557) */
#define F32_0P25      0x3E800000u /* 0.25f  (1048576000) */
#define F32_0P5       0x3F000000u /* 0.5f   (1056964608) */
#define F32_0P6       0x3F19999Au /* 0.6f   (1058642330) */
#define F32_0P8       0x3F4CCCCDu /* 0.8f   (1061997773) */
#define F32_1P2       0x3F99999Au /* 1.2f   (1067030938) */
#define F32_1P5       0x3FC00000u /* 1.5f   (1069547520) */
#define F32_1P6       0x3FCCCCCDu /* 1.6f   (1070386381) */
#define F32_2P5       0x40200000u /* 2.5f   (1075838976) */
#define F32_3P0       0x40400000u /* 3.0f   (1077936128) */
#define F32_4P0       0x40800000u /* 4.0f   (1082130432) */
#define F32_4P3       0x4089999Au /* 4.3f   (1082759578) */
#define F32_5P0       0x40A00000u /* 5.0f   (1084227584) */
#define F32_6P6667    0x40D55555u /* 6.6666665f (1087722837) */
#define F32_10P0      0x41200000u /* 10.0f  (1092616192) */
#define F32_25P0      0x41C80000u /* 25.0f  (1103626240) */
#define F32_50P0      0x42480000u /* 50.0f  (1112014848) */
#define F32_100P0     0x42C80000u /* 100.0f (1120403456) */
#define F32_235P0     0x436B0000u /* 235.0f (1131350840 — 235.02136f = 1131350840 = 0x436F0B38? exact 1131350840) */
#define F32_300P0     0x43960000u /* 300.0f (1133903872) */
#define F32_500P0     0x43FA0000u /* 500.0f (1140457472) */
#define F32_1000P0    0x447A0000u /* 1000.0f (1148846080) */
#define F32_1024P0    0x44800000u /* 1024.0f (1149239296) */
#define F32_1500P0    0x44BB8000u /* 1500.0f (1153138688) */
#define F32_NEG1P0    0xBF800000u /* -1.0f  (3212836864) */

/* External rodata strings & tables (asm/reloc/20_rodata.S) */
extern const char ro_01e3798f[]; /* "HRM0" */
extern const char ro_01e37994[]; /* "HRM1" */
extern const char ro_01e37999[]; /* "ACC0" */
extern const char ro_01e379a8[]; /* amb gain dec log fmt */
extern const char ro_01e379bd[]; /* amb gain inc log fmt */
extern const uint8_t ro_01e3965c[]; /* HRM callback vtable / config */

/* External C / asm callees */
extern void     fn_01e03886(const char *fmt, ...);
extern void     fn_01e081b2(void *dev, int32_t fs_int);
extern void     fn_01e08916(void);
extern void     fn_01e0c874(void);
extern uint32_t fn_01e0cc0c(void *dev, uint32_t cmd, void *arg);
extern void     fn_01e0d54e(void);
extern void     fn_01e15bd4(void *p);
extern void    *fn_01e15c04(uint32_t size);
extern void     fn_01e15e08(uint32_t a0, uint32_t a1);
extern void     fn_01e16cfa(void *fir);
extern void     fn_01e16d20(void *resamp);
extern void     fn_01e16d9c(void *acc_resamp);
extern void     fn_01e16de0(void);
extern void     fn_01e16fce(void *resamp, uint32_t n_in, const void *in,
                            uint32_t stride, uint32_t *n_out);
extern void    *fn_01e17e12(uint32_t a0, uint32_t a1);
extern void     fn_01e182dc(void *p);
extern void     fn_01e182ec(void *p);
extern void    *fn_01e19a8e(uint32_t n, uint32_t sz);
extern void    *fn_01e19b42(int32_t order, uint32_t cutoff_f32, uint32_t fs_f32);
extern uint32_t fn_01e1a18a(void *out, const char *name, uint32_t fs_in,
                            uint32_t fs_out, uint32_t a4, uint32_t a5,
                            uint32_t a6, uint32_t a7, uint32_t a8,
                            uint32_t a9);
extern uint32_t fn_01e1aa06(void *out, uint32_t cap, const void *cfg);
extern uint32_t fn_01e1aaf8(uint32_t fs_f32);
extern void     fn_01e1ae8a(void *buf, uint32_t mode, uint32_t fs_f32,
                            uint32_t val);
extern void     fn_01e1be24(void *ring, const void *xyz);

/* Softfloat helpers (IEEE-754 float32 as uint32_t) */
extern uint32_t fn_01e26f3e(uint32_t x);
extern uint32_t fn_01e2703a(uint32_t x);
extern int32_t  fn_01e27166(uint32_t x);
extern uint32_t fn_01e2ad0c(uint32_t a, uint32_t b);
extern int32_t  fn_01e2aff2(uint32_t a, uint32_t b);
extern int32_t  fn_01e2b032(uint32_t a, uint32_t b);
extern int32_t  fn_01e2b08e(uint32_t a, uint32_t b);
extern int32_t  fn_01e2b092(uint32_t a, uint32_t b);
extern uint32_t fn_01e2b3c2(uint32_t a, uint32_t b);
extern int32_t  fn_01e2b57c(uint32_t a);
extern uint32_t fn_01e2b602(int32_t a);
extern uint32_t fn_01e2b95c(uint32_t a, uint32_t b);
extern uint32_t fn_01e2baa6(uint32_t a, uint32_t b);
extern uint32_t fn_01e2bd22(uint32_t a);
extern uint32_t fn_01e2bd84(uint32_t a);

/* Forward declarations within this TU */
void fn_01e1ba04(void *dev, uint32_t mask);
void fn_01e1baa6(void *dev, uint32_t mode, uint32_t reset_ch2);

/* Shared helper: switch sensor rate to boost_fs if boost_en && !boost_active */
static void agc_maybe_boost_fs(uint8_t *agc, void *dev)
{
    if (agc[195] != 0u && agc[196] == 0u) {
        agc[196] = 1u;
        *(uint32_t *)(void *)(agc + 4u) = *(uint32_t *)(void *)(agc + 12u);
        fn_01e0cc0c(dev, 40u, agc + 4u);
        fn_01e0cc0c(dev, 2u, agc + 4u);
    }
}

/* Shared helper: drop FIFO watermark back to 1 when fifo_wm_applied && batch >= 2 */
static void agc_maybe_drop_fifo_wm(uint8_t *agc, void *dev, uint32_t batch)
{
    if (agc[161] != 0u && batch >= 2u) {
        uint16_t wm = 1u;
        fn_01e0cc0c(dev, 35u, &wm);
        agc[161] = 0u;
    }
}

/* Shared helper: compute saturation debounce sample count threshold */
static uint32_t agc_sat_thresh(const uint8_t *agc, uint32_t batch)
{
    uint32_t fs = *(const uint32_t *)(const void *)(agc + 4u);
    uint32_t t = fn_01e2b3c2(fn_01e2bd84(batch * 1000u), fs);
    t = fn_01e2b95c(fn_01e2b95c(t, F32_5P0), F32_0P25);
    int32_t ms = fn_01e2b57c(t);
    if (ms <= 500) {
        ms = 500;
    }
    uint32_t ms_f = fn_01e2b602(ms);
    uint32_t period_f = fn_01e2b3c2(F32_1000P0, fs);
    return fn_01e2bd22(fn_01e2b3c2(ms_f, period_f));
}

/* Shared helper: compute wear debounce sample count (ms_f32 / (1000 / fs)) */
static uint32_t agc_wear_samples(const uint8_t *agc, uint32_t ms_f32)
{
    uint32_t period_f = fn_01e2b3c2(F32_1000P0,
                                    *(const uint32_t *)(const void *)(agc + 4u));
    return fn_01e2bd22(fn_01e2b3c2(ms_f32, period_f));
}

/* Shared helper: check ambient vs 0.8 * adc_max using either b092 (gt) or b08e (lt) */
static int agc_amb_gt_08max(int32_t amb, int32_t adc_max)
{
    uint32_t thr = fn_01e2b95c(fn_01e2b602(adc_max), F32_0P8);
    return fn_01e2b092(fn_01e2b602(amb), thr) >= 1;
}

static int agc_amb_lt_08max(int32_t amb, int32_t adc_max)
{
    uint32_t thr = fn_01e2b95c(fn_01e2b602(adc_max), F32_0P8);
    return fn_01e2b08e(fn_01e2b602(amb), thr) < 0;
}

/* Shared helper: check if all enabled active channels are locked */
static int agc_all_locked(const uint8_t *agc)
{
    uint8_t expect = (uint8_t)((agc[141] ^ agc[133]) & agc[142]);
    return agc[140] == expect;
}

/* Shared helper: emit wear-on event (type 13, status 0) if bit6 clear */
static void agc_emit_wear_on(void *dev)
{
    uint8_t *d = (uint8_t *)dev;
    if ((d[20] & 64u) == 0u) {
        uint32_t evt[6];
        evt[0] = 0u;
        evt[5] = 0u;
        *(uint16_t *)(void *)(evt + 2u) = 0u;
        typedef void (*cb_t)(uint32_t, void *);
        cb_t cb = *(cb_t *)(void *)(d + 16u);
        cb(13u, evt);
        fn_01e15e08(0u, 0u);
        g_ram_3ab0[192] = 1u;
    }
}

/* Shared helper: emit wear-off periodic event (type 13, status 1) every 1000ms */
static uint32_t agc_emit_wear_off_tick(uint8_t *agc, void *dev, uint32_t cnt)
{
    uint32_t period_f = fn_01e2b3c2(F32_1000P0,
                                    *(uint32_t *)(void *)(agc + 4u));
    uint32_t ms = fn_01e2bd22(fn_01e2b95c(fn_01e2bd84(cnt), period_f));
    if (ms - *(uint32_t *)(void *)(agc + 128u) >= 1000u) {
        *(uint32_t *)(void *)(agc + 128u) = ms;
        uint32_t evt[6];
        evt[0] = ms;
        evt[5] = 1u;
        *(uint16_t *)(void *)(evt + 2u) = 0u;
        typedef void (*cb_t)(uint32_t, void *);
        cb_t cb = *(cb_t *)(void *)((uint8_t *)dev + 16u);
        cb(13u, evt);
        fn_01e15e08(0u, 1u);
        g_ram_3ab0[192] = 0u;
        fn_01e1ba04(dev, 64u);
    }
    return ms;
}

/* sub_01e1aeb4 (10_text1_tu00.S:48486) — allocate 3-FIR peak detector */
uint32_t fn_01e1aeb4(void **out, uint32_t fs_f32, uint32_t fc0_f32,
                     uint32_t fc1_f32, uint32_t fc2_f32, uint32_t div_f32,
                     uint32_t p68, uint32_t p72)
{
    uint8_t *ctx = (uint8_t *)fn_01e19a8e(1u, 76u);
    if (ctx == NULL) {
        return 7u;
    }

    uint32_t len = fn_01e2bd22(fn_01e2ad0c(fs_f32, fn_01e26f3e(fs_f32)));
    *(uint32_t *)(void *)(ctx + 52u) = len;
    void *buf = fn_01e15c04(len << 2);
    *(void **)(void *)(ctx + 44u) = buf;
    if (buf == NULL) {
        fn_01e15bd4(ctx);
        return 7u;
    }

    int32_t order = fn_01e2b57c(fn_01e2b95c(fs_f32, F32_0P5));
    void *f0 = fn_01e19b42(order, fc0_f32, fs_f32);
    *(void **)(void *)(ctx + 4u) = f0;
    if (f0 == NULL) {
        fn_01e15bd4(buf);
        fn_01e15bd4(ctx);
        return 7u;
    }
    void *f1 = fn_01e19b42(order, fc1_f32, fs_f32);
    *(void **)(void *)(ctx + 8u) = f1;
    if (f1 == NULL) {
        fn_01e16cfa(f0);
        fn_01e15bd4(buf);
        fn_01e15bd4(ctx);
        return 7u;
    }
    void *f2 = fn_01e19b42(order, fc2_f32, fs_f32);
    *(void **)(void *)(ctx + 12u) = f2;
    if (f2 == NULL) {
        fn_01e16cfa(f0);
        fn_01e16cfa(f1);
        fn_01e15bd4(buf);
        fn_01e15bd4(ctx);
        return 7u;
    }

    *(uint32_t *)(void *)(ctx + 0u) = fs_f32;
    *(uint32_t *)(void *)(ctx + 68u) = p68;
    *(uint32_t *)(void *)(ctx + 72u) = p72;
    int32_t dly = fn_01e2b57c(
        fn_01e2ad0c(fn_01e2b95c(fn_01e2b3c2(fs_f32, div_f32), F32_0P5),
                    F32_NEG1P0));
    *(uint16_t *)(void *)(ctx + 36u) = (uint16_t)dly;
    *(uint16_t *)(void *)(ctx + 38u) = (uint16_t)dly;
    *out = ctx;
    return 0u;
}

/* sub_01e1af74 (10_text1_tu00.S:48572) — allocate HRM ring stats buffer */
void *fn_01e1af74(uint32_t cap)
{
    uint8_t *ctx = (uint8_t *)fn_01e19a8e(1u, 44u);
    if (ctx == NULL) {
        return NULL;
    }
    void *arr = fn_01e19a8e(cap, 4u);
    *(void **)(void *)(ctx + 4u) = arr;
    if (arr == NULL) {
        fn_01e15bd4(ctx);
        return NULL;
    }
    *(uint32_t *)(void *)(ctx + 36u) = cap;
    *(uint32_t *)(void *)(ctx + 8u) = F32_NEG1P0;
    *(uint32_t *)(void *)(ctx + 12u) = F32_NEG1P0;
    return ctx;
}

/* sub_01e1afaa (10_text1_tu00.S:48603, absorbing C59 fn_01e1b3fc) — HRM start */
uint32_t fn_01e1afaa(void *dev, uint32_t *flags_io)
{
    if ((*flags_io & 8u) == 0u) {
        *flags_io = 0u;
        return 11u;
    }

    uint8_t *root = g_ram_3ab0;
    *(void **)(void *)(root + 180u) = dev;

    uint32_t fs_f32 = 0u;
    fn_01e0cc0c(dev, 2u, &fs_f32);
    if (fn_01e2b032(fs_f32, F32_10P0) < 0 ||
        fn_01e2aff2(fs_f32, F32_1024P0) > 0) {
        *flags_io = 0u;
        return 5u;
    }

    if (*(void **)(void *)(root + 188u) == NULL) {
        void *m = fn_01e15c04(624u);
        *(void **)(void *)(root + 188u) = m;
        if (m == NULL) {
            *flags_io = 0u;
            return 7u;
        }
    }

    uint8_t *hrm = *(uint8_t **)(void *)(root + 184u);
    if (hrm != NULL) {
        fn_01e182dc(*(void **)(void *)(hrm + 252u));
        fn_01e182ec(*(void **)(void *)(hrm + 256u));
        fn_01e16d20(*(void **)(void *)(hrm + 116u));
        hrm = *(uint8_t **)(void *)(root + 184u);
        if (hrm[249] != 0u) {
            fn_01e16d9c(*(void **)(void *)(hrm + 216u));
            fn_01e16de0();
            hrm = *(uint8_t **)(void *)(root + 184u);
            if (*(void **)(void *)(hrm + 220u) != NULL) {
                fn_01e16cfa(*(void **)(void *)(hrm + 220u));
                hrm = *(uint8_t **)(void *)(root + 184u);
            }
        }
    } else {
        hrm = (uint8_t *)fn_01e15c04(260u);
        *(uint8_t **)(void *)(root + 184u) = hrm;
        if (hrm == NULL) {
            fn_01e15bd4(*(void **)(void *)(root + 188u));
            *(void **)(void *)(root + 188u) = NULL;
            *flags_io = 0u;
            return 7u;
        }
    }

    rom_memset(hrm, 0, 260u);
    uint8_t *dev_cfg = *(uint8_t **)(void *)((uint8_t *)dev + 12u);
    hrm = *(uint8_t **)(void *)(root + 184u);
    uint8_t mode48 = dev_cfg[48];
    hrm[251] = mode48;
    hrm[239] = dev_cfg[30];

    uint8_t *rs_cfg = *(uint8_t **)(void *)(dev_cfg + 8u);
    int did_rs = 0;
    if (rs_cfg != NULL) {
        uint32_t target_fs = *(uint32_t *)(void *)(rs_cfg + 12u);
        if (fn_01e2b032(target_fs, F32_25P0) >= 0 &&
            fn_01e2b092(target_fs, fs_f32) >= 1) {
            int32_t cmp50 = fn_01e2b08e(target_fs, F32_50P0);
            uint32_t out_fs = (mode48 != 0u && cmp50 < 0) ? F32_50P0 : target_fs;
            if (fn_01e1a18a(hrm + 116u, ro_01e3798f, fs_f32, out_fs,
                            *(uint32_t *)(void *)rs_cfg, 1u, 3u, 2u, 2u,
                            F32_3P0) == 0u) {
                fs_f32 = out_fs;
            }
            did_rs = 1;
        }
    }
    if (!did_rs) {
        uint32_t out_fs = (mode48 != 0u) ? F32_50P0 : F32_25P0;
        if (fn_01e2b08e(fs_f32, out_fs) < 0) {
            if (fn_01e1a18a(hrm + 116u, ro_01e37994, fs_f32, out_fs,
                            4u, 1u, 3u, 2u, 2u, F32_3P0) == 0u) {
                fs_f32 = out_fs;
            }
        }
    }

    uint32_t acc_fs = 0u;
    fn_01e0cc0c(*(void **)(void *)(root + 336u), 2u, &acc_fs);
    if (fn_01e2b092(acc_fs, F32_ZERO) >= 1 &&
        (*(uint8_t **)(void *)(root + 184u))[251] == 0u) {
        uint32_t diff = fn_01e2703a(fn_01e2baa6(acc_fs, fs_f32));
        uint32_t cap = fn_01e2bd22(fn_01e2b95c(fs_f32, F32_1P2));
        if (fn_01e2b092(diff, F32_1P5) >= 1) {
            uint32_t cfg_w[8];
            uint8_t *cfg = (uint8_t *)(void *)cfg_w;
            *(const char **)(void *)(cfg + 0u) = ro_01e37999;
            *(uint32_t *)(void *)(cfg + 4u) = acc_fs;
            *(uint32_t *)(void *)(cfg + 8u) = fs_f32;
            *(uint32_t *)(void *)(cfg + 12u) = F32_4P0;
            *(uint16_t *)(void *)(cfg + 16u) = 2u;
            *(uint32_t *)(void *)(cfg + 20u) = 4u;
            *(uint32_t *)(void *)(cfg + 24u) = 2u;
            cfg[28] = 0u;
            hrm = *(uint8_t **)(void *)(root + 184u);
            if (fn_01e1aa06(hrm + 216u, cap, cfg) == 0u) {
                uint32_t ok = fn_01e1aaf8(fs_f32);
                hrm = *(uint8_t **)(void *)(root + 184u);
                if (ok == 0u) {
                    /* Absorbed fn_01e1b3fc */
                    fn_01e16d9c(*(void **)(void *)(hrm + 216u));
                } else {
                    hrm[249] = 1u;
                    hrm[250] = cfg[28];
                    if (cfg[28] == 0u) {
                        int32_t ord = fn_01e2b57c(fn_01e2b95c(fs_f32, F32_0P25));
                        void *fir = fn_01e19b42(ord, F32_5P0, fs_f32);
                        *(void **)(void *)(*(uint8_t **)(void *)(root + 184u) + 220u) = fir;
                    }
                }
            }
        } else {
            hrm = *(uint8_t **)(void *)(root + 184u);
            if (fn_01e1aa06(hrm + 216u, cap, NULL) == 0u) {
                uint32_t ok = fn_01e1aaf8(fs_f32);
                hrm = *(uint8_t **)(void *)(root + 184u);
                if (ok == 0u) {
                    fn_01e16d9c(*(void **)(void *)(hrm + 216u));
                } else {
                    hrm[249] = 1u;
                    hrm[250] = 0u;
                }
            }
        }
    }

    uint8_t b67 = 0u;
    uint16_t h64 = 0u;
    void *d0 = *(void **)(void *)(root + 180u);
    void *buf624 = *(void **)(void *)(root + 188u);
    fn_01e0cc0c(d0, 0u, &b67);
    fn_01e0cc0c(d0, 1u, &h64);

    hrm = *(uint8_t **)(void *)(root + 184u);
    hrm[188] = 4u;
    hrm[189] = 0u;
    *(void **)(void *)(hrm + 184u) = buf624;
    *(uint32_t *)(void *)(hrm + 124u) = fs_f32;

    int32_t fs_round = fn_01e27166(fs_f32);
    hrm = *(uint8_t **)(void *)(root + 184u);
    *(uint16_t *)(void *)(hrm + 192u) = (uint16_t)fs_round;
    hrm[194] = 40u;
    hrm[195] = 180u;
    hrm[196] = 20u;
    *(uint32_t *)(void *)(hrm + 136u) = F32_6P6667;
    hrm[234] = 10u;
    *(uint32_t *)(void *)(hrm + 164u) = F32_0P02;
    *(uint16_t *)(void *)(hrm + 236u) = h64;
    hrm[238] = b67;

    uint8_t m251 = hrm[251];
    if (m251 == 0u) {
        uint32_t v0 = (root[248] != 0u) ? 100u : 160u;
        fn_01e1ae8a(hrm + 36u, 0u, *(uint32_t *)(void *)(hrm + 124u), v0);
        uint32_t v1 = (root[248] != 0u) ? 30u : 50u;
        hrm = *(uint8_t **)(void *)(root + 184u);
        fn_01e1ae8a(hrm + 84u, 1u, *(uint32_t *)(void *)(hrm + 124u), v1);
        hrm = *(uint8_t **)(void *)(root + 184u);
        m251 = hrm[251];
    }

    *(uint32_t *)(void *)(hrm + 0u) = 0u;
    *(uint32_t *)(void *)(hrm + 4u) = 0u;
    *(uint32_t *)(void *)(hrm + 8u) = 0u;

    uint32_t fc1 = (m251 != 0u) ? F32_0P2 : F32_0P5;
    uint32_t fc2;
    uint32_t div_f;
    uint32_t p68;
    uint32_t p72;
    if (m251 != 0u) {
        fc2 = F32_3P0;
        div_f = F32_4P3;
        p68 = 1131350840u;
        p72 = 1157713779u;
    } else {
        fc2 = (root[248] != 0u) ? F32_1P6 : F32_2P5;
        div_f = F32_3P0;
        p68 = F32_300P0;
        p72 = F32_1500P0;
    }

    if (fn_01e1aeb4((void **)(void *)(hrm + 252u), fs_f32, F32_3P0, fc1, fc2,
                    div_f, p68, p72) == 0u) {
        void *st = fn_01e1af74(8u);
        *(void **)(void *)(*(uint8_t **)(void *)(root + 184u) + 256u) = st;
    }

    uint32_t a0 = (root[248] != 0u) ? 40u : 50u;
    uint32_t a1 = (root[248] != 0u) ? 80u : 110u;
    void *obj12 = fn_01e17e12(a0, a1);
    hrm = *(uint8_t **)(void *)(root + 184u);
    *(void **)(void *)(hrm + 12u) = obj12;
    *(const void **)(void *)(hrm + 212u) = ro_01e3965c;
    *(void (**)(void))(void *)(hrm + 204u) = fn_01e0c874;
    *(void (**)(void))(void *)(hrm + 200u) = fn_01e0d54e;
    *(void (**)(void))(void *)(hrm + 208u) = fn_01e08916;

    uint32_t old_flags = *flags_io;
    fn_01e081b2(dev, fn_01e2b57c(*(uint32_t *)(void *)(hrm + 124u)));
    hrm = *(uint8_t **)(void *)(root + 184u);
    uint32_t out_flags = (old_flags & 16u) | 8u;
    *(uint32_t *)(void *)(hrm + 120u) = out_flags;
    *flags_io = out_flags;
    return 0u;
}

/* sub_01e1b406 (10_text1_tu00.S:49017, absorbing C60 fn_01e1b9ec) — AGC init */
uint32_t fn_01e1b406(void *dev)
{
    uint8_t *agc = g_ram_46f0;
    uint8_t saved_cur_mask = agc[146];
    uint16_t old_cur0 = 0u, old_cur1 = 0u, old_cur2 = 0u;
    if (saved_cur_mask != 0u) {
        old_cur0 = *(uint16_t *)(void *)(agc + 102u);
        old_cur1 = *(uint16_t *)(void *)(agc + 104u);
        old_cur2 = *(uint16_t *)(void *)(agc + 106u);
    }

    uint8_t saved_dac_mask = agc[147];
    uint16_t old_dac0 = 0u, old_dac2 = 0u, old_dac1 = 0u;
    if (saved_dac_mask != 0u) {
        old_dac0 = *(uint16_t *)(void *)(agc + 70u);
        old_dac2 = *(uint16_t *)(void *)(agc + 72u);
        old_dac1 = *(uint16_t *)(void *)(agc + 74u);
    }
    uint8_t old_reinit = agc[158];

    rom_memset(agc, 0, 200u);
    *(void **)(void *)(agc + 0u) = dev;
    uint8_t *d = (uint8_t *)dev;
    uint8_t *d0 = *(uint8_t **)(void *)(d + 0u);
    uint8_t *d12 = *(uint8_t **)(void *)(d + 12u);
    *(uint32_t *)(void *)(agc + 176u) = *(uint32_t *)(void *)(d0 + 24u);
    *(uint32_t *)(void *)(agc + 180u) = *(uint32_t *)(void *)(d12 + 36u);
    agc[197] = d0[33];

    fn_01e0cc0c(dev, 2u, agc + 4u);
    *(uint32_t *)(void *)(agc + 8u) = *(uint32_t *)(void *)(agc + 4u);
    fn_01e0cc0c(dev, 49u, agc + 12u);

    if (agc[197] == 0u) {
        uint32_t bf_i = fn_01e2b602(
            fn_01e2b57c(*(uint32_t *)(void *)(agc + 12u)));
        if (fn_01e2b092(bf_i, *(uint32_t *)(void *)(agc + 8u)) >= 1) {
            agc[195] = 1u;
        }
    }

    if (fn_01e2b57c(*(uint32_t *)(void *)(agc + 4u)) == 0) {
        return 5u;
    }

    uint8_t *cal = g_ram_3cb0;
    if (fn_01e0cc0c(dev, 39u, cal + 92u) != 0u) {
        rom_memset(cal + 84u, 0, 12u);
    } else if (cal[94] == 0u) {
        if (cal[92] == 0u) {
            rom_memset(cal + 84u, 0, 12u);
        } else {
            const char *s0 = *(const char **)(void *)(cal + 84u);
            const char *s1 = *(const char **)(void *)(*(uint8_t **)(void *)(d + 4u) + 36u);
            if (rom_strcmp(s0, s1) == 0) {
                uint32_t ratio = *(uint32_t *)(void *)(cal + 88u);
                if (fn_01e2b092(fn_01e2703a(fn_01e2ad0c(ratio, F32_NEG1P0)),
                                F32_0P005) >= 1) {
                    if (cal[93] != 0u) {
                        uint32_t scaled = fn_01e2b95c(
                            *(uint32_t *)(void *)(agc + 4u), ratio);
                        fn_01e0cc0c(dev, 40u, &scaled);
                        *(uint32_t *)(void *)(agc + 8u) = scaled;
                    } else {
                        /* Absorbed fn_01e1b9ec */
                        uint32_t scaled = fn_01e2b95c(
                            ratio, *(uint32_t *)(void *)(agc + 4u));
                        *(uint32_t *)(void *)(agc + 4u) = scaled;
                        *(uint32_t *)(void *)(agc + 8u) = scaled;
                        fn_01e0cc0c(dev, 3u, agc + 4u);
                    }
                }
            } else {
                cal[94] = 0u;
            }
        }
    }

    fn_01e0cc0c(dev, 7u, agc + 84u);
    fn_01e0cc0c(dev, 8u, agc + 88u);
    agc[142] = 7u;
    fn_01e0cc0c(dev, 38u, agc + 142u);
    if (fn_01e0cc0c(dev, 34u, agc + 92u) != 0u) {
        *(uint16_t *)(void *)(agc + 92u) = 1u;
    } else if (*(uint16_t *)(void *)(agc + 92u) >= 2u) {
        uint16_t wm = 1u;
        fn_01e0cc0c(dev, 35u, &wm);
    }

    d12 = *(uint8_t **)(void *)(d + 12u);
    uint8_t active = d12[30];
    uint8_t wear_ch = d12[31];
    agc[141] = active;
    agc[132] = wear_ch;
    if ((wear_ch & active) == 0u || wear_ch > 4u ||
        (((1u << wear_ch) & 22u) == 0u)) {
        agc[132] = 1u;
        agc[141] = 1u;
    }

    agc[134] = d12[32];
    agc[133] = d12[32];

    uint16_t max_cur = 0u;
    fn_01e0cc0c(dev, 11u, &max_cur);
    *(uint16_t *)(void *)(agc + 112u) = max_cur;
    fn_01e0cc0c(dev, 13u, agc + 160u);
    fn_01e0cc0c(dev, 16u, agc + 76u);

    d12 = *(uint8_t **)(void *)(d + 12u);
    uint8_t *p20 = *(uint8_t **)(void *)(d12 + 20u);
    if (p20 == NULL || p20[0] <= 4u) {
        agc[151] = d12[28];
    }
    uint8_t wthr = d12[29];
    agc[162] = wthr;

    uint32_t neg_min = (uint32_t)(*(int32_t *)(void *)(agc + 88u)) >> 31;
    agc[135] = (uint8_t)((neg_min & 10u) + 60u);
    agc[139] = (uint8_t)((neg_min & 3u) + 95u);

    uint32_t pct1 = (d12[26] != 0u) ? d12[26] : 60u;
    uint32_t pct2 = d12[27];
    if (pct2 == 0u) {
        uint32_t stype = *(uint32_t *)(void *)(agc + 180u);
        if (stype == 4u || stype == 2u) {
            pct2 = 30u;
        }
    }

    uint32_t ic1 = ((uint32_t)max_cur * pct1) / 100u;
    agc[137] = (uint8_t)ic1;
    uint32_t ic1_f = fn_01e2b3c2(fn_01e2b602((int32_t)ic1), F32_100P0);
    uint32_t sc2 = (pct2 != 0u)
                       ? fn_01e2b3c2(fn_01e2b602((int32_t)pct2), F32_100P0)
                       : F32_0P6;
    uint32_t ic2 = fn_01e2bd22(fn_01e2b95c(ic1_f, sc2));
    agc[138] = (uint8_t)ic2;
    agc[136] = (uint8_t)ic1;
    uint8_t b_ic1 = (uint8_t)ic1;
    if (b_ic1 == 0u) {
        b_ic1 = 1u;
        agc[137] = 1u;
    }
    if (ic2 == 0u) {
        ic2 = 1u;
        agc[138] = 1u;
    }
    uint8_t b_ic0 = (uint8_t)ic1;
    if (b_ic0 == 0u) {
        b_ic0 = 1u;
        agc[136] = 1u;
    }

    if (wthr == 0u) {
        uint32_t stype = *(uint32_t *)(void *)(agc + 180u);
        agc[162] = (stype == 2u || stype == 4u) ? 20u : 10u;
    }

    if (agc[197] == 0u && agc[132] == 4u && agc[151] != 0u &&
        agc[141] != 4u && (agc[141] & 4u) != 0u) {
        agc[149] = 1u;
        agc[134] = (uint8_t)(agc[141] ^ 4u);
    }

    if (agc[197] != 0u) {
        agc[146] = 0u;
        agc[147] = 0u;
        uint16_t half = max_cur >> 1;
        *(uint16_t *)(void *)(agc + 96u) = half;
        *(uint16_t *)(void *)(agc + 98u) = half;
        *(uint16_t *)(void *)(agc + 100u) = half;
        if (agc[160] != 0u) {
            *(uint16_t *)(void *)(agc + 64u) = 0u;
            *(uint16_t *)(void *)(agc + 66u) = 0u;
            *(uint16_t *)(void *)(agc + 68u) = 0u;
            uint16_t z[3] = { 0u, 0u, 0u };
            fn_01e0cc0c(dev, 14u, z);
        }
        agc[155] = 1u;
        agc[156] = 1u;
        agc[157] = 1u;
    } else if (agc[160] != 0u) {
        agc[158] = old_reinit;
        if (saved_cur_mask == 0u) {
            *(uint16_t *)(void *)(agc + 98u) = b_ic1;
            *(uint16_t *)(void *)(agc + 100u) = (uint16_t)ic2;
            *(uint16_t *)(void *)(agc + 96u) = b_ic0;
        } else {
            uint16_t c1 = ((saved_cur_mask & 2u) != 0u)
                              ? (*(uint16_t *)(void *)(agc + 104u) = old_cur1)
                              : b_ic1;
            uint16_t c2 = ((saved_cur_mask & 4u) != 0u)
                              ? (*(uint16_t *)(void *)(agc + 106u) = old_cur2)
                              : (uint16_t)ic2;
            uint16_t c0 = ((saved_cur_mask & 1u) != 0u)
                              ? (*(uint16_t *)(void *)(agc + 102u) = old_cur0)
                              : b_ic0;
            *(uint16_t *)(void *)(agc + 98u) = c1;
            *(uint16_t *)(void *)(agc + 100u) = c2;
            *(uint16_t *)(void *)(agc + 96u) = c0;
            agc[146] = saved_cur_mask;
        }

        uint16_t half_dac = *(uint16_t *)(void *)(agc + 76u) >> 1;
        uint16_t d1, d2, d0v;
        if (saved_dac_mask != 0u) {
            if ((saved_dac_mask & 2u) != 0u) {
                *(uint16_t *)(void *)(agc + 74u) = old_dac1;
            }
            if ((saved_dac_mask & 4u) != 0u) {
                *(uint16_t *)(void *)(agc + 72u) = old_dac2;
            }
            if ((saved_dac_mask & 1u) != 0u) {
                *(uint16_t *)(void *)(agc + 70u) = old_dac0;
            }
            uint8_t irf = agc[149];
            d1 = (irf != 0u) ? 0u : (((saved_dac_mask & 2u) != 0u) ? old_dac1 : half_dac);
            d2 = ((saved_dac_mask & 4u) != 0u) ? old_dac2 : half_dac;
            d0v = (irf != 0u) ? 0u : (((saved_dac_mask & 1u) != 0u) ? old_dac0 : half_dac);
            *(uint16_t *)(void *)(agc + 68u) = d1;
            *(uint16_t *)(void *)(agc + 66u) = d2;
            *(uint16_t *)(void *)(agc + 64u) = d0v;
            agc[147] = saved_dac_mask;
        } else {
            d1 = (agc[149] != 0u) ? 0u : half_dac;
            d2 = half_dac;
            d0v = d1;
            *(uint16_t *)(void *)(agc + 68u) = d1;
            *(uint16_t *)(void *)(agc + 66u) = d2;
            *(uint16_t *)(void *)(agc + 64u) = d0v;
        }

        uint8_t am = agc[141];
        uint8_t em = agc[142];
        uint16_t dac_out[3];
        dac_out[0] = ((am & 2u) != 0u && (em & 2u) != 0u) ? d1 : 0u;
        dac_out[1] = ((am & 4u) != 0u && (em & 4u) != 0u) ? d2 : 0u;
        dac_out[2] = ((am & 1u) != 0u && (em & 1u) != 0u) ? d0v : 0u;
        *(uint16_t *)(void *)(agc + 68u) = dac_out[0];
        *(uint16_t *)(void *)(agc + 66u) = dac_out[1];
        *(uint16_t *)(void *)(agc + 64u) = dac_out[2];
        fn_01e0cc0c(dev, 14u, dac_out);
        agc[155] = 0u;
        agc[156] = 0u;
        agc[157] = 0u;
    } else {
        uint16_t half = max_cur >> 1;
        if (saved_cur_mask == 0u) {
            *(uint16_t *)(void *)(agc + 98u) = half;
            *(uint16_t *)(void *)(agc + 100u) = half;
            *(uint16_t *)(void *)(agc + 96u) = half;
        } else {
            uint16_t c1 = ((saved_cur_mask & 2u) != 0u)
                              ? (*(uint16_t *)(void *)(agc + 104u) = old_cur1)
                              : half;
            uint16_t c2 = ((saved_cur_mask & 4u) != 0u)
                              ? (*(uint16_t *)(void *)(agc + 106u) = old_cur2)
                              : half;
            uint16_t c0 = ((saved_cur_mask & 1u) != 0u)
                              ? (*(uint16_t *)(void *)(agc + 102u) = old_cur0)
                              : half;
            *(uint16_t *)(void *)(agc + 98u) = c1;
            *(uint16_t *)(void *)(agc + 100u) = c2;
            *(uint16_t *)(void *)(agc + 96u) = c0;
            agc[146] = saved_cur_mask;
        }
        agc[155] = 1u;
        agc[156] = 1u;
        agc[157] = 1u;
    }

    uint16_t c0, c1, c2;
    if (agc[149] != 0u) {
        *(uint32_t *)(void *)(agc + 96u) = 0u;
        c0 = 0u;
        c1 = 0u;
    } else {
        c0 = *(uint16_t *)(void *)(agc + 96u);
        c1 = *(uint16_t *)(void *)(agc + 98u);
    }
    uint8_t am = agc[141];
    if ((am & 2u) == 0u) {
        c1 = 0u;
    }
    c2 = ((am & 4u) != 0u) ? *(uint16_t *)(void *)(agc + 100u) : 0u;
    if ((am & 1u) == 0u) {
        c0 = 0u;
    }
    *(uint16_t *)(void *)(agc + 98u) = c1;
    *(uint16_t *)(void *)(agc + 100u) = c2;
    *(uint16_t *)(void *)(agc + 96u) = c0;

    uint16_t cur_out[3] = { c1, c2, c0 };
    fn_01e0cc0c(dev, 10u, cur_out);

    int32_t off[3] = { 0, 0, 0 };
    fn_01e0cc0c(dev, 17u, off);
    *(int32_t *)(void *)(agc + 60u) = off[0];
    *(int32_t *)(void *)(agc + 56u) = off[1];
    *(int32_t *)(void *)(agc + 52u) = off[2];

    if (*(uint32_t *)(void *)(*(uint8_t **)(void *)(d + 4u) + 44u) == 6u) {
        uint8_t one = 1u;
        fn_01e0cc0c(dev, 37u, &one);
    }
    if (agc[151] == 0u) {
        g_ram_3ab0[192] = 1u;
        agc[148] = 1u;
    }

    fn_01e0cc0c(dev, 18u, agc + 194u);
    if (agc[194] != 0u) {
        fn_01e0cc0c(dev, 19u, agc + 192u);
        fn_01e0cc0c(dev, 20u, agc + 193u);
    }
    agc_maybe_boost_fs(agc, dev);
    return 0u;
}

/* sub_01e1ba04 (10_text1_tu00.S:49628) — dispatch stop/start to algo table */
void fn_01e1ba04(void *dev, uint32_t mask)
{
    if (dev == NULL || mask == 0u) {
        return;
    }
    int32_t total = *(int32_t *)(void *)(g_ram_3ab0 + 332u);
    if (total < 1) {
        return;
    }

    uint8_t *d = (uint8_t *)dev;
    uint8_t **desc_tbl = (uint8_t **)(void *)g_ram_4380;
    uint32_t *state_tbl = (uint32_t *)(void *)g_ram_4400;
    int32_t seen = 0;

    for (int32_t i = 0; i < total; i++) {
        uint8_t *desc = desc_tbl[i];
        if (desc == NULL) {
            continue;
        }
        seen++;
        if (seen > total) {
            break;
        }
        uint32_t bit = 1u << *(uint32_t *)(void *)(d + 28u);
        if ((bit & *(uint32_t *)(void *)(desc + 32u)) == 0u) {
            continue;
        }
        uint32_t active = state_tbl[i] & mask;
        if (active == 0u) {
            continue;
        }

        typedef uint32_t (*algo_op_t)(void *, uint32_t *);
        algo_op_t stop_fn = *(algo_op_t *)(void *)(desc + 8u);
        if (stop_fn != NULL && stop_fn(dev, &active) == 0u) {
            *(uint32_t *)(void *)(d + 20u) ^= active;
            state_tbl[i] ^= active;
        }
        desc = desc_tbl[i];
        algo_op_t start_fn = *(algo_op_t *)(void *)(desc + 0u);
        if (start_fn != NULL && start_fn(dev, &active) == 0u) {
            *(uint32_t *)(void *)(d + 20u) |= active;
            state_tbl[i] |= active;
        }
        total = *(int32_t *)(void *)(g_ram_3ab0 + 332u);
    }
}

/* sub_01e1baa6 (10_text1_tu00.S:49702) — reset AGC LED currents & DACs */
void fn_01e1baa6(void *dev, uint32_t mode, uint32_t reset_ch2)
{
    uint8_t *agc = g_ram_46f0;
    if (agc[161] != 0u) {
        uint16_t wm = 1u;
        fn_01e0cc0c(dev, 35u, &wm);
        agc[161] = 0u;
    }

    if (agc[149] != 0u && mode == 1u) {
        *(uint32_t *)(void *)(agc + 96u) = 0u;
        uint16_t c2;
        if (reset_ch2 != 0u) {
            if ((agc[146] & 4u) != 0u) {
                c2 = *(uint16_t *)(void *)(agc + 106u);
            } else if (agc[160] != 0u) {
                c2 = agc[138];
            } else {
                c2 = *(uint16_t *)(void *)(agc + 112u) >> 1;
            }
            *(uint16_t *)(void *)(agc + 100u) = c2;
        } else {
            c2 = *(uint16_t *)(void *)(agc + 100u);
        }
        agc[134] = (uint8_t)(agc[141] ^ 4u);
        uint16_t cur[3] = { 0u, c2, 0u };
        fn_01e0cc0c(dev, 10u, cur);

        if (agc[160] != 0u) {
            *(uint16_t *)(void *)(agc + 64u) = 0u;
            *(uint16_t *)(void *)(agc + 68u) = 0u;
            uint16_t d2;
            if (reset_ch2 != 0u) {
                if ((agc[142] & 4u) == 0u) {
                    d2 = 0u;
                } else if (agc[147] != 0u) {
                    d2 = *(uint16_t *)(void *)(agc + 72u);
                } else {
                    d2 = *(uint16_t *)(void *)(agc + 76u) >> 1;
                }
                *(uint16_t *)(void *)(agc + 66u) = d2;
            } else {
                d2 = *(uint16_t *)(void *)(agc + 66u);
            }
            uint16_t dac[3] = { 0u, d2, 0u };
            fn_01e0cc0c(dev, 14u, dac);
            int32_t off[3] = { 0, 0, 0 };
            fn_01e0cc0c(dev, 17u, off);
            *(int32_t *)(void *)(agc + 60u) = off[0];
            *(int32_t *)(void *)(agc + 56u) = off[1];
            *(int32_t *)(void *)(agc + 52u) = off[2];
        }
    } else {
        uint8_t am = agc[141];
        uint16_t c1 = 0u;
        if ((am & 2u) != 0u) {
            if ((agc[146] & 2u) != 0u) {
                c1 = *(uint16_t *)(void *)(agc + 104u);
            } else if (agc[160] != 0u) {
                c1 = agc[137];
            } else {
                c1 = *(uint16_t *)(void *)(agc + 112u) >> 1;
            }
        }
        *(uint16_t *)(void *)(agc + 98u) = c1;

        if (reset_ch2 != 0u) {
            uint16_t c2 = 0u;
            if ((am & 4u) != 0u) {
                if ((agc[146] & 4u) != 0u) {
                    c2 = *(uint16_t *)(void *)(agc + 106u);
                } else if (agc[160] != 0u) {
                    c2 = agc[138];
                } else {
                    c2 = *(uint16_t *)(void *)(agc + 112u) >> 1;
                }
            }
            *(uint16_t *)(void *)(agc + 100u) = c2;
        }

        uint16_t c0 = 0u;
        if ((am & 1u) != 0u) {
            if ((agc[146] & 1u) != 0u) {
                c0 = *(uint16_t *)(void *)(agc + 102u);
            } else if (agc[160] != 0u) {
                c0 = agc[136];
            } else {
                c0 = *(uint16_t *)(void *)(agc + 112u) >> 1;
            }
        }
        *(uint16_t *)(void *)(agc + 96u) = c0;
        agc[134] = agc[133];

        uint16_t cur[3] = { c1, *(uint16_t *)(void *)(agc + 100u), c0 };
        fn_01e0cc0c(dev, 10u, cur);

        if (agc[160] != 0u) {
            uint8_t sdm = agc[147];
            uint8_t a = agc[141];
            uint8_t e = agc[142];
            uint16_t half = *(uint16_t *)(void *)(agc + 76u) >> 1;
            uint16_t d1 = ((a & 2u) != 0u && (e & 2u) != 0u)
                              ? ((sdm != 0u) ? *(uint16_t *)(void *)(agc + 74u) : half)
                              : 0u;
            uint16_t d0 = ((a & 1u) != 0u && (e & 1u) != 0u)
                              ? ((sdm != 0u) ? *(uint16_t *)(void *)(agc + 70u) : half)
                              : 0u;
            uint16_t d2;
            if (reset_ch2 == 0u) {
                d2 = *(uint16_t *)(void *)(agc + 66u);
            } else {
                d2 = ((a & 4u) != 0u && (e & 4u) != 0u)
                         ? ((sdm != 0u) ? *(uint16_t *)(void *)(agc + 72u) : half)
                         : 0u;
                *(uint16_t *)(void *)(agc + 66u) = d2;
            }
            *(uint16_t *)(void *)(agc + 68u) = d1;
            *(uint16_t *)(void *)(agc + 64u) = d0;
            uint16_t dac[3] = { d1, d2, d0 };
            fn_01e0cc0c(dev, 14u, dac);
            int32_t off[3] = { 0, 0, 0 };
            fn_01e0cc0c(dev, 17u, off);
            *(int32_t *)(void *)(agc + 60u) = off[0];
            *(int32_t *)(void *)(agc + 56u) = off[1];
            *(int32_t *)(void *)(agc + 52u) = off[2];
        }
    }

    agc[159] = 0u;
    agc[150] = 0u;
    agc[145] = 0u;
    agc[144] = 0u;
    agc[143] = 0u;
    agc[114] = 0u;
    agc[116] = 0u;
    agc[115] = 0u;
    agc[110] = 0u;
    *(uint16_t *)(void *)(agc + 108u) = 0u;
    rom_memset(agc + 16u, 0, 36u);
    if (agc[160] != 0u) {
        *(uint16_t *)(void *)(agc + 156u) = 0u;
        *(uint32_t *)(void *)(agc + 152u) = 0u;
    }
    *(uint32_t *)(void *)(agc + 120u) = 0u;
    agc[140] = 0u;
    agc[148] = 0u;
}

/* sub_01e1bd5c (10_text1_tu00.S:49975, absorbing C61 fn_01e1bdd4) — AGC evt */
void fn_01e1bd5c(uint32_t ev)
{
    uint8_t *agc = g_ram_46f0;
    if (ev == 4u) {
        /* Absorbed fn_01e1bdd4 */
        agc[174] = 0u;
        return;
    }
    if (ev == 1u) {
        int8_t c = (int8_t)agc[174];
        if (c >= 0) {
            return;
        }
        agc[174] = (uint8_t)(c + 1);
    } else if (ev != 5u) {
        return;
    }

    void *dev = *(void **)(void *)(agc + 0u);
    fn_01e1ba04(dev, 32u);
    fn_01e1baa6(*(void **)(void *)(agc + 0u), 0u, 1u);
    if (agc[195] != 0u && agc[196] == 0u) {
        agc[196] = 1u;
        *(uint32_t *)(void *)(agc + 4u) = *(uint32_t *)(void *)(agc + 12u);
        fn_01e0cc0c(*(void **)(void *)(agc + 0u), 40u, agc + 4u);
        fn_01e0cc0c(*(void **)(void *)(agc + 0u), 2u, agc + 4u);
    }
}

/* sub_01e1be66 (10_text1_tu00.S:50138) — feed 3-axis ACC sample into 8 rings */
void fn_01e1be66(const void *xyz)
{
    uint8_t *slots = g_ram_3570;
    for (uint32_t i = 0u; i < 8u; i++) {
        uint8_t *s = slots + i * 28u;
        if (s[24] == 0u || *(void **)(void *)s == NULL) {
            continue;
        }
        uint8_t *rs = *(uint8_t **)(void *)(s + 20u);
        if (rs != NULL) {
            uint32_t n_out = 0u;
            fn_01e16fce(rs, 1u, xyz, 1u, &n_out);
            for (uint32_t j = 0u; j < n_out; j++) {
                const uint32_t *fp =
                    (const uint32_t *)(const void *)(*(const uint8_t *const *)(const void *)(rs + 72u) + j * 12u);
                int32_t iv[3];
                iv[0] = fn_01e2b57c(fp[0]);
                iv[1] = fn_01e2b57c(fp[1]);
                iv[2] = fn_01e2b57c(fp[2]);
                fn_01e1be24(s + 4u, iv);
            }
        } else {
            fn_01e1be24(s + 4u, xyz);
        }
    }
}

/* Per-channel AGC step descriptor for fn_01e1beec (ch0=0, ch1=1, ch2=2) */
typedef struct agc_ch_desc {
    uint8_t  bit;
    uint8_t  acc_off;
    uint8_t  acc_cnt_off;
    uint8_t  sat_cnt_off;
    uint8_t  dir_off;
    uint8_t  cur_off;
    uint8_t  dac_off;
    uint8_t  dac_ofs_off;
    uint8_t  fine_off;
    uint8_t  use_cur_off;
    uint8_t  sat_strict_gt;
    uint8_t  wear_strict_gt;
    uint8_t  is_ir;
} agc_ch_desc_t;

static const agc_ch_desc_t s_agc_ch[3] = {
    { 1u, 16u, 114u, 108u, 143u,  96u, 64u, 52u, 152u, 155u, 0u, 0u, 0u },
    { 2u, 28u, 115u, 109u, 144u,  98u, 68u, 60u, 154u, 157u, 1u, 0u, 0u },
    { 4u, 40u, 116u, 110u, 145u, 100u, 66u, 56u, 153u, 156u, 0u, 1u, 1u },
};

/* Returns 1 if caller should jump directly to post-channel lock/output check (.L_01e1d212) */
static int agc_process_channel(uint8_t *agc, void *dev, uint32_t batch,
                               const agc_ch_desc_t *c,
                               uint32_t *cur_dirty, uint32_t *dac_dirty)
{
    if ((agc[141] & c->bit) == 0u || (agc[134] & c->bit) != 0u) {
        return 0;
    }

    uint8_t cnt = (uint8_t)(agc[c->acc_cnt_off] + batch);
    agc[c->acc_cnt_off] = cnt;
    if (cnt == 0u) {
        return 0;
    }

    int32_t *acc = (int32_t *)(void *)(agc + c->acc_off);
    int32_t sum_led = acc[0];
    int32_t sum_led2 = acc[1];
    int32_t sum_amb = acc[2];
    acc[0] = 0;
    acc[1] = 0;
    acc[2] = 0;
    agc[c->acc_cnt_off] = 0u;

    int32_t avg_amb = sum_amb / (int32_t)(uint32_t)cnt;
    int32_t avg_led = sum_led / (int32_t)(uint32_t)cnt;
    uint8_t locked = agc[140];
    uint8_t agc_en = agc[142] & c->bit;
    int32_t adc_min = *(int32_t *)(void *)(agc + 88u);
    int32_t adc_max = *(int32_t *)(void *)(agc + 84u);

    if ((locked & c->bit) == 0u && agc_en != 0u) {
        uint8_t dir = agc[c->dir_off];
        if (dir == 0u) {
            int32_t step = (adc_max - adc_min) / 100;
            int32_t tp = (int32_t)(uint32_t)agc[135];
            if (avg_led < adc_min + (tp - 5) * step) {
                dir = 1u;
            } else if (avg_led > adc_min + (tp + 5) * step) {
                dir = 255u;
            } else {
                locked |= c->bit;
                agc[140] = locked;
                dir = 0u;
            }
            agc[c->dir_off] = dir;
        }

        if (dir == 1u || dir == 255u) {
            int32_t step = (adc_max - adc_min) / 100;
            int32_t tgt = adc_min + step * (int32_t)(uint32_t)agc[135];
            int hit_target = (dir == 1u) ? (avg_led >= tgt) : (avg_led <= tgt);

            if (hit_target) {
                if (agc[c->fine_off] != 0u) {
                    agc[c->fine_off] = 0u;
                    agc[c->use_cur_off] = 0u;
                    agc[158] = 1u;
                }
                agc[140] = (uint8_t)(locked | c->bit);
                agc[c->dir_off] = 0u;
            } else if (agc[c->use_cur_off] != 0u) {
                uint16_t cur = *(uint16_t *)(void *)(agc + c->cur_off);
                if (dir == 1u) {
                    if (cur < *(uint16_t *)(void *)(agc + 112u)) {
                        *(uint16_t *)(void *)(agc + c->cur_off) = (uint16_t)(cur + 1u);
                        *cur_dirty = 1u;
                    } else {
                        if (agc[c->fine_off] != 0u) {
                            agc[c->fine_off] = 0u;
                            agc[c->use_cur_off] = 0u;
                            agc[158] = 1u;
                        }
                        agc[140] = (uint8_t)(locked | c->bit);
                        agc[c->dir_off] = 0u;
                    }
                } else {
                    if (cur >= 2u) {
                        *(uint16_t *)(void *)(agc + c->cur_off) = (uint16_t)(cur - 1u);
                        *cur_dirty = 1u;
                    } else {
                        if (agc[c->fine_off] != 0u) {
                            agc[c->fine_off] = 0u;
                            agc[c->use_cur_off] = 0u;
                            agc[158] = 1u;
                        }
                        agc[140] = (uint8_t)(locked | c->bit);
                        agc[c->dir_off] = 0u;
                    }
                }
            } else {
                uint16_t dac = *(uint16_t *)(void *)(agc + c->dac_off);
                if (dir == 1u) {
                    if (dac != 0u) {
                        *(uint16_t *)(void *)(agc + c->dac_off) = (uint16_t)(dac - 1u);
                        *dac_dirty = 1u;
                    } else {
                        uint16_t cur = *(uint16_t *)(void *)(agc + c->cur_off);
                        if (cur < *(uint16_t *)(void *)(agc + 112u) &&
                            agc_amb_lt_08max(avg_amb, adc_max)) {
                            agc[c->fine_off] = 1u;
                            agc[c->dir_off] = 1u;
                            *(uint16_t *)(void *)(agc + c->cur_off) = (uint16_t)(cur + 1u);
                            agc[c->use_cur_off] = 1u;
                            *cur_dirty = 1u;
                        } else {
                            agc[140] = (uint8_t)(locked | c->bit);
                            agc[c->dir_off] = 0u;
                        }
                    }
                } else {
                    if (dac < *(uint16_t *)(void *)(agc + 76u)) {
                        *(uint16_t *)(void *)(agc + c->dac_off) = (uint16_t)(dac + 1u);
                        *dac_dirty = 1u;
                    } else {
                        uint16_t cur = *(uint16_t *)(void *)(agc + c->cur_off);
                        if (cur >= 2u && agc_amb_lt_08max(avg_amb, adc_max)) {
                            agc[c->fine_off] = 1u;
                            agc[c->dir_off] = 255u;
                            *(uint16_t *)(void *)(agc + c->cur_off) = (uint16_t)(cur - 1u);
                            agc[c->use_cur_off] = 1u;
                            *cur_dirty = 1u;
                        } else {
                            agc[140] = (uint8_t)(locked | c->bit);
                            agc[c->dir_off] = 0u;
                        }
                    }
                }
            }
        }
    } else if (agc_en == 0u) {
        agc[c->sat_cnt_off] = 0u;
    } else {
        int32_t avg_led2 = sum_led2 / (int32_t)(uint32_t)cnt;
        int32_t step = (adc_max - adc_min) / 100;
        int32_t sat_p = (int32_t)(uint32_t)agc[139];

        if (avg_led2 > adc_min + step * sat_p &&
            (avg_led2 - avg_amb) > (int32_t)(uint32_t)agc[162] * step) {
            uint8_t sc = (uint8_t)(agc[c->sat_cnt_off] + batch);
            agc[c->sat_cnt_off] = sc;
            if ((uint32_t)sc >= agc_sat_thresh(agc, batch)) {
                uint16_t cur = *(uint16_t *)(void *)(agc + c->cur_off);
                uint16_t dac = *(uint16_t *)(void *)(agc + c->dac_off);
                int can_dec = (agc[160] != 0u)
                                  ? (cur > 1u || dac < *(uint16_t *)(void *)(agc + 76u))
                                  : (cur > 1u);
                if (can_dec) {
                    agc[c->sat_cnt_off] = 0u;
                    agc[c->dir_off] = 255u;
                    agc[140] = (uint8_t)(locked ^ c->bit);
                    agc_maybe_drop_fifo_wm(agc, dev, batch);
                    agc_maybe_boost_fs(agc, dev);
                }
            }
        } else {
            int32_t low_span = (100 - sat_p) * step;
            if (avg_amb < low_span && avg_led2 < adc_min + low_span) {
                uint8_t sc = (uint8_t)(agc[c->sat_cnt_off] + batch);
                agc[c->sat_cnt_off] = sc;
                uint32_t thr = agc_sat_thresh(agc, batch);
                int tripped = c->sat_strict_gt ? ((uint32_t)sc > thr)
                                               : ((uint32_t)sc >= thr);
                if (tripped) {
                    uint16_t cur = *(uint16_t *)(void *)(agc + c->cur_off);
                    uint16_t dac = *(uint16_t *)(void *)(agc + c->dac_off);
                    int can_inc = (agc[160] != 0u && dac != 0u) ||
                                  (cur < *(uint16_t *)(void *)(agc + 112u));
                    if (can_inc) {
                        agc[c->sat_cnt_off] = 0u;
                        agc[c->dir_off] = 1u;
                        agc[140] = (uint8_t)(locked ^ c->bit);
                        agc_maybe_drop_fifo_wm(agc, dev, batch);
                        agc_maybe_boost_fs(agc, dev);
                        if (c->is_ir && agc[149] != 0u) {
                            fn_01e1baa6(dev, 1u, 0u);
                            return 1;
                        }
                    }
                }
            } else {
                agc[c->sat_cnt_off] = 0u;
            }
        }
    }

    /* Wear detection on designated channel */
    if ((agc[132] & c->bit) == 0u || agc[151] == 0u) {
        return 0;
    }

    int32_t step = (adc_max - adc_min) / 100;
    int32_t wt = (int32_t)(uint32_t)agc[162];
    int32_t th0 = adc_min + step * wt;
    int32_t th1 = step * wt - *(int32_t *)(void *)(agc + c->dac_ofs_off);
    int32_t thresh = (th1 >= th0) ? th1 : th0;
    int32_t diff = avg_led - avg_amb;

    if (agc[148] != 0u) {
        if (diff < thresh || agc_amb_gt_08max(avg_amb, adc_max)) {
            uint32_t wc = *(uint32_t *)(void *)(agc + 124u) + batch;
            *(uint32_t *)(void *)(agc + 124u) = wc;
            uint32_t need = agc_wear_samples(agc, F32_1000P0);
            int tripped = c->wear_strict_gt ? (wc > need) : (wc >= need);
            if (tripped &&
                ((agc[140] & c->bit) != 0u || (agc[142] & c->bit) == 0u)) {
                if (c->is_ir && agc[149] != 0u) {
                    if (agc[158] != 0u && agc[160] != 0u) {
                        agc[158] = 0u;
                        agc[146] = 0u;
                        agc[147] = 0u;
                    }
                    fn_01e1baa6(dev, 1u, 0u);
                    agc_maybe_boost_fs(agc, dev);
                    return 1;
                }
                agc_maybe_drop_fifo_wm(agc, dev, batch);
                agc_maybe_boost_fs(agc, dev);
                agc[c->dir_off] = 1u;
                agc[140] ^= c->bit;
                agc[148] = 0u;
                *(uint32_t *)(void *)(agc + 124u) = 0u;
                if (agc[158] != 0u && agc[160] != 0u) {
                    agc[158] = 0u;
                    agc[146] = 0u;
                    agc[147] = 0u;
                    if (c->is_ir) {
                        fn_01e1baa6(dev, 1u, 1u);
                        agc_maybe_boost_fs(agc, dev);
                    } else {
                        fn_01e1baa6(dev, 1u, 1u);
                    }
                    return 1;
                }
            }
        } else {
            *(uint32_t *)(void *)(agc + 124u) = 0u;
        }
    } else if (diff > thresh && agc_amb_lt_08max(avg_amb, adc_max)) {
        *(uint32_t *)(void *)(agc + 124u) = 0u;
        *(uint32_t *)(void *)(agc + 128u) = 0u;
        uint32_t wc = *(uint32_t *)(void *)(agc + 120u) + batch;
        *(uint32_t *)(void *)(agc + 120u) = wc;
        uint32_t need = agc_wear_samples(agc, F32_500P0);
        int tripped = c->wear_strict_gt ? (wc > need) : (wc >= need);
        if (tripped &&
            ((agc[140] & c->bit) != 0u || (agc[142] & c->bit) == 0u)) {
            *(uint32_t *)(void *)(agc + 120u) = 0u;
            agc[148] = 1u;
            agc_emit_wear_on(dev);
            if (c->is_ir && agc[149] != 0u) {
                if (agc[150] == 0u) {
                    fn_01e1baa6(dev, 0u, 0u);
                    agc_maybe_boost_fs(agc, dev);
                    agc[150] = 1u;
                } else {
                    agc[150] = 0u;
                }
            }
        }
    } else {
        *(uint32_t *)(void *)(agc + 120u) = 0u;
        uint32_t wc = *(uint32_t *)(void *)(agc + 124u) + batch;
        *(uint32_t *)(void *)(agc + 124u) = wc;
        if ((agc[140] & c->bit) != 0u || (agc[142] & c->bit) == 0u) {
            uint32_t ms = agc_emit_wear_off_tick(agc, dev, wc);
            if (c->is_ir) {
                if (ms >= 1001u && agc[150] != 0u) {
                    fn_01e1baa6(dev, 1u, 0u);
                    agc_maybe_boost_fs(agc, dev);
                    return 1;
                }
                agc_maybe_drop_fifo_wm(agc, dev, batch);
            }
        }
    }

    return 0;
}

/* sub_01e1beec (10_text1_tu00.S:50203, absorbing C62 bf2c/bf52/da28) */
uint32_t fn_01e1beec(void *dev, void *batch_v)
{
    uint8_t *agc = g_ram_46f0;
    uint32_t *batch_p = (uint32_t *)batch_v;
    uint8_t *samples = *(uint8_t **)(void *)(*(void **)(void *)(batch_p + 1u));

    if (agc[173] != 0u) {
        uint32_t n = batch_p[0];
        for (uint32_t i = 0u; i < n; i++) {
            const uint32_t *r = (const uint32_t *)(const void *)(samples + i * 20u);
            uint32_t xyz[3] = { r[0], r[2], r[1] };
            fn_01e1be66(xyz);
        }
        return 0u;
    }

    /* Absorbed fn_01e1bf2c + fn_01e1bf52 + fn_01e1da28 */
    *(uint16_t *)(void *)(agc + 94u) = 0u;
    int32_t span = *(int32_t *)(void *)(agc + 84u) -
                   *(int32_t *)(void *)(agc + 88u) + 1;
    uint32_t any_invalid = 0u;
    uint8_t *cal = g_ram_3cb0;

    for (uint32_t i = 0u; i < batch_p[0]; i++) {
        uint8_t *rec = samples + i * 20u;
        int32_t adc_min = *(int32_t *)(void *)(agc + 88u);
        int32_t s0 = *(int32_t *)(void *)(rec + 0u);
        int32_t s1 = *(int32_t *)(void *)(rec + 4u);
        int32_t s2 = *(int32_t *)(void *)(rec + 8u);
        int32_t s3 = *(int32_t *)(void *)(rec + 12u);

        rec[16] = (uint8_t)(((s0 - adc_min) * 100) / span);
        rec[17] = (uint8_t)(((s1 - adc_min) * 100) / span);
        rec[18] = (uint8_t)(((s2 - adc_min) * 100) / span);
        rec[19] = (uint8_t)(((s3 - adc_min) * 100) / span);
        uint32_t pct_word = *(uint32_t *)(void *)(rec + 16u);

        /* Sampling rate drift calibration */
        if (cal[92] != 0u && cal[94] == 0u) {
            typedef uint32_t (*ts_fn_t)(void);
            uint8_t *d8 = *(uint8_t **)(void *)((uint8_t *)dev + 8u);
            ts_fn_t ts_fn = *(ts_fn_t *)(void *)(d8 + 24u);
            if (ts_fn != NULL) {
                uint16_t warm = *(uint16_t *)(void *)(agc + 170u);
                if (warm <= 5u) {
                    *(uint16_t *)(void *)(agc + 170u) = (uint16_t)(warm + 1u);
                } else {
                    uint16_t cc = *(uint16_t *)(void *)(agc + 168u);
                    if (cc == 0u) {
                        *(uint32_t *)(void *)(agc + 164u) = ts_fn();
                        *(uint16_t *)(void *)(agc + 168u) = (uint16_t)(cc + 1u);
                        agc[172] = 1u;
                    } else {
                        *(uint16_t *)(void *)(agc + 168u) = (uint16_t)(cc + 1u);
                        if (cc == 25u) {
                            uint32_t t1 = ts_fn();
                            *(uint32_t *)(void *)(agc + 168u) = 0u;
                            uint32_t t0 = *(uint32_t *)(void *)(agc + 164u);
                            if (fn_01e2b092(t1, t0) >= 1) {
                                uint32_t dt = fn_01e2b3c2(fn_01e2baa6(t1, t0), F32_25P0);
                                uint32_t meas_fs = fn_01e2b3c2(F32_1000P0, dt);
                                uint32_t ratio = fn_01e2b3c2(
                                    *(uint32_t *)(void *)(agc + 4u), meas_fs);
                                *(uint32_t *)(void *)(cal + 88u) = ratio;
                                if (fn_01e2b092(
                                        fn_01e2703a(fn_01e2ad0c(ratio, F32_NEG1P0)),
                                        F32_0P005) >= 1) {
                                    if (cal[93] != 0u) {
                                        uint32_t sc = fn_01e2b95c(
                                            *(uint32_t *)(void *)(agc + 4u), ratio);
                                        fn_01e0cc0c(dev, 40u, &sc);
                                        *(uint32_t *)(void *)(agc + 8u) =
                                            *(uint32_t *)(void *)(agc + 4u);
                                    } else {
                                        fn_01e0cc0c(dev, 3u, &meas_fs);
                                        *(uint32_t *)(void *)(agc + 8u) = meas_fs;
                                        fn_01e1ba04(dev, 2808u);
                                    }
                                }
                                agc[172] = 0u;
                                *(void **)(void *)(cal + 84u) =
                                    *(void **)(void *)(*(uint8_t **)(void *)((uint8_t *)dev + 4u) + 36u);
                                cal[94] = 1u;
                                if (agc[161] == 0u &&
                                    *(uint16_t *)(void *)(agc + 92u) >= 2u &&
                                    agc_all_locked(agc) && agc[148] != 0u) {
                                    agc[161] = 1u;
                                    fn_01e0cc0c(dev, 35u, agc + 92u);
                                }
                            }
                        }
                    }
                }
            }
        }

        uint8_t am = agc[141];
        uint32_t batch = batch_p[0];
        int32_t diff0 = 0, diff1 = 0, diff2 = 0;

        if ((am & 1u) != 0u && (agc[134] & 1u) == 0u) {
            *(int32_t *)(void *)(agc + 16u) += s0;
            *(int32_t *)(void *)(agc + 20u) += s0;
            *(int32_t *)(void *)(agc + 24u) += s3;
            diff0 = s0 - s3;
        }
        if ((am & 4u) != 0u && (agc[134] & 4u) == 0u) {
            *(int32_t *)(void *)(agc + 40u) += s2;
            *(int32_t *)(void *)(agc + 44u) += s2;
            *(int32_t *)(void *)(agc + 48u) += s3;
            diff2 = s2 - s3;
        }
        if ((am & 2u) != 0u && (agc[134] & 2u) == 0u) {
            *(int32_t *)(void *)(agc + 28u) += s1;
            *(int32_t *)(void *)(agc + 32u) += s1;
            *(int32_t *)(void *)(agc + 36u) += s3;
            diff1 = s1 - s3;
        }

        if (agc[197] != 0u) {
            agc[163] = 0u;
            any_invalid = 10u;
            continue;
        }

        /* Ambient TIA gain adaptation */
        if (agc[194] != 0u) {
            int32_t asum = *(int32_t *)(void *)(agc + 184u) + s3;
            *(int32_t *)(void *)(agc + 184u) = asum;
            int32_t need = fn_01e2b57c(
                fn_01e2b95c(*(uint32_t *)(void *)(agc + 4u), F32_0P2));
            int32_t acnt = *(int32_t *)(void *)(agc + 188u);
            if (acnt < need) {
                *(int32_t *)(void *)(agc + 188u) = acnt + 1;
            } else {
                *(int32_t *)(void *)(agc + 188u) = 0;
                *(int32_t *)(void *)(agc + 184u) = 0;
                uint32_t avg_f = fn_01e2b602(asum / acnt);
                uint32_t max_f = fn_01e2b602(*(int32_t *)(void *)(agc + 84u));
                if (fn_01e2b092(avg_f, fn_01e2b95c(max_f, F32_0P1)) >= 1) {
                    if (agc[193] != 0u) {
                        agc[193]--;
                        fn_01e0cc0c(dev, 21u, agc + 193u);
                        fn_01e03886(ro_01e379a8, agc[193], agc[192]);
                        agc[163] = 0u;
                        any_invalid = 10u;
                        continue;
                    }
                } else if (fn_01e2b08e(avg_f, fn_01e2b95c(max_f, F32_0P01)) < 0) {
                    if (agc[193] < agc[192]) {
                        agc[193]++;
                        fn_01e0cc0c(dev, 21u, agc + 193u);
                        fn_01e03886(ro_01e379bd, agc[193], agc[192]);
                        agc[163] = 0u;
                        any_invalid = 10u;
                        continue;
                    }
                }
            }
        }

        int run_agc = 1;
        if (batch >= 2u) {
            uint16_t fc = (uint16_t)(*(uint16_t *)(void *)(agc + 94u) + 1u);
            *(uint16_t *)(void *)(agc + 94u) = fc;
            if ((uint32_t)fc < batch) {
                run_agc = 0;
            } else {
                *(uint16_t *)(void *)(agc + 94u) = 0u;
            }
        }

        if (run_agc) {
            uint32_t cur_dirty = 0u;
            uint32_t dac_dirty = 0u;
            int early = 0;

            for (uint32_t ch = 0u; ch < 3u; ch++) {
                if (agc_process_channel(agc, dev, batch, &s_agc_ch[ch],
                                        &cur_dirty, &dac_dirty)) {
                    early = 1;
                    break;
                }
            }

            if (!early) {
                if (cur_dirty != 0u) {
                    uint8_t a = agc[141];
                    uint16_t cur[3] = {
                        ((a & 2u) != 0u) ? *(uint16_t *)(void *)(agc + 98u) : 0u,
                        ((a & 4u) != 0u) ? *(uint16_t *)(void *)(agc + 100u) : 0u,
                        ((a & 1u) != 0u) ? *(uint16_t *)(void *)(agc + 96u) : 0u,
                    };
                    fn_01e0cc0c(dev, 10u, cur);
                }
                if (dac_dirty != 0u) {
                    uint8_t a = agc[141];
                    uint16_t dac[3] = {
                        ((a & 2u) != 0u) ? *(uint16_t *)(void *)(agc + 68u) : 0u,
                        ((a & 4u) != 0u) ? *(uint16_t *)(void *)(agc + 66u) : 0u,
                        ((a & 1u) != 0u) ? *(uint16_t *)(void *)(agc + 64u) : 0u,
                    };
                    fn_01e0cc0c(dev, 14u, dac);
                    int32_t off[3] = { 0, 0, 0 };
                    fn_01e0cc0c(dev, 17u, off);
                    *(int32_t *)(void *)(agc + 60u) = off[0];
                    *(int32_t *)(void *)(agc + 56u) = off[1];
                    *(int32_t *)(void *)(agc + 52u) = off[2];
                }

                /* Snapshot locked currents & DACs and drop boost fs */
                if (agc_all_locked(agc) && agc[148] != 0u) {
                    if (agc[159] == 0u) {
                        agc[159] = 1u;
                        agc[146] = agc[140];
                        *(uint16_t *)(void *)(agc + 104u) = *(uint16_t *)(void *)(agc + 98u);
                        *(uint16_t *)(void *)(agc + 106u) = *(uint16_t *)(void *)(agc + 100u);
                        *(uint16_t *)(void *)(agc + 102u) = *(uint16_t *)(void *)(agc + 96u);
                        if (agc[160] != 0u) {
                            agc[147] = agc[140];
                            *(uint16_t *)(void *)(agc + 74u) = *(uint16_t *)(void *)(agc + 68u);
                            *(uint16_t *)(void *)(agc + 72u) = *(uint16_t *)(void *)(agc + 66u);
                            *(uint16_t *)(void *)(agc + 70u) = *(uint16_t *)(void *)(agc + 64u);
                        }
                    }
                    if (agc[195] != 0u && agc[196] != 0u) {
                        agc[196] = 0u;
                        *(uint32_t *)(void *)(agc + 4u) = *(uint32_t *)(void *)(agc + 8u);
                        fn_01e0cc0c(dev, 40u, agc + 4u);
                    }
                } else if (agc[159] != 0u) {
                    agc[159] = 0u;
                }

                /* Restore FIFO watermark once locked & worn & not calibrating */
                if (agc[161] == 0u && *(uint16_t *)(void *)(agc + 92u) >= 2u &&
                    agc[148] != 0u && agc_all_locked(agc) && agc[172] == 0u) {
                    agc[161] = 1u;
                    fn_01e0cc0c(dev, 35u, agc + 92u);
                }

                /* One-shot wear-on notify when wear detection disabled */
                if (*(uint32_t *)(void *)(agc + 128u) == 0u &&
                    agc[151] == 0u && agc_all_locked(agc)) {
                    *(uint32_t *)(void *)(agc + 128u) = 1u;
                    uint32_t evt[6];
                    evt[0] = 0u;
                    evt[5] = 0u;
                    *(uint16_t *)(void *)(evt + 2u) = 0u;
                    typedef void (*cb_t)(uint32_t, void *);
                    cb_t cb = *(cb_t *)(void *)((uint8_t *)dev + 16u);
                    cb(13u, evt);
                    fn_01e15e08(0u, 0u);
                    g_ram_3ab0[192] = 1u;
                }
            }
        }

        if (agc_all_locked(agc) && (agc[151] == 0u || agc[148] != 0u)) {
            agc[163] = 1u;
            *(int32_t *)(void *)(rec + 0u) = diff0;
            *(int32_t *)(void *)(rec + 4u) = diff1;
            *(int32_t *)(void *)(rec + 8u) = diff2;
            *(int32_t *)(void *)(rec + 12u) = s3;
            *(uint32_t *)(void *)(rec + 16u) = pct_word;
        } else {
            agc[163] = 0u;
            any_invalid = 10u;
        }
    }

    return any_invalid;
}

/* Inert mid-entry stubs suppressing absorbed shared-frame gates */
void fn_01e1b3fc(void) {}
void fn_01e1b9ec(void) {}
void fn_01e1bdd4(void) {}
void fn_01e1bf2c(void) {}
void fn_01e1bf52(void) {}
void fn_01e1da28(void) {}

#else
typedef int tk5_hrm_algo_core_host_stub_t;
#endif /* !TK5_HOST_TEST */
