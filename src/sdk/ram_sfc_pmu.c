/* JieLi AC632N RAM-resident SFC / SPI-flash / cache / PMU / sleep fast-path.
 *
 * Dissolves ENTIRE asm/reloc/50_data_code_tu01.S (67 gates, 0x02005860..0x02006ff6).
 *
 * CRITICAL: Every single function in this translation unit MUST live in
 * section(".data_code") (exec VMA 0x02005640..0x02007020, RAM copy 0x5640..0x7020)
 * because SFC flash ops, cache quiesce, PLL restore, and deep-sleep wake-up run
 * while flash XIP is disabled or flash power is cut. Zero .text and zero .rodata
 * references are permitted (except ro_01e390c0 checked after SFC XIP re-enable).
 */
#include <stddef.h>
#include <stdint.h>

#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

#define DCODE       __attribute__((section(".data_code")))
#define DCODE_NAKED __attribute__((section(".data_code"), naked))

#define MMIO8(addr)  (*(volatile uint8_t *)(uintptr_t)(addr))
#define MMIO32(addr) (*(volatile uint32_t *)(uintptr_t)(addr))
#define CSYNC()      __asm__ volatile("csync" ::: "memory")

/* Hardware register addresses (AC632N / BD19) */
#define REG_P11_CLK_STAT  0x001A0F6Fu /* 1707887 */
#define REG_P11_UDLY_DIV  0x001A0FACu /* 1707948 */
#define REG_P11_WAKE_CFG  0x001A0FADu /* 1707949 */
#define REG_P11_WAKE_CMD  0x001A0FB3u /* 1707955 */
#define REG_P33_BASE      0x001A1811u /* 1710097 */
#define REG_P33_WDT_RST   0x001A18A0u /* 1710240 */
#define REG_P33_WK_CTRL   0x001A1895u /* 1710229 */
#define REG_P33_PD_BASE   0x001A18D0u /* 1710288 */
#define REG_P11_KEY_PORT  0x001A1F80u /* 1712000 */
#define REG_P11_SLP_FLAG  0x001A1FD2u /* 1712082 */
#define REG_P11_TMR_BASE  0x001A1FE1u /* 1712097 */
#define REG_P11_CMD_BASE  0x001A1FF1u /* 1712113 */

#define REG_ICACHE_CON    0x001B0500u /* 1770752 */
#define REG_DCACHE_CON    0x001BE400u /* 1827840 */

#define REG_PWR_CON       0x001E0000u /* 1966080 */
#define REG_SYS_DIV       0x001E0008u /* 1966088 */
#define REG_CLK_CON2      0x001E0010u /* 1966096 */
#define REG_TMR0_BASE     0x001E0400u /* 1967104 */
#define REG_TMR1_BASE     0x001E0500u /* 1967360 */
#define REG_PLL_CON0      0x001E1920u /* 1972512 */
#define REG_PLL_CON1      0x001E1924u /* 1972516 */
#define REG_SPI0_CON      0x001E1C00u /* 1973248 */
#define REG_SPI0_BUF      0x001E1C08u /* 1973256 */
#define REG_SPI0_ADR      0x001E1C0Cu /* 1973260 */
#define REG_SPI0_CNT      0x001E1C10u /* 1973264 */
#define REG_SPI1_CON      0x001E1D00u /* 1973504 */
#define REG_P33_SYNC_CON  0x001E3E00u /* 1981952 */
#define REG_P33_SYNC_STAT 0x001E3E04u /* 1981956 */
#define REG_PLL2_CON      0x001E4700u /* 1984256 */
#define REG_PORTB_OUT     0x001E5100u /* 1986816 */
#define REG_PORTB_DIR     0x001E5108u /* 1986824 */
#define REG_PORTD_OUT     0x001E5300u /* 1987328 */
#define REG_PORTD_IN      0x001E5304u /* 1987332 */
#define REG_PORTD_DIR     0x001E5308u /* 1987336 */
#define REG_PORTD_DIE     0x001E530Cu /* 1987340 */
#define REG_PORTD_PU      0x001E5310u /* 1987344 */
#define REG_PORTD_PD      0x001E5314u /* 1987348 */
#define REG_PORTD_HD0     0x001E5318u /* 1987352 */
#define REG_PORTD_HD      0x001E531Cu /* 1987356 */
#define REG_PORTD_DIEH    0x001E5320u /* 1987360 */
#define REG_IOMAP_SFC0    0x001E5650u /* 1988176 */
#define REG_IOMAP_SFC1    0x001E5744u /* 1988420 */
#define REG_SFC_CON       0x001F0200u /* 2032128 */
#define REG_SFC_BAUD      0x001F0204u /* 2032132 */
#define REG_SFC_BASE_ADR  0x001F021Cu /* 2032156 */
#define REG_SFC_OFF_ADR   0x001F0220u /* 2032160 */

/* Additional RAM / rodata anchors not yet in tk5/ram_layout.h */
extern uint8_t g_ram_0a36[];
extern uint8_t g_ram_4028[];
extern uint8_t g_ram_5628[];
extern const char ro_01e390c0[];

/* External XIP callees */
extern void     fn_01e005a8(uint32_t mode);
extern void     fn_01e0ed78(void);
extern void     fn_01e123f0(void);
extern void     fn_01e12496(void *frame);
extern void     fn_01e32d0c(uint32_t irq, uint32_t prio, void (*handler)(void));
extern uint32_t fn_01e3426e(uint32_t addr, uint32_t size);

/* Forward declarations for intra-TU RAM calls */
DCODE void     fn_02005860(void);
DCODE void     fn_02005864(void);
DCODE void     fn_02005904(void);
DCODE void     fn_02005940(uint32_t byte);
DCODE uint32_t fn_0200597e(void);
DCODE uint32_t fn_020059fa(void);
DCODE uint32_t fn_02005cfc(uint32_t flash_addr);
DCODE uint32_t fn_02005d10(void);
DCODE uint32_t fn_02005a90(uint8_t *buf, uint32_t addr, uint32_t len, uint32_t send_cmd);
DCODE void     fn_020060f8(uint32_t us);
DCODE void     fn_02006712(uint32_t flag);
DCODE uint32_t fn_02006a98(void);
DCODE void     fn_02006b38(uint32_t high);
DCODE void     fn_02006f80(void);

/* -------------------------------------------------------------------------
 * Internal RAM-resident helpers (all DCODE)
 * ------------------------------------------------------------------------- */

static DCODE void dcode_wait_cache_sfc_idle(void)
{
    CSYNC();
    while ((int32_t)MMIO32(REG_ICACHE_CON) >= 0) {
    }
    CSYNC();
    while ((int32_t)MMIO32(REG_DCACHE_CON) >= 0) {
    }
    while ((int32_t)MMIO32(REG_SFC_CON) < 0) {
    }
}

static DCODE void dcode_spi0_set_width(uint32_t sfc_con)
{
    uint32_t mode = (sfc_con >> 8) & 0xFu;
    if (mode <= 9u) {
        uint32_t bit = 1u << mode;
        if ((bit & 340u) != 0u) {
            MMIO32(REG_SPI0_CON) |= 0x0400u;
        } else if ((bit & 680u) != 0u) {
            MMIO32(REG_SPI0_CON) |= 0x0800u;
        }
    }
}

static DCODE void dcode_spi_cmd1(uint32_t cmd)
{
    fn_02006b38(0u);
    fn_02005940(cmd);
    fn_02006b38(1u);
}

static DCODE void dcode_clk_pulse(uint32_t n)
{
    do {
        MMIO32(REG_PORTD_OUT) |= 1u;
        MMIO32(REG_PORTD_OUT) &= ~1u;
        n--;
    } while (n != 0u);
}

static DCODE void dcode_sfc_single_cmd(uint32_t cmd)
{
    uint32_t crm_buf_w[1];
    fn_02005904();
    uint32_t crm = fn_02005d10();
    dcode_spi_cmd1(cmd);
    if (crm != 0u) {
        fn_02005a90((uint8_t *)(void *)crm_buf_w, 0u, 1u, 1u);
    }
    fn_02006712(0u);
}

/* -------------------------------------------------------------------------
 * 1..8: IRQ lock, busy-wait delays, WDT kick, icfg probe, SFC suspend
 * ------------------------------------------------------------------------- */

/* sub_02005860 @ 0x02005860 */
DCODE void fn_02005860(void)
{
    rom_local_irq_disable();
}

/* sub_02005864 @ 0x02005864 */
DCODE void fn_02005864(void)
{
    rom_local_irq_enable();
}

/* sub_02005868 @ 0x02005868 */
DCODE void fn_02005868(uint32_t us)
{
    uint32_t cnt = (uint32_t)g_ram_7020[69] * us;
    while (cnt != 0u) {
        cnt--;
        __asm__ volatile("nop");
    }
}

/* sub_0200587e @ 0x0200587e */
DCODE void fn_0200587e(void)
{
    MMIO8(REG_P33_WDT_RST) |= 0x30u;
}

/* sub_0200588e @ 0x0200588e */
DCODE uint32_t fn_0200588e(void)
{
    uint32_t v;
    __asm__ volatile("%0 = icfg" : "=r"(v));
    return ((v & 0x300u) != 0x300u) ? 1u : 0u;
}

/* sub_020058a2 @ 0x020058a2 */
DCODE void fn_020058a2(uint32_t count)
{
    while (count != 0u) {
        count--;
        __asm__ volatile("nop");
    }
}

/* sub_020058ac @ 0x020058ac */
DCODE void fn_020058ac(uint32_t enable_spi)
{
    CSYNC();
    while ((int32_t)MMIO32(REG_DCACHE_CON) >= 0) {
    }
    CSYNC();
    while ((int32_t)MMIO32(REG_ICACHE_CON) >= 0) {
    }
    while ((int32_t)MMIO32(REG_SFC_CON) < 0) {
    }
    MMIO32(REG_PORTD_PU) |= 8u;
    MMIO32(REG_PORTD_DIR) |= 8u;
    MMIO32(REG_SFC_CON) &= ~1u;
    MMIO32(REG_PORTD_OUT) |= 8u;
    MMIO32(REG_PORTD_DIR) &= ~8u;
    MMIO32(REG_PORTD_PU) &= ~8u;
    if (enable_spi != 0u) {
        MMIO32(REG_SPI0_CON) |= 1u;
    }
}

/* sub_02005904 @ 0x02005904 */
DCODE void fn_02005904(void)
{
    fn_02005860();
    CSYNC();
    g_ram_38b0[25] = 1u;
    fn_020058ac(1u);
    (void)MMIO32(REG_SFC_CON);
    MMIO32(REG_IOMAP_SFC0 + 0u) = 67u;
    MMIO32(REG_IOMAP_SFC0 + 4u) = 71u;
    MMIO32(REG_IOMAP_SFC0 + 8u) = 75u;
    MMIO32(REG_IOMAP_SFC1 + 0u) = 22u;
    MMIO32(REG_IOMAP_SFC1 + 4u) = 23u;
}

/* -------------------------------------------------------------------------
 * 9..26: SPI0 flash primitives, read/erase/program, cache drop, SFC baud
 * ------------------------------------------------------------------------- */

/* sub_02005940 @ 0x02005940 */
DCODE void fn_02005940(uint32_t byte)
{
    MMIO32(REG_SPI0_CON) |= 8u;
    MMIO32(REG_SPI0_CON) &= ~0x1000u;
    MMIO32(REG_SPI0_BUF) = byte;
    CSYNC();
    while ((int16_t)MMIO32(REG_SPI0_CON) >= 0) {
    }
    MMIO32(REG_SPI0_CON) |= 0x4000u;
    MMIO32(REG_SPI0_CON) &= ~8u;
}

/* sub_02005968 @ 0x02005968 */
DCODE void fn_02005968(uint32_t addr)
{
    fn_02005940((addr >> 16) & 0xFFu);
    fn_02005940((addr >> 8) & 0xFFu);
    fn_02005940(addr & 0xFFu);
}

/* sub_0200597e @ 0x0200597e */
DCODE uint32_t fn_0200597e(void)
{
    MMIO32(REG_SPI0_BUF) = 0xFFu;
    CSYNC();
    while ((int16_t)MMIO32(REG_SPI0_CON) >= 0) {
    }
    MMIO32(REG_SPI0_CON) |= 0x4000u;
    return MMIO32(REG_SPI0_BUF) & 0xFFu;
}

/* sub_0200599c @ 0x0200599c */
DCODE uint32_t fn_0200599c(uint8_t *dst, uint32_t len)
{
    uint32_t sfc_con = MMIO32(REG_SFC_CON);
    MMIO32(REG_SPI0_CON) |= 0x1000u;
    dcode_spi0_set_width(sfc_con);
    if (len != 0u) {
        do {
            *dst++ = (uint8_t)fn_0200597e();
            len--;
        } while ((len & 0xFFFFu) != 0u);
    }
    MMIO32(REG_SPI0_CON) &= ~0x0C00u;
    return 0u;
}

/* sub_020059fa @ 0x020059fa */
DCODE uint32_t fn_020059fa(void)
{
    MMIO32(REG_SPI0_CON) |= 8u;
    MMIO32(REG_SPI0_CON) |= 0x1000u;
    MMIO32(REG_SPI0_BUF) = 0xFFu;
    CSYNC();
    while ((int16_t)MMIO32(REG_SPI0_CON) >= 0) {
    }
    MMIO32(REG_SPI0_CON) |= 0x4000u;
    uint32_t val = MMIO32(REG_SPI0_BUF) & 0xFFu;
    MMIO32(REG_SPI0_CON) &= ~8u;
    return val;
}

/* sub_02005a26 @ 0x02005a26 (absorbs tail epilogue fn_02005a84) */
DCODE uint32_t fn_02005a26(const uint8_t *src, uint32_t len)
{
    uint32_t sfc_con = MMIO32(REG_SFC_CON);
    MMIO32(REG_SPI0_CON) &= ~0x1000u;
    dcode_spi0_set_width(sfc_con);
    while ((len & 0xFFFFu) != 0u) {
        MMIO32(REG_SPI0_BUF) = *src++;
        CSYNC();
        while ((int16_t)MMIO32(REG_SPI0_CON) >= 0) {
        }
        len--;
        MMIO32(REG_SPI0_CON) |= 0x4000u;
    }
    MMIO32(REG_SPI0_CON) &= ~0x0C00u;
    return 0u;
}

/* sub_02005a84 @ 0x02005a84 (absorbed into fn_02005a26; gate stub) */
DCODE void fn_02005a84(void)
{
}

/* sub_02005a90 @ 0x02005a90 */
DCODE uint32_t fn_02005a90(uint8_t *buf, uint32_t addr, uint32_t len, uint32_t send_cmd)
{
    uint32_t mode = (MMIO32(REG_SFC_CON) >> 8) & 0xFu;
    if (mode >= 8u) {
        return 0xFFFFFFFFu;
    }

    uint32_t tmp_w[1];
    uint8_t *tmp = (uint8_t *)(void *)tmp_w;

    if (mode < 4u) {
        fn_02006b38(0u);
        uint32_t cmd = (mode == 0u) ? 0x03u :
                       (mode == 1u) ? 0x0Bu :
                       (mode == 2u) ? 0x3Bu : 0x6Bu;
        fn_02005940(cmd);
        fn_02005968(addr);
        if (mode == 1u) {
            (void)fn_020059fa();
        } else if (mode == 2u) {
            fn_0200599c(tmp, 2u);
        } else if (mode == 3u) {
            fn_0200599c(tmp, 4u);
        }
    } else {
        tmp[0] = (uint8_t)(addr >> 16);
        tmp[1] = (uint8_t)(addr >> 8);
        tmp[2] = (uint8_t)addr;
        tmp[3] = (mode >= 6u) ? 0xA0u : 0x00u;
        fn_02006b38(0u);
        if (mode < 6u || send_cmd != 0u) {
            fn_02005940(((mode & 1u) != 0u) ? 0xEBu : 0xBBu);
        }
        fn_02005a26(tmp, 4u);
        if ((mode & 1u) != 0u) {
            fn_0200599c(tmp, 2u);
        }
    }
    fn_0200599c(buf, len);
    fn_02006b38(1u);
    return len;
}

/* sub_02005cb6 @ 0x02005cb6 */
DCODE uint32_t fn_02005cb6(void *buf, uint32_t addr, uint32_t len)
{
    fn_02005904();
    fn_02005a90((uint8_t *)buf, addr, len & 0xFFFFu, 0u);
    fn_02006712(0u);
    return len;
}

/* sub_02005cfc @ 0x02005cfc */
DCODE uint32_t fn_02005cfc(uint32_t flash_addr)
{
    uint32_t base_flash = *(const uint32_t *)(const void *)(g_ram_3ea0 + 404u);
    uint32_t base_cpu   = *(const uint32_t *)(const void *)(g_ram_3ea0 + 408u);
    return (flash_addr - base_flash) + base_cpu;
}

/* sub_02005d10 @ 0x02005d10 */
DCODE uint32_t fn_02005d10(void)
{
    uint32_t mode = (MMIO32(REG_SFC_CON) >> 8) & 0xFu;
    if (mode != 6u && mode != 7u) {
        return 0u;
    }
    fn_02006b38(0u);
    fn_02005940(0xFFu);
    if (mode == 6u) {
        fn_02005940(0xFFu);
    }
    fn_02006b38(1u);
    return 1u;
}

/* sub_02005d7c @ 0x02005d7c */
DCODE void fn_02005d7c(void)
{
    uint32_t crm_buf_w[1];
    fn_02005904();
    uint32_t crm = fn_02005d10();

    fn_02006b38(0u);
    fn_02005940(0x9Fu);
    uint8_t *ram_3ea0 = g_ram_3ea0;
    *(uint32_t *)(void *)(ram_3ea0 + 384u) = 0u;
    for (uint32_t i = 0u; i < 3u; i++) {
        uint32_t b = fn_020059fa();
        ram_3ea0[356u + i] = (uint8_t)b;
        *(uint32_t *)(void *)(ram_3ea0 + 384u) =
            (*(uint32_t *)(void *)(ram_3ea0 + 384u) | b) << 8;
    }
    fn_02006b38(1u);

    fn_02006b38(0u);
    fn_02005940(0x4Bu);
    for (uint32_t i = 0u; i < 4u; i++) {
        fn_02005940(0u);
    }
    for (uint32_t i = 0u; i < 16u; i++) {
        ram_3ea0[359u + i] = (uint8_t)fn_020059fa();
    }
    fn_02006b38(1u);

    if (crm != 0u) {
        fn_02005a90((uint8_t *)(void *)crm_buf_w, 0u, 1u, 1u);
    }
    *(uint32_t *)(void *)(ram_3ea0 + 384u) >>= 8;
    fn_02006712(0u);
}

/* sub_02005e5a @ 0x02005e5a */
DCODE void fn_02005e5a(void)
{
    dcode_spi_cmd1(0x06u);
}

/* sub_02005e88 @ 0x02005e88 */
DCODE void fn_02005e88(void)
{
    uint32_t timeout = 500000u;
    for (;;) {
        uint32_t busy = fn_02006a98();
        timeout -= busy;
        if (timeout == 0u || busy == 0u) {
            break;
        }
    }
}

/* sub_02005ec8 @ 0x02005ec8 */
DCODE int32_t fn_02005ec8(uint32_t cmd_type, uint32_t addr)
{
    uint32_t opcode;
    uint32_t size;
    if (cmd_type == 200u) {
        opcode = 0x20u;
        size   = 4096u;
    } else if (cmd_type == 204u) {
        opcode = 0x81u;
        size   = 256u;
    } else if (cmd_type == 201u) {
        opcode = 0xD8u;
        size   = 65536u;
    } else {
        return -1;
    }

    uint32_t mask = 0u - size;
    uint32_t aligned_addr = addr & mask;
    uint32_t protect_addr = (*(const uint32_t *)(const void *)(g_ram_3ea0 + 380u)) & mask;
    if (aligned_addr == protect_addr) {
        return -1;
    }
    if (fn_01e3426e(aligned_addr, size) != 0u) {
        return -1;
    }

    uint32_t crm_buf_w[1];
    fn_02005904();
    uint32_t crm = fn_02005d10();
    fn_02005e5a();
    fn_02006b38(0u);
    fn_02005940(opcode);
    fn_02005968(aligned_addr);
    fn_02006b38(1u);
    rom_sfc_drop_cache(fn_02005cfc(aligned_addr), size);
    fn_02005e88();
    if (crm != 0u) {
        fn_02005a90((uint8_t *)(void *)crm_buf_w, 0u, 1u, 1u);
    }
    fn_02006712(0u);
    return 0;
}

/* sub_02005fa4 @ 0x02005fa4 */
DCODE void fn_02005fa4(uint32_t flash_addr, uint32_t len)
{
    fn_02005904();
    rom_sfc_drop_cache(fn_02005cfc(flash_addr), len);
    fn_02006712(0u);
}

/* sub_02005ff4 @ 0x02005ff4 */
DCODE uint32_t fn_02005ff4(const uint8_t *buf, uint32_t addr, uint32_t len)
{
    if (len == 0u) {
        return 0u;
    }
    uint32_t crm_buf_w[1];
    fn_02005904();
    uint32_t crm = fn_02005d10();
    fn_02005e5a();
    fn_02006b38(0u);
    fn_02005940(0x02u);
    fn_02005968(addr);
    for (uint32_t i = 0u; i < len; i++) {
        fn_02005940(buf[i]);
    }
    fn_02006b38(1u);
    rom_sfc_drop_cache(fn_02005cfc(addr), len);
    fn_02005e88();
    if (crm != 0u) {
        fn_02005a90((uint8_t *)(void *)crm_buf_w, 0u, 1u, 1u);
    }
    fn_02006712(0u);
    return 0u;
}

/* sub_0200609c @ 0x0200609c */
DCODE void fn_0200609c(uint32_t baud, uint32_t param)
{
    fn_02005860();
    CSYNC();
    dcode_wait_cache_sfc_idle();
    MMIO32(REG_SFC_CON) &= ~1u;
    MMIO32(REG_SFC_BAUD) = baud;
    MMIO32(REG_SFC_CON) = (MMIO32(REG_SFC_CON) & 0xFF0FFFFFu) | ((param & 0xFu) << 20);
    MMIO32(REG_SFC_CON) |= 1u;
    *(uint16_t *)(void *)g_ram_5628 = (uint16_t)baud;
    fn_02005864();
}

/* -------------------------------------------------------------------------
 * 27..34: P11 udelay, flash power-off, soft power-off, TIMER0/1 restore
 * ------------------------------------------------------------------------- */

/* sub_020060f8 @ 0x020060f8 */
DCODE void fn_020060f8(uint32_t us)
{
    MMIO32(REG_P33_SYNC_CON) |= 4u;
    uint32_t div = MMIO8(REG_P11_UDLY_DIV);
    uint32_t cnt = us / div;
    if (cnt <= 2u) {
        cnt = 2u;
    }
    MMIO8(REG_P11_TMR_BASE + 4u) = (uint8_t)(cnt >> 8);
    MMIO8(REG_P11_TMR_BASE + 3u) = (uint8_t)cnt;
    MMIO8(REG_P11_TMR_BASE + 2u) = 2u;
    MMIO8(REG_P11_TMR_BASE + 1u) = 88u;
    MMIO8(REG_P11_TMR_BASE + 0u) |= 1u;
    MMIO8(REG_P11_TMR_BASE + 2u) |= 16u;
    MMIO32(REG_PWR_CON) |= 4u;
    while ((int8_t)MMIO8(REG_P11_TMR_BASE + 1u) >= 0) {
    }
    MMIO8(REG_P11_TMR_BASE + 0u) = 80u;
    MMIO8(REG_P11_TMR_BASE + 1u) = 80u;
}

/* sub_0200614c @ 0x0200614c */
DCODE void fn_0200614c(void)
{
    dcode_wait_cache_sfc_idle();
    MMIO32(REG_SFC_CON) &= ~1u;
    for (uint32_t bit = 0u; bit < 3u; bit++) {
        uint32_t m = 1u << bit;
        MMIO32(REG_PORTD_DIE)  &= ~m;
        MMIO32(REG_PORTD_DIEH) &= ~m;
        MMIO32(REG_PORTD_PU)   &= ~m;
        MMIO32(REG_PORTD_PD)   &= ~m;
        MMIO32(REG_PORTD_DIR)  |= m;
    }
    MMIO32(REG_PORTD_DIE)  &= ~8u;
    MMIO32(REG_PORTD_DIEH) &= ~8u;
    MMIO32(REG_PORTD_PD)   &= ~8u;
    MMIO32(REG_PORTD_PU)   |= 8u;
    MMIO32(REG_PORTD_DIR)  |= 8u;
    MMIO32(REG_PORTD_OUT)  &= ~16u;
    MMIO32(REG_PORTD_DIR)  &= ~16u;
    fn_020060f8(100u);
    MMIO32(REG_PORTD_PU)   &= ~8u;
    MMIO32(REG_PORTD_DIR)  |= 16u;
    MMIO32(REG_PORTD_PU)   &= ~16u;
    MMIO32(REG_PORTD_PD)   &= ~16u;
}

/* sub_02006216 @ 0x02006216 */
DCODE void fn_02006216(void)
{
    (void)MMIO8(REG_P11_UDLY_DIV);
    fn_01e0ed78();
    fn_0200614c();
    for (;;) {
        MMIO8(REG_P33_PD_BASE + 0u) = 1u;
        MMIO8(REG_P33_PD_BASE + 1u) = 1u;
        MMIO8(REG_P33_PD_BASE + 2u) = 1u;
        MMIO8(REG_P33_PD_BASE + 3u) = 1u;
        MMIO8(REG_P33_PD_BASE + 4u) = 1u;
        g_ram_38b0[27] = 0u;
        MMIO8(REG_P11_CMD_BASE + 0u) = 8u;
        MMIO8(REG_P11_CMD_BASE + 9u) = 8u;
        __asm__ volatile("idle" ::: "memory");
    }
}

/* sub_0200624e @ 0x0200624e */
DCODE void fn_0200624e(uint32_t mode)
{
    fn_01e005a8(2u);
    fn_01e0ed78();
    fn_0200614c();

    MMIO8(REG_P33_BASE + 5u) = 0u;
    MMIO8(REG_P33_BASE + 129u) &= (uint8_t)~8u;
    MMIO8(REG_P33_BASE + 0u) &= (uint8_t)~1u;
    MMIO8(REG_P33_BASE + 2u) = 0u;
    MMIO8(REG_P33_BASE + 3u) = 0u;
    if (mode == 1u) {
        MMIO8(REG_P33_BASE + 140u) |= 64u;
        MMIO8(REG_P33_BASE + 49u) = 4u;
    }

    uint8_t iter = 1u;
    for (;;) {
        MMIO8(REG_P33_BASE + 147u) = 1u;
        MMIO8(REG_P33_PD_BASE + 0u) = 1u;
        MMIO8(REG_P33_PD_BASE + 1u) = 1u;
        MMIO8(REG_P33_PD_BASE + 2u) = 1u;
        MMIO8(REG_P33_PD_BASE + 3u) = 1u;
        MMIO8(REG_P33_PD_BASE + 4u) = 1u;
        MMIO8(REG_P33_BASE + 6u) &= (uint8_t)~4u;
        MMIO8(REG_P33_BASE + 49u) = 168u;
        MMIO8(REG_P33_BASE + 71u) = 255u;
        MMIO8(REG_P33_BASE + 72u) = 255u;
        MMIO8(REG_P33_BASE + 86u) = 255u;
        MMIO8(REG_P33_BASE + 87u) = 255u;
        MMIO8(REG_P33_BASE + 0u) |= 64u;
        MMIO8(REG_P33_BASE + 56u) |= 64u;
        if (iter >= 101u) {
            MMIO8(REG_P33_WDT_RST) |= 0x30u;
        }
        iter++;
    }
}

/* sub_020062ea @ 0x020062ea */
DCODE void fn_020062ea(void)
{
}

/* sub_020062ec @ 0x020062ec */
DCODE void fn_020062ec(void)
{
    MMIO32(REG_SFC_BAUD) = *(const uint16_t *)(const void *)g_ram_5628;
}

/* sub_020062fe @ 0x020062fe */
DCODE void fn_020062fe(void)
{
    const uint32_t *saved = (const uint32_t *)(const void *)g_ram_3a84;
    MMIO32(REG_TMR1_BASE + 4u) = saved[0];
    MMIO32(REG_TMR1_BASE + 8u) = saved[1];
    MMIO32(REG_TMR1_BASE + 0u) = saved[2];
    MMIO32(REG_TMR1_BASE + 0u) |= 0x4000u;
    fn_01e32d0c(5u, 1u, fn_01e123f0);
}

/* sub_02006328 @ 0x02006328 */
DCODE void fn_02006328(uint32_t ticks)
{
    MMIO32(REG_TMR0_BASE + 0u) = 0x4000u;
    MMIO32(REG_TMR0_BASE + 4u) = 0u;
    MMIO32(REG_TMR0_BASE + 8u) = ticks << 2;
    MMIO32(REG_TMR0_BASE + 0u) = 17u;
    while ((int16_t)MMIO32(REG_TMR0_BASE + 0u) >= 0) {
    }
    MMIO32(REG_TMR0_BASE + 0u) = 0x4000u;
}

/* -------------------------------------------------------------------------
 * 35..48: Bit-bang SPI flash vendor trim (Zbit), address conversion, CRM
 * ------------------------------------------------------------------------- */

/* sub_0200634c @ 0x0200634c */
DCODE void fn_0200634c(uint32_t byte)
{
    uint32_t base = MMIO32(REG_PORTD_OUT) & ~2u;
    MMIO32(REG_PORTD_DIR) &= ~2u;
    for (int i = 7; i >= 0; i--) {
        MMIO32(REG_PORTD_OUT) = base | (((byte >> i) & 1u) << 1);
        MMIO32(REG_PORTD_OUT) |= 1u;
        MMIO32(REG_PORTD_OUT) &= ~1u;
    }
    MMIO32(REG_PORTD_OUT) &= ~2u;
}

/* sub_02006400 @ 0x02006400 */
DCODE void fn_02006400(void)
{
    fn_02006328(10u);
    fn_02006b38(0u); fn_0200634c(0x36u); fn_02006b38(1u); fn_02006328(2u);
    fn_02006b38(0u); fn_0200634c(0xD7u); fn_02006b38(1u); fn_02006328(2u);
    fn_02006b38(0u); fn_0200634c(0xA0u); fn_02006b38(1u); fn_02006328(2u);
}

/* sub_0200647a @ 0x0200647a */
DCODE void fn_0200647a(void)
{
    fn_02006328(2u);
    fn_02006b38(0u);
    fn_0200634c(0x0Fu); fn_0200634c(0u); fn_0200634c(0u); fn_0200634c(3u); fn_0200634c(0u);
    fn_02006b38(1u);
    fn_02006328(2u);
    fn_02006b38(0u);
    fn_0200634c(0x0Fu); fn_0200634c(0u); fn_0200634c(0u); fn_0200634c(1u); fn_0200634c(0u);
    fn_02006b38(1u);
    fn_02006328(2u);
    fn_02006b38(0u);
    fn_0200634c(0x18u);
    fn_02006b38(1u);
    fn_02006328(2u);
}

/* sub_02006514 @ 0x02006514 */
DCODE uint32_t fn_02006514(void)
{
    MMIO32(REG_PORTD_DIR) |= 4u;
    uint32_t val = 0u;
    for (uint32_t i = 0u; i < 8u; i++) {
        MMIO32(REG_PORTD_OUT) |= 1u;
        uint32_t in = MMIO32(REG_PORTD_IN);
        MMIO32(REG_PORTD_OUT) &= ~1u;
        val = (val << 1) | ((in >> 2) & 1u);
    }
    return val & 0xFFu;
}

/* sub_02006546 @ 0x02006546 */
DCODE void fn_02006546(void)
{
    fn_02006400();
    fn_02006328(2u);
    fn_02006b38(0u);
    fn_0200634c(0x0Fu); fn_0200634c(0u); fn_0200634c(0u); fn_0200634c(3u); fn_0200634c(0x40u);
    fn_02006b38(1u);
    fn_02006328(2u);

    uint32_t timeout = 131071u;
    for (uint32_t i = 0u; i < 7u; i++) {
        fn_02006b38(0u);
        fn_0200634c(0x06u);
        fn_02006b38(1u);
        fn_02006328(2u);

        fn_02006b38(0u);
        fn_0200634c(0x02u);
        fn_0200634c(0u);
        fn_0200634c(0u);
        fn_0200634c(i & 0xFFu);
        fn_0200634c(g_ram_0a36[i]);
        fn_02006b38(1u);
        fn_02006328(2u);

        fn_02006b38(0u);
        for (;;) {
            fn_0200634c(0x05u);
            if (fn_02006514() == 0u) {
                break;
            }
            timeout--;
            if (timeout == 0u) {
                MMIO32(REG_PWR_CON) |= 16u;
            }
        }
        fn_02006b38(1u);
        fn_02006328(2u);
    }
    fn_0200647a();
}

/* sub_02006640 @ 0x02006640 */
DCODE void fn_02006640(void)
{
    uint32_t id = *(const uint32_t *)(const void *)(g_ram_3ea0 + 384u);
    if ((id - 0x005E3213u) > 1u) {
        return;
    }
    fn_02006328(20u);
    fn_02006546();
    fn_02006400();
    fn_02006b38(0u);
    fn_0200634c(0x0Fu); fn_0200634c(0u); fn_0200634c(0u); fn_0200634c(2u); fn_0200634c(0x70u);
    fn_02006b38(1u);
    fn_02006328(4u);
    fn_02006b38(0u);
    fn_0200634c(0x18u);
    fn_02006b38(1u);
    fn_02006328(4u);
}

/* sub_020066c2 @ 0x020066c2 */
DCODE uint32_t fn_020066c2(void)
{
    uint32_t id = *(const uint32_t *)(const void *)(g_ram_3ea0 + 384u);
    if (id == 0u) {
        fn_02005d7c();
        id = *(const uint32_t *)(const void *)(g_ram_3ea0 + 384u);
    }
    return ((id - 0x005E3213u) < 2u) ? 1u : 0u;
}

/* sub_020066ea @ 0x020066ea */
DCODE uint32_t fn_020066ea(uint32_t cpu_addr)
{
    uint32_t base_flash = *(const uint32_t *)(const void *)(g_ram_3ea0 + 404u);
    uint32_t base_cpu   = *(const uint32_t *)(const void *)(g_ram_3ea0 + 408u);
    return (cpu_addr + base_flash) - base_cpu;
}

/* sub_020066fe @ 0x020066fe */
DCODE void fn_020066fe(void)
{
    uint32_t tmp_w[1];
    fn_02005a90((uint8_t *)(void *)tmp_w, 0u, 1u, 1u);
}

/* sub_02006712 @ 0x02006712 */
DCODE void fn_02006712(uint32_t flag)
{
    rom_sfc_resume(1u);
    g_ram_38b0[25] = (uint8_t)flag;
    (void)MMIO32(REG_SFC_CON);
    MMIO32(REG_IOMAP_SFC0 + 0u) = 0u;
    MMIO32(REG_IOMAP_SFC0 + 4u) = 0u;
    MMIO32(REG_IOMAP_SFC0 + 8u) = 0u;
    MMIO32(REG_IOMAP_SFC1 + 0u) = 0u;
    MMIO32(REG_IOMAP_SFC1 + 4u) = 0u;
    fn_02005864();
}

/* sub_02006748 @ 0x02006748 */
DCODE void fn_02006748(void)
{
    fn_02006b38(0u);
    fn_0200634c(0xBBu);
    MMIO32(REG_PORTD_OUT) &= ~4u;
    MMIO32(REG_PORTD_DIR) &= ~4u;
    MMIO32(REG_PORTD_OUT) &= ~2u;
    MMIO32(REG_PORTD_DIR) &= ~2u;
    dcode_clk_pulse(12u);
    MMIO32(REG_PORTD_OUT) &= ~2u;
    MMIO32(REG_PORTD_OUT) |= 4u;
    dcode_clk_pulse(2u);
    MMIO32(REG_PORTD_OUT) &= ~2u;
    MMIO32(REG_PORTD_OUT) &= ~4u;
    dcode_clk_pulse(2u);
    MMIO32(REG_PORTD_DIR) |= 4u;
    dcode_clk_pulse(8u);
    fn_02006b38(1u);
}

/* sub_020067fe @ 0x020067fe */
DCODE void fn_020067fe(void)
{
    fn_02006b38(0u);
    fn_0200634c(0xEBu);
    MMIO32(REG_PORTD_OUT) &= ~4u;
    MMIO32(REG_PORTD_DIR) &= ~4u;
    MMIO32(REG_PORTB_OUT) &= ~512u;
    MMIO32(REG_PORTB_DIR) &= ~512u;
    MMIO32(REG_PORTB_OUT) &= ~256u;
    MMIO32(REG_PORTB_DIR) &= ~256u;
    MMIO32(REG_PORTD_OUT) &= ~2u;
    MMIO32(REG_PORTD_DIR) &= ~2u;
    dcode_clk_pulse(6u);
    MMIO32(REG_PORTD_OUT) &= ~2u;
    MMIO32(REG_PORTD_OUT) |= 4u;
    MMIO32(REG_PORTB_OUT) &= ~512u;
    MMIO32(REG_PORTB_OUT) |= 256u;
    dcode_clk_pulse(1u);
    MMIO32(REG_PORTD_OUT) &= ~2u;
    MMIO32(REG_PORTD_OUT) &= ~4u;
    MMIO32(REG_PORTB_OUT) &= ~512u;
    MMIO32(REG_PORTB_OUT) &= ~256u;
    dcode_clk_pulse(1u);
    MMIO32(REG_PORTD_DIR) |= 4u;
    MMIO32(REG_PORTB_OUT) |= 512u;
    MMIO32(REG_PORTB_OUT) |= 256u;
    dcode_clk_pulse(8u);
    fn_02006b38(1u);
}

/* sub_020068da @ 0x020068da */
DCODE void fn_020068da(void)
{
    fn_02006b38(0u);
    MMIO32(REG_PORTD_OUT) |= 4u;
    MMIO32(REG_PORTD_DIR) &= ~4u;
    MMIO32(REG_PORTD_OUT) |= 2u;
    MMIO32(REG_PORTD_DIR) &= ~2u;
    dcode_clk_pulse(8u);
    MMIO32(REG_PORTD_DIR) |= 4u;
    MMIO32(REG_PORTD_OUT) &= ~2u;
    fn_02006b38(1u);
}

/* sub_02006936 @ 0x02006936 */
DCODE void fn_02006936(void)
{
    fn_02006b38(0u);
    MMIO32(REG_PORTD_OUT) |= 4u;
    MMIO32(REG_PORTD_DIR) &= ~4u;
    MMIO32(REG_PORTB_OUT) |= 512u;
    MMIO32(REG_PORTB_DIR) &= ~512u;
    MMIO32(REG_PORTB_OUT) |= 256u;
    MMIO32(REG_PORTB_DIR) &= ~256u;
    MMIO32(REG_PORTD_OUT) |= 2u;
    MMIO32(REG_PORTD_DIR) &= ~2u;
    dcode_clk_pulse(2u);
    MMIO32(REG_PORTD_DIR) |= 4u;
    MMIO32(REG_PORTD_OUT) &= ~2u;
    fn_02006b38(1u);
}

/* -------------------------------------------------------------------------
 * 49..61: Flash power-down/suspend/resume, CS helper, SPI0 DMA, SPI restore
 * ------------------------------------------------------------------------- */

/* sub_020069aa @ 0x020069aa */
DCODE void fn_020069aa(void)
{
}

/* sub_020069ac @ 0x020069ac */
DCODE void fn_020069ac(void)
{
    dcode_sfc_single_cmd(0xB9u);
}

/* sub_02006a22 @ 0x02006a22 */
DCODE void fn_02006a22(void)
{
    dcode_sfc_single_cmd(0xABu);
}

/* sub_02006a98 @ 0x02006a98 */
DCODE uint32_t fn_02006a98(void)
{
    fn_02006b38(0u);
    fn_02005940(0x05u);
    uint32_t busy = fn_020059fa() & 1u;
    fn_02006b38(1u);
    return busy;
}

/* sub_02006ad0 @ 0x02006ad0 */
DCODE void fn_02006ad0(void)
{
    dcode_spi_cmd1(0x7Au);
}

/* sub_02006b00 @ 0x02006b00 */
DCODE void fn_02006b00(void)
{
    dcode_spi_cmd1(0x75u);
}

/* sub_02006b30 @ 0x02006b30 */
DCODE void fn_02006b30(uint32_t val)
{
    volatile uint32_t sink = val;
    (void)sink;
}

/* sub_02006b38 @ 0x02006b38 */
DCODE void fn_02006b38(uint32_t high)
{
    MMIO32(REG_PORTD_DIR) &= ~8u;
    uint32_t out = MMIO32(REG_PORTD_OUT);
    MMIO32(REG_PORTD_OUT) = (high != 0u) ? (out | 8u) : (out & ~8u);
    volatile uint32_t delay = 10u;
    (void)delay;
}

/* sub_02006b5c @ 0x02006b5c */
DCODE void fn_02006b5c(void)
{
    CSYNC();
    while ((int16_t)MMIO32(REG_SPI0_CON) >= 0) {
    }
    MMIO32(REG_SPI0_CON) |= 0x4000u;
}

/* sub_02006b72 @ 0x02006b72 */
DCODE void fn_02006b72(uint32_t addr, uint32_t cnt)
{
    MMIO32(REG_SPI0_ADR) = addr;
    MMIO32(REG_SPI0_CNT) = cnt;
    CSYNC();
    while ((int16_t)MMIO32(REG_SPI0_CON) >= 0) {
    }
    MMIO32(REG_SPI0_CON) |= 0x4000u;
}

/* sub_02006b8c @ 0x02006b8c */
DCODE void fn_02006b8c(uint32_t val)
{
    MMIO32(REG_SPI0_BUF) = val;
    CSYNC();
    while ((int16_t)MMIO32(REG_SPI0_CON) >= 0) {
    }
    MMIO32(REG_SPI0_CON) |= 0x4000u;
}

/* sub_02006ba4 @ 0x02006ba4 */
DCODE void fn_02006ba4(void)
{
    uint32_t *dst = (uint32_t *)(void *)(g_ram_3ab0 + 428u);
    dst[0] = MMIO32(REG_SPI0_CON);
    dst[1] = MMIO32(REG_SPI1_CON);
}

/* sub_02006bc0 @ 0x02006bc0 */
DCODE void fn_02006bc0(void)
{
    const uint32_t *saved = (const uint32_t *)(const void *)(g_ram_3ab0 + 428u);
    MMIO32(REG_SPI0_CON) = saved[0];
    MMIO32(REG_SPI1_CON) = saved[1];
    MMIO32(REG_SPI0_CON) |= 0x4000u;
    MMIO32(REG_SPI1_CON) |= 0x4000u;

    const uint32_t *cfg = (const uint32_t *)(const void *)g_ram_4028;
    MMIO32(REG_SFC_OFF_ADR)  = (cfg[0] - cfg[3]) + cfg[4];
    MMIO32(REG_SFC_BASE_ADR) = 0x01FFFFFFu;
}

/* -------------------------------------------------------------------------
 * 62..67: PLL/sysclk restore, deep-sleep core, exception frame, BLE slot
 * ------------------------------------------------------------------------- */

/* sub_02006c06 @ 0x02006c06 */
DCODE uint32_t fn_02006c06(void)
{
    return *(const uint32_t *)(const void *)(g_ram_3ab0 + 24u);
}

/* sub_02006c10 @ 0x02006c10 */
DCODE void fn_02006c10(void)
{
    if ((MMIO32(REG_PLL_CON0) & 1u) == 0u) {
        MMIO32(REG_PLL_CON0) |= 1u;
        uint32_t extra_delay = *(const uint32_t *)(const void *)(g_ram_7020 + 808u);
        uint32_t saved_con0 = MMIO32(REG_PLL_CON0);
        MMIO32(REG_PLL_CON0) |= 0x07C0u;
        uint32_t saved_con1 = MMIO32(REG_PLL_CON1);
        MMIO32(REG_PLL_CON1) |= 0x00100000u;
        (void)MMIO32(REG_PLL_CON0);
        MMIO32(REG_PLL_CON0) = (MMIO32(REG_PLL_CON0) & ~0x1Cu) | 8u;
        (void)MMIO32(REG_PLL_CON1);
        uint32_t con1 = MMIO32(REG_PLL_CON1);
        MMIO32(REG_PLL_CON1) |= 0x0800u;
        MMIO32(REG_PLL_CON1) |= 8u;
        uint32_t trim = con1 & 7u;
        if (trim == 7u) {
            trim = 6u;
        } else if (trim == 0u) {
            trim = 1u;
        }
        MMIO32(REG_PLL_CON1) = (MMIO32(REG_PLL_CON1) & ~7u) | ((trim - 1u) & 7u);
        fn_020060f8(300u);
        MMIO32(REG_PLL_CON1) = (MMIO32(REG_PLL_CON1) & ~7u) | trim;
        fn_020060f8(300u);
        MMIO32(REG_PLL_CON1) = (MMIO32(REG_PLL_CON1) & ~7u) | ((trim + 1u) & 7u);
        fn_020060f8(300u);
        MMIO32(REG_PLL_CON1) &= ~0x0800u;
        MMIO32(REG_PLL_CON1) &= ~8u;
        fn_020060f8(200u);
        MMIO32(REG_PLL_CON1) = saved_con1;
        if (extra_delay != 0u) {
            fn_020060f8(extra_delay & 0xFFFFu);
        }
        MMIO32(REG_PLL_CON0) = saved_con0;
    }

    if ((MMIO32(REG_PLL2_CON) & 1u) == 0u) {
        MMIO32(REG_PLL_CON0) |= 0x02000000u;
        MMIO32(REG_PLL2_CON) |= 1u;
        fn_020060f8(10u);
        MMIO32(REG_PLL2_CON) |= 2u;
        fn_020060f8(200u);
    }

    MMIO32(REG_SYS_DIV) = *(const uint32_t *)(const void *)g_ram_3ab0;
    MMIO32(REG_CLK_CON2) = (MMIO32(REG_CLK_CON2) & ~0x0700u) | 0x0600u;
    CSYNC();
}

/* sub_02006d02 @ 0x02006d02 */
DCODE void fn_02006d02(void)
{
    uint8_t *ram_38b0 = g_ram_38b0;
    uint8_t *ram_7020 = g_ram_7020;

    if ((MMIO32(REG_PLL_CON0) & 1u) == 0u) {
        fn_020058ac(0u);
        CSYNC();
        ram_38b0[28] = (uint8_t)MMIO32(REG_PORTD_DIE);
        ram_38b0[29] = (uint8_t)MMIO32(REG_PORTD_DIEH);
        ram_38b0[30] = (uint8_t)MMIO32(REG_PORTD_PU);
        ram_38b0[31] = (uint8_t)MMIO32(REG_PORTD_PD);
        ram_38b0[32] = (uint8_t)MMIO32(REG_PORTD_OUT);
        ram_38b0[33] = (uint8_t)MMIO32(REG_PORTD_DIR);

        MMIO32(REG_PORTD_PU)   &= ~0x1Fu;
        MMIO32(REG_PORTD_PD)   &= ~0x1Fu;
        MMIO32(REG_PORTD_OUT)   = (MMIO32(REG_PORTD_OUT) & ~0x1Fu) | 8u;
        MMIO32(REG_PORTD_DIR)   = (MMIO32(REG_PORTD_DIR) & ~0x1Fu) | 7u;
        MMIO32(REG_PORTD_OUT)  &= ~0x1Fu;
        MMIO32(REG_PORTD_DIE)  &= ~0x1Fu;
        MMIO32(REG_PORTD_DIEH) &= ~0x1Fu;
    } else {
        dcode_wait_cache_sfc_idle();
    }

    uint8_t sf0 = MMIO8(REG_P11_SLP_FLAG);
    uint8_t sf1 = MMIO8(REG_P11_SLP_FLAG);
    ram_7020[49] = (uint8_t)((sf0 & 32u) | (sf1 & 128u));
    MMIO32(REG_PWR_CON) |= 8u;

    if (*(const uint32_t *)(const void *)(ram_7020 + 28u) == 1u) {
        ram_38b0[27] = MMIO8(REG_P11_CMD_BASE + 0u);
        MMIO8(REG_P11_CMD_BASE + 0u) = 1u;
        fn_02005860();
        MMIO8(REG_P11_WAKE_CMD) = 2u;
        MMIO8(REG_P11_CMD_BASE + 9u) = 16u;
        do {
            CSYNC();
        } while ((MMIO8(REG_P11_CMD_BASE + 3u) & 16u) == 0u || MMIO8(REG_P11_CLK_STAT) != 2u);
        MMIO8(REG_P11_CMD_BASE + 2u) = 16u;
        fn_02005864();
    } else {
        MMIO8(REG_P11_CMD_BASE + 7u) |= 4u;
        ram_38b0[27] = MMIO8(REG_P11_CMD_BASE + 0u);
        MMIO8(REG_P11_CMD_BASE + 0u) = 1u;
        MMIO8(REG_P11_CMD_BASE + 9u) = 1u;
    }

    CSYNC();
    MMIO32(REG_PWR_CON) |= 4u;
    CSYNC();

    do {
        MMIO8(REG_P11_KEY_PORT) = 0xFFu;
        MMIO8(REG_P11_KEY_PORT) = 0xEEu;
        MMIO8(REG_P11_KEY_PORT) = 0xABu;
        MMIO8(REG_P11_KEY_PORT) = 0x0Eu;
        MMIO8(REG_P11_KEY_PORT) = 0x55u;
    } while ((MMIO32(REG_P33_SYNC_STAT) & 1u) == 0u);

    while ((MMIO8(REG_P11_CMD_BASE + 3u) & 1u) == 0u) {
    }
    MMIO8(REG_P11_CMD_BASE + 2u) = 1u;
    MMIO8(REG_P11_CMD_BASE + 0u) = 8u;

    if (*(const uint32_t *)(const void *)(ram_7020 + 28u) == 1u) {
        fn_02005860();
        MMIO8(REG_P11_WAKE_CMD) = 1u;
        MMIO8(REG_P11_CMD_BASE + 9u) = 16u;
        do {
            CSYNC();
        } while ((MMIO8(REG_P11_CMD_BASE + 3u) & 16u) == 0u || MMIO8(REG_P11_CLK_STAT) != 1u);
        MMIO8(REG_P11_CMD_BASE + 2u) = 16u;
        fn_02005864();
    }

    uint32_t pll_off = ((MMIO32(REG_PLL_CON0) & 1u) == 0u);
    if (pll_off) {
        MMIO32(REG_PORTD_HD)  &= ~16u;
        MMIO32(REG_PORTD_HD0) &= ~16u;
        MMIO32(REG_PORTD_OUT)  = ram_38b0[32];
        MMIO32(REG_PORTD_DIR)  = ram_38b0[33];
        MMIO32(REG_PORTD_PU)   = ram_38b0[30];
        MMIO32(REG_PORTD_PD)   = ram_38b0[31];
        MMIO32(REG_PORTD_DIE)  = ram_38b0[28];
        MMIO32(REG_PORTD_DIEH) = ram_38b0[29];
        fn_020058a2(10u);
        MMIO32(REG_PORTD_HD0) |= 16u;
        fn_020058a2(10u);
        MMIO32(REG_PORTD_HD)  |= 16u;
    }

    MMIO8(REG_P33_WK_CTRL) &= 199u;
    MMIO8(REG_P11_WAKE_CFG) = ram_38b0[26];
    fn_02006c10();
    if (pll_off) {
        fn_02006640();
    }

    MMIO32(REG_SFC_CON) |= 1u;
    CSYNC();
    const char *ram_magic = (const char *)((uintptr_t)fn_02006f80 - 0x02000000u);
    do {
        rom_sfc_drop_cache((uint32_t)(uintptr_t)ro_01e390c0, 32u);
    } while (rom_strcmp(ro_01e390c0, ram_magic) != 0);
}

/* sub_02006f80 @ 0x02006f80:
 *   +0x00..+0x1F: 32-byte RAM-resident "flash_powerup_ok" string compared via
 *                 (fn_02006f80 - 0x02000000) in fn_02006d02 after XIP wake-up.
 *   +0x20:        L_code_02006fa0 — IRQ 1 exception handler saving bit-exact
 *                 {ssp, usp, icfg, psr, rets, retx, rete, reti} + {r15-r0} frame.
 */
DCODE_NAKED __attribute__((aligned(4))) void fn_02006f80(void)
{
    __asm__ volatile(
        ".ascii \"flash_powerup_ok\"\n\t"
        ".zero 16\n\t"
        ".globl L_code_02006fa0\n\t"
        ".type L_code_02006fa0, @function\n"
        "L_code_02006fa0:\n\t"
        "[--sp] = {ssp, usp, icfg, psr, rets, retx, rete, reti}\n\t"
        "[--sp] = {r15-r0}\n\t"
        "r0 = sp\n\t"
        "call fn_01e12496\n"
        ".L_exc_halt_02006fb0:\n\t"
        "goto .L_exc_halt_02006fb0\n\t"
    );
}

/* sub_02006fb4 @ 0x02006fb4 (absorbs tail epilogue fn_02006ff6) */
DCODE void *fn_02006fb4(const void *addr)
{
    fn_02005860();
    uint8_t *slot_addr = g_ram_536d;
    uint16_t handle = *(const uint16_t *)(const void *)(slot_addr + 31u);
    uint32_t active = *(const uint32_t *)(const void *)(slot_addr + 39u);
    if (handle != 0u && active != 0u) {
        if (addr == NULL || rom_memcmp(slot_addr, addr, 6u) == 0) {
            fn_02005864();
            return (void *)((uintptr_t)slot_addr - 181u);
        }
    }
    fn_02005864();
    return NULL;
}

/* sub_02006ff6 @ 0x02006ff6 (absorbed into fn_02006fb4; gate stub) */
DCODE void fn_02006ff6(void)
{
}

#else
typedef int tk5_ram_sfc_pmu_host_stub_t;
#endif /* TK5_HOST_TEST */
