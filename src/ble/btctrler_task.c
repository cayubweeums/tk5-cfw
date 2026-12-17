/* TK5 BT controller task lifecycle, H4 HCI shim, RF power/freq-offset syscfg,
 * and LRC sleep-clock drift compensation.
 *
 * Dissolves Groups C & D (9 gates, 205 insns) of asm/reloc/30_text2_tu00.S:
 *   Group C: fn_01e3c8a8, fn_01e3c8ec, fn_01e3c916 (+ tk5_pwr_rom_locked_byte_feed),
 *            fn_01e3c95a
 *   Group D: fn_01e3ca28, fn_01e3ca48, fn_01e3ca9c, fn_01e3cae6,
 *            fn_01e3cb0a (+ tk5_algo_pack_cb0a)
 *
 * Note: emb_01e3c9f0 (40 B H4_Controller vtable) is unguarded in 30_text2_tu00.S,
 * so it remains extern here while 30_text2_tu00.S stays in manifest.json.
 */

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

#include "ac632n/mmio.h"
#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

/* External rodata / embedded vtable */
extern const char ro_01e378b4[];   /* "btctrler" */
extern const uint8_t emb_01e3c9f0[];

/* External C / asm callees */
extern void     fn_0200587e(void);
extern uint32_t fn_0200588e(void);
extern void     fn_020058a2(uint32_t us);
extern uint16_t fn_01e01e62(const void *buf, uint32_t len);
extern void    *fn_01e32b3a(uint32_t size);
extern void     fn_01e32b90(void *ptr);
extern int32_t  fn_01e34224(void (*entry)(void *), void *arg, const char *name);
extern void     fn_01e3426a(const char *name);
extern int32_t  fn_01e35320(uint32_t id, const void *buf, uint32_t len);
extern uint32_t fn_01e35848(uint32_t id);
extern void     fn_01e3caf6(void);
extern void     fn_01e3cc78(void *arg);

/* Softfloat & dual-reg uint64 helpers (src/power/fuel_lut.c; no libgcc!) */
extern uint64_t fn_01e2b926(uint32_t a, uint32_t b, uint32_t c, uint32_t d);
extern uint64_t fn_01e2baae(uint32_t n_lo, uint32_t n_hi, uint32_t d_lo, uint32_t d_hi);
extern uint32_t fn_01e2b602(uint32_t d);
extern uint32_t fn_01e2bd84(uint32_t d);
extern uint32_t fn_01e2ad0c(uint32_t a, uint32_t b);
extern uint32_t fn_01e2baa6(uint32_t a, uint32_t b);
extern int32_t  fn_01e2b57c(uint32_t f);

/* =========================================================================
 * Group C: BT RF power-down, freq-offset syscfg, and LRC drift compensation
 * ========================================================================= */

/* sub_01e3c8a8 (30_text2_tu00.S:3175) — bt_rf_power_off */
void fn_01e3c8a8(void)
{
    if (g_ram_1148[9] == 0u) {
        return;
    }
    g_ram_1148[9] = 0u;

    volatile uint32_t *pwr = AC632N_MMIO_PTR(uint32_t, AC632N_MMIO_CORE_IRQ_BASE);
    volatile uint32_t *clk = AC632N_MMIO_PTR(uint32_t, AC632N_MMIO_CLOCK_CON2);

    *pwr &= ~0x1Fu;
    fn_020058a2(1000u);
    *pwr = 0u;
    fn_020058a2(1000u);
    *clk |= 0xC000u;
    fn_020058a2(1000u);
}

/* sub_01e3c8ec (30_text2_tu00.S:3203) — bt_freq_offset_is_calibrated */
uint32_t fn_01e3c8ec(void)
{
    if (fn_01e35848(110u) == 0u) {
        return 0u;
    }
    return g_ram_1148[12];
}

/* tk5_pwr_rom_locked_byte_feed / fn_01e3c916 (30_text2_tu00.S:3237) — bt_freq_offset_save */
void fn_01e3c916(void)
{
    if (g_ram_1148[12] != 0u) {
        return;
    }

    int32_t val = *(const int16_t *)(const void *)(g_ram_1148 + 10);
    uint32_t buf_w[2];
    uint16_t *buf = (uint16_t *)(void *)buf_w;

    buf[1] = (uint16_t)(uint32_t)val;
    buf[2] = (uint16_t)((uint32_t)val >> 16);
    buf[0] = fn_01e01e62(&buf[1], 4u);
    (void)fn_01e35320(110u, buf, 6u);
}
void tk5_pwr_rom_locked_byte_feed(void) __attribute__((alias("fn_01e3c916")));

/* sub_01e3c95a (30_text2_tu00.S:3277) — bt_lrc_clock_compensate */
uint32_t fn_01e3c95a(uint32_t us)
{
    int32_t adj = 0;

    if (g_ram_7020[71] == 0u && g_ram_3ab0[20] != 0u) {
        uint32_t r5 = *(const uint32_t *)(const void *)(g_ram_3ab0 + 24);
        uint64_t prod = fn_01e2b926(r5, 0u, us, 0u);
        uint64_t quot = fn_01e2baae((uint32_t)prod, (uint32_t)(prod >> 32), 32000000u, 0u);
        uint32_t r1_clk = *(const uint32_t *)(const void *)(g_ram_3ab0 + 32);
        uint32_t diff = (1000000000u / r1_clk) - (1000000000u / r5);
        int32_t scaled = (int32_t)((uint32_t)quot * diff) / 1000;

        uint32_t f_scaled = fn_01e2b602((uint32_t)scaled);
        uint32_t f_us = fn_01e2bd84(us / 12500u);
        /* 0xC0200000 = -2.5f */
        uint32_t f_sub = fn_01e2ad0c(f_us, 0xC0200000u);
        adj = fn_01e2b57c(fn_01e2baa6(f_scaled, f_sub));
    }

    uint32_t fine = (*AC632N_MMIO_PTR(uint32_t, AC632N_MMIO_RF_REG_FC6C)) & 2047u;
    return (uint32_t)adj + us + (fine / 12u);
}

/* =========================================================================
 * Group D: btctrler task lifecycle, H4 HCI shim, and variadic taskq poster
 * ========================================================================= */

/* sub_01e3ca28 (30_text2_tu00.S:3356) — btctrler_task_init */
void fn_01e3ca28(void)
{
    *(const void **)(void *)g_ram_4e70 = emb_01e3c9f0;
    (void)fn_01e34224(fn_01e3cc78, NULL, ro_01e378b4);
}

/* sub_01e3ca48 (30_text2_tu00.S:3370) — btctrler_wait_ready */
uint32_t fn_01e3ca48(void)
{
    void *sem = fn_01e32b3a(80u);
    if (sem == NULL) {
        fn_0200587e();
    }
    rom_os_sem_create(sem, 0);

    int msg = (int)(uintptr_t)sem;
    if (rom_os_taskq_post_type(ro_01e378b4, 4194316, 1, &msg) != 0) {
        fn_01e32b90((void *)(uintptr_t)(uint32_t)msg);
        return 0u;
    }

    rom_os_sem_pend((void *)(uintptr_t)(uint32_t)msg, 0);
    fn_01e32b90((void *)(uintptr_t)(uint32_t)msg);
    return 1u;
}

/* sub_01e3ca9c (30_text2_tu00.S:3411) — btctrler_task_close */
void fn_01e3ca9c(void)
{
    void *sem = fn_01e32b3a(80u);
    if (sem == NULL) {
        fn_0200587e();
    }
    rom_os_sem_create(sem, 0);

    int msg = (int)(uintptr_t)sem;
    rom_os_taskq_post_type(ro_01e378b4, 4194317, 1, &msg);
    rom_os_sem_pend((void *)(uintptr_t)(uint32_t)msg, 0);
    fn_01e32b90((void *)(uintptr_t)(uint32_t)msg);
    fn_01e3426a(ro_01e378b4);
}

/* sub_01e3cae6 (30_text2_tu00.S:3445) — H4 ACL packet send shim */
void fn_01e3cae6(void *pkt, uint32_t len)
{
    typedef void (*hci_send_fn_t)(uint32_t type, void *pkt, uint32_t len);
    hci_send_fn_t cb = *(const hci_send_fn_t *)(const void *)g_ram_4e74;
    cb(2u, pkt, len);
}

/* tk5_algo_pack_cb0a / fn_01e3cb0a (30_text2_tu00.S:3474) — variadic btctrler taskq post */
void fn_01e3cb0a(int type, int argc, ...)
{
    int argv[16];
    if ((uint32_t)argc >= 16u) {
        fn_0200587e();
    }

    va_list ap;
    va_start(ap, argc);
    for (int i = 0; i < argc; i++) {
        argv[i] = va_arg(ap, int);
    }
    va_end(ap);

    while (rom_os_taskq_post_type(ro_01e378b4, type, argc, argv) == 21) {
        fn_01e3caf6();
        uint32_t icfg_val;
        __asm__ volatile("%0 = icfg" : "=r"(icfg_val));
        if ((icfg_val & 0xFFu) != 0u) {
            return;
        }
        if (fn_0200588e() != 0u) {
            return;
        }
        rom_os_time_dly(2u);
    }

    g_ram_4e6c[0] = 0u;
}
void tk5_algo_pack_cb0a(int type, int argc, ...) __attribute__((alias("fn_01e3cb0a")));

#else
typedef int tk5_btctrler_task_host_stub_t;
#endif /* !TK5_HOST_TEST */
