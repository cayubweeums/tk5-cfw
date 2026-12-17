/* TK5 AC632N PLL, clock-tree divider solver, voltage trim, and clock_init
 * (jieli_sdk_clock_power section of asm/reloc/30_text2_tu03.S).
 *
 * Dissolves all 10 remaining clock_power gates in 30_text2_tu03.S:
 *   fn_01e44388, fn_01e44494, fn_01e444e0, fn_01e4452c, fn_01e4462e,
 *   fn_01e446ea, fn_01e44766, fn_01e44804, fn_01e4484a, fn_01e44932
 * (fn_01e444b8, fn_01e44612, fn_01e44926 already live in src/power/fuel_lut.c.)
 */

#include <stddef.h>
#include <stdint.h>

#include "ac632n/mmio.h"
#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

/* Rodata tables (asm/reloc/20_rodata.S) */
extern const uint8_t ro_01e35f94[]; /* 4x u8 PLL divider table A */
extern const uint8_t ro_01e35f98[]; /* 4x u8 PLL divider table B */
extern const char    ro_01e377f2[]; /* "bt_init" clock profile tag */

typedef struct tk5_clk_hook_pair {
    void (*pre)(void);
    void (*post)(void);
} tk5_clk_hook_pair_t;

extern const tk5_clk_hook_pair_t ro_01e3a180[];
extern const tk5_clk_hook_pair_t ro_01e3a1b0[];

/* External C / asm callees */
extern void    fn_02005860(void);
extern void    fn_02005864(void);
extern void    fn_0200587e(void);
extern void    fn_020058a2(uint32_t us);
extern void    fn_0200609c(uint32_t sfc_div, uint32_t sfc_param);
extern uint32_t fn_01e444b8(uint32_t thresh);
extern uint8_t  fn_01e44612(uint32_t dividend, uint32_t thresh, uint32_t lim);

#define CLK_CSYNC() __asm__ volatile("csync" ::: "memory")

/* sub_01e44388 (30_text2_tu03.S:2370) — PLL divider search / eval */
uint32_t fn_01e44388(uint32_t pll_mhz, uint32_t target_hz, uint32_t eval_only)
{
    uint32_t base_2m = pll_mhz * 2000000u;
    uint32_t taps[6];
    taps[0] = 0u;
    taps[1] = base_2m / 9u;
    taps[2] = base_2m / 7u;
    taps[3] = pll_mhz * 400000u;
    taps[4] = base_2m / 3u;
    taps[5] = pll_mhz * 1000000u;

    if (eval_only != 0u) {
        uint32_t d1 = ro_01e35f94[g_ram_561c[0]];
        uint32_t d2 = ro_01e35f98[g_ram_561e[0]];
        return (taps[g_ram_5618[0]] / d1) / d2;
    }

    uint32_t *best_delta = (uint32_t *)(void *)g_ram_5614;
    uint32_t last_freq = 0u;
    for (uint32_t i = 0u; i <= 5u; i++) {
        uint32_t tap = taps[i];
        for (uint32_t j = 0u; j < 4u; j++) {
            uint32_t q1 = tap / (uint32_t)ro_01e35f94[j];
            for (uint32_t k = 0u; k < 4u; k++) {
                last_freq = q1 / (uint32_t)ro_01e35f98[k];
                int32_t diff = (int32_t)(last_freq - target_hz);
                if (diff < 0) {
                    continue;
                }
                if (diff == 0) {
                    *best_delta = 0u;
                    g_ram_5618[0] = (uint8_t)i;
                    g_ram_561c[0] = (uint8_t)j;
                    g_ram_561e[0] = (uint8_t)k;
                    g_ram_55dc[0] = (uint8_t)pll_mhz;
                    return last_freq;
                }
                if (*best_delta > (uint32_t)diff) {
                    *best_delta = (uint32_t)diff;
                    g_ram_5618[0] = (uint8_t)i;
                    g_ram_561c[0] = (uint8_t)j;
                    g_ram_561e[0] = (uint8_t)k;
                    g_ram_55dc[0] = (uint8_t)pll_mhz;
                }
            }
        }
    }
    return last_freq;
}

/* sub_01e44494 (30_text2_tu03.S:2464) — solve best PLL frequency >= target */
uint32_t fn_01e44494(uint32_t target_hz)
{
    *(uint32_t *)(void *)g_ram_5614 = 0xFFFFFFFFu;
    (void)fn_01e44388(192u, target_hz, 0u);
    return fn_01e44388((uint32_t)g_ram_55dc[0], 0u, 1u);
}

/* sub_01e444e0 (30_text2_tu03.S:2506) — choose max valid integer multiple of target */
uint32_t fn_01e444e0(uint32_t target_hz)
{
    const uint32_t *entry =
        (const uint32_t *)(const void *)(g_ram_170c + (uint32_t)g_ram_5604[0] * 20u);
    uint32_t max_sys = entry[0];
    if (max_sys < target_hz) {
        return 0xFFFFFFFFu;
    }
    if (entry[1] < target_hz) {
        return 0xFFFFFFFFu;
    }

    uint32_t mult = (max_sys / target_hz) & 0xFFu;
    while (mult >= 2u) {
        uint32_t cand = mult * target_hz;
        if (fn_01e44494(cand) == cand) {
            return cand;
        }
        mult -= 1u;
    }
    return target_hz;
}

/* sub_01e4452c (30_text2_tu03.S:2541) — commit PLL post-dividers + 96MHz tap index */
uint32_t fn_01e4452c(uint32_t target_hz)
{
    *(uint32_t *)(void *)g_ram_5614 = 0xFFFFFFFFu;
    (void)fn_01e44388(192u, target_hz, 0u);

    g_ram_55f8[0] = g_ram_5618[0];
    g_ram_55fc[0] = (uint8_t)(g_ram_561e[0] + (uint32_t)(g_ram_561c[0] << 2));

    uint32_t pll_mhz = g_ram_55dc[0];
    uint32_t freqs[22];
    rom_memset(freqs, 0, 68u);

    uint32_t base_2m = pll_mhz * 2000000u;
    freqs[1]  = base_2m / 9u;
    freqs[2]  = base_2m / 7u;
    freqs[3]  = pll_mhz * 400000u;
    freqs[4]  = base_2m / 3u;
    freqs[5]  = pll_mhz * 1000000u;
    freqs[17] = base_2m / 18u;
    freqs[18] = base_2m / 14u;
    freqs[19] = pll_mhz * 200000u;
    freqs[20] = base_2m / 6u;
    freqs[21] = pll_mhz * 500000u;

    uint32_t idx = 0u;
    for (; idx < 22u; idx++) {
        if (freqs[idx] == 96000000u) {
            break;
        }
    }
    /* Stock loop checks idx < 23; index 22 is past end of 88-byte stack array,
     * which matches stock fallback 255 whenever none of 0..21 equals 96 MHz. */
    g_ram_5620[0] = (idx < 22u) ? (uint8_t)idx : 255u;
    return fn_01e44388(pll_mhz, 0u, 1u);
}

/* sub_01e4462e (30_text2_tu03.S:2648) — compute SFC / HSB / LSB bus dividers */
void fn_01e4462e(uint32_t pll_hz, uint32_t hsb_target_hz)
{
    if (hsb_target_hz == 0u) {
        fn_0200587e();
    }

    const uint32_t *entry =
        (const uint32_t *)(const void *)(g_ram_170c + (uint32_t)g_ram_5604[0] * 20u);

    uint32_t sys_div = fn_01e44612(pll_hz, entry[0], 7u);
    uint32_t sys_hz = pll_hz / (sys_div + 1u);

    g_ram_55ec[0] = (uint8_t)(((sys_hz / 1000000u) * 30u) / 1000u);
    *(uint32_t *)(void *)g_ram_5608 = sys_hz;
    g_ram_55e8[0] = fn_01e44612(sys_hz, entry[3], 255u);

    uint32_t q = sys_hz / hsb_target_hz;
    uint32_t hsb_div = ((q & 0xFFu) != 0u) ? ((q + 255u) & 0xFFu) : 0u;
    uint32_t min_hsb = fn_01e44612(sys_hz, entry[1], 255u);
    if (hsb_div <= min_hsb) {
        hsb_div = min_hsb;
    }
    *(uint16_t *)(void *)g_ram_55f0 = (uint16_t)hsb_div;

    uint32_t hsb_hz = sys_hz / (hsb_div + 1u);
    *(uint32_t *)(void *)g_ram_560c = hsb_hz;

    uint32_t lsb_div = fn_01e44612(hsb_hz, entry[2], 7u);
    g_ram_55f4[0] = (uint8_t)lsb_div;
    *(uint32_t *)(void *)g_ram_5610 = hsb_hz / (lsb_div + 1u);
}

/* sub_01e446ea (30_text2_tu03.S:2718) — apply power-rail voltage trims (0x1A1896) */
void fn_01e446ea(void)
{
    volatile uint8_t *pmu = AC632N_MMIO_PTR(uint8_t, 0x001A1896u);
    uint8_t r5 = (uint8_t)(pmu[5] & 0xF0u);
    const uint8_t *trim0_ptr;

    if (g_ram_5600[0] != 0u) {
        const uint8_t *row = g_ram_16e8 + (uint32_t)g_ram_5604[0] * 3u;
        pmu[5] = (uint8_t)(r5 | (row[0] & 0x0Fu));
        pmu[6] = (uint8_t)((pmu[6] & 0xF0u) | (row[1] & 0x0Fu));
        trim0_ptr = row + 2u;
    } else {
        pmu[5] = r5;
        pmu[6] = (uint8_t)(pmu[6] & 0xF0u);
        trim0_ptr = g_ram_16fa;
    }
    pmu[0] = (uint8_t)((pmu[0] & 0xF8u) | (*trim0_ptr & 0x07u));
}

/* sub_01e44766 (30_text2_tu03.S:2768) — enable active PLL output taps (0x1E470C) */
void fn_01e44766(void)
{
    volatile uint32_t *pll_ctl = AC632N_MMIO_PTR(uint32_t, 0x001E470Cu);
    volatile uint32_t *clk_con = AC632N_MMIO_PTR(uint32_t, 0x001E000Cu);

    *pll_ctl |= 512u;
    *pll_ctl |= 1u;

    uint32_t e1 = 0u, e2 = 0u, e3 = 0u, e4 = 0u;
    switch (clk_con[1] & 7u) {
    case 1u: e1 = 1u; break;
    case 2u: e2 = 1u; break;
    case 3u: e3 = 1u; break;
    case 4u: e4 = 1u; break;
    default: break;
    }

    uint32_t sel2 = (clk_con[0] >> 4) & 31u;
    switch (sel2) {
    case 1u: case 17u: e1 = 1u; break;
    case 2u: case 18u: e2 = 1u; break;
    case 3u: case 19u: e3 = 1u; break;
    case 4u: case 20u: e4 = 1u; break;
    default: break;
    }

    *pll_ctl = (*pll_ctl & ~(1u << 1)) | (e4 << 1);
    *pll_ctl = (*pll_ctl & ~(1u << 2)) | (e3 << 2);
    *pll_ctl = (*pll_ctl & ~(1u << 3)) | (e2 << 3);
    *pll_ctl = (*pll_ctl & ~(1u << 4)) | (e1 << 4);
}

/* sub_01e44804 (30_text2_tu03.S:2867) — apply SFC + SYS_DIV (0x1E0008) */
void fn_01e44804(void)
{
    fn_0200609c(g_ram_55e8[0], g_ram_55ec[0]);
    volatile uint32_t *sys_div = AC632N_MMIO_PTR(uint32_t, 0x001E0008u);
    uint32_t hsb = *(uint16_t *)(void *)g_ram_55f0;
    *sys_div = (*sys_div & 0xFFFFFF00u) | (hsb & 0xFFu);
    *sys_div = (*sys_div & 0xFFFFF8FFu) | (((uint32_t)g_ram_55f4[0] & 7u) << 8);
}

/* sub_01e4484a (30_text2_tu03.S:2894) — clock_add_set("bt_init") 48 MHz boost */
void fn_01e4484a(const char *tag)
{
    if (rom_strcmp(tag, ro_01e377f2) != 0) {
        return;
    }
    if (g_ram_5624[0] != 0u) {
        return;
    }

    for (const tk5_clk_hook_pair_t *p = ro_01e3a180; p < ro_01e3a1b0; p++) {
        p->pre();
    }

    uint32_t *cur_pll = (uint32_t *)(void *)g_ram_55e4;
    if (*cur_pll != 0u) {
        uint32_t hsb_hz = fn_01e44494(48000000u);
        if (hsb_hz != 0xFFFFFFFFu) {
            (void)fn_01e444b8(hsb_hz);
            uint32_t mult = fn_01e444e0(hsb_hz);
            *cur_pll = mult;
            if (mult != 0xFFFFFFFFu) {
                uint32_t pll_hz = fn_01e4452c(mult);
                *cur_pll = pll_hz;
                if (pll_hz != 0xFFFFFFFFu) {
                    fn_01e4462e(pll_hz, hsb_hz);
                    fn_02005860();
                    CLK_CSYNC();
                    volatile uint32_t *clk = AC632N_MMIO_PTR(uint32_t, 0x001E000Cu);
                    clk[0] &= ~12u;
                    clk[1] = (clk[1] & 0xFFFFF8FFu) | 768u;
                    CLK_CSYNC();
                    fn_01e446ea();
                    if (*cur_pll != 0xFFFFFFFFu) {
                        clk[1] = (clk[1] & ~7u) | ((uint32_t)g_ram_55f8[0] & 7u);
                        clk[1] = (clk[1] & ~0xF0u) | (((uint32_t)g_ram_55fc[0] & 0x0Fu) << 4);
                        fn_01e44766();
                    }
                    fn_01e44804();
                    clk[1] = (clk[1] & 0xFFFFF8FFu) | 1536u;
                    CLK_CSYNC();
                    fn_02005864();
                }
            }
        }
    }

    for (const tk5_clk_hook_pair_t *p = ro_01e3a180; p < ro_01e3a1b0; p++) {
        p->post();
    }
    g_ram_5624[0] = 1u;
}

/* sub_01e44932 (30_text2_tu03.S:2990) — clock_init (24 MHz PLL bringup) */
void fn_01e44932(void)
{
    uint32_t rev = (*AC632N_MMIO_PTR(uint32_t, 0x001F0200u) >> 8) + 7u;
    if ((rev & 1u) == 0u && (((1u << ((rev >> 1) & 7u)) & 225u) != 0u)) {
        for (uint32_t off = 0u; off < 120u; off += 20u) {
            *(uint32_t *)(void *)(g_ram_170c + off + 12u) = 50000000u;
        }
    }

    *(uint32_t *)(void *)g_ram_55d8 = 0u;
    volatile uint32_t *clk = AC632N_MMIO_PTR(uint32_t, 0x001E000Cu);
    clk[0] &= ~14u;
    g_ram_55e0[0] = 1u;

    uint32_t *cur_pll = (uint32_t *)(void *)g_ram_55e4;
    uint32_t hsb_hz = fn_01e44494(24000000u);
    if (hsb_hz != 0xFFFFFFFFu) {
        (void)fn_01e444b8(hsb_hz);
        uint32_t mult = fn_01e444e0(hsb_hz);
        *cur_pll = mult;
        if (mult != 0xFFFFFFFFu) {
            uint32_t pll_hz = fn_01e4452c(mult);
            *cur_pll = pll_hz;
            if (pll_hz != 0xFFFFFFFFu) {
                fn_01e4462e(pll_hz, hsb_hz);
            }
        }
    }

    fn_02005860();
    CLK_CSYNC();
    clk[0] &= ~12u;
    clk[0] |= 1u;
    fn_020058a2(100u);
    clk[1] = (clk[1] & 0xFFFFF8FFu) | 768u;
    CLK_CSYNC();
    fn_01e446ea();

    volatile uint32_t *pll = AC632N_MMIO_PTR(uint32_t, 0x001E4700u);
    pll[4] &= ~96u;
    pll[0] = (pll[0] & ~24u) | 8u;
    pll[0] = (pll[0] & ~224u) | 160u;
    pll[0] = (pll[0] & 0xFFFFF8FFu) | 512u;
    pll[0] &= 0xFFEFFFFFu;
    pll[0] = (pll[0] & 0xFFFE3FFFu) | 65536u;
    pll[0] = (pll[0] & 0xFFF1FFFFu) | 524288u;
    pll[0] = (pll[0] & 0xFFFFC7FFu) | 6144u;
    pll[0] &= ~1u;
    pll[0] &= ~2u;
    pll[1] = (pll[1] & 0xFFFFF3FFu) | 2048u;
    pll[1] &= ~127u;

    uint32_t n_div = ((uint32_t)g_ram_55dc[0] / 12u) + 4094u;
    pll[2] = (pll[2] & 0xFFFFF000u) | (n_div & 0xFFFu);

    if (*cur_pll != 0xFFFFFFFFu) {
        clk[1] = (clk[1] & ~7u) | ((uint32_t)g_ram_55f8[0] & 7u);
        clk[1] = (clk[1] & ~0xF0u) | (((uint32_t)g_ram_55fc[0] & 0x0Fu) << 4);
        clk[0] &= ~1024u;
        clk[0] &= ~512u;
        clk[0] = (clk[0] & 0xFFFFFE0Fu) | (((uint32_t)g_ram_5620[0] & 31u) << 4);
    }

    fn_01e44766();
    pll[0] |= 1u;
    fn_020058a2(1u);
    pll[0] |= 2u;
    fn_020058a2(20u);
    fn_01e44804();

    clk[1] = (clk[1] & 0xFFFFF8FFu) | 1536u;
    CLK_CSYNC();
    fn_02005864();

    clk[2] &= ~768u;
    clk[2] &= ~3072u;
    clk[1] &= ~2048u;

    volatile uint8_t *pmu_low = AC632N_MMIO_PTR(uint8_t, 0x001A1817u);
    *pmu_low = (uint8_t)(*pmu_low & 0xFEu);

    *AC632N_MMIO_PTR(uint32_t, 0x001E5414u) |= 15u;
}

#else
typedef int tk5_sdk_clock_host_stub_t;
#endif /* !TK5_HOST_TEST */
