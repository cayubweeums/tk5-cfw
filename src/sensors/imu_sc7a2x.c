/* TK5 SC7A20X/SC7A21X IMU Driver, Shake-Hand Detector & Sleep-FSM Helper Callees
 * (Slice S20 of asm/reloc/10_text1_tu00.S, lines 57795..59421).
 *
 * Dissolves all 16 unreplaced gates in 0x01e21004..0x01e21e58 (1,333 insns):
 *   Cluster C66: fn_01e21004 + absorbed fragment fn_01e213d4 (inert stub)
 *   IMU ops:     fn_01e213da, fn_01e2148a
 *   Cluster C67: fn_01e214b0 + absorbed fragment fn_01e21564 (inert stub)
 *   Shake algo:  fn_01e21568, fn_01e21596, fn_01e21618, fn_01e21636
 *   Sleep glue:  fn_01e21940 (+ alias tk5_boot_rom_memset), fn_01e2196e,
 *                fn_01e219ca, fn_01e21b7e, fn_01e21bd2, fn_01e21e58
 * (fn_01e21bbc and fn_01e21bce already live in src/power/fuel_lut.c.)
 */

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

/* Read-only tables & strings in asm/reloc/20_rodata.S */
extern const char     ro_01e364d2[]; /* "%s" */
extern const char     ro_01e3795b[]; /* "YCLIB:" */
extern const char     ro_01e37a00[]; /* "SC7A20X" */
extern const char     ro_01e37a08[]; /* "SC7A21X" */
extern const char     ro_01e37a1b[]; /* "Prev awake state continue" */
extern const char     ro_01e37a35[]; /* "App force end: %d" */
extern const uint8_t  ro_01e39720[]; /* 6 float32 ODR rates: 12.5..400 Hz */
extern const uint8_t  ro_01e39760[]; /* sleep threshold table (type!=4, var!=2) */
extern const uint8_t  ro_01e39794[]; /* sleep threshold table (type==4, var!=2) */
extern const uint8_t  ro_01e397c8[]; /* sleep threshold table (type!=4, var==2) */
extern const uint8_t  ro_01e397fc[]; /* sleep threshold table (type==4, var==2) */
extern const uint32_t ro_01e39830[]; /* split stage cycle {1, 2, 5} */
extern const uint32_t ro_01e3983c[]; /* split base durations {1200, 300, 360} */
extern const uint32_t ro_01e39b60[]; /* FS code lookup table */

/* External C / asm callees */
extern void     fn_01e041a0(const char *fmt, ...);
extern void     fn_01e07650(uint32_t a, uint32_t b, uint32_t *slot);
extern uint32_t fn_01e0cc0c(void *ctx, uint32_t cmd, void *out);
extern void     fn_01e15bd4(void *ptr);
extern void    *fn_01e15c04(uint32_t size);
extern uint32_t fn_01e15e8c(void);
extern uint32_t fn_01e164e6(uint32_t seed, uint32_t *vals, uint32_t n);
extern void     fn_01e16cfa(void *fir);
extern void    *fn_01e19a8e(uint32_t nmemb, uint32_t size);
extern void    *fn_01e19b42(int32_t order, uint32_t cutoff_f32, uint32_t fs_f32);
extern void     fn_01e20cd4(void *ctx);
extern uint32_t fn_01e20ddc(uint32_t reg, void *buf, uint32_t len);
extern uint32_t fn_01e20e1a(uint32_t reg, uint8_t *out);
extern uint32_t fn_01e20ea2(uint32_t reg, const void *buf, uint32_t len);
extern uint32_t fn_01e20ede(uint32_t reg, uint32_t val);
extern void     fn_01e20ef8(uint32_t mode);
extern void     fn_01e20f74(uint32_t odr_code);
extern uint32_t fn_01e20f9c(uint32_t fs_code);
extern uint32_t fn_01e20fcc(uint8_t *cnt_out);
extern uint32_t fn_01e20ff2(uint8_t *src_out);
extern uint32_t fn_01e21bbc(void);
extern int      fn_01e35084(char **p_dst, char *end, const char *fmt, void *ap);

/* Softfloat & math callees (IEEE-754 float32 as uint32_t bit patterns) */
extern uint32_t fn_01e2703a(uint32_t f);
extern uint32_t fn_01e27410(uint32_t f);
extern uint32_t fn_01e2a99e(void);
extern uint32_t fn_01e2ad0c(uint32_t a, uint32_t b);
extern int32_t  fn_01e2b032(uint32_t a, uint32_t b);
extern int32_t  fn_01e2b08c(uint32_t a, uint32_t b);
extern int32_t  fn_01e2b08e(uint32_t a, uint32_t b);
extern int32_t  fn_01e2b090(uint32_t a, uint32_t b);
extern int32_t  fn_01e2b092(uint32_t a, uint32_t b);
extern uint32_t fn_01e2b3c2(uint32_t a, uint32_t b);
extern uint32_t fn_01e2b602(uint32_t d);
extern uint32_t fn_01e2b95c(uint32_t a, uint32_t b);
extern uint32_t fn_01e2baa6(uint32_t a, uint32_t b);
extern uint32_t fn_01e2bd22(uint32_t f);

/* IEEE-754 float32 bit-pattern constants */
#define F32_EPS_1E6   897988541u  /* 0x358637BD = 1e-6f */
#define F32_0P8       1061997773u /* 0x3F4CCCCD = 0.8f */
#define F32_3P0       1077936128u /* 0x40400000 = 3.0f */
#define F32_10P0      1092616192u /* 0x41200000 = 10.0f */
#define F32_12P5      1095237632u /* 0x41480000 = 12.5f */
#define F32_25P0      1103626240u /* 0x41C80000 = 25.0f */
#define F32_50P0      1112014848u /* 0x42480000 = 50.0f */
#define F32_100P0     1120403456u /* 0x42C80000 = 100.0f */
#define F32_150P0     1125515264u /* 0x43160000 = 150.0f */
#define F32_200P0     1128792064u /* 0x43480000 = 200.0f */
#define F32_250P0     1132068864u /* 0x437A0000 = 250.0f */
#define F32_400P0     1137180672u /* 0x43C80000 = 400.0f */

typedef struct {
    const char *name;        /* +0x00 */
    uint32_t    i2c_freq;    /* +0x04 */
    uint8_t     bus_flag;    /* +0x08 */
    uint8_t     pad09[3];    /* +0x09..+0x0B */
    uint32_t    drv_id;      /* +0x0C */
    uint32_t    period_us;   /* +0x10 */
    uint16_t    fifo_wm;     /* +0x14 */
    uint16_t    pad16;       /* +0x16 */
    uint32_t    chan_cnt;    /* +0x18 */
    uint32_t    int_mode;    /* +0x1C */
    uint32_t    fs_f32;      /* +0x20 */
    uint32_t   *rates_tbl;   /* +0x24 */
    uint8_t     rates_cnt;   /* +0x28 */
    uint8_t     pad29[2];    /* +0x29..+0x2A */
    uint8_t     extra_flag;  /* +0x2B */
} sc7a2x_init_cfg_t;

_Static_assert(sizeof(sc7a2x_init_cfg_t) == 44u, "sc7a2x_init_cfg_t size mismatch");
_Static_assert(offsetof(sc7a2x_init_cfg_t, bus_flag) == 8u, "bus_flag offset");
_Static_assert(offsetof(sc7a2x_init_cfg_t, drv_id) == 12u, "drv_id offset");
_Static_assert(offsetof(sc7a2x_init_cfg_t, period_us) == 16u, "period_us offset");
_Static_assert(offsetof(sc7a2x_init_cfg_t, fifo_wm) == 20u, "fifo_wm offset");
_Static_assert(offsetof(sc7a2x_init_cfg_t, fs_f32) == 32u, "fs_f32 offset");
_Static_assert(offsetof(sc7a2x_init_cfg_t, rates_cnt) == 40u, "rates_cnt offset");
_Static_assert(offsetof(sc7a2x_init_cfg_t, extra_flag) == 43u, "extra_flag offset");

/* =========================================================================
 * Cluster C66: SC7A20X / SC7A21X IMU init (fn_01e21004 + fn_01e213d4)
 * ========================================================================= */

uint32_t fn_01e21004(void *ctx_ptr)
{
    uint8_t *ctx = (uint8_t *)ctx_ptr;
    uint8_t *root = g_ram_3ab0;
    uint8_t *imu = g_ram_0b10;

    if (*(uint8_t *)(root + 220u) != 0u)
        return 11u;

    *(void **)(root + 216u) = ctx_ptr;

    uint8_t *cfg0 = *(uint8_t **)(ctx + 0u);
    uint32_t wm = *(uint16_t *)(imu + 8u);
    uint32_t req_wm = *(uint16_t *)(cfg0 + 16u);
    if (req_wm > wm) {
        *(uint16_t *)(imu + 8u) = (uint16_t)req_wm;
        wm = req_wm;
    }
    if (wm >= 31u) {
        wm = 30u;
        *(uint16_t *)(imu + 8u) = 30u;
    }

    uint8_t *cfg12 = *(uint8_t **)(ctx + 12u);
    uint32_t fs_f32 = *(uint32_t *)(cfg12 + 56u);
    if (fn_01e2b090(fs_f32, 0u) != 0)
        *(uint32_t *)(imu + 48u) = fs_f32;
    else
        fs_f32 = *(uint32_t *)(imu + 48u);

    uint32_t rates[6];
    sc7a2x_init_cfg_t init_cfg;
    init_cfg.name = (*(uint8_t *)(g_ram_38b0 + 41u) == 17u) ? ro_01e37a00 : ro_01e37a08;
    init_cfg.i2c_freq = 400000u;
    init_cfg.drv_id = *(uint32_t *)(*(uint8_t **)(ctx + 4u) + 40u);
    init_cfg.fifo_wm = (uint16_t)wm;
    init_cfg.chan_cnt = 1u;
    init_cfg.int_mode = (*(uint8_t *)(cfg0 + 32u) != 0u) ? 0u : 2u;
    init_cfg.extra_flag = 0u;

    uint32_t period_f = fn_01e2b95c(fn_01e2b602(wm * 1000000u), F32_0P8);
    init_cfg.period_us = fn_01e2bd22(fn_01e2b3c2(period_f, fs_f32));

    rom_memcpy(rates, ro_01e39720, 24u);
    init_cfg.bus_flag = 1u;

    uint32_t matched = fn_01e164e6(fs_f32, rates, 6u);
    init_cfg.fs_f32 = (fn_01e2b092(matched, 0u) > 0) ? *(uint32_t *)(imu + 48u) : F32_25P0;
    init_cfg.rates_tbl = rates;
    init_cfg.rates_cnt = 6u;

    void (*evt_cb)(uint32_t, void *) = *(void (**)(uint32_t, void *))(ctx + 16u);
    evt_cb(30u, &init_cfg);

    uint32_t alloc_sz = (uint32_t)(*(uint16_t *)(imu + 8u)) * 6u;
    void *buf = fn_01e15c04(alloc_sz);
    *(void **)(root + 224u) = buf;
    *(void **)(g_ram_3cb0 + 108u) = buf;
    if (buf == NULL)
        return 7u;

    uint8_t tmp = 165u;
    fn_01e20ea2(104u, &tmp, 1u);

    {
        uint8_t *p = *(uint8_t **)(root + 216u);
        p = *(uint8_t **)(p + 0u);
        p = *(uint8_t **)(p + 0u);
        void (*delay_us)(uint32_t) = *(void (**)(uint32_t))(p + 8u);
        delay_us(50000u); /* 0xC350 */
    }

    fn_01e20ef8(2u);

    {
        uint8_t *p = *(uint8_t **)(root + 216u);
        p = *(uint8_t **)(p + 8u);
        void (*delay_us2)(uint32_t) = *(void (**)(uint32_t))(p + 8u);
        delay_us2(1000u);
    }

    uint8_t zbuf[7];
    rom_memset(zbuf, 0, 7u);
    fn_01e20ea2(31u, zbuf, 7u);

    {
        uint8_t *p = *(uint8_t **)(root + 216u);
        uint8_t *p12 = *(uint8_t **)(p + 12u);
        uint32_t odr_f = *(uint32_t *)(p12 + 56u);
        if (fn_01e2b08c(odr_f, 0u) != 0)
            *(uint32_t *)(imu + 48u) = odr_f;
        else
            odr_f = *(uint32_t *)(imu + 48u);

        uint32_t odr_code;
        if (fn_01e2b090(odr_f, F32_12P5) == 0) {
            odr_code = 2u;
        } else if (fn_01e2b090(odr_f, F32_25P0) == 0) {
            odr_code = 3u;
        } else if (fn_01e2b090(odr_f, F32_50P0) == 0) {
            odr_code = 4u;
        } else if (fn_01e2b090(odr_f, F32_100P0) == 0) {
            odr_code = 5u;
        } else if (fn_01e2b090(odr_f, F32_200P0) == 0) {
            odr_code = 6u;
        } else if (fn_01e2b090(odr_f, F32_400P0) == 0) {
            odr_code = 7u;
        } else {
            /* Absorbed fragment fn_01e213d4 -> L_code_01e211a8 */
            *(uint32_t *)(imu + 48u) = F32_25P0;
            odr_code = 3u;
        }
        fn_01e20f74(odr_code);
    }

    uint8_t reg;
    if (fn_01e20e1a(32u, &reg) != 0u) {
        reg = (uint8_t)(reg | 7u);
        fn_01e20ede(32u, reg);
    }

    {
        uint32_t fs_code;
        switch (*(uint16_t *)(imu + 10u)) {
        case 2u:
            fs_code = 0u;
            break;
        case 4u:
            fs_code = 1u;
            break;
        case 8u:
            fs_code = 2u;
            break;
        case 16u:
            fs_code = 3u;
            break;
        default:
            *(uint16_t *)(imu + 10u) = 4u;
            fs_code = 1u;
            break;
        }
        fn_01e20f9c(fs_code);
    }

    if (fn_01e20e1a(35u, &reg) != 0u) {
        reg = (uint8_t)(reg | 0x80u);
        fn_01e20ede(35u, reg);
    }

    if (*(uint16_t *)(imu + 8u) >= 2u) {
        if (fn_01e20e1a(36u, &reg) != 0u) {
            reg = (uint8_t)(reg | 0x40u);
            if (fn_01e20ede(36u, reg) != 0u) {
                reg = 0u;
                if (fn_01e20ede(46u, 0u) != 0u) {
                    if (fn_01e20e1a(46u, &reg) != 0u) {
                        reg = (uint8_t)((reg & 31u) | 0x80u);
                        fn_01e20ede(46u, reg);
                    }
                }
            }
        }
        uint8_t *p = *(uint8_t **)(root + 216u);
        p = *(uint8_t **)(p + 0u);
        if (*(uint8_t *)(p + 32u) != 0u) {
            if (fn_01e20e1a(46u, &reg) != 0u) {
                reg = (uint8_t)(reg & 0xDFu);
                fn_01e20ede(46u, reg);
            }
            uint16_t fifo_wm = *(uint16_t *)(imu + 8u);
            if ((uint8_t)fifo_wm <= 31u) {
                if (fn_01e20e1a(46u, &reg) != 0u) {
                    reg = (uint8_t)((reg & 0xE0u) | (uint8_t)fifo_wm);
                    fn_01e20ede(46u, reg);
                }
            }
        }
    }

    {
        uint8_t *p = *(uint8_t **)(root + 216u);
        p = *(uint8_t **)(p + 0u);
        if (*(uint8_t *)(p + 32u) != 0u) {
            if (fn_01e20e1a(34u, &reg) != 0u)
                fn_01e20ede(34u, 254u);
            if (fn_01e20e1a(37u, &reg) != 0u)
                fn_01e20ede(37u, 2u);
            if (fn_01e20e1a(36u, &reg) != 0u) {
                reg = (uint8_t)(reg | 8u);
                fn_01e20ede(36u, reg);
            }
            if (fn_01e20e1a(48u, &reg) != 0u) {
                reg = (uint8_t)(reg & 63u);
                fn_01e20ede(48u, reg);
            }
        }
    }

    fn_01e20ddc(38u, &tmp, 1u);

    if (*(uint8_t *)(imu + 2u) == 24u) {
        tmp = 0u;
        fn_01e20ddc(87u, &tmp, 1u);
        if (tmp != 4u) {
            tmp = 5u;
            fn_01e20ea2(30u, &tmp, 1u);
            tmp = 4u;
            fn_01e20ea2(87u, &tmp, 1u);
            tmp = 0u;
            fn_01e20ea2(30u, &tmp, 1u);
        }
    }

    uint8_t cnt = 1u;
    fn_01e20fcc(&cnt);
    for (uint32_t i = 0u; i < (uint32_t)cnt; i++) {
        uint8_t sample[6];
        if (fn_01e20ddc(40u, sample, 6u) != 0u)
            break;
    }

    fn_01e20ff2(&tmp);
    *(uint8_t *)(root + 220u) = 1u;
    return 0u;
}

/* Absorbed fragment of fn_01e21004 (Cluster C66) */
void fn_01e213d4(void) {}

/* =========================================================================
 * SC7A20X / SC7A21X FIFO sample read & deinit (fn_01e213da, fn_01e2148a)
 * ========================================================================= */

uint32_t fn_01e213da(void *ctx_ptr, void **out_ptr)
{
    uint8_t *root = g_ram_3ab0;
    if (*(uint8_t *)(root + 220u) == 0u)
        return 6u;

    uint8_t *cfg0 = *(uint8_t **)((uint8_t *)ctx_ptr + 0u);
    if (*(uint8_t *)(cfg0 + 32u) != 0u) {
        uint8_t int_src;
        if (fn_01e20ff2(&int_src) == 0u)
            return 9u;
    }

    uint8_t *imu = g_ram_0b10;
    int16_t *dst = (int16_t *)(*(void **)(root + 224u));
    uint8_t cnt = 1u;
    uint32_t limit = 1u;

    if (*(uint16_t *)(imu + 8u) >= 2u) {
        if ((fn_01e20fcc(&cnt) & 0xFFu) == 0u) {
            *(uint32_t *)(imu + 76u) = 0u;
            *out_ptr = imu + 76u;
            return 9u;
        }
        limit = *(uint16_t *)(imu + 8u);
        if ((uint32_t)cnt < limit)
            limit = cnt;
    }

    uint32_t n = 0u;
    while ((int32_t)n < (int32_t)limit) {
        if (fn_01e20ddc(40u, dst, 6u) != 0u)
            break;
        dst[0] = (int16_t)((int32_t)dst[0] / 16);
        dst[1] = (int16_t)((int32_t)dst[1] / 16);
        dst[2] = (int16_t)((int32_t)dst[2] / 16);
        dst += 3;
        n++;
    }

    *(uint32_t *)(imu + 76u) = n;
    *out_ptr = imu + 76u;
    return 0u;
}

uint32_t fn_01e2148a(void)
{
    uint8_t *root = g_ram_3ab0;
    if (*(uint8_t *)(root + 220u) == 0u)
        return 6u;

    fn_01e20ef8(0u);
    fn_01e15bd4(*(void **)(root + 224u));
    *(uint8_t *)(root + 220u) = 0u;
    return 0u;
}

/* =========================================================================
 * Cluster C67: SC7A20X / SC7A21X ioctl (fn_01e214b0 + fn_01e21564)
 * ========================================================================= */

uint32_t fn_01e214b0(void *ctx_ptr, uint32_t *req)
{
    if (*(uint8_t *)(g_ram_3ab0 + 220u) == 0u)
        return 6u;

    uint32_t cmd = req[0];
    void *arg = (void *)req[1];
    uint8_t *imu = g_ram_0b10;

    switch (cmd) {
    case 0u:
        *(uint8_t *)arg = 11u;
        return 0u;

    case 2u:
        *(uint32_t *)arg = *(uint32_t *)(imu + 48u);
        return 0u;

    case 5u: {
        uint16_t *p = (uint16_t *)arg;
        p[0] = *(uint16_t *)(imu + 10u);
        p[1] = 0u;
        p[2] = 0u;
        p[3] = 16u;
        p[4] = 0u;
        p[5] = 0u;
        return 0u;
    }

    case 6u: {
        uint16_t val = *(uint16_t *)arg;
        if (val == 0u || val == *(uint16_t *)(imu + 10u))
            return 4u;
        uint32_t d = (uint32_t)val - 2u;
        if ((uint16_t)d > 14u)
            return 4u;
        if (((val - 1u) & val) != 0u)
            return 4u;
        uint32_t ror = (d >> 1) | (d << 31);
        if (ror > 7u)
            return 11u;
        if (((139u >> (uint8_t)(d >> 1)) & 1u) == 0u)
            return 11u;
        if (fn_01e20f9c(ro_01e39b60[ror]) != 1u)
            return 11u;
        *(uint16_t *)(imu + 10u) = val;
        fn_01e20cd4(ctx_ptr);
        return 0u;
    }

    case 34u:
        *(uint16_t *)arg = *(uint16_t *)(imu + 8u);
        return 0u;

    default:
        return 1u;
    }
}

/* Absorbed epilogue fragment of fn_01e214b0 (Cluster C67) */
void fn_01e21564(void) {}

/* =========================================================================
 * Shake-hand detector (fn_01e21568, fn_01e21596, fn_01e21618, fn_01e21636)
 * ========================================================================= */

void fn_01e21568(uint32_t evt_byte)
{
    uint8_t *cb_obj = *(uint8_t **)(g_ram_3ab0 + 228u);
    if (cb_obj != NULL) {
        uint8_t buf[44];
        rom_memset(buf, 0, 44u);
        buf[19] = (uint8_t)evt_byte;
        void (*fn)(uint32_t, void *) = *(void (**)(uint32_t, void *))(cb_obj + 16u);
        fn(18u, buf);
    }
}

uint32_t fn_01e21596(void *ctx_ptr, uint32_t *out_mask)
{
    uint8_t *root = g_ram_3ab0;
    uint8_t *st = *(uint8_t **)(root + 232u);

    if (st == NULL) {
        st = (uint8_t *)fn_01e15c04(32u);
        *(uint8_t **)(root + 232u) = st;
        if (st == NULL)
            return 7u;
    }

    rom_memset(st, 0, 32u);
    *(void **)(root + 228u) = ctx_ptr;

    uint32_t fs_f32 = 0u;
    fn_01e0cc0c(ctx_ptr, 2u, &fs_f32);

    if (fn_01e2b08e(fs_f32, F32_10P0) < 0)
        return 5u;
    if (fn_01e2b092(fs_f32, F32_150P0) > 0)
        return 5u;

    st = *(uint8_t **)(root + 232u);
    *(uint32_t *)(st + 4u) = fs_f32;
    *out_mask = 1024u;
    if (st == NULL)
        return 11u;
    *(void (**)(uint32_t))(st + 0u) = fn_01e21568;
    return 0u;
}

uint32_t fn_01e21618(void *unused, uint32_t *out_mask)
{
    (void)unused;
    uint8_t *root = g_ram_3ab0;
    fn_01e15bd4(*(void **)(root + 232u));
    *(void **)(root + 232u) = NULL;
    *out_mask = 1024u;
    return 0u;
}

static void shake_eval_extrema(uint8_t *st, uint32_t amp)
{
    int32_t big = fn_01e2b092(amp, F32_250P0);
    uint16_t last_ev = *(uint16_t *)(st + 26u);
    int do_timeout = 0;

    if (big >= 1) {
        if (last_ev != 0u) {
            uint16_t cur = *(uint16_t *)(st + 20u);
            uint32_t dt_f = fn_01e2b602((uint32_t)cur + (~(uint32_t)last_ev));
            uint32_t win_f = fn_01e2b95c(*(uint32_t *)(st + 4u), F32_3P0);
            if (fn_01e2b08e(dt_f, win_f) > -1)
                do_timeout = 1;
        }
        if (!do_timeout) {
            uint16_t cur = *(uint16_t *)(st + 20u);
            uint8_t pcnt = (uint8_t)(*(uint8_t *)(st + 28u) + 1u);
            uint16_t cur_idx = (uint16_t)(cur - 1u);
            *(uint8_t *)(st + 28u) = pcnt;
            *(uint16_t *)(st + 26u) = cur_idx;
            if (pcnt >= 3u) {
                *(uint8_t *)(st + 28u) = 0u;
                uint16_t last_trig = *(uint16_t *)(st + 24u);
                int fire = 1;
                if (last_trig != 0u) {
                    uint32_t gap_f = fn_01e2b602((uint32_t)cur_idx - (uint32_t)last_trig);
                    uint32_t fs_val = *(uint32_t *)(st + 4u);
                    uint32_t fs2_f = fn_01e2ad0c(fs_val, fs_val);
                    if (fn_01e2b092(gap_f, fs2_f) < 1)
                        fire = 0;
                }
                if (fire) {
                    *(uint16_t *)(st + 24u) = cur_idx;
                    void (*cb)(uint32_t) = *(void (**)(uint32_t))(st + 0u);
                    cb(1u);
                }
            }
            return;
        }
    } else if (last_ev != 0u) {
        do_timeout = 1;
    }

    if (do_timeout) {
        uint16_t cur = *(uint16_t *)(st + 20u);
        uint32_t dt_f = fn_01e2b602((uint32_t)cur + (~(uint32_t)last_ev));
        uint32_t win_f = fn_01e2b95c(*(uint32_t *)(st + 4u), F32_3P0);
        if (fn_01e2b032(dt_f, win_f) >= 0) {
            *(uint16_t *)(st + 26u) = 0u;
            *(uint8_t *)(st + 28u) = 0u;
        }
    }
}

uint32_t fn_01e21636(void *unused, uint32_t *batch)
{
    (void)unused;
    if (fn_01e15e8c() != 0u)
        return 0u;

    uint8_t *root = g_ram_3ab0;
    if (*(uint8_t *)(root + 248u) != 0u)
        return 0u;

    int16_t *samples = *(int16_t **)(void *)(batch[1]);
    for (uint32_t i = 0u; i < batch[0]; i++, samples += 3) {
        uint8_t *st = *(uint8_t **)(root + 232u);
        if (st == NULL)
            continue;

        int32_t x = samples[0];
        int32_t y = samples[1];
        int32_t z = samples[2];
        uint32_t mag = fn_01e27410(fn_01e2b602((uint32_t)(x * x + y * y + z * z)));
        fn_01e07650(mag, F32_0P8, (uint32_t *)(st + 8u));
        uint32_t filt = *(uint32_t *)(st + 8u);

        uint16_t old_cnt = *(uint16_t *)(st + 20u);
        *(uint16_t *)(st + 20u) = (uint16_t)(old_cnt + 1u);

        if (*(uint8_t *)(st + 29u) == 0u) {
            *(uint8_t *)(st + 29u) = 1u;
            *(uint32_t *)(st + 12u) = filt;
            continue;
        }

        uint32_t prev = *(uint32_t *)(st + 12u);
        uint32_t diff = fn_01e2baa6(filt, prev);

        /* Peak detector (rising -> falling) */
        if (fn_01e2b092(diff, F32_EPS_1E6) >= 1) {
            *(uint8_t *)(st + 30u) = 1u;
        } else if (fn_01e2b08e(diff, F32_EPS_1E6) <= -1 && *(uint8_t *)(st + 30u) != 0u) {
            *(uint8_t *)(st + 30u) = 0u;
            if (*(uint16_t *)(st + 22u) == 0u) {
                *(uint32_t *)(st + 16u) = prev;
                *(uint16_t *)(st + 22u) = old_cnt;
            } else {
                /* Stock reuses `diff` register r5 for fabs(anchor - prev),
                 * which remains live into the trough check below. */
                diff = fn_01e2703a(fn_01e2baa6(*(uint32_t *)(st + 16u), prev));
                shake_eval_extrema(st, diff);
                *(uint16_t *)(st + 22u) = 0u;
            }
            *(uint8_t *)(st + 30u) = 0u;
        }

        /* Trough detector (falling -> rising) */
        if (fn_01e2b08e(diff, F32_EPS_1E6) <= -1) {
            *(uint8_t *)(st + 31u) = 1u;
        } else if (fn_01e2b092(diff, F32_EPS_1E6) >= 1 && *(uint8_t *)(st + 31u) != 0u) {
            *(uint8_t *)(st + 31u) = 0u;
            if (*(uint16_t *)(st + 22u) == 0u) {
                *(uint32_t *)(st + 16u) = *(uint32_t *)(st + 12u);
                *(uint16_t *)(st + 22u) = (uint16_t)(*(uint16_t *)(st + 20u) - 1u);
            } else {
                uint32_t amp = fn_01e2703a(fn_01e2baa6(*(uint32_t *)(st + 16u),
                                                       *(uint32_t *)(st + 12u)));
                shake_eval_extrema(st, amp);
                *(uint16_t *)(st + 22u) = 0u;
            }
            *(uint8_t *)(st + 31u) = 0u;
        }

        *(uint32_t *)(st + 12u) = filt;
    }

    return 0u;
}

/* =========================================================================
 * Sleep-FSM helper callees (fn_01e21940, fn_01e2196e, fn_01e219ca,
 * fn_01e21b7e, fn_01e21bd2, fn_01e21e58)
 * ========================================================================= */

void fn_01e21940(void *ctx_ptr)
{
    uint8_t *ctx = (uint8_t *)ctx_ptr;
    uint8_t *dst = g_ram_3e10;

    rom_memset(dst, 0, 32u);
    uint8_t *p8 = *(uint8_t **)(ctx + 8u);
    uint32_t cb = *(uint32_t *)(p8 + 28u);
    if (cb != 0u) {
        *(uint32_t *)(dst + 0u) = cb;
        *(uint8_t *)(dst + 28u) = 1u;
        *(uint32_t *)(dst + 16u) = 3u;
        *(uint32_t *)(dst + 20u) = 3u;
        uint8_t *p12 = *(uint8_t **)(ctx + 12u);
        *(uint32_t *)(dst + 24u) = *(uint32_t *)(p12 + 16u);
    }
}

void tk5_boot_rom_memset(void *ctx_ptr) __attribute__((alias("fn_01e21940")));

void fn_01e2196e(void)
{
    uint8_t *root = g_ram_3ab0;
    uint8_t *slp = *(uint8_t **)(root + 236u);

    *(uint16_t *)(slp + 80u) = 0u;
    *(uint16_t *)(slp + 82u) = 0u;
    *(uint32_t *)(slp + 108u) = 0u;
    *(uint16_t *)(slp + 168u) = 0u;
    *(uint16_t *)(slp + 170u) = 0u;
    *(uint16_t *)(slp + 172u) = 0u;
    *(uint16_t *)(slp + 206u) = 0u;
    *(uint16_t *)(slp + 240u) = 0u;
    *(uint16_t *)(slp + 128u) = 0u;
    *(uint32_t *)(slp + 124u) = 0u;
    *(uint32_t *)(slp + 120u) = 0u;
    *(uint32_t *)(slp + 116u) = 0u;
    rom_memset(slp + 132u, 0, 28u);
    rom_memset(slp + 176u, 0, 22u);
    *(uint16_t *)(slp + 236u) = 0u;
    *(uint32_t *)(slp + 232u) = 0u;
    *(uint32_t *)(slp + 228u) = 3u;

    fn_01e21940(*(void **)(slp + 0u));
    *(uint8_t *)(root + 248u) = 0u;
}

static void sleep_emit_evt(uint8_t *slp, uint32_t type, uint32_t ts0, uint32_t ts1)
{
    uint32_t ev[11];
    ev[0] = type;
    ev[1] = ts0;
    ev[2] = ts1;
    uint8_t *ctx = *(uint8_t **)(slp + 0u);
    void (*cb)(uint32_t, void *) = *(void (**)(uint32_t, void *))(ctx + 16u);
    cb(8u, ev);
}

void fn_01e219ca(uint32_t stage, uint32_t start_ts, uint32_t end_ts)
{
    uint8_t *root = g_ram_3ab0;
    uint8_t *slp = *(uint8_t **)(root + 236u);

    if ((uint32_t)(stage - 3u) < 2u) {
        if (*(uint8_t *)(slp + 240u) != 0u) {
            sleep_emit_evt(slp, 7u, *(uint32_t *)(slp + 220u), end_ts);
            slp = *(uint8_t **)(root + 236u);
            sleep_emit_evt(slp, 3u, end_ts, end_ts);
            fn_01e2196e();
            return;
        }
        *(uint8_t *)(slp + 236u) = 0u;
    } else {
        if (*(uint8_t *)(slp + 236u) == 0u) {
            uint32_t ev[11];
            ev[0] = 0u;
            ev[1] = *(uint32_t *)(slp + 96u);
            uint8_t *ctx = *(uint8_t **)(slp + 0u);
            void (*cb)(uint32_t, void *) = *(void (**)(uint32_t, void *))(ctx + 16u);
            cb(8u, ev);

            slp = *(uint8_t **)(root + 236u);
            *(uint8_t *)(slp + 236u) = 1u;
            *(uint8_t *)(root + 248u) = 1u;
            if (*(uint8_t *)(slp + 241u) != 0u) {
                *(uint8_t *)(slp + 240u) = 1u;
                stage = 7u;
            }
        } else if (*(uint8_t *)(slp + 240u) != 0u) {
            stage = 7u;
        }
    }

    uint32_t prev_stage = *(uint32_t *)(slp + 228u);
    if (prev_stage == 3u) {
        if (stage == 7u || ((uint32_t)((stage & ~4u) - 1u) <= 1u)) {
            *(uint32_t *)(slp + 228u) = stage;
            *(uint32_t *)(slp + 220u) = start_ts;
            *(uint32_t *)(slp + 224u) = end_ts;
            return;
        }
        sleep_emit_evt(slp, stage, start_ts, end_ts);
        return;
    }

    if (stage == prev_stage) {
        *(uint32_t *)(slp + 224u) = end_ts;
        return;
    }

    uint32_t prev_start = *(uint32_t *)(slp + 220u);
    uint32_t prev_end = *(uint32_t *)(slp + 224u);

    if (prev_stage <= 5u && (((1u << prev_stage) & 38u) != 0u) &&
        prev_end > prev_start && (prev_end - prev_start) >= 2401u) {
        uint32_t rem = prev_end - prev_start;
        uint32_t idx = 0u;
        while (idx < 3u && ro_01e39830[idx] != prev_stage)
            idx++;

        while (rem != 0u) {
            uint32_t stg = ro_01e39830[idx];
            int32_t rnd = (int32_t)fn_01e2a99e();
            int32_t mod = (idx == 0u) ? 240 : 120;
            uint32_t chunk = (uint32_t)(rnd % mod) + ro_01e3983c[idx];
            uint32_t avail = prev_end - prev_start;
            if (chunk >= avail)
                chunk = avail;

            uint32_t left = rem - chunk;
            uint32_t seg_len = (left < 121u) ? rem : chunk;
            uint32_t seg_start = prev_start;
            prev_start += seg_len;

            slp = *(uint8_t **)(root + 236u);
            sleep_emit_evt(slp, stg, seg_start, prev_start - 1u);

            rem = (left < 121u) ? 0u : left;
            idx = (idx + 1u > 2u) ? 0u : (idx + 1u);
        }
    } else {
        sleep_emit_evt(slp, prev_stage, prev_start, prev_end);
    }

    slp = *(uint8_t **)(root + 236u);
    if ((uint32_t)(stage - 3u) >= 2u) {
        *(uint32_t *)(slp + 228u) = stage;
        *(uint32_t *)(slp + 220u) = start_ts;
        *(uint32_t *)(slp + 224u) = end_ts;
        return;
    }

    *(uint32_t *)(slp + 228u) = 3u;
    sleep_emit_evt(slp, stage, start_ts, end_ts);
}

void fn_01e21b7e(const char *fmt, ...)
{
    char buf[256];
    char *local = buf;
    va_list ap;

    rom_strcpy(buf, ro_01e3795b);
    va_start(ap, fmt);
    fn_01e35084(&local, NULL, fmt, (void *)ap);
    va_end(ap);
    fn_01e041a0(ro_01e364d2, buf);
}

uint32_t fn_01e21bd2(void *ctx_ptr, uint32_t *out_mask)
{
    uint8_t *ctx = (uint8_t *)ctx_ptr;
    uint8_t *cfg12 = *(uint8_t **)(ctx + 12u);

    if (*(uint32_t *)(cfg12 + 8u) == 0u ||
        *(uint32_t *)(*(uint8_t **)(ctx + 8u) + 28u) == 0u) {
        *out_mask = 0u;
        return 5u;
    }

    uint32_t mode16 = *(uint32_t *)(cfg12 + 16u);
    if ((uint32_t)(mode16 - 1u) <= 1u && *(uint32_t *)(cfg12 + 12u) == 0u) {
        *out_mask = 0u;
        return 5u;
    }

    uint8_t *root = g_ram_3ab0;
    *(uint8_t *)(root + 256u) = 0u;

    uint32_t fs_f32 = 0u;
    fn_01e0cc0c(ctx_ptr, 2u, &fs_f32);

    uint8_t *slp = *(uint8_t **)(root + 236u);
    if (slp != NULL) {
        fn_01e16cfa(*(void **)(slp + 16u));
        fn_01e16cfa(*(void **)(*(uint8_t **)(root + 236u) + 20u));
        fn_01e16cfa(*(void **)(*(uint8_t **)(root + 236u) + 24u));
        fn_01e15bd4(*(void **)(*(uint8_t **)(root + 236u) + 44u));
        fn_01e15bd4(*(void **)(root + 236u));
        *(void **)(root + 236u) = NULL;
    }

    slp = (uint8_t *)fn_01e19a8e(1u, 244u);
    *(uint8_t **)(root + 236u) = slp;
    if (slp == NULL) {
        *out_mask = 0u;
        return 7u;
    }

    void *fir0 = fn_01e19b42(6, F32_3P0, fs_f32);
    slp = *(uint8_t **)(root + 236u);
    *(void **)(slp + 16u) = fir0;
    if (fir0 == NULL) {
        fn_01e15bd4(slp);
        *(void **)(root + 236u) = NULL;
        *out_mask = 0u;
        return 7u;
    }

    void *fir1 = fn_01e19b42(6, F32_3P0, fs_f32);
    slp = *(uint8_t **)(root + 236u);
    *(void **)(slp + 20u) = fir1;
    if (fir1 == NULL) {
        fn_01e16cfa(*(void **)(slp + 16u));
        fn_01e15bd4(*(void **)(root + 236u));
        *(void **)(root + 236u) = NULL;
        *out_mask = 0u;
        return 7u;
    }

    void *fir2 = fn_01e19b42(6, F32_3P0, fs_f32);
    slp = *(uint8_t **)(root + 236u);
    *(void **)(slp + 24u) = fir2;
    if (fir2 == NULL) {
        fn_01e16cfa(*(void **)(slp + 16u));
        fn_01e16cfa(*(void **)(*(uint8_t **)(root + 236u) + 20u));
        fn_01e15bd4(*(void **)(root + 236u));
        *(void **)(root + 236u) = NULL;
        *out_mask = 0u;
        return 7u;
    }

    *(void **)(slp + 0u) = ctx_ptr;
    *(void (**)(uint32_t, uint32_t, uint32_t))(slp + 28u) = fn_01e219ca;
    *(uint8_t *)(slp + 234u) = 0u;

    if (*(uint8_t *)(root + 240u) != 0u) {
        uint32_t (*get_ts)(void) = *(uint32_t (**)(void))(*(uint8_t **)(ctx + 8u) + 28u);
        uint32_t now = get_ts();
        if ((uint32_t)(now - *(uint32_t *)(root + 244u)) <= 119u) {
            slp = *(uint8_t **)(root + 236u);
            *(uint8_t *)(slp + 234u) = *(uint8_t *)(root + 240u);
            fn_01e21b7e(ro_01e37a1b);
        }
        *(uint8_t *)(root + 240u) = 0u;
        slp = *(uint8_t **)(root + 236u);
    }

    *(uint8_t *)(slp + 235u) = 0u;
    uint32_t fs_u = fn_01e2bd22(fs_f32);
    *(uint16_t *)(slp + 86u) = (uint16_t)fs_u;
    *(uint32_t *)(slp + 76u) = fs_f32;
    uint32_t win = fs_u / 3u;
    *(uint16_t *)(slp + 48u) = (uint16_t)win;

    void *ring = fn_01e19a8e(1u, win * 6u);
    slp = *(uint8_t **)(root + 236u);
    *(void **)(slp + 44u) = ring;
    if (ring == NULL) {
        fn_01e16cfa(*(void **)(slp + 16u));
        fn_01e16cfa(*(void **)(*(uint8_t **)(root + 236u) + 20u));
        fn_01e16cfa(*(void **)(*(uint8_t **)(root + 236u) + 24u));
        fn_01e15bd4(*(void **)(root + 236u));
        *(void **)(root + 236u) = NULL;
        *out_mask = 0u;
        return 5u;
    }

    uint32_t (*get_ts)(void) = *(uint32_t (**)(void))(*(uint8_t **)(ctx + 8u) + 28u);
    uint32_t ts = get_ts();
    slp = *(uint8_t **)(root + 236u);
    *(uint32_t *)(slp + 92u) = ts;
    *(uint32_t *)(slp + 160u) = ts;
    *(uint16_t *)(slp + 130u) = (uint16_t)((uint32_t)(*(uint16_t *)(slp + 86u)) / 3u);
    *(uint32_t *)(slp + 200u) = fn_01e21bbc();

    cfg12 = *(uint8_t **)(ctx + 12u);
    uint32_t dev_type = *(uint32_t *)(cfg12 + 16u);
    *(uint32_t *)(slp + 216u) = dev_type;
    *(uint32_t *)(slp + 228u) = 3u;
    *(void **)(slp + 4u) = cfg12;
    *(void **)(slp + 8u) = *(void **)(*(uint8_t **)(ctx + 8u) + 28u);
    uint8_t nap_en = *(uint8_t *)(cfg12 + 20u);
    *(uint8_t *)(slp + 239u) = nap_en;

    const uint8_t *tbl_a = (dev_type == 4u) ? ro_01e39794 : ro_01e39760;
    const uint8_t *tbl_b = (dev_type == 4u) ? ro_01e397fc : ro_01e397c8;
    uint32_t variant = *(uint32_t *)(*(uint8_t **)(ctx + 0u) + 24u);
    *(const void **)(slp + 12u) = (variant == 2u) ? tbl_b : tbl_a;

    const uint8_t *win4 = *(const uint8_t **)(cfg12 + 0u);
    if (win4 != NULL && rom_memcmp(g_ram_0ad5, win4, 4u) != 0) {
        uint8_t s0 = win4[0];
        uint8_t e0 = win4[1];
        if (nap_en == 0u) {
            if (s0 != e0 && (s0 != g_ram_0ad5[0] || e0 != g_ram_0ad5[1])) {
                g_ram_0ad5[0] = s0;
                g_ram_0ad5[1] = e0;
            }
        } else if (s0 > e0) {
            if (win4[2] < s0 && win4[2] > e0 && win4[3] < s0 && win4[3] > e0)
                rom_memcpy(g_ram_0ad5, win4, 4u);
        } else if (s0 < e0) {
            if ((win4[2] < s0 || win4[2] > e0) && (win4[3] < s0 || win4[3] > e0))
                rom_memcpy(g_ram_0ad5, win4, 4u);
        }
    }

    fn_01e21940(ctx_ptr);
    *(uint8_t *)(root + 248u) = 0u;
    *out_mask = 2u;
    return 0u;
}

uint32_t fn_01e21e58(void *unused, uint32_t *out_mask)
{
    (void)unused;
    *out_mask = 2u;

    uint8_t *root = g_ram_3ab0;
    *(uint8_t *)(root + 256u) = 0u;
    *(uint8_t *)(root + 248u) = 0u;
    *(uint8_t *)(g_ram_3cb0 + 380u) = 0u;

    uint8_t *slp = *(uint8_t **)(root + 236u);
    if (slp == NULL)
        return 11u;

    if (*(uint8_t *)(slp + 236u) != 0u) {
        uint32_t (*get_ts)(void) = *(uint32_t (**)(void))(slp + 8u);
        uint32_t now = get_ts();
        slp = *(uint8_t **)(root + 236u);
        uint32_t base_ts = *(uint32_t *)(slp + 88u);
        void (*emit)(uint32_t, uint32_t, uint32_t) =
            *(void (**)(uint32_t, uint32_t, uint32_t))(slp + 28u);

        if ((uint32_t)(now - base_ts) >= 61u) {
            uint32_t stg = (*(uint8_t *)(slp + 240u) != 0u) ? 7u : 1u;
            uint32_t t1 = (*(uint32_t (**)(void))(slp + 8u))();
            emit(stg, base_ts, t1);

            slp = *(uint8_t **)(root + 236u);
            emit = *(void (**)(uint32_t, uint32_t, uint32_t))(slp + 28u);
            uint32_t t2 = (*(uint32_t (**)(void))(slp + 8u))();
            slp = *(uint8_t **)(root + 236u);
            uint32_t t3 = (*(uint32_t (**)(void))(slp + 8u))();
            emit(3u, t2, t3);
        } else {
            emit(3u, base_ts, base_ts);
        }

        slp = *(uint8_t **)(root + 236u);
        fn_01e21b7e(ro_01e37a35, (uint32_t)(*(uint8_t *)(slp + 235u)));
        slp = *(uint8_t **)(root + 236u);
    }

    fn_01e16cfa(*(void **)(slp + 16u));
    fn_01e16cfa(*(void **)(*(uint8_t **)(root + 236u) + 20u));
    fn_01e16cfa(*(void **)(*(uint8_t **)(root + 236u) + 24u));
    fn_01e15bd4(*(void **)(*(uint8_t **)(root + 236u) + 44u));
    fn_01e15bd4(*(void **)(root + 236u));
    *(void **)(root + 236u) = NULL;
    return 0u;
}

#else

typedef int tk5_imu_sc7a2x_host_stub_t;

#endif /* TK5_HOST_TEST */
