/*
 * TK5-CFW Phase 3 — TU00 Slice S12 (0x01e12378..0x01e13bb2, 56 gates).
 *
 * Covers:
 *   - Hardware timer / sleep-tick & P33/PMU ISRs (fn_01e123f0, fn_01e129c4+
 *     C46 fn_01e12aca)
 *   - Watchdog panic trigger (fn_01e12496)
 *   - Flash VM parameter storage (fn_01e124a8+C43 fn_01e124c2, fn_01e124c6,
 *     fn_01e1272c, fn_01e127f8+C44 fn_01e12926)
 *   - P11/P33 mailbox, LRC calibration & sleep-timer math (fn_01e12930,
 *     fn_01e12954+C45 fn_01e12966, fn_01e1296e, fn_01e12ae4+C47 fn_01e12b46,
 *     fn_01e12b50..fn_01e12fba, fn_01e1304a, fn_01e130bc)
 *   - Reset-cause diagnostics & timer IRQ registration (fn_01e13102+C48
 *     fn_01e13136, fn_01e131d0)
 *   - MPU memory protection (fn_01e131ee+C49 fn_01e13218, fn_01e1321c,
 *     fn_01e13298 [varargs], fn_01e1338a)
 *   - Early boot heap/VMM/P11/PMU/wakeup pin setup (fn_01e13402, fn_01e1340c,
 *     fn_01e1351a+C50 fn_01e13540, fn_01e13548, fn_01e137d6, fn_01e13bb2)
 *
 * Already-replaced gates in this address span (defined in fuel_lut.c /
 * lowpower.c / etc.) are intentionally omitted: fn_01e123d2, fn_01e123d4,
 * fn_01e1271e, fn_01e12ae0, fn_01e12b4c, fn_01e12e78, fn_01e12fb6,
 * fn_01e12fe8, fn_01e1302e, fn_01e1303c, fn_01e130f2, fn_01e1378e,
 * fn_01e1379a, fn_01e137a8, fn_01e137c8.
 */

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

/* --------------------------------------------------------------------------
 * External firmware functions & linker symbols
 * -------------------------------------------------------------------------- */
extern uint32_t fn_01e0049e(uint32_t ch);
extern void     fn_01e0062e(void);
extern void     fn_01e008fc(void);
extern uint32_t fn_01e01e62(const void *buf, uint32_t len);
extern void     fn_01e01e9a(void *dst, uint32_t len, uint32_t flash_off);
extern void     fn_01e02040(void *bank);
extern uint32_t fn_01e0209e(void);
extern void     fn_01e020d0(const void *src, uint32_t len, uint32_t flash_off);
extern void     fn_01e0214e(void);
extern void     fn_01e021ea(void);
extern void     fn_01e02314(void);
extern void     fn_01e0259a(uint32_t a0);
extern void     fn_01e03a40(uint32_t a0);
extern void     fn_01e05bec(uint32_t id);
extern void     fn_01e0e380(uint32_t id);
extern void     fn_01e0ee86(void);
extern void     fn_01e12304(uint32_t a0, uint32_t pin, uint32_t edge);
extern void     fn_01e1235e(uint32_t idx, uint32_t arg1);
extern void     fn_01e130f2(void);
extern uint64_t fn_01e2b926(uint64_t a, uint64_t b);
extern uint64_t fn_01e2baae(uint64_t a, uint64_t b);
extern uint64_t fn_01e2bcb6(uint64_t a, uint64_t b);
extern uint32_t fn_01e32430(void (*cb)(void), uint32_t a1, uint32_t a2);
extern void     fn_01e32592(uint32_t arg, void (*cb)(void), uint32_t ms);
extern void     fn_01e325b2(uint32_t id, uint32_t ms);
extern void     fn_01e326bc(void);
extern void     fn_01e32776(void);
extern void    *fn_01e32b3a(uint32_t size);
extern void     fn_01e32b90(void *ptr);
extern void     fn_01e32d0c(uint32_t irq, uint32_t prio, uint32_t handler);
extern void     fn_01e33ab8(void);
extern void     fn_01e33aea(void);
extern void     fn_01e33cc6(const void *evt);
extern void    *fn_01e34288(const char *path, const char *mode);
extern void     fn_01e34376(void *fh, void *info_out);
extern void     fn_01e3444a(void *fh);
extern void     fn_01e44926(void);
extern void     fn_01e44932(void);
extern void     fn_02005860(void);
extern void     fn_02005864(void);
extern void     fn_0200587e(void);
extern const uint8_t *fn_02005cfc(uint32_t flash_off);
extern uint32_t fn_020066c2(void);
extern uint32_t fn_02006c06(void);

extern char _start[];
extern char __data_lma_start[];
extern char __weak_undef_0[];
extern char fn_02005640[];
extern char L_code_02006fa0[];

/* --------------------------------------------------------------------------
 * External rodata symbols
 * -------------------------------------------------------------------------- */
extern const char    ro_01e3779a[];
extern const char    ro_01e377a2[];
extern const char    ro_01e377a9[];
extern const char    ro_01e377ba[];
extern const char    ro_01e377d6[];
extern const char    ro_01e377de[];
extern const char    ro_01e377df[];
extern const void *const ro_01e38c50[];
extern const uint8_t ro_01e38ce8[];
extern const uint8_t ro_01e38d40[];
extern const uint8_t ro_01e390e0[];
extern const uint8_t ro_01e390ea[];
extern const uint8_t ro_01e390f4[];
extern const uint8_t ro_01e390fe[];
extern const uint8_t ro_01e39103[];
extern const uint8_t ro_01e39108[];

/* Forward declarations for internal refs */
void fn_01e12ae4(void);

/* --------------------------------------------------------------------------
 * fn_01e12378 (+ C42 fn_01e12380) / fn_01e12386 / fn_01e123a4 / fn_01e123d6
 * -------------------------------------------------------------------------- */
void fn_01e12378(uint32_t enable)
{
    if (enable == 0u) {
        fn_01e05bec(4u);
        return;
    }
    fn_01e0e380(4u);
}

void fn_01e12380(void) {}

void fn_01e12386(void)
{
    uint8_t *s38 = g_ram_38b0;
    *(uint32_t *)(void *)(s38 + 460u) = *(volatile uint32_t *)(uintptr_t)0x001e5614u;
    *(uint32_t *)(void *)(s38 + 464u) = *(volatile uint32_t *)(uintptr_t)0x001e2000u;
}

void fn_01e123a4(void)
{
    uint8_t *s38 = g_ram_38b0;
    *(volatile uint32_t *)(uintptr_t)0x001e5614u = *(uint32_t *)(void *)(s38 + 460u);
    *(volatile uint32_t *)(uintptr_t)0x001e5008u &= ~32u;
    volatile uint32_t *t = (volatile uint32_t *)(uintptr_t)0x001e2000u;
    t[2] = 0xffffffffu;
    t[0] = *(uint32_t *)(void *)(s38 + 464u);
    t[0] |= 13312u;
}

void fn_01e123d6(void)
{
    volatile uint32_t *tmr = (volatile uint32_t *)(uintptr_t)0x001e0500u;
    uint32_t *dst = (uint32_t *)(void *)g_ram_3a84;
    dst[0] = tmr[1];
    dst[1] = tmr[2];
    dst[2] = tmr[0];
}

/* --------------------------------------------------------------------------
 * fn_01e123f0: hardware timer tick ISR (MUST use interrupt attribute -> rti)
 * -------------------------------------------------------------------------- */
void __attribute__((interrupt(""))) fn_01e123f0(void)
{
    *(volatile uint32_t *)(uintptr_t)0x001e0500u |= 16384u;
    uint8_t *s38 = g_ram_38b0;
    *(uint32_t *)(void *)(s38 + 480u) += 1u;
    *(uint32_t *)(void *)(s38 + 488u) += *(uint32_t *)(void *)(s38 + 484u);
    fn_01e326bc();
    if (*(uint32_t *)(void *)(s38 + 492u) != 0u) {
        *(uint32_t *)(void *)(s38 + 492u) -= 1u;
    }
}

/* --------------------------------------------------------------------------
 * fn_01e12432 / fn_01e12450 / fn_01e12454 / fn_01e12472 / fn_01e12496
 * -------------------------------------------------------------------------- */
void fn_01e12432(void)
{
    uint8_t *s38 = g_ram_38b0;
    if (s38[496] != 0u) {
        volatile uint32_t *tmr = (volatile uint32_t *)(uintptr_t)0x001e0500u;
        *(uint32_t *)(void *)(s38 + 500u) = tmr[1];
        tmr[0] = 0u;
    }
}

void fn_01e12450(void)
{
    fn_01e008fc();
}

void fn_01e12454(void)
{
    uint8_t *s38 = g_ram_38b0;
    if (s38[496] != 0u) {
        volatile uint32_t *tmr = (volatile uint32_t *)(uintptr_t)0x001e0500u;
        *(uint32_t *)(void *)(s38 + 500u) = tmr[1];
        tmr[0] = 0u;
    }
}

void fn_01e12472(uint32_t a0, uint32_t us)
{
    (void)a0;
    uint8_t *s38 = g_ram_38b0;
    *(uint32_t *)(void *)(s38 + 488u) += us / 1000u;
    fn_01e008fc();
    fn_01e326bc();
}

void fn_01e12496(void)
{
    __asm__ volatile("trigger" ::: "memory");
    *(volatile uint8_t *)(uintptr_t)0x001a184au = 171u;
    fn_0200587e();
}

/* --------------------------------------------------------------------------
 * fn_01e124a8 (+ C43 fn_01e124c2) / fn_01e124c6 / fn_01e1272c /
 * fn_01e127f8 (+ C44 fn_01e12926): flash VM storage
 * -------------------------------------------------------------------------- */
uint32_t fn_01e124a8(uint32_t flash_off, uint32_t len)
{
    const uint8_t *p = fn_02005cfc(flash_off);
    while (len != 0u) {
        if (*p++ != 255u) {
            return 0u;
        }
        len--;
    }
    return 1u;
}

void fn_01e124c2(void) {}

uint32_t fn_01e124c6(void)
{
    rom_os_mutex_pend(g_ram_41a0, -1);
    uint8_t *info = g_ram_4024;
    uint32_t base = *(uint32_t *)(void *)(info + 4u);
    uint8_t  mode = info[0];
    uint32_t size = *(uint32_t *)(void *)(info + 12u);
    rom_os_mutex_post(g_ram_41a0);

    if (size >= 16384u) {
        size = 16384u;
    }

    uint8_t *vm = g_ram_4b70;
    uint8_t  flags = vm[365];
    if ((flags & 1u) != 0u || size < 512u) {
        fn_0200587e();
        return 0u;
    }

    uint8_t small = (mode == 1u && (size >> 14) == 0u) ? 4u : 0u;
    vm[365] = (uint8_t)((flags & (uint8_t)~4u) | small);

    uint32_t end = size + base;
    uint32_t aligned_base;
    uint32_t usable;
    if (small != 0u) {
        aligned_base = (base + 255u) & ~255u;
        usable = (end - aligned_base) & ~511u;
        if (usable >= 8192u) {
            usable = 8192u;
        }
    } else {
        aligned_base = (base + 4095u) & ~4095u;
        usable = (end - aligned_base) & ~8191u;
        if (usable >= 131072u) {
            usable = 131072u;
        }
    }

    rom_memset(vm + 24u, 0, 256u);
    uint32_t half = usable >> 1;
    *(uint32_t *)(void *)(vm + 0u)  = aligned_base;
    *(uint32_t *)(void *)(vm + 4u)  = half;
    *(uint32_t *)(void *)(vm + 12u) = aligned_base + half;
    *(uint32_t *)(void *)(vm + 16u) = half;
    vm[364] = 80u;
    fn_01e0259a(0u);

    uint32_t hdr0 = 0u;
    uint32_t hdr1 = 0u;
    fn_01e01e9a(&hdr0, 4u, *(uint32_t *)(void *)(vm + 0u));
    fn_01e01e9a(&hdr1, 4u, *(uint32_t *)(void *)(vm + 12u));

    if ((int32_t)hdr0 <= -2) {
        if (hdr0 == 3723405909u) {
            uint32_t tag = ((uint32_t)vm[365] >> 1) & 1u;
            fn_01e020d0(&tag, 4u, *(uint32_t *)(void *)(vm + 0u));
            vm[365] &= (uint8_t)~2u;
        } else if (hdr0 == 3723405909u + 4386u && hdr1 == 1437248085u) {
            vm[365] |= 2u;
        } else {
            fn_01e0214e();
        }
    } else if (hdr0 + 1u < 2u) {
        if (hdr1 == 1437248085u) {
            vm[365] |= 2u;
        } else {
            fn_01e0214e();
        }
    } else if (hdr0 == 1437248085u) {
        if (hdr1 == 3723405909u) {
            uint32_t tag = ((uint32_t)vm[365] >> 1) & 1u;
            fn_01e020d0(&tag, 4u, *(uint32_t *)(void *)(vm + 12u));
            vm[365] |= 2u;
        } else {
            vm[365] &= (uint8_t)~2u;
        }
    } else {
        fn_01e0214e();
    }

    uint32_t inactive = (~((uint32_t)vm[365] >> 1)) & 1u;
    uint8_t *inact_b  = vm + inactive * 12u;
    if (fn_01e124a8(*(uint32_t *)(void *)(inact_b + 0u),
                    *(uint32_t *)(void *)(inact_b + 4u)) == 0u) {
        fn_01e02040(inact_b);
    }

    uint32_t active = ((uint32_t)vm[365] >> 1) & 1u;
    uint8_t *act_b  = vm + active * 12u;
    uint32_t bstart = *(uint32_t *)(void *)(act_b + 0u);
    uint32_t bsize  = *(uint32_t *)(void *)(act_b + 4u);
    uint32_t cur    = bstart + 4u;
    uint32_t limit  = cur + bsize;

    for (;;) {
        uint8_t rec[4];
        fn_01e01e9a(rec, 4u, cur);
        uint32_t dlen = (((uint32_t)rec[2] | ((uint32_t)rec[3] << 8)) >> 4);
        uint32_t daddr = cur + 4u;
        uint8_t  crc = (uint8_t)fn_01e01e62(fn_02005cfc(daddr), dlen);
        if (rec[0] != crc) {
            break;
        }
        uint32_t id = (uint32_t)rec[1] | (((uint32_t)rec[2] & 0x0fu) << 8);
        *(uint16_t *)(void *)(vm + 24u + (id << 1)) = (uint16_t)(cur - bstart);
        cur = daddr + dlen;
        if (cur + 4u >= limit) {
            break;
        }
    }

    *(uint32_t *)(void *)(vm + 360u) = cur;
    active = ((uint32_t)vm[365] >> 1) & 1u;
    act_b  = vm + active * 12u;
    uint32_t tail_len = (*(uint32_t *)(void *)(act_b + 0u) - cur) +
                        *(uint32_t *)(void *)(act_b + 4u);
    if (fn_01e124a8(cur, tail_len) == 0u) {
        fn_01e021ea();
    }
    if (fn_01e0209e() != 0u) {
        fn_01e021ea();
    }
    rom_os_mutex_create(vm + 280u);
    vm[365] |= 1u;
    return 0u;
}

int32_t fn_01e1272c(uint32_t id, void *dst, uint32_t len)
{
    uint8_t *vm = g_ram_4b70;
    if ((vm[365] & 1u) == 0u) {
        return -250;
    }
    if (id > 127u) {
        return -256;
    }
    if (len == 0u) {
        return 0;
    }

    rom_os_mutex_pend(vm + 280u, -1);
    uint16_t *slot = (uint16_t *)(void *)(vm + 24u + (id << 1));
    uint32_t  off  = *slot;
    int32_t   ret  = -252;
    if (off != 0u) {
        uint32_t active = ((uint32_t)vm[365] >> 1) & 1u;
        uint32_t bstart = *(uint32_t *)(void *)(vm + active * 12u);
        uint8_t  rec[4];
        fn_01e01e9a(rec, 4u, bstart + off);

        active = ((uint32_t)vm[365] >> 1) & 1u;
        bstart = *(uint32_t *)(void *)(vm + active * 12u);
        off    = *slot;
        uint32_t dlen = (((uint32_t)rec[2] | ((uint32_t)rec[3] << 8)) >> 4) & 0xfffu;
        uint8_t  crc  = (uint8_t)fn_01e01e62(fn_02005cfc(bstart + off + 4u), dlen);
        if (rec[0] == crc) {
            uint32_t rlen = ((uint16_t)dlen > len) ? len : (uint16_t)dlen;
            active = ((uint32_t)vm[365] >> 1) & 1u;
            bstart = *(uint32_t *)(void *)(vm + active * 12u);
            off    = *slot;
            fn_01e01e9a(dst, (uint16_t)rlen, bstart + off + 4u);
            ret = (int32_t)(uint16_t)rlen;
        }
    }
    rom_os_mutex_post(vm + 280u);
    return ret;
}

int32_t fn_01e127f8(uint32_t id, const void *src, uint32_t len)
{
    uint8_t *vm = g_ram_4b70;
    if ((vm[365] & 1u) == 0u) {
        return -250;
    }
    if (id > 127u) {
        return -256;
    }
    if ((len >> 12) != 0u) {
        return -254;
    }

    fn_01e02314();
    void *tmp = fn_01e32b3a(len);
    if (tmp != NULL) {
        if ((uint16_t)fn_01e1272c(id, tmp, len) == len &&
            rom_memcmp(tmp, src, len) == 0) {
            /* Absorbed C44 fn_01e12926 */
            fn_01e32b90(tmp);
            return (int32_t)len;
        }
        fn_01e32b90(tmp);
    }

    rom_os_mutex_pend(vm + 280u, -1);
    uint8_t rec[4];
    rec[0] = (uint8_t)fn_01e01e62(src, len);
    rec[1] = (uint8_t)id;
    rec[2] = (uint8_t)(((id >> 8) & 0x0fu) | ((len & 0x0fu) << 4));
    rec[3] = (uint8_t)(len >> 4);

    uint32_t active = ((uint32_t)vm[365] >> 1) & 1u;
    uint32_t bstart = *(uint32_t *)(void *)(vm + active * 12u);
    uint32_t cur    = *(uint32_t *)(void *)(vm + 360u);
    if (cur <= bstart) {
        fn_0200587e();
        cur = *(uint32_t *)(void *)(vm + 360u);
    }

    active = ((uint32_t)vm[365] >> 1) & 1u;
    uint8_t *act_b = vm + active * 12u;
    if (cur - *(uint32_t *)(void *)(act_b + 0u) >=
        *(uint32_t *)(void *)(act_b + 4u)) {
        fn_0200587e();
        cur = *(uint32_t *)(void *)(vm + 360u);
    }

    active = ((uint32_t)vm[365] >> 1) & 1u;
    act_b  = vm + active * 12u;
    uint32_t avail = (*(uint32_t *)(void *)(act_b + 0u) +
                      *(uint32_t *)(void *)(act_b + 4u)) - cur;
    uint32_t need  = len + 4u;
    int32_t  ret   = -251;
    if (need <= avail) {
        fn_01e020d0(rec, 4u, cur);
        if (len != 0u) {
            fn_01e020d0(src, len, *(uint32_t *)(void *)(vm + 360u) + 4u);
        }
        active = ((uint32_t)vm[365] >> 1) & 1u;
        bstart = *(uint32_t *)(void *)(vm + active * 12u);
        cur    = *(uint32_t *)(void *)(vm + 360u);
        *(uint16_t *)(void *)(vm + 24u + (id << 1)) = (uint16_t)(cur - bstart);
        *(uint32_t *)(void *)(vm + 360u) = cur + need;
        ret = (int32_t)len;
    }

    rom_os_mutex_post(vm + 280u);
    return ret;
}

void fn_01e12926(void) {}

/* --------------------------------------------------------------------------
 * fn_01e12930 / fn_01e12954 (+ C45 fn_01e12966) / fn_01e1296e /
 * fn_01e129c4 (+ C46 fn_01e12aca) / fn_01e12ae4 (+ C47 fn_01e12b46)
 * -------------------------------------------------------------------------- */
void fn_01e12930(uint32_t key_val)
{
    uint32_t evt_w[6];
    uint8_t *evt = (uint8_t *)(void *)evt_w;
    *(uint16_t *)(void *)(evt + 0u)  = 4u;
    *(uint32_t *)(void *)(evt + 4u)  = 1095519488u;
    evt[8] = 0u;
    *(uint32_t *)(void *)(evt + 12u) = key_val;
    fn_01e33cc6(evt);
}

void fn_01e12954(void)
{
    uint8_t *s38 = g_ram_38b0;
    if (s38[216] == 0u) {
        /* Absorbed C45 fn_01e12966 */
        s38[216] = 1u;
        return;
    }
    fn_01e12930((uint32_t)s38[214]);
}

void fn_01e12966(void) {}

void fn_01e1296e(void)
{
    volatile uint8_t *m2p = (volatile uint8_t *)(uintptr_t)0x001a0f6fu;
    volatile uint8_t *tx  = (volatile uint8_t *)(uintptr_t)0x001a0fb3u;
    volatile uint8_t *irq = (volatile uint8_t *)(uintptr_t)0x001a1ff3u;

    uint8_t evt = m2p[1];
    if (evt == 1u) {
        fn_01e32592(0u, fn_01e12ae4, 10u);
    } else if (evt == 2u) {
        fn_01e03a40(0u);
        fn_01e12954();
    }

    fn_02005860();
    tx[0]  = 4u;
    irq[7] = 16u;
    for (;;) {
        __asm__ volatile("csync" ::: "memory");
        if ((irq[1] & 16u) != 0u && m2p[0] == 4u) {
            break;
        }
    }
    irq[0] = 16u;
    fn_02005864();
}

void __attribute__((interrupt(""))) fn_01e129c4(void)
{
    volatile uint8_t *irq  = (volatile uint8_t *)(uintptr_t)0x001a1ff3u;
    volatile uint8_t *psta = (volatile uint8_t *)(uintptr_t)0x001a18a8u;
    volatile uint8_t *pmu  = (volatile uint8_t *)(uintptr_t)0x001a1849u;

    uint8_t pend = irq[1];
    irq[0] = (uint8_t)(irq[0] | pend);

    uint8_t st = psta[0];
    if ((st & 1u) != 0u) {
        pmu[0] = (uint8_t)(pmu[0] | 64u);
    }

    uint8_t *s3a = g_ram_3ab0;
    if ((st & 2u) != 0u) {
        uint8_t lo = pmu[13];
        uint8_t hi = pmu[14];
        pmu[15] = lo;
        pmu[16] = hi;
        uint16_t mask = (uint16_t)((uint16_t)lo | ((uint16_t)hi << 8));
        if (mask != 0u) {
            uint8_t *cfg = g_ram_41f4;
            for (uint32_t i = 0u; i < 12u; i++) {
                if ((mask & (1u << i)) != 0u &&
                    pmu[119u + i] <= 30u &&
                    *(uint32_t *)(void *)(s3a + 8u) != 0u) {
                    fn_01e1235e(i & 0xffu, (uint32_t)cfg[i * 5u]);
                }
            }
        }
    }

    if ((st & 4u) != 0u) {
        uint8_t m0 = pmu[28];
        uint8_t m1 = pmu[29];
        pmu[30] = m0;
        pmu[31] = m1;
        for (uint32_t j = 0u; j < 2u; j++) {
            uint8_t m = (j != 0u) ? (uint8_t)(pmu[25] & m1) : (uint8_t)(pmu[24] & m0);
            if (m != 0u) {
                for (uint32_t k = 0u; k < 3u; k++) {
                    if ((m & (1u << k)) != 0u &&
                        *(uint32_t *)(void *)(s3a + 12u) != 0u) {
                        fn_01e12304(0u, (uint32_t)ro_01e39108[k], j);
                    }
                }
            }
        }
    }

    if ((pend & 4u) != 0u) {
        /* Absorbed C46 fn_01e12aca */
        uint32_t dbg;
        __asm__ volatile(
            "%0 = rets\n\t"
            "%0 = reti\n\t"
            "%0 = sp\n\t"
            "%0 = usp\n\t"
            "%0 = ssp"
            : "=r"(dbg));
        (void)dbg;
        for (;;) {
        }
    }

    if ((pend & 32u) != 0u) {
        fn_01e1296e();
    }
}

void fn_01e12aca(void) {}

void fn_01e12ae4(void)
{
    volatile uint8_t *m2p = (volatile uint8_t *)(uintptr_t)0x001a0f6fu;
    volatile uint8_t *tx  = (volatile uint8_t *)(uintptr_t)0x001a0fb3u;
    volatile uint8_t *irq = (volatile uint8_t *)(uintptr_t)0x001a1ff3u;

    fn_02005860();
    tx[0]  = 5u;
    irq[7] = 16u;
    for (;;) {
        __asm__ volatile("csync" ::: "memory");
        if ((irq[1] & 16u) != 0u && m2p[0] == 5u) {
            break;
        }
    }
    irq[0] = 16u;
    fn_02005864();

    uint32_t v = fn_02006c06();
    tx[15] = (uint8_t)v;
    tx[16] = (uint8_t)(v >> 8);

    fn_02005860();
    tx[0]  = 4u;
    irq[7] = 16u;
    for (;;) {
        __asm__ volatile("csync" ::: "memory");
        if ((irq[1] & 16u) != 0u && m2p[0] == 4u) {
            break;
        }
    }
    irq[0] = 16u;
    fn_02005864();

    if (m2p[2] != 0u) {
        /* Absorbed C47 fn_01e12b46 */
        fn_01e0ee86();
        for (;;) {
        }
    }
}

void fn_01e12b46(void) {}

/* --------------------------------------------------------------------------
 * LRC oscillator & low-power sleep timer calibration (fn_01e12b50..fn_01e12fba)
 * -------------------------------------------------------------------------- */
void fn_01e12b50(void)
{
    if (g_ram_3ab0[20] != 0u) {
        volatile uint32_t *reg = (volatile uint32_t *)(uintptr_t)0x001e3600u;
        *reg &= ~1u;
        *reg |= 64u;
    }
}

void fn_01e12b6c(uint32_t start)
{
    if (g_ram_3ab0[20] != 0u) {
        volatile uint32_t *reg = (volatile uint32_t *)(uintptr_t)0x001e3600u;
        *reg &= ~1u;
        *reg |= 64u;
        if (start != 0u) {
            *reg |= 1u;
        }
    }
}

void fn_01e12b8e(void)
{
    fn_01e12b6c(1u);
}

void fn_01e12b92(void)
{
    volatile uint32_t *reg = (volatile uint32_t *)(uintptr_t)0x001e3600u;
    if ((reg[0] & 1u) == 0u) {
        return;
    }
    while ((int8_t)(uint8_t)reg[0] > -1) {
    }
    uint32_t cnt = reg[1];
    uint8_t *s3a = g_ram_3ab0;
    if (s3a[20] != 0u) {
        reg[0] &= ~1u;
        reg[0] |= 64u;
    }
    if (cnt == 0u) {
        reg[0] |= 1u;
        return;
    }

    uint32_t prod = (uint32_t)g_ram_55dc[0] * 1000000u;
    uint64_t num  = ((uint64_t)(prod >> 27) << 32) | (uint64_t)(prod << 5);
    uint32_t val  = (uint32_t)fn_01e2baae(num, (uint64_t)cnt);
    *(uint32_t *)(void *)(s3a + 32u) = val;

    uint8_t  en = s3a[28];
    uint8_t  n  = (en != 0u) ? 20u : 0u;
    uint32_t *hist = (uint32_t *)(void *)g_ram_45a0;
    if (hist[0] != 0u) {
        int32_t last = (int32_t)(uint32_t)n - 1;
        for (int32_t i = 0; i < last; i++) {
            hist[i] = hist[i + 1];
        }
        hist[last] = val;
    } else if (en != 0u) {
        for (uint32_t i = 0u; i < (uint32_t)n; i++) {
            hist[i] = val;
        }
    }

    uint32_t sum = 0u;
    if (en != 0u) {
        for (uint32_t i = 0u; i < (uint32_t)n; i++) {
            sum += hist[i];
        }
    }
    *(uint32_t *)(void *)(s3a + 24u) = sum / (uint32_t)n;

    uint32_t lim = (en != 0u) ? 20u : 0u;
    uint8_t  c   = g_ram_3348[0];
    if ((uint32_t)c <= lim) {
        c = (uint8_t)(c + 1u);
        g_ram_3348[0] = c;
        if ((uint32_t)c == lim) {
            fn_01e325b2((uint32_t)g_ram_334a[0], 1000u);
        }
    }
    fn_01e12b6c(1u);
}

static uint32_t tk5_ceil_div_1e6(uint32_t hz, uint32_t us)
{
    uint64_t p = fn_01e2b926((uint64_t)hz, (uint64_t)us);
    uint64_t r = fn_01e2bcb6(p, 1000000ull);
    uint32_t q = (uint32_t)fn_01e2baae(p, 1000000ull);
    return q + ((r != 0ull) ? 1u : 0u);
}

void fn_01e12c80(void)
{
    uint8_t *s70 = g_ram_7020;
    uint32_t hz  = *(uint32_t *)(void *)(s70 + 800u) >> 6;
    *(uint32_t *)(void *)(s70 + 800u) = hz;

    volatile uint8_t *lrc = (volatile uint8_t *)(uintptr_t)0x001a1fd3u;
    *lrc = (uint8_t)((*lrc & 252u) | 1u);
    *lrc = (uint8_t)(*lrc | 12u);

    *(uint32_t *)(void *)(s70 + 36u) = 3000u;
    uint32_t t0 = tk5_ceil_div_1e6(hz, 5100u);
    uint32_t t1 = tk5_ceil_div_1e6(hz, 3000u);
    *(uint32_t *)(void *)(s70 + 32u) = t0;
    *(uint32_t *)(void *)(s70 + 40u) = t1;
    *(uint32_t *)(void *)(s70 + 44u) = t1 + t0;
}

void fn_01e12d38(uint32_t mode)
{
    uint32_t t_us = 5100u;
    if (mode != 2u) {
        uint32_t cur = fn_01e0049e(196621u);
        uint32_t *prev_p = (uint32_t *)(void *)g_ram_55d8;
        g_ram_55d4[0] = 0u;
        int32_t diff = (int32_t)(cur - *prev_p);
        if (diff < 0) {
            diff = -diff;
        }
        if (diff >= 30) {
            g_ram_55d4[0] = 1u;
            *prev_p = cur;
            t_us = 9100u;
        }
        if (mode == 0u) {
            goto skip_lrc_sel;
        }
    }
    {
        volatile uint8_t *lrc = (volatile uint8_t *)(uintptr_t)0x001a1fd3u;
        *lrc = (uint8_t)((*lrc & 252u) | 2u);
        *lrc = (uint8_t)(*lrc & 243u);
    }

skip_lrc_sel:;
    uint8_t *s70 = g_ram_7020;
    uint32_t w_us = *(uint32_t *)(void *)(s70 + 808u) + 3800u;
    *(uint32_t *)(void *)(s70 + 36u) = w_us;
    if (fn_020066c2() != 0u) {
        w_us = *(uint32_t *)(void *)(s70 + 36u) + 2000u;
        *(uint32_t *)(void *)(s70 + 36u) = w_us;
    } else {
        w_us = *(uint32_t *)(void *)(s70 + 36u);
    }

    uint32_t hz = *(uint32_t *)(void *)(s70 + 800u);
    uint32_t t0 = tk5_ceil_div_1e6(hz, t_us);
    uint32_t t1 = tk5_ceil_div_1e6(hz, w_us);
    *(uint32_t *)(void *)(s70 + 32u) = t0;
    *(uint32_t *)(void *)(s70 + 40u) = t1;
    *(uint32_t *)(void *)(s70 + 44u) = t1 + t0;
}

uint32_t fn_01e12e3a(uint32_t *head)
{
    uint32_t *cur = (uint32_t *)(uintptr_t)head[0];
    if (cur == head) {
        return 0xffffffffu;
    }
    uint32_t min_v = 0xffffffffu;
    do {
        uint32_t *ops = (uint32_t *)(uintptr_t)cur[3];
        uint32_t v = 0xffffffffu;
        if (ops != NULL) {
            uint32_t (*query)(uint32_t) =
                (uint32_t (*)(uint32_t))(uintptr_t)ops[1];
            if (query != NULL) {
                v = query(cur[2]);
                if (v == 0u) {
                    return 0u;
                }
            }
        }
        if (v < min_v) {
            min_v = v;
        }
        cur = (uint32_t *)(uintptr_t)cur[0];
    } while (cur != head);
    return (min_v == 0xffffffffu) ? 0u : min_v;
}

void fn_01e12e86(void)
{
    volatile uint8_t *lrc = (volatile uint8_t *)(uintptr_t)0x001a1fd3u;
    *lrc = (uint8_t)(*lrc | 64u);
    while ((int8_t)*lrc > -1) {
    }
}

uint32_t fn_01e12e9c(uint32_t us)
{
    uint8_t *s70 = g_ram_7020;
    uint64_t p   = fn_01e2b926((uint64_t)*(uint32_t *)(void *)(s70 + 800u),
                               (uint64_t)us);
    uint32_t ticks = (uint32_t)fn_01e2baae(p, 1000000ull);
    if (ticks < *(uint32_t *)(void *)(s70 + 44u)) {
        return 0u;
    }
    uint32_t wake = ticks - *(uint32_t *)(void *)(s70 + 40u);
    volatile uint8_t *tmr = (volatile uint8_t *)(uintptr_t)0x001a1fd1u;
    tmr[10] = (uint8_t)(wake >> 24);
    tmr[9]  = (uint8_t)(wake >> 16);
    tmr[8]  = (uint8_t)(wake >> 8);
    tmr[7]  = (uint8_t)wake;
    tmr[6]  = (uint8_t)(ticks >> 24);
    tmr[5]  = (uint8_t)(ticks >> 16);
    tmr[4]  = (uint8_t)(ticks >> 8);
    tmr[3]  = (uint8_t)ticks;
    tmr[0]  = (uint8_t)(tmr[0] | 1u);
    return 1u;
}

uint32_t fn_01e12ef8(uint32_t ticks)
{
    uint64_t p = fn_01e2b926((uint64_t)ticks, 1000000ull);
    uint32_t hz = *(uint32_t *)(void *)(g_ram_7020 + 800u);
    return (uint32_t)fn_01e2baae(p, (uint64_t)hz);
}

uint32_t fn_01e12f1a(void)
{
    volatile uint8_t *p = (volatile uint8_t *)(uintptr_t)0x001a1fd4u;
    uint32_t v = (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
                 ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
    return fn_01e12ef8(v);
}

void fn_01e12f36(uint32_t *head, uint32_t arg1)
{
    uint32_t *cur = (uint32_t *)(uintptr_t)head[0];
    if (cur != head) {
        do {
            uint32_t *ops = (uint32_t *)(uintptr_t)cur[3];
            if (ops != NULL) {
                void (*fn)(uint32_t) = (void (*)(uint32_t))(uintptr_t)ops[2];
                if (fn != NULL) {
                    fn(cur[2]);
                }
            }
            cur = (uint32_t *)(uintptr_t)cur[0];
        } while (cur != head);
        cur = (uint32_t *)(uintptr_t)head[0];
    }
    if (cur != head) {
        do {
            uint32_t *ops = (uint32_t *)(uintptr_t)cur[3];
            if (ops != NULL) {
                void (*fn)(uint32_t, uint32_t) =
                    (void (*)(uint32_t, uint32_t))(uintptr_t)ops[3];
                if (fn != NULL) {
                    fn(cur[2], arg1);
                }
            }
            cur = (uint32_t *)(uintptr_t)cur[0];
        } while (cur != head);
    }
}

void fn_01e12f70(void)
{
    volatile uint32_t *reg = (volatile uint32_t *)(uintptr_t)0x001e1100u;
    reg[0] |= 64u;
    reg[0] = (reg[0] & 0xffff8fffu) | 16384u;
    reg[0] = (reg[0] & 0xfffffff1u) | 12u;
    reg[0] = (reg[0] & 0xfffff1ffu) | 1792u;
    reg[0] |= 64u;
    reg[0] |= 1u;
    while ((int8_t)(uint8_t)reg[0] > -1) {
    }
    (void)reg[1];
    reg[0] &= ~1u;
}

uint32_t fn_01e12fba(void)
{
    volatile uint8_t *p = (volatile uint8_t *)(uintptr_t)0x001a1fd3u;
    p[0] = (uint8_t)(p[0] | 64u);
    __asm__ volatile("nop\n\tnop" ::: "memory");
    while ((int8_t)p[0] > -1) {
    }
    uint32_t v = (uint32_t)p[9] | ((uint32_t)p[10] << 8) |
                 ((uint32_t)p[11] << 16) | ((uint32_t)p[12] << 24);
    return fn_01e12ef8(v);
}

/* --------------------------------------------------------------------------
 * fn_01e1304a / fn_01e130bc / fn_01e13102 (+ C48 fn_01e13136) / fn_01e131d0
 * -------------------------------------------------------------------------- */
uint32_t fn_01e1304a(void **out_ptr)
{
    uint8_t *s3e = g_ram_3ea0;
    if (s3e[375] == 0u) {
        volatile uint32_t *sfc = (volatile uint32_t *)(uintptr_t)0x001e1c00u;
        *sfc &= ~8u;
        *sfc &= 0xfffff3ffu;
        *sfc |= 24576u;
        *(volatile uint32_t *)(uintptr_t)0x001e5414u &= 0xfff7ffffu;
        rom_os_mutex_create(g_ram_41a0);
        s3e[375] = 1u;
    }
    if (out_ptr != NULL) {
        uint8_t *s3c = g_ram_3cb0;
        *out_ptr = s3c + 216u;
        *(void **)(void *)(s3c + 232u) = s3e + 356u;
    }
    return 0u;
}

void fn_01e130bc(void)
{
    volatile uint32_t *st = (volatile uint32_t *)(uintptr_t)0x001e3e04u;
    while ((*st & 32u) == 0u || (*st & 64u) == 0u) {
    }
    volatile uint8_t *key = (volatile uint8_t *)(uintptr_t)0x001a1f80u;
    do {
        *key = 255u;
        *key = 238u;
        *key = 171u;
        *key = 14u;
        *key = 85u;
    } while ((*st & 1u) == 0u);
}

void fn_01e13102(void)
{
    uint32_t *rst_p = (uint32_t *)(void *)(g_ram_3ab0 + 4u);
    *rst_p = 0u;

    volatile uint8_t *p1a1ff4 = (volatile uint8_t *)(uintptr_t)0x001a1ff4u;
    p1a1ff4[4] = (uint8_t)(p1a1ff4[4] & (uint8_t)~16u);

    volatile uint8_t *p1a1812 = (volatile uint8_t *)(uintptr_t)0x001a1812u;
    p1a1812[3] = (uint8_t)(p1a1812[3] & (uint8_t)~32u);

    volatile uint32_t *sys = (volatile uint32_t *)(uintptr_t)0x001e0000u;
    if ((int8_t)(uint8_t)sys[0] >= 0) {
        *rst_p |= 128u;
        return;
    }

    /* Absorbed C48 fn_01e13136 */
    sys[0] |= 64u;
    uint32_t src = sys[48];
    *rst_p |= (src & 0xffu);
    if ((src & 1u) != 0u) {
        if ((int8_t)p1a1812[1912] >= 0) {
            *rst_p |= 32768u;
        } else {
            volatile uint8_t *p1a1f8a = (volatile uint8_t *)(uintptr_t)0x001a1f8au;
            p1a1f8a[0] = (uint8_t)(p1a1f8a[0] | 64u);
            uint8_t s1 = p1a1f8a[4];
            *rst_p |= ((uint32_t)s1 << 8);
            if ((s1 & 4u) != 0u) {
                if ((int8_t)p1a1812[30] >= 0) {
                    *rst_p |= 8388608u;
                } else {
                    p1a1812[30] = (uint8_t)(p1a1812[30] | 64u);
                    uint8_t s2 = p1a1812[0];
                    *rst_p |= ((uint32_t)s2 << 16);
                    g_ram_38b0[34] = s2;
                    if ((s2 & 32u) != 0u) {
                        uint8_t tag = p1a1812[56];
                        if (tag == 171u) {
                            *rst_p |= 16777216u;
                            (void)p1a1812[56];
                            p1a1812[56] = 0u;
                        } else if (tag == 172u) {
                            *rst_p |= 33554432u;
                            (void)p1a1812[56];
                            p1a1812[56] = 0u;
                        }
                    }
                }
            }
        }
    }

    if ((src & 64u) != 0u && (p1a1ff4[0] & 32u) != 0u) {
        *rst_p |= 67108864u;
    }
}

void fn_01e13136(void) {}

uint32_t fn_01e131d0(void)
{
    *(volatile uint32_t *)(uintptr_t)0x001e0500u = 16384u;
    fn_01e32d0c(5u, 1u, (uint32_t)(uintptr_t)fn_01e123f0);
    return 0u;
}

/* --------------------------------------------------------------------------
 * MPU protection helpers (fn_01e131ee+C49 fn_01e13218, fn_01e1321c,
 * fn_01e13298 [varargs], fn_01e1338a)
 * -------------------------------------------------------------------------- */
int32_t fn_01e131ee(const char *name)
{
    uint32_t slen = rom_strlen(name);
    const uint8_t *tbl = ro_01e38d40;
    for (uint32_t i = 0u; i < 50u; i++) {
        if (rom_memcmp(tbl, name, slen) == 0) {
            /* Absorbed C49 fn_01e13218 */
            return (int32_t)tbl[16];
        }
        tbl += 17u;
    }
    return -1;
}

void fn_01e13218(void) {}

void fn_01e1321c(uint32_t idx, uint32_t tag, uint32_t pid,
                 uint32_t x, uint32_t r, uint32_t w)
{
    volatile uint32_t *reg = (volatile uint32_t *)(uintptr_t)(0x001b0300u + (idx << 2));
    uint32_t slot = tag - 48u;
    uint32_t bits;
    if (slot < 3u) {
        uint8_t s = (uint8_t)slot;
        reg[16] |= (pid << (s << 3));
        bits = ((r != 0u ? 1u : 0u) << (s + 9u)) |
               ((w != 0u ? 1u : 0u) << (s + 17u));
        reg[0] |= bits;
        return;
    }
    if (tag == 80u) {
        bits = ((r != 0u ? 1u : 0u) << 8) | ((w != 0u ? 1u : 0u) << 16);
        reg[0] |= bits;
    } else if (tag == 67u) {
        bits = (r != 0u ? 1u : 0u) |
               ((w != 0u ? 1u : 0u) << 1) |
               ((x != 0u ? 1u : 0u) << 2);
        reg[0] |= bits;
    }
}

void fn_01e13298(int32_t idx, uint32_t start, uint32_t end,
                 uint32_t extra, const char *fmt, ...)
{
    (void)extra;
    if (idx > 3) {
        return;
    }
    volatile uint32_t *lock = (volatile uint32_t *)(uintptr_t)0x001b03fcu;
    while ((*lock & 1u) == 0u) {
        *lock = 231u;
    }

    volatile uint32_t *base = (volatile uint32_t *)(uintptr_t)0x001b0300u;
    base[32 + idx] = start;
    base[48 + idx] = end;
    base[0  + idx] = 0u;
    base[16 + idx] = 0u;

    va_list ap;
    va_start(ap, fmt);

    uint8_t  cur_tag = 0u;
    uint32_t cur_id  = 0u;
    uint32_t flags   = 0u;
    const uint8_t *p = (const uint8_t *)fmt;

    while (*p != 0u) {
        int8_t c = (int8_t)*p;
        if (c <= 79) {
            if ((uint32_t)(c - 48) < 4u) {
                fn_01e1321c((uint32_t)idx, cur_tag, cur_id & 0xffu,
                            flags & 4u, flags & 2u, flags & 1u);
                cur_id  = va_arg(ap, uint32_t);
                cur_tag = (uint8_t)c;
                flags   = 0u;
            } else if (c == 67) {
                fn_01e1321c((uint32_t)idx, cur_tag, cur_id & 0xffu,
                            flags & 4u, flags & 2u, flags & 1u);
                cur_tag = (uint8_t)c;
                cur_id  = 0u;
                flags   = 0u;
            }
        } else if (c <= 118) {
            if (c == 80) {
                fn_01e1321c((uint32_t)idx, cur_tag, cur_id & 0xffu,
                            flags & 4u, flags & 2u, flags & 1u);
                cur_tag = (uint8_t)c;
                cur_id  = 0u;
                flags   = 0u;
            } else if (c == 114) {
                flags |= 2u;
            }
        } else {
            if (c == 119) {
                flags |= 1u;
            } else if (c == 120) {
                flags |= 4u;
            }
        }
        p++;
    }

    fn_01e1321c((uint32_t)idx, cur_tag, cur_id & 0xffu,
                flags & 4u, flags & 2u, flags & 1u);
    va_end(ap);

    while ((*lock & 1u) != 0u) {
        *lock = 231u;
    }
}

void fn_01e1338a(void)
{
    volatile uint32_t *dbg = (volatile uint32_t *)(uintptr_t)0x001be180u;
    dbg[16] = 2147483671u;
    dbg[0]  = 1u;
    dbg[27] = 1048576u;
    dbg[26] = 1114112u;

    uint32_t dc_sram = (uint32_t)(uintptr_t)fn_02005640 - 0x02000000u;
    uint32_t bss_end = (uint32_t)(uintptr_t)g_ram_7368;
    dbg[25] = dc_sram;
    dbg[24] = bss_end;
    dbg[23] = (uint32_t)(uintptr_t)_start;
    dbg[22] = (uint32_t)(uintptr_t)__data_lma_start;

    rom_memset(g_ram_0c50, 255, 64u);
    int32_t id0 = fn_01e131ee(ro_01e3779a);
    int32_t id1 = fn_01e131ee(ro_01e377a2);
    fn_01e13298(0, dc_sram, bss_end - 1u, 0u, ro_01e377a9, id0, id1);
}

/* --------------------------------------------------------------------------
 * fn_01e13402 / fn_01e1340c: early boot heap, VMM, canary & P33/MPU init
 * -------------------------------------------------------------------------- */
void fn_01e13402(void)
{
    rom_os_mutex_create(g_ram_32f4);
}

void fn_01e1340c(void)
{
    fn_01e0062e();
    *(volatile uint32_t *)(uintptr_t)0x001e2000u |= 4u;

    uint8_t *s3a = g_ram_3ab0;
    if (s3a[36] == 0u) {
        uint32_t heap_s = (uint32_t)(uintptr_t)g_ram_7368;
        uint32_t heap_e = (uint32_t)(uintptr_t)g_ram_fb60;
        s3a[36] = 1u;
        if ((int32_t)((heap_e - heap_s) >> 7) >= 1025) {
            fn_0200587e();
        }
        rom_pmalloc_init(heap_s, heap_e);
        rom_vmm_init_((uint32_t)(uintptr_t)__weak_undef_0, 2048u);

        uint8_t *p46 = g_ram_46f0;
        *(uint32_t *)(void *)(p46 + 260u) = 2097152u;
        *(uint32_t *)(void *)(p46 + 264u) = 2158592u;
        *(uint32_t *)(void *)(p46 + 268u) = 61440u;
        *(uint32_t *)(void *)(p46 + 272u) = 31457280u;
        *(uint16_t *)(void *)(p46 + 276u) = 480u;
        rom_memset(p46 + 280u, 0, 121u);

        uint32_t i = 0u;
        do {
            uint32_t *w = (uint32_t *)(void *)(p46 + 200u + ((i >> 3) & ~3u));
            *w |= (1u << (i & 31u));
            i++;
        } while (i < *(uint16_t *)(void *)(p46 + 274u));
    }

    rom_memset(g_ram_17a0, 90, 16u);
    rom_memset(g_ram_1fb0, 90, 16u);
    fn_01e130bc();
    fn_01e130f2();
    fn_01e44926();
    fn_01e44932();
    fn_01e33ab8();

    volatile uint8_t *p1a1811 = (volatile uint8_t *)(uintptr_t)0x001a1811u;
    (void)*p1a1811;
    (void)*p1a1811;
    (void)*p1a1811;
    uint8_t v = *p1a1811;
    *p1a1811 = (uint8_t)((v & 199u) | 16u);
    *p1a1811 = (uint8_t)(*p1a1811 | 1u);
    (void)*p1a1811;
    (void)*p1a1811;

    fn_01e13102();
    fn_01e32d0c(1u, 2u, (uint32_t)(uintptr_t)L_code_02006fa0 - 0x02000000u);
    fn_01e32776();
    fn_01e1338a();
    fn_01e13402();
}

/* --------------------------------------------------------------------------
 * fn_01e1351a (+ C50 fn_01e13540) / fn_01e13548: P11 boot & PMU init
 * -------------------------------------------------------------------------- */
void *fn_01e1351a(const void *ops)
{
    uint32_t *node = (uint32_t *)fn_01e32b3a(16u);
    if (node == NULL) {
        /* Absorbed C50 fn_01e13540 */
        fn_0200587e();
        return NULL;
    }
    node[3] = (uint32_t)(uintptr_t)ops;
    node[2] = 0u;

    uint32_t *head = (uint32_t *)(void *)(g_ram_7020 + 12u);
    uint32_t *tail = (uint32_t *)(uintptr_t)head[1];
    head[1] = (uint32_t)(uintptr_t)node;
    node[0] = (uint32_t)(uintptr_t)head;
    node[1] = (uint32_t)(uintptr_t)tail;
    tail[0] = (uint32_t)(uintptr_t)node;
    return node;
}

void fn_01e13540(void) {}

void fn_01e13548(void)
{
    volatile uint8_t *irq  = (volatile uint8_t *)(uintptr_t)0x001a1ff3u;
    volatile uint8_t *p813 = (volatile uint8_t *)(uintptr_t)0x001a1813u;
    uint8_t *s70 = g_ram_7020;

    irq[3]  = (uint8_t)(irq[3] & (uint8_t)~32u);
    p813[4] = (uint8_t)(p813[4] & (uint8_t)~2u);

    if (irq[1] != 0u) {
        irq[0] = irq[1];
    } else if (s70[53] == 0u) {
        s70[53] = 1u;
        volatile uint8_t *pf8a = (volatile uint8_t *)(uintptr_t)0x001a1f8au;
        pf8a[1] = (uint8_t)(pf8a[1] | 2u);
        pf8a[2] = (uint8_t)(pf8a[2] | 8u);
        pf8a[1] = (uint8_t)((pf8a[1] & 207u) | 16u);
        pf8a[1] = (uint8_t)(pf8a[1] | 8u);

        uint32_t info[9];
        rom_memset(info, 0, 36u);
        void *fh = fn_01e34288(ro_01e377ba, ro_01e377df);
        if (fh != NULL) {
            fn_01e34376(fh, info);
            uint32_t len = info[1];
            const uint8_t *src = (const uint8_t *)(uintptr_t)info[2];
            if (len >= 65537u) {
                fn_0200587e();
            }
            if (len != 0u) {
                volatile uint8_t *dst = (volatile uint8_t *)(uintptr_t)0x001a0000u;
                do {
                    *dst++ = *src++;
                } while (--len != 0u);
            }
            fn_01e3444a(fh);
            int32_t pid = fn_01e131ee(ro_01e377d6);
            fn_01e13298(3, 0x001a0000u, 0x001a0f69u,
                        (uint32_t)(uintptr_t)ro_01e377de, ro_01e377de, pid);
        }
        pf8a[0] = (uint8_t)(pf8a[0] | 32u);
        while ((pf8a[0] & 32u) != 0u) {
        }
    }

    fn_01e32d0c(10u, 0u, (uint32_t)(uintptr_t)fn_01e129c4);

    s70[51] = 4u;
    s70[54] = 0u;
    s70[64] = 4u;
    s70[55] = 0u;
    s70[56] = 0u;
    s70[73] = 0u;
    *(uint32_t *)(void *)(s70 + 808u) = 1000u;
    s70[76] = 4u;
    s70[71] = 0u;
    s70[72] = 0u;
    *(uint32_t *)(void *)(s70 + 804u) = 24000000u;
    *(uint32_t *)(void *)(s70 + 800u) = 32000u;
    s70[69] = 24u;
    s70[75] = 0u;

    volatile uint8_t *pfd1 = (volatile uint8_t *)(uintptr_t)0x001a1fd1u;
    pfd1[0] = 92u;
    pfd1[1] = 83u;
    pfd1[2] = 0u;
    p813[0] = 33u;
    p813[1] = 65u;

    uint8_t *s3a = g_ram_3ab0;
    s3a[20] = 1u;
    g_ram_3348[0] = 0u;
    s3a[28] = 1u;
    *(volatile uint32_t *)(uintptr_t)0x001e3600u &= 0xffffffc1u;

    volatile uint8_t *pfac = (volatile uint8_t *)(uintptr_t)0x001a0facu;
    pfac[0] = 31u;
    pfac[2] = (uint8_t)(50u  / (uint32_t)pfac[0]);
    pfac[3] = (uint8_t)(200u / (uint32_t)pfac[0]);
    pfac[4] = (uint8_t)(600u / (uint32_t)pfac[0]);

    fn_01e12b6c(1u);
    fn_01e12b92();
    pfac[0] = (uint8_t)(1000000u / *(uint32_t *)(void *)(s3a + 24u));
    pfac[2] = (uint8_t)(50u  / (uint32_t)pfac[0]);
    pfac[3] = (uint8_t)(200u / (uint32_t)pfac[0]);
    pfac[4] = (uint8_t)(600u / (uint32_t)pfac[0]);

    g_ram_334a[0] = (uint8_t)fn_01e32430(fn_01e12b92, 10u, 0u);

    uint8_t lrc_mode = s70[71];
    if (lrc_mode == 0u) {
        fn_01e12d38(2u);
    } else if (lrc_mode == 1u) {
        fn_01e12c80();
    }

    *(uint16_t *)(void *)(s70 + 812u) = 1284u;
    volatile uint8_t *p895 = (volatile uint8_t *)(uintptr_t)0x001a1895u;
    p895[0] = (uint8_t)(p895[0] & 199u);
    p895[0] = (uint8_t)((p895[0] & 248u) | 5u);
    p895[1] = (uint8_t)(p895[1] & (uint8_t)~64u);
    p895[1] = (uint8_t)(p895[1] | 128u);
    p895[1] = (uint8_t)(p895[1] | 24u);
    volatile uint8_t *p845 = (volatile uint8_t *)(uintptr_t)0x001a1845u;
    p845[0] = (uint8_t)(p845[0] & 248u);
    p895[8] = (uint8_t)(p895[8] & (uint8_t)~64u);

    *(void **)(void *)(s70 + 0u)  = s70;
    *(void **)(void *)(s70 + 4u)  = s70;
    *(void **)(void *)(s70 + 12u) = s70 + 12u;
    *(void **)(void *)(s70 + 16u) = s70 + 12u;

    if (s70[51] != 0u) {
        fn_01e33aea();
        *(void **)(void *)(g_ram_38b0 + 504u) = fn_01e1351a(ro_01e38ce8);
    }
}

/* --------------------------------------------------------------------------
 * fn_01e137d6 / fn_01e13bb2: wakeup-port configuration & PMU pin init
 * -------------------------------------------------------------------------- */
void fn_01e137d6(uint32_t idx, const uint8_t *cfg5, uint32_t is_io)
{
    uint8_t *dst = g_ram_4080 + idx * 5u + ((is_io != 0u) ? 368u : 428u);
    dst[0] = cfg5[0];
    dst[1] = cfg5[1];
    dst[2] = cfg5[2];
    dst[3] = cfg5[3];
    dst[4] = cfg5[4];

    uint8_t  pin = cfg5[4];
    int32_t  grp;
    if (pin <= 48u) {
        grp = (int32_t)(pin & 240u);
    } else if ((uint8_t)(pin - 53u) < 4u) {
        grp = 53;
    } else if ((uint8_t)(pin - 51u) < 2u) {
        grp = 51;
    } else {
        grp = 49;
    }

    volatile uint8_t *wk = (volatile uint8_t *)(uintptr_t)0x001a1850u;

    if (grp == 0 || grp == 16 || grp == 32 || grp == 48) {
        uint32_t port = (uint32_t)pin >> 4;
        if (port > 3u) {
            return;
        }
        uint32_t bit_i = pin & 15u;
        volatile uint32_t *gpio = NULL;
        uint8_t code = 0u;
        switch (port) {
        case 0u: {
            gpio = (volatile uint32_t *)(uintptr_t)0x001e5000u;
            uint32_t k = 0u;
            for (; k <= 9u; k++) {
                if (ro_01e390e0[k] == bit_i) {
                    code = ro_01e390ea[k];
                    break;
                }
            }
            if (k > 9u) {
                fn_0200587e();
            }
            break;
        }
        case 1u: {
            gpio = (volatile uint32_t *)(uintptr_t)0x001e5100u;
            uint32_t k = 0u;
            for (; k <= 9u; k++) {
                if (ro_01e390e0[k] == bit_i) {
                    code = ro_01e390f4[k];
                    break;
                }
            }
            if (k > 9u) {
                fn_0200587e();
            }
            break;
        }
        case 2u: {
            gpio = (volatile uint32_t *)(uintptr_t)0x001e5300u;
            uint32_t k = 0u;
            for (; k <= 4u; k++) {
                if (ro_01e390fe[k] == bit_i) {
                    code = ro_01e39103[k];
                    break;
                }
            }
            if (k > 4u) {
                fn_0200587e();
            }
            break;
        }
        case 3u:
            gpio = (volatile uint32_t *)(uintptr_t)0x001e5900u;
            code = 30u;
            if (bit_i != 0u) {
                fn_0200587e();
            }
            break;
        default:
            return;
        }

        uint32_t bmask = 1u << bit_i;
        gpio[2] |= bmask;
        gpio[3] |= bmask;
        gpio[8] |= bmask;
        uint32_t imask = 1u << idx;
        if (cfg5[1] != 0u) {
            if (cfg5[0] != 0u) {
                gpio[4] |= bmask;
                gpio[5] &= ~bmask;
            }
            wk[3] = (uint8_t)(wk[3] | (imask >> 8));
            wk[2] = (uint8_t)(wk[2] | (uint8_t)imask);
        } else {
            if (cfg5[0] != 0u) {
                gpio[4] &= ~bmask;
                gpio[5] |= bmask;
            }
            wk[3] = (uint8_t)(wk[3] & (uint8_t)~(imask >> 8));
            wk[2] = (uint8_t)(wk[2] & (uint8_t)~(uint8_t)imask);
        }
        wk[112u + idx] = code;
        wk[9] = (uint8_t)(imask >> 8);
        wk[8] = (uint8_t)imask;
        wk[1] = (uint8_t)(wk[1] | (imask >> 8));
        wk[0] = (uint8_t)(wk[0] | (uint8_t)imask);
        return;
    }

    if (grp == 49 || grp == 51) {
        uint32_t u = (uint32_t)(pin - 49u);
        uint32_t imask = 1u << idx;
        uint8_t  im_hi = (uint8_t)(imask >> 8);
        uint8_t  code  = 0u;
        volatile uint32_t *usb = (volatile uint32_t *)(uintptr_t)0x001e5400u;
        switch (u) {
        case 0u:
            usb[0] |= 1024u;
            usb[0] |= 4u;
            if (cfg5[1] != 0u) {
                if (cfg5[0] != 0u) {
                    usb[0] |= 16u;
                    usb[0] &= ~64u;
                }
                wk[3] |= im_hi;
                wk[2] |= (uint8_t)imask;
            } else {
                if (cfg5[0] != 0u) {
                    usb[0] &= ~16u;
                    usb[0] |= 64u;
                }
                wk[3] &= (uint8_t)~im_hi;
                wk[2] &= (uint8_t)~(uint8_t)imask;
            }
            code = 26u;
            break;
        case 1u:
            usb[0] |= 2048u;
            usb[0] |= 8u;
            if (cfg5[1] != 0u) {
                if (cfg5[0] != 0u) {
                    usb[0] |= 32u;
                    usb[0] &= ~128u;
                }
                wk[3] |= im_hi;
                wk[2] |= (uint8_t)imask;
            } else {
                if (cfg5[0] != 0u) {
                    usb[0] &= ~32u;
                    usb[0] |= 128u;
                }
                wk[3] &= (uint8_t)~im_hi;
                wk[2] &= (uint8_t)~(uint8_t)imask;
            }
            code = 27u;
            break;
        case 2u:
            usb[9] |= 1024u;
            usb[9] |= 4u;
            if (cfg5[1] != 0u) {
                if (cfg5[0] != 0u) {
                    usb[9] |= 16u;
                    usb[9] &= ~64u;
                }
                wk[3] |= im_hi;
                wk[2] |= (uint8_t)imask;
            } else {
                if (cfg5[0] != 0u) {
                    usb[9] &= ~16u;
                    usb[9] |= 64u;
                }
                wk[3] &= (uint8_t)~im_hi;
                wk[2] &= (uint8_t)~(uint8_t)imask;
            }
            code = 28u;
            break;
        case 3u:
            usb[9] |= 2048u;
            usb[9] |= 8u;
            if (cfg5[1] != 0u) {
                if (cfg5[0] != 0u) {
                    usb[9] |= 32u;
                    usb[9] &= ~128u;
                }
                wk[3] |= im_hi;
                wk[2] |= (uint8_t)imask;
            } else {
                if (cfg5[0] != 0u) {
                    usb[9] &= ~32u;
                    usb[9] |= 128u;
                }
                wk[3] &= (uint8_t)~im_hi;
                wk[2] &= (uint8_t)~(uint8_t)imask;
            }
            code = 29u;
            break;
        default:
            fn_0200587e();
            code = 0u;
            break;
        }
        wk[112u + idx] = code;
        wk[9] = im_hi;
        wk[8] = (uint8_t)imask;
        wk[1] |= im_hi;
        wk[0] |= (uint8_t)imask;
        return;
    }

    if (grp == 53) {
        uint32_t ch = idx;
        if (pin == 53u) {
            ch = 2u;
        } else if (pin == 56u) {
            ch = 0u;
        } else if (pin == 55u) {
            ch = 1u;
        } else {
            fn_0200587e();
        }
        wk[48u + ch] = cfg5[3];
        uint8_t b = (uint8_t)(1u << ch);
        wk[16] |= b;
        wk[23] |= b;
        wk[24] |= b;
        if (cfg5[1] == 1u) {
            wk[18] |= b;
            wk[17] = (uint8_t)(wk[17] & (uint8_t)~b);
        } else if (cfg5[1] == 2u) {
            wk[17] |= b;
            wk[18] |= b;
        } else {
            wk[18] = (uint8_t)(wk[18] & (uint8_t)~b);
            wk[17] |= b;
        }
        return;
    }

    fn_0200587e();
}

void fn_01e13bb2(void)
{
    volatile uint32_t *pa  = (volatile uint32_t *)(uintptr_t)0x001e500cu;
    volatile uint32_t *pb  = (volatile uint32_t *)(uintptr_t)0x001e510cu;
    volatile uint32_t *pc  = (volatile uint32_t *)(uintptr_t)0x001e530cu;
    volatile uint32_t *usb = (volatile uint32_t *)(uintptr_t)0x001e5400u;

    pa[0] = 0u; pa[5] = 0u;
    pb[0] = 0u; pb[5] = 6u;
    pc[0] = 6u; pc[5] = 0u;
    *(volatile uint32_t *)(uintptr_t)0x001e1800u = 0u;
    usb[0] &= ~512u;
    usb[0] &= ~2048u;
    usb[0] &= ~256u;
    usb[0] &= ~1024u;
    *(volatile uint32_t *)(uintptr_t)0x001e5a00u = 0u;
    usb[9] &= ~512u;
    usb[9] &= ~2048u;
    usb[9] &= ~256u;
    usb[9] &= ~1024u;

    volatile uint8_t *p848 = (volatile uint8_t *)(uintptr_t)0x001a1848u;
    volatile uint8_t *p8a4 = (volatile uint8_t *)(uintptr_t)0x001a18a4u;
    if ((p848[0] & 1u) != 0u) {
        uint8_t v = p8a4[28];
        if ((uint8_t)(v - 1u) <= 9u) {
            uint32_t m = 1u << (v - 1u);
            pa[0] |= m;
            pa[5] |= m;
        } else if ((uint8_t)(v - 11u) <= 9u) {
            uint32_t m = 1u << (v - 11u);
            pb[0] |= m;
            pb[5] |= m;
        } else if ((uint8_t)(v - 21u) <= 4u) {
            uint32_t m = 1u << (v - 21u);
            pc[0] |= m;
            pc[5] |= m;
        } else {
            switch (v - 26u) {
            case 0u: usb[0] |= 256u; usb[0] |= 1024u; break;
            case 1u: usb[0] |= 512u; usb[0] |= 2048u; break;
            case 2u: usb[9] |= 256u; usb[9] |= 1024u; break;
            case 3u: usb[9] |= 512u; usb[9] |= 2048u; break;
            default: break;
            }
        }
    }

    *(const void *const **)(void *)(g_ram_3ab0 + 16u) = ro_01e38c50;
    (void)p8a4[4];
    uint16_t wk_st = (uint16_t)((uint16_t)p848[14] | ((uint16_t)p848[15] << 8));
    *(uint16_t *)(void *)(g_ram_38b0 + 80u) = wk_st;
    (void)p848[29];
    (void)p848[30];
    (void)*(volatile uint8_t *)(uintptr_t)0x001a14a8u;

    fn_02005860();
    __asm__ volatile("csync" ::: "memory");

    for (uint32_t i = 0u; i < 12u; i++) {
        const uint8_t *cfg = (const uint8_t *)ro_01e38c50[i];
        if (cfg != NULL) {
            fn_01e137d6(i & 0xffu, cfg, 1u);
        }
    }
    for (uint32_t i = 0u; i < 3u; i++) {
        const uint8_t *cfg = (const uint8_t *)ro_01e38c50[12u + i];
        if (cfg != NULL) {
            fn_01e137d6(i & 0xffu, cfg, 0u);
        }
    }

    p848[16] = 255u;
    p848[17] = 255u;
    p848[31] = 255u;
    p848[32] = 255u;
    fn_02005864();

    volatile uint8_t *pff6 = (volatile uint8_t *)(uintptr_t)0x001a1ff6u;
    pff6[0] = (uint8_t)(pff6[0] | 32u);
    p8a4[0] = 0u;
    volatile uint8_t *p8d0 = (volatile uint8_t *)(uintptr_t)0x001a18d0u;
    p8d0[0] = 0u;
    p8d0[1] = 0u;
    p8d0[2] = 0u;
    p8d0[3] = 0u;
    p8d0[4] = 0u;
}

#else /* TK5_HOST_TEST */
typedef int tk5_board_hal_pmu_host_stub_t;
#endif /* !TK5_HOST_TEST */
