/* TK5 Board ADC, PMU Charger, Hardware Timer Rescale & BLE/RCSP Event Core
 * (Slice S01 of asm/reloc/10_text1_tu00.S, lines 3..2392).
 *
 * Dissolves all 53 remaining gates in 0x01e0025c..0x01e01522 (1,595 insns):
 *   fn_01e0025c, fn_01e0028e (+ alias tk5_boot_mmio_pack_0028e),
 *   fn_01e002da (+ alias tk5_adc_cal_h_at_0x81e),
 *   fn_01e0031e (+ absorbed C01 fn_01e00330),
 *   fn_01e00402 (hardware rti ADC ISR),
 *   fn_01e00462 (+ absorbed C02 fn_01e0049a),
 *   fn_01e0049e (+ absorbed C03 fn_01e004b6),
 *   fn_01e004c8, fn_01e004ea, fn_01e00522, fn_01e005a8, fn_01e0062e,
 *   fn_01e0063a, fn_01e0065e,
 *   fn_01e0066a (+ absorbed C04 fn_01e0067a),
 *   fn_01e00768,
 *   fn_01e00804 (+ absorbed C05 fn_01e0083a, fn_01e00846),
 *   fn_01e0085e, fn_01e008fc (+ alias tk5_settime_mode_pack_008fc),
 *   fn_01e00950 (+ alias tk5_delay_block_arm),
 *   fn_01e0097c, fn_01e00ace, fn_01e00b90, fn_01e00ba4, fn_01e00baa,
 *   fn_01e00bbc (+ alias tk5_rcsp_pack_half),
 *   fn_01e00be6, fn_01e00c8c, fn_01e00ce0, fn_01e00d3c, fn_01e00df2,
 *   fn_01e00e0a (+ alias tk5_delay_call_059b0),
 *   fn_01e00e34, fn_01e00e44 (+ alias tk5_pwr_gpio_delay),
 *   fn_01e00e50, fn_01e00e9a (+ alias tk5_adv_mode_notify),
 *   fn_01e00eea, fn_01e00f0c, fn_01e00fb6, fn_01e00ffc,
 *   fn_01e01056 (+ alias tk5_memset0),
 *   fn_01e0109c (+ absorbed C06 fn_01e014bc),
 *   fn_01e014e0 (C07 orphan stub of replaced fn_01e014cc),
 *   fn_01e014e4, fn_01e01504, fn_01e01522.
 */

#include <stddef.h>
#include <stdint.h>

#include "ac632n/mmio.h"
#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

#define PWR_CSYNC() __asm__ volatile("csync" ::: "memory")

/* Rodata tables / strings in asm/reloc/20_rodata.S */
typedef void (*ble_conn_cb_t)(uint32_t handle);
extern const ble_conn_cb_t ro_01e35e44[]; /* BLE connect hook array start */
extern const ble_conn_cb_t ro_01e35e48[]; /* BLE connect hook array end */
extern const char          ro_01e36418[]; /* "rcsp_task" */
extern const char          ro_01e36a72[]; /* "misc_task" */
extern const uint8_t       ro_01e3811c[]; /* RCSP transport ops table */
extern const uint8_t       ro_01e3813c[]; /* RCSP protocol ops table */
extern const uint8_t       ro_01e38148[]; /* RCSP init config */
extern const uint32_t      ro_01e385c8[]; /* RF TX dBm float threshold table (+1) */
extern const uint32_t      ro_01e38ca8[]; /* 16x HW timer prescaler table */
extern const uint8_t       ro_01e39af8[]; /* 16B RCSP auth default key */

/* External C / asm callees */
extern const char *fn_020056a8(void);
extern void        fn_02005860(void);
extern void        fn_02005864(void);
extern void        fn_02005868(uint32_t us);
extern void        fn_0200587e(void);
extern uint32_t    fn_0200588e(void);
extern void        fn_01e00304(uint16_t *tbl, uint32_t v);
extern uint32_t    fn_01e00438(void *obj);
extern void        fn_01e00518(uint32_t v);
extern int32_t     fn_01e00c9a(uint32_t mode);
extern void        fn_01e00cc8(uint16_t value, uint32_t mode, uint32_t index);
extern uint32_t    fn_01e00d30(void);
extern void        fn_01e01040(uint32_t key, uint32_t val);
extern uint32_t    fn_01e014cc(uint32_t key);
extern void        fn_01e015ec(void);
extern void        fn_01e0170a(void);
extern void        fn_01e01756(void);
extern void        fn_01e01802(void);
extern void        fn_01e02ce2(void);
extern uint32_t    fn_01e02f82(void);
extern uint32_t    fn_01e2ad0c(uint32_t a, uint32_t b);
extern int32_t     fn_01e2b032(uint32_t a, uint32_t b);
extern uint32_t    fn_01e2b95c(uint32_t a, uint32_t b);
extern uint32_t    fn_01e2bfc4(const void *buf, uint32_t off);
extern void        fn_01e2c338(uint32_t cmd, uint32_t argc, ...);
extern void        fn_01e2c590(void *buf, uint32_t len);
extern void        fn_01e2c5c6(void *buf, uint32_t len, uint32_t val);
extern void        fn_01e2c5d6(uint32_t key);
extern void        fn_01e2f8fc(uint32_t handle);
extern void        fn_01e2f938(uint32_t handle, uint32_t passkey);
extern void        fn_01e3225c(uint32_t id);
extern uint32_t    fn_01e32430(void (*cb)(void), uint32_t ms, uint32_t prio);
extern void        fn_01e32440(uint32_t id);
extern void       *fn_01e32b44(uint32_t size);
extern void        fn_01e32b90(void *ptr);
extern void        fn_01e33b00(void *cbuf, void *buf, uint32_t size);
extern void        fn_01e33b80(void *cbuf);
extern void        fn_01e33cc6(void *evt);
extern void       *fn_01e3402e(void *buf, uint32_t size);
extern void        fn_01e34146(void *arena);
extern void        fn_01e34224(void (*entry)(void), void *arg, const char *name);
extern void        fn_01e3426a(const char *name);
extern void        fn_01e3aa5a(int32_t idx);
extern void        fn_01e41a7c(void *ptr);

/* Forward declarations within this TU */
void     fn_01e0028e(uint32_t ch);
uint32_t fn_01e002da(uint32_t denom, uint32_t numer);
void     fn_01e0031e(void);
void     fn_01e005a8(uint32_t mode);
void     fn_01e0063a(uint32_t evt_sub);
void     fn_01e0066a(void);
void     fn_01e00768(void);
void     fn_01e0085e(void);
void     fn_01e008fc(void);
void     fn_01e00baa(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
void     fn_01e00bbc(uint32_t *out_pk, uint32_t handle);
void     fn_01e00ce0(uint32_t handle, uint32_t state, uint32_t notify);
int32_t  fn_01e00d3c(uint32_t en);
void     fn_01e00df2(void);
uint32_t fn_01e00e0a(uint8_t *t);
void     fn_01e00e34(void);
void     fn_01e00e44(uint32_t ms);
void     fn_01e00e50(uint32_t msg);
void     fn_01e00e9a(uint32_t mode);
void     fn_01e00eea(void);
void     fn_01e00f0c(uint8_t *mem);
void     fn_01e00fb6(const void *cfg);
void     fn_01e00ffc(void);
int32_t  fn_01e01056(void);

/* sub_01e0025c (10_text1_tu00.S:8) — configure PMU internal ADC mux */
void fn_01e0025c(uint32_t mux)
{
    volatile uint8_t *p = AC632N_MMIO_PTR(uint8_t, 0x001A1894u);
    uint8_t cur = p[0] & 0xE1u;
    if (mux != 0u) {
        p[0] = (uint8_t)(((mux << 1) & 0xFFFFE01Eu) | cur);
    } else {
        p[0] = cur;
        p[0] |= 32u;
        p[0] |= 64u;
        p[9] |= 32u;
    }
}

/* tk5_boot_mmio_pack_0028e / sub_01e0028e (10_text1_tu00.S:38) — start ADC */
void fn_01e0028e(uint32_t ch)
{
    (void)*(volatile uint16_t *)(void *)(g_ram_38b0 + 46u);
    *(uint16_t *)(void *)(g_ram_38b0 + 46u) = 0xFFFFu;

    uint32_t ch_bits = (ch << 8) & 0x0F00u;
    /* Literal 0xF06E (mis-symbolized as g_ram_f06e in asm) */
    uint32_t con = ch_bits | 0xF06Eu;
    if ((ch & 0xFFFFu) == 13u) {
        uint8_t st = g_ram_38b0[0];
        fn_01e0025c(ch >> 16);
        if (st > 1u) {
            con = ch_bits | 107u;
        }
    }

    volatile uint32_t *adc = AC632N_MMIO_PTR(uint32_t, 0x001E3100u);
    adc[0] = con;
    adc[0] |= 16u;
    adc[0] |= 64u;
}
extern void tk5_boot_mmio_pack_0028e(uint32_t ch)
    __attribute__((alias("fn_01e0028e")));

/* tk5_adc_cal_h_at_0x81e / sub_01e002da (10_text1_tu00.S:72) — VBG cal mV */
uint32_t fn_01e002da(uint32_t denom, uint32_t numer)
{
    uint16_t cal = *(const volatile uint16_t *)(uintptr_t)0x0000081Eu;
    uint32_t shift = (uint32_t)cal >> 4;
    int32_t delta = (int32_t)((shift & 15u) * 3u);
    if ((shift & 16u) != 0u) {
        delta = -delta;
    }
    uint32_t vbg_mv = (uint32_t)(delta + 801);
    return (vbg_mv * numer) / denom;
}
extern uint32_t tk5_adc_cal_h_at_0x81e(uint32_t denom, uint32_t numer)
    __attribute__((alias("fn_01e002da")));

/* sub_01e0031e (10_text1_tu00.S:114, absorbing C01 fn_01e00330) — ADC scan */
void fn_01e0031e(void)
{
    if (*(int32_t *)(void *)(g_ram_45a0 + 320u) != -1) {
        return;
    }

    volatile uint32_t *adc = AC632N_MMIO_PTR(uint32_t, 0x001E3100u);
    if ((adc[0] & 16u) != 0u) {
        g_ram_38b0[0] = 0u;
        return;
    }

    uint8_t st = g_ram_38b0[0];
    if (st == 2u) {
        *(uint16_t *)(void *)(g_ram_38b0 + 48u) =
            *(uint16_t *)(void *)(g_ram_38b0 + 46u);
        g_ram_38b0[0] = 3u;
        fn_01e0028e(13u);
        return;
    }

    if (st != 0u) {
        uint16_t sample = *(uint16_t *)(void *)(g_ram_38b0 + 46u);
        if (st == 3u) {
            uint16_t v48 = *(uint16_t *)(void *)(g_ram_38b0 + 48u);
            *(uint16_t *)(void *)(g_ram_38b0 + 44u) =
                (uint16_t)fn_01e002da(sample, v48);
        } else {
            uint32_t idx = g_ram_38b0[1];
            uint8_t *slot = g_ram_45a0 + 160u + (idx << 4);
            *(uint16_t *)(void *)(slot + 4u) = sample;
            uint32_t ch = *(uint32_t *)(void *)slot;
            if (ch == 13u) {
                fn_01e00304((uint16_t *)(void *)(g_ram_3e30 + 34u),
                            *(uint16_t *)(void *)(g_ram_38b0 + 46u));
            } else if (ch == 327693u) {
                fn_01e00304((uint16_t *)(void *)g_ram_3e30,
                            *(uint16_t *)(void *)(g_ram_38b0 + 46u));
            }
        }
        g_ram_38b0[0] = 0u;
    }

    int32_t cur = (int32_t)g_ram_38b0[1];
    for (;;) {
        cur++;
        if (cur > 9) {
            cur = 0;
            break;
        }
        if (*(int32_t *)(void *)(g_ram_45a0 + 160u + ((uint32_t)cur << 4)) != -1) {
            break;
        }
    }

    uint8_t *slot = g_ram_45a0 + 160u + (((uint32_t)cur & 0xFFu) << 4);
    uint32_t period = *(uint32_t *)(void *)(slot + 12u);
    if (period != 0u) {
        int32_t next_tick = *(int32_t *)(void *)(slot + 8u);
        int32_t now_tick = *(int32_t *)(void *)g_ram_0a74;
        if (next_tick < now_tick) {
            uint32_t ch = *(uint32_t *)(void *)slot;
            g_ram_38b0[0] = (ch == 196621u) ? 2u : 1u;
            fn_01e0028e(ch);
            *(uint32_t *)(void *)(slot + 8u) += *(uint32_t *)(void *)(slot + 12u);
        }
    } else {
        fn_01e0028e(*(uint32_t *)(void *)slot);
        g_ram_38b0[0] = 1u;
    }
    g_ram_38b0[1] = (uint8_t)cur;
}

/* sub_01e00402 (10_text1_tu00.S:224) — hardware rti ADC IRQ handler */
void __attribute__((interrupt(""))) fn_01e00402(void)
{
    volatile uint32_t *adc = AC632N_MMIO_PTR(uint32_t, 0x001E3100u);
    *(uint16_t *)(void *)(g_ram_38b0 + 46u) = (uint16_t)adc[1];
    fn_02005860();
    adc[0] = 64u;
    fn_02005864();
    if (g_ram_38b0[0] >= 2u) {
        fn_01e0031e();
    }
}

/* sub_01e00462 (10_text1_tu00.S:288, absorbing C02 fn_01e0049a) — ADC raw */
uint32_t fn_01e00462(uint32_t ch)
{
    if (ch == 13u) {
        return fn_01e00438(g_ram_3e30 + 34u);
    }
    if (ch == 327693u) {
        return fn_01e00438(g_ram_3e30);
    }
    uint8_t *p = g_ram_4644;
    for (int32_t i = 0; i <= 9; i++, p += 16u) {
        if (*(uint32_t *)(void *)(p - 4u) == ch) {
            return *(uint16_t *)(void *)p;
        }
    }
    return 1u;
}

/* sub_01e0049e (10_text1_tu00.S:325, absorbing C03 fn_01e004b6) — ADC mV */
uint32_t fn_01e0049e(uint32_t ch)
{
    if (ch == 196621u) {
        return *(uint16_t *)(void *)(g_ram_38b0 + 44u);
    }
    uint32_t vbg = fn_01e00462(13u);
    uint32_t raw = fn_01e00462(ch);
    return fn_01e002da(vbg, raw);
}

/* sub_01e004c8 (10_text1_tu00.S:355) — set charger current level */
void fn_01e004c8(uint32_t level)
{
    if (g_ram_0840[0] != (uint8_t)level) {
        g_ram_0840[0] = (uint8_t)level;
        volatile uint8_t *reg = AC632N_MMIO_PTR(uint8_t, 0x001A181Bu);
        *reg = (uint8_t)((*reg & 15u) | (level << 4));
    }
}

/* sub_01e004ea (10_text1_tu00.S:373) — charger VBAT ramp check timer */
void fn_01e004ea(void)
{
    uint32_t v = (fn_01e0049e(327693u) << 2) >> 1;
    if (v >= 1505u) {
        uint8_t *cfg = *(uint8_t **)(void *)g_ram_3d74;
        fn_01e004c8(cfg[4]);
        uint32_t tid = *(uint32_t *)(void *)(g_ram_3d74 + 16u);
        fn_01e3225c(tid & 0xFFFFu);
        *(uint32_t *)(void *)(g_ram_3d74 + 16u) = 0u;
    }
}

/* sub_01e00522 (10_text1_tu00.S:406) — configure PMU/LDO buck rails */
void fn_01e00522(void)
{
    volatile uint8_t *p = AC632N_MMIO_PTR(uint8_t, 0x001A1897u);
    p[3] = (uint8_t)(p[3] & 243u);
    p[1] = (uint8_t)((p[1] & 243u) | 4u);
    p[3] = (uint8_t)(p[3] & ~16u);
    p[1] = (uint8_t)((p[1] & 207u) | 32u);
    p[1] = (uint8_t)((p[1] & 252u) | 2u);
    p[1] = (uint8_t)(p[1] & 63u);
    p[0] = (uint8_t)((p[0] & 31u) | 64u);
    p[0] = (uint8_t)((p[0] & 231u) | 16u);
    p[0] = (uint8_t)(p[0] | 1u);
    p[0] = (uint8_t)(p[0] & ~2u);
    p[2] = (uint8_t)((p[2] & 240u) | 7u);
    p[2] = (uint8_t)((p[2] & 15u) | 112u);
    p[0] = (uint8_t)(p[0] & ~4u);
    p[3] = (uint8_t)(p[3] | 1u);
    p[3] = (uint8_t)(p[3] & ~2u);
}

/* sub_01e005a8 (10_text1_tu00.S:467) — switch PMU LDO/DCDC power mode */
void fn_01e005a8(uint32_t mode)
{
    if (g_ram_7020[24] == (uint8_t)mode) {
        return;
    }
    if (g_ram_3344[0] != 0u && mode != 4u && mode != 2u) {
        return;
    }
    g_ram_7020[24] = (uint8_t)mode;
    volatile uint8_t *p = AC632N_MMIO_PTR(uint8_t, 0x001A1890u);
    if (mode == 2u) {
        p[0] |= 4u;
        p[0] &= (uint8_t)~8u;
        p[6] &= (uint8_t)~64u;
        fn_02005868(1u);
    } else if (mode == 4u) {
        p[0] |= 4u;
        fn_01e00522();
        p[6] |= 64u;
        p[0] |= 8u;
        fn_02005868(1000u);
    } else if (mode == 3u) {
        fn_01e00522();
        p[6] |= 64u;
        p[0] |= 8u;
        fn_02005868(1000u);
        p[0] &= (uint8_t)~4u;
    }
}

/* sub_01e0062e (10_text1_tu00.S:530) — enter charge power mode */
void fn_01e0062e(void)
{
    fn_01e00518(1u);
    fn_01e005a8(4u);
}

/* sub_01e0063a (10_text1_tu00.S:543) — post power/charge sys_event */
void fn_01e0063a(uint32_t evt_sub)
{
    uint32_t ev[6];
    *(uint16_t *)(void *)ev = 4u;
    ev[1] = 1128810240u;
    ((uint8_t *)(void *)ev)[8] = (uint8_t)evt_sub;
    ev[3] = 0u;
    fn_01e33cc6(ev);
}

/* sub_01e0065e (10_text1_tu00.S:563) — exit charge power mode */
void fn_01e0065e(void)
{
    fn_01e00518(0u);
    fn_01e005a8(3u);
}

/* sub_01e0066a (10_text1_tu00.S:576, absorbing C04 fn_01e0067a) — VBUS poll */
void fn_01e0066a(void)
{
    if (g_ram_3cb0[203] != 0u) {
        return;
    }
    volatile uint8_t *pmu = AC632N_MMIO_PTR(uint8_t, 0x001A1819u);
    uint8_t *cfg = *(uint8_t **)(void *)(g_ram_3cb0 + 196u);

    if ((*pmu & 4u) != 0u) {
        uint16_t c = *(uint16_t *)(void *)(g_ram_38b0 + 50u);
        if (c < *(uint16_t *)(void *)(cfg + 10u)) {
            *(uint16_t *)(void *)(g_ram_38b0 + 50u) = (uint16_t)(c + 1u);
            return;
        }
        g_ram_3cb0[200] = 1u;
        *(uint16_t *)(void *)(g_ram_38b0 + 52u) = 0u;
        *(uint16_t *)(void *)(g_ram_38b0 + 54u) = 0u;
        if (g_ram_3cb0[201] == 0u) {
            return;
        }
        *(uint16_t *)(void *)(g_ram_38b0 + 50u) = 0u;
        fn_01e3225c(*(uint32_t *)(void *)(g_ram_3cb0 + 204u) & 0xFFFFu);
        *(uint32_t *)(void *)(g_ram_3cb0 + 204u) = 0u;
        fn_01e0062e();
        if ((g_ram_38b0[2] & 1u) != 0u) {
            return;
        }
        g_ram_38b0[2] = 1u;
        fn_01e0063a(4u);
    } else if ((*pmu & 8u) != 0u) {
        uint16_t c = *(uint16_t *)(void *)(g_ram_38b0 + 54u);
        if (c < *(uint16_t *)(void *)(cfg + 12u)) {
            *(uint16_t *)(void *)(g_ram_38b0 + 54u) = (uint16_t)(c + 1u);
            return;
        }
        g_ram_3cb0[200] = 1u;
        *(uint16_t *)(void *)(g_ram_38b0 + 52u) = 0u;
        *(uint16_t *)(void *)(g_ram_38b0 + 50u) = 0u;
        if (g_ram_3cb0[201] == 0u) {
            return;
        }
        *(uint16_t *)(void *)(g_ram_38b0 + 54u) = 0u;
        fn_01e3225c(*(uint32_t *)(void *)(g_ram_3cb0 + 204u) & 0xFFFFu);
        fn_01e0065e();
        *(uint32_t *)(void *)(g_ram_3cb0 + 204u) = 0u;
        if ((g_ram_38b0[2] & 4u) != 0u) {
            return;
        }
        cfg = *(uint8_t **)(void *)(g_ram_3cb0 + 196u);
        g_ram_38b0[2] = 4u;
        if (*(uint16_t *)(void *)(cfg + 8u) != 0u) {
            fn_01e0063a(3u);
        }
    } else {
        uint16_t c = *(uint16_t *)(void *)(g_ram_38b0 + 52u);
        if (c < (uint32_t)*(uint16_t *)(void *)(cfg + 8u) + 20u) {
            *(uint16_t *)(void *)(g_ram_38b0 + 52u) = (uint16_t)(c + 1u);
            return;
        }
        g_ram_3cb0[200] = 0u;
        *(uint16_t *)(void *)(g_ram_38b0 + 50u) = 0u;
        *(uint16_t *)(void *)(g_ram_38b0 + 54u) = 0u;
        if (g_ram_3cb0[201] == 0u) {
            return;
        }
        *(uint16_t *)(void *)(g_ram_38b0 + 52u) = 0u;
        fn_01e3225c(*(uint32_t *)(void *)(g_ram_3cb0 + 204u) & 0xFFFFu);
        *(uint32_t *)(void *)(g_ram_3cb0 + 204u) = 0u;
        fn_01e0065e();
        if ((g_ram_38b0[2] & 2u) != 0u) {
            return;
        }
        g_ram_38b0[2] = 2u;
        fn_01e0063a(5u);
    }
}

static inline uint32_t pmu_wkup_bit(uint8_t id)
{
    uint32_t d = (uint32_t)(uint8_t)(id - 53u);
    return (d <= 3u) ? ((66306u >> (d << 3)) & 3u) : 3u;
}

/* sub_01e00768 (10_text1_tu00.S:691) — enable PMU wakeup port 53 */
void fn_01e00768(void)
{
    volatile uint8_t *wk = AC632N_MMIO_PTR(uint8_t, 0x001A1860u);
    for (uint32_t off = 48u; off != 60u; off += 4u) {
        uint8_t *tbl = *(uint8_t **)(void *)(g_ram_3ab0 + 16u);
        uint8_t *entry = *(uint8_t **)(void *)(tbl + off);
        if (entry[4] == 53u) {
            fn_02005860();
            PWR_CSYNC();
            wk[7] |= (uint8_t)(1u << pmu_wkup_bit(entry[4]));
            wk[8] |= (uint8_t)(1u << pmu_wkup_bit(entry[4]));
            wk[0] |= (uint8_t)(1u << pmu_wkup_bit(entry[4]));
            fn_02005864();
        }
    }
}

/* sub_01e00804 (10_text1_tu00.S:756, absorbing C05 0083a & 00846) — full poll */
void fn_01e00804(void)
{
    volatile uint8_t *pmu = AC632N_MMIO_PTR(uint8_t, 0x001A1819u);
    if ((*pmu & 1u) != 0u && (*pmu & 4u) != 0u) {
        uint16_t cnt = *(uint16_t *)(void *)(g_ram_38b0 + 56u);
        if (cnt <= 4u) {
            *(uint16_t *)(void *)(g_ram_38b0 + 56u) = (uint16_t)(cnt + 1u);
            return;
        }
        *(uint16_t *)(void *)(g_ram_38b0 + 56u) = 0u;
        fn_01e3225c(*(uint32_t *)(void *)(g_ram_3cb0 + 208u) & 0xFFFFu);
        *(uint32_t *)(void *)(g_ram_3cb0 + 208u) = 0u;
        fn_01e0063a(2u);
        return;
    }

    *(uint16_t *)(void *)(g_ram_38b0 + 56u) = 0u;
    fn_01e3225c(*(uint32_t *)(void *)(g_ram_3cb0 + 208u) & 0xFFFFu);
    *(uint32_t *)(void *)(g_ram_3cb0 + 208u) = 0u;
    fn_01e00768();
}

/* sub_01e0085e (10_text1_tu00.S:808) — disable PMU wakeup port 53 */
void fn_01e0085e(void)
{
    volatile uint8_t *wk = AC632N_MMIO_PTR(uint8_t, 0x001A1860u);
    for (uint32_t off = 48u; off != 60u; off += 4u) {
        uint8_t *tbl = *(uint8_t **)(void *)(g_ram_3ab0 + 16u);
        uint8_t *entry = *(uint8_t **)(void *)(tbl + off);
        if (entry[4] == 53u) {
            fn_02005860();
            PWR_CSYNC();
            wk[7] |= (uint8_t)(1u << pmu_wkup_bit(entry[4]));
            wk[8] |= (uint8_t)(1u << pmu_wkup_bit(entry[4]));
            wk[0] &= (uint8_t)~(1u << pmu_wkup_bit(entry[4]));
            fn_02005864();
        }
    }
}

/* tk5_settime_mode_pack_008fc / sub_01e008fc (10_text1_tu00.S:873) — timer3 */
void fn_01e008fc(void)
{
    if (g_ram_38b0[496] == 0u) {
        return;
    }
    uint32_t ticks = *(uint32_t *)(void *)(g_ram_38b0 + 484u) * 12000u;
    uint32_t idx = 0u;
    uint32_t prd = 0u;
    for (; idx <= 15u; idx++) {
        prd = ticks / ro_01e38ca8[idx];
        if ((prd - 257u) <= 32509u) {
            break;
        }
    }
    volatile uint32_t *t = AC632N_MMIO_PTR(uint32_t, 0x001E0500u);
    t[1] = *(uint32_t *)(void *)(g_ram_38b0 + 500u);
    t[2] = prd;
    t[0] = (idx << 4) | 5121u;
}
extern void tk5_settime_mode_pack_008fc(void)
    __attribute__((alias("fn_01e008fc")));

/* tk5_delay_block_arm / sub_01e00950 (10_text1_tu00.S:910) — arm timer3 */
void fn_01e00950(uint32_t period_ms)
{
    if (*(uint32_t *)(void *)(g_ram_38b0 + 484u) == period_ms) {
        return;
    }
    *AC632N_MMIO_PTR(uint32_t, 0x001E0500u) = 16384u;
    *(uint32_t *)(void *)(g_ram_38b0 + 484u) = period_ms;
    g_ram_38b0[496] = 1u;
    *(uint32_t *)(void *)(g_ram_38b0 + 500u) = 0u;
    fn_01e008fc();
}
extern void tk5_delay_block_arm(uint32_t period_ms)
    __attribute__((alias("fn_01e00950")));

/* sub_01e0097c (10_text1_tu00.S:933) — charger hardware init */
uint32_t fn_01e0097c(uint32_t unused, uint8_t *cfg)
{
    (void)unused;
    *(uint8_t **)(void *)(g_ram_3cb0 + 196u) = cfg;
    if (cfg == NULL) {
        fn_0200587e();
    }
    g_ram_3cb0[202] = 0u;
    g_ram_3cb0[200] = 0u;
    fn_01e0085e();

    volatile uint8_t *pmu = AC632N_MMIO_PTR(uint8_t, 0x001A1819u);
    pmu[1] &= (uint8_t)~1u;

    uint8_t *c = *(uint8_t **)(void *)(g_ram_3cb0 + 196u);
    pmu[137] = (uint8_t)((pmu[137] & 252u) | (c[6] & 3u));
    c = *(uint8_t **)(void *)(g_ram_3cb0 + 196u);
    pmu[136] = (uint8_t)((pmu[136] & ~1u) | (c[5] & 1u));

    uint16_t cal = *(const volatile uint16_t *)(uintptr_t)0x0000081Eu;
    uint32_t trim = ((cal & 15u) == 15u) ? 6u : (cal & 15u);
    uint8_t target = (*(uint8_t **)(void *)(g_ram_3cb0 + 196u))[2];
    uint32_t vreg;
    if (target >= 6u) {
        uint32_t sum = trim + (uint8_t)(target - 6u);
        vreg = ((sum & 240u) > 15u) ? 15u : sum;
    } else {
        uint32_t sub = (uint8_t)(6u - target);
        vreg = (trim < sub) ? 0u : (trim - sub);
    }

    pmu[2] = (uint8_t)((pmu[2] & 240u) | (vreg & 15u));
    c = *(uint8_t **)(void *)(g_ram_3cb0 + 196u);
    pmu[3] = (uint8_t)((pmu[3] & 143u) | ((c[3] << 4) & 112u));
    pmu[2] &= 15u;
    g_ram_3cb0[200] = 0u;

    volatile uint32_t *t = AC632N_MMIO_PTR(uint32_t, 0x001E0400u);
    uint32_t hits = 0u;
    for (uint32_t i = 0u; (i & 0xFFu) != 20u; i++) {
        if ((*pmu & 4u) != 0u || (*pmu & 8u) != 0u) {
            hits++;
        }
        t[0] = 16384u;
        t[1] = 0u;
        t[2] = 12000u;
        t[0] = 69u;
        while ((int16_t)t[0] >= 0) {
        }
        t[0] = 16384u;
    }

    if ((hits & 0xFFu) >= 6u) {
        g_ram_3cb0[200] = 1u;
    }
    if (g_ram_3cb0[200] != 0u) {
        if (*(uint32_t *)(void *)(g_ram_3cb0 + 204u) == 0u) {
            *(uint32_t *)(void *)(g_ram_3cb0 + 204u) =
                fn_01e32430(fn_01e0066a, 2u, 1u);
        }
    } else {
        g_ram_38b0[2] = 2u;
    }
    g_ram_3cb0[202] = 1u;
    return 0u;
}

/* sub_01e00ace (10_text1_tu00.S:1079) — rescale HW PWM/timer periods on clk */
void fn_01e00ace(void)
{
    uint32_t old_clk = *(uint32_t *)(void *)g_ram_24d0;
    uint32_t new_clk = *(uint32_t *)(void *)g_ram_5610;
    if (new_clk == old_clk) {
        return;
    }

    volatile uint32_t *ctrl = AC632N_MMIO_PTR(uint32_t, 0x001E30E4u);
    uint32_t up = new_clk / old_clk;
    uint32_t dn = old_clk / new_clk;

    for (uint32_t i = 0u; i != 4u; i++) {
        if ((*ctrl & (256u << i)) == 0u) {
            continue;
        }
        volatile uint32_t *tmr = NULL;
        volatile uint32_t *pwm = NULL;
        switch (i) {
        case 0u:
            tmr = AC632N_MMIO_PTR(uint32_t, 0x001E3000u);
            pwm = AC632N_MMIO_PTR(uint32_t, 0x001E3064u);
            break;
        case 1u:
            tmr = AC632N_MMIO_PTR(uint32_t, 0x001E300Cu);
            pwm = AC632N_MMIO_PTR(uint32_t, 0x001E3074u);
            break;
        case 2u:
            tmr = AC632N_MMIO_PTR(uint32_t, 0x001E3018u);
            pwm = AC632N_MMIO_PTR(uint32_t, 0x001E3084u);
            break;
        default:
            tmr = AC632N_MMIO_PTR(uint32_t, 0x001E3024u);
            pwm = AC632N_MMIO_PTR(uint32_t, 0x001E3094u);
            break;
        }

        if (new_clk > old_clk) {
            tmr[2] *= up;
            pwm[3] *= up;
        } else {
            tmr[2] /= dn;
            pwm[3] /= dn;
        }
        pwm[2] = pwm[3];
    }
}

/* sub_01e00b90 (10_text1_tu00.S:1197) — assert trap (writes 0xAC to 0x1A184A) */
uint32_t fn_01e00b90(void)
{
    *AC632N_MMIO_PTR(uint8_t, 0x001A184Au) = 172u;
    fn_0200587e();
    return 0u;
}

/* sub_01e00ba4 (10_text1_tu00.S:1211) — calloc(count, size) via fn_01e32b44 */
void *fn_01e00ba4(uint32_t count, uint32_t size)
{
    return fn_01e32b44(count * size);
}

/* sub_01e00baa (10_text1_tu00.S:1220) — invoke BLE profile event callback */
void fn_01e00baa(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    typedef void (*prof_cb_t)(uint32_t, uint32_t, uint32_t, uint32_t);
    uint8_t *ops = *(uint8_t **)(void *)(g_ram_3ea0 + 40u);
    prof_cb_t cb = *(prof_cb_t *)(void *)(ops + 8u);
    if (cb != NULL) {
        cb(a0, a1, a2, a3);
    }
}

/* tk5_rcsp_pack_half / sub_01e00bbc (10_text1_tu00.S:1235) — notify passkey */
void fn_01e00bbc(uint32_t *out_pk, uint32_t handle)
{
    uint32_t buf_w[2];
    uint16_t *p16 = (uint16_t *)(void *)buf_w;
    *out_pk = 123456u;
    p16[1] = (uint16_t)handle;
    fn_01e2c590(&p16[1], 2u);
    fn_01e00baa(144u, (uint32_t)(uintptr_t)&p16[1], 6u, 0u);
}
extern void tk5_rcsp_pack_half(uint32_t *out_pk, uint32_t handle)
    __attribute__((alias("fn_01e00bbc")));

/* sub_01e00be6 (10_text1_tu00.S:1261) — BLE SM event callback */
void fn_01e00be6(uint32_t pkt_type, uint32_t unused, const uint8_t *pkt)
{
    (void)unused;
    uint32_t tmp = 0u;
    g_ram_38b0[4] = 0u;
    if (pkt_type != 4u) {
        return;
    }

    uint8_t ev = pkt[0];
    uint32_t d = (uint32_t)(ev - 208u);
    /* Literal 0x8015 (mis-symbolized as g_ram_8015 in asm) */
    if (d > 15u || (((1u << d) & 0x8015u) == 0u)) {
        return;
    }

    g_ram_38b0[4] = 1u;
    if (ev == 223u) {
        if (pkt[11] == 1u) {
            g_ram_3ea0[61] = 15u;
        }
    } else if (ev == 210u) {
        rom_memcpy(&tmp, pkt + 11u, 4u);
        fn_01e00baa(4u, (uint32_t)(uintptr_t)(pkt + 2u), 2u,
                    (uint32_t)(uintptr_t)(g_ram_3ea0 + 61u));
    } else if (ev == 212u) {
        fn_01e00baa(4u, (uint32_t)(uintptr_t)(pkt + 2u), 2u,
                    (uint32_t)(uintptr_t)(g_ram_3ea0 + 61u));
        uint16_t h = *(const uint16_t *)(const void *)(pkt + 2u);
        fn_01e00bbc(&tmp, h);
        fn_01e2f938(*(const uint16_t *)(const void *)(pkt + 2u), tmp);
    } else if (ev == 208u) {
        fn_01e2f8fc(fn_01e2bfc4(pkt, 2u));
        g_ram_3ea0[61] = 1u;
        fn_01e00baa(4u, (uint32_t)(uintptr_t)(pkt + 2u), 2u,
                    (uint32_t)(uintptr_t)(g_ram_3ea0 + 61u));
    }
}

/* sub_01e00c8c (10_text1_tu00.S:1328) — mark SM flag and notify passkey */
void fn_01e00c8c(uint32_t *out_pk, uint32_t handle)
{
    g_ram_38b0[4] |= 1u;
    fn_01e00bbc(out_pk, handle);
}

/* sub_01e00ce0 (10_text1_tu00.S:1385) — update BLE state & notify profile */
void fn_01e00ce0(uint32_t handle, uint32_t state, uint32_t notify)
{
    typedef void (*hook_t)(uint32_t);
    hook_t hook = *(hook_t *)(void *)(g_ram_3ea0 + 72u);
    if (hook != NULL) {
        hook(0u);
    }

    uint32_t buf_w[1];
    uint8_t *buf = (uint8_t *)(void *)buf_w;
    if (handle == 0u) {
        if (g_ram_3ea0[54] == (uint8_t)state) {
            return;
        }
        g_ram_3ea0[54] = (uint8_t)state;
        fn_01e2c5c6(buf, 1u, 0u);
    }
    if (notify != 0u) {
        buf[0] = (uint8_t)state;
        fn_01e2c5c6(buf, 1u, handle);
        fn_01e00baa(64u, (uint32_t)(uintptr_t)buf, 3u, 0u);
    }
}

/* sub_01e00d3c (10_text1_tu00.S:1437) — enable/disable BLE advertising */
int32_t fn_01e00d3c(uint32_t en)
{
    if (en != 0u && (g_ram_3ea0[55] & 15u) == 0u) {
        return -98;
    }

    uint32_t next_st;
    if (en != 0u) {
        uint8_t cur = (uint8_t)fn_01e00d30();
        if (fn_01e02f82() != 0u) {
            return -98;
        }
        if (cur > 5u || (((1u << cur) & 38u) == 0u)) {
            return -98;
        }
        if (fn_01e00c9a(0u) == -1) {
            return -98;
        }
        next_st = 32u;
    } else {
        next_st = 2u;
    }

    uint32_t cur_st = fn_01e00d30();
    if (cur_st >= 3u && cur_st != 32u && cur_st != 5u) {
        return -98;
    }
    if (cur_st == next_st) {
        return 0;
    }

    fn_01e00ce0(0u, next_st, 1u);
    if (en != 0u) {
        uint8_t *adv = *(uint8_t **)(void *)(g_ram_3ea0 + 44u);
        if (adv[21] == 90u) {
            fn_01e41a7c(adv + 23u);
            adv = *(uint8_t **)(void *)(g_ram_3ea0 + 44u);
        }
        fn_01e2c338(17u, 4u, *(uint16_t *)(void *)(adv + 10u),
                    (uint32_t)adv[12] >> 4, (uint32_t)adv[13], adv + 14u);
        adv = *(uint8_t **)(void *)(g_ram_3ea0 + 44u);
        fn_01e2c338(3u, 2u, (uint32_t)adv[8], *(uint32_t *)(void *)adv);
        adv = *(uint8_t **)(void *)(g_ram_3ea0 + 44u);
        fn_01e2c338(4u, 2u, (uint32_t)adv[9], *(uint32_t *)(void *)(adv + 4u));
    }
    fn_01e2c338(1u, 1u, en);
    return 0;
}

/* sub_01e00df2 (10_text1_tu00.S:1520) — re-enable advertising if configured */
void fn_01e00df2(void)
{
    uint8_t *adv = *(uint8_t **)(void *)(g_ram_3ea0 + 44u);
    if ((adv[12] & 15u) != 0u) {
        (void)fn_01e00d3c(1u);
    }
}

/* tk5_delay_call_059b0 / sub_01e00e0a (10_text1_tu00.S:1536) — cancel timer */
uint32_t fn_01e00e0a(uint8_t *t)
{
    if (t == NULL || t[17] == 0u) {
        return 0u;
    }
    uint32_t id = *(uint32_t *)(void *)(t + 8u);
    if (id == 0u) {
        return 0u;
    }
    if (t[16] != 0u) {
        fn_01e3225c(id & 0xFFFFu);
    } else {
        fn_01e32440(id & 0xFFFFu);
    }
    *(uint32_t *)(void *)(t + 8u) = 0u;
    return 1u;
}
extern uint32_t tk5_delay_call_059b0(uint8_t *t)
    __attribute__((alias("fn_01e00e0a")));

/* sub_01e00e34 (10_text1_tu00.S:1566) — cancel active adv soft-timer */
void fn_01e00e34(void)
{
    uint8_t *t = *(uint8_t **)(void *)(g_ram_4240 + 80u);
    if (t != NULL) {
        (void)fn_01e00e0a(t);
    }
}

/* tk5_pwr_gpio_delay / sub_01e00e44 (10_text1_tu00.S:1580) — ms delay */
void fn_01e00e44(uint32_t ms)
{
    rom_os_time_dly((ms + 9u) / 10u);
}
extern void tk5_pwr_gpio_delay(uint32_t ms)
    __attribute__((alias("fn_01e00e44")));

/* sub_01e00e50 (10_text1_tu00.S:1593) — post message to "misc_task" */
void fn_01e00e50(uint32_t msg)
{
    int32_t tries = 0;
    for (;;) {
        int32_t ret = rom_os_taskq_post_type(ro_01e36a72, 4, 1, (int *)&msg);
        uint32_t icfg_val;
        __asm__ volatile("%0 = icfg" : "=r"(icfg_val));
        if ((icfg_val & 0xFFu) != 0u) {
            break;
        }
        uint32_t in_irq = fn_0200588e();
        if (ret == 0 || in_irq != 0u) {
            break;
        }
        if (rom_strcmp(fn_020056a8(), ro_01e36a72) == 0) {
            break;
        }
        if (tries > 20) {
            break;
        }
        fn_01e00e44(1u);
        tries++;
    }
}

/* tk5_adv_mode_notify / sub_01e00e9a (10_text1_tu00.S:1630) — adv mode + TX */
void fn_01e00e9a(uint32_t mode)
{
    *(uint32_t *)(void *)(g_ram_4240 + 96u) = mode;
    fn_01e00e50(38u);
    if (*(uint32_t *)(void *)(g_ram_4240 + 96u) != 2u) {
        return;
    }

    const uint32_t *p = ro_01e385c8;
    int32_t idx = -1;
    int8_t cnt = -1;
    int32_t cmp;
    do {
        uint32_t a = p[-1];
        uint32_t b = *p++;
        uint32_t mid = fn_01e2b95c(fn_01e2ad0c(a, b), 0x3F000000u); /* 0.5f */
        cmp = fn_01e2b032(mid, 0x40800000u);                        /* 4.0f */
        idx++;
        cnt = (int8_t)(cnt + 1);
    } while (cmp < 0);

    if (cnt >= 0) {
        fn_01e3aa5a(idx);
    }
}
extern void tk5_adv_mode_notify(uint32_t mode)
    __attribute__((alias("fn_01e00e9a")));

/* sub_01e00eea (10_text1_tu00.S:1666) — clear RCSP RX status */
void fn_01e00eea(void)
{
    g_ram_38b0[36] = 0u;
    g_ram_3ab0[80] = 0u;
    rom_memset(g_ram_3d64, 0, 16u);
}

/* sub_01e00f0c (10_text1_tu00.S:1681) — initialize 1691B RCSP OTA arena */
void fn_01e00f0c(uint8_t *mem)
{
    rom_memset(mem, 0, 1691u);
    *(uint8_t **)(void *)(g_ram_3b04 + 8u) = mem;
    g_ram_3b04[12] = 1u;
    *(uint8_t **)(void *)(g_ram_3b04 + 16u) = mem + 512u;
    g_ram_3b04[20] = 1u;
    *(uint8_t **)(void *)(g_ram_3b04 + 4u) = mem + 768u;
    uint8_t *rx = mem + 968u;
    *(uint8_t **)(void *)(g_ram_3b04 + 0u) = rx;

    rom_memset(rx, 0, 720u);
    fn_01e33b00(rx + 8u, rx + 45u, 675u);

    uint8_t *ctx = *(uint8_t **)(void *)(g_ram_3b04 + 4u);
    rom_memset(ctx, 0, 200u);
    (void)rom_os_sem_create(ctx + 40u, 0);
    ctx = *(uint8_t **)(void *)(g_ram_3b04 + 4u);
    (void)rom_os_mutex_create(ctx + 120u);

    void *p0 = fn_01e3402e(*(void **)(void *)(g_ram_3b04 + 8u),
                           g_ram_3b04[12] != 0u ? 512u : 0u);
    ctx = *(uint8_t **)(void *)(g_ram_3b04 + 4u);
    *(void **)(void *)(ctx + 12u) = p0;

    void *p1 = fn_01e3402e(*(void **)(void *)(g_ram_3b04 + 16u),
                           g_ram_3b04[20] != 0u ? 256u : 0u);
    ctx = *(uint8_t **)(void *)(g_ram_3b04 + 4u);
    *(void **)(void *)(ctx + 0u) = p1;

    *(void **)(void *)(ctx + 4u) = ctx + 4u;
    *(void **)(void *)(ctx + 8u) = ctx + 4u;
    *(void **)(void *)(ctx + 16u) = ctx + 16u;
    *(void **)(void *)(ctx + 20u) = ctx + 16u;
    *(uint16_t *)(void *)(ctx + 30u) = 0xFFFFu;
    ctx[24] = 1u;
    ctx[26] = 0u;
}

/* sub_01e00fb6 (10_text1_tu00.S:1753) — bind RCSP config & reset arenas */
void fn_01e00fb6(const void *cfg)
{
    fn_02005860();
    uint8_t *ctx = *(uint8_t **)(void *)(g_ram_3ab0 + 88u);
    *(const void **)(void *)(ctx + 36u) = cfg;
    fn_02005864();

    uint8_t *rx = *(uint8_t **)(void *)(g_ram_3ab0 + 84u);
    fn_01e33b80(rx + 8u);
    rx = *(uint8_t **)(void *)(g_ram_3ab0 + 84u);
    rx[44] = 0u;

    ctx = *(uint8_t **)(void *)(g_ram_3ab0 + 88u);
    fn_01e34146(*(void **)(void *)(ctx + 12u));
    ctx = *(uint8_t **)(void *)(g_ram_3ab0 + 88u);
    fn_01e34146(*(void **)(void *)(ctx + 0u));
    ctx = *(uint8_t **)(void *)(g_ram_3ab0 + 88u);
    ctx[24] = 1u;
    *(uint16_t *)(void *)(ctx + 30u) = 0xFFFFu;
}

/* sub_01e00ffc (10_text1_tu00.S:1785) — register RCSP auth hook & default key */
void fn_01e00ffc(void)
{
    *(void (**)(void))(void *)(g_ram_3ab0 + 76u) = fn_01e015ec;
    rom_memcpy(g_ram_0b90, ro_01e39af8, 16u);
}

/* tk5_memset0 / sub_01e01056 (10_text1_tu00.S:1840) — pump conn-param update */
int32_t fn_01e01056(void)
{
    uint16_t handle = *(uint16_t *)(void *)(g_ram_3ea0 + 62u);
    if (handle == 0u) {
        return 0;
    }
    uint8_t state = g_ram_3ea0[60];
    uint32_t idx = state & 15u;
    uint32_t max = (uint32_t)state >> 4;
    if (idx < max) {
        g_ram_3ea0[60] = (uint8_t)((state & 240u) | ((state + 1u) & 15u));
        uint8_t *tbl = *(uint8_t **)(void *)(g_ram_3ea0 + 56u);
        fn_01e2c338(11u, 2u, (uint32_t)handle, tbl + (idx << 3));
        return 0;
    }
    *(uint16_t *)(void *)(g_ram_3ea0 + 62u) = 0u;
    return -98;
}
extern int32_t tk5_memset0(void) __attribute__((alias("fn_01e01056")));

/* sub_01e0109c (10_text1_tu00.S:1877, absorbing C06 fn_01e014bc) — BLE evt */
void fn_01e0109c(uint32_t pkt_type, uint32_t channel, const uint8_t *pkt,
                 uint32_t len)
{
    (void)channel;
    (void)len;
    g_ram_38b0[4] = 0u;

    if (pkt_type == 4u) {
        uint8_t ev = pkt[0];
        if (ev == 5u) {
            uint32_t h = fn_01e2bfc4(pkt, 3u);
            g_ram_38b0[4] = 1u;
            if (*(uint16_t *)(void *)(g_ram_38b0 + 58u) == h) {
                *(uint16_t *)(void *)(g_ram_38b0 + 58u) = 0u;
                fn_01e00cc8(0u, 0u, 0u);
                fn_01e2c338(25u, 3u, 0u, 0u, 0u);
            }
        } else if (ev == 8u || ev == 119u || ev == 182u) {
            g_ram_38b0[4] = 1u;
        } else if (ev == 226u) {
            g_ram_38b0[4] = 2u;
        } else if (ev == 183u) {
            g_ram_38b0[4] = (pkt[1] == 0u) ? 1u : 2u;
        } else if (ev == 181u) {
            uint32_t a = fn_01e2bfc4(pkt, 2u);
            uint32_t b = fn_01e2bfc4(pkt, 4u);
            g_ram_38b0[4] = 1u;
            fn_01e2c338(27u, 2u, a, (b - 3u) & 0xFFFFu);
        } else if (ev == 62u) {
            uint8_t sub = pkt[2];
            if (sub == 12u || sub == 3u || sub == 7u) {
                g_ram_38b0[4] = 1u;
            } else if (sub == 1u) {
                uint8_t st = pkt[3];
                if (st == 60u) {
                    g_ram_38b0[4] = 1u;
                } else if (st != 0u) {
                    g_ram_38b0[4] = (pkt[6] == 0u) ? 2u : 1u;
                } else {
                    uint32_t h = fn_01e2bfc4(pkt, 4u);
                    uint8_t role = pkt[6];
                    g_ram_38b0[4] = (role == 0u) ? 2u : 1u;
                    uint32_t mode = (role == 0u) ? 1u : 0u;
                    int32_t slot = fn_01e00c9a(mode);
                    if (slot == -1) {
                        /* Absorbed C06 fn_01e014bc */
                        fn_01e2c338(31u, 2u, h, 19u);
                        g_ram_38b0[4] = 0u;
                    } else {
                        fn_01e00cc8((uint16_t)h, mode, (uint32_t)slot & 0xFFu);
                        fn_01e2c338(25u, 3u, h, (uint32_t)slot,
                                    (role == 0u) ? 1u : 0u);
                    }
                }
            }
        }
    }

    if ((g_ram_38b0[4] & 1u) == 0u || pkt_type != 4u) {
        return;
    }

    uint32_t tmp_w[1];
    uint16_t *tmp = (uint16_t *)(void *)tmp_w;
    uint8_t ev = pkt[0];

    if (ev == 5u) {
        uint32_t h = fn_01e2bfc4(pkt, 3u);
        tmp[0] = (uint16_t)h;
        tmp[1] = pkt[5];
        if (*(uint16_t *)(void *)(g_ram_3ea0 + 62u) == h) {
            *(uint16_t *)(void *)(g_ram_3ea0 + 62u) = 0u;
        }
        if (*(uint16_t *)(void *)(g_ram_3ea0 + 64u) == h) {
            *(uint16_t *)(void *)(g_ram_3ea0 + 64u) = 0u;
            g_ram_3ea0[55] &= 15u;
            typedef void (*disc_cb_t)(uint32_t);
            disc_cb_t cb = *(disc_cb_t *)(void *)(g_ram_38b0 + 128u);
            if (cb != NULL) {
                cb(0u);
            }
            void *arena = *(void **)(void *)(g_ram_38b0 + 100u);
            if (arena != NULL) {
                fn_01e32b90(arena);
                *(void **)(void *)(g_ram_38b0 + 100u) = NULL;
            }
            *(uint32_t *)(void *)(g_ram_38b0 + 120u) = 0u;
            *(uint32_t *)(void *)(g_ram_38b0 + 132u) = 0u;
            fn_01e3426a(ro_01e36418);
            g_ram_3ea0[468] = 0u;
        }
        fn_01e2c5d6(h);
        fn_01e01040(h, 5u);
        fn_01e00ce0(h, 5u, 1u);
        fn_01e00baa(2u, (uint32_t)(uintptr_t)tmp, 4u, (uint32_t)(uintptr_t)pkt);
        if (g_ram_38b0[148] == 0u) {
            fn_01e00df2();
        }
    } else if (ev == 8u) {
        tmp[0] = (uint16_t)fn_01e2bfc4(pkt, 3u);
        tmp[1] = (uint16_t)((uint32_t)pkt[2] | ((uint32_t)g_ram_3ea0[61] << 8));
        fn_01e00baa(5u, (uint32_t)(uintptr_t)tmp, 4u, 0u);
    } else if (ev == 62u) {
        uint8_t sub = pkt[2];
        if (sub == 12u) {
            fn_01e00baa(8u, (uint32_t)(uintptr_t)tmp, 2u,
                        (uint32_t)(uintptr_t)pkt);
        } else if (sub == 3u) {
            tmp[0] = (uint16_t)fn_01e2bfc4(pkt, 4u);
            fn_01e00baa(7u, (uint32_t)(uintptr_t)tmp, 2u,
                        (uint32_t)(uintptr_t)pkt);
        } else if (sub == 7u) {
            tmp[0] = (uint16_t)fn_01e2bfc4(pkt, 3u);
            fn_01e00baa(9u, (uint32_t)(uintptr_t)tmp, 2u,
                        (uint32_t)(uintptr_t)pkt);
        } else if (sub == 1u) {
            if (pkt[3] != 0u) {
                fn_01e00ce0(0u, 2u, 1u);
                fn_01e00baa(pkt[3] == 60u ? 49u : 3u, (uint32_t)(uintptr_t)tmp,
                            2u, (uint32_t)(uintptr_t)pkt);
                fn_01e00df2();
                return;
            }
            uint32_t h = fn_01e2bfc4(pkt, 4u);
            tmp[0] = (uint16_t)h;
            *(uint16_t *)(void *)(g_ram_4240 + 94u) = (uint16_t)h;
            fn_01e00e34();
            fn_01e00e9a(2u);
            g_ram_4240[106] = 0u;
            for (const ble_conn_cb_t *p = ro_01e35e44; p < ro_01e35e48; p++) {
                (*p)(h);
            }
            if (g_ram_3ea0[55] <= 15u) {
                g_ram_3ea0[55] = (uint8_t)((g_ram_3ea0[55] & 15u) | 16u);
                fn_01e00eea();
                if (g_ram_3ea0[468] == 0u) {
                    uint8_t *rcsp = g_ram_3ea0 + 412u;
                    rom_memset(rcsp, 0, 64u);
                    *(const void **)(void *)(rcsp + 16u) = ro_01e3813c;
                    *(const void **)(void *)(rcsp + 4u) = ro_01e3811c;
                    uint8_t *arena = (uint8_t *)fn_01e32b44(1691u);
                    *(uint8_t **)(void *)(g_ram_38b0 + 100u) = arena;
                    if (arena == NULL) {
                        fn_0200587e();
                    }
                    fn_01e00f0c(arena);
                    (void)rom_os_sem_create(g_ram_4100, 0);
                    fn_01e34224(fn_01e02ce2, NULL, ro_01e36418);
                    g_ram_38b0[136] = 0u;
                    g_ram_38b0[5] = 0u;

                    typedef void (*reg_fn_t)(uint32_t, void (*)(void));
                    uint8_t *ops = *(uint8_t **)(void *)(rcsp + 4u);
                    (*(reg_fn_t *)(void *)(ops + 16u))(0u, fn_01e0170a);
                    ops = *(uint8_t **)(void *)(rcsp + 4u);
                    (*(reg_fn_t *)(void *)(ops + 20u))(0u, fn_01e01756);
                    ops = *(uint8_t **)(void *)(rcsp + 4u);
                    (*(reg_fn_t *)(void *)(ops + 24u))(0u, fn_01e01802);

                    fn_01e00fb6(ro_01e38148);
                    fn_01e00ffc();
                    g_ram_3ea0[468] = 1u;
                }
            }
            fn_01e01040(h, 3u);
            g_ram_3ea0[61] = 0u;
            fn_01e00ce0(h, 3u, 1u);
            fn_01e00ce0(0u, 2u, 0u);
            fn_01e00baa(1u, (uint32_t)(uintptr_t)tmp, 2u,
                        (uint32_t)(uintptr_t)pkt);
        }
    } else if (ev == 119u) {
        uint32_t h = fn_01e2bfc4(pkt, 2u);
        tmp[0] = (uint16_t)h;
        uint32_t st = fn_01e2bfc4(pkt, 4u);
        tmp[1] = (uint16_t)st;
        if (*(uint16_t *)(void *)(g_ram_3ea0 + 62u) == h) {
            if (st == 0u) {
                *(uint16_t *)(void *)(g_ram_3ea0 + 62u) = 0u;
                fn_01e00baa(48u, (uint32_t)(uintptr_t)tmp, 4u, 0u);
            } else if (fn_01e01056() == 0) {
                fn_01e00baa(48u, (uint32_t)(uintptr_t)tmp, 4u, 0u);
            }
        }
    } else if (ev == 181u) {
        tmp[0] = (uint16_t)fn_01e2bfc4(pkt, 2u);
        tmp[1] = (uint16_t)(fn_01e2bfc4(pkt, 4u) - 3u);
        fn_01e00baa(32u, (uint32_t)(uintptr_t)tmp, 4u, 0u);
    } else if (ev == 182u) {
        tmp[0] = (uint16_t)fn_01e2bfc4(pkt, 3u);
        tmp[1] = (uint16_t)fn_01e2bfc4(pkt, 5u);
        fn_01e00baa(65u, (uint32_t)(uintptr_t)tmp, 4u,
                    (uint32_t)(uintptr_t)pkt);
    } else if (ev == 183u) {
        if (g_ram_3ea0[55] >= 16u) {
            void (*cb)(void) = *(void (**)(void))(void *)(g_ram_3ea0 + 80u);
            if (cb != NULL) {
                cb();
            }
            fn_01e00baa(6u, 0u, 0u, 0u);
        }
    }
}

/* sub_01e014e4 (10_text1_tu00.S:2342) — disconnect BLE handle */
void fn_01e014e4(uint32_t handle)
{
    if (handle != 0u && fn_01e014cc(handle) != 4u) {
        fn_01e01040(handle, 4u);
        fn_01e2c338(31u, 2u, handle, 19u);
    }
}

/* sub_01e01504 (10_text1_tu00.S:2364) — disconnect active RCSP handle */
void fn_01e01504(void)
{
    uint16_t h = *(uint16_t *)(void *)(g_ram_3ea0 + 64u);
    if (h != 0u) {
        fn_01e014e4(h);
    }
}

/* sub_01e01522 (10_text1_tu00.S:2389) — adv enable wrapper (arg in r1) */
int32_t fn_01e01522(uint32_t unused, uint32_t en)
{
    (void)unused;
    return fn_01e00d3c(en);
}

/* Inert mid-entry stubs suppressing absorbed shared-frame gates in S01 */
void fn_01e00330(void) {}
void fn_01e0049a(void) {}
void fn_01e004b6(void) {}
void fn_01e0067a(void) {}
void fn_01e0083a(void) {}
void fn_01e00846(void) {}
void fn_01e014bc(void) {}
void fn_01e014e0(void) {}

#else
typedef int tk5_board_adc_pwr_host_stub_t;
#endif /* !TK5_HOST_TEST */
