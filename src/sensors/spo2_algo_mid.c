/* TK5 SpO2 Mid-Stage, Sport/Pedometer, Resampler & BMA2x2 Bus/Fuel Helpers
 * (Slice S22 of asm/reloc/10_text1_tu00.S, lines 62074..65895, 0x01e23bf6..0x01e261da).
 *
 * Dissolves all 30 unreplaced gates in 0x01e23bf6..0x01e261da:
 *   fn_01e23bf6,
 *   fn_01e23c00 (+ absorbed C69 fn_01e23cf6; inert stub),
 *   fn_01e23d04,
 *   fn_01e241dc (+ absorbed C70 fn_01e246c8, fn_01e24aae; inert stubs),
 *   fn_01e24ade, fn_01e24ba8,
 *   fn_01e24c08 (+ absorbed C71 fn_01e24d6e; inert stub),
 *   fn_01e24d72,
 *   fn_01e24e26 (+ absorbed C72 fn_01e253aa, fn_01e255ba; inert stubs),
 *   fn_01e25650, fn_01e256e0, fn_01e256e4, fn_01e25728, fn_01e25bb4,
 *   fn_01e25c1c, fn_01e25c40, fn_01e25c44, fn_01e25c88, fn_01e26084,
 *   fn_01e260ec, fn_01e26110, fn_01e26162,
 *   fn_01e261c4 (indirect tail-call goto r1 -> delay_us(ms * 1000)),
 *   fn_01e261da (alias tk5_fuel_bank_dispatch_or_129).
 *
 * Already replaced in src/power/fuel_lut.c (skipped here to avoid duplicates):
 *   fn_01e23f70, fn_01e240d0 (alias tk5_wear_table_index_40d0),
 *   fn_01e24110, fn_01e24166,
 *   fn_01e24bf8 (alias tk5_wear_obj_fields_init_24bf8), fn_01e24da6.
 */

#include <stddef.h>
#include <stdint.h>

#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

/* External rodata strings & filter/config tables (asm/reloc/20_rodata.S) */
extern const char     ro_01e37f42[]; /* "Timeout spo2: %d" */
extern const char     ro_01e37f53[]; /* "\nPls. quiet!!! sf:%d, as:%d, vpp:%d" */
extern const char     ro_01e37f77[]; /* "\nQuiet now  ^_^" */
extern const char     ro_01e37f87[]; /* "Red SNR too low!" */
extern const char     ro_01e37f98[]; /* "Maybe is on finger now..." */
extern const char     ro_01e37fb2[]; /* "Maybe is on wrist now..." */
extern const char     ro_01e37fcb[]; /* "No: %d  Rv: %d %d, SpO2: %d" */
extern const char     ro_01e37fe7[]; /* "SpO2 0" */
extern const char     ro_01e37fee[]; /* "SpO2 1" */
extern const uint32_t ro_01e39898[]; /* 50 Hz SpO2 IIR coeff table */
extern const uint32_t ro_01e398ac[]; /* 80 Hz SpO2 IIR coeff table */
extern const uint32_t ro_01e398c0[]; /* 125 Hz SpO2 IIR coeff table */
extern const uint32_t ro_01e398d4[]; /* 100 Hz SpO2 IIR coeff table */
extern const uint32_t ro_01e398e8[]; /* 64 Hz SpO2 IIR coeff table */
extern const uint32_t ro_01e398fc[]; /* 25 Hz SpO2 IIR coeff table */
extern const uint32_t ro_01e39910[]; /* 250 Hz SpO2 IIR coeff table */
extern const uint8_t  ro_01e39a1c[]; /* Sport algo config (mode == 2) */
extern const uint8_t  ro_01e39a4c[]; /* Sport algo config (default) */

/* External C / asm callees */
extern void     fn_01e03886(const char *fmt, ...);
extern void     fn_01e07650(uint32_t x, uint32_t alpha, uint32_t *state);
extern uint32_t fn_01e08916(void);
extern uint32_t fn_01e0c874(void);
extern uint32_t fn_01e0cc0c(void *dev, uint32_t cmd, void *arg);
extern uint32_t fn_01e0d54e(void);
extern void     fn_01e15bd4(void *ptr);
extern void    *fn_01e15c04(uint32_t size);
extern void     fn_01e16cfa(void *fir);
extern void     fn_01e16d20(void *resamp);
extern void     fn_01e16e6a(void *obj);
extern uint32_t fn_01e16f24(void *fir, uint32_t x);
extern void     fn_01e16fce(void *resamp, uint32_t mode, const void *in,
                            uint32_t in_cnt, uint32_t *out_cnt);
extern uint32_t fn_01e17566(void *st, void *b, void *a, uint32_t x);
extern uint32_t fn_01e177ea(void *obj, uint32_t v);
extern uint32_t fn_01e178dc(void *st, void *a, void *b, uint32_t x);
extern void     fn_01e17c1a(void *out, uint32_t fs_f, uint32_t f1, uint32_t f2);
extern void     fn_01e182ec(void *obj);
extern uint32_t fn_01e185b8(void);
extern void    *fn_01e19a8e(uint32_t n, uint32_t sz);
extern void    *fn_01e19b42(int32_t order, uint32_t cutoff_f32, uint32_t fs_f32);
extern uint32_t fn_01e1a18a(void *out, const char *name, uint32_t fs_in,
                            uint32_t fs_out, uint32_t a4, uint32_t a5,
                            uint32_t a6, uint32_t a7, uint32_t a8,
                            uint32_t a9);
extern void     fn_01e1ad62(void *out, uint32_t kind, uint32_t order,
                            uint32_t fs_f, uint32_t fc_f);
extern void    *fn_01e1af74(uint32_t cap);
extern void     fn_01e1bd5c(uint32_t ev);

/* Already-replaced S22 helpers in src/power/fuel_lut.c */
extern void     fn_01e23f70(void *obj, void *opt, uint32_t v);
extern uint32_t fn_01e240d0(void *table, int32_t idx_in);
extern uint32_t fn_01e24110(void *obj, uint32_t x);
extern void     fn_01e24166(void *arr, int32_t n, uint32_t *out_var,
                            uint32_t *out_mean);
extern void     fn_01e24bf8(void *obj, int32_t v);
extern void     fn_01e24da6(void);

/* Softfloat & math helpers (float32 as uint32_t, float64 as uint64_t) */
extern uint64_t fn_01e26f3a(uint64_t x);                 /* fabs(double) */
extern uint32_t fn_01e2703a(uint32_t x);                 /* fabsf */
extern int32_t  fn_01e2726a(uint64_t x);                 /* lrint(double) */
extern uint32_t fn_01e27410(uint32_t x);                 /* sqrtf */
extern int32_t  fn_01e2a982(int32_t x);                  /* abs(int32) */
extern int32_t  fn_01e2a99e(void);                       /* rand31 */
extern uint64_t fn_01e2a9fe(uint64_t a, uint64_t b);     /* __adddf3 */
extern uint32_t fn_01e2ad0c(uint32_t a, uint32_t b);     /* __addsf3 */
extern int32_t  fn_01e2ae9c(uint64_t a, uint64_t b);     /* __ledf2 (NaN->+1) */
extern int32_t  fn_01e2af24(uint64_t a, uint64_t b);     /* __gedf2 (NaN->-1) */
extern int32_t  fn_01e2afec(uint64_t a, uint64_t b);     /* __ltdf2 (NaN->+1) */
extern int32_t  fn_01e2aff0(uint64_t a, uint64_t b);     /* __gtdf2 (NaN->-1) */
extern int32_t  fn_01e2aff2(uint32_t a, uint32_t b);     /* __lesf2 (NaN->+1) */
extern int32_t  fn_01e2b032(uint32_t a, uint32_t b);     /* __gesf2 (NaN->-1) */
extern int32_t  fn_01e2b08e(uint32_t a, uint32_t b);     /* __ltsf2 */
extern int32_t  fn_01e2b090(uint32_t a, uint32_t b);     /* __nesf2 */
extern int32_t  fn_01e2b092(uint32_t a, uint32_t b);     /* __gtsf2 */
extern uint64_t fn_01e2b094(uint64_t a, uint64_t b);     /* __divdf3 */
extern uint32_t fn_01e2b3c2(uint32_t a, uint32_t b);     /* __divsf3 */
extern int32_t  fn_01e2b57c(uint32_t a);                 /* __fixsfsi */
extern uint64_t fn_01e2b5c8(int32_t a);                  /* __floatsidf */
extern uint32_t fn_01e2b602(int32_t a);                  /* __floatsisf */
extern uint64_t fn_01e2b68a(uint64_t a, uint64_t b);     /* __muldf3 */
extern uint32_t fn_01e2b95c(uint32_t a, uint32_t b);     /* __mulsf3 */
extern uint64_t fn_01e2ba9e(uint64_t a, uint64_t b);     /* __subdf3 */
extern uint32_t fn_01e2baa6(uint32_t a, uint32_t b);     /* __subsf3 */
extern uint64_t fn_01e2bcca(uint32_t a);                 /* __extendsfdf2 */
extern uint32_t fn_01e2bd22(uint32_t a);                 /* __fixunssfsi */
extern uint32_t fn_01e2bd84(uint32_t a);                 /* __floatunsisf */
extern uint32_t fn_01e2bdd8(uint64_t a);                 /* __truncdfsf2 */

typedef void (*tk5_ev_cb_fn)(uint32_t event_id, void *payload);
typedef void (*tk5_u32_cb_fn)(uint32_t arg);
typedef uint32_t (*tk5_i2c_xfer_fn)(uint32_t addr, void *tx, uint32_t tx_len,
                                    void *rx, uint32_t rx_len);
typedef uint32_t (*tk5_spi_xfer_fn)(void *tx, uint32_t tx_len,
                                    void *rx, uint32_t rx_len);
typedef uint32_t (*tk5_bma_bus_fn)(uint32_t dev_addr, uint32_t reg_addr,
                                   void *data, uint32_t len);
typedef void (*tk5_delay_us_fn)(uint32_t us);

typedef union {
    uint64_t u64;
    uint32_t w[2];
} tk5_u64_pair_t;

static inline uint64_t make_d64(uint32_t lo, uint32_t hi)
{
    tk5_u64_pair_t p;
    p.w[0] = lo;
    p.w[1] = hi;
    return p.u64;
}

static inline uint32_t load_u32(const uint8_t *base, uint32_t off)
{
    return *(const volatile uint32_t *)(const void *)(base + off);
}

static inline void store_u32(uint8_t *base, uint32_t off, uint32_t val)
{
    *(volatile uint32_t *)(void *)(base + off) = val;
}

static inline int32_t load_s32(const uint8_t *base, uint32_t off)
{
    return *(const volatile int32_t *)(const void *)(base + off);
}

static inline void store_s32(uint8_t *base, uint32_t off, int32_t val)
{
    *(volatile int32_t *)(void *)(base + off) = val;
}

static inline uint16_t load_u16(const uint8_t *base, uint32_t off)
{
    return *(const volatile uint16_t *)(const void *)(base + off);
}

static inline int16_t load_s16(const uint8_t *base, uint32_t off)
{
    return *(const volatile int16_t *)(const void *)(base + off);
}

static inline void store_u16(uint8_t *base, uint32_t off, uint16_t val)
{
    *(volatile uint16_t *)(void *)(base + off) = val;
}

static inline uint64_t load_d64(const uint8_t *base, uint32_t off)
{
    tk5_u64_pair_t p;
    p.w[0] = load_u32(base, off);
    p.w[1] = load_u32(base, off + 4u);
    return p.u64;
}

static inline void store_d64(uint8_t *base, uint32_t off, uint64_t val)
{
    tk5_u64_pair_t p;
    p.u64 = val;
    store_u32(base, off, p.w[0]);
    store_u32(base, off + 4u, p.w[1]);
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

static inline tk5_u32_cb_fn load_u32_cb(const uint8_t *base, uint32_t off)
{
    return *(const tk5_u32_cb_fn *)(const void *)(base + off);
}

static inline tk5_i2c_xfer_fn load_i2c_xfer(const uint8_t *base, uint32_t off)
{
    return *(const tk5_i2c_xfer_fn *)(const void *)(base + off);
}

static inline tk5_spi_xfer_fn load_spi_xfer(const uint8_t *base, uint32_t off)
{
    return *(const tk5_spi_xfer_fn *)(const void *)(base + off);
}

static inline tk5_bma_bus_fn load_bma_bus(const uint8_t *base, uint32_t off)
{
    return *(const tk5_bma_bus_fn *)(const void *)(base + off);
}

static inline tk5_delay_us_fn load_delay_us(const uint8_t *base, uint32_t off)
{
    return *(const tk5_delay_us_fn *)(const void *)(base + off);
}

/* =========================================================================
 * fn_01e23bf6 (10_text1_tu00.S:62074) — Free pointer if non-NULL
 * ========================================================================= */
void fn_01e23bf6(void *ptr)
{
    if (ptr != NULL) {
        fn_01e15bd4(ptr);
    }
}

/* =========================================================================
 * fn_01e23c00 (10_text1_tu00.S:62086) — Allocate & initialize SpO2 context
 * Absorbs Cluster C69: fn_01e23cf6 (free + clear slot on unsupported ODR).
 * ========================================================================= */
uint32_t fn_01e23c00(void *dev_ctx, uint32_t fs_f32, void *cb_fn, void *lut_ptr)
{
    uint8_t *ctx = (uint8_t *)load_ptr(g_ram_3ab0, 280u);
    if (ctx == NULL) {
        ctx = (uint8_t *)fn_01e15c04(832u);
        store_ptr(g_ram_3ab0, 280u, ctx);
        if (ctx == NULL) {
            return 0u;
        }
    }

    rom_memset(ctx, 0, 832u);

    int32_t fs_int = fn_01e2b57c(fs_f32);
    const uint32_t *coeff_tbl;
    ctx = (uint8_t *)load_ptr(g_ram_3ab0, 280u);

    switch (fs_int) {
    case 25:
        coeff_tbl = ro_01e398fc;
        break;
    case 50:
        coeff_tbl = ro_01e39898;
        break;
    case 64:
        coeff_tbl = ro_01e398e8;
        break;
    case 80:
        coeff_tbl = ro_01e398ac;
        break;
    case 100:
        coeff_tbl = ro_01e398d4;
        break;
    case 125:
        coeff_tbl = ro_01e398c0;
        break;
    case 250:
        coeff_tbl = ro_01e39910;
        break;
    default:
        /* Absorbed C69: fn_01e23cf6 */
        fn_01e15bd4(ctx);
        store_ptr(g_ram_3ab0, 280u, NULL);
        return 0u;
    }

    store_ptr(ctx, 4u, (void *)(uintptr_t)coeff_tbl);
    store_ptr(ctx, 0u, dev_ctx);

    uint8_t *dev_cfg = (uint8_t *)load_ptr((const uint8_t *)dev_ctx, 12u);
    uint32_t mode = load_u32(dev_cfg, 52u);
    uint8_t *sub = ctx + 540u;
    store_u32(sub, 4u, mode);

    store_u16(ctx, 812u, (uint16_t)fn_01e2bd22(fs_f32));
    store_ptr(ctx, 8u, lut_ptr);

    uint32_t lut_off = (mode == 1u) ? 0u : (31u << 2);
    store_ptr(ctx, 12u, (uint8_t *)lut_ptr + lut_off);

    uint32_t warmup = (uint32_t)fn_01e2b57c(fn_01e2b95c(fs_f32, 1084227584u)); /* fs * 5.0f */
    store_u16(sub, 0u, (uint16_t)warmup);
    sub[8] = 0u;
    store_ptr(ctx, 816u, cb_fn);
    return 1u;
}

/* Absorbed Cluster C69 stub (zero external references) */
void fn_01e23cf6(void) {}

/* =========================================================================
 * fn_01e23d04 (10_text1_tu00.S:62189) — Open / configure SpO2 algorithm
 * ========================================================================= */
uint32_t fn_01e23d04(void *dev_ctx, uint32_t *out_mask)
{
    uint8_t *dev = (uint8_t *)dev_ctx;
    uint8_t *dev_cfg = (uint8_t *)load_ptr(dev, 12u);
    void *lut_override = load_ptr(dev_cfg, 12u);
    if (lut_override != NULL) {
        store_ptr(g_ram_0adc, 0u, lut_override);
    }

    g_ram_38b0[42] = 0u;
    store_ptr(g_ram_3ab0, 296u, (void *)(uintptr_t)fn_01e1bd5c);

    uint32_t fs_f32 = 0u;
    fn_01e0cc0c(dev_ctx, 2u, &fs_f32);

    if (fn_01e08916() <= 99u) {
        g_ram_3ab0[292] = 1u;
    }

    uint8_t *cfg12 = (uint8_t *)load_ptr(dev, 12u);
    uint8_t *res_cfg = (uint8_t *)load_ptr(cfg12, 8u);
    uint32_t cur_fs = fs_f32;
    uint32_t handled_resamp = 0u;

    if (res_cfg != NULL) {
        uint32_t req_fs = load_u32(res_cfg, 16u);
        if (fn_01e2b092(req_fs, cur_fs) >= 1) {
            int32_t rem = fn_01e2b57c(req_fs) % 25;
            uint32_t target_fs = 1112014848u; /* 50.0f */
            if (fn_01e2b08e(req_fs, target_fs) >= 0) {
                if (rem == 0) {
                    target_fs = req_fs;
                }
            }
            uint32_t a6 = 3u;
            if (fn_01e2b092(cur_fs, target_fs) >= 1) {
                a6 = fn_01e2bd22(fn_01e2ad0c(fn_01e2b3c2(cur_fs, target_fs), 1077936128u));
            }
            uint32_t a8 = fn_01e2bd22(fn_01e2b95c(target_fs, 1048576000u)); /* target_fs * 0.25f */
            uint32_t a4 = load_u32(res_cfg, 4u);
            if (fn_01e1a18a(g_ram_3ab0 + 276u, ro_01e37fe7, cur_fs, target_fs,
                            a4, 3u, a6, 1u, a8, 1077936128u) == 0u) {
                fs_f32 = target_fs;
            }
            handled_resamp = 1u;
        }
    }

    if (handled_resamp == 0u) {
        uint32_t need_resamp = 0u;
        if (fn_01e2b08e(cur_fs, 1112014848u) < 0) {
            need_resamp = 1u;
        } else if ((fn_01e2b57c(cur_fs) % 25) != 0) {
            need_resamp = 1u;
        }
        if (need_resamp != 0u) {
            uint32_t a6 = 3u;
            if (fn_01e2b092(cur_fs, 1112014848u) >= 1) {
                a6 = fn_01e2bd22(fn_01e2ad0c(fn_01e2b3c2(cur_fs, 1112014848u), 1077936128u));
            }
            if (fn_01e1a18a(g_ram_3ab0 + 276u, ro_01e37fee, cur_fs, 1112014848u,
                            4u, 3u, a6, 1u, 12u, 1077936128u) == 0u) {
                fs_f32 = 1112014848u;
            }
        }
    }

    store_u32(g_ram_3ab0, 284u, 0u);
    store_u32(g_ram_3ab0, 288u, fs_f32);
    store_u16(g_ram_38b0, 86u, 0u);
    fn_01e23bf6(load_ptr(g_ram_3ab0, 272u));

    uint32_t active_fs = fs_f32;
    uint8_t *snr = (uint8_t *)fn_01e19a8e(1u, 184u);
    if (snr != NULL) {
        fn_01e17c1a(snr + 32u, active_fs, 1065353216u, 1077936128u); /* 1.0f, 3.0f */
        fn_01e17c1a(snr + 100u, active_fs, 1090519040u, 1091567616u); /* 8.0f, 9.0f */
        store_u16(snr, 178u, 6u);
        store_u16(snr, 180u, 2u);
        store_u32(snr, 164u, active_fs);
        store_u32(snr, 156u, 3472883712u); /* -1e9f */
        store_u32(snr, 148u, 3472883712u); /* -1e9f */
        store_u32(snr, 160u, 1325400064u); /* +1e9f */
        store_u32(snr, 152u, 1325400064u); /* +1e9f */
        store_u32(snr, 136u, 3267887104u); /* -100.0f */
    }
    store_ptr(g_ram_3ab0, 272u, snr);

    g_ram_38b0[43] = 0u;
    uint32_t ok = fn_01e23c00(dev_ctx, fs_f32,
                              load_ptr(g_ram_3ab0, 296u),
                              load_ptr(g_ram_0adc, 0u));
    uint32_t ret;
    uint32_t mask;
    if (ok != 0u) {
        if (load_ptr(g_ram_3ab0, 264u) == NULL) {
            store_ptr(g_ram_3ab0, 264u, fn_01e19b42(20, 1077936128u, fs_f32));
        }
        if (load_ptr(g_ram_3ab0, 268u) == NULL) {
            store_ptr(g_ram_3ab0, 268u, fn_01e19b42(20, 1077936128u, fs_f32));
        }
        if (load_ptr(g_ram_3ab0, 260u) == NULL) {
            store_ptr(g_ram_3ab0, 260u, fn_01e19b42(20, 1077936128u, fs_f32));
        }
        ret = 0u;
        mask = 32u;
    } else {
        fn_01e16d20(load_ptr(g_ram_3ab0, 276u));
        store_ptr(g_ram_3ab0, 276u, NULL);
        fn_01e23bf6(load_ptr(g_ram_3ab0, 272u));
        ret = 11u;
        mask = 0u;
    }

    *out_mask = mask;
    return ret;
}

/* =========================================================================
 * fn_01e241dc (10_text1_tu00.S:62675) — Process one SpO2 triple (red, ir, amb)
 * Absorbs Cluster C70: fn_01e246c8 & fn_01e24aae (R-value / SpO2 LUT / Kalman).
 * ========================================================================= */
void fn_01e241dc(void *dev_ctx, int32_t s_red, int32_t s_ir, int32_t s_amb)
{
    uint8_t *dev = (uint8_t *)dev_ctx;
    uint32_t ev_w[11];
    uint8_t *ev = (uint8_t *)(void *)ev_w;

    /* Timeout fallback when SpO2 has not yet been reported */
    if (g_ram_38b0[42] == 0u) {
        uint32_t cnt = load_u32(g_ram_3ab0, 284u) + 1u;
        store_u32(g_ram_3ab0, 284u, cnt);
        uint32_t cnt_f = fn_01e2bd84(cnt);
        uint32_t lim_f = fn_01e2b95c(load_u32(g_ram_3ab0, 288u), 1112014848u); /* fs * 50.0f */
        if (fn_01e2b092(cnt_f, lim_f) >= 1) {
            store_u16(ev, 8u, 0u);
            uint8_t spo2 = (uint8_t)((fn_01e2a99e() % 4) + 96);
            ev[13] = spo2;
            g_ram_38b0[42] = spo2;
            load_ev_cb(dev, 16u)(2u, ev);
            fn_01e03886(ro_01e37f42, (uint32_t)ev[13]);
            store_u32(g_ram_3ab0, 284u, 0u);
        }
    }

    /* Motion / quiet gating via accelerometer VPP */
    uint8_t quiet_flag = g_ram_3ab0[292];
    uint32_t vpp = fn_01e08916();
    if (quiet_flag != 0u) {
        if (vpp >= 201u) {
            uint16_t qcnt = (uint16_t)(load_u16(g_ram_38b0, 86u) + 1u);
            store_u16(g_ram_38b0, 86u, qcnt);
            uint32_t qcnt_f = fn_01e2bd84((uint32_t)qcnt);
            uint32_t fs_f = load_u32(g_ram_3ab0, 288u);
            uint32_t two_fs = fn_01e2ad0c(fs_f, fs_f);
            if (fn_01e2b092(qcnt_f, two_fs) >= 1) {
                g_ram_3ab0[292] = 0u;
                store_u16(g_ram_38b0, 86u, 0u);
                uint32_t sf = fn_01e0d54e();
                uint32_t as = fn_01e0c874();
                uint32_t cur_vpp = fn_01e08916();
                fn_01e03886(ro_01e37f53, sf, as, cur_vpp);
                return;
            }
        } else {
            store_u16(g_ram_38b0, 86u, 0u);
        }
    } else {
        if (vpp > 99u) {
            store_u16(g_ram_38b0, 86u, 0u);
            return;
        }
        uint16_t qcnt = (uint16_t)(load_u16(g_ram_38b0, 86u) + 1u);
        store_u16(g_ram_38b0, 86u, qcnt);
        uint32_t qcnt_f = fn_01e2bd84((uint32_t)qcnt);
        uint32_t half_fs = fn_01e2b95c(load_u32(g_ram_3ab0, 288u), 1056964608u); /* fs * 0.5f */
        if (fn_01e2b092(qcnt_f, half_fs) < 1) {
            return;
        }
        g_ram_3ab0[292] = 1u;
        store_u16(g_ram_38b0, 86u, 0u);
        fn_01e03886(ro_01e37f77);
        if (load_ptr(g_ram_3ab0, 296u) != NULL) {
            g_ram_46f0[174] = 0u;
        }
        fn_01e16cfa(load_ptr(g_ram_3ab0, 260u));
        fn_01e16cfa(load_ptr(g_ram_3ab0, 264u));
        fn_01e16cfa(load_ptr(g_ram_3ab0, 268u));
        uint32_t fs_f = load_u32(g_ram_3ab0, 288u);
        store_ptr(g_ram_3ab0, 264u, fn_01e19b42(20, 1077936128u, fs_f));
        store_ptr(g_ram_3ab0, 268u, fn_01e19b42(20, 1077936128u, load_u32(g_ram_3ab0, 288u)));
        store_ptr(g_ram_3ab0, 260u, fn_01e19b42(20, 1077936128u, load_u32(g_ram_3ab0, 288u)));
        fn_01e23c00(dev_ctx,
                    load_u32(g_ram_3ab0, 288u),
                    load_ptr(g_ram_3ab0, 296u),
                    load_ptr(g_ram_0adc, 0u));
        return;
    }

    /* Red channel SNR estimator */
    uint8_t *snr = (uint8_t *)load_ptr(g_ram_3ab0, 272u);
    uint32_t red_f = fn_01e2b602(s_red);
    if (snr != NULL) {
        uint32_t sig_f = fn_01e178dc(snr + 32u, snr, snr + 16u, red_f);
        uint32_t noi_f = fn_01e178dc(snr + 100u, snr + 68u, snr + 84u, red_f);
        uint8_t *s5 = snr + 148u;
        uint16_t warm = load_u16(s5, 28u);
        uint32_t warm_lim = fn_01e2b95c(fn_01e2bd84((uint32_t)load_u16(s5, 30u)),
                                        load_u32(s5, 16u));
        if (fn_01e2b08e(fn_01e2bd84((uint32_t)warm), warm_lim) < 0) {
            store_u16(s5, 28u, (uint16_t)(warm + 1u));
        } else {
            if (fn_01e2b092(sig_f, load_u32(s5, 0u)) >= 1) {
                store_u32(s5, 0u, sig_f);
            }
            if (fn_01e2b08e(sig_f, load_u32(s5, 4u)) < 0) {
                store_u32(s5, 4u, sig_f);
            }
            if (fn_01e2b092(noi_f, load_u32(s5, 8u)) >= 1) {
                store_u32(s5, 8u, noi_f);
            }
            if (fn_01e2b08e(noi_f, load_u32(s5, 12u)) < 0) {
                store_u32(s5, 12u, noi_f);
            }
            store_u32(s5, 20u, fn_01e2ad0c(fn_01e2703a(sig_f), load_u32(s5, 20u)));
            store_u32(s5, 24u, fn_01e2ad0c(fn_01e2703a(noi_f), load_u32(s5, 24u)));

            uint16_t win_n = (uint16_t)(load_u16(s5, 34u) + 1u);
            store_u16(s5, 34u, win_n);
            uint32_t win_target = fn_01e2bd22(
                fn_01e2b95c(fn_01e2bd84((uint32_t)load_u16(s5, 32u)),
                            load_u32(s5, 16u)));
            if ((uint32_t)win_n == win_target) {
                uint32_t sig_pp = fn_01e2baa6(load_u32(s5, 0u), load_u32(s5, 4u));
                uint32_t noi_pp = fn_01e2ad0c(
                    fn_01e2baa6(load_u32(s5, 8u), load_u32(s5, 12u)),
                    1036831949u); /* +0.1f */
                uint32_t ratio = fn_01e2b3c2(sig_pp, noi_pp);
                if (fn_01e2b08e(load_u32(snr, 136u), 0u) < 0) {
                    store_u32(snr, 136u, ratio);
                } else {
                    fn_01e07650(ratio, 1056964608u,
                                (uint32_t *)(void *)(snr + 136u));
                    ratio = load_u32(snr, 136u);
                }
                store_u32(s5, 8u, 3472883712u);
                store_u32(s5, 0u, 3472883712u);
                store_u32(s5, 12u, 1325400064u);
                store_u32(s5, 4u, 1325400064u);
                store_u16(s5, 34u, 0u);
                store_u32(s5, 20u, 0u);
                store_u32(s5, 24u, 0u);

                if (fn_01e2b08e(ratio, 1077936128u) < 0 && fn_01e185b8() != 0u) {
                    uint8_t low_cnt = (uint8_t)(g_ram_38b0[43] + 1u);
                    g_ram_38b0[43] = low_cnt;
                    if (low_cnt >= 3u) {
                        store_u32(ev, 0u,
                                  fn_01e2bd22(fn_01e2b95c(ratio, 1120403456u))); /* ratio * 100.0f */
                        store_u16(ev, 8u, 3u);
                        load_ev_cb(dev, 16u)(17u, ev);
                        ev[13] = (uint8_t)((fn_01e2a99e() % 4) + 96);
                        load_ev_cb(dev, 16u)(2u, ev);
                        g_ram_38b0[43] = 0u;
                        fn_01e03886(ro_01e37f87);
                        if (load_ptr(g_ram_3ab0, 296u) != NULL) {
                            fn_01e1bd5c(5u);
                        }
                    }
                } else {
                    g_ram_38b0[43] = 0u;
                }
            }
        }
    }

    /* FIR filter 3 channels */
    uint32_t f_red = fn_01e16f24(load_ptr(g_ram_3ab0, 264u), red_f);
    uint32_t f_ir  = fn_01e16f24(load_ptr(g_ram_3ab0, 268u), fn_01e2b602(s_ir));
    uint32_t f_amb = fn_01e16f24(load_ptr(g_ram_3ab0, 260u), fn_01e2b602(s_amb));

    uint8_t *ctx = (uint8_t *)load_ptr(g_ram_3ab0, 280u);
    if (ctx == NULL) {
        goto hold_report;
    }

    fn_01e23f70(ctx + 16u, NULL, fn_01e2b602(fn_01e2b57c(f_amb)));
    ctx = (uint8_t *)load_ptr(g_ram_3ab0, 280u);
    fn_01e23f70(ctx + 112u, ctx + 208u, fn_01e2b602(fn_01e2b57c(f_red)));
    ctx = (uint8_t *)load_ptr(g_ram_3ab0, 280u);
    fn_01e23f70(ctx + 324u, ctx + 420u, fn_01e2b602(fn_01e2b57c(f_ir)));

    ctx = (uint8_t *)load_ptr(g_ram_3ab0, 280u);
    uint8_t *c_amb = ctx + 100u;
    int32_t warm_left = (int32_t)load_s16(c_amb, 440u); /* ctx + 540 */
    uint8_t *c_ir = ctx + 524u;
    if (warm_left >= 1) {
        store_u16(c_ir, 16u, (uint16_t)(warm_left - 1));
        goto hold_report;
    }

    uint32_t amb_cur = load_u32(c_amb, 0u);
    uint8_t *c_red = ctx + 312u;
    if (fn_01e2aff2(amb_cur, 0u) <= 0 &&
        fn_01e2b092(load_u32(c_amb, 4u), 0u) >= 1) {
        store_u16(c_ir, 18u, 0u);
        c_ir[24] = 1u;
        store_u32(c_red, 0u, load_u32(c_amb, 76u));
        store_u32(c_ir, 0u, load_u32(c_red, 76u));
        uint32_t r_val = fn_01e240d0(c_amb + 108u, (int32_t)load_s16(c_amb, 208u));
        store_u32(c_red, 8u, r_val);
        store_u32(c_red, 4u, r_val);
        uint32_t i_val = fn_01e240d0(c_red + 108u, (int32_t)load_s16(c_amb, 420u));
        store_u32(c_ir, 8u, i_val);
        store_u32(c_ir, 4u, i_val);
    }

    uint8_t in_beat = c_ir[24];
    if (in_beat != 0u) {
        store_u16(c_ir, 18u, (uint16_t)(load_u16(c_ir, 18u) + 1u));
        uint32_t r_val = fn_01e240d0(c_amb + 108u, (int32_t)load_s16(c_amb, 208u));
        if (fn_01e2b092(load_u32(c_red, 8u), r_val) >= 1) {
            store_u32(c_red, 8u, r_val);
        }
        uint32_t i_val = fn_01e240d0(c_red + 108u, (int32_t)load_s16(c_amb, 420u));
        if (fn_01e2b092(load_u32(c_ir, 8u), i_val) >= 1) {
            store_u32(c_ir, 8u, i_val);
        }
    }

    if (fn_01e2b032(amb_cur, 0u) < 0 || in_beat == 0u ||
        fn_01e2b08e(load_u32(c_amb, 4u), 0u) >= 0) {
        goto hold_report;
    }

    c_ir[24] = 0u;
    if (warm_left != 0) {
        goto hold_report;
    }

    /* Absorbed Cluster C70: fn_01e246c8 & fn_01e24aae */
    {
        int32_t beat_len = (int32_t)load_s16(c_amb, 442u); /* ctx + 542 */
        uint8_t *tail = ctx + 812u;
        if (beat_len > 149) {
            goto hold_report;
        }
        uint32_t min_len = (uint32_t)load_u16(tail, 0u) / 5u;
        if (beat_len <= (int32_t)min_len) {
            goto hold_report;
        }

        uint32_t red_ac = fn_01e2ad0c(
            fn_01e2baa6(load_u32(c_red, 4u), load_u32(c_red, 8u)),
            981668463u); /* 0.001f */
        uint32_t ir_ac = fn_01e2ad0c(
            fn_01e2baa6(load_u32(c_ir, 4u), load_u32(c_ir, 8u)),
            981668463u);
        uint32_t ir_dc = load_u32(c_ir, 0u);
        uint32_t red_dc = load_u32(c_red, 0u);
        uint32_t r_raw = fn_01e2b3c2(fn_01e2b95c(red_ac, ir_dc),
                                     fn_01e2b95c(ir_ac, red_dc));
        if (fn_01e2b092(r_raw, 1036831949u) < 1) { /* <= 0.1f */
            goto hold_report;
        }
        if (fn_01e2b08e(r_raw, 1073741824u) >= 0) { /* >= 2.0f */
            goto hold_report;
        }

        /* Finger vs wrist auto-switch when mode != 1 */
        if (load_u32(c_ir, 20u) != 1u) {
            int32_t pi = fn_01e2b57c(
                fn_01e2b3c2(fn_01e2b95c(red_ac, 1203982336u), red_dc)); /* 100000.0f */
            store_s32(c_ir, 12u, pi);
            if (c_ir[25] != 0u) {
                if (pi <= 74) {
                    uint16_t sc = (uint16_t)(load_u16(tail, 8u) + 1u);
                    store_u16(tail, 8u, sc);
                    if (sc >= 4u) {
                        store_u16(tail, 8u, 0u);
                        c_ir[25] = 0u;
                        fn_01e03886(ro_01e37fb2);
                        ctx = (uint8_t *)load_ptr(g_ram_3ab0, 280u);
                        store_ptr(ctx, 12u, (uint8_t *)load_ptr(ctx, 8u) + 124u);
                    }
                } else {
                    store_u16(tail, 8u, 0u);
                }
            } else {
                if (pi >= 301) {
                    uint16_t sc = (uint16_t)(load_u16(tail, 8u) + 1u);
                    store_u16(tail, 8u, sc);
                    if (sc >= 4u) {
                        store_u16(tail, 8u, 0u);
                        c_ir[25] = 1u;
                        fn_01e03886(ro_01e37f98);
                        ctx = (uint8_t *)load_ptr(g_ram_3ab0, 280u);
                        store_ptr(ctx, 12u, load_ptr(ctx, 8u));
                    }
                } else {
                    store_u16(tail, 8u, 0u);
                }
            }
        }

        /* R-value Kalman & 25-beat ring statistics */
        uint8_t *kal = ctx + 552u;
        uint32_t r_filt;
        uint32_t ready_for_lut;
        uint32_t var_f = 0u;
        uint32_t mean_f = 0u;

        if (fn_01e2b090(load_u32(kal, 0u), 0u) == 0) {
            uint8_t *lut = (uint8_t *)load_ptr(ctx, 12u);
            uint32_t lut24 = load_u32(lut, 96u);
            store_u32(kal, 4u, 1006834287u);
            store_u32(kal, 8u, 1094713344u);
            if (fn_01e2b08e(r_raw, lut24) < 0) {
                store_u32(kal, 12u, r_raw);
                store_u32(kal, 16u, r_raw);
            } else {
                store_u32(kal, 12u, lut24);
                store_u32(kal, 16u, lut24);
                uint32_t kout = fn_01e24110(kal + 4u, r_raw);
                ctx = (uint8_t *)load_ptr(g_ram_3ab0, 280u);
                store_u32(ctx, 552u, kout);
            }
            ready_for_lut = 0u;
            ctx[778] = 0u;
            store_u32(ctx, 552u, r_raw);
            r_filt = r_raw;
        } else {
            int32_t widx = (int32_t)load_s16(ctx, 776u);
            store_u32(ctx + 576u, (uint32_t)(widx << 2), r_raw);
            uint32_t diff_r = fn_01e2baa6(r_raw, load_u32(kal, 0u));
            int32_t widx2 = (int32_t)load_s16(ctx, 776u);
            store_u32(ctx + 676u, (uint32_t)(widx2 << 2), diff_r);

            uint16_t cur_w = load_u16(ctx, 776u);
            int16_t nxt_w = (int16_t)(cur_w + 1u);
            store_u16(ctx, 776u, (uint16_t)nxt_w);

            uint32_t full_ring = 0u;
            if (nxt_w >= 25) {
                store_u16(ctx, 776u, (uint16_t)(cur_w - 24u));
                ctx[778] = 1u;
                full_ring = 1u;
            } else if (ctx[778] != 0u) {
                full_ring = 1u;
            }

            uint8_t *ctx2;
            if (full_ring != 0u) {
                fn_01e24166(kal + 24u, 25, &var_f, &mean_f);
                ctx2 = (uint8_t *)load_ptr(g_ram_3ab0, 280u);
                fn_01e24166(ctx2 + 676u, 25, &var_f, &mean_f);
                ctx2 = (uint8_t *)load_ptr(g_ram_3ab0, 280u);
                ready_for_lut = 1u;
            } else {
                fn_01e24166(kal + 24u, (int32_t)nxt_w, &var_f, &mean_f);
                int32_t delta = (fn_01e2b08e(var_f, 1008981770u) < 0) ? 1 : -1; /* 0.01f */
                ctx2 = (uint8_t *)load_ptr(g_ram_3ab0, 280u);
                uint8_t *st780 = ctx2 + 780u;
                store_s32(st780, 4u, load_s32(st780, 4u) + delta);
                uint8_t *base_lut = (uint8_t *)load_ptr(ctx2, 8u);
                if (fn_01e2b092(load_u32(base_lut, 112u), mean_f) >= 1) {
                    store_u32(st780, 0u, load_u32(st780, 0u) + 1u);
                }
                ready_for_lut = 0u;
                if (fn_01e2b08e(load_u32(base_lut, 92u), mean_f) < 0 &&
                    ctx2[549] == 0u && load_u32(st780, 44u) != 1u) {
                    tk5_u32_cb_fn notify = load_u32_cb(st780, 36u);
                    if (notify != NULL) {
                        notify(1u);
                        ctx2 = (uint8_t *)load_ptr(g_ram_3ab0, 280u);
                    }
                    store_u32(ctx2, 824u, 1u);
                }
            }

            uint8_t *k548 = ctx2 + 548u;
            uint32_t gain;
            if (k548[1] != 0u) {
                gain = 1094713344u; /* 12.0f */
            } else if (load_ptr(ctx2, 12u) == load_ptr(ctx2, 8u)) {
                gain = 1086324736u; /* 6.0f */
            } else {
                gain = 1082549862u; /* 4.2f */
            }
            uint32_t scaled_v = fn_01e2b95c(gain, var_f);
            if (fn_01e2b092(scaled_v, 1094713344u) > 0) {
                scaled_v = 1094713344u;
            }
            var_f = scaled_v;
            store_u32(k548, 8u, scaled_v);
            store_u32(k548, 12u, 1094713344u);
            r_filt = fn_01e24110(k548 + 8u, r_raw);
            ctx = (uint8_t *)load_ptr(g_ram_3ab0, 280u);
            store_u32(ctx, 552u, r_filt);
        }

        /* Log beat R-value & current SpO2 */
        uint32_t beat_no = load_u32(ctx, 828u);
        store_u32(ctx, 828u, beat_no + 1u);
        int32_t spo2_cur = fn_01e2b57c(load_u32(ctx, 788u));
        int32_t r_raw_m = fn_01e2b57c(fn_01e2b95c(r_raw, 1148846080u));  /* * 1000.0f */
        int32_t r_flt_m = fn_01e2b57c(fn_01e2b95c(r_filt, 1148846080u)); /* * 1000.0f */
        fn_01e03886(ro_01e37fcb, beat_no, r_raw_m, r_flt_m, spo2_cur);

        if (ready_for_lut == 0u) {
            goto hold_report;
        }

        /* LUT lookup + linear interpolation (absorbed fn_01e24aae) */
        ctx = (uint8_t *)load_ptr(g_ram_3ab0, 280u);
        uint32_t *lut = (uint32_t *)load_ptr(ctx, 12u);
        uint32_t rv = load_u32(ctx, 552u);
        uint32_t spo2_f;

        if (fn_01e2b032(lut[30], rv) >= 0) {
            spo2_f = 1120272384u; /* 99.0f */
        } else {
            uint32_t hi_v = lut[30];
            uint32_t base_s = 1120272384u; /* 99.0f */
            spo2_f = 1116405760u;          /* 69.5f */
            for (int32_t i = 29; ; i--) {
                if (fn_01e2b08e(hi_v, rv) < 0) {
                    uint32_t lo_v = lut[i];
                    if (fn_01e2b032(lo_v, rv) >= 0) {
                        /* Absorbed fn_01e24aae */
                        uint32_t num = fn_01e2baa6(lo_v, rv);
                        uint32_t den = fn_01e2baa6(lo_v, hi_v);
                        spo2_f = fn_01e2ad0c(base_s, fn_01e2b3c2(num, den));
                        if (fn_01e2b08e(spo2_f, 0u) < 0) {
                            goto hold_report;
                        }
                        break;
                    }
                }
                if (i < 1) {
                    break;
                }
                base_s = fn_01e2ad0c(base_s, 3212836864u); /* -1.0f */
                hi_v = lut[i];
            }
        }

        /* SpO2 Kalman smoothing */
        uint8_t *skal = ctx + 788u;
        if (fn_01e2b08e(load_u32(skal, 0u), 1092616192u) < 0) { /* < 10.0f */
            store_u32(skal, 4u, 1058642330u);  /* 0.6f */
            store_u32(skal, 8u, 1092616192u);  /* 10.0f */
            store_u32(skal, 12u, spo2_f);
            store_u32(skal, 16u, spo2_f);
        } else {
            spo2_f = fn_01e24110(skal + 4u, spo2_f);
            ctx = (uint8_t *)load_ptr(g_ram_3ab0, 280u);
            rv = load_u32(ctx, 552u);
        }
        store_u32(ctx, 788u, spo2_f);

        int32_t spo2_i = fn_01e2b57c(spo2_f);
        if (spo2_i < 51) {
            goto hold_report;
        }
        uint32_t spo2_out;
        if (spo2_i > 99) {
            spo2_out = 99u;
        } else {
            if (spo2_i < 69) {
                goto hold_report;
            }
            spo2_out = (uint32_t)spo2_i;
        }

        if (fn_01e185b8() == 0u) {
            goto hold_report;
        }

        if (spo2_out != (uint32_t)g_ram_38b0[42]) {
            g_ram_38b0[42] = (uint8_t)spo2_out;
            ev[13] = (uint8_t)spo2_out;
            uint32_t rv_m = fn_01e2bd22(fn_01e2b95c(rv, 1148846080u));
            store_u16(ev, 8u, (uint16_t)rv_m);
            store_u32(ev, 0u, rv_m);
            load_ev_cb(dev, 16u)(2u, ev);
            store_u32(g_ram_3ab0, 284u, 0u);
        }
    }

hold_report:
    {
        uint8_t last_spo2 = g_ram_38b0[42];
        if (last_spo2 != 0u) {
            uint32_t hcnt = load_u32(g_ram_3ab0, 284u) + 1u;
            store_u32(g_ram_3ab0, 284u, hcnt);
            uint32_t fs_f = load_u32(g_ram_3ab0, 288u);
            uint32_t two_fs = fn_01e2ad0c(fs_f, fs_f);
            if (fn_01e2b092(fn_01e2bd84(hcnt), two_fs) >= 1) {
                store_u32(g_ram_3ab0, 284u, 0u);
                ev[13] = last_spo2;
                store_u16(ev, 8u, 0u);
                store_u32(ev, 0u, 0u);
                load_ev_cb(dev, 16u)(2u, ev);
            }
        }
    }
}

/* Absorbed Cluster C70 stubs (zero external references) */
void fn_01e246c8(void) {}
void fn_01e24aae(void) {}

/* =========================================================================
 * fn_01e24ade (10_text1_tu00.S:63510) — Feed SpO2 FIFO batch (with resampler)
 * ========================================================================= */
uint32_t fn_01e24ade(void *dev_ctx, const void *batch_ptr)
{
    uint8_t *dev = (uint8_t *)dev_ctx;
    const uint8_t *batch = (const uint8_t *)batch_ptr;
    uint32_t off[3] = { 0u, 0u, 0u };

    fn_01e0cc0c(dev_ctx, 17u, off);

    const uint8_t *samples = (const uint8_t *)load_ptr(
        (const uint8_t *)load_ptr(batch, 4u), 0u);
    uint8_t flags = ((const uint8_t *)load_ptr(dev, 12u))[30];

    for (uint32_t i = 0u; i < load_u32(batch, 0u); i++) {
        const uint8_t *s = samples + i * 20u;
        int32_t triple[3];
        triple[0] = (int32_t)(load_u32(s, 4u) + off[0]);
        triple[1] = (int32_t)(load_u32(s, 8u) + off[1]);
        int32_t ch2 = (int32_t)(load_u32(s, 0u) + off[2]);
        triple[2] = ((flags & 1u) != 0u) ? ch2 : triple[1];

        void *resamp = load_ptr(g_ram_3ab0, 276u);
        if (resamp != NULL) {
            uint32_t out_cnt = 0u;
            fn_01e16fce(resamp, 1u, triple, 1u, &out_cnt);
            for (uint32_t j = 0u; j < out_cnt; j++) {
                uint8_t *r = (uint8_t *)load_ptr(g_ram_3ab0, 276u);
                uint8_t *ob = (uint8_t *)load_ptr(r, 72u) + j * 12u;
                int32_t v0 = fn_01e2b57c(load_u32(ob, 0u));
                int32_t v1 = fn_01e2b57c(load_u32(ob, 4u));
                int32_t v2 = fn_01e2b57c(load_u32(ob, 8u));
                fn_01e241dc(dev_ctx, v0, v1, v2);
            }
        } else {
            fn_01e241dc(dev_ctx, triple[0], triple[1], triple[2]);
        }
    }

    return 0u;
}

/* =========================================================================
 * fn_01e24ba8 (10_text1_tu00.S:63602) — Close / free SpO2 algorithm state
 * ========================================================================= */
uint32_t fn_01e24ba8(void *unused, uint32_t *out_mask)
{
    (void)unused;
    fn_01e16cfa(load_ptr(g_ram_3ab0, 260u));
    fn_01e16cfa(load_ptr(g_ram_3ab0, 264u));
    fn_01e16cfa(load_ptr(g_ram_3ab0, 268u));
    store_ptr(g_ram_3ab0, 264u, NULL);
    store_ptr(g_ram_3ab0, 268u, NULL);
    store_ptr(g_ram_3ab0, 260u, NULL);

    fn_01e23bf6(load_ptr(g_ram_3ab0, 272u));
    store_ptr(g_ram_3ab0, 272u, NULL);

    fn_01e16d20(load_ptr(g_ram_3ab0, 276u));
    store_ptr(g_ram_3ab0, 276u, NULL);

    *out_mask = 32u;

    void *ctx = load_ptr(g_ram_3ab0, 280u);
    if (ctx != NULL) {
        fn_01e15bd4(ctx);
        store_ptr(g_ram_3ab0, 280u, NULL);
        return 0u;
    }
    return 11u;
}

/* =========================================================================
 * fn_01e24c08 (10_text1_tu00.S:63657) — Open / init sport/pedometer algo
 * Absorbs Cluster C71: fn_01e24d6e (return 7 on OOM).
 * ========================================================================= */
uint32_t fn_01e24c08(void *dev_ctx, uint32_t *out_mask)
{
    uint32_t fs_f32 = 0u;
    fn_01e0cc0c(dev_ctx, 2u, &fs_f32);

    if (fn_01e2b08e(fs_f32, 1092616192u) < 0) { /* < 10.0f */
        return 5u;
    }
    if (fn_01e2b092(fs_f32, 1125515264u) > 0) { /* > 150.0f */
        return 5u;
    }

    uint8_t *obj = (uint8_t *)load_ptr(g_ram_3ab0, 300u);
    if (obj != NULL) {
        fn_01e16e6a(load_ptr(obj, 56u));
        obj = (uint8_t *)load_ptr(g_ram_3ab0, 300u);
    } else {
        obj = (uint8_t *)fn_01e19a8e(1u, 232u);
        store_ptr(g_ram_3ab0, 300u, obj);
        if (obj == NULL) {
            /* Absorbed C71: fn_01e24d6e */
            return 7u;
        }
    }

    rom_memset(obj, 0, 232u);

    uint8_t *dev = (uint8_t *)dev_ctx;
    uint8_t *dev0 = (uint8_t *)load_ptr(dev, 0u);
    const uint8_t *cfg = (load_u32(dev0, 24u) == 2u) ? ro_01e39a1c : ro_01e39a4c;

    obj = (uint8_t *)load_ptr(g_ram_3ab0, 300u);
    store_ptr(obj, 4u, (void *)(uintptr_t)cfg);
    void *ring = fn_01e1af74(load_u32(cfg, 28u));
    obj = (uint8_t *)load_ptr(g_ram_3ab0, 300u);
    store_ptr(obj, 56u, ring);

    uint8_t *s144 = obj + 144u;
    store_ptr(s144, 80u, dev_ctx);
    store_u32(s144, 20u, fs_f32);
    store_u16(s144, 50u, (uint16_t)fn_01e2bd22(fs_f32));
    store_u32(s144, 60u, 3212836864u); /* -1.0f */

    uint8_t *s212 = obj + 212u;
    s212[0] = 0u;
    store_u32(s144, 40u, 0u);
    store_u32(s144, 44u, 0u);
    obj[180] = 0u;
    store_u16(s144, 26u, 0u);
    store_u32(s144, 8u, 3472883712u);  /* -1e9f */
    store_u32(s144, 12u, 1325400064u); /* +1e9f */
    store_u32(s144, 56u, 1140457472u); /* 500.0f */
    s212[1] = 30u;
    store_u32(s144, 64u, 1140457472u); /* 500.0f */

    uint32_t d1 = fn_01e2b3c2(1133903872u,
                              fn_01e2b3c2(fs_f32, 1092616192u)); /* 300 / (fs / 10) */
    store_u16(s144, 2u, (uint16_t)fn_01e2bd22(d1));
    store_u16(s144, 0u, (uint16_t)fn_01e2bd22(fn_01e2b95c(fs_f32, 1084227584u))); /* fs * 5 */

    uint8_t *dev12 = (uint8_t *)load_ptr(dev, 12u);
    s212[18] = dev12[61];

    fn_01e1ad62(obj + 8u, 1u, 5u, fs_f32,
                load_u32((const uint8_t *)load_ptr(obj, 4u), 4u));
    obj = (uint8_t *)load_ptr(g_ram_3ab0, 300u);
    fn_01e1ad62(obj + 68u, 0u, 5u, load_u32(obj, 164u),
                load_u32((const uint8_t *)load_ptr(obj, 4u), 0u));

    obj = (uint8_t *)load_ptr(g_ram_3ab0, 300u);
    int32_t win = fn_01e2b57c(
        fn_01e2b3c2(load_u32(obj, 164u),
                    load_u32((const uint8_t *)load_ptr(obj, 4u), 16u)));
    fn_01e24bf8(obj + 128u, win);

    *out_mask = 1u;
    return 0u;
}

/* Absorbed Cluster C71 stub (zero external references) */
void fn_01e24d6e(void) {}

/* =========================================================================
 * fn_01e24d72 (10_text1_tu00.S:63795) — Close / free sport/pedometer algo
 * ========================================================================= */
uint32_t fn_01e24d72(void *unused, uint32_t *out_mask)
{
    (void)unused;
    uint8_t *obj = (uint8_t *)load_ptr(g_ram_3ab0, 300u);
    if (obj != NULL) {
        fn_01e16d20(load_ptr(obj, 0u));
        obj = (uint8_t *)load_ptr(g_ram_3ab0, 300u);
        fn_01e16e6a(load_ptr(obj, 56u));
        fn_01e15bd4(load_ptr(g_ram_3ab0, 300u));
        store_ptr(g_ram_3ab0, 300u, NULL);
        *out_mask = 1u;
    }
    return 0u;
}

/* =========================================================================
 * fn_01e24e26 (10_text1_tu00.S:63876) — Process one accel triple (sport/steps)
 * Absorbs Cluster C72: fn_01e253aa & fn_01e255ba (step state machine).
 * ========================================================================= */
void fn_01e24e26(void *dev_ctx, const int16_t *xyz)
{
    uint8_t *dev = (uint8_t *)dev_ctx;
    uint32_t ev_w[11];
    uint8_t *ev = (uint8_t *)(void *)ev_w;

    uint8_t *obj = (uint8_t *)load_ptr(g_ram_3ab0, 300u);
    store_u32(obj, 64u, load_u32(obj, 64u) + 1u);

    int32_t dx = fn_01e2a982((int32_t)xyz[0] - (int32_t)load_s16(obj, 118u));
    obj = (uint8_t *)load_ptr(g_ram_3ab0, 300u);
    int32_t thresh = (int32_t)load_s16(obj, 146u);
    uint32_t moved = 0u;
    if (dx >= thresh) {
        moved = 1u;
    } else {
        int32_t dy = fn_01e2a982((int32_t)xyz[1] - (int32_t)load_s16(obj, 122u));
        obj = (uint8_t *)load_ptr(g_ram_3ab0, 300u);
        if (dy >= (int32_t)load_s16(obj, 146u)) {
            moved = 1u;
        } else {
            int32_t dz = fn_01e2a982((int32_t)xyz[2] - (int32_t)load_s16(obj, 126u));
            obj = (uint8_t *)load_ptr(g_ram_3ab0, 300u);
            if (dz >= (int32_t)load_s16(obj, 146u)) {
                moved = 1u;
            }
        }
    }

    uint32_t still_cnt;
    if (moved == 0u) {
        still_cnt = load_u32(obj, 140u) + 1u;
        store_u32(obj, 140u, still_cnt);
    } else {
        still_cnt = 0u;
        store_u32(obj, 140u, 0u);
        if (obj[228] != 0u) {
            ev[18] = 0u;
            uint8_t *owner = (uint8_t *)load_ptr(obj, 224u);
            load_ev_cb(owner, 16u)(20u, ev);
            obj = (uint8_t *)load_ptr(g_ram_3ab0, 300u);
            still_cnt = load_u32(obj, 140u);
        }
    }

    /* Shift last-sample history */
    store_u16(obj, 118u, load_u16(obj, 116u));
    store_u16(obj, 116u, (uint16_t)xyz[0]);
    store_u16(obj, 122u, load_u16(obj, 120u));
    store_u16(obj, 120u, (uint16_t)xyz[1]);
    store_u16(obj, 126u, load_u16(obj, 124u));
    store_u16(obj, 124u, (uint16_t)xyz[2]);

    uint32_t still_lim = (uint32_t)load_u16(obj, 144u);
    if (still_cnt > still_lim) {
        if (still_cnt != still_lim + 1u) {
            return;
        }
        store_u16(obj, 172u, 0u);
        store_u16(obj, 196u, 0u);
        store_u32(obj, 204u, 3212836864u); /* -1.0f */
        store_u16(obj, 192u, 0u);
        store_u16(obj, 168u, 0u);
        store_u16(obj, 170u, 0u);
        obj[180] = 0u;
        obj[212] = 0u;
        store_u16(obj, 174u, 0u);
        obj[183] = 0u;
        obj[182] = 0u;
        store_u32(obj, 160u, 0u);
        obj[214] = 0u;
        obj[215] = 0u;
        store_u32(obj, 152u, 3472883712u);
        store_u32(obj, 156u, 1325400064u);
        fn_01e182ec(load_ptr(obj, 56u));

        obj = (uint8_t *)load_ptr(g_ram_3ab0, 300u);
        store_u16(obj, 60u, 0u);
        store_u16(obj, 62u, 0u);
        fn_01e1ad62(obj + 8u, 1u, 5u, load_u32(obj, 164u),
                    load_u32((const uint8_t *)load_ptr(obj, 4u), 4u));
        obj = (uint8_t *)load_ptr(g_ram_3ab0, 300u);
        fn_01e1ad62(obj + 68u, 0u, 5u, load_u32(obj, 164u),
                    load_u32((const uint8_t *)load_ptr(obj, 4u), 0u));
        obj = (uint8_t *)load_ptr(g_ram_3ab0, 300u);
        int32_t win = fn_01e2b57c(
            fn_01e2b3c2(load_u32(obj, 164u),
                        load_u32((const uint8_t *)load_ptr(obj, 4u), 16u)));
        fn_01e24bf8(obj + 128u, win);

        rom_memset(ev, 0, 44u);
        load_ev_cb(dev, 16u)(7u, ev);

        obj = (uint8_t *)load_ptr(g_ram_3ab0, 300u);
        obj[228] = 1u;
        ev[18] = 1u;
        uint8_t *owner = (uint8_t *)load_ptr(obj, 224u);
        load_ev_cb(owner, 16u)(20u, ev);
        return;
    }

    obj[228] = 0u;

    /* Magnitude - 1g (1000 mg -> -1000.0f = 3296329728) -> LPF -> HPF */
    uint32_t fx = fn_01e2b602((int32_t)xyz[0]);
    uint32_t fy = fn_01e2b602((int32_t)xyz[1]);
    uint32_t fz = fn_01e2b602((int32_t)xyz[2]);
    uint32_t sum_sq = fn_01e2ad0c(
        fn_01e2ad0c(fn_01e2b95c(fx, fx), fn_01e2b95c(fy, fy)),
        fn_01e2b95c(fz, fz));
    uint32_t mag = fn_01e2ad0c(fn_01e27410(sum_sq), 3296329728u); /* -1000.0f */

    obj = (uint8_t *)load_ptr(g_ram_3ab0, 300u);
    uint32_t lpf_out = fn_01e17566(obj + 68u, obj + 100u, obj + 108u, mag);
    obj = (uint8_t *)load_ptr(g_ram_3ab0, 300u);
    uint32_t hpf_out = fn_01e17566(obj + 8u, obj + 40u, obj + 48u, lpf_out);

    /* Running mean update */
    uint32_t n_acc = load_u32(obj, 132u) + 1u;
    store_u32(obj, 132u, n_acc);
    uint32_t mean_old = load_u32(obj, 136u);
    uint32_t diff_m = fn_01e2baa6(hpf_out, mean_old);
    uint32_t cap_n = load_u32(obj, 128u);
    if (n_acc >= cap_n) {
        n_acc = cap_n;
    }
    uint32_t mean_new = fn_01e2ad0c(
        mean_old, fn_01e2b3c2(diff_m, fn_01e2bd84(n_acc)));
    store_u32(obj, 136u, mean_new);

    obj[182] = (uint8_t)(obj[182] + 1u);

    /* Track min/max over 1-second window */
    uint32_t cur_max = load_u32(obj, 152u);
    if (fn_01e2b092(hpf_out, cur_max) >= 1) {
        store_u32(obj, 152u, hpf_out);
        cur_max = hpf_out;
    }
    uint32_t cur_min = load_u32(obj, 156u);
    if (fn_01e2b08e(hpf_out, cur_min) < 0) {
        store_u32(obj, 156u, hpf_out);
        cur_min = hpf_out;
    }

    uint16_t pp_cnt = (uint16_t)(load_u16(obj, 172u) + 1u);
    store_u16(obj, 172u, pp_cnt);
    if ((int32_t)(int16_t)pp_cnt == (int32_t)load_u16(obj, 194u)) {
        store_u16(obj, 172u, 0u);
        uint32_t vpp_f = fn_01e2baa6(cur_max, cur_min);
        store_u32(obj, 160u, vpp_f);
        store_u32(obj, 152u, 3472883712u);
        store_u32(obj, 156u, 1325400064u);
        if (fn_01e2b08e(load_u32(obj, 204u), 0u) < 0) {
            store_u32(obj, 204u, 0u);
        }
        fn_01e07650(vpp_f, 1061997773u, (uint32_t *)(void *)(obj + 204u)); /* 0.8f */
        uint32_t ema_vpp = load_u32(obj, 204u);
        obj = (uint8_t *)load_ptr(g_ram_3ab0, 300u);
        store_u32(obj, 200u, ema_vpp);
        store_u16(obj, 196u, (uint16_t)fn_01e2bd22(ema_vpp));
        uint32_t floor_v = load_u32(obj, 208u);
        if (fn_01e2b08e(ema_vpp, floor_v) < 0) {
            store_u32(obj, 200u, floor_v);
        }
        fn_01e24da6();
        obj = (uint8_t *)load_ptr(g_ram_3ab0, 300u);
    }

    /* Zero-crossing peak detector + absorbed C72 (fn_01e253aa & fn_01e255ba) */
    uint8_t *s212 = obj + 212u;
    if (fn_01e2b08e(hpf_out, mean_new) < 0) {
        s212[3] = 1u;
    } else if (s212[3] != 0u) {
        uint8_t *s168 = obj + 168u;
        uint8_t *s56 = obj + 56u;
        uint32_t amp_thresh = fn_01e2b3c2(
            fn_01e2b95c(load_u32(s168, 32u), 1082130432u), /* * 4.0f */
            1092616192u);                                  /* / 10.0f */
        if (fn_01e2b092(load_u32(s56, 104u), amp_thresh) >= 1) {
            store_u16(s168, 24u, 0u);
            if (s212[0] == 0u) {
                s168[12] = 1u;
                s168[13] = 0u;
                s168[14] = 0u;
                s212[0] = 1u;
                store_u16(s168, 2u, 0u);
                goto clear_zcross;
            }

            uint8_t cur_dt = s168[14];
            uint8_t prev_dt = s168[15];
            if (cur_dt != 0u && prev_dt != 0u) {
                uint32_t cand_cad = fn_01e2b3c2(
                    fn_01e2b95c(load_u32(s56, 108u), 1123024896u), /* fs * 120.0f */
                    fn_01e2b602((int32_t)((uint32_t)cur_dt + (uint32_t)prev_dt)));
                if (fn_01e177ea(load_ptr(s56, 0u), cand_cad) != 0u) {
                    obj = (uint8_t *)load_ptr(g_ram_3ab0, 300u);
                    uint8_t *ring0 = (uint8_t *)load_ptr(s56, 0u);
                    uint8_t *cfg = (uint8_t *)load_ptr(obj, 4u);
                    uint32_t std_val = load_u32(ring0, 8u);
                    uint32_t scale = (s212[0] == 2u) ? load_u32(cfg, 36u) : 1065353216u;
                    uint32_t lim = fn_01e2b95c(load_u32(cfg, 24u), scale);
                    if (fn_01e2b08e(std_val, lim) < 0) {
                        store_u16(s56, 6u, 0u);
                        store_u16(s56, 4u, (uint16_t)(load_u16(s56, 4u) + 1u));
                    } else {
                        store_u16(s56, 4u, 0u);
                        store_u16(s56, 6u, (uint16_t)(load_u16(s56, 6u) + 1u));
                    }
                } else {
                    obj = (uint8_t *)load_ptr(g_ram_3ab0, 300u);
                }
            }

            uint32_t two_fs = fn_01e2ad0c(load_u32(obj, 164u), load_u32(obj, 164u));
            uint32_t min_dt = fn_01e2bd22(fn_01e2b95c(two_fs, 1040187392u)); /* 0.125f * 2*fs */
            uint32_t dt_now = (uint32_t)s168[14];
            if (dt_now < min_dt) {
                if (s212[0] == 2u) {
                    uint8_t bad = (uint8_t)(s168[13] + 1u);
                    s168[13] = bad;
                    if (bad >= 5u) {
                        fn_01e182ec(load_ptr(s56, 0u));
                        store_u16(s56, 4u, 0u);
                        store_u16(s56, 6u, 0u);
                        s168[13] = 0u;
                        s212[0] = 1u;
                        s168[12] = 1u;
                        store_u16(s168, 0u, 0u);
                        s168[15] = 0u;
                        store_u16(s168, 2u, 0u);
                        s168[14] = 0u;
                    }
                }
            } else if (dt_now <= fn_01e2bd22(two_fs)) {
                /* Absorbed C72: fn_01e253aa & fn_01e255ba */
                s168[13] = 0u;
                uint8_t st = s212[0];
                if (st == 2u) {
                    s168[12] = 0u;
                    uint32_t cad = fn_01e2b3c2(
                        fn_01e2b95c(load_u32(s56, 108u), 1123024896u),
                        fn_01e2b602((int32_t)((uint32_t)s168[15] + dt_now)));
                    fn_01e07650(cad, 1036831949u, (uint32_t *)(void *)(s56 + 92u));
                    store_u16(s168, 0u, (uint16_t)fn_01e2b57c(load_u32(s56, 92u)));

                    obj = (uint8_t *)load_ptr(g_ram_3ab0, 300u);
                    uint8_t *cfg = (uint8_t *)load_ptr(obj, 4u);
                    if ((int32_t)load_u16(s56, 6u) >= load_s32(cfg, 44u)) {
                        fn_01e182ec(load_ptr(s56, 0u));
                        store_u16(s56, 4u, 0u);
                        store_u16(s56, 6u, 0u);
                        s168[13] = 0u;
                        s212[0] = 1u;
                        s168[12] = 1u;
                        store_u16(s168, 0u, 0u);
                        s168[15] = 0u;
                        store_u16(s168, 2u, 0u);
                        s168[14] = 0u;
                        store_u32(s168, 36u, 3212836864u); /* -1.0f */
                        goto clear_zcross;
                    }
                    store_u16(s168, 2u, (uint16_t)(load_u16(s168, 2u) + 1u));
                    store_u32(s168, 16u, load_u32(s168, 16u) + 1u);
                    uint32_t spd = fn_01e2b3c2(
                        fn_01e2b3c2(
                            fn_01e2b95c(load_u32(s56, 104u), load_u32(s56, 108u)),
                            fn_01e2b602((int32_t)((uint32_t)s168[14] + (uint32_t)s168[15]))),
                        1114636288u); /* / 60.0f */
                    fn_01e07650(spd, 1036831949u, (uint32_t *)(void *)(s56 + 120u));
                    store_u16(s168, 6u, (uint16_t)fn_01e2bd22(load_u32(s56, 120u)));
                } else if (st == 1u) {
                    uint8_t cand_n = (uint8_t)(s168[12] + 1u);
                    s168[12] = cand_n;
                    if (cand_n >= 6u) {
                        uint8_t *ring0 = (uint8_t *)load_ptr(s56, 0u);
                        uint32_t std_val = load_u32(ring0, 8u);
                        if (fn_01e2b032(std_val, 0u) >= 0 &&
                            fn_01e2b08e(std_val, 1092616192u) < 0) {
                            store_u32(s168, 16u, load_u32(s168, 16u) + 1u);
                        }
                    }

                    uint8_t *cfg = (uint8_t *)load_ptr(obj, 4u);
                    uint32_t promote = 0u;
                    if ((int32_t)cand_n >= load_s32(cfg, 40u)) {
                        if ((int32_t)load_u16(s56, 4u) >= load_s32(cfg, 32u)) {
                            promote = 1u;
                        } else {
                            uint32_t half_lim = fn_01e2b95c(load_u32(cfg, 24u), 1056964608u);
                            uint8_t *ring0 = (uint8_t *)load_ptr(s56, 0u);
                            if (fn_01e2b08e(load_u32(ring0, 8u), half_lim) < 0) {
                                promote = 1u;
                            }
                        }
                    }

                    if (promote != 0u) {
                        s212[0] = 2u;
                        store_u16(s168, 2u, (uint16_t)cand_n);
                        s168[12] = 0u;
                        uint32_t cad = fn_01e2b3c2(
                            fn_01e2b95c(load_u32(s56, 108u), 1123024896u),
                            fn_01e2b602((int32_t)((uint32_t)s168[15] + dt_now)));
                        fn_01e07650(cad, 1036831949u, (uint32_t *)(void *)(s56 + 92u));
                        store_u16(s168, 0u, (uint16_t)fn_01e2b57c(load_u32(s56, 92u)));
                        uint32_t spd = fn_01e2b3c2(
                            fn_01e2b3c2(
                                fn_01e2b95c(load_u32(s56, 104u), load_u32(s56, 108u)),
                                fn_01e2b602((int32_t)((uint32_t)s168[14] + (uint32_t)s168[15]))),
                            1114636288u);
                        fn_01e07650(spd, 1036831949u, (uint32_t *)(void *)(s56 + 120u));
                        store_u16(s168, 6u, (uint16_t)fn_01e2bd22(load_u32(s56, 120u)));
                    } else {
                        uint32_t q = (uint32_t)s212[1] / 6u;
                        if ((uint32_t)cand_n == q) {
                            uint32_t fs_v = load_u32(s56, 108u);
                            uint32_t denom = fn_01e2b602((int32_t)((uint32_t)s168[15] + dt_now));
                            uint32_t cad = fn_01e2b3c2(
                                fn_01e2b95c(fs_v, 1123024896u), denom);
                            store_u32(s56, 92u, cad);
                            store_u16(s168, 0u, (uint16_t)fn_01e2b57c(cad));
                            uint32_t spd = fn_01e2b3c2(
                                fn_01e2b3c2(fn_01e2b95c(fs_v, load_u32(s56, 104u)), denom),
                                1114636288u);
                            store_u32(s56, 120u, spd);
                            store_u16(s168, 6u, (uint16_t)fn_01e2bd22(spd));
                        } else if ((uint32_t)cand_n > (q & 0xFFu)) {
                            /* Absorbed C72: fn_01e255ba */
                            uint32_t cad = fn_01e2b3c2(
                                fn_01e2b95c(load_u32(s56, 108u), 1123024896u),
                                fn_01e2b602((int32_t)((uint32_t)s168[15] + dt_now)));
                            fn_01e07650(cad, 1036831949u, (uint32_t *)(void *)(s56 + 92u));
                            store_u16(s168, 0u, (uint16_t)fn_01e2b57c(load_u32(s56, 92u)));
                            uint32_t spd = fn_01e2b3c2(
                                fn_01e2b3c2(
                                    fn_01e2b95c(load_u32(s56, 104u), load_u32(s56, 108u)),
                                    fn_01e2b602((int32_t)((uint32_t)s168[14] + (uint32_t)s168[15]))),
                                1114636288u);
                            fn_01e07650(spd, 1036831949u, (uint32_t *)(void *)(s56 + 120u));
                            store_u16(s168, 6u, (uint16_t)fn_01e2bd22(load_u32(s56, 120u)));

                            uint8_t *obj2 = (uint8_t *)load_ptr(g_ram_3ab0, 300u);
                            uint8_t *cfg2 = (uint8_t *)load_ptr(obj2, 4u);
                            if ((int32_t)load_u16(s56, 4u) >= load_s32(cfg2, 32u)) {
                                s212[0] = 2u;
                                store_u16(s168, 2u, (uint16_t)s168[12]);
                                s168[12] = 0u;
                            }
                        }
                    }
                }
                s168[15] = s168[14];
                s168[14] = 0u;
                obj = (uint8_t *)load_ptr(g_ram_3ab0, 300u);
            } else {
                fn_01e182ec(load_ptr(s56, 0u));
                store_u16(s56, 4u, 0u);
                store_u16(s56, 6u, 0u);
                s168[13] = 0u;
                s212[0] = 1u;
                s168[12] = 1u;
                s168[14] = 0u;
                store_u16(s168, 0u, 0u);
                s168[15] = 0u;
                store_u16(s168, 2u, 0u);
            }
        }
clear_zcross:
        obj[215] = 0u;
    }

    /* Timeout reset or emit step event */
    uint8_t *s164 = obj + 164u;
    uint16_t idle_n = (uint16_t)(load_u16(s164, 28u) + 1u);
    store_u16(s164, 28u, idle_n);
    uint32_t two_fs = fn_01e2ad0c(load_u32(s164, 0u), load_u32(s164, 0u));
    if ((uint32_t)idle_n == (fn_01e2bd22(two_fs) << 1)) {
        store_u16(s164, 28u, 0u);
        store_u16(s164, 4u, 0u);
        store_u16(s164, 6u, 0u);
        s164[16] = 0u;
        obj[212] = 0u;
        store_u16(s164, 10u, 0u);
        s164[19] = 0u;
        s164[18] = 0u;
        fn_01e182ec(load_ptr(obj, 56u));
        obj = (uint8_t *)load_ptr(g_ram_3ab0, 300u);
        store_u16(obj, 60u, 0u);
        store_u16(obj, 62u, 0u);
        fn_01e24da6();
        rom_memset(ev, 0, 44u);
        obj = (uint8_t *)load_ptr(g_ram_3ab0, 300u);
        store_u16(ev, 16u, (uint16_t)fn_01e2bd22(load_u32(obj, 160u)));
        load_ev_cb(dev, 16u)(7u, ev);
        return;
    }

    int32_t step_delta = (int32_t)load_s16(obj, 170u);
    store_u16(s164, 6u, 0u);
    if ((uint16_t)step_delta == 0u) {
        return;
    }

    store_u32(s164, 24u, load_u32(s164, 24u) + (uint32_t)step_delta);
    uint8_t *dev0 = (uint8_t *)load_ptr(dev, 0u);
    uint8_t *user_info = (uint8_t *)load_ptr(dev0, 8u);
    if (user_info == NULL) {
        return;
    }
    tk5_ev_cb_fn cb = load_ev_cb(dev, 16u);
    if (cb == NULL) {
        return;
    }

    store_s32(ev, 0u, step_delta);
    uint32_t stride_k = (user_info[3] == 0u) ? 998767801u : 998724851u;
    uint32_t stride = fn_01e2b95c(stride_k, fn_01e2bd84((uint32_t)user_info[0]));
    int32_t cadence = (int32_t)load_s16(obj, 168u);
    uint32_t cad_k = (cadence <= 140) ? 1063675494u : 1068708659u; /* 0.9f / 1.4f */
    uint32_t step_m = fn_01e2b95c(stride, cad_k);
    uint32_t step_f = fn_01e2b602((int32_t)(int16_t)step_delta);
    store_u32(ev, 4u, fn_01e2b95c(step_f, step_m));

    uint32_t weight = (uint32_t)user_info[1];
    if (weight >= 16u) {
        uint32_t cal_k = (cadence <= 140) ? 1065353216u : 1067030938u; /* 1.0f / 1.2f */
        uint32_t sf_w = fn_01e2b95c(step_f, cal_k);
        uint32_t per_step = fn_01e2ad0c(
            fn_01e2b95c(fn_01e2b602((int32_t)weight - 15), 976595569u),
            1002515160u);
        store_u32(ev, 8u, fn_01e2b95c(per_step, sf_w));
    }

    store_u16(ev, 12u, (uint16_t)cadence);
    store_u16(ev, 14u, load_u16(s164, 10u));
    store_u16(ev, 16u, load_u16(s164, 32u));
    cb(7u, ev);
}

/* Absorbed Cluster C72 stubs (zero external references) */
void fn_01e253aa(void) {}
void fn_01e255ba(void) {}

/* =========================================================================
 * fn_01e25650 (10_text1_tu00.S:64642) — Feed sport/pedometer accel batch
 * ========================================================================= */
uint32_t fn_01e25650(void *dev_ctx, const void *batch_ptr)
{
    uint8_t *obj = (uint8_t *)load_ptr(g_ram_3ab0, 300u);
    if (obj[230] == 0u && g_ram_3ab0[248] != 0u) {
        return 0u;
    }

    const uint8_t *batch = (const uint8_t *)batch_ptr;
    const uint8_t *in_ptr = (const uint8_t *)load_ptr(
        (const uint8_t *)load_ptr(batch, 4u), 0u);
    void *resamp = load_ptr(obj, 0u);

    if (resamp != NULL) {
        uint32_t out_cnt = 0u;
        fn_01e16fce(resamp, 0u, in_ptr, load_u32(batch, 0u), &out_cnt);
        for (uint32_t i = 0u; i < out_cnt; i++) {
            uint8_t *o = (uint8_t *)load_ptr(g_ram_3ab0, 300u);
            uint8_t *r = (uint8_t *)load_ptr(o, 0u);
            uint8_t *f = (uint8_t *)load_ptr(r, 72u) + i * 12u;
            int16_t triple[3];
            triple[0] = (int16_t)fn_01e2b57c(load_u32(f, 0u));
            triple[1] = (int16_t)fn_01e2b57c(load_u32(f, 4u));
            triple[2] = (int16_t)fn_01e2b57c(load_u32(f, 8u));
            fn_01e24e26(dev_ctx, triple);
        }
    } else {
        uint32_t n = load_u32(batch, 0u);
        for (uint32_t i = 0u; i < n; i++) {
            fn_01e24e26(dev_ctx, (const int16_t *)(const void *)(in_ptr + i * 6u));
        }
    }

    return 0u;
}

/* =========================================================================
 * fn_01e256e0 (10_text1_tu00.S:64710) — Linear resampler lrint(double) wrapper
 * ========================================================================= */
int32_t fn_01e256e0(uint64_t x)
{
    return fn_01e2726a(x);
}

/* =========================================================================
 * fn_01e256e4 (10_text1_tu00.S:64718) — Fractional part in [0.0, 1.0)
 * ========================================================================= */
uint64_t fn_01e256e4(uint64_t x)
{
    uint64_t rounded = fn_01e2b5c8(fn_01e256e0(x));
    uint64_t rem = fn_01e2ba9e(x, rounded);
    int32_t cmp = fn_01e2afec(rem, 0ull);
    uint64_t plus1 = fn_01e2a9fe(rem, make_d64(0u, 1072693248u)); /* +1.0 */
    return (cmp < 0) ? plus1 : rem;
}

/* =========================================================================
 * fn_01e25728 (10_text1_tu00.S:64753) — Linear multi-channel float32 resampler
 * ========================================================================= */
uint32_t fn_01e25728(void *state_ptr, void *data_ptr)
{
    uint8_t *st = (uint8_t *)state_ptr;
    uint8_t *dt = (uint8_t *)data_ptr;
    int32_t in_frames = load_s32(dt, 8u);
    if (in_frames < 1) {
        return 0u;
    }

    uint8_t *priv = (uint8_t *)load_ptr(st, 48u);
    if (priv == NULL) {
        return 5u;
    }

    int32_t ch = load_s32(st, 24u);
    if (priv[4] == 0u) {
        uint32_t *src = (uint32_t *)load_ptr(dt, 0u);
        uint32_t *dst = (uint32_t *)load_ptr(priv, 24u);
        for (int32_t i = 0; i < ch; i++) {
            dst[i] = src[i];
        }
        priv[4] = 1u;
    }

    store_s32(priv, 8u, ch * in_frames);
    store_s32(priv, 16u, ch * load_s32(dt, 12u));
    store_s32(priv, 20u, 0);
    store_s32(priv, 12u, 0);

    uint64_t ratio = load_d64(st, 4u);
    if (fn_01e2afec(ratio, make_d64(0u, 1064304640u)) < 0) { /* < 1/256 */
        return 22u;
    }
    if (fn_01e2aff0(ratio, make_d64(0u, 1081081856u)) > 0) { /* > 256.0 */
        return 22u;
    }

    const uint64_t d_one = make_d64(0u, 1072693248u);
    const uint64_t d_eps = make_d64(210911779u, 1002937505u); /* 1e-20 */
    uint64_t pos = load_d64(st, 12u);

    /* Phase 1: interpolate between priv->last_frame and dt->data_in[0] while pos < 1.0 */
    while (fn_01e2afec(pos, d_one) <= -1) {
        int32_t out_len = load_s32(priv, 16u);
        if (load_s32(priv, 20u) >= out_len) {
            break;
        }
        uint64_t lim = fn_01e2a9fe(
            fn_01e2b5c8(load_s32(priv, 12u)),
            fn_01e2b68a(fn_01e2a9fe(pos, d_one), fn_01e2b5c8(ch)));
        if (fn_01e2af24(lim, fn_01e2b5c8(load_s32(priv, 8u))) >= 0) {
            break;
        }

        if (out_len >= 1) {
            uint64_t st_ratio = load_d64(st, 4u);
            uint64_t dt_ratio = load_d64(dt, 28u);
            if (fn_01e2aff0(fn_01e26f3a(fn_01e2ba9e(st_ratio, dt_ratio)), d_eps) >= 1) {
                uint64_t delta = fn_01e2ba9e(dt_ratio, st_ratio);
                uint64_t step = fn_01e2b094(
                    fn_01e2b68a(fn_01e2b5c8(load_s32(priv, 20u)), delta),
                    fn_01e2b5c8(load_s32(priv, 16u)));
                ratio = fn_01e2a9fe(st_ratio, step);
            }
        }

        ch = load_s32(st, 24u);
        for (int32_t c = 0; c < ch; c++) {
            uint32_t *last_p = (uint32_t *)load_ptr(priv, 24u);
            uint32_t *in_p   = (uint32_t *)load_ptr(dt, 0u);
            uint64_t v0 = fn_01e2bcca(last_p[c]);
            uint64_t v1 = fn_01e2bcca(in_p[c]);
            uint32_t out_v = fn_01e2bdd8(
                fn_01e2a9fe(v0, fn_01e2b68a(pos, fn_01e2ba9e(v1, v0))));
            int32_t oidx = load_s32(priv, 20u);
            uint32_t *out_p = (uint32_t *)load_ptr(dt, 4u);
            out_p[oidx] = out_v;
            store_s32(priv, 20u, oidx + 1);
        }

        pos = fn_01e2a9fe(pos, fn_01e2b094(d_one, ratio));
    }

    /* Phase 2: main buffer interpolation */
    uint64_t frac = fn_01e256e4(pos);
    uint64_t int_part = fn_01e2ba9e(pos, frac);
    int32_t in_idx;
    int32_t out_idx;
    int32_t in_len;

    for (;;) {
        ch = load_s32(st, 24u);
        int32_t adv = fn_01e256e0(int_part);
        in_idx = load_s32(priv, 12u) + adv * ch;
        store_s32(priv, 12u, in_idx);
        int32_t out_len = load_s32(priv, 16u);
        out_idx = load_s32(priv, 20u);
        if (out_idx >= out_len) {
            in_len = load_s32(priv, 8u);
            break;
        }
        uint64_t need = fn_01e2a9fe(
            fn_01e2b5c8(in_idx),
            fn_01e2b68a(frac, fn_01e2b5c8(load_s32(st, 24u))));
        in_len = load_s32(priv, 8u);
        if (fn_01e2afec(need, fn_01e2b5c8(in_len)) >= 0) {
            break;
        }

        if (out_len >= 1) {
            uint64_t st_ratio = load_d64(st, 4u);
            uint64_t dt_ratio = load_d64(dt, 28u);
            if (fn_01e2aff0(fn_01e26f3a(fn_01e2ba9e(st_ratio, dt_ratio)), d_eps) >= 1) {
                uint64_t delta = fn_01e2ba9e(dt_ratio, st_ratio);
                uint64_t step = fn_01e2b094(
                    fn_01e2b68a(fn_01e2b5c8(load_s32(priv, 20u)), delta),
                    fn_01e2b5c8(load_s32(priv, 16u)));
                ratio = fn_01e2a9fe(st_ratio, step);
            }
        }

        int32_t nch = load_s32(st, 24u);
        for (int32_t c = 0; c < nch; c++) {
            int32_t cur_in = load_s32(priv, 12u);
            uint32_t *in_p = (uint32_t *)load_ptr(dt, 0u);
            uint64_t v0 = fn_01e2bcca(in_p[cur_in - nch + c]);
            uint64_t v1 = fn_01e2bcca(in_p[cur_in + c]);
            uint32_t out_v = fn_01e2bdd8(
                fn_01e2a9fe(v0, fn_01e2b68a(frac, fn_01e2ba9e(v1, v0))));
            int32_t oidx = load_s32(priv, 20u);
            uint32_t *out_p = (uint32_t *)load_ptr(dt, 4u);
            out_p[oidx] = out_v;
            store_s32(priv, 20u, oidx + 1);
        }

        uint64_t next_pos = fn_01e2a9fe(frac, fn_01e2b094(d_one, ratio));
        frac = fn_01e256e4(next_pos);
        int_part = fn_01e2ba9e(next_pos, frac);
    }

    int32_t final_ch = load_s32(st, 24u);
    if (in_idx > in_len) {
        store_s32(priv, 12u, in_len);
        frac = fn_01e2a9fe(frac, fn_01e2b5c8((in_idx - in_len) / final_ch));
        in_idx = in_len;
    }

    store_d64(st, 12u, frac);
    if (in_idx >= 1) {
        uint32_t *in_p   = (uint32_t *)load_ptr(dt, 0u);
        uint32_t *last_p = (uint32_t *)load_ptr(priv, 24u);
        int32_t base = in_idx - final_ch;
        for (int32_t c = 0; c < final_ch; c++) {
            last_p[c] = in_p[base + c];
        }
    }

    store_d64(st, 4u, ratio);
    store_s32(dt, 16u, in_idx / final_ch);
    store_s32(dt, 20u, out_idx / final_ch);
    return 0u;
}

/* =========================================================================
 * fn_01e25bb4 (10_text1_tu00.S:65182) — Clone linear resampler state
 * ========================================================================= */
void *fn_01e25bb4(const void *src_ptr)
{
    const uint8_t *src = (const uint8_t *)src_ptr;
    if (load_ptr(src, 48u) == NULL) {
        return NULL;
    }

    uint8_t *dst = (uint8_t *)fn_01e19a8e(1u, 52u);
    if (dst == NULL) {
        return NULL;
    }
    rom_memcpy(dst, src, 52u);

    uint8_t *src_priv = (uint8_t *)load_ptr(src, 48u);
    uint8_t *dst_priv = (uint8_t *)fn_01e19a8e(1u, 28u);
    if (dst_priv == NULL) {
        fn_01e15bd4(dst);
        return NULL;
    }
    rom_memcpy(dst_priv, src_priv, 28u);

    uint32_t bytes = load_u32(src, 24u) << 2;
    void *buf = fn_01e15c04(bytes);
    store_ptr(dst_priv, 24u, buf);
    if (buf == NULL) {
        fn_01e15bd4(dst);
        fn_01e15bd4(dst_priv);
        return NULL;
    }
    rom_memcpy(buf, load_ptr(src_priv, 24u), load_u32(src, 24u) << 2);
    store_ptr(dst, 48u, dst_priv);
    return dst;
}

/* =========================================================================
 * fn_01e25c1c (10_text1_tu00.S:65235) — Free linear resampler state
 * ========================================================================= */
void fn_01e25c1c(void *state_ptr)
{
    if (state_ptr == NULL) {
        return;
    }
    uint8_t *st = (uint8_t *)state_ptr;
    uint8_t *priv = (uint8_t *)load_ptr(st, 48u);
    if (priv != NULL) {
        void *buf = load_ptr(priv, 24u);
        if (buf != NULL) {
            fn_01e15bd4(buf);
            store_ptr(priv, 24u, NULL);
        }
        fn_01e15bd4(priv);
    }
    fn_01e15bd4(st);
}

/* =========================================================================
 * fn_01e25c40 (10_text1_tu00.S:65259) — ZOH resampler lrint(double) wrapper
 * ========================================================================= */
int32_t fn_01e25c40(uint64_t x)
{
    return fn_01e2726a(x);
}

/* =========================================================================
 * fn_01e25c44 (10_text1_tu00.S:65267) — ZOH fractional part in [0.0, 1.0)
 * ========================================================================= */
uint64_t fn_01e25c44(uint64_t x)
{
    uint64_t rounded = fn_01e2b5c8(fn_01e25c40(x));
    uint64_t rem = fn_01e2ba9e(x, rounded);
    int32_t cmp = fn_01e2afec(rem, 0ull);
    uint64_t plus1 = fn_01e2a9fe(rem, make_d64(0u, 1072693248u)); /* +1.0 */
    return (cmp < 0) ? plus1 : rem;
}

/* =========================================================================
 * fn_01e25c88 (10_text1_tu00.S:65302) — ZOH multi-channel float32 resampler
 * ========================================================================= */
uint32_t fn_01e25c88(void *state_ptr, void *data_ptr)
{
    uint8_t *st = (uint8_t *)state_ptr;
    uint8_t *dt = (uint8_t *)data_ptr;
    int32_t in_frames = load_s32(dt, 8u);
    if (in_frames < 1) {
        return 0u;
    }

    uint8_t *priv = (uint8_t *)load_ptr(st, 48u);
    if (priv == NULL) {
        return 5u;
    }

    int32_t ch = load_s32(st, 24u);
    if (priv[4] == 0u) {
        uint32_t *src = (uint32_t *)load_ptr(dt, 0u);
        uint32_t *dst = (uint32_t *)load_ptr(priv, 24u);
        for (int32_t i = 0; i < ch; i++) {
            dst[i] = src[i];
        }
        priv[4] = 1u;
    }

    store_s32(priv, 8u, ch * in_frames);
    store_s32(priv, 16u, ch * load_s32(dt, 12u));
    store_s32(priv, 20u, 0);
    store_s32(priv, 12u, 0);

    uint64_t ratio = load_d64(st, 4u);
    if (fn_01e2afec(ratio, make_d64(0u, 1064304640u)) < 0) {
        return 22u;
    }
    if (fn_01e2aff0(ratio, make_d64(0u, 1081081856u)) > 0) {
        return 22u;
    }

    const uint64_t d_one = make_d64(0u, 1072693248u);
    const uint64_t d_eps = make_d64(210911779u, 1002937505u);
    uint64_t pos = load_d64(st, 12u);

    /* Phase 1: repeat priv->last_frame while pos < 1.0 */
    while (fn_01e2afec(pos, d_one) <= -1) {
        int32_t out_len = load_s32(priv, 16u);
        if (load_s32(priv, 20u) >= out_len) {
            break;
        }
        uint64_t lim = fn_01e2a9fe(
            fn_01e2b5c8(load_s32(priv, 12u)),
            fn_01e2b68a(pos, fn_01e2b5c8(ch)));
        if (fn_01e2af24(lim, fn_01e2b5c8(load_s32(priv, 8u))) >= 0) {
            break;
        }

        if (out_len >= 1) {
            uint64_t st_ratio = load_d64(st, 4u);
            uint64_t dt_ratio = load_d64(dt, 28u);
            if (fn_01e2aff0(fn_01e26f3a(fn_01e2ba9e(st_ratio, dt_ratio)), d_eps) >= 1) {
                uint64_t delta = fn_01e2ba9e(dt_ratio, st_ratio);
                uint64_t step = fn_01e2b094(
                    fn_01e2b68a(fn_01e2b5c8(load_s32(priv, 20u)), delta),
                    fn_01e2b5c8(load_s32(priv, 16u)));
                ratio = fn_01e2a9fe(st_ratio, step);
            }
        }

        ch = load_s32(st, 24u);
        for (int32_t c = 0; c < ch; c++) {
            uint32_t *last_p = (uint32_t *)load_ptr(priv, 24u);
            int32_t oidx = load_s32(priv, 20u);
            uint32_t *out_p = (uint32_t *)load_ptr(dt, 4u);
            out_p[oidx] = last_p[c];
            store_s32(priv, 20u, oidx + 1);
        }

        pos = fn_01e2a9fe(pos, fn_01e2b094(d_one, ratio));
    }

    /* Phase 2: ZOH main buffer copy */
    uint64_t frac = fn_01e25c44(pos);
    uint64_t int_part = fn_01e2ba9e(pos, frac);
    int32_t in_idx;
    int32_t out_idx;
    int32_t in_len;

    for (;;) {
        ch = load_s32(st, 24u);
        int32_t adv = fn_01e25c40(int_part);
        in_idx = load_s32(priv, 12u) + adv * ch;
        store_s32(priv, 12u, in_idx);
        int32_t out_len = load_s32(priv, 16u);
        out_idx = load_s32(priv, 20u);
        if (out_idx >= out_len) {
            in_len = load_s32(priv, 8u);
            break;
        }
        uint64_t need = fn_01e2a9fe(
            fn_01e2b5c8(in_idx),
            fn_01e2b68a(frac, fn_01e2b5c8(load_s32(st, 24u))));
        in_len = load_s32(priv, 8u);
        if (fn_01e2ae9c(need, fn_01e2b5c8(in_len)) > 0) {
            break;
        }

        if (out_len >= 1) {
            uint64_t st_ratio = load_d64(st, 4u);
            uint64_t dt_ratio = load_d64(dt, 28u);
            if (fn_01e2aff0(fn_01e26f3a(fn_01e2ba9e(st_ratio, dt_ratio)), d_eps) >= 1) {
                uint64_t delta = fn_01e2ba9e(dt_ratio, st_ratio);
                uint64_t step = fn_01e2b094(
                    fn_01e2b68a(fn_01e2b5c8(load_s32(priv, 20u)), delta),
                    fn_01e2b5c8(load_s32(priv, 16u)));
                ratio = fn_01e2a9fe(st_ratio, step);
            }
        }

        int32_t nch = load_s32(st, 24u);
        for (int32_t c = 0; c < nch; c++) {
            int32_t cur_in = load_s32(priv, 12u);
            uint32_t *in_p  = (uint32_t *)load_ptr(dt, 0u);
            int32_t oidx    = load_s32(priv, 20u);
            uint32_t *out_p = (uint32_t *)load_ptr(dt, 4u);
            out_p[oidx] = in_p[cur_in - nch + c];
            store_s32(priv, 20u, oidx + 1);
        }

        uint64_t next_pos = fn_01e2a9fe(frac, fn_01e2b094(d_one, ratio));
        frac = fn_01e25c44(next_pos);
        int_part = fn_01e2ba9e(next_pos, frac);
    }

    int32_t final_ch = load_s32(st, 24u);
    if (in_idx > in_len) {
        store_s32(priv, 12u, in_len);
        frac = fn_01e2a9fe(frac, fn_01e2b5c8((in_idx - in_len) / final_ch));
        in_idx = in_len;
    }

    store_d64(st, 12u, frac);
    if (in_idx >= 1) {
        uint32_t *in_p   = (uint32_t *)load_ptr(dt, 0u);
        uint32_t *last_p = (uint32_t *)load_ptr(priv, 24u);
        int32_t base = in_idx - final_ch;
        for (int32_t c = 0; c < final_ch; c++) {
            last_p[c] = in_p[base + c];
        }
    }

    store_d64(st, 4u, ratio);
    store_s32(dt, 16u, in_idx / final_ch);
    store_s32(dt, 20u, out_idx / final_ch);
    return 0u;
}

/* =========================================================================
 * fn_01e26084 (10_text1_tu00.S:65685) — Clone ZOH resampler state
 * ========================================================================= */
void *fn_01e26084(const void *src_ptr)
{
    const uint8_t *src = (const uint8_t *)src_ptr;
    if (load_ptr(src, 48u) == NULL) {
        return NULL;
    }

    uint8_t *dst = (uint8_t *)fn_01e19a8e(1u, 52u);
    if (dst == NULL) {
        return NULL;
    }
    rom_memcpy(dst, src, 52u);

    uint8_t *src_priv = (uint8_t *)load_ptr(src, 48u);
    uint8_t *dst_priv = (uint8_t *)fn_01e19a8e(1u, 28u);
    if (dst_priv == NULL) {
        fn_01e15bd4(dst);
        return NULL;
    }
    rom_memcpy(dst_priv, src_priv, 28u);

    uint32_t bytes = load_u32(src, 24u) << 2;
    void *buf = fn_01e15c04(bytes);
    store_ptr(dst_priv, 24u, buf);
    if (buf == NULL) {
        fn_01e15bd4(dst);
        fn_01e15bd4(dst_priv);
        return NULL;
    }
    rom_memcpy(buf, load_ptr(src_priv, 24u), load_u32(src, 24u) << 2);
    store_ptr(dst, 48u, dst_priv);
    return dst;
}

/* =========================================================================
 * fn_01e260ec (10_text1_tu00.S:65738) — Free ZOH resampler state
 * ========================================================================= */
void fn_01e260ec(void *state_ptr)
{
    if (state_ptr == NULL) {
        return;
    }
    uint8_t *st = (uint8_t *)state_ptr;
    uint8_t *priv = (uint8_t *)load_ptr(st, 48u);
    if (priv != NULL) {
        void *buf = load_ptr(priv, 24u);
        if (buf != NULL) {
            fn_01e15bd4(buf);
            store_ptr(priv, 24u, NULL);
        }
        fn_01e15bd4(priv);
    }
    fn_01e15bd4(st);
}

/* =========================================================================
 * fn_01e26110 (10_text1_tu00.S:65762) — BMA2x2 register read (I2C or SPI)
 * ========================================================================= */
int32_t fn_01e26110(uint8_t dev_addr, uint8_t reg_addr, uint8_t *data,
                    uint8_t len)
{
    uint8_t *ctx = (uint8_t *)load_ptr(g_ram_3ab0, 308u);
    uint8_t reg = (uint8_t)(reg_addr & 63u);
    uint8_t *cfg0 = (uint8_t *)load_ptr(ctx, 0u);
    uint32_t bus_type = load_u32(cfg0, 28u);
    uint32_t ret = 0u;

    if (bus_type == 2u) {
        uint8_t *ops = (uint8_t *)load_ptr(ctx, 8u);
        ret = load_i2c_xfer(ops, 0u)((uint32_t)dev_addr, &reg, 1u,
                                     data, (uint32_t)len);
    } else if (bus_type == 3u) {
        reg |= 128u;
        uint8_t *ops = (uint8_t *)load_ptr(ctx, 8u);
        ret = load_spi_xfer(ops, 4u)(&reg, 1u, data, (uint32_t)len);
    }

    return (ret != 0u) ? -1 : 0;
}

/* =========================================================================
 * fn_01e26162 (10_text1_tu00.S:65805) — BMA2x2 register write (I2C or SPI)
 * ========================================================================= */
int32_t fn_01e26162(uint8_t dev_addr, uint8_t reg_addr, uint8_t *data,
                    uint8_t len)
{
    uint32_t tx_w[16];
    uint8_t *tx = (uint8_t *)(void *)tx_w;
    tx[0] = (uint8_t)(reg_addr & 63u);
    rom_memcpy(tx + 1u, data, (uint32_t)len);

    uint8_t *ctx = (uint8_t *)load_ptr(g_ram_3ab0, 308u);
    uint8_t *cfg0 = (uint8_t *)load_ptr(ctx, 0u);
    uint32_t bus_type = load_u32(cfg0, 28u);
    uint32_t ret = 0u;

    if (bus_type == 2u) {
        uint8_t *ops = (uint8_t *)load_ptr(ctx, 8u);
        ret = load_i2c_xfer(ops, 0u)((uint32_t)dev_addr, tx,
                                     (uint32_t)len + 1u, NULL, 0u);
    } else if (bus_type == 3u) {
        uint8_t *ops = (uint8_t *)load_ptr(ctx, 8u);
        ret = load_spi_xfer(ops, 4u)(tx, (uint32_t)len + 1u, NULL, 0u);
    }

    return (ret != 0u) ? -1 : 0;
}

/* =========================================================================
 * fn_01e261c4 (10_text1_tu00.S:65856) — BMA2x2 ms delay (indirect goto r1)
 * ========================================================================= */
void fn_01e261c4(uint32_t msec)
{
    uint8_t *ctx = (uint8_t *)load_ptr(g_ram_3ab0, 308u);
    uint8_t *ops = (uint8_t *)load_ptr(ctx, 8u);
    load_delay_us(ops, 8u)(msec * 1000u);
}

/* =========================================================================
 * fn_01e261da / tk5_fuel_bank_dispatch_or_129 (10_text1_tu00.S:65870)
 * Read BMA2x2 FIFO config reg 62 if [g_ram_3ab0+304] != NULL, else -127.
 * ========================================================================= */
int32_t fn_01e261da(uint8_t *out)
{
    uint32_t ret;
    if (load_ptr(g_ram_3ab0, 304u) != NULL) {
        ret = load_bma_bus(g_ram_0b10, 256u)((uint32_t)g_ram_0b10[236],
                                             62u, out, 1u);
    } else {
        ret = 129u;
    }
    return (int32_t)(int8_t)(uint8_t)ret;
}

__asm__(".globl tk5_fuel_bank_dispatch_or_129\n"
        ".set tk5_fuel_bank_dispatch_or_129, fn_01e261da\n");

#else
typedef int tk5_spo2_algo_mid_host_stub_t;
#endif /* !TK5_HOST_TEST */
