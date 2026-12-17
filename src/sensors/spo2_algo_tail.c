/* TK5 SpO2/PPG & Accelerometer Driver / Softfloat Math Tail
 * (Slice S23 of asm/reloc/10_text1_tu00.S, lines 65896..67963).
 *
 * Dissolves the 16 unreplaced gates in 0x01e26206..0x01e2726a:
 *   fn_01e26206, fn_01e26268, fn_01e26332, fn_01e263ae,
 *   fn_01e26448, fn_01e264ac, fn_01e26510, fn_01e26584,
 *   fn_01e26a7a, fn_01e26afe, fn_01e26bec, fn_01e26c12,
 *   fn_01e26cb6 (Cluster C73 absorbed into fn_01e26c12; inert stub),
 *   fn_01e26d8a, fn_01e27226 (alias tk5_algo_f60_op_ad0c), fn_01e2726a.
 */

#include <stddef.h>
#include <stdint.h>

#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

/* External rodata tables from asm/reloc/20_rodata.S */
extern const uint32_t ro_01e39ad4[]; /* 9 float32 ODR table (36 bytes) */
extern const uint32_t ro_01e39b80[]; /* ±2^52 double table (16 bytes) */

/* External C / asm callees */
extern void     fn_01e088ee(void);
extern void     fn_01e08902(void);
extern void     fn_01e15bd4(void *ptr);
extern void    *fn_01e15c04(uint32_t size);
extern uint32_t fn_01e164e6(uint32_t seed, uint32_t *vals, uint32_t n);
extern void     fn_01e16fce(void *resampler, uint32_t unused, int16_t *in,
                            uint32_t in_cnt, uint32_t *out_cnt);
extern uint32_t fn_01e20cd4(uint32_t key);
extern int32_t  fn_01e26110(uint8_t dev_addr, uint8_t reg_addr, uint8_t *data,
                            uint8_t len);
extern int32_t  fn_01e26162(uint8_t dev_addr, uint8_t reg_addr, uint8_t *data,
                            uint8_t len);
extern void     fn_01e261c4(uint32_t msec);
extern int32_t  fn_01e261da(uint8_t *out);
extern void     fn_01e26d3a(uint32_t *obj, const int16_t *triple);
extern int32_t  fn_01e27d7a(uint32_t x, uint32_t *y);
extern uint32_t fn_01e298c8(uint32_t x, uint32_t y, uint32_t mode);
extern uint64_t fn_01e2a9fe(uint32_t a_lo, uint32_t a_hi, uint32_t b_lo,
                            uint32_t b_hi);
extern int32_t  fn_01e2b08c(uint32_t a, uint32_t b);
extern int32_t  fn_01e2b092(uint32_t a, uint32_t b);
extern uint32_t fn_01e2b3c2(uint32_t a, uint32_t b);
extern int32_t  fn_01e2b538(uint32_t lo, uint32_t hi);
extern int32_t  fn_01e2b57c(uint32_t f);
extern uint32_t fn_01e2b602(uint32_t d);
extern uint32_t fn_01e2b95c(uint32_t a, uint32_t b);
extern uint64_t fn_01e2ba9e(uint32_t a_lo, uint32_t a_hi, uint32_t b_lo,
                            uint32_t b_hi);
extern uint32_t fn_01e2baa6(uint32_t a, uint32_t b);
extern uint32_t fn_01e2bd22(uint32_t f);

typedef int32_t (*bma_bus_rw_fn)(uint8_t dev_addr, uint8_t reg_addr,
                                 uint8_t *data, uint8_t len);
typedef void (*bma_delay_fn)(uint32_t msec);

/* Sensor bus registration descriptor passed to ctx->cb(30, &desc) in fn_01e26584 */
typedef struct {
    uint32_t  field_00;   /* +0  (sp+36): *(u32*)(ctx->bus + 36) */
    uint32_t  i2c_freq;   /* +4  (sp+40): 400000 */
    uint8_t   flag_08;    /* +8  (sp+44): 1 */
    uint8_t   pad_09[3];  /* +9 */
    uint32_t  field_0c;   /* +12 (sp+48): *(u32*)(ctx->bus + 40) */
    uint32_t  period_us;  /* +16 (sp+52): (u32)(wm * 1e6 * 0.8f / odr) */
    uint16_t  watermark;  /* +20 (sp+56): wm */
    uint16_t  pad_16;     /* +22 */
    uint32_t  field_18;   /* +24 (sp+60): 1 */
    uint32_t  irq_mode;   /* +28 (sp+64): b[cfg+32] ? 0 : 2 */
    uint32_t  odr_f32;    /* +32 (sp+68): matched odr or 18.0f */
    uint32_t *odr_table;  /* +36 (sp+72): pointer to local 9-entry float table */
    uint8_t   odr_count;  /* +40 (sp+76): 9 */
    uint8_t   pad_29[2];  /* +41 */
    uint8_t   flag_2b;    /* +43 (sp+79): 0 */
} bma_reg_desc_t;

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

static inline bma_bus_rw_fn load_bus_fn(const uint8_t *base, uint32_t off)
{
    return *(const bma_bus_rw_fn *)(const void *)(base + off);
}

static inline bma_delay_fn load_delay_fn(const uint8_t *base, uint32_t off)
{
    return *(const bma_delay_fn *)(const void *)(base + off);
}

/* sub_01e26206 (10_text1_tu00.S:65896) — soft-reset BMA2x2, read chip_id & FIFO cfg */
int32_t fn_01e26206(void)
{
    uint8_t fifo_cfg = 0u;
    uint8_t reg = 182u; /* 0xB6 soft reset */
    int32_t ret;

    store_ptr(g_ram_3ab0, 304u, g_ram_0bf8);
    ret = load_bus_fn(g_ram_0bf8, 20u)(g_ram_0bf8[4], 20u, &reg, 1u);
    if (ret != 0) {
        return ret;
    }

    load_delay_fn(g_ram_0bf8, 32u)(30u);
    ret = load_bus_fn(g_ram_0bf8, 24u)(g_ram_0bf8[4], 0u, &reg, 1u);
    if (ret != 0) {
        return ret;
    }

    g_ram_0bf8[1] = reg;
    g_ram_0bf8[6] = 8u;
    g_ram_0bf8[7] = 5u;
    ret = fn_01e261da(&fifo_cfg);
    g_ram_0bf8[5] = fifo_cfg;
    return ret;
}

/* sub_01e26268 (10_text1_tu00.S:65944) — probe accelerometer over SPI or I2C */
uint32_t fn_01e26268(void *ctx)
{
    uint8_t *dev = g_ram_0b10 + 232;
    uint8_t *cfg0;
    uint32_t bus_type;

    store_ptr(g_ram_3ab0, 308u, ctx);
    *(bma_bus_rw_fn *)(void *)(dev + 20) = fn_01e26162;
    *(bma_bus_rw_fn *)(void *)(dev + 24) = fn_01e26110;
    *(bma_delay_fn *)(void *)(dev + 32) = fn_01e261c4;
    dev[1] = 0u;

    cfg0 = *(uint8_t **)(void *)ctx;
    bus_type = *(uint32_t *)(void *)(cfg0 + 28);
    if (bus_type == 3u) {
        int32_t i;
        for (i = 0; i < 2; i++) {
            if (fn_01e26206() == 0) {
                uint8_t id = (uint8_t)(g_ram_0b10[233] - 33u);
                if (id < 6u && ((53u >> id) & 1u) != 0u) {
                    return 0u;
                }
                fn_01e261c4(10u);
            }
        }
        return 1u;
    }

    if ((g_ram_0b10[236] | 16u) == 31u) {
        if (fn_01e26206() == 0) {
            uint8_t id = (uint8_t)(g_ram_0b10[233] - 33u);
            if (id < 6u && ((53u >> id) & 1u) != 0u) {
                return 0u;
            }
        }
    }

    {
        int32_t tries;
        for (tries = 2; tries != 0; tries--) {
            uint8_t addr = 15u;
            for (;;) {
                g_ram_0b10[236] = addr;
                if (addr > 31u) {
                    break;
                }
                if (fn_01e26206() == 0) {
                    uint8_t id = (uint8_t)(g_ram_0b10[233] - 33u);
                    if (id < 6u && ((53u >> id) & 1u) != 0u) {
                        return 0u;
                    }
                    fn_01e261c4(10u);
                }
                addr = (uint8_t)(g_ram_0b10[236] + 16u);
            }
        }
    }

    g_ram_0b10[236] = 31u;
    return 1u;
}

/* sub_01e26332 (10_text1_tu00.S:66034) — set BMA2x2 power mode (reg 0x11) */
int32_t fn_01e26332(uint32_t mode)
{
    uint8_t reg = 0u;
    uint8_t *dev = g_ram_0b10 + 232;
    int32_t ret;

    (void)load_bus_fn(g_ram_0b10, 256u)(g_ram_0b10[236], 17u, &reg, 1u);
    if (mode <= 2u && load_ptr(g_ram_3ab0, 304u) != NULL) {
        g_ram_0b10[234] = (uint8_t)(262912u >> (mode << 3));
    }

    dev[0] = (uint8_t)mode;
    reg = (uint8_t)((reg & 31u) | ((uint32_t)dev[2] << 5));
    (void)load_bus_fn(dev, 20u)(dev[4], 17u, &reg, 1u);
    ret = load_bus_fn(dev, 24u)(dev[4], 17u, &reg, 1u);
    dev[0] = (uint8_t)mode;
    return ret;
}

/* sub_01e263ae (10_text1_tu00.S:66086) — set BMA2x2 G-range (reg 0x0F) */
int32_t fn_01e263ae(uint32_t range)
{
    uint8_t *dev = (uint8_t *)load_ptr(g_ram_3ab0, 304u);
    uint8_t reg = 0u;
    int32_t ret;

    if (dev == NULL) {
        return (int32_t)(int8_t)129u;
    }

    if (range > 8u || (((1u << range) & 296u) == 0u)) {
        ret = 254;
    } else {
        int32_t rret = load_bus_fn(g_ram_0b10, 256u)(g_ram_0b10[236], 15u, &reg, 1u);
        if (range == 8u) {
            reg = (uint8_t)((reg & 240u) | 8u);
        } else if (range == 5u) {
            reg = (uint8_t)((reg & 240u) | 5u);
        } else if (range == 3u) {
            reg = (uint8_t)((reg & 240u) | 3u);
        }
        ret = load_bus_fn(g_ram_0b10, 252u)(g_ram_0b10[236], 15u, &reg, 1u) + rret;
        dev = (uint8_t *)load_ptr(g_ram_3ab0, 304u);
    }

    dev[7] = (uint8_t)range;
    return (int32_t)(int8_t)(uint8_t)ret;
}

/* sub_01e26448 (10_text1_tu00.S:66151) — clear INT_OUT_CTRL open-drain bit (reg 0x20) */
void fn_01e26448(uint32_t pin)
{
    uint8_t reg = 0u;

    if (load_ptr(g_ram_3ab0, 304u) == NULL) {
        return;
    }

    if (pin == 0u) {
        (void)load_bus_fn(g_ram_0bfc, 20u)(g_ram_0bfc[0], 32u, &reg, 1u);
        reg &= (uint8_t)~2u;
        (void)load_bus_fn(g_ram_0bfc, 16u)(g_ram_0bfc[0], 32u, &reg, 1u);
    } else if (pin == 1u) {
        (void)load_bus_fn(g_ram_0bfc, 20u)(g_ram_0bfc[0], 32u, &reg, 1u);
        reg &= (uint8_t)~8u;
        (void)load_bus_fn(g_ram_0bfc, 16u)(g_ram_0bfc[0], 32u, &reg, 1u);
    }
}

/* sub_01e264ac (10_text1_tu00.S:66201) — clear INT_OUT_CTRL level bit (reg 0x20) */
void fn_01e264ac(uint32_t pin)
{
    uint8_t reg = 0u;

    if (load_ptr(g_ram_3ab0, 304u) == NULL) {
        return;
    }

    if (pin == 0u) {
        (void)load_bus_fn(g_ram_0bfc, 20u)(g_ram_0bfc[0], 32u, &reg, 1u);
        reg &= (uint8_t)~1u;
        (void)load_bus_fn(g_ram_0bfc, 16u)(g_ram_0bfc[0], 32u, &reg, 1u);
    } else if (pin == 1u) {
        (void)load_bus_fn(g_ram_0bfc, 20u)(g_ram_0bfc[0], 32u, &reg, 1u);
        reg &= (uint8_t)~4u;
        (void)load_bus_fn(g_ram_0bfc, 16u)(g_ram_0bfc[0], 32u, &reg, 1u);
    }
}

/* sub_01e26510 (10_text1_tu00.S:66251) — configure BGW_SPI3_WDT bit (reg 0x34) */
void fn_01e26510(uint32_t pin, uint32_t val)
{
    uint8_t reg = 0u;

    if (load_ptr(g_ram_3ab0, 304u) == NULL) {
        return;
    }

    if (pin == 0u) {
        (void)load_bus_fn(g_ram_0bfc, 20u)(g_ram_0bfc[0], 52u, &reg, 1u);
        reg = (uint8_t)((reg & (uint8_t)~2u) | ((val << 1) & 2u));
        (void)load_bus_fn(g_ram_0bfc, 16u)(g_ram_0bfc[0], 52u, &reg, 1u);
    } else if (pin == 1u) {
        (void)load_bus_fn(g_ram_0bfc, 20u)(g_ram_0bfc[0], 52u, &reg, 1u);
        reg = (uint8_t)((reg & (uint8_t)~4u) | ((val << 2) & 4u));
        (void)load_bus_fn(g_ram_0bfc, 16u)(g_ram_0bfc[0], 52u, &reg, 1u);
    }
}

/* sub_01e26584 (10_text1_tu00.S:66307) — open & configure accelerometer driver */
uint32_t fn_01e26584(void *ctx)
{
    uint32_t rates[9];
    bma_reg_desc_t desc;
    uint8_t *ctx_b = (uint8_t *)ctx;
    uint8_t *cfg0;
    uint8_t *cfg1;
    uint8_t *cfg3;
    uint16_t wm;
    uint16_t cfg_wm;
    uint32_t odr;
    uint32_t matched;
    uint32_t sleep_code;
    void *buf;

    if (g_ram_3ab0[316] != 0u) {
        return 11u;
    }

    store_ptr(g_ram_3ab0, 308u, ctx);
    cfg0 = *(uint8_t **)(void *)(ctx_b + 0);

    wm = load_u16(g_ram_0b10, 12u);
    cfg_wm = *(uint16_t *)(void *)(cfg0 + 16);
    if (cfg_wm > wm) {
        store_u16(g_ram_0b10, 12u, cfg_wm);
        wm = cfg_wm;
    }
    if (wm >= 31u) {
        wm = 30u;
        store_u16(g_ram_0b10, 12u, 30u);
    }

    cfg3 = *(uint8_t **)(void *)(ctx_b + 12);
    odr = *(uint32_t *)(void *)(cfg3 + 56);
    if (fn_01e2b092(odr, 0u) > 0) {
        store_u32(g_ram_0b10, 52u, odr);
    } else {
        odr = load_u32(g_ram_0b10, 52u);
    }

    cfg1 = *(uint8_t **)(void *)(ctx_b + 4);
    desc.field_00 = *(uint32_t *)(void *)(cfg1 + 36);
    desc.i2c_freq = 400000u;
    desc.flag_08 = 1u;
    desc.field_0c = *(uint32_t *)(void *)(cfg1 + 40);
    desc.watermark = wm;
    desc.field_18 = 1u;
    desc.irq_mode = (cfg0[32] != 0u) ? 0u : 2u;
    desc.flag_2b = 0u;
    desc.period_us = fn_01e2bd22(
        fn_01e2b3c2(fn_01e2b95c(fn_01e2b602((uint32_t)wm * 1000000u), 1061997773u),
                    odr));

    rom_memcpy(rates, ro_01e39ad4, 36u);
    matched = fn_01e164e6(odr, rates, 9u);
    if (fn_01e2b092(matched, 0u) > 0) {
        desc.odr_f32 = load_u32(g_ram_0b10, 52u);
    } else {
        desc.odr_f32 = 1099956224u; /* 18.0f */
    }
    desc.odr_table = rates;
    desc.odr_count = 9u;

    (*(void (**)(uint32_t, const void *))(void *)(ctx_b + 16))(30u, &desc);

    buf = fn_01e15c04((uint32_t)load_u16(g_ram_0b10, 12u) * 6u);
    store_ptr(g_ram_3ab0, 312u, buf);
    store_ptr(g_ram_3cb0, 120u, buf);
    if (buf == NULL) {
        return 7u;
    }

    {
        uint8_t *dev = g_ram_0b10 + 232;
        int32_t attempt;
        int32_t found = 0;

        *(bma_bus_rw_fn *)(void *)(dev + 20) = fn_01e26162;
        *(bma_bus_rw_fn *)(void *)(dev + 24) = fn_01e26110;
        *(bma_delay_fn *)(void *)(dev + 32) = fn_01e261c4;
        dev[1] = 0u;

        for (attempt = 0; attempt < 2; attempt++) {
            uint32_t d;
            (void)fn_01e26206();
            d = (uint32_t)g_ram_0b10[233] - 33u;
            if (d <= 5u && ((1u << d) & 53u) != 0u) {
                found = 1;
                break;
            }
            fn_01e261c4(30u);
        }
        if (!found) {
            fn_01e15bd4(load_ptr(g_ram_3ab0, 312u));
            return 11u;
        }
    }

    (void)fn_01e26332(2u);

    {
        uint16_t range_g = load_u16(g_ram_0b10, 14u);
        uint32_t range_reg;
        if (range_g == 2u) {
            range_reg = 3u;
        } else if (range_g == 8u) {
            range_reg = 8u;
        } else {
            if (range_g != 4u) {
                store_u16(g_ram_0b10, 14u, 4u);
            }
            range_reg = 5u;
        }
        (void)fn_01e263ae(range_reg);
    }

    {
        uint8_t *sctx = (uint8_t *)load_ptr(g_ram_3ab0, 308u);
        uint8_t *scfg3 = *(uint8_t **)(void *)(sctx + 12);
        odr = *(uint32_t *)(void *)(scfg3 + 56);
        if (fn_01e2b092(odr, 0u) >= 1) {
            store_u32(g_ram_0b10, 52u, odr);
        } else {
            odr = load_u32(g_ram_0b10, 52u);
        }
    }

    if (fn_01e2b08c(odr, 1092616192u) == 0) {
        sleep_code = 13u;
    } else if (fn_01e2b08c(odr, 1099956224u) == 0) {
        sleep_code = 12u;
    } else if (fn_01e2b08c(odr, 1107820544u) == 0) {
        sleep_code = 11u;
    } else if (fn_01e2b08c(odr, 1117126656u) == 0) {
        sleep_code = 10u;
    } else if (fn_01e2b08c(odr, 1121714176u) == 0) {
        sleep_code = 9u;
    } else if (fn_01e2b08c(odr, 1124859904u) == 0) {
        sleep_code = 8u;
    } else if (fn_01e2b08c(odr, 1128923136u) == 0) {
        sleep_code = 7u;
    } else if (fn_01e2b08c(odr, 1132396544u) == 0) {
        sleep_code = 6u;
    } else if (fn_01e2b08c(odr, 1133740032u) == 0) {
        sleep_code = 5u;
    } else {
        store_u32(g_ram_0b10, 52u, 1099956224u);
        sleep_code = 12u;
    }

    {
        uint8_t *dev_ptr = (uint8_t *)load_ptr(g_ram_3ab0, 304u);
        uint8_t reg_bw = 0u;
        uint8_t reg_lpw = 0u;

        if (dev_ptr != NULL && g_ram_0b10[233] != 251u) {
            uint8_t *d = g_ram_0b10 + 236;
            (void)load_bus_fn(d, 20u)(d[0], 16u, &reg_bw, 1u);
            reg_bw = (uint8_t)((reg_bw & 224u) | 15u);
            (void)load_bus_fn(d, 16u)(d[0], 16u, &reg_bw, 1u);
            dev_ptr = (uint8_t *)load_ptr(g_ram_3ab0, 304u);
        }
        g_ram_0b10[238] = 15u;

        if (dev_ptr != NULL && (uint8_t)(sleep_code - 5u) <= 10u) {
            uint32_t idx = (sleep_code & 15u) - 5u;
            uint32_t dur = (idx <= 10u) ? ((idx + 5u) * 2u) : 0u;
            uint8_t *d = g_ram_0b10 + 236;
            (void)load_bus_fn(d, 20u)(d[0], 17u, &reg_lpw, 1u);
            reg_lpw = (uint8_t)((reg_lpw & 225u) | dur);
            (void)load_bus_fn(d, 16u)(d[0], 17u, &reg_lpw, 1u);
        }
    }

    if ((*(uint8_t **)(void *)(ctx_b + 0))[32] != 0u) {
        fn_01e26448(0u);
        fn_01e264ac(0u);
        fn_01e26448(1u);
        fn_01e264ac(1u);
    }

    if (load_u16(g_ram_0b10, 12u) >= 2u) {
        uint8_t reg_f1 = 0u;
        uint8_t reg_f2 = 0u;
        uint8_t fifo_cfg = 0u;
        uint8_t *d = g_ram_0b10 + 236;

        if (load_ptr(g_ram_3ab0, 304u) != NULL) {
            int32_t rret = load_bus_fn(d, 20u)(d[0], 62u, &reg_f1, 1u);
            int32_t wret;
            reg_f1 = (uint8_t)((reg_f1 & 31u) | 192u);
            wret = load_bus_fn(d, 16u)(d[0], 62u, &reg_f1, 1u);
            if ((uint8_t)(rret + wret) == 0u) {
                (void)fn_01e261da(&fifo_cfg);
                g_ram_0b10[237] = fifo_cfg;
            }
        }

        if (load_ptr(g_ram_3ab0, 304u) != NULL) {
            int32_t rret = load_bus_fn(d, 20u)(d[0], 62u, &reg_f2, 1u);
            int32_t wret;
            reg_f2 &= 252u;
            wret = load_bus_fn(d, 16u)(d[0], 62u, &reg_f2, 1u);
            if ((uint8_t)(rret + wret) == 0u) {
                fifo_cfg = 0u;
                (void)fn_01e261da(&fifo_cfg);
                g_ram_0b10[237] = fifo_cfg;
            }
        }
    }

    cfg0 = *(uint8_t **)(void *)(ctx_b + 0);
    if (cfg0[32] != 0u) {
        uint16_t wm2 = load_u16(g_ram_0b10, 12u);
        uint8_t reg_wm = 0u;
        uint8_t reg_en = 0u;
        uint8_t reg_map = 0u;
        uint8_t *d = g_ram_0b10 + 236;
        void *dev_ptr = load_ptr(g_ram_3ab0, 304u);

        if (dev_ptr != NULL) {
            if ((uint8_t)wm2 < 32u) {
                (void)load_bus_fn(d, 20u)(d[0], 61u, &reg_wm, 1u);
                reg_wm = (uint8_t)((reg_wm & 128u) | (wm2 & 127u));
                (void)load_bus_fn(d, 16u)(d[0], 61u, &reg_wm, 1u);
                dev_ptr = load_ptr(g_ram_3ab0, 304u);
            }
            if (dev_ptr != NULL) {
                (void)load_bus_fn(d, 20u)(d[0], 23u, &reg_en, 1u);
                reg_en |= 32u;
                (void)load_bus_fn(d, 16u)(d[0], 23u, &reg_en, 1u);
                if (load_ptr(g_ram_3ab0, 304u) != NULL) {
                    (void)load_bus_fn(d, 20u)(d[0], 26u, &reg_map, 1u);
                    reg_map |= 4u;
                    (void)load_bus_fn(d, 16u)(d[0], 26u, &reg_map, 1u);
                }
            }
        }
        cfg0 = *(uint8_t **)(void *)(ctx_b + 0);
    }

    if (*(uint32_t *)(void *)(cfg0 + 28) == 2u) {
        fn_01e26510(0u, 0u);
        fn_01e26510(1u, 1u);
    }

    if (load_ptr(g_ram_3ab0, 304u) != NULL) {
        uint8_t reg_lp = 0u;
        uint8_t *d = g_ram_0b10 + 236;
        (void)load_bus_fn(d, 20u)(d[0], 17u, &reg_lp, 1u);
        reg_lp |= 32u;
        (void)load_bus_fn(d, 16u)(d[0], 17u, &reg_lp, 1u);
    }

    (void)fn_01e26332(1u);
    g_ram_3ab0[316] = 1u;
    return 0u;
}

/* sub_01e26a7a (10_text1_tu00.S:66824) — burst-read count XYZ samples from FIFO (reg 0x3F) */
int32_t fn_01e26a7a(int16_t *out, uint32_t count)
{
    uint8_t buf[192];
    int32_t ret;
    uint32_t i;

    rom_memset(buf, 0, 192u);
    if (load_ptr(g_ram_3ab0, 304u) == NULL) {
        return (int32_t)(int8_t)129u;
    }

    ret = load_bus_fn(g_ram_0b10, 256u)(g_ram_0b10[236], 63u, buf,
                                        (uint8_t)(count * 6u));
    for (i = 0u; i < count; i++) {
        const uint8_t *p = &buf[i * 6u];
        int16_t x = (int16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8));
        int16_t y = (int16_t)((uint16_t)p[2] | ((uint16_t)p[3] << 8));
        int16_t z = (int16_t)((uint16_t)p[4] | ((uint16_t)p[5] << 8));
        out[i * 3u + 0u] = (int16_t)((uint32_t)(int32_t)x >> 4);
        out[i * 3u + 1u] = (int16_t)((uint32_t)(int32_t)y >> 4);
        out[i * 3u + 2u] = (int16_t)((uint32_t)(int32_t)z >> 4);
    }

    return (int32_t)(int8_t)(uint8_t)ret;
}

/* sub_01e26afe (10_text1_tu00.S:66884) — read pending accelerometer samples */
uint32_t fn_01e26afe(void *ctx, void **out_ptr)
{
    uint32_t count;
    int32_t err;

    if (g_ram_3ab0[316] == 0u) {
        return 6u;
    }

    if ((*(uint8_t **)(void *)ctx)[32] != 0u) {
        uint8_t st = 0u;
        if (load_ptr(g_ram_3ab0, 304u) == NULL) {
            return 9u;
        }
        (void)load_bus_fn(g_ram_0b10, 256u)(g_ram_0b10[236], 10u, &st, 1u);
        if ((st & 96u) == 0u) {
            return 9u;
        }
    }

    if (load_u16(g_ram_0b10, 12u) >= 2u) {
        uint8_t fstat = 0u;
        count = 0u;
        if (load_ptr(g_ram_3ab0, 304u) == NULL) {
            err = 129;
        } else {
            err = load_bus_fn(g_ram_0b10, 256u)(g_ram_0b10[236], 12u, &fstat, 1u);
            if ((fstat & 127u) != 0u) {
                uint32_t avail = (uint32_t)(fstat & 127u);
                uint8_t *sctx;
                uint32_t bus_type;

                count = load_u16(g_ram_0b10, 12u);
                if (avail < count) {
                    count = avail;
                }
                sctx = (uint8_t *)load_ptr(g_ram_3ab0, 308u);
                bus_type = *(uint32_t *)(void *)(*(uint8_t **)(void *)sctx + 28);
                if (bus_type == 2u) {
                    int32_t i;
                    for (i = 0; i < (int32_t)count; i++) {
                        uint8_t *base = (uint8_t *)load_ptr(g_ram_3ab0, 312u);
                        err += fn_01e26a7a((int16_t *)(void *)(base + (uint32_t)i * 6u), 1u);
                    }
                } else {
                    int16_t *dst = (int16_t *)load_ptr(g_ram_3ab0, 312u);
                    err = fn_01e26a7a(dst, count & 0xffu);
                }
            }
        }
    } else {
        int16_t *dst = (int16_t *)load_ptr(g_ram_3ab0, 312u);
        count = 1u;
        err = fn_01e26a7a(dst, 1u);
        if (err != 0) {
            count = 0u;
        }
    }

    store_u32(g_ram_0b10, 84u, count);
    *out_ptr = (void *)(g_ram_0b10 + 84);
    return ((err & 255) == 0) ? 0u : 9u;
}

/* sub_01e26bec (10_text1_tu00.S:66984) — close accelerometer driver */
uint32_t fn_01e26bec(void)
{
    if (g_ram_3ab0[316] == 0u) {
        return 6u;
    }

    (void)fn_01e26332(2u);
    fn_01e15bd4(load_ptr(g_ram_3ab0, 312u));
    g_ram_3ab0[316] = 0u;
    return 0u;
}

/* sub_01e26c12 + absorbed Cluster C73 fragment fn_01e26cb6 (10_text1_tu00.S:67004..67103) */
uint32_t fn_01e26c12(uint32_t dev_handle, uint32_t *req)
{
    uint32_t cmd;
    uint8_t *arg;

    if (g_ram_3ab0[316] == 0u) {
        return 6u;
    }

    cmd = req[0];
    arg = (uint8_t *)(uintptr_t)req[1];

    switch (cmd) {
    case 0u:
        arg[0] = 11u;
        return 0u;

    case 2u:
        *(uint32_t *)(void *)arg = load_u32(g_ram_0b10, 52u);
        return 0u;

    case 5u: {
        uint16_t *p = (uint16_t *)(void *)arg;
        p[0] = load_u16(g_ram_0b10, 14u);
        p[1] = 0u;
        p[2] = 0u;
        p[3] = 8u;
        p[4] = 0u;
        p[5] = 0u;
        return 0u;
    }

    case 6u: {
        uint16_t new_range = *(uint16_t *)(void *)arg;
        uint32_t reg_val;

        if (new_range == 0u) {
            return 4u;
        }
        if (new_range == load_u16(g_ram_0b10, 14u)) {
            return 4u;
        }
        if ((uint16_t)(new_range - 2u) > 6u) {
            return 4u;
        }
        if (((uint32_t)(new_range + 65535u) & (uint32_t)new_range) != 0u) {
            return 4u;
        }

        if (new_range == 8u) {
            reg_val = 8u;
        } else if (new_range == 4u) {
            reg_val = 5u;
        } else if (new_range == 2u) {
            reg_val = 3u;
        } else {
            return 11u;
        }

        if (fn_01e263ae(reg_val) == 0) {
            /* Absorbed Cluster C73 fragment fn_01e26cb6 */
            store_u16(g_ram_0b10, 14u, new_range);
            (void)fn_01e20cd4(dev_handle);
            return 0u;
        }
        return 11u;
    }

    case 34u:
        *(uint16_t *)(void *)arg = load_u16(g_ram_0b10, 12u);
        return 0u;

    default:
        return 1u;
    }
}

/* Cluster C73 tail fragment absorbed into fn_01e26c12; inert REPLACE stub. */
void fn_01e26cb6(void) {}

/* sub_01e26d8a (10_text1_tu00.S:67210) — scale & fan-out accelerometer batch to 8 slots */
uint32_t fn_01e26d8a(uint32_t unused, uint32_t *pkt)
{
    uint32_t count = pkt[0];
    int16_t *samples = *(int16_t **)(uintptr_t)pkt[1];
    uint32_t scale = load_u32(g_ram_3ab0, 340u);
    uint32_t i;

    (void)unused;

    for (i = 0u; i < count; i++) {
        int16_t *s = &samples[i * 3u];
        s[0] = (int16_t)fn_01e2b57c(fn_01e2b95c(scale, fn_01e2b602((uint32_t)(int32_t)s[0])));
        s[1] = (int16_t)fn_01e2b57c(fn_01e2b95c(scale, fn_01e2b602((uint32_t)(int32_t)s[1])));
        s[2] = (int16_t)fn_01e2b57c(fn_01e2b95c(scale, fn_01e2b602((uint32_t)(int32_t)s[2])));
    }

    for (i = 0u; i < 8u; i++) {
        uint8_t *slot = g_ram_4890 + i * 28u;
        fn_01e088ee();
        if (slot[24] != 0u && count != 0u && load_u32(slot, 0u) != 0u) {
            uint8_t *resampler = (uint8_t *)load_ptr(slot, 20u);
            if (resampler != NULL) {
                uint32_t out_n = 0u;
                uint32_t j;
                fn_01e16fce(resampler, 0u, samples, count, &out_n);
                for (j = 0u; j < out_n; j++) {
                    uint8_t *fbuf = *(uint8_t **)(void *)(resampler + 72);
                    uint32_t *fsrc = (uint32_t *)(void *)(fbuf + j * 12u);
                    int16_t triple[3];
                    triple[0] = (int16_t)fn_01e2b57c(fsrc[0]);
                    triple[1] = (int16_t)fn_01e2b57c(fsrc[1]);
                    triple[2] = (int16_t)fn_01e2b57c(fsrc[2]);
                    fn_01e26d3a((uint32_t *)(void *)(slot + 4), triple);
                }
            } else {
                uint32_t j;
                int16_t *p = samples;
                for (j = count; j != 0u; j--) {
                    fn_01e26d3a((uint32_t *)(void *)(slot + 4), p);
                    p += 3;
                }
                samples += count * 3u;
            }
        }
        fn_01e08902();
    }

    return 0u;
}

/* tk5_algo_f60_op_ad0c / fn_01e27226 (10_text1_tu00.S:67736) — IEEE float32 tanf */
uint32_t fn_01e27226(uint32_t x)
{
    uint32_t ix = x & 0x7fffffffu;

    if (ix <= 1061752794u) {
        return fn_01e298c8(x, 0u, 1u);
    }
    if (ix >= 2139095040u) {
        return fn_01e2baa6(x, x);
    }
    {
        uint32_t y[2];
        int32_t n = fn_01e27d7a(x, y);
        uint32_t mode = (uint32_t)(1 - ((n << 1) & 2));
        return fn_01e298c8(y[0], y[1], mode);
    }
}
uint32_t tk5_algo_f60_op_ad0c(uint32_t x) __attribute__((alias("fn_01e27226")));

/* sub_01e2726a (10_text1_tu00.S:67772) — IEEE double lrint(x) */
int32_t fn_01e2726a(uint32_t x_lo, uint32_t x_hi)
{
    uint32_t sx = x_hi >> 31;
    int32_t j0 = (int32_t)((x_hi >> 20) & 0x7ffu) - 1023;
    uint32_t mag;
    uint32_t res;

    if (j0 <= 19) {
        uint32_t t52_lo;
        uint32_t t52_hi;
        uint64_t w;
        uint64_t t;
        uint32_t t_hi;
        uint32_t exp;

        if (j0 < -1) {
            return 0;
        }
        t52_lo = ro_01e39b80[sx * 2u];
        t52_hi = ro_01e39b80[sx * 2u + 1u];
        w = fn_01e2a9fe(t52_lo, t52_hi, x_lo, x_hi);
        t = fn_01e2ba9e((uint32_t)w, (uint32_t)(w >> 32), t52_lo, t52_hi);
        t_hi = (uint32_t)(t >> 32);
        if ((t_hi & 0x7fffffffu) == 0u) {
            return 0;
        }
        exp = (t_hi >> 20) & 0x7ffu;
        mag = ((t_hi & 0xfffffu) | 0x100000u) >> (1043u - exp);
        res = sx ? (0u - mag) : mag;
        return (int32_t)res;
    }

    if (j0 > 30) {
        return fn_01e2b538(x_lo, x_hi);
    }

    {
        uint32_t t52_lo = ro_01e39b80[sx * 2u];
        uint32_t t52_hi = ro_01e39b80[sx * 2u + 1u];
        uint64_t w = fn_01e2a9fe(t52_lo, t52_hi, x_lo, x_hi);
        uint64_t t = fn_01e2ba9e((uint32_t)w, (uint32_t)(w >> 32), t52_lo, t52_hi);
        uint32_t t_lo = (uint32_t)t;
        uint32_t t_hi = (uint32_t)(t >> 32);
        uint32_t exp = (t_hi >> 20) & 0x7ffu;
        uint32_t rshift = 1075u - exp;
        uint32_t lo_part = (rshift < 32u) ? (t_lo >> rshift) : 0u;
        uint32_t hi_part = ((t_hi & 0xfffffu) | 0x100000u) << (exp - 1043u);

        mag = lo_part | hi_part;
        res = sx ? (0u - mag) : mag;
        return (int32_t)res;
    }
}

#else
typedef int tk5_spo2_algo_tail_host_stub_t;
#endif /* !TK5_HOST_TEST */
