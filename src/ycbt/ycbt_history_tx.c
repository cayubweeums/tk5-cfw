/*
 * TK5-CFW Phase 3 — TU00 Slice S10 (0x01e0e9c0..0x01e0fa8e, 36 gates).
 *
 * Covers:
 *   - Live BP / HR / SpO2 / HRV / temp measurement callbacks & packet emitters
 *     (fn_01e0e9c0, fn_01e0eb1c, fn_01e0ec04, fn_01e0ef18+C35 fn_01e0ef96,
 *      fn_01e0f402+C37 fn_01e0f516)
 *   - Power teardown / deep-sleep hardware quiesce / factory-reset triggers
 *     (fn_01e0eadc, fn_01e0ed18, fn_01e0ed46, fn_01e0ed5c, fn_01e0ed78 [2x csync],
 *      fn_01e0ee86+C33 fn_01e0eece, fn_01e0eed4+C34 fn_01e0ef0e,
 *      fn_01e0efd4, fn_01e0f3b8+C36 fn_01e0f3f8)
 *   - Production self-test state machine & live sport/step streaming
 *     (fn_01e0f02e, fn_01e0f052, fn_01e0f064, fn_01e0f0d2, fn_01e0f390,
 *      fn_01e0f542, fn_01e0f582+C38 fn_01e0f59e, fn_01e0f5b0, fn_01e0f61e,
 *      fn_01e0f680, fn_01e0f7a8, fn_01e0f8b0, fn_01e0f9ba, fn_01e0f9c2,
 *      fn_01e0fa04)
 *   - History sync chunk builder & packetizer (fn_01e0fa8e)
 *
 * Already-replaced gates in this address span (defined in src/power/fuel_lut.c
 * or src/ycbt/frame.c) are intentionally omitted: fn_01e0eab6, fn_01e0ed06,
 * fn_01e0ed6e, fn_01e0f01c, fn_01e0f068, fn_01e0f07c, fn_01e0f536, fn_01e0f898,
 * fn_01e0f8a8.
 */

#include <stddef.h>
#include <stdint.h>

#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"
#include "tk5/sensors.h"

#ifndef TK5_HOST_TEST

/* --------------------------------------------------------------------------
 * External firmware functions
 * -------------------------------------------------------------------------- */
extern void     fn_01e00e0a(uint32_t handle);
extern void     fn_01e00e44(uint32_t ms);
extern void     fn_01e03886(const char *fmt, ...);
extern void     fn_01e03d44(void *dt8_out, uint32_t epoch);
extern uint32_t fn_01e03e6c(void);
extern uint32_t fn_01e04076(void);
extern void     fn_01e041a0(const char *fmt, ...);
extern uint32_t fn_01e0443a(void);
extern int32_t  fn_01e04446(void *buf, uint32_t id, uint32_t len);
extern void     fn_01e04a14(void);
extern void     fn_01e04d88(void);
extern void     fn_01e057ee(const void *cfg16);
extern void     fn_01e0591a(void);
extern void     fn_01e059b0(uint32_t handle);
extern uint32_t fn_01e05ae4(void);
extern void     fn_01e05af2(void);
extern void     fn_01e05d08(uint32_t mode);
extern void     fn_01e05d50(void);
extern void     fn_01e05dfa(void);
extern void     fn_01e05e9e(void);
extern void     fn_01e0678a(void *out_state);
extern void     fn_01e068dc(uint32_t id, uint32_t en);
extern void     fn_01e069b4(uint32_t arg);
extern void     fn_01e06ed0(uint32_t handle);
extern void     fn_01e07fe0(void *slot, const void *name, uint32_t a2,
                            uint32_t period_ms, uint32_t a4, void (*cb)(void));
extern uint32_t fn_01e0929e(uint32_t arg);
extern uint32_t fn_01e092e4(void);
extern uint32_t fn_01e092f0(const void *buf, uint32_t len, const void *seed_ptr);
extern void     fn_01e09324(void *pkt, uint32_t len);
extern void     fn_01e093d4(void *pkt, uint32_t len);
extern void     fn_01e09808(uint32_t a0, uint32_t a1);
extern void     fn_01e09bd0(void);
extern uint32_t fn_01e09d0a(void);
extern void     fn_01e09d0c(void *out12);
extern void     fn_01e09d3c(void *pkt, uint32_t len);
extern void     fn_01e09e92(uint32_t a0, uint32_t a1);
extern void     fn_01e0a578(uint32_t mask);
extern void     fn_01e0a6f2(uint32_t a0, uint32_t hr, uint32_t ts);
extern void     fn_01e0a8ca(uint32_t a0, uint32_t sbp, uint32_t dbp,
                            uint32_t hr, uint32_t ts);
extern void     fn_01e0a9f0(const void *rec);
extern void     fn_01e0ab6e(const void *rec);
extern void     fn_01e0b20c(void);
extern void     fn_01e0c3ba(uint32_t evt, const void *data, uint32_t len);
extern void     fn_01e0cbfa(void);
extern void     fn_01e0e5ee(void (*cb)(uint32_t), uint32_t ms);
extern void     fn_01e0e62a(void);
extern void     fn_01e0e644(void);
extern void     fn_01e0e6b2(void);
extern void     fn_01e0e70c(void);
extern void     fn_01e0e760(void);
extern void     fn_01e0e774(void);
extern void     fn_01e0e93e(uint32_t kind, uint32_t status);
extern void     fn_01e0e9a2(void *pkt, uint32_t len);
extern uint32_t fn_01e0eab6(void);
extern void     fn_01e0ed06(uint32_t bit);
extern void     fn_01e0f01c(uint32_t mask);
extern void     fn_01e0f068(uint32_t mask);
extern void     fn_01e0f07c(const uint8_t *type2, const uint8_t *payload,
                            uint32_t payload_len);
extern uint32_t fn_01e0f536(void);
extern void     fn_01e0f898(uint32_t v, uint8_t *dst);
extern void     fn_01e0f8a8(uint32_t v, uint8_t *dst);
extern void     fn_01e10226(void);
extern void     fn_01e10228(void);
extern uint32_t fn_01e2a982(int32_t x);
extern int32_t  fn_01e2b57c(uint32_t f);
extern uint32_t fn_01e2b602(int32_t x);
extern uint32_t fn_01e2baa6(uint32_t a, uint32_t b);
extern uint32_t fn_01e2bd22(uint32_t f);
extern void     fn_01e32590(uint32_t id);
extern void    *fn_01e32b3a(uint32_t size);
extern void     fn_01e32b90(void *ptr);
extern void     fn_01e343c0(uint32_t fh, void *buf, uint32_t len);
extern void     fn_01e343fe(uint32_t fh, uint32_t off, uint32_t whence);
extern uint32_t fn_020056a0(void);
extern void     fn_02005860(void);
extern void     fn_0200587e(void);
extern void     fn_02006216(void);
extern void     fn_0200624e(uint32_t arg);

/* --------------------------------------------------------------------------
 * External rodata symbols
 * -------------------------------------------------------------------------- */
extern const char    ro_01e375bd[];
extern const char    ro_01e375d5[];
extern const char    ro_01e375e5[];
extern const char    ro_01e375fa[];
extern const char    ro_01e3760a[];
extern const char    ro_01e37626[];
extern const char    ro_01e37636[];
extern const char    ro_01e37651[];
extern const char    ro_01e37656[];
extern const char    ro_01e3765b[];
extern const uint8_t ro_01e3880c[];
extern const uint8_t ro_01e38c2c[];

/* Forward declarations for internal refs */
void fn_01e0ee86(void);
void fn_01e0f390(uint32_t ticks);
void fn_01e0f542(void);

/* --------------------------------------------------------------------------
 * fn_01e0e9c0: live BP measurement poll callback
 * -------------------------------------------------------------------------- */
void fn_01e0e9c0(void)
{
    uint32_t st_w[13];
    uint8_t *st = (uint8_t *)(void *)st_w;
    fn_01e0678a(st);

    uint8_t *c0 = g_ram_32c0;
    if (c0[3] >= 2u && (st[8] != c0[0] || st[9] != c0[1])) {
        if (fn_01e03e6c() != 5u) {
            c0[2] = (uint8_t)(c0[2] + 1u);
            c0[0] = st[8];
            c0[1] = st[9];
            c0[4] = 0u;
        }
    }

    uint32_t state;
    if (c0[2] > 2u) {
        state = 4u;
        st_w[0] = 4u;
    } else if (fn_01e03e6c() == 5u) {
        c0[3] = 1u;
        state = 5u;
        st_w[0] = 5u;
    } else {
        state = st_w[0];
    }

    if (state == 5u) {
        uint8_t rem = (uint8_t)(c0[3] - 1u);
        c0[3] = rem;
        if (rem == 0u) {
            fn_01e0e93e(1u, 2u);
            fn_01e0e6b2();
        }
    } else if (state == 4u) {
        uint8_t rem = (uint8_t)(c0[3] - 1u);
        c0[3] = rem;
        if (rem == 0u) {
            fn_01e0a8ca(0u, (uint32_t)c0[0], (uint32_t)c0[1],
                        (uint32_t)st[4], 0u);
            fn_01e0e93e(1u, 1u);
            fn_01e0e6b2();
        }
    }

    if (c0[0] >= 40u && c0[4] <= 2u) {
        c0[4] = (uint8_t)(c0[4] + 1u);
        uint8_t *pkt = (uint8_t *)fn_01e32b3a(20u);
        if (pkt != NULL) {
            rom_memset(pkt, 0, 20u);
            pkt[0] = 6u;
            pkt[1] = 3u;
            pkt[2] = 20u;
            pkt[3] = 0u;
            pkt[4] = c0[0];
            pkt[5] = c0[1];
            pkt[6] = st[4];
            fn_01e09324(pkt, 20u);
            fn_01e0e9a2(pkt, 20u);
        }
    }
}

/* --------------------------------------------------------------------------
 * fn_01e0eadc: delayed reboot countdown tick
 * -------------------------------------------------------------------------- */
void fn_01e0eadc(void)
{
    uint16_t *cnt_p = (uint16_t *)(void *)(g_ram_3cb0 + 66u);
    uint16_t prev = *cnt_p;
    *cnt_p = (uint16_t)(prev + 1u);
    if (prev == 65535u) {
        return;
    }
    if (prev == 0u) {
        uint32_t v = fn_01e0eab6();
        fn_01e041a0(ro_01e375bd, v);
        g_ram_38b0[452] = 0u;
        return;
    }
    fn_0200587e();
}

/* --------------------------------------------------------------------------
 * fn_01e0eb1c: live HR measurement poll callback
 * -------------------------------------------------------------------------- */
void fn_01e0eb1c(void)
{
    uint32_t st_w[13];
    uint8_t *st = (uint8_t *)(void *)st_w;
    fn_01e0678a(st);

    uint8_t *s38 = g_ram_38b0;
    uint8_t hr;
    if (s38[417] >= 2u) {
        if (st[4] == s38[416]) {
            hr = st[4];
        } else {
            if (!tk5_charge_wear_failed(fn_01e03e6c())) {
                s38[416] = st[4];
                s38[418] = 0u;
            }
            hr = s38[416];
        }
    } else {
        hr = s38[416];
    }

    if (tk5_live_hr_ready_to_tx(hr, s38[418])) {
        s38[418] = (uint8_t)(s38[418] + 1u);
        uint8_t *pkt = (uint8_t *)fn_01e32b3a(TK5_LIVE_LEN_HR);
        if (pkt != NULL) {
            rom_memset(pkt, 0, TK5_LIVE_LEN_HR);
            (void)tk5_live_hdr_fill(pkt, TK5_LIVE_LEN_HR, 1u, TK5_LIVE_LEN_HR);
            pkt[4] = s38[416];
            fn_01e09324(pkt, TK5_LIVE_LEN_HR);
            fn_01e0e9a2(pkt, TK5_LIVE_LEN_HR);
        }
    }

    if (st_w[0] == 4u) {
        uint8_t rem = (uint8_t)(s38[417] - 1u);
        s38[417] = rem;
        if (rem == 0u) {
            fn_01e0a6f2(0u, (uint32_t)s38[416], 0u);
            fn_01e0e93e(0u, 1u);
            fn_01e0e62a();
        }
    } else if (tk5_charge_wear_failed(fn_01e03e6c())) {
        st_w[0] = 5u;
        s38[417] = 0u;
        fn_01e0e93e(0u, 2u);
        fn_01e0e62a();
        return;
    }

    if (st_w[0] == 5u) {
        uint8_t rem = (uint8_t)(s38[417] - 1u);
        s38[417] = rem;
        if (rem == 0u) {
            fn_01e0e93e(0u, 2u);
            fn_01e0e62a();
        }
    }
}

/* --------------------------------------------------------------------------
 * fn_01e0ec04: live HRV measurement poll callback
 * -------------------------------------------------------------------------- */
void fn_01e0ec04(void)
{
    uint32_t st_w[13];
    uint8_t *st = (uint8_t *)(void *)st_w;
    fn_01e0678a(st);

    uint8_t *c5 = g_ram_32c5;
    uint8_t hrv;
    if (c5[2] >= 2u) {
        if (st[20] == c5[1]) {
            hrv = st[20];
        } else {
            if (fn_01e03e6c() != 5u) {
                c5[1] = st[20];
                c5[3] = 0u;
            }
            hrv = c5[1];
        }
    } else {
        hrv = c5[1];
    }

    if (hrv >= 6u && c5[3] <= 2u) {
        c5[3] = (uint8_t)(c5[3] + 1u);
        uint8_t *pkt = (uint8_t *)fn_01e32b3a(20u);
        if (pkt != NULL) {
            rom_memset(pkt, 0, 20u);
            pkt[0] = 6u;
            pkt[1] = 3u;
            pkt[2] = 20u;
            pkt[3] = 0u;
            pkt[7] = c5[1];
            fn_01e09324(pkt, 20u);
            fn_01e0e9a2(pkt, 20u);
        }
    }

    if (st_w[0] == 4u) {
        uint8_t rem = (uint8_t)(c5[2] - 1u);
        c5[2] = rem;
        if (rem == 0u) {
            uint8_t val = c5[1];
            if (val != 0u) {
                uint32_t rec_w[5];
                uint8_t *rec = (uint8_t *)(void *)rec_w;
                rom_memset(rec, 0, 20u);
                *(uint16_t *)(void *)(rec + 4u) =
                    (uint16_t)*(uint32_t *)(void *)(g_ram_253c + 552u);
                rec[11] = val;
                rec[14] = 15u;
                *(uint32_t *)(void *)(rec + 0u) = fn_01e04076();
                fn_01e03886(ro_01e375d5, (uint32_t)val);
                fn_01e0a9f0(rec);
            }
            fn_01e0e93e(10u, 1u);
            fn_01e0e70c();
        }
    } else if (fn_01e03e6c() == 5u) {
        st_w[0] = 5u;
        c5[2] = 0u;
        fn_01e0e93e(10u, 2u);
        fn_01e0e70c();
        return;
    }

    if (st_w[0] == 5u) {
        uint8_t rem = (uint8_t)(c5[2] - 1u);
        c5[2] = rem;
        if (rem == 0u) {
            fn_01e0e93e(10u, 2u);
            fn_01e0e70c();
        }
    }
}

/* --------------------------------------------------------------------------
 * fn_01e0ed18 / fn_01e0ed46 / fn_01e0ed5c: BLE advertising / test toggle
 * -------------------------------------------------------------------------- */
void fn_01e0ed18(uint32_t enable)
{
    uint32_t h = *(uint32_t *)(void *)g_ram_08b0;
    if (enable != 0u) {
        fn_01e09808(h, 1024u);
    } else {
        fn_01e09e92(h, 1024u);
    }
    uint32_t bit = (*(uint32_t *)(void *)(g_ram_29d8 + 56u) >> 4) & 1u;
    fn_01e0ed06(bit);
}

void fn_01e0ed46(void)
{
    fn_01e0b20c();
    fn_01e0ed18(0u);
    g_ram_32cc[0] = 0u;
}

void fn_01e0ed5c(void)
{
    if (*(uint32_t *)(void *)(g_ram_4240 + 96u) != 2u) {
        fn_01e0ed46();
    }
}

/* --------------------------------------------------------------------------
 * fn_01e0ed78: peripheral & power-domain quiesce before power-off (2x csync)
 * -------------------------------------------------------------------------- */
void fn_01e0ed78(void)
{
    fn_02005860();
    __asm__ volatile("csync" ::: "memory");

    uint8_t *s70 = g_ram_7020;
    void (*cb)(void) = *(void (**)(void))(void *)(s70 + 832u);
    if (cb != NULL) {
        cb();
    }

    volatile uint8_t *p1a1845 = (volatile uint8_t *)(uintptr_t)0x001a1845u;
    *p1a1845 = (uint8_t)(*p1a1845 | 7u);

    volatile uint8_t *p1a1815 = (volatile uint8_t *)(uintptr_t)0x001a1815u;
    p1a1815[5] = (uint8_t)(p1a1815[5] & (uint8_t)~1u);

    volatile uint8_t *p1a1891 = (volatile uint8_t *)(uintptr_t)0x001a1891u;
    p1a1891[16] = (uint8_t)(p1a1891[16] & (uint8_t)~1u);
    p1a1891[17] = (uint8_t)(p1a1891[17] & 252u);
    p1a1815[0]  = (uint8_t)(p1a1815[0] | 32u);
    p1a1891[3]  = (uint8_t)(p1a1891[3] & 225u);
    p1a1891[3]  = (uint8_t)(p1a1891[3] & (uint8_t)~1u);
    p1a1891[3]  = (uint8_t)(p1a1891[3] & (uint8_t)~32u);
    p1a1891[0]  = (uint8_t)(p1a1891[0] & (uint8_t)~8u);

    volatile uint32_t *clk = (volatile uint32_t *)(uintptr_t)0x001e000cu;
    clk[0] |= 1u;
    clk[1] = (clk[1] & 0xfffff8ffu) | 0x00000300u;
    __asm__ volatile("csync" ::: "memory");

    *(volatile uint32_t *)(uintptr_t)0x001e3100u = 0u;
    *(volatile uint32_t *)(uintptr_t)0x001e1800u = 0u;
    *(volatile uint32_t *)(uintptr_t)0x001e5a00u = 0u;

    volatile uint32_t *p4700 = (volatile uint32_t *)(uintptr_t)0x001e4700u;
    p4700[0] = 0u;
    p4700[1] = 0u;

    volatile uint32_t *p5700 = (volatile uint32_t *)(uintptr_t)0x001e5700u;
    for (uint32_t i = 0u; i < 57u; i++) {
        p5700[i] = 0u;
    }

    volatile uint32_t *p5600 = (volatile uint32_t *)(uintptr_t)0x001e5600u;
    for (uint32_t i = 0u; i < 30u; i++) {
        p5600[i] = 0u;
    }

    *(volatile uint32_t *)(uintptr_t)0x001e1c00u = 0u;
    *(volatile uint32_t *)(uintptr_t)0x001e1d00u = 0u;
    *(volatile uint32_t *)(uintptr_t)0x001e1e00u = 0u;
    *(volatile uint32_t *)(uintptr_t)0x001e2400u = 0u;
    *(volatile uint32_t *)(uintptr_t)0x001e5500u = 0u;

    p1a1891[5]  = (uint8_t)((p1a1891[5] & 248u) | 6u);
    p1a1891[10] = (uint8_t)((p1a1891[10] & 240u) | 9u);
    p1a1891[11] = (uint8_t)((p1a1891[11] & 240u) | 9u);
    p1a1891[4]  = (uint8_t)((p1a1891[4] & 199u) | ((s70[812] << 3) & 56u));
}

/* --------------------------------------------------------------------------
 * fn_01e0ee86 / tk5_pwr_teardown (+ C33 fn_01e0eece): final power-off halt
 * -------------------------------------------------------------------------- */
void fn_01e0ee86(void)
{
    uint8_t *s70 = g_ram_7020;
    volatile uint8_t *pmu = (volatile uint8_t *)(uintptr_t)0x001a0fb1u;

    g_ram_3344[0] = 0u;
    pmu[0]  = s70[55];
    pmu[1]  = 0u;
    pmu[19] = 0u;
    if (s70[64] != 0u) {
        pmu[19] = 1u;
    }
    if (pmu[19] != 0u || pmu[1] != 0u) {
        pmu[1] = 1u;
    }
    (void)pmu[0];
    (void)pmu[1];
    (void)pmu[1];
    if (pmu[19] != 0u) {
        fn_02006216();
        for (;;) {
        }
    }
    fn_0200624e((uint32_t)pmu[0]);
    for (;;) {
    }
}
void tk5_pwr_teardown(void) __attribute__((alias("fn_01e0ee86")));

void fn_01e0eece(void) {}

/* --------------------------------------------------------------------------
 * fn_01e0eed4 (+ C34 fn_01e0ef0e): ship-mode shutdown countdown tick
 * -------------------------------------------------------------------------- */
void fn_01e0eed4(void)
{
    uint16_t *cnt_p = (uint16_t *)(void *)(g_ram_3cb0 + 66u);
    uint16_t prev = *cnt_p;
    *cnt_p = (uint16_t)(prev + 1u);
    if (prev == 65535u) {
        return;
    }
    if (prev != 0u) {
        fn_01e05d08(1u);
        fn_01e0ee86();
        for (;;) {
        }
    }
    uint32_t v = fn_01e0eab6();
    fn_01e041a0(ro_01e375e5, v);
    g_ram_38b0[452] = 0u;
}

void fn_01e0ef0e(void) {}

/* --------------------------------------------------------------------------
 * fn_01e0ef18 (+ C35 fn_01e0ef96): live body-composition / temp poll callback
 * -------------------------------------------------------------------------- */
void fn_01e0ef18(void)
{
    uint32_t st_w[13];
    uint8_t *st = (uint8_t *)(void *)st_w;
    fn_01e0678a(st);

    if (fn_01e03e6c() == 5u) {
        st_w[0] = 5u;
        fn_01e0591a();
        fn_01e0b20c();
        fn_01e0e93e(12u, 2u);
        return;
    }

    uint32_t state = st_w[0];
    if (state - 3u < 2u) {
        uint8_t *d0 = g_ram_32d0;
        uint8_t v0 = st[32];
        uint8_t v1 = st[33];
        if (v1 != d0[1] || v0 != d0[0]) {
            /* Absorbed C35 fn_01e0ef96 */
            d0[0] = v0;
            d0[1] = v1;
            uint8_t *pkt = (uint8_t *)fn_01e32b3a(28u);
            if (pkt != NULL) {
                rom_memset(pkt, 0, 28u);
                pkt[0] = 6u;
                pkt[1] = 16u;
                pkt[2] = 28u;
                pkt[3] = 0u;
                pkt[8] = d0[0];
                pkt[9] = d0[1];
                fn_01e09324(pkt, 28u);
                fn_01e0e9a2(pkt, 28u);
            }
            return;
        }
        if (state == 4u) {
            uint32_t rec_w[7];
            uint8_t *rec = (uint8_t *)(void *)rec_w;
            rom_memset(rec, 0, 28u);
            rec[8] = v0;
            rec[9] = v1;
            fn_01e0ab6e(rec);
            fn_01e0591a();
            fn_01e0b20c();
            fn_01e0e93e(12u, 1u);
        }
    } else if (state == 5u) {
        fn_01e0591a();
        fn_01e0b20c();
        fn_01e0e93e(12u, 2u);
    }
}

void fn_01e0ef96(void) {}

/* --------------------------------------------------------------------------
 * fn_01e0efd4: factory-reset + reboot countdown tick
 * -------------------------------------------------------------------------- */
void fn_01e0efd4(void)
{
    uint16_t *cnt_p = (uint16_t *)(void *)(g_ram_3cb0 + 66u);
    uint16_t prev = *cnt_p;
    *cnt_p = (uint16_t)(prev + 1u);
    if (prev == 65535u) {
        return;
    }
    if (prev == 0u) {
        uint32_t v = fn_01e0eab6();
        fn_01e041a0(ro_01e375fa, v);
        g_ram_38b0[452] = 0u;
        fn_01e05af2();
        return;
    }
    fn_01e05af2();
    fn_0200587e();
}

/* --------------------------------------------------------------------------
 * fn_01e0f02e / fn_01e0f052 / fn_01e0f064: production test sensor helpers
 * -------------------------------------------------------------------------- */
void fn_01e0f02e(uint32_t mode)
{
    uint32_t cfg_w[4];
    rom_memset(cfg_w, 0, 16u);
    cfg_w[1] = mode;
    *(uint16_t *)(void *)((uint8_t *)cfg_w + 8u) = 15u;
    fn_01e057ee(cfg_w);
}

void fn_01e0f052(void *dst20)
{
    if (dst20 != NULL) {
        rom_memcpy(dst20, g_ram_455c, 20u);
    }
}

void fn_01e0f064(void)
{
    fn_01e0591a();
}

/* --------------------------------------------------------------------------
 * fn_01e0f0d2: production self-test FSM (200ms timer callback)
 * -------------------------------------------------------------------------- */
void fn_01e0f0d2(void)
{
    uint8_t *s3c = g_ram_3cb0;
    uint8_t *ctx = *(uint8_t **)(void *)(s3c + 60u);

    if (ctx == NULL) {
        ctx = (uint8_t *)fn_01e32b3a(60u);
        *(uint8_t **)(void *)(s3c + 60u) = ctx;
        if (ctx == NULL) {
            return;
        }
        rom_memset(ctx, 0, 60u);
        ctx = *(uint8_t **)(void *)(s3c + 60u);
        *(uint32_t *)(void *)(ctx + 48u) = fn_020056a0();
        ctx = *(uint8_t **)(void *)(s3c + 60u);
        if (ctx == NULL) {
            return;
        }
    } else {
        ctx[54] = (uint8_t)(ctx[54] + 1u);
    }

    uint8_t *st  = ctx + 52u;
    uint8_t *s38 = g_ram_38b0;
    uint8_t phase = st[1];

    switch (phase) {
    case 0u:
        fn_01e0cbfa();
        st[1] = 1u;
        st[2] = 0u;
        *(uint32_t *)(void *)(s38 + 312u) = 0u;
        fn_01e0f01c(0x80000000u);
        fn_01e0f02e(1u);
        st[1] = 1u;
        st[2] = 0u;
        st[3] = 0u;
        st[4] = 0u;
        fn_01e05e9e();
        break;

    case 1u: {
        rom_memcpy(ctx, g_ram_27c4, 6u);
        if (st[3] == 0u) {
            int16_t ax = *(int16_t *)(void *)(ctx + 0u);
            int16_t ay = *(int16_t *)(void *)(ctx + 2u);
            int16_t az = *(int16_t *)(void *)(ctx + 4u);
            uint32_t aax = fn_01e2a982((int32_t)ax);
            uint32_t aay = fn_01e2a982((int32_t)ay);
            uint32_t aaz = fn_01e2a982((int32_t)az);
            if (aax >= 2u && aax <= 1499u &&
                aay >= 2u && aay <= 1499u &&
                aaz >= 2u && aaz <= 1499u) {
                st[3] = 1u;
            } else if (st[2] >= 6u) {
                st[3] = 1u;
                if (fn_01e0929e(0u) == 0u) {
                    fn_01e0f01c(1u);
                }
            }
        }
        if (st[4] == 0u) {
            int32_t ppg_raw[5];
            fn_01e0f052(ppg_raw);
            uint32_t ap0 = fn_01e2a982(ppg_raw[0]);
            if (ap0 >= 1000u && ap0 <= 270000u &&
                *(int32_t *)(void *)(ctx + 8u) != ppg_raw[0]) {
                *(int32_t *)(void *)(ctx + 8u)   = ppg_raw[0];
                *(int32_t *)(void *)(ctx + 28u) += 1;
            }
            uint32_t ap2 = fn_01e2a982(ppg_raw[2]);
            if (ap2 >= 1400u && ap2 <= 270000u &&
                *(int32_t *)(void *)(ctx + 16u) != ppg_raw[2]) {
                *(int32_t *)(void *)(ctx + 16u)  = ppg_raw[2];
                *(int32_t *)(void *)(ctx + 36u) += 1;
            }
            fn_01e03886(ro_01e3760a,
                        *(int32_t *)(void *)(ctx + 8u), ppg_raw[0],
                        *(int32_t *)(void *)(ctx + 28u),
                        *(int32_t *)(void *)(ctx + 16u), ppg_raw[2],
                        *(int32_t *)(void *)(ctx + 36u));
            int32_t c0 = *(int32_t *)(void *)(ctx + 28u);
            int32_t c2 = *(int32_t *)(void *)(ctx + 36u);
            if (c0 >= 2 && c2 >= 2) {
                fn_01e0f064();
                st[4] = 1u;
            } else if (st[2] >= 6u) {
                if (c0 <= 1) {
                    fn_01e0f01c(6u);
                }
                if (*(int32_t *)(void *)(ctx + 36u) <= 1) {
                    fn_01e0f01c(18u);
                }
                fn_01e0f064();
                st[4] = 1u;
            }
        }
        if (st[3] != 0u && st[4] != 0u) {
            fn_01e0f064();
            st[1] = 2u;
            st[2] = 0u;
        }
        break;
    }

    case 2u:
        fn_01e0f02e(4u);
        st[1] = 3u;
        st[2] = 0u;
        break;

    case 3u: {
        int32_t ppg_raw[5];
        fn_01e0f052(ppg_raw);
        uint32_t ap1 = fn_01e2a982(ppg_raw[1]);
        if (ap1 >= 2000u && ap1 <= 270000u &&
            *(int32_t *)(void *)(ctx + 12u) != ppg_raw[1]) {
            *(int32_t *)(void *)(ctx + 12u)  = ppg_raw[1];
            *(int32_t *)(void *)(ctx + 32u) += 1;
        }
        fn_01e03886(ro_01e37626,
                    *(int32_t *)(void *)(ctx + 12u), ppg_raw[1],
                    *(int32_t *)(void *)(ctx + 32u));
        if (*(int32_t *)(void *)(ctx + 32u) < 2) {
            if (st[2] < 6u) {
                break;
            }
            fn_01e0f01c(10u);
        }
        fn_01e0f064();
        st[1] = 255u;
        st[2] = 0u;
        break;
    }

    default: {
        fn_01e068dc(7u, 0u);
        uint32_t err = *(uint32_t *)(void *)(s38 + 312u);
        fn_01e068dc(((err & 0x00ffffffu) != 0u) ? 9u : 8u, 1u);
        fn_01e0f068(0x80000000u);
        fn_01e04d88();

        int32_t flags = *(int32_t *)(void *)(s38 + 312u);
        uint8_t pay[5];
        rom_memset(pay, 0, 5u);
        if (flags <= -1) {
            pay[0] = 1u;
        } else if (flags == 0) {
            rom_memset(pay, 0, 5u);
        } else {
            uint32_t uf = (uint32_t)flags;
            pay[0] = 2u;
            pay[1] = (uint8_t)uf;
            pay[2] = (uint8_t)(uf >> 8);
            pay[3] = (uint8_t)(uf >> 16);
            pay[4] = (uint8_t)(uf >> 24);
        }
        uint8_t type2[2] = { 12u, 0u };
        fn_01e0f07c(type2, pay, 5u);
        (void)fn_020056a0();
        fn_01e05d50();
        fn_01e0a578(4096u);
        if ((*(uint32_t *)(void *)(s38 + 312u) & 0x00ffffffu) == 0u) {
            fn_01e069b4(1u);
            fn_01e0e5ee(fn_01e0f390, 1000u);
        }
        break;
    }
    }
}

/* --------------------------------------------------------------------------
 * fn_01e0f390: post-test wear-on LED trigger callback
 * -------------------------------------------------------------------------- */
void fn_01e0f390(uint32_t ticks)
{
    if (ticks < 180u) {
        if (fn_01e03e6c() != 4u) {
            return;
        }
        fn_01e05dfa();
        fn_01e0a578(256u);
        fn_01e068dc(10u, 1u);
    }
    fn_01e0b20c();
}

/* --------------------------------------------------------------------------
 * fn_01e0f3b8 (+ C36 fn_01e0f3f8): factory-reset + power-off countdown tick
 * -------------------------------------------------------------------------- */
void fn_01e0f3b8(void)
{
    uint16_t *cnt_p = (uint16_t *)(void *)(g_ram_3cb0 + 66u);
    uint16_t prev = *cnt_p;
    *cnt_p = (uint16_t)(prev + 1u);
    if (prev == 65535u) {
        return;
    }
    if (prev != 0u) {
        fn_01e05d08(0u);
        fn_01e0ee86();
        for (;;) {
        }
    }
    fn_01e05af2();
    uint32_t v = fn_01e0eab6();
    fn_01e041a0(ro_01e37636, v);
    g_ram_38b0[452] = 0u;
}

void fn_01e0f3f8(void) {}

/* --------------------------------------------------------------------------
 * fn_01e0f402 (+ C37 fn_01e0f516): live SpO2 measurement poll callback
 * -------------------------------------------------------------------------- */
void fn_01e0f402(void)
{
    uint8_t *s38 = g_ram_38b0;
    uint8_t *ctx = *(uint8_t **)(void *)(s38 + 420u);
    if (ctx == NULL) {
        return;
    }

    uint32_t st_w[13];
    uint8_t *st = (uint8_t *)(void *)st_w;
    fn_01e0678a(st);

    ctx = *(uint8_t **)(void *)(s38 + 420u);
    uint16_t ticks = (uint16_t)(*(uint16_t *)(void *)(ctx + 0u) + 1u);
    *(uint16_t *)(void *)(ctx + 0u) = ticks;
    if (ticks >= 61u) {
        st_w[0] = (ctx[7] != 0u) ? 4u : 5u;
    }

    if (ctx[8] == 0u && ctx[6] >= 2u && st[12] != 0u) {
        /* Absorbed C37 fn_01e0f516 */
        ctx[7] = 1u;
        *(uint16_t *)(void *)(ctx + 2u) = (uint16_t)st[12];
        if (ctx[4] != st[12]) {
            ctx[4] = st[12];
            ctx[5] = 0u;
        }
    }

    if (st_w[0] == 4u) {
        uint8_t rem = (uint8_t)(ctx[6] - 1u);
        ctx[6] = rem;
        if (rem == 0u) {
            uint16_t spo2 = *(uint16_t *)(void *)(ctx + 2u);
            if ((spo2 & 0xffu) != 0u) {
                uint32_t rec_w[5];
                uint8_t *rec = (uint8_t *)(void *)rec_w;
                rom_memset(rec, 0, 20u);
                *(uint16_t *)(void *)(rec + 4u) = 0u;
                rec[9]  = (uint8_t)spo2;
                rec[14] = 15u;
                *(uint32_t *)(void *)(rec + 0u) = fn_01e04076();
                fn_01e0a9f0(rec);
                ctx = *(uint8_t **)(void *)(s38 + 420u);
            }
            ctx[8] = 1u;
            fn_01e0e93e(2u, 1u);
            fn_01e0e644();
        }
    } else if (fn_01e03e6c() == 5u) {
        ctx = *(uint8_t **)(void *)(s38 + 420u);
        st_w[0] = 5u;
        ctx[6]  = 0u;
        fn_01e0e93e(2u, 2u);
        fn_01e0e644();
        goto maybe_emit;
    }

    if (st_w[0] == 5u) {
        ctx = *(uint8_t **)(void *)(s38 + 420u);
        uint8_t rem = (uint8_t)(ctx[6] - 1u);
        ctx[6] = rem;
        if (rem == 0u) {
            fn_01e0e93e(2u, 2u);
            fn_01e0e644();
        }
    }

maybe_emit:
    ctx = *(uint8_t **)(void *)(s38 + 420u);
    if (ctx[4] >= 40u && ctx[5] <= 2u) {
        ctx[5] = (uint8_t)(ctx[5] + 1u);
        uint8_t *pkt = (uint8_t *)fn_01e32b3a(7u);
        if (pkt != NULL) {
            rom_memset(pkt, 0, 7u);
            pkt[0] = 6u;
            pkt[1] = 2u;
            pkt[2] = 7u;
            pkt[3] = 0u;
            pkt[4] = (*(uint8_t **)(void *)(s38 + 420u))[4];
            fn_01e09324(pkt, 7u);
            fn_01e0e9a2(pkt, 7u);
        }
    }
}

void fn_01e0f516(void) {}

/* --------------------------------------------------------------------------
 * fn_01e0f542 / fn_01e0f582 (+ C38 fn_01e0f59e) / fn_01e0f5b0: live sport TX
 * -------------------------------------------------------------------------- */
void fn_01e0f542(void)
{
    uint8_t *s42 = g_ram_4240;
    uint32_t th = *(uint32_t *)(void *)(s42 + 236u);
    if (th != 0u) {
        fn_01e00e0a(th);
        fn_01e059b0(*(uint32_t *)(void *)(s42 + 236u));
        *(uint32_t *)(void *)(s42 + 236u) = 0u;
    }
    if (fn_01e0f536() != 0u) {
        s42[292] = 0u;
    }
    s42[290] = 0u;
    uint8_t *p = s42 + 252u;
    *(uint32_t *)(void *)(p + 0u)  = 0u;
    p[26] = 0u;
    *(uint32_t *)(void *)(p + 16u) = 0u;
    *(uint32_t *)(void *)(p + 12u) = 0u;
    *(uint32_t *)(void *)(p + 8u)  = 0u;
}

void fn_01e0f582(uint32_t enable)
{
    uint8_t *s42 = g_ram_4240;
    if (enable == 0u) {
        s42[292] = 0u;
        *(uint16_t *)(void *)(s42 + 260u) &= (uint16_t)~32u;
        fn_01e0f542();
        return;
    }
    s42[292] = 1u;
    *(uint16_t *)(void *)(s42 + 260u) |= 32u;
    fn_01e0e774();
}

void fn_01e0f59e(void) {}

void fn_01e0f5b0(uint32_t state, uint32_t sport_type)
{
    uint8_t *s42 = g_ram_4240;
    if ((state | 2u) == 2u) {
        if (fn_01e0f536() != 0u) {
            fn_01e00e0a(*(uint32_t *)(void *)(s42 + 236u));
        }
    } else {
        if (fn_01e0f536() != 0u) {
            fn_01e06ed0(*(uint32_t *)(void *)(s42 + 236u));
        }
    }

    if (fn_01e092e4() != 0u) {
        uint8_t *pkt = (uint8_t *)fn_01e32b3a(8u);
        if (pkt == NULL) {
            fn_01e09bd0();
        }
        pkt[0] = 4u;
        pkt[1] = 12u;
        pkt[2] = 8u;
        pkt[3] = 0u;
        pkt[4] = (uint8_t)state;
        pkt[5] = (uint8_t)sport_type;
        fn_01e09324(pkt, 8u);
        uint32_t plen = (uint32_t)pkt[2] | ((uint32_t)pkt[3] << 8);
        fn_01e093d4(pkt, plen);
    }
}

/* --------------------------------------------------------------------------
 * fn_01e0f61e / fn_01e0f680: workout session stop & 1s workout ticker
 * -------------------------------------------------------------------------- */
void fn_01e0f61e(void)
{
    uint8_t *s3a = g_ram_3ab0;
    uint8_t *s38 = g_ram_38b0;
    uint8_t active = s3a[368];

    s38[23] = 0u;
    if (active != 0u) {
        uint8_t *w = s3a + 368u;
        *(uint32_t *)(void *)(w + 16u) = 0u;
        *(uint32_t *)(void *)(w + 28u) = 0u;
        *(uint32_t *)(void *)(w + 40u) = 0u;
        *(uint32_t *)(void *)(w + 52u) = 0u;
        *(uint32_t *)(void *)(w + 20u) = 0u;
        *(uint32_t *)(void *)(w + 32u) = 0u;
        *(uint32_t *)(void *)(w + 44u) = 0u;
        *(uint32_t *)(void *)(w + 56u) = 0u;
        *(uint32_t *)(void *)(w + 12u) = 0u;
        *(uint32_t *)(void *)(w + 24u) = 0u;
        *(uint32_t *)(void *)(w + 36u) = 0u;
        *(uint32_t *)(void *)(w + 48u) = 0u;
        *(uint32_t *)(void *)(w + 8u)  = 0u;
        w[4] = 0u;
        w[0] = 0u;
    }

    fn_01e0591a();
    if (fn_01e0f536() != 0u) {
        fn_01e0f582(0u);
        fn_01e0f5b0(0u, (uint32_t)s3a[376]);
    }

    uint32_t tid = *(uint32_t *)(void *)(s38 + 424u);
    if (tid != 0u) {
        fn_01e32590((uint16_t)tid);
        *(uint32_t *)(void *)(s38 + 424u) = 0u;
    }
}

void fn_01e0f680(void)
{
    uint8_t *s38 = g_ram_38b0;
    if (*(uint32_t *)(void *)(s38 + 424u) == 0u) {
        return;
    }

    uint32_t st_w[13];
    uint8_t *st = (uint8_t *)(void *)st_w;
    fn_01e0678a(st);

    uint8_t *s3a = g_ram_3ab0;
    if (fn_01e03e6c() == 5u) {
        (void)fn_01e03e6c();
        uint8_t off_cnt = (uint8_t)(s38[23] + 1u);
        s38[23] = off_cnt;
        if (off_cnt >= 2u) {
            st_w[0] = 5u;
            if (fn_01e0f536() != 0u) {
                fn_01e0f582(0u);
                fn_01e0f5b0(0u, (uint32_t)s3a[376]);
            }
            fn_01e0f61e();
        }
    } else {
        s38[23] = 0u;
    }

    uint8_t *d4 = g_ram_32d4;
    *(uint32_t *)(void *)(d4 + 12u) += 1u;
    if (st[4] != 0u) {
        d4[16] = st[4];
    }

    uint32_t *w = (uint32_t *)(void *)(s3a + 380u);
    w[4]  = (w[4] + w[10]) - w[7];
    w[7]  = 0u;
    w[10] = 0u;

    uint32_t cal = fn_01e05ae4();
    w[3] = (w[3] + w[9]) - w[6];
    w[6] = 0u;
    w[9] = 0u;

    uint8_t *p25 = g_ram_253c;
    *(uint32_t *)(void *)(d4 + 0u) = (cal - w[1]) - w[4];
    *(uint32_t *)(void *)(d4 + 8u) =
        (*(uint32_t *)(void *)(p25 + 552u) - w[0]) - w[3];

    uint32_t dist_adj = (w[11] + w[5]) - w[8];
    w[5]  = dist_adj;
    w[8]  = 0u;
    w[11] = 0u;

    uint32_t f_base = fn_01e2b602((int32_t)w[2]);
    uint32_t f_cur  = *(uint32_t *)(void *)(p25 + 640u);
    uint32_t f_diff = fn_01e2baa6(f_cur, f_base);
    uint32_t f_adj  = fn_01e2b602((int32_t)dist_adj);
    int32_t  dist   = fn_01e2b57c(fn_01e2baa6(f_diff, f_adj));
    *(int32_t *)(void *)(d4 + 4u) = dist;

    if (*(uint32_t *)(void *)(g_ram_4240 + 96u) == 2u) {
        s38[24] = 0u;
        if (st_w[0] != 5u && fn_01e0f536() == 0u) {
            fn_01e0f582(1u);
        }
    } else {
        uint8_t disc_cnt = (uint8_t)(s38[24] + 1u);
        s38[24] = disc_cnt;
        if (disc_cnt >= 30u) {
            fn_01e0f61e();
        }
    }
}

/* --------------------------------------------------------------------------
 * fn_01e0f7a8: BLE disconnect cleanup (stop live meas + flush TX queue)
 * -------------------------------------------------------------------------- */
void fn_01e0f7a8(void)
{
    uint8_t *s42 = g_ram_4240;
    if (s42[263] != 0u) fn_01e0e62a();
    if (s42[265] != 0u) fn_01e0e6b2();
    if (s42[264] != 0u) fn_01e0e644();
    if (s42[267] != 0u) fn_01e0e70c();
    if (s42[278] != 0u) fn_01e0e760();
    if (fn_01e0f536() != 0u) fn_01e0f582(0u);

    fn_01e0f542();
    s42[310] = 0u;
    s42[232] = 0u;
    s42[233] = 0u;
    *(uint32_t *)(void *)(s42 + 256u) = 0xffffffffu;
    s42[274] = 0u;
    s42[280] = 0u;
    s42[281] = 0u;
    s42[279] = 0u;
    s42[275] = 0u;
    s42[276] = 0u;
    *(uint16_t *)(void *)(s42 + 288u) = 0u;
    *(uint32_t *)(void *)(s42 + 284u) = 0u;

    fn_01e00e0a(*(uint32_t *)(void *)(s42 + 240u));
    fn_01e00e0a(*(uint32_t *)(void *)(s42 + 244u));

    while (fn_01e09d0a() == 0u) {
        uint32_t item[3];
        fn_01e09d0c(item);
        if (item[1] == 0u) {
            fn_01e09bd0();
        }
        fn_01e32b90((void *)(uintptr_t)item[1]);
    }

    uint8_t *s3a = g_ram_3ab0;
    *(uint16_t *)(void *)(s3a + 476u) = 0u;
    void *p;
    p = *(void **)(void *)(s3a + 496u);
    if (p != NULL) {
        void (*free_fn)(void *) =
            *(void (**)(void *))(void *)(*(uint8_t **)(void *)(s3a + 472u) + 16u);
        free_fn(p);
    }
    p = *(void **)(void *)(s3a + 480u);
    if (p != NULL) {
        void (*free_fn)(void *) =
            *(void (**)(void *))(void *)(*(uint8_t **)(void *)(s3a + 472u) + 16u);
        free_fn(p);
    }
    p = *(void **)(void *)(s3a + 488u);
    if (p != NULL) {
        void (*free_fn)(void *) =
            *(void (**)(void *))(void *)(*(uint8_t **)(void *)(s3a + 472u) + 16u);
        free_fn(p);
    }
    rom_memset(s3a + 496u, 0, 8u);
    rom_memset(s3a + 480u, 0, 8u);
    rom_memset(s3a + 488u, 0, 8u);
}

/* --------------------------------------------------------------------------
 * fn_01e0f8b0: periodic live step & workout telemetry emitter
 * -------------------------------------------------------------------------- */
void fn_01e0f8b0(void)
{
    uint8_t *s42 = g_ram_4240;
    uint32_t tick = *(uint32_t *)(void *)(s42 + 252u) + 1u;
    *(uint32_t *)(void *)(s42 + 252u) = tick;

    uint8_t period = s42[262];
    if (period != 0u && (s42[260] & 1u) != 0u && (tick % (uint32_t)period) == 0u) {
        uint8_t *p25 = g_ram_253c;
        uint32_t steps = *(uint32_t *)(void *)(p25 + 552u);
        if (steps != *(uint32_t *)(void *)(s42 + 256u)) {
            *(uint32_t *)(void *)(s42 + 256u) = steps;
            uint8_t *pkt = (uint8_t *)fn_01e32b3a(12u);
            if (pkt == NULL) {
                fn_01e09bd0();
            }
            pkt[0] = 6u;
            pkt[1] = 0u;
            pkt[2] = 12u;
            pkt[3] = 0u;
            uint32_t cur_steps = *(uint32_t *)(void *)(p25 + 552u);
            pkt[4] = (uint8_t)cur_steps;
            pkt[5] = (uint8_t)(cur_steps >> 8);
            uint32_t dist = fn_01e2bd22(*(uint32_t *)(void *)(p25 + 640u));
            pkt[6] = (uint8_t)dist;
            pkt[7] = (uint8_t)(dist >> 8);
            uint32_t cal = fn_01e05ae4();
            pkt[8] = (uint8_t)cal;
            pkt[9] = (uint8_t)(cal >> 8);
            fn_01e09324(pkt, 12u);
            fn_01e0e9a2(pkt, 12u);
        }
    }

    if (s42[292] != 0u && (s42[260] & 32u) != 0u) {
        uint32_t tmp_w = 0u;
        uint8_t *pkt = (uint8_t *)fn_01e32b3a(37u);
        if (pkt == NULL) {
            fn_01e09bd0();
        }
        rom_memset(pkt, 0, 37u);
        pkt[0] = 6u;
        pkt[1] = 13u;
        pkt[2] = 37u;
        pkt[3] = 0u;

        uint8_t *d4 = g_ram_32d4;
        pkt[4] = d4[16];
        fn_01e0f898(*(uint32_t *)(void *)(d4 + 8u), (uint8_t *)(void *)&tmp_w);
        rom_memcpy(pkt + 18u, &tmp_w, 3u);
        fn_01e0f8a8((uint32_t)*(uint16_t *)(void *)(d4 + 0u), pkt + 21u);
        fn_01e0f8a8((uint32_t)*(uint16_t *)(void *)(d4 + 4u), pkt + 23u);
        fn_01e0f898(*(uint32_t *)(void *)(d4 + 12u), pkt + 25u);
        rom_memset(pkt + 29u, 0, 6u);
        fn_01e09324(pkt, 37u);
        fn_01e0e9a2(pkt, 37u);
    }
}

/* --------------------------------------------------------------------------
 * fn_01e0f9ba / fn_01e0f9c2 / fn_01e0fa04: YCBT service init & handler list
 * -------------------------------------------------------------------------- */
void fn_01e0f9ba(void)
{
    fn_01e068dc(2u, 1u);
}

void fn_01e0f9c2(const void *desc12)
{
    uint8_t *node = (uint8_t *)fn_01e32b3a(16u);
    rom_memset(node, 0, 16u);
    rom_memcpy(node + 4u, desc12, 12u);

    uint8_t *s42 = g_ram_4240;
    uint8_t *head = *(uint8_t **)(void *)(s42 + 88u);
    if (head == NULL) {
        head = (uint8_t *)fn_01e32b3a(16u);
        *(uint8_t **)(void *)(s42 + 88u) = head;
        rom_memset(head, 0, 16u);
        head = *(uint8_t **)(void *)(s42 + 88u);
    }
    *(void **)(void *)node = *(void **)(void *)head;
    *(void **)(void *)head = node;
}

uint32_t fn_01e0fa04(void)
{
    uint8_t *s42 = g_ram_4240;
    s42[272] = 0u;
    s42[316] = 0u;
    fn_01e07fe0(s42 + 240u, ro_01e37651, 0u, 1000u, 0u, fn_01e10226);
    fn_01e07fe0(s42 + 244u, ro_01e37656, 0u, 150000u, 0u, fn_01e10228);
    s42[273] = 0u;
    *(uint32_t *)(void *)(s42 + 256u) = 0xffffffffu;

    uint8_t *c88 = g_ram_3c88;
    c88[4] = 0u;
    c88[5] = 0u;
    *(const void **)(void *)c88 = ro_01e38c2c;

    *(void (**)(uint32_t, const void *, uint32_t))(void *)(g_ram_38b0 + 412u) =
        fn_01e0c3ba;
    fn_01e0f9c2(ro_01e3880c);
    return 0u;
}

/* --------------------------------------------------------------------------
 * fn_01e0fa8e: history sync chunk builder & packetizer
 * -------------------------------------------------------------------------- */
void fn_01e0fa8e(void)
{
    uint8_t *s42 = g_ram_4240;
    uint32_t tot_bytes  = *(uint32_t *)(void *)(s42 + 200u);
    uint32_t sent_bytes = *(uint32_t *)(void *)(s42 + 204u);

    if (tot_bytes == sent_bytes && s42[233] != 0u) {
        uint8_t *end_pkt = (uint8_t *)fn_01e32b3a(12u);
        if (end_pkt == NULL) {
            fn_01e09bd0();
        }
        if ((*(uint32_t *)(void *)(s42 + 228u) & ~1u) != 12u) {
            uint16_t pkg_cnt = *(uint16_t *)(void *)(s42 + 214u);
            uint32_t sb      = *(uint32_t *)(void *)(s42 + 204u);
            uint16_t crc     = *(uint16_t *)(void *)(s42 + 216u);
            end_pkt[0] = 5u;
            end_pkt[1] = 128u;
            end_pkt[2] = 12u;
            end_pkt[3] = 0u;
            end_pkt[4] = (uint8_t)pkg_cnt;
            end_pkt[5] = (uint8_t)(pkg_cnt >> 8);
            end_pkt[6] = (uint8_t)sb;
            end_pkt[7] = (uint8_t)(sb >> 8);
            end_pkt[8] = (uint8_t)crc;
            end_pkt[9] = (uint8_t)(crc >> 8);
            fn_01e09324(end_pkt, 12u);
            fn_01e093d4(end_pkt, 12u);
        }
        s42[233] = 0u;
        s42[275] = 0u;
        s42[276] = 0u;
        s42[279] = 0u;
        s42[280] = 0u;
        s42[281] = 0u;
        s42[285] = 0u;
        s42[286] = 0u;
        s42[284] = 0u;
        s42[288] = 0u;
        s42[289] = 0u;
        s42[277] = 0u;
        fn_01e00e0a(*(uint32_t *)(void *)(s42 + 244u));
        return;
    }

    uint32_t kind  = *(uint32_t *)(void *)(s42 + 228u);
    uint16_t mtu   = *(uint16_t *)(void *)(s42 + 92u);
    uint32_t chunk = tot_bytes - sent_bytes;
    uint16_t max_pay;
    uint8_t *pkt;

    if ((kind & ~1u) == 12u) {
        max_pay = (uint16_t)(mtu - 8u);
        if (chunk >= (uint32_t)max_pay) {
            chunk = (uint32_t)max_pay;
        }
        uint32_t plen = chunk + 8u;
        pkt = (uint8_t *)fn_01e32b3a(plen);
        fn_01e0f8a8((uint16_t)plen, pkt + 2u);
    } else {
        max_pay = (uint16_t)(mtu - 6u);
        if (chunk >= (uint32_t)max_pay) {
            chunk = (uint32_t)max_pay;
        }
        uint32_t plen = chunk + 6u;
        pkt = (uint8_t *)fn_01e32b3a(plen);
        if (pkt == NULL) {
            fn_01e09bd0();
        }
        pkt[0] = 5u;
        pkt[2] = (uint8_t)plen;
        pkt[3] = (uint8_t)(plen >> 8);
    }

    uint8_t *cfg = g_ram_29d8;
    uint8_t *s38 = g_ram_38b0;

    switch (kind) {
    case 0u: {
        pkt[1] = 17u;
        uint16_t rd_idx  = *(uint16_t *)(void *)(s42 + 222u);
        uint32_t avail   = *(uint32_t *)(void *)(cfg + 1344u) - (uint32_t)rd_idx;
        uint16_t per_pkt = *(uint16_t *)(void *)(s42 + 218u);
        uint16_t n       = ((uint16_t)avail > per_pkt) ? per_pkt : (uint16_t)avail;
        chunk = (uint32_t)n * 14u;
        uint8_t *tmp = (uint8_t *)fn_01e32b3a(chunk);
        *(uint8_t **)(void *)(s38 + 428u) = tmp;
        if (tmp == NULL) {
            fn_01e09bd0();
        }
        rom_memset(tmp, 0, chunk);
        uint32_t rec_w[4];
        uint8_t *rec = (uint8_t *)(void *)rec_w;
        uint32_t off = 0u;
        for (uint32_t i = 0u; i < (uint32_t)n; i++) {
            uint16_t cur_rd = *(uint16_t *)(void *)(s42 + 222u);
            if (fn_01e0443a() != 0u) {
                uint32_t foff = (uint32_t)(uint16_t)(i + cur_rd) * 14u;
                fn_01e343fe(*(uint32_t *)(void *)(s38 + 344u), foff, 0u);
                fn_01e343c0(*(uint32_t *)(void *)(s38 + 344u), rec, 14u);
            }
            uint8_t *d = *(uint8_t **)(void *)(s38 + 428u) + off;
            uint32_t w0 = rec_w[0];
            uint32_t w1 = rec_w[1];
            uint16_t h0 = *(uint16_t *)(void *)(rec + 8u);
            uint16_t h1 = *(uint16_t *)(void *)(rec + 10u);
            uint16_t h2 = *(uint16_t *)(void *)(rec + 12u);
            d[0]  = (uint8_t)w0;        d[1]  = (uint8_t)(w0 >> 8);
            d[2]  = (uint8_t)(w0 >> 16); d[3] = (uint8_t)(w0 >> 24);
            d[4]  = (uint8_t)w1;        d[5]  = (uint8_t)(w1 >> 8);
            d[6]  = (uint8_t)(w1 >> 16); d[7] = (uint8_t)(w1 >> 24);
            d[8]  = (uint8_t)h0;        d[9]  = (uint8_t)(h0 >> 8);
            d[10] = (uint8_t)h1;        d[11] = (uint8_t)(h1 >> 8);
            d[12] = (uint8_t)h2;        d[13] = (uint8_t)(h2 >> 8);
            off += 14u;
        }
        *(uint16_t *)(void *)(s42 + 222u) =
            (uint16_t)(*(uint16_t *)(void *)(s42 + 222u) + n);
        rom_memcpy(pkt + 4u, *(void **)(void *)(s38 + 428u), chunk);
        if (*(void **)(void *)(s38 + 428u) != NULL) {
            fn_01e32b90(*(void **)(void *)(s38 + 428u));
            *(void **)(void *)(s38 + 428u) = NULL;
        }
        break;
    }

    case 1u: {
        pkt[1] = 19u;
        if (*(uint16_t *)(void *)(s42 + 214u) == 0u) {
            uint32_t sz = *(uint32_t *)(void *)(s42 + 200u);
            uint8_t *buf = (uint8_t *)fn_01e32b3a(sz);
            *(uint8_t **)(void *)(s38 + 436u) = buf;
            if (buf == NULL) {
                fn_01e09bd0();
            }
            rom_memset(buf, 0, *(uint32_t *)(void *)(s42 + 200u));
            if (fn_01e0443a() != 0u) {
                uint8_t *dst = *(uint8_t **)(void *)(s38 + 436u);
                uint32_t rlen = *(uint16_t *)(void *)(s42 + 200u);
                uint32_t fh = *(uint32_t *)(void *)(s38 + 336u);
                fn_01e343fe(fh, *(uint16_t *)(void *)(cfg + 1380u), 0u);
                fn_01e343c0(fh, dst, rlen);
            }
        }
        uint16_t total_pkts = *(uint16_t *)(void *)(s42 + 212u);
        uint16_t cur_pkt    = *(uint16_t *)(void *)(s42 + 214u);
        uint8_t *buf        = *(uint8_t **)(void *)(s38 + 436u);
        if (cur_pkt < total_pkts && buf != NULL) {
            uint32_t off  = (uint32_t)cur_pkt * (uint32_t)max_pay;
            uint32_t left = *(uint32_t *)(void *)(s42 + 200u) - off;
            uint32_t n    = (left > (uint32_t)max_pay) ? (uint32_t)max_pay : chunk;
            rom_memcpy(pkt + 4u, buf + off, n);
            buf        = *(uint8_t **)(void *)(s38 + 436u);
            total_pkts = *(uint16_t *)(void *)(s42 + 212u);
            cur_pkt    = *(uint16_t *)(void *)(s42 + 214u);
            chunk      = n;
        }
        if (buf != NULL && (uint32_t)cur_pkt == (uint32_t)total_pkts - 1u) {
            fn_01e32b90(buf);
            *(void **)(void *)(s38 + 436u) = NULL;
        }
        break;
    }

    case 2u: {
        pkt[1] = 21u;
        uint16_t rd_idx  = *(uint16_t *)(void *)(s42 + 222u);
        uint32_t avail   = *(uint32_t *)(void *)(cfg + 1304u) - (uint32_t)rd_idx;
        uint16_t per_pkt = *(uint16_t *)(void *)(s42 + 218u);
        uint16_t n       = ((uint16_t)avail > per_pkt) ? per_pkt : (uint16_t)avail;
        chunk = (uint32_t)n * 6u;
        uint8_t *tmp = (uint8_t *)fn_01e32b3a(chunk);
        *(uint8_t **)(void *)(s38 + 440u) = tmp;
        if (tmp == NULL) {
            fn_01e09bd0();
        }
        rom_memset(tmp, 0, chunk);
        uint32_t rec_w[2];
        uint8_t *rec = (uint8_t *)(void *)rec_w;
        uint32_t off = 0u;
        for (uint32_t i = 0u; i < (uint32_t)n; i++) {
            uint16_t cur_rd = *(uint16_t *)(void *)(s42 + 222u);
            if (fn_01e0443a() != 0u &&
                *(uint32_t *)(void *)(cfg + 1304u) !=
                    *(uint32_t *)(void *)(cfg + 1308u)) {
                uint32_t pos = (uint16_t)(i + cur_rd);
                uint32_t blk = pos / 144u;
                uint32_t boff = (pos % 144u) * 6u;
                uint8_t *page = (uint8_t *)fn_01e32b3a(864u);
                if (page == NULL) {
                    fn_01e04a14();
                }
                (void)fn_01e04446(page, ((uint32_t)(uint8_t)blk) + 43u, 864u);
                rom_memcpy(rec, page + (uint16_t)boff, 6u);
                fn_01e32b90(page);
            }
            uint8_t *d = *(uint8_t **)(void *)(s38 + 440u) + off;
            uint32_t w0 = rec_w[0];
            d[0] = (uint8_t)w0;         d[1] = (uint8_t)(w0 >> 8);
            d[2] = (uint8_t)(w0 >> 16); d[3] = (uint8_t)(w0 >> 24);
            d[4] = rec[4];
            d[5] = rec[5];
            off += 6u;
        }
        *(uint16_t *)(void *)(s42 + 222u) =
            (uint16_t)(*(uint16_t *)(void *)(s42 + 222u) + n);
        rom_memcpy(pkt + 4u, *(void **)(void *)(s38 + 440u), chunk);
        if (*(void **)(void *)(s38 + 440u) != NULL) {
            fn_01e32b90(*(void **)(void *)(s38 + 440u));
            *(void **)(void *)(s38 + 440u) = NULL;
        }
        break;
    }

    case 3u: {
        pkt[1] = 23u;
        uint16_t rd_idx  = *(uint16_t *)(void *)(s42 + 222u);
        uint32_t avail   = *(uint32_t *)(void *)(cfg + 1324u) - (uint32_t)rd_idx;
        uint16_t per_pkt = *(uint16_t *)(void *)(s42 + 218u);
        uint16_t n       = ((uint16_t)avail > per_pkt) ? per_pkt : (uint16_t)avail;
        chunk = (uint32_t)n << 3;
        uint8_t *tmp = (uint8_t *)fn_01e32b3a(chunk);
        *(uint8_t **)(void *)(s38 + 444u) = tmp;
        if (tmp == NULL) {
            fn_01e09bd0();
        }
        rom_memset(tmp, 0, chunk);
        uint32_t rec_w[2];
        uint8_t *rec = (uint8_t *)(void *)rec_w;
        uint32_t off = 0u;
        for (uint32_t i = 0u; i < (uint32_t)n; i++) {
            uint16_t cur_rd = *(uint16_t *)(void *)(s42 + 222u);
            if (fn_01e0443a() != 0u &&
                *(uint32_t *)(void *)(cfg + 1324u) !=
                    *(uint32_t *)(void *)(cfg + 1328u)) {
                uint32_t foff = ((i + cur_rd) << 3) & 524280u;
                fn_01e343fe(*(uint32_t *)(void *)(s38 + 340u), foff, 0u);
                fn_01e343c0(*(uint32_t *)(void *)(s38 + 340u), rec, 8u);
            }
            uint8_t *d = *(uint8_t **)(void *)(s38 + 444u) + off;
            uint32_t w0 = rec_w[0];
            d[0] = (uint8_t)w0;         d[1] = (uint8_t)(w0 >> 8);
            d[2] = (uint8_t)(w0 >> 16); d[3] = (uint8_t)(w0 >> 24);
            d[4] = rec[4];
            d[7] = rec[7];
            d[5] = rec[5];
            d[6] = rec[6];
            off += 8u;
        }
        *(uint16_t *)(void *)(s42 + 222u) =
            (uint16_t)(*(uint16_t *)(void *)(s42 + 222u) + n);
        rom_memcpy(pkt + 4u, *(void **)(void *)(s38 + 444u), chunk);
        if (*(void **)(void *)(s38 + 444u) != NULL) {
            fn_01e32b90(*(void **)(void *)(s38 + 444u));
            *(void **)(void *)(s38 + 444u) = NULL;
        }
        break;
    }

    case 6u:
        pkt[1] = 34u;
        break;

    case 7u:
        pkt[1] = 38u;
        break;

    case 10u:
        pkt[1] = 46u;
        break;

    case 21u: {
        pkt[1] = 24u;
        uint16_t rd_idx  = *(uint16_t *)(void *)(s42 + 222u);
        uint32_t avail   = *(uint32_t *)(void *)(cfg + 1452u) - (uint32_t)rd_idx;
        uint16_t per_pkt = *(uint16_t *)(void *)(s42 + 218u);
        uint16_t n       = ((uint16_t)avail > per_pkt) ? per_pkt : (uint16_t)avail;
        chunk = (uint32_t)n * 20u;
        uint8_t *tmp = (uint8_t *)fn_01e32b3a(chunk);
        *(uint8_t **)(void *)(s38 + 432u) = tmp;
        if (tmp == NULL) {
            fn_01e09bd0();
        }
        rom_memset(tmp, 0, chunk);
        uint32_t rec_w[5];
        uint8_t *rec = (uint8_t *)(void *)rec_w;
        uint32_t dt_w[2];
        uint32_t off = 0u;
        for (uint32_t i = 0u; i < (uint32_t)n; i++) {
            uint16_t cur_rd = *(uint16_t *)(void *)(s42 + 222u);
            if (fn_01e0443a() != 0u &&
                *(uint32_t *)(void *)(cfg + 1452u) !=
                    *(uint32_t *)(void *)(cfg + 1456u)) {
                uint32_t foff = (uint32_t)(uint16_t)(i + cur_rd) * 20u;
                fn_01e343fe(*(uint32_t *)(void *)(s38 + 332u), foff, 0u);
                fn_01e343c0(*(uint32_t *)(void *)(s38 + 332u), rec, 20u);
            }
            uint8_t *d = *(uint8_t **)(void *)(s38 + 432u) + off;
            rom_memcpy(d, rec, 20u);
            d = *(uint8_t **)(void *)(s38 + 432u) + off;
            uint32_t ep = (uint32_t)d[0] | ((uint32_t)d[1] << 8) |
                          ((uint32_t)d[2] << 16) | ((uint32_t)d[3] << 24);
            fn_01e03d44(dt_w, ep);
            off += 20u;
        }
        *(uint16_t *)(void *)(s42 + 222u) =
            (uint16_t)(*(uint16_t *)(void *)(s42 + 222u) + n);
        rom_memcpy(pkt + 4u, *(void **)(void *)(s38 + 432u), chunk);
        if (*(void **)(void *)(s38 + 432u) != NULL) {
            fn_01e32b90(*(void **)(void *)(s38 + 432u));
            *(void **)(void *)(s38 + 432u) = NULL;
        }
        break;
    }

    case 24u: {
        pkt[1] = 52u;
        uint16_t rd_idx  = *(uint16_t *)(void *)(s42 + 222u);
        uint32_t avail   = *(uint32_t *)(void *)(cfg + 1668u) - (uint32_t)rd_idx;
        uint16_t per_pkt = *(uint16_t *)(void *)(s42 + 218u);
        uint16_t n       = ((uint16_t)avail > per_pkt) ? per_pkt : (uint16_t)avail;
        chunk = (uint32_t)n * 28u;
        uint8_t *tmp = (uint8_t *)fn_01e32b3a(chunk);
        *(uint8_t **)(void *)(s38 + 448u) = tmp;
        if (tmp == NULL) {
            fn_01e09bd0();
        }
        rom_memset(tmp, 0, chunk);
        uint32_t rec_w[7];
        uint8_t *rec = (uint8_t *)(void *)rec_w;
        uint32_t dt_w[2];
        uint8_t *dt  = (uint8_t *)(void *)dt_w;
        uint32_t off = 0u;
        for (uint32_t i = 0u; i < (uint32_t)n; i++) {
            uint16_t cur_rd = *(uint16_t *)(void *)(s42 + 222u);
            if (fn_01e0443a() != 0u &&
                *(uint32_t *)(void *)(g_ram_29d8 + 1668u) !=
                    *(uint32_t *)(void *)(g_ram_29d8 + 1672u)) {
                uint32_t foff = (uint32_t)(uint16_t)(i + cur_rd) * 28u;
                fn_01e343fe(*(uint32_t *)(void *)(g_ram_38b0 + 360u), foff, 0u);
                fn_01e343c0(*(uint32_t *)(void *)(g_ram_38b0 + 360u), rec, 28u);
            }
            rom_memcpy(*(uint8_t **)(void *)(g_ram_38b0 + 448u) + off, rec, 28u);
            fn_01e03d44(dt, rec_w[0]);
            fn_01e03886(ro_01e3765b,
                        (uint32_t)*(uint16_t *)(void *)dt,
                        (uint32_t)dt[2], (uint32_t)dt[3],
                        (uint32_t)dt[4], (uint32_t)dt[5], (uint32_t)dt[6],
                        (uint32_t)rec[4], (uint32_t)rec[5],
                        (uint32_t)rec[8], (uint32_t)rec[9],
                        (uint32_t)rec[6], (uint32_t)rec[7],
                        (uint32_t)rec[10], (uint32_t)rec[11],
                        (int32_t)(int8_t)rec[12],
                        (uint32_t)rec[13],
                        (uint32_t)*(uint16_t *)(void *)(rec + 14u));
            fn_01e00e44(100u);
            off += 28u;
        }
        *(uint16_t *)(void *)(s42 + 222u) =
            (uint16_t)(*(uint16_t *)(void *)(s42 + 222u) + n);
        rom_memcpy(pkt + 4u, *(void **)(void *)(g_ram_38b0 + 448u), chunk);
        if (*(void **)(void *)(g_ram_38b0 + 448u) != NULL) {
            fn_01e32b90(*(void **)(void *)(g_ram_38b0 + 448u));
            *(void **)(void *)(g_ram_38b0 + 448u) = NULL;
        }
        break;
    }

    default:
        break;
    }

    uint32_t plen;
    const void *crc_src;
    const void *seed_ptr =
        (*(uint32_t *)(void *)(s42 + 204u) == 0u) ? NULL : (const void *)(s42 + 216u);

    if ((*(uint32_t *)(void *)(s42 + 228u) & ~1u) == 12u) {
        plen    = chunk + 8u;
        crc_src = pkt + 6u;
    } else {
        plen    = chunk + 6u;
        crc_src = pkt + 4u;
    }
    pkt[2] = (uint8_t)plen;
    pkt[3] = (uint8_t)(plen >> 8);
    *(uint16_t *)(void *)(s42 + 216u) =
        (uint16_t)fn_01e092f0(crc_src, chunk, seed_ptr);
    fn_01e09324(pkt, plen);
    fn_01e09d3c(pkt, plen);
    *(uint32_t *)(void *)(s42 + 204u) += chunk;
    *(uint16_t *)(void *)(s42 + 214u) =
        (uint16_t)(*(uint16_t *)(void *)(s42 + 214u) + 1u);
}

#else /* TK5_HOST_TEST */
typedef int tk5_ycbt_history_tx_host_stub_t;
#endif /* !TK5_HOST_TEST */
