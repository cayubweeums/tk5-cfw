/* TK5 BT RF / modem analog config, sleep save/restore, calibration helpers,
 * and monolithic bt_rf_init (Groups A & B of asm/reloc/30_text2_tu00.S).
 *
 * Dissolves the remaining 15 gates (2,805 insns) of 30_text2_tu00.S:
 *   Group A (12 gates): fn_01e3a644, fn_01e3a8c8, fn_01e3a952, fn_01e3aa66,
 *                       fn_01e3ab52, fn_01e3abac, fn_01e3ac98, fn_01e3ad18,
 *                       fn_01e3af1a, fn_01e3b156, fn_01e3b1ea, fn_01e3b280
 *   Group B (3 gates):  fn_01e3b2fa (absorbs shared-frame fn_01e3b588 & fn_01e3b74a)
 *
 * Together with src/ble/btctrler_task.c and the 9 gates in src/power/fuel_lut.c,
 * this dissolves 33/33 (100%) of the REPLACE-gated functions in 30_text2_tu00.S.
 */

#include <stddef.h>
#include <stdint.h>

#include "ac632n/mmio.h"
#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

/* Rodata LUTs (asm/reloc/20_rodata.S) */
extern const uint32_t ro_01e3a200[]; /* 81x u32 PLL fractional-N table */
extern const uint8_t  ro_01e3a34c[]; /* 81x u8  PLL integer-N table */
extern const uint32_t ro_01e3a3a0[]; /* 11x u32 RF cal table A */
extern const uint32_t ro_01e3a3cc[]; /* 11x u32 RF cal table B */
extern const uint32_t ro_01e3a3f8[]; /* 56x u32 AGC LUT low words */
extern const uint32_t ro_01e3a4d8[]; /* 56x u32 AGC LUT high words + 64 B tail */

/* External C / asm callees */
extern void     fn_02005860(void);
extern void     fn_02005864(void);
extern void     fn_0200587e(void);
extern void     fn_020058a2(uint32_t us);
extern void     fn_01e0028e(uint32_t ch);
extern uint16_t fn_01e01e62(const void *buf, uint32_t len);
extern void     fn_01e13d80(void);
extern void    *fn_01e32b3a(uint32_t size);
extern void     fn_01e32b90(void *ptr);
extern int32_t  fn_01e35320(uint32_t id, const void *buf, uint32_t len);
extern int32_t  fn_01e353b8(uint32_t id, void *buf, uint32_t len);
extern uint32_t fn_01e3ab24(uint32_t ch);
extern void     fn_01e3cb7a(void);
extern void     fn_01e3d204(void *buf);
extern void     fn_01e3d246(void *buf);

#define RF_BASE_PTR   AC632N_MMIO_PTR(uint32_t, AC632N_MMIO_RF_BASE)
#define RF_FC08_PTR   AC632N_MMIO_PTR(uint32_t, AC632N_MMIO_RF_REG_FC08)
#define RF_FC98_PTR   AC632N_MMIO_PTR(uint32_t, 0x001CFC98u)
#define RF_FD80_PTR   AC632N_MMIO_PTR(uint32_t, AC632N_MMIO_RF_REG_FD80)
#define RF_FDC0_PTR   AC632N_MMIO_PTR(uint32_t, AC632N_MMIO_RF_REG_FDC0)
#define ANA_BASE_PTR  AC632N_MMIO_PTR(uint32_t, AC632N_MMIO_ANA_BASE)
#define WL_BASE_PTR   AC632N_MMIO_PTR(uint32_t, AC632N_MMIO_WL_BASE)
#define WL_00B4_PTR   AC632N_MMIO_PTR(uint32_t, AC632N_MMIO_WL_REG_00B4)
#define WL_0120_PTR   AC632N_MMIO_PTR(uint32_t, AC632N_MMIO_WL_REG_0120)
#define ADC_BASE_PTR  AC632N_MMIO_PTR(uint32_t, AC632N_MMIO_ADC_BASE)
#define CORE_PWR_PTR  AC632N_MMIO_PTR(uint32_t, AC632N_MMIO_CORE_IRQ_BASE)
#define CORE_PWR2_PTR AC632N_MMIO_PTR(uint32_t, 0x001F2200u)
#define CLK_CON2_PTR  AC632N_MMIO_PTR(uint32_t, AC632N_MMIO_CLOCK_CON2)

static uint32_t bt_rf_read_le32(const uint8_t *p)
{
    return (uint32_t)p[0] |
           ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) |
           ((uint32_t)p[3] << 24);
}

static uint32_t bt_rf_read_u16_unaligned(const uint8_t *p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8);
}

static void bt_rf_write_u16_unaligned(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
}

static uint32_t bt_rf_iq_sample_pwr(volatile uint32_t *fdc, uint32_t delay_us)
{
    fdc[0] &= ~(1u << 17);
    fn_020058a2(delay_us);
    fdc[0] |= (1u << 17);
    while ((fdc[3] & (1u << 26)) != 0u) {
    }
    int32_t i_val = (int16_t)(fdc[4] >> 8);
    int32_t q_val = (int16_t)(fdc[5] >> 8);
    return (uint32_t)(i_val * i_val + q_val * q_val);
}

/* Shared TX IQ cal frontend setup (used by fn_01e3ad18 and fn_01e3b74a TX IQ) */
static void bt_rf_tx_iq_cal_enable(volatile uint32_t *rf, volatile uint32_t *fdc)
{
    fdc[0] = 0u;
    fdc[1] = 0u;
    fdc[2] = 0u;
    rf[40] |= (1u << 16); /* 0x1CFCA0 */
    fn_020058a2(2u);
    rf[31] |= 2u;         /* 0x1CFC7C */
    fn_020058a2(2u);
    rf[31] |= 4u;
    fn_020058a2(2u);
    fdc[2] |= 21u;
    fn_020058a2(2u);
    fdc[2] |= (1u << 25);
    fn_020058a2(2u);
    fdc[2] = fdc[2];      /* mandatory dummy volatile RMW */
    fn_020058a2(2u);
    fdc[2] = fdc[2];      /* mandatory dummy volatile RMW */
    fn_020058a2(2u);
    fdc[0] |= 42u;
    fn_020058a2(2u);
    fdc[0] |= 256u;
    fn_020058a2(2u);
    fdc[0] &= ~512u;
    fn_020058a2(2u);
    fdc[0] |= 3072u;
    fn_020058a2(2u);
    fdc[0] |= (1u << 16);
    fn_020058a2(2u);
    fdc[0] |= (1u << 17);
    fn_020058a2(2u);
    fdc[0] |= (1u << 21);
    fn_020058a2(2u);
    fdc[1] |= 128u;
    fn_020058a2(2u);
    fdc[1] |= 64u;
    fn_020058a2(2u);
    rf[9] |= 2048u;       /* 0x1CFC24 */
}

/* Shared TX IQ cal frontend teardown (used by fn_01e3ad18 and fn_01e3b74a) */
static void bt_rf_tx_iq_cal_disable(volatile uint32_t *rf, volatile uint32_t *fdc)
{
    rf[40] &= ~(1u << 16);
    fn_020058a2(2u);
    rf[31] &= ~2u;
    fn_020058a2(2u);
    rf[31] &= ~4u;
    fn_020058a2(2u);
    fdc[0] = 0u;
    fdc[1] = 0u;
    fdc[2] = 0u;
    fn_020058a2(2u);
    rf[9] &= ~2048u;
}

/* Shared VCO lock-status poll (3x volatile read ORed, bits [2:1]) */
static uint32_t bt_rf_vco_probe(volatile uint32_t *ana)
{
    ana[10] &= ~4u;
    fn_020058a2((uint32_t)g_ram_1148[6] * 5u);
    ana[10] |= 4u;
    fn_020058a2((uint32_t)g_ram_1148[6] * 60u);
    uint32_t s0 = ana[30];
    uint32_t s1 = ana[30];
    uint32_t s2 = ana[30];
    return ((s0 | s1 | s2) >> 1) & 3u;
}

/* =========================================================================
 * Group A: BT RF / modem sleep save/restore, analog config & cal helpers
 * ========================================================================= */

/* sub_01e3a644 (30_text2_tu00.S:46) — RF AGC 64-entry LUT & ctrl config */
void fn_01e3a644(uint32_t flag)
{
    volatile uint32_t *fd = RF_FD80_PTR;
    const uint8_t *tail = ((const uint8_t *)ro_01e3a4d8) + 224u;

    fd[0] |= 4096u;
    fd[0] |= 8192u;
    fd[0] |= 32768u;

    for (uint32_t i = 0u; i < 64u; i++) {
        fd[6] = i;
        fd[0] &= ~16384u;
        if (i <= 55u) {
            fd[7] = ro_01e3a3f8[i];
            fd[0] |= 16384u;
            fd[7] = ro_01e3a4d8[i];
        } else {
            const uint8_t *p = tail + (i - 56u) * 8u;
            fd[7] = bt_rf_read_le32(p);
            fd[0] |= 16384u;
            fd[7] = bt_rf_read_le32(p + 4u);
        }
    }

    uint32_t bit = flag & 1u;
    fd[0] &= ~8192u;
    fd[0] &= ~16384u;
    fd[0] &= ~4096u;
    fd[0] |= 32768u;
    fd[0] = (fd[0] & 0xFFF1FFFFu) | 0x000A0000u;
    fd[0] |= 1u;
    fd[0] = (fd[0] & 0xFFFFFFE1u) | 6u;
    fd[0] = (fd[0] & 0xFFFFFC3Fu) | 64u;
    fd[0] = (fd[0] & ~(1u << 10)) | (bit << 10);
    fd[0] &= ~(1u << 11);
    fd[0] &= ~(1u << 12);
    fd[0] &= ~(1u << 13);
    fd[0] &= ~(1u << 14);
    fd[0] |= (1u << 15);
    fd[0] &= ~(1u << 16);
    fd[0] = (fd[0] & ~(1u << 20)) | (bit << 20);
    fd[0] = (fd[0] & 0xF81FFFFFu) | 0x03C00000u;
    fd[0] &= ~(1u << 27);
    fd[0] &= ~(1u << 28);

    fd[1] = (fd[1] & 0xFFFFFFC0u) | 55u;
    fd[1] = (fd[1] & 0xFFFFC0FFu) | 9984u;
    fd[1] = (fd[1] & 0xFFFE3FFFu) | 81920u;
    fd[1] = (fd[1] & 0xFFF1FFFFu) | 655360u;
    fd[1] &= ~(1u << 20);
    fd[1] = (fd[1] & 0xFC3FFFFFu) | 12582912u;
    fd[1] = (fd[1] & 0xC3FFFFFFu) | 67108864u;
    fd[1] |= (1u << 30);

    fd[2] = (fd[2] & 0xFFFFFFC0u) | 41u;
    fd[2] = (fd[2] & 0xFFFFF03Fu) | 2624u;
    fd[2] = (fd[2] & 0xFFFC0FFFu) | 167936u;
    fd[2] = (fd[2] & 0xFF03FFFFu) | 11272192u;
    fd[2] = (fd[2] & 0xC0FFFFFFu) | 754974720u;
    fd[2] &= 0x3FFFFFFFu;

    fd[3] = (fd[3] & 0xFFFFFFC0u) | 47u;
    fd[3] = (fd[3] & 0xFFFFF03Fu) | 3520u;
    fd[3] = (fd[3] & 0xFFFC0FFFu) | 167936u;
    fd[3] = (fd[3] & 0xFF03FFFFu) | 11272192u;
    fd[3] &= 0xFCFFFFFFu;
    fd[3] &= 0x03FFFFFFu;

    fd[0] &= ~(1u << 15);
    fd[0] |= (1u << 15);
}

/* sub_01e3a8c8 (30_text2_tu00.S:232) — bt_rf_sleep_enter */
void fn_01e3a8c8(void)
{
    if (g_ram_1148[9] == 0u) {
        return;
    }

    uint8_t *buf = (uint8_t *)fn_01e32b3a(1020u);
    *(void **)(void *)g_ram_4e64 = buf;
    if (buf == NULL) {
        fn_0200587e();
    }

    rom_memcpy(buf,        (const void *)(uintptr_t)AC632N_MMIO_ANA_BASE, 160u);
    rom_memcpy(buf + 160u, (const void *)(uintptr_t)AC632N_MMIO_WL_BASE,  320u);
    rom_memcpy(buf + 480u, (const void *)(uintptr_t)AC632N_MMIO_RF_BASE,  528u);

    volatile uint32_t *wl = WL_00B4_PTR;
    uint32_t *tail = (uint32_t *)(void *)(buf + 1008u);
    tail[0] = wl[2];
    tail[1] = wl[0];
    tail[2] = wl[1];

    void *bb = fn_01e32b3a(352u);
    *(void **)(void *)g_ram_4e68 = bb;
    if (bb == NULL) {
        fn_0200587e();
    }
    fn_01e3d204(bb);
}

/* sub_01e3a952 (30_text2_tu00.S:283) — bt_rf_sleep_exit */
void fn_01e3a952(void)
{
    if (g_ram_1148[9] == 0u) {
        return;
    }

    volatile uint32_t *pwr = CORE_PWR_PTR;
    volatile uint32_t *clk = CLK_CON2_PTR;
    *CORE_PWR2_PTR = 1u;
    *clk = (*clk & 0xFFFF3FFFu) | 0x4000u;
    fn_020058a2((uint32_t)g_ram_1148[6] * 10u);

    *pwr |= 128u;
    *pwr = (*pwr & 0xFFE1FFFFu) | 0x000C0000u;
    fn_020058a2((uint32_t)g_ram_1148[6] * 10u);
    *pwr &= ~1u;
    fn_020058a2((uint32_t)g_ram_1148[6] * 10u);
    *pwr |= 1u;
    fn_020058a2((uint32_t)g_ram_1148[6] * 10u);

    *AC632N_MMIO_PTR(uint32_t, AC632N_MMIO_RF_REG_FC7C) |= 64u;
    volatile uint32_t *wl = WL_0120_PTR;
    wl[3] |= 1u;

    uint8_t *buf = *(uint8_t **)(void *)g_ram_4e64;
    const uint32_t *ana_src = (const uint32_t *)(const void *)buf;
    volatile uint32_t *ana = ANA_BASE_PTR;
    for (uint32_t i = 0u; i < 40u; i++) {
        if ((i & ~1u) != 8u) {
            ana[i] = ana_src[i];
        }
    }

    buf = *(uint8_t **)(void *)g_ram_4e64;
    rom_memcpy((void *)(uintptr_t)AC632N_MMIO_WL_BASE, buf + 160u, 320u);

    const uint32_t *rf_src = (const uint32_t *)(const void *)(buf + 480u);
    volatile uint32_t *rf = RF_BASE_PTR;
    /* Stock unsigned wrap check skips words 43 (0x1CFCAC) and 44 (0x1CFCB0). */
    for (uint32_t i = 0u; i < 132u; i++) {
        if ((uint32_t)(i - 43u) >= 2u) {
            rf[i] = rf_src[i];
        }
    }

    buf = *(uint8_t **)(void *)g_ram_4e64;
    const uint32_t *tail = (const uint32_t *)(const void *)(buf + 1008u);
    wl[0] = tail[1];
    wl[1] = tail[2];
    wl[2] = tail[0];
    wl[1] |= 32768u;
    wl[2] |= 32768u;

    fn_01e32b90(buf);
    fn_01e3d246(*(void **)(void *)g_ram_4e68);
    fn_01e32b90(*(void **)(void *)g_ram_4e68);
}

/* sub_01e3aa66 (30_text2_tu00.S:386) — rf_ana_init_defaults */
void fn_01e3aa66(void)
{
    volatile uint32_t *ana = ANA_BASE_PTR;
    volatile uint32_t *lrc3 = AC632N_MMIO_PTR(uint32_t, AC632N_MMIO_LRC_CON3);

    ana[21] |= 4096u;
    ana[21] &= ~2048u;
    ana[21] &= ~8192u;
    ana[21] |= 16384u;
    ana[21] |= 128u;
    ana[0] = 1216381925u;
    ana[1] = 68976662u;
    ana[2] = 0x000085D8u; /* stock asm mis-symbolized as g_ram_85d8 */
    ana[3] = 8928768u;
    ana[4] = 20983394u;
    ana[0] &= ~1984u;
    ana[1] &= 0xFFC7FFFFu;
    ana[0] |= 832u;
    ana[1] |= 1605632u;
    ana[5] = 13632792u;
    ana[6] = 4293317466u;
    ana[7] = 15u;
    ana[8] &= 0xFFF80FFFu;
    ana[8] |= 348160u;
    ana[10] = 44631775u;
    ana[11] = 1107735553u;

    *lrc3 |= 32u;
    *lrc3 = (*lrc3 & ~448u) | 256u;

    ana[4] |= 256u;
    ana[4] |= 33554432u;
    ana[4] &= ~512u;
}

/* sub_01e3ab52 (30_text2_tu00.S:478) — bt_rf_load_freq_offset */
void fn_01e3ab52(void)
{
    *(uint16_t *)(void *)(g_ram_1148 + 10) = 0u;
    g_ram_1148[12] = 0u;

    uint32_t buf_w[2];
    uint16_t *buf = (uint16_t *)(void *)buf_w;
    if ((uint8_t)fn_01e353b8(110u, buf, 6u) != 6u) {
        return;
    }

    if (buf[0] != fn_01e01e62(&buf[1], 4u)) {
        return;
    }

    uint32_t val = (uint32_t)buf[1] | ((uint32_t)buf[2] << 16);
    *(uint16_t *)(void *)(g_ram_1148 + 10) = (uint16_t)val;
    g_ram_1148[12] = 1u;
    if (((val << 16) + 13107200u) >= 26214401u) {
        *(uint16_t *)(void *)(g_ram_1148 + 10) = 0u;
    }
}

/* sub_01e3abac (30_text2_tu00.S:518) — rf_apply_iq_dc_cal */
void fn_01e3abac(void)
{
    volatile uint32_t *rf = RF_FC08_PTR;
    volatile uint32_t *ana2 = AC632N_MMIO_PTR(uint32_t, AC632N_MMIO_ANA_REG_1908);
    const uint8_t *cal = g_ram_4e3c;

    rf[0] &= ~0x3FFu;
    rf[0] |= bt_rf_read_u16_unaligned(cal + 2u) & 0x3FFu;
    rf[0] &= ~(0x3FFu << 10);
    rf[0] |= (bt_rf_read_u16_unaligned(cal + 4u) & 0x3FFu) << 10;

    rf[2] &= ~0xFFu;
    rf[2] |= (uint32_t)cal[6];
    rf[2] &= ~0xFF00u;
    /* Preserves stock quirk: (cal[8] | (cal[9]<<8)) << 8 masked to u16 -> cal[8]<<8 */
    rf[2] |= ((uint32_t)cal[8] << 8) & 0xFFFFu;
    rf[2] &= ~0x00FF0000u;
    rf[2] |= (uint32_t)cal[14] << 16;

    ana2[0] &= 0xFE01FFFFu;
    ana2[0] |= (uint32_t)cal[16] << 17;
    ana2[1] &= ~0xFFu;
    ana2[1] |= (uint32_t)cal[18];

    rf[3] &= ~0x1FFu;
    rf[3] |= bt_rf_read_u16_unaligned(cal + 20u) & 0x1FFu;
    rf[3] &= ~(0x1FFu << 9);
    rf[3] |= (bt_rf_read_u16_unaligned(cal + 22u) & 0x1FFu) << 9;
}

/* sub_01e3ac98 (30_text2_tu00.S:619) — rf_ana_cal_mode_tx */
void fn_01e3ac98(void)
{
    fn_01e3aa66();
    volatile uint32_t *ana = ANA_BASE_PTR;

    ana[0] |= 786432u;
    ana[1] &= ~2048u;
    ana[2] &= ~1u;
    ana[2] &= ~448u;
    ana[2] &= ~1u;
    ana[3] &= 0xFFE28FFFu;
    ana[3] &= 0xFFFF83FFu;
    ana[4] &= ~4u;
    ana[4] &= ~65536u;
    ana[3] |= 1442816u;
    ana[4] |= 5u;
    ana[4] |= 65536u;
    ana[3] |= 65536u;
    ana[5] |= 15u;
    ana[5] |= 0x0000C080u; /* stock asm mis-symbolized as g_ram_c080 */
    ana[6] = ana[6];       /* mandatory dummy volatile RMW */
    ana[7] |= 1572880u;
}

/* sub_01e3ad18 (30_text2_tu00.S:674) — rf_measure_iq_power */
uint32_t fn_01e3ad18(void)
{
    volatile uint32_t *ana = ANA_BASE_PTR;
    uint32_t saved[8];
    for (uint32_t i = 0u; i < 8u; i++) {
        saved[i] = ana[i];
    }

    fn_01e3ac98();

    volatile uint32_t *rf = RF_BASE_PTR;
    volatile uint32_t *fdc = RF_FDC0_PTR;
    bt_rf_tx_iq_cal_enable(rf, fdc);

    rf[4] &= ~0xFF00u;
    rf[4] = rf[4]; /* mandatory dummy volatile RMW */
    rf[4] &= ~0xFFu;
    rf[4] |= 120u;
    fn_020058a2(10u);

    for (uint32_t w = 0u; w < 3u; w++) {
        fdc[0] &= ~(1u << 17);
        fn_020058a2(2u);
        fdc[0] |= (1u << 17);
        while ((fdc[3] & (1u << 26)) != 0u) {
        }
    }

    uint32_t sum = 0u;
    for (uint32_t s = 0u; s < 25u; s++) {
        sum += bt_rf_iq_sample_pwr(fdc, 2u);
    }

    const uint8_t *cal = g_ram_4e3c;
    rf[4] &= ~0x00FF0000u;
    rf[4] |= (uint32_t)cal[14] << 16;
    rf[4] &= ~0xFF00u;
    rf[4] |= ((uint32_t)cal[8] << 8) & 0xFFFFu;
    rf[4] &= ~0xFFu;
    rf[4] |= (uint32_t)cal[6];

    bt_rf_tx_iq_cal_disable(rf, fdc);

    for (uint32_t i = 0u; i < 8u; i++) {
        ana[i] = saved[i];
    }
    return sum / 25u;
}

/* sub_01e3af1a (30_text2_tu00.S:863) — rf_apply_ldo_trim */
void fn_01e3af1a(uint32_t do_refine)
{
    uint8_t *ldo = g_ram_4e55;
    uint8_t b0 = ldo[0], b1 = ldo[1], b2 = ldo[2], b3 = ldo[3];
    uint8_t b4 = ldo[4], b6 = ldo[6], b7 = ldo[7], b9 = ldo[9];

    fn_020058a2(20u);

    uint32_t zeros = (b0 == 0u) + (b1 == 0u) + (b2 == 0u) + (b3 == 0u) +
                     (b4 == 0u) + (b6 == 0u) + (b7 == 0u) + (b9 == 0u);
    if (zeros > 2u) {
        return;
    }

    uint32_t pwr0 = (do_refine != 0u) ? fn_01e3ad18() : 0u;
    volatile uint32_t *ana = ANA_BASE_PTR;

    if ((bt_rf_read_u16_unaligned(ldo + 11u) & 1u) != 0u) {
        ana[11] &= ~(7u << 10);
        ana[11] |= ((uint32_t)ldo[0] & 7u) << 10;
    }
    if ((bt_rf_read_u16_unaligned(ldo + 11u) & 2u) != 0u) {
        ana[11] &= ~(7u << 13);
        ana[11] |= ((uint32_t)ldo[1] & 7u) << 13;
    }
    if ((bt_rf_read_u16_unaligned(ldo + 11u) & 4u) != 0u) {
        ana[11] &= ~(7u << 16);
        ana[11] |= ((uint32_t)ldo[2] & 7u) << 16;
    }
    if ((bt_rf_read_u16_unaligned(ldo + 11u) & 8u) != 0u) {
        ana[10] &= ~(7u << 24);
        ana[10] |= ((uint32_t)ldo[3] & 7u) << 24;
    }
    if ((bt_rf_read_u16_unaligned(ldo + 11u) & 16u) != 0u) {
        ana[8] &= ~(7u << 2);
        ana[8] |= ((uint32_t)ldo[4] << 2) & 28u;
    }
    if ((bt_rf_read_u16_unaligned(ldo + 11u) & 64u) != 0u) {
        ana[4] &= ~(3u << 22);
        ana[4] |= ((uint32_t)ldo[6] & 3u) << 22;
    }
    if ((bt_rf_read_u16_unaligned(ldo + 11u) & 128u) != 0u) {
        ana[6] &= ~(7u << 14);
        ana[6] |= ((uint32_t)ldo[7] & 7u) << 14;
    }
    if ((bt_rf_read_u16_unaligned(ldo + 11u) & 512u) != 0u) {
        ana[0] &= ~(7u << 21);
        ana[0] |= ((uint32_t)ldo[9] & 7u) << 21;
    }

    if (do_refine == 0u) {
        return;
    }

    fn_020058a2(50u);
    int32_t delta = (int32_t)(pwr0 - fn_01e3ad18());
    if (delta >= 4801 && (ldo[11] & 4u) != 0u) {
        uint8_t v = ldo[2];
        while (v <= 5u) {
            v = (uint8_t)(v + 1u);
            ldo[2] = v;
            ana[11] &= ~(7u << 16);
            ana[11] |= ((uint32_t)v & 7u) << 16;
            if ((ldo[11] & 4u) == 0u) {
                goto bump_once;
            }
        }
        return;
    }

bump_once:
    if (ldo[2] <= 5u) {
        uint8_t v = (uint8_t)(ldo[2] + 1u);
        ana[11] &= ~(7u << 16);
        ldo[2] = v;
        ana[11] |= ((uint32_t)v & 7u) << 16;
    }
}

/* sub_01e3b156 (30_text2_tu00.S:1086) — rf_ana_cal_mode_rx */
void fn_01e3b156(void)
{
    fn_01e3aa66();
    volatile uint32_t *ana = ANA_BASE_PTR;

    ana[0] &= ~1984u;
    ana[0] |= 960u;
    ana[6] &= 0x001FFFFFu;
    ana[6] |= 132120576u;
    ana[2] &= ~448u;
    ana[1] &= 0xFFFF0FFFu;
    ana[3] &= 0xFFE213FFu;
    ana[2] |= 448u;
    ana[1] |= 20480u;
    ana[3] |= 1408000u;
    ana[4] |= 5u;
    ana[4] |= 65536u;
    ana[1] |= 2048u;
    ana[2] |= 1u;
    ana[0] |= 786432u;
    ana[1] |= 1u;
    ana[5] |= 13u;
    ana[5] |= 0x0000C080u; /* stock asm mis-symbolized as g_ram_c080 */
    ana[6] |= 1048576u;
}

/* sub_01e3b1ea (30_text2_tu00.S:1142) — rf_adc_measure_mv */
uint32_t fn_01e3b1ea(uint32_t mux_sel)
{
    volatile uint32_t *ana = ANA_BASE_PTR;
    volatile uint32_t *adc = ADC_BASE_PTR;

    ana[0] &= ~(7u << 11);
    fn_01e13d80();
    fn_01e0028e(13u);

    uint32_t vbg_sum = 0u;
    for (uint32_t i = 0u; i < 10u; i++) {
        while ((int8_t)(adc[0] & 0xFFu) >= 0) {
        }
        vbg_sum += adc[1];
        adc[0] |= 64u;
    }

    ana[0] = (ana[0] & ~(7u << 11)) | ((mux_sel & 7u) << 11);
    fn_020058a2(200u);
    fn_01e0028e(15u);

    uint32_t sig_sum = 0u;
    for (uint32_t i = 0u; i < 10u; i++) {
        while ((int8_t)(adc[0] & 0xFFu) >= 0) {
        }
        sig_sum += adc[1];
        adc[0] |= 64u;
    }

    uint32_t cal = tk5_boot_info()->adc_vbg_cal;
    uint32_t vbg_avg = vbg_sum / 10u;
    uint32_t sig_avg = sig_sum / 10u;
    uint32_t vbg_mv = (((cal >> 4) & 31u) * 3u) + 801u;
    return (vbg_mv * sig_avg) / vbg_avg;
}

/* sub_01e3b280 (30_text2_tu00.S:1201) — rf_load_pll_channel_table */
void fn_01e3b280(void)
{
    volatile uint32_t *port = AC632N_MMIO_PTR(uint32_t, AC632N_MMIO_RF_REG_FCAC);
    port[0] = 0u;

    for (uint32_t i = 0u; i < 81u; i++) {
        uint32_t n_int = ro_01e3a34c[i];
        uint32_t band = fn_01e3ab24((uint8_t)(79u + i));
        uint32_t frac = ro_01e3a200[i];

        if ((uint32_t)(frac - 4194304u) >= 8388608u) {
            port[1] = (band << 12) | 524580u;
        } else {
            port[1] = (band << 12) | (524580u + 1048576u);
            if ((int32_t)frac <= 8388607) {
                frac += 8388608u;
                n_int -= 1u;
            } else {
                frac -= 8388608u;
            }
        }
        port[1] = (uint32_t)((int32_t)frac >> 4) | (n_int << 20);
    }
}

/* =========================================================================
 * Group B: Monolithic bt_rf_init (fn_01e3b2fa + absorbed b588 & b74a)
 * ========================================================================= */

static void bt_rf_ldo_update_mask(uint8_t *ldo, uint32_t bit, uint32_t val,
                                  int32_t center, int32_t check_lo)
{
    uint32_t mask = bt_rf_read_u16_unaligned(ldo + 11u);
    uint32_t cleared = mask & ~bit;
    uint32_t set = mask | bit;
    int32_t iv = (int32_t)val;
    uint32_t out = cleared;

    if (iv - center <= 2) {
        if (!check_lo || (center - iv <= 1)) {
            out = set;
        }
    }
    bt_rf_write_u16_unaligned(ldo + 11u, out);
}

/* LDO rails 0..3 all share ANA[11] mux + ANA[10]/ANA[11] 3-bit trim sweep */
static void bt_rf_ldo_cal_rail0123(uint8_t *ldo, uint32_t rail_idx,
                                   uint32_t mux_bits, uint32_t reg11_or,
                                   uint32_t shift, uint32_t thresh_mv,
                                   int32_t center)
{
    volatile uint32_t *ana = ANA_BASE_PTR;

    ana[11] &= 0xFF87FFFFu;
    ana[11] |= mux_bits;
    fn_020058a2(20u);

    uint8_t v = ldo[rail_idx];
    for (;;) {
        ana[10] &= ~(7u << 24);
        ana[11] &= 0xFFF803FFu;
        if (rail_idx < 3u) {
            ana[10] |= (3u << 24);
            ana[11] |= (((uint32_t)v & 7u) << shift) | reg11_or;
        } else {
            ana[10] |= ((uint32_t)v & 7u) << 24;
            ana[11] |= reg11_or;
        }
        fn_020058a2(2000u);
        uint32_t mv = fn_01e3b1ea(2u);
        v = ldo[rail_idx];
        if (mv > thresh_mv) {
            break;
        }
        v = (uint8_t)(v + 1u);
        ldo[rail_idx] = v;
        if (v >= 8u) {
            break;
        }
    }
    if (v >= 8u) {
        v = 7u;
        ldo[rail_idx] = v;
    }
    bt_rf_ldo_update_mask(ldo, 1u << rail_idx, v, center, 1);
}

static void bt_rf_cal_tx_lo_dc(volatile uint32_t *rf, volatile uint32_t *fdc,
                               uint8_t *cal)
{
    fn_01e3ac98();
    fdc[2] = 0u;
    fn_020058a2(2u);
    fdc[1] = 0u;
    fn_020058a2(2u);
    fdc[0] = 0u;
    fn_020058a2(2u);
    rf[40] |= (1u << 16);
    fn_020058a2(2u);
    rf[31] |= 2u;
    fn_020058a2(2u);
    rf[31] |= 4u;
    fn_020058a2(2u);
    fdc[2] |= 32u;
    fn_020058a2(2u);
    fdc[2] |= (1u << 25);
    fn_020058a2(2u);
    fn_020058a2(2u);
    fn_020058a2(2u);
    fdc[0] |= 32u;
    fn_020058a2(2u);
    fdc[0] |= 256u;
    fn_020058a2(2u);
    fdc[0] &= ~512u;
    fn_020058a2(2u);
    fdc[0] |= 3072u;
    fn_020058a2(2u);
    fdc[0] |= (1u << 16);
    fn_020058a2(2u);
    fdc[0] |= (1u << 17);
    fn_020058a2(2u);
    fdc[0] |= (1u << 21);
    fn_020058a2(2u);
    fdc[1] |= 128u;
    fn_020058a2(2u);
    fdc[1] |= 64u;
    fn_020058a2(2u);
    rf[9] |= 2048u;

    fdc[0] &= ~(1u << 17);
    fn_020058a2(5u);
    fdc[0] |= (1u << 17);
    while ((fdc[3] & (1u << 26)) != 0u) {
    }

    int32_t best_i = 0;
    int32_t best_q = 0;
    int32_t prev_best = 0;

    for (int32_t pass = 3; pass >= 0; pass--) {
        uint32_t min_pwr = 0xFFFFFFFFu;
        int32_t best = prev_best;

        for (int32_t val = -100; val < 100; val++) {
            switch (pass) {
            case 0:
            case 2:
                rf[2] &= ~0x3FFu;
                rf[2] |= ((uint32_t)val & 0x3FFu);
                break;
            case 1:
                rf[2] &= ~(0x3FFu << 10);
                rf[2] |= (((uint32_t)val << 10) & (0x3FFu << 10));
                break;
            case 3:
                rf[2] &= ~(0x3FFu << 10);
                rf[2] |= (((uint32_t)val << 10) & (0x3FFu << 10));
                rf[2] &= ~0x3FFu;
                break;
            }
            uint32_t pwr = bt_rf_iq_sample_pwr(fdc, 5u);
            if (pwr < min_pwr) {
                min_pwr = pwr;
                best = val;
            }
        }

        switch (pass) {
        case 0:
        case 2:
            rf[2] &= ~0x3FFu;
            rf[2] |= ((uint32_t)best & 0x3FFu);
            best_i = best;
            break;
        case 1:
        case 3:
            rf[2] &= ~(0x3FFu << 10);
            rf[2] |= (((uint32_t)best << 10) & (0x3FFu << 10));
            best_q = best;
            break;
        }
        prev_best = best;
    }

    bt_rf_write_u16_unaligned(cal + 2u, (uint32_t)best_i);
    bt_rf_write_u16_unaligned(cal + 4u, (uint32_t)best_q);
    bt_rf_tx_iq_cal_disable(rf, fdc);
}

static void bt_rf_cal_tx_iq(volatile uint32_t *rf, volatile uint32_t *fdc,
                            uint8_t *cal)
{
    fn_01e3ac98();
    bt_rf_tx_iq_cal_enable(rf, fdc);

    rf[4] &= ~0xFF00u;
    rf[4] |= 16384u;
    fdc[0] &= ~(1u << 17);
    fn_020058a2(2u);
    fdc[0] |= (1u << 17);
    while ((fdc[3] & (1u << 26)) != 0u) {
    }

    rf[4] &= ~0xFFu;
    uint32_t best_gain = 0u;
    uint32_t min_pwr = 0xFFFFFFFFu;
    for (uint32_t g = 30u; g < 90u; g++) {
        rf[4] |= g;
        uint32_t pwr = bt_rf_iq_sample_pwr(fdc, 2u);
        rf[4] &= ~0xFFu;
        if (pwr < min_pwr) {
            min_pwr = pwr;
            best_gain = g;
        }
    }
    rf[4] |= (best_gain & 0xFFu);
    bt_rf_write_u16_unaligned(cal + 6u, best_gain);

    rf[4] &= ~0x00FF0000u;
    rf[4] = rf[4]; /* mandatory dummy volatile RMW */
    rf[4] &= ~0x00FF0000u;

    uint32_t best_ph = best_gain;
    min_pwr = 0xFFFFFFFFu;
    for (uint32_t p = 65506u; (p & 0xFFFFu) != 30u; p++) {
        rf[4] |= (p & 0xFFu) << 16;
        uint32_t pwr = bt_rf_iq_sample_pwr(fdc, 2u);
        rf[4] &= ~0x00FF0000u;
        if (pwr < min_pwr) {
            min_pwr = pwr;
            best_ph = p;
        }
    }
    rf[4] |= ((best_ph << 16) + 0x00FF0000u) & 0x00FF0000u;

    uint32_t g16 = best_gain & 0xFFFFu;
    uint32_t q_val = (g16 <= 63u) ? (64u / g16) : ((best_gain >> 6) & 0x3FFu);
    uint32_t denom = (q_val * 10u) & 0xFFFFu;
    uint32_t g1 = 1200u / denom;
    uint32_t g2 = 1500u / denom;

    bt_rf_write_u16_unaligned(cal + 14u, best_ph);
    rf[4] &= ~0xFF00u;
    rf[4] |= 30720u; /* 120 << 8 */
    rf[4] &= ~0xFFu;
    rf[4] |= (g1 & 0xFFu);

    cal[9] = 0u;
    cal[8] = 120u;
    bt_rf_write_u16_unaligned(cal + 6u, g1);
    cal[13] = 0u;
    cal[12] = 150u;
    bt_rf_write_u16_unaligned(cal + 10u, g2);

    bt_rf_tx_iq_cal_disable(rf, fdc);
}

static void bt_rf_cal_rx_adc_dc(volatile uint32_t *rf, volatile uint32_t *rf98,
                                volatile uint32_t *ana, uint8_t *cal)
{
    uint32_t dma_buf[64];

    fn_01e3b156();
    ana[2] &= ~448u;
    ana[2] |= 448u;
    ana[3] &= 0xFFE28FFFu;
    ana[3] |= 1376256u;
    ana[1] &= ~2048u;
    ana[2] |= 1u;
    ana[1] &= ~1u;
    rf[31] |= 2u;
    rf98[2] |= (1u << 16);
    rf[31] |= 16u;
    rf[9] = rf[9]; /* mandatory dummy volatile RMW */
    rf[0] &= 0xF3FFFFFFu;

    rf98[9] = (uint32_t)(uintptr_t)dma_buf;
    rom_memset(dma_buf, 0, sizeof(dma_buf));

    ana[2] &= 0xFE01FFFFu;
    ana[2] = ana[2]; /* mandatory dummy volatile RMW */
    ana[3] &= ~0xFFu;
    ana[3] = ana[3]; /* mandatory dummy volatile RMW */
    ana[3] &= ~256u;
    ana[3] |= 512u;

    for (uint32_t w = 0u; w < 20u; w++) {
        rf98[8] = 0x400000u;
        while ((rf98[8] >> 16) != 0u) {
        }
    }

    uint32_t dc_acc[2] = { 0u, 0u };
    for (uint32_t ch = 0u; ch < 2u; ch++) {
        uint32_t cmd = ch | 0x400000u;
        int32_t prev_avg = 0;
        uint32_t has_prev = 0u;

        for (int32_t iter = 0;; iter++) {
            for (uint32_t c = 0u; c < 2u; c++) {
                rf98[8] = cmd;
                while ((rf98[8] >> 16) != 0u) {
                }
            }
            __asm__ volatile("" ::: "memory");

            volatile const uint32_t *vbuf = (volatile const uint32_t *)dma_buf;
            int32_t acc = 0;
            int32_t last_num = 0;
            for (int32_t k = 63; k > 0; k--) {
                uint32_t w = vbuf[k];
                int32_t lo = ((int32_t)(w << 16)) >> 3;
                acc = (lo + acc * 4088) / 4096;
                int32_t hi = ((int32_t)w >> 16) << 13;
                last_num = hi + acc * 4088;
                acc = last_num / 4096;
            }

            int32_t avg = last_num / 524288;
            int32_t abs_avg = (last_num < -524287) ? -avg : avg;
            uint32_t step = (abs_avg > 120) ? 4u : ((abs_avg > 60) ? 2u : 1u);

            if (ch != 0u) {
                if (last_num < -524287) {
                    ana[3] |= 256u;
                } else {
                    ana[3] &= ~256u;
                }
                ana[3] &= ~0xFFu;
                dc_acc[1] = (dc_acc[1] & 0xFFFFu) + step;
                ana[3] |= (dc_acc[1] & 0xFFu);
            } else {
                if (last_num < -524287) {
                    ana[2] |= (1u << 25);
                } else {
                    ana[2] &= ~(1u << 25);
                }
                ana[2] &= 0xFE01FFFFu;
                dc_acc[0] = (dc_acc[0] & 0xFFFFu) + step;
                ana[2] |= (dc_acc[0] & 0xFFu) << 17;
            }

            int32_t abs_chk = (last_num > -524288) ? avg : -avg;
            uint32_t done = (abs_chk < 26) ? 1u : 0u;
            done |= (((uint32_t)(avg * prev_avg) >> 31) & has_prev);
            if (done != 0u) {
                break;
            }
            if (iter >= 3001) {
                ana[2] &= 0xFE01FFFFu;
                ana[2] = ana[2]; /* mandatory dummy volatile RMW */
                ana[3] &= ~0xFFu;
                ana[3] = ana[3]; /* mandatory dummy volatile RMW */
                break;
            }
            prev_avg = avg;
            has_prev = 1u;
        }
    }

    bt_rf_write_u16_unaligned(cal + 16u, dc_acc[0]);
    bt_rf_write_u16_unaligned(cal + 18u, dc_acc[1]);

    rf[31] &= ~2u;
    rf98[2] &= ~(1u << 16);
    rf[31] &= ~16u;
    rf[0] |= 0x0C000000u;
}

static void bt_rf_cal_rx_iq(volatile uint32_t *rf, volatile uint32_t *rf98,
                            volatile uint32_t *fdc, uint8_t *cal)
{
    fn_01e3b156();
    fdc[2] = 0u;
    fn_020058a2(2u);
    fdc[1] = 0u;
    fn_020058a2(2u);
    fdc[0] = 0u;
    fn_020058a2(2u);
    rf98[2] |= (1u << 16);
    fn_020058a2(2u);
    rf[31] |= 2u;
    fn_020058a2(2u);
    rf[31] |= 4u;
    fn_020058a2(2u);
    fdc[2] |= 32u;
    fn_020058a2(2u);
    fdc[2] |= (1u << 25);
    fn_020058a2(2u);
    fdc[2] |= (1u << 16);
    fn_020058a2(2u);
    fdc[2] |= (1u << 20);
    fn_020058a2(2u);
    fdc[0] |= 32u;
    fn_020058a2(2u);
    fdc[0] |= 256u;
    fn_020058a2(2u);
    fdc[0] &= ~512u;
    fn_020058a2(2u);
    fdc[0] = fdc[0]; /* mandatory dummy volatile RMW */
    fn_020058a2(2u);
    fdc[0] |= (1u << 16);
    fn_020058a2(2u);
    fdc[0] |= (1u << 17);
    fn_020058a2(2u);
    fdc[0] |= (1u << 21);
    fn_020058a2(2u);
    fn_020058a2(2u);
    fdc[0] |= (1u << 24);
    fn_020058a2(2u);
    fdc[0] |= (1u << 25);
    fn_020058a2(2u);
    fdc[0] |= (1u << 29);
    fn_020058a2(2u);
    fdc[1] |= 128u;
    fn_020058a2(2u);
    fdc[1] |= 64u;
    fn_020058a2(2u);
    rf[9] |= 2048u;

    rf[5] &= 0xF803FFFFu;
    fn_020058a2(5u);
    rf[5] |= 66846720u;
    fn_020058a2(5u);
    rf[5] &= ~(0x1FFu << 9);
    fn_020058a2(20u);
    rf[5] &= ~0x1FFu;
    fn_020058a2(5u);

    uint32_t best_g = 0u;
    uint32_t min_pwr = 0xFFFFFFFFu;
    for (uint32_t g = 220u; g < 280u; g++) {
        rf[5] |= g;
        fn_020058a2(20u);
        int32_t sum = 0;
        for (uint32_t s = 0u; s < 20u; s++) {
            fdc[0] &= ~(1u << 25);
            fn_020058a2(5u);
            fdc[0] |= (1u << 25);
            while ((fdc[6] & (1u << 26)) != 0u) {
            }
            int32_t i_v = (int16_t)(fdc[7] >> 8);
            int32_t q_v = (int16_t)(fdc[8] >> 8);
            sum += i_v * i_v + q_v * q_v;
        }
        rf[5] &= ~0x1FFu;
        fn_020058a2(5u);
        uint32_t avg = (uint32_t)(sum / 20);
        if (avg < min_pwr) {
            min_pwr = avg;
            best_g = g;
        }
    }

    rf[5] |= (best_g & 0x1FFu);
    fn_020058a2(20u);
    bt_rf_write_u16_unaligned(cal + 20u, best_g);

    rf[5] &= ~(0x1FFu << 9);
    rf[5] = rf[5]; /* mandatory dummy volatile RMW */
    rf[5] &= ~(0x1FFu << 9);

    uint32_t best_p = best_g;
    min_pwr = 0xFFFFFFFFu;
    for (uint32_t p = 65496u; (p & 0xFFFFu) != 40u; p++) {
        fn_020058a2(5u);
        rf[5] |= (p & 0x1FFu) << 9;
        fn_020058a2(20u);
        int32_t sum = 0;
        for (uint32_t s = 0u; s < 20u; s++) {
            fdc[0] &= ~(1u << 25);
            fn_020058a2(5u);
            fdc[0] |= (1u << 25);
            while ((fdc[6] & (1u << 26)) != 0u) {
            }
            uint32_t raw_i = fdc[7];
            fn_020058a2(5u);
            uint32_t raw_q = fdc[8];
            fn_020058a2(5u);
            int32_t i_v = (int16_t)(raw_i >> 8);
            int32_t q_v = (int16_t)(raw_q >> 8);
            sum += i_v * i_v + q_v * q_v;
        }
        rf[5] &= ~(0x1FFu << 9);
        uint32_t avg = (uint32_t)(sum / 20);
        if (avg < min_pwr) {
            min_pwr = avg;
            best_p = p;
        }
    }

    rf[5] |= (best_p << 9) & 0x0003FE00u;
    bt_rf_write_u16_unaligned(cal + 22u, best_p);

    rf98[2] &= ~(1u << 16);
    fn_020058a2(2u);
    rf[31] &= ~2u;
    fn_020058a2(2u);
    rf[31] &= ~4u;
    fn_020058a2(2u);
    fdc[2] &= 0xFCFFFFFFu;
    fn_020058a2(2u);
    rf[9] &= ~2048u;
}

static void bt_rf_cal_ldo_all(volatile uint32_t *ana, uint8_t *ldo)
{
    uint32_t s0 = ana[0]; fn_020058a2(20u);
    uint32_t s1 = ana[1]; fn_020058a2(20u);
    uint32_t s2 = ana[2]; fn_020058a2(20u);
    uint32_t s3 = ana[3]; fn_020058a2(20u);
    uint32_t s4 = ana[4]; fn_020058a2(20u);
    uint32_t s5 = ana[5]; fn_020058a2(20u);
    uint32_t s6 = ana[6]; fn_020058a2(20u);
    uint32_t s8 = ana[8]; fn_020058a2(20u);
    (void)ana[9];         fn_020058a2(20u);
    (void)ana[10];        fn_020058a2(20u);

    for (uint32_t i = 0u; i < 10u; i++) {
        if (i != 8u) {
            ldo[i] = 0u;
        }
    }
    bt_rf_write_u16_unaligned(ldo + 11u, bt_rf_read_u16_unaligned(ldo + 11u) & 0xFD00u);

    fn_02005860();

    bt_rf_ldo_cal_rail0123(ldo, 0u, 2621440u, 434176u, 10u, 1050u, 3);
    bt_rf_ldo_cal_rail0123(ldo, 1u, 3670016u, 398336u, 13u, 1050u, 3);
    bt_rf_ldo_cal_rail0123(ldo, 2u, 4718592u,  46080u, 16u, 1050u, 3);
    bt_rf_ldo_cal_rail0123(ldo, 3u, 5767168u, 439296u, 24u,  900u, 2);

    /* Rail 4 */
    ana[11] &= 0xFF87FFFFu;
    ana[11] = ana[11]; /* mandatory dummy volatile RMW */
    fn_020058a2(20u);
    uint8_t v = ldo[4];
    for (;;) {
        ana[8] &= 0xFF1FFFE1u;
        ana[8] |= (((uint32_t)v << 2) & 28u) | 6291456u;
        fn_020058a2(2000u);
        uint32_t mv = fn_01e3b1ea(1u);
        v = ldo[4];
        if (mv > 1050u) {
            break;
        }
        v = (uint8_t)(v + 1u);
        ldo[4] = v;
        if (v >= 8u) {
            break;
        }
    }
    if (v >= 8u) {
        v = 7u;
        ldo[4] = v;
    }
    bt_rf_ldo_update_mask(ldo, 16u, v, 3, 1);
    ana[8] = s8;
    fn_020058a2(20u);

    /* Rail 6 */
    v = ldo[6];
    for (;;) {
        ana[0] = 1151816677u;
        ana[3] = 34422272u;
        ana[4] = (((uint32_t)v << 22) & 12582912u) | 17634981u;
        fn_020058a2(2000u);
        uint32_t mv = fn_01e3b1ea(2u);
        v = ldo[6];
        if (mv > 850u) {
            break;
        }
        v = (uint8_t)(v + 1u);
        ldo[6] = v;
        if (v >= 4u) {
            break;
        }
    }
    if (v >= 4u) {
        v = 3u;
        ldo[6] = v;
    }
    bt_rf_ldo_update_mask(ldo, 64u, v, 1, 0);
    ana[0] = s0;
    ana[3] = s3;
    ana[4] = s4;
    fn_020058a2(20u);

    /* Rail 7 */
    v = ldo[7];
    for (;;) {
        ana[0] = 1151816677u - 32768u;
        ana[5] = 147899803u;
        ana[6] = (((uint32_t)v << 14) & 114688u) | 4293268314u;
        fn_020058a2(2000u);
        uint32_t mv = fn_01e3b1ea(2u);
        v = ldo[7];
        if (mv > 1050u) {
            break;
        }
        v = (uint8_t)(v + 1u);
        ldo[7] = v;
        if (v >= 8u) {
            break;
        }
    }
    if (v >= 8u) {
        v = 7u;
        ldo[7] = v;
    }
    bt_rf_ldo_update_mask(ldo, 128u, v, 3, 1);
    ana[0] = s0;
    ana[5] = s5;
    ana[6] = s6;
    fn_020058a2(20u);

    /* Rail 9 */
    v = ldo[9];
    for (;;) {
        ana[0] = (1225773797u & ~(7u << 21)) | (((uint32_t)v & 7u) << 21);
        ana[1] |= 4194304u;
        ana[2] |= 1u;
        fn_020058a2(2000u);
        uint32_t mv = fn_01e3b1ea(2u);
        v = ldo[9];
        if (mv > 1100u) {
            break;
        }
        v = (uint8_t)(v + 1u);
        ldo[9] = v;
        if (v >= 8u) {
            break;
        }
    }
    if (v >= 8u) {
        v = 7u;
        ldo[9] = v;
    }
    bt_rf_ldo_update_mask(ldo, 512u, v, 4, 1);
    ana[0] = s0;
    ana[1] = s1;
    ana[2] = s2;
    ana[0] &= ~(7u << 11);

    fn_02005864();
}

/* sub_01e3b2fa (30_text2_tu00.S:1247, absorbing fn_01e3b588 & fn_01e3b74a) — bt_rf_init */
void fn_01e3b2fa(void)
{
    fn_01e3cb7a();

    volatile uint32_t *pwr = CORE_PWR_PTR;
    volatile uint32_t *clk = CLK_CON2_PTR;
    volatile uint32_t *rf = RF_BASE_PTR;
    volatile uint32_t *rf98 = RF_FC98_PTR;
    volatile uint32_t *fdc = RF_FDC0_PTR;
    volatile uint32_t *ana = ANA_BASE_PTR;

    *CORE_PWR2_PTR = 1u;
    g_ram_1148[15] = 0u;
    g_ram_1148[6] = 24u;
    g_ram_1148[7] = 10u;

    *clk = (*clk & 0xFFFF3FFFu) | 0x4000u;
    fn_020058a2(240u);
    *pwr |= 128u;
    *pwr = (*pwr & 0xFFE1FFFFu) | 0x000C0000u;
    fn_020058a2((uint32_t)g_ram_1148[6] * 10u);
    *pwr |= 1u;
    fn_020058a2((uint32_t)g_ram_1148[6] * 10u);

    rf[16] |= 1024u;
    ana[20] = 0u;
    ana[21] = 128u;
    rf[20] |= 64u;

    rf98[1] = (rf98[1] & ~0x1Fu) | 8u;
    rf98[0] = (rf98[0] & ~0xFFu) | 50u;
    rf98[0] = (rf98[0] & ~0x00FF0000u) | 3276800u;
    rf98[0] = (rf98[0] & ~0xFF00u) | 2048u;
    rf98[0] &= 0x00FFFFFFu;
    rf98[0] = rf98[0]; /* mandatory dummy volatile RMW */
    rf98[1] = (rf98[1] & ~0x00FF0000u) | 3276800u;
    rf98[1] = (rf98[1] & 0x00FFFFFFu) | 838860800u;
    fn_020058a2(10u);
    rf98[2] = (rf98[2] & ~0xFFu) | 10u;
    rf98[2] = (rf98[2] & ~0xFF00u) | 2560u;

    rf[18] = 185u;
    rf[0] = 218091844u;
    rf[1] = 1845509342u;
    rf[2] = 839909376u;
    rf[3] = 2155905152u;
    rf[4] = 30840u;
    rf[5] = 603717887u;
    rf[6] = 0u;
    rf[7] = 0u;
    rf[8] = 911562039u;
    rf[9] = 2087551040u;
    rf[10] = 101042208u;
    rf[11] = 52428984u;

    fdc[9]  = 1369564u;
    fdc[10] = 524352u;
    fdc[11] = 2040064u + 57344u;
    fdc[12] = 8389632u;
    fdc[13] = 1327136u;
    fdc[14] = 4141055u;

    rf[10] &= ~(1u << 28);
    rf[10] &= ~(1u << 29);

    fn_01e3aa66();
    ana[11] = (ana[11] & 0x0FFFFFFFu) | 0x40000000u;
    ana[12] = 14504530u;
    ana[13] = 106615u;
    ana[10] |= (1u << 27);
    ana[21] &= ~1920u;
    ana[21] |= 128u;
    ana[13] = (ana[13] & ~0xFFu) | 74u;

    /* VCO band-search coarse step */
    uint32_t vco_base = 7u;
    uint32_t st_mid = 0u;
    uint32_t vco_out = 0u;
    for (;;) {
        ana[12] = (ana[12] & 0xFE03FFFFu) | ((vco_base << 18) & 0x01FC0000u);
        st_mid = bt_rf_vco_probe(ana);

        ana[12] = (ana[12] & 0xFE03FFFFu) | (((vco_base - 7u) << 18) & 0x01FC0000u);
        uint32_t st_lo = bt_rf_vco_probe(ana);

        ana[12] = (ana[12] & 0xFE03FFFFu) | (((vco_base + 8u) << 18) & 0x01FC0000u);
        uint32_t st_hi = bt_rf_vco_probe(ana);

        if (st_hi != st_mid || st_lo != st_mid) {
            vco_out = vco_base;
            break;
        }
        vco_base += 16u;
        if (vco_base >= 120u) {
            vco_out = st_mid;
            break;
        }
    }
    g_ram_1148[50] = (uint8_t)(vco_out | 15u);

    /* VCO 31-band channel boundary sweep (fn_01e3b588) */
    uint32_t ch_lo = 74u;
    uint32_t ch_cur = 74u;
    uint32_t ch_prev_end = 74u;
    for (uint32_t b = 0u; b < 31u; b++) {
        uint32_t vco_top = g_ram_1148[50];
        if (b != 0u) {
            ch_prev_end = ch_cur;
        }
        ana[12] = (ana[12] & 0xFE03FFFFu) | (((vco_top - b) << 18) & 0x01FC0000u);
        ch_cur = ch_lo;
        for (;;) {
            ana[13] = (ana[13] & ~0xFFu) | (ch_cur & 0xFFu);
            uint32_t st = bt_rf_vco_probe(ana);
            if (st == 1u) {
                break;
            }
            if (st == 2u) {
                uint32_t next = ch_cur + 1u;
                ch_lo = ch_cur;
                ch_cur = next;
                if ((next & 0xFFu) > 167u) {
                    ch_lo = 167u;
                    ch_cur = 167u;
                    break;
                }
            } else {
                ch_cur += 1u;
                if ((ch_cur & 0xFFu) > 167u) {
                    ch_cur = 167u;
                    break;
                }
            }
        }
        g_ram_1148[19u + b] = (uint8_t)(((ch_lo & 0xFFu) + (ch_prev_end & 0xFFu) + 3u) >> 1);
    }

    /* Lock PLL channel 155 */
    ana[13] = (ana[13] & ~0xFFu) | 155u;
    uint32_t band155 = fn_01e3ab24(155u);
    ana[12] = (ana[12] & 0xFE03FFFFu) | ((band155 << 18) & 0x01FC0000u);
    ana[10] &= ~(1u << 27);
    ana[12] = (65535u + 18003u) | ((band155 & 0x7Fu) << 18);
    ana[13] = 54124663u;
    ana[14] = (ana[14] & 0xFF000000u) | 2446677u;
    ana[10] |= 1u;
    fn_020058a2((uint32_t)g_ram_1148[6] * 150u);
    ana[13] |= 0x80000000u;
    fn_020058a2((uint32_t)g_ram_1148[6] * 10u);
    ana[10] |= 4u;

    fn_01e3ab52();

    uint32_t cfg_w[10];
    uint8_t *cfg = (uint8_t *)(void *)cfg_w;
    uint8_t *cal = g_ram_4e3c;
    uint8_t *ldo = g_ram_4e55;

    int cal_hit = 0;
    if ((uint8_t)fn_01e353b8(93u, cfg, 37u) == 37u) {
        rom_memcpy(cal, cfg, 24u);
        rom_memcpy(ldo, cfg + 24u, 13u);
        if (bt_rf_read_u16_unaligned(cal) == 4098u) {
            fn_01e3abac();
            fn_01e3af1a(0u);
            cal_hit = 1;
        }
    }

    if (!cal_hit) {
        /* Full RF calibration (fn_01e3b74a) */
        cal[1] = 16u;
        cal[0] = 2u;
        bt_rf_cal_tx_lo_dc(rf, fdc, cal);
        bt_rf_cal_tx_iq(rf, fdc, cal);
        bt_rf_cal_rx_adc_dc(rf, rf98, ana, cal);
        bt_rf_cal_rx_iq(rf, rf98, fdc, cal);
        fn_01e3aa66();
        fn_01e3abac();
        bt_rf_cal_ldo_all(ana, ldo);
        fn_01e3aa66();
        fn_01e3abac();
        fn_01e3af1a(1u);

        rom_memcpy(cfg, cal, 24u);
        rom_memcpy(cfg + 24u, ldo, 13u);
        (void)fn_01e35320(93u, cfg, 37u);
    }

    /* Common tail (L_code_01e3c738) */
    ana[21] |= 128u;
    ana[0] |= 786465u;
    ana[1] |= 4194304u;
    ana[1] &= ~2048u;

    uint32_t step = 0u;
    uint32_t r2 = 134217728u; /* 4 << 25 */
    uint32_t prev_bit = 0u;
    for (; step < 16u; step++, r2 += 33554432u) {
        ana[1] &= 0xE1FFFFFFu;
        ana[1] |= (r2 + 0xF8000000u);
        fn_020058a2(600u);
        (void)ana[30];
        fn_020058a2(600u);
        (void)ana[30];
        fn_020058a2(600u);
        uint32_t cur_bit = (ana[30] >> 3) & 1u;
        if ((prev_bit & 0xFFu) != 0u && cur_bit == 0u) {
            ana[1] &= 0xE1FFFFFFu;
            ana[1] |= (r2 & 0x1E000000u);
            ana[1] |= 2048u;
            break;
        }
        prev_bit = cur_bit;
    }

    g_ram_4e54[0] = (((step & 0xFFu) != 0u) && ((step + 4u) < 10u)) ? 1u : 0u;
    ana[21] &= ~16384u;
    ana[20] = 4273340398u;
    ana[21] = 33525857u;

    fn_01e3b280();
    rf98[5] = 180u; /* 0x1CFCAC */
    for (uint32_t i = 0u; i < 11u; i++) {
        rf98[6] = 0u;
        fn_020058a2(10u);
        rf98[6] = ro_01e3a3a0[i];
        fn_020058a2(10u);
        rf98[6] = ro_01e3a3cc[i];
        fn_020058a2(10u);
    }

    fn_01e3a644(g_ram_4e54[0]);

    ana[21] |= 4096u;
    ana[21] &= ~2048u;
    ana[21] &= ~8192u;
    rf[20] &= ~64u;
    rf[31] |= 64u;

    if (g_ram_1148[13] != 0u) {
        *pwr |= 8u;
        *pwr |= 16u;
        *AC632N_MMIO_PTR(uint32_t, AC632N_MMIO_PORTA_DIR) &= ~0x180u;
    }
    g_ram_1148[9] = 1u;
}

/* Inert mid-entry stubs suppressing absorbed shared-frame gates in 30_text2_tu00.S
 * (verified 0 external callers across asm/src/include/linker). */
void fn_01e3b588(void) {}
void fn_01e3b74a(void) {}

#else
typedef int tk5_bt_rf_host_stub_t;
#endif /* !TK5_HOST_TEST */
