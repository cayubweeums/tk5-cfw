/* AC632N (BD19) typed MMIO peripheral register definitions and host-test hooks.
 *
 * Covers all 102 unique MMIO addresses cataloged across 38 peripheral pages in
 * census/mmio_map.json (0x1A0F00..0x1F2100). Access widths (8-bit P11/P33 power
 * domain vs 32-bit HS/LS/BT/core SFRs) are verified from asm/reloc/ call sites.
 *
 * When compiled with -DTK5_HOST_TEST, register accessors dispatch through
 * link-time mock hooks instead of dereferencing hardware addresses on the host.
 */
#ifndef TK5_AC632N_MMIO_H
#define TK5_AC632N_MMIO_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#if defined(__GNUC__) || defined(__clang__)
#define AC632N_MMIO_INLINE static inline __attribute__((unused))
#else
#define AC632N_MMIO_INLINE static inline
#endif

/* -------------------------------------------------------------------------
 * Host-test mock hooks vs target volatile MMIO primitives
 * ------------------------------------------------------------------------- */
#ifdef TK5_HOST_TEST

typedef struct ac632n_mmio_mock_ops {
    uint8_t  (*read8)(uint32_t addr);
    void     (*write8)(uint32_t addr, uint8_t val);
    uint16_t (*read16)(uint32_t addr);
    void     (*write16)(uint32_t addr, uint16_t val);
    uint32_t (*read32)(uint32_t addr);
    void     (*write32)(uint32_t addr, uint32_t val);
    volatile void *(*map_ptr)(uint32_t addr);
} ac632n_mmio_mock_ops_t;

/* Host tests provide these symbols (or leave unused when only compiling headers). */
extern uint8_t  tk5_mmio_mock_read8(uint32_t addr);
extern void     tk5_mmio_mock_write8(uint32_t addr, uint8_t val);
extern uint16_t tk5_mmio_mock_read16(uint32_t addr);
extern void     tk5_mmio_mock_write16(uint32_t addr, uint16_t val);
extern uint32_t tk5_mmio_mock_read32(uint32_t addr);
extern void     tk5_mmio_mock_write32(uint32_t addr, uint32_t val);
extern volatile void *tk5_mmio_mock_ptr(uint32_t addr);

AC632N_MMIO_INLINE uint8_t ac632n_mmio_read8(uint32_t addr)
{
    return tk5_mmio_mock_read8(addr);
}

AC632N_MMIO_INLINE void ac632n_mmio_write8(uint32_t addr, uint8_t val)
{
    tk5_mmio_mock_write8(addr, val);
}

AC632N_MMIO_INLINE uint16_t ac632n_mmio_read16(uint32_t addr)
{
    return tk5_mmio_mock_read16(addr);
}

AC632N_MMIO_INLINE void ac632n_mmio_write16(uint32_t addr, uint16_t val)
{
    tk5_mmio_mock_write16(addr, val);
}

AC632N_MMIO_INLINE uint32_t ac632n_mmio_read32(uint32_t addr)
{
    return tk5_mmio_mock_read32(addr);
}

AC632N_MMIO_INLINE void ac632n_mmio_write32(uint32_t addr, uint32_t val)
{
    tk5_mmio_mock_write32(addr, val);
}

#define AC632N_MMIO_PTR(type, addr) ((volatile type *)tk5_mmio_mock_ptr((uint32_t)(addr)))

#else /* Target q32s hardware MMIO */

AC632N_MMIO_INLINE uint8_t ac632n_mmio_read8(uint32_t addr)
{
    return *(volatile uint8_t *)(uintptr_t)addr;
}

AC632N_MMIO_INLINE void ac632n_mmio_write8(uint32_t addr, uint8_t val)
{
    *(volatile uint8_t *)(uintptr_t)addr = val;
}

AC632N_MMIO_INLINE uint16_t ac632n_mmio_read16(uint32_t addr)
{
    return *(volatile uint16_t *)(uintptr_t)addr;
}

AC632N_MMIO_INLINE void ac632n_mmio_write16(uint32_t addr, uint16_t val)
{
    *(volatile uint16_t *)(uintptr_t)addr = val;
}

AC632N_MMIO_INLINE uint32_t ac632n_mmio_read32(uint32_t addr)
{
    return *(volatile uint32_t *)(uintptr_t)addr;
}

AC632N_MMIO_INLINE void ac632n_mmio_write32(uint32_t addr, uint32_t val)
{
    *(volatile uint32_t *)(uintptr_t)addr = val;
}

#define AC632N_MMIO_PTR(type, addr) ((volatile type *)(uintptr_t)(addr))

#endif /* TK5_HOST_TEST */

#define AC632N_REG8(addr)  (*AC632N_MMIO_PTR(uint8_t, (addr)))
#define AC632N_REG16(addr) (*AC632N_MMIO_PTR(uint16_t, (addr)))
#define AC632N_REG32(addr) (*AC632N_MMIO_PTR(uint32_t, (addr)))

/* -------------------------------------------------------------------------
 * 1. P11 / PMU / P33 Power Domain (8-bit registers: 37 unique addresses)
 * ------------------------------------------------------------------------- */

/* Page 0x1A0F00 — P11 low-power RAM / IPC mailbox bytes (5 regs) */
#define AC632N_MMIO_P11_RAM_PAGE       0x1a0f00u
#define AC632N_MMIO_P11_RAM_0F6F       0x1a0f6fu
#define AC632N_MMIO_P11_RAM_0FAC       0x1a0facu
#define AC632N_MMIO_P11_RAM_0FAD       0x1a0fadu
#define AC632N_MMIO_P11_RAM_0FB1       0x1a0fb1u
#define AC632N_MMIO_P11_RAM_0FB3       0x1a0fb3u

/* Gap ahead of P33 page — history-live clear (fn_01e1378e). */
#define AC632N_MMIO_P33_REG_17C8       0x1a17c8u

/* Page 0x1A1800 — P33 / PMU / Charger / Wakeup SFRs (23 regs) */
#define AC632N_MMIO_P33_PAGE           0x1a1800u
#define AC632N_MMIO_P33_REG_1811       0x1a1811u
#define AC632N_MMIO_P33_REG_1812       0x1a1812u /* AND-clear bit3 (fn_01e1379a) */
#define AC632N_MMIO_P33_REG_1817       0x1a1817u
#define AC632N_MMIO_P33_CHG_STATUS     0x1a1819u /* bit 3: charger present (FUN_01e09590) */
#define AC632N_MMIO_P33_REG_181A       0x1a181au
#define AC632N_MMIO_P33_REG_181B       0x1a181bu
#define AC632N_MMIO_P33_REG_1830       0x1a1830u
#define AC632N_MMIO_P33_REG_1845       0x1a1845u
#define AC632N_MMIO_P33_REG_1848       0x1a1848u
#define AC632N_MMIO_P33_UNLOCK_KEY     0x1a184au /* write 0xAC unlock sequence */
#define AC632N_MMIO_P33_REG_1850       0x1a1850u
#define AC632N_MMIO_P33_REG_1852       0x1a1852u
#define AC632N_MMIO_P33_REG_1861       0x1a1861u
#define AC632N_MMIO_P33_REG_1862       0x1a1862u
#define AC632N_MMIO_P33_REG_1890       0x1a1890u
#define AC632N_MMIO_P33_REG_1892       0x1a1892u
#define AC632N_MMIO_P33_REG_1894       0x1a1894u
#define AC632N_MMIO_P33_REG_1895       0x1a1895u
#define AC632N_MMIO_P33_REG_1896       0x1a1896u
#define AC632N_MMIO_P33_REG_1897       0x1a1897u
#define AC632N_MMIO_P33_REG_18A0       0x1a18a0u
#define AC632N_MMIO_P33_REG_18B0       0x1a18b0u
#define AC632N_MMIO_P33_REG_18C0       0x1a18c0u
#define AC632N_MMIO_P33_REG_18D0       0x1a18d0u

#define AC632N_P33_CHG_DETECT_BIT      (1u << 3)
#define AC632N_P33_UNLOCK_KEY_VAL      0xACu

/* Page 0x1A1F00 — P11 System / Clock / Power-down control */
#define AC632N_MMIO_P11_SYS_PAGE       0x1a1f00u
#define AC632N_MMIO_P11_SYS_1F08       0x1a1f08u /* OR/AND/store (fn_01e1302e/1303c/130f2) */
#define AC632N_MMIO_P11_SYS_1F53       0x1a1f53u /* bit5 probe (fn_01e12e78) */
#define AC632N_MMIO_P11_SYS_1F80       0x1a1f80u
#define AC632N_MMIO_P11_SYS_1F88       0x1a1f88u
#define AC632N_MMIO_P11_SYS_1FD1       0x1a1fd1u
#define AC632N_MMIO_P11_SYS_1FD2       0x1a1fd2u
#define AC632N_MMIO_P11_SYS_1FD3       0x1a1fd3u
#define AC632N_MMIO_P11_SYS_1FD4       0x1a1fd4u
#define AC632N_MMIO_P11_SYS_1FE1       0x1a1fe1u
#define AC632N_MMIO_P11_SYS_1FF3       0x1a1ff3u
#define AC632N_MMIO_P11_SYS_1FF4       0x1a1ff4u

/* -------------------------------------------------------------------------
 * 2. Bus / Cache / Power-Gate / Debug SFRs (32-bit: 7 unique addresses)
 * ------------------------------------------------------------------------- */
#define AC632N_MMIO_BUS_1B03FC         0x1b03fcu
#define AC632N_MMIO_BUS_1B0500         0x1b0500u /* busy-poll sign bit in data_code */
#define AC632N_MMIO_SYS_1BE0EC         0x1be0ecu
#define AC632N_MMIO_SYS_1BE0F0         0x1be0f0u
#define AC632N_MMIO_SYS_1BE1C0         0x1be1c0u
#define AC632N_MMIO_SYS_1BE200         0x1be200u
#define AC632N_MMIO_SYS_1BE400         0x1be400u /* busy-poll sign bit in data_code */

/* -------------------------------------------------------------------------
 * 3. Bluetooth / BLE Baseband & RF Modem (32-bit: 19 unique addresses)
 * ------------------------------------------------------------------------- */

/* Page 0x1C0000 & 0x1C0100 — Wireless / BT link controller (4 regs) */
#define AC632N_MMIO_WL_BASE            0x1c0000u
#define AC632N_MMIO_WL_CON0            0x1c0004u
#define AC632N_MMIO_WL_REG_00B4        0x1c00b4u
#define AC632N_MMIO_WL_REG_00C0        0x1c00c0u
#define AC632N_MMIO_WL_REG_0120        0x1c0120u

/* Page 0x1C8000 — BLE Baseband controller (4 regs) */
#define AC632N_MMIO_BLE_BASE           0x1c8000u
#define AC632N_MMIO_BLE_REG_000C       0x1c800cu
#define AC632N_MMIO_BLE_REG_001C       0x1c801cu
#define AC632N_MMIO_BLE_REG_0028       0x1c8028u
#define AC632N_MMIO_BLE_REG_0038       0x1c8038u

/* Page 0x1CC400 — census entry (immediate constant in IMU/sleep path) */
#define AC632N_MMIO_CENSUS_1CC472      0x1cc472u

/* Page 0x1CFC00 & 0x1CFD00 — BT RF / Modem save-restore block (10 regs) */
#define AC632N_MMIO_RF_BASE            0x1cfc00u /* 528 B sleep save/restore window */
#define AC632N_MMIO_RF_SAVE_SIZE       528u
#define AC632N_MMIO_RF_REG_FC08        0x1cfc08u
#define AC632N_MMIO_RF_REG_FC44        0x1cfc44u
#define AC632N_MMIO_RF_REG_FC6C        0x1cfc6cu
#define AC632N_MMIO_RF_REG_FC70        0x1cfc70u
#define AC632N_MMIO_RF_REG_FC7C        0x1cfc7cu
#define AC632N_MMIO_RF_REG_FC80        0x1cfc80u
#define AC632N_MMIO_RF_REG_FCAC        0x1cfcacu
#define AC632N_MMIO_RF_REG_FD80        0x1cfd80u
#define AC632N_MMIO_RF_REG_FDC0        0x1cfdc0u

/* -------------------------------------------------------------------------
 * 4. Core Peripherals — LS_BASE 0x1E0000 (32-bit: 34 unique addresses)
 * ------------------------------------------------------------------------- */

/* Page 0x1E0000 — Clock / Reset / System control (3 regs) */
#define AC632N_MMIO_CLOCK_BASE         0x1e0000u
#define AC632N_MMIO_CLOCK_CON0         0x1e0008u
#define AC632N_MMIO_CLOCK_CON1         0x1e000cu
#define AC632N_MMIO_CLOCK_CON2         0x1e0010u

/* Pages 0x1E0400 & 0x1E0500 — Hardware Timers 0 & 1 (2 regs) */
#define AC632N_MMIO_TIMER0_BASE        0x1e0400u
#define AC632N_MMIO_TIMER1_BASE        0x1e0500u

#define AC632N_TMR_CON_EN              (1u << 0)
#define AC632N_TMR_CON_CLR_PND         (1u << 14) /* 16384 */
#define AC632N_TMR_CON_PND             (1u << 15)

/* Page 0x1E1100 — Clock / PLL control (2 regs) */
#define AC632N_MMIO_PLL_CON0           0x1e1100u
#define AC632N_MMIO_PLL_CON1           0x1e1104u

/* Page 0x1E1800 — Low-speed peripheral 0x1E1800 (1 reg) */
#define AC632N_MMIO_PERI_1E1800        0x1e1800u

/* Page 0x1E1900 — Analog / PLL save-restore block (3 regs; 160 B save window) */
#define AC632N_MMIO_ANA_BASE           0x1e1900u
#define AC632N_MMIO_ANA_SAVE_SIZE      160u
#define AC632N_MMIO_ANA_REG_1908       0x1e1908u
#define AC632N_MMIO_ANA_REG_1920       0x1e1920u

/* Page 0x1E1C00 — SPI0 / Flash peripheral control (1 reg) */
#define AC632N_MMIO_SPI0_BASE          0x1e1c00u

/* Page 0x1E3100 — SAR ADC (1 reg) */
#define AC632N_MMIO_ADC_BASE           0x1e3100u
#define AC632N_ADC_CON_EN              (1u << 4)
#define AC632N_ADC_CON_KST             (1u << 6)

/* Page 0x1E3500 — Hardware CRC16 accelerator (1 reg) */
#define AC632N_MMIO_CRC_BASE           0x1e3500u

/* Page 0x1E3600 — Low-speed peripheral 0x1E3600 (1 reg) */
#define AC632N_MMIO_PERI_1E3600        0x1e3600u

/* Page 0x1E3B00 — Hardware TRNG / Random number generator (1 reg) */
#define AC632N_MMIO_RAND_BASE          0x1e3b00u

/* Page 0x1E3E00 — P33 bridge control/status (2 regs) */
#define AC632N_MMIO_P33_BRIDGE_CON0    0x1e3e00u
#define AC632N_MMIO_P33_BRIDGE_CON1    0x1e3e04u
#define AC632N_P33_BRIDGE_BUSY_BIT     (1u << 5)

/* Page 0x1E4100 — Crypto / AES peripheral (1 reg) */
#define AC632N_MMIO_CRYPTO_CON1        0x1e4104u

/* Page 0x1E4300 — Peripheral 0x1E4300 (1 reg) */
#define AC632N_MMIO_PERI_1E4300        0x1e4300u

/* Page 0x1E4700 — LRC / Low-power clock peripheral (2 regs) */
#define AC632N_MMIO_LRC_CON0           0x1e4700u
#define AC632N_MMIO_LRC_CON3           0x1e470cu

/* Page 0x1E5000 — GPIO Port A (3 regs) */
#define AC632N_MMIO_PORTA_BASE         0x1e5000u
#define AC632N_MMIO_PORTA_DIR          0x1e5008u
#define AC632N_MMIO_PORTA_DIE          0x1e500cu

/* Page 0x1E5100 — GPIO Port B (3 regs) */
#define AC632N_MMIO_PORTB_BASE         0x1e5100u
#define AC632N_MMIO_PORTB_IN           0x1e5104u
#define AC632N_MMIO_PORTB_DIR          0x1e5108u

/* Page 0x1E5300 — GPIO Port C / IO control bank (1 reg) */
#define AC632N_MMIO_PORTC_BASE         0x1e5300u

/* Page 0x1E5400 — GPIO Port D / USB IO bank (2 regs) */
#define AC632N_MMIO_PORTD_BASE         0x1e5400u
#define AC632N_MMIO_PORTD_PD           0x1e5414u

/* Page 0x1E5600 — IOMAP / Pinmux & wakeup routing (2 regs) */
#define AC632N_MMIO_IOMAP_CON5         0x1e5614u
#define AC632N_MMIO_IOMAP_OUT_BASE     0x1e5650u

/* Page 0x1E8400 — census entry (immediate constant 2,000,000 in PPG path) */
#define AC632N_MMIO_CENSUS_1E8480      0x1e8480u

/* -------------------------------------------------------------------------
 * 5. CPU Core / Cache / SFC / IRQ — HS_BASE 0x1F0000 (32-bit: 5 addresses)
 * ------------------------------------------------------------------------- */

/* Page 0x1F0200 — Serial Flash Controller (SFC) & Cache (4 regs) */
#define AC632N_MMIO_SFC_BASE           0x1f0200u
#define AC632N_MMIO_SFC_BAUD           0x1f0204u
#define AC632N_MMIO_SFC_ENC_CON        0x1f0214u
#define AC632N_MMIO_SFC_ENC_KEY        0x1f021cu

/* Page 0x1F2100 — q32s Core / BT Interrupt Controller (1 reg) */
#define AC632N_MMIO_CORE_IRQ_BASE      0x1f2100u

/* -------------------------------------------------------------------------
 * Typed Peripheral Register-Block Structs
 * ------------------------------------------------------------------------- */

typedef struct ac632n_clock_regs {
    uint32_t pwr_con;   /* +0x00 */
    uint32_t reserved0; /* +0x04 */
    uint32_t clk_con0;  /* +0x08 */
    uint32_t clk_con1;  /* +0x0C */
    uint32_t clk_con2;  /* +0x10 */
} ac632n_clock_regs_t;

typedef struct ac632n_timer_regs {
    uint32_t con; /* +0x00: control / enable / pending */
    uint32_t cnt; /* +0x04: counter */
    uint32_t prd; /* +0x08: period */
    uint32_t pwm; /* +0x0C: PWM compare */
} ac632n_timer_regs_t;

typedef struct ac632n_adc_regs {
    uint32_t con; /* +0x00: ADC control */
    uint32_t res; /* +0x04: conversion result */
} ac632n_adc_regs_t;

typedef struct ac632n_crc_regs {
    uint32_t fifo; /* +0x00: byte feed FIFO */
    uint32_t reg;  /* +0x04: CRC16 seed / result register */
} ac632n_crc_regs_t;

typedef struct ac632n_rand_regs {
    uint32_t r64l; /* +0x00: random word low */
    uint32_t r64h; /* +0x04: random word high */
} ac632n_rand_regs_t;

typedef struct ac632n_p33_bridge_regs {
    uint32_t con0; /* +0x00 */
    uint32_t con1; /* +0x04 */
} ac632n_p33_bridge_regs_t;

typedef struct ac632n_gpio_regs {
    uint32_t out;  /* +0x00 */
    uint32_t in;   /* +0x04 */
    uint32_t dir;  /* +0x08: 1 = input, 0 = output */
    uint32_t die;  /* +0x0C: digital input enable */
    uint32_t pu;   /* +0x10: pull-up enable */
    uint32_t pd;   /* +0x14: pull-down enable */
    uint32_t hd0;  /* +0x18: drive strength 0 */
    uint32_t hd;   /* +0x1C: drive strength 1 */
    uint32_t dieh; /* +0x20: digital input high-threshold */
} ac632n_gpio_regs_t;

typedef struct ac632n_sfc_regs {
    uint32_t con;      /* +0x00 */
    uint32_t baud;     /* +0x04 */
    uint32_t code;     /* +0x08 */
    uint32_t base_adr; /* +0x0C */
    uint32_t qucnt;    /* +0x10 */
    uint32_t enc_con;  /* +0x14 */
    uint32_t enc_key;  /* +0x18 */
    uint32_t enc_adr;  /* +0x1C */
} ac632n_sfc_regs_t;

_Static_assert(sizeof(ac632n_clock_regs_t) == 20u, "ac632n_clock_regs_t size mismatch");
_Static_assert(offsetof(ac632n_clock_regs_t, clk_con2) == 0x10u, "clk_con2 offset mismatch");
_Static_assert(sizeof(ac632n_timer_regs_t) == 16u, "ac632n_timer_regs_t size mismatch");
_Static_assert(offsetof(ac632n_timer_regs_t, prd) == 0x08u, "timer prd offset mismatch");
_Static_assert(sizeof(ac632n_adc_regs_t) == 8u, "ac632n_adc_regs_t size mismatch");
_Static_assert(sizeof(ac632n_crc_regs_t) == 8u, "ac632n_crc_regs_t size mismatch");
_Static_assert(sizeof(ac632n_gpio_regs_t) == 36u, "ac632n_gpio_regs_t size mismatch");
_Static_assert(offsetof(ac632n_gpio_regs_t, dir) == 0x08u, "gpio dir offset mismatch");
_Static_assert(offsetof(ac632n_gpio_regs_t, die) == 0x0Cu, "gpio die offset mismatch");
_Static_assert(offsetof(ac632n_gpio_regs_t, pd) == 0x14u, "gpio pd offset mismatch");
_Static_assert(sizeof(ac632n_sfc_regs_t) == 32u, "ac632n_sfc_regs_t size mismatch");
_Static_assert(offsetof(ac632n_sfc_regs_t, enc_con) == 0x14u, "sfc enc_con offset mismatch");

/* Typed peripheral pointers (target hardware or TK5_HOST_TEST mock pointer) */
#define AC632N_CLOCK       AC632N_MMIO_PTR(ac632n_clock_regs_t,      AC632N_MMIO_CLOCK_BASE)
#define AC632N_TIMER0      AC632N_MMIO_PTR(ac632n_timer_regs_t,      AC632N_MMIO_TIMER0_BASE)
#define AC632N_TIMER1      AC632N_MMIO_PTR(ac632n_timer_regs_t,      AC632N_MMIO_TIMER1_BASE)
#define AC632N_ADC         AC632N_MMIO_PTR(ac632n_adc_regs_t,        AC632N_MMIO_ADC_BASE)
#define AC632N_CRC         AC632N_MMIO_PTR(ac632n_crc_regs_t,        AC632N_MMIO_CRC_BASE)
#define AC632N_RAND        AC632N_MMIO_PTR(ac632n_rand_regs_t,       AC632N_MMIO_RAND_BASE)
#define AC632N_P33_BRIDGE  AC632N_MMIO_PTR(ac632n_p33_bridge_regs_t, AC632N_MMIO_P33_BRIDGE_CON0)
#define AC632N_PORTA       AC632N_MMIO_PTR(ac632n_gpio_regs_t,       AC632N_MMIO_PORTA_BASE)
#define AC632N_PORTB       AC632N_MMIO_PTR(ac632n_gpio_regs_t,       AC632N_MMIO_PORTB_BASE)
#define AC632N_PORTC       AC632N_MMIO_PTR(ac632n_gpio_regs_t,       AC632N_MMIO_PORTC_BASE)
#define AC632N_PORTD       AC632N_MMIO_PTR(ac632n_gpio_regs_t,       AC632N_MMIO_PORTD_BASE)
#define AC632N_SFC         AC632N_MMIO_PTR(ac632n_sfc_regs_t,        AC632N_MMIO_SFC_BASE)

#ifdef __cplusplus
}
#endif

#endif /* TK5_AC632N_MMIO_H */
