/*
 * TK5 OEM USERLOG, RTC P11 bridge, FatFS history slots, and sleep-event FS.
 * Dissolves the 49 unreplaced gates of Slice S04 in asm/reloc/10_text1_tu00.S
 * (lines 7119..10470, 0x01e03998..0x01e04fb2) into native C with stock parity.
 */

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

#define TK5_CSYNC() __asm__ volatile("csync" ::: "memory")

/* P11 RTC shared mailbox / control MMIO registers */
#define TK5_P11_RTC_BASE   0x001A0FB3u /* 1707955 */
#define TK5_P11_RTC_CTRL   0x001A1FF3u /* base + 4160 */
#define TK5_P11_RTC_ACK    0x001A0F6Fu /* ctrl - 4228 */

/* Stock rodata strings & tables (asm/reloc/20_rodata.S) */
extern const char ro_01e36322[];
extern const char ro_01e36339[];
extern const char ro_01e36366[];
extern const char ro_01e3637d[];
extern const char ro_01e36392[];
extern const char ro_01e363b7[];
extern const char ro_01e363c6[];
extern const char ro_01e363ca[];
extern const char ro_01e363da[];
extern const char ro_01e363df[];
extern const char ro_01e363e4[];
extern const char ro_01e363e9[];
extern const char ro_01e364d2[];
extern const char ro_01e364e4[];
extern const char ro_01e364e7[];
extern const char ro_01e364ec[];
extern const char ro_01e36638[];
extern const char ro_01e36662[];
extern const char ro_01e3667e[];
extern const char ro_01e366b0[];
extern const char ro_01e366e0[];
extern const char ro_01e36711[];
extern const char ro_01e36740[];
extern const char ro_01e36770[];
extern const char ro_01e3679e[];
extern const char ro_01e367d0[];
extern const char ro_01e36800[];
extern const char ro_01e36825[];
extern const char ro_01e3683b[];
extern const char ro_01e36856[];
extern const char ro_01e36860[];
extern const char ro_01e36879[];
extern const char ro_01e368a9[];
extern const char ro_01e368ca[];
extern const char ro_01e368e9[];
extern const char ro_01e36bab[];
extern const char ro_01e36bca[];
extern const char ro_01e36bcd[];
extern const char ro_01e36c2e[];
extern const char ro_01e36c5d[];
extern const char ro_01e37184[];
extern const char ro_01e3719c[];
extern const char ro_01e371c8[];
extern const char ro_01e371ef[];
extern const char ro_01e37213[];
extern const char ro_01e37226[];
extern const char ro_01e374de[];
extern const char ro_01e376fd[];
extern const char ro_01e37962[];
extern const char ro_01e37973[];
extern const char ro_01e3797f[];
extern const uint8_t ro_01e38818[];

/* External firmware / SDK callees */
extern void     fn_01e00e50(uint32_t msg);
extern void     fn_01e023ae(void);
extern uint32_t fn_01e023bc(uint32_t cmd, uint32_t addr);
extern void     fn_01e02e62(uint32_t cmd);
extern void     fn_01e03842(void);
extern void     fn_01e03886(const char *fmt, ...);
extern uint32_t fn_01e03924(uint32_t days, uint16_t *out);
extern uint32_t fn_01e03a9e(const uint16_t *ymd);
extern uint32_t fn_01e03c56(const uint8_t *dt);
extern uint32_t fn_01e03d44(uint8_t *out, uint32_t ts);
extern void     fn_01e03e54(uint8_t *out);
extern uint32_t fn_01e04076(void);
extern uint8_t  fn_01e040ae(void);
extern void     fn_01e042be(void);
extern uint32_t fn_01e0437e(const uint8_t *p);
extern uint32_t fn_01e04396(uint32_t b0, uint32_t b1, uint32_t b2);
extern void     fn_01e043a6(uint32_t v, uint8_t *dst);
extern void     fn_01e043b2(uint32_t v, uint8_t *dst);
extern uint32_t fn_01e0443a(void);
extern uint32_t fn_01e04474(const uint8_t *buf, uint32_t len, const uint32_t *seed_ptr);
extern void     fn_01e04c64(void);
extern void     fn_01e04d88(void);
extern uint32_t fn_01e0c4ea(void);
extern uint32_t fn_01e0c4ee(void);
extern void    *fn_01e32b3a(uint32_t size);
extern void     fn_01e32b90(void *ptr);
extern void     fn_01e34376(uint8_t *fp, uint8_t *attr);
extern uint32_t fn_01e343ac(uint32_t v);
extern uint32_t fn_01e343c0(uint8_t *fp, void *buf, uint32_t len);
extern int32_t  fn_01e343fe(uint8_t *fp, int32_t off, int32_t orig);
extern uint32_t fn_01e344d4(uint8_t *fp, const void *buf, uint32_t len);
extern void     fn_01e34512(uint8_t *fp);
extern int      fn_01e352c6(char *dst, const char *fmt, ...);
extern int      fn_01e352e4(char *dst, int remain, const char *fmt, void *ap);
extern int      fn_01e35320(uint32_t item_id, void *buf, uint32_t len);
extern int      fn_01e353b8(uint32_t item_id, void *buf, uint32_t len);
extern void     fn_01e41a8a(void *addr_out);
extern void     fn_02005860(void);
extern void     fn_02005864(void);
extern void     fn_0200587e(void);

/* Forward declarations for intra-file calls */
void     fn_01e041a0(const char *fmt, ...);
void     fn_01e04fb2(const uint32_t *evt);

/* =========================================================================
 * 1. P11 RTC Mailbox Bridge & Time Helpers
 *    (fn_01e03998, 3a40, 3b32, 3bd8, 3bec, 3c00, 3cf6, 3e6c, 3e8e, 3eba,
 *     3ff4, 4004, 4026, 406a)
 * ========================================================================= */

void fn_01e03998(uint32_t sel, uint8_t *out)
{
    volatile uint8_t *const rtc = (volatile uint8_t *)(uintptr_t)TK5_P11_RTC_BASE;
    volatile uint8_t *const ctl = (volatile uint8_t *)(uintptr_t)TK5_P11_RTC_CTRL;
    volatile uint8_t *const ack = (volatile uint8_t *)(uintptr_t)TK5_P11_RTC_ACK;

    fn_02005860();
    rtc[0] = 5u;
    ctl[7] = 16u;
    for (;;) {
        TK5_CSYNC();
        if ((ctl[1] & 16u) == 0u) {
            continue;
        }
        if (ack[0] == 5u) {
            break;
        }
    }
    ctl[0] = 16u;
    fn_02005864();

    if (sel == 1u) {
        uint32_t days = (((uint32_t)rtc[8] << 8) | (uint32_t)rtc[9]) & 0xFFFFu;
        fn_01e03924(days, (uint16_t *)(void *)out);
        out[4] = rtc[10];
        out[5] = rtc[11];
        out[6] = rtc[12];
    } else if (sel == 3u) {
        uint32_t days = (((uint32_t)rtc[3] << 8) | (uint32_t)rtc[4]) & 0xFFFFu;
        fn_01e03924(days, (uint16_t *)(void *)out);
        out[4] = rtc[5];
        out[5] = rtc[6];
        out[6] = rtc[7];
    }

    fn_02005860();
    rtc[0] = 4u;
    ctl[7] = 16u;
    for (;;) {
        TK5_CSYNC();
        if ((ctl[1] & 16u) == 0u) {
            continue;
        }
        if (ack[0] == 4u) {
            break;
        }
    }
    ctl[0] = 16u;
    fn_02005864();
}

void fn_01e03a40(uint32_t en)
{
    volatile uint8_t *const rtc = (volatile uint8_t *)(uintptr_t)TK5_P11_RTC_BASE;
    volatile uint8_t *const ctl = (volatile uint8_t *)(uintptr_t)TK5_P11_RTC_CTRL;
    volatile uint8_t *const ack = (volatile uint8_t *)(uintptr_t)TK5_P11_RTC_ACK;

    fn_02005860();
    rtc[0] = 5u;
    ctl[7] = 16u;
    for (;;) {
        TK5_CSYNC();
        if ((ctl[1] & 16u) == 0u) {
            continue;
        }
        if (ack[0] == 5u) {
            break;
        }
    }
    ctl[0] = 16u;
    fn_02005864();

    rtc[13] = (uint8_t)en;

    fn_02005860();
    rtc[0] = 4u;
    ctl[7] = 16u;
    for (;;) {
        TK5_CSYNC();
        if ((ctl[1] & 16u) == 0u) {
            continue;
        }
        if (ack[0] == 4u) {
            break;
        }
    }
    ctl[0] = 16u;
    fn_02005864();
}

void fn_01e03b32(uint32_t sel, const uint8_t *dt)
{
    volatile uint8_t *const rtc = (volatile uint8_t *)(uintptr_t)TK5_P11_RTC_BASE;
    volatile uint8_t *const ctl = (volatile uint8_t *)(uintptr_t)TK5_P11_RTC_CTRL;
    volatile uint8_t *const ack = (volatile uint8_t *)(uintptr_t)TK5_P11_RTC_ACK;

    fn_02005860();
    rtc[0] = 5u;
    ctl[7] = 16u;
    for (;;) {
        TK5_CSYNC();
        if ((ctl[1] & 16u) == 0u) {
            continue;
        }
        if (ack[0] == 5u) {
            break;
        }
    }
    ctl[0] = 16u;
    fn_02005864();

    if (sel == 0u) {
        uint32_t days = fn_01e03a9e((const uint16_t *)(const void *)dt);
        rtc[8]  = (uint8_t)(days >> 8);
        rtc[9]  = (uint8_t)days;
        rtc[10] = dt[4];
        rtc[11] = dt[5];
        rtc[12] = dt[6];
    } else if (sel == 2u) {
        uint32_t days = fn_01e03a9e((const uint16_t *)(const void *)dt);
        rtc[3] = (uint8_t)(days >> 8);
        rtc[4] = (uint8_t)days;
        rtc[5] = dt[4];
        rtc[6] = dt[5];
        rtc[7] = dt[6];
    }

    fn_02005860();
    rtc[0] = 4u;
    ctl[7] = 16u;
    for (;;) {
        TK5_CSYNC();
        if ((ctl[1] & 16u) == 0u) {
            continue;
        }
        if (ack[0] == 4u) {
            break;
        }
    }
    ctl[0] = 16u;
    fn_02005864();
}

void fn_01e03bd8(const uint8_t *dt)
{
    fn_01e03a40(0u);
    fn_01e03b32(2u, dt);
    fn_01e03a40(1u);
}

void fn_01e03bec(const uint8_t *dt)
{
    fn_01e03a40(0u);
    fn_01e03b32(0u, dt);
    fn_01e03a40(1u);
}

void fn_01e03c00(uint32_t cmd, void *arg)
{
    switch (cmd) {
    case 19u:
        fn_01e03998(3u, (uint8_t *)arg);
        break;
    case 20u:
        fn_01e03bd8((const uint8_t *)arg);
        break;
    case 21u:
        fn_01e03998(1u, (uint8_t *)arg);
        break;
    case 22u:
        fn_01e03bec((const uint8_t *)arg);
        break;
    case 38u:
        fn_01e03a40((arg != NULL) ? 1u : 0u);
        break;
    default:
        break;
    }
}
void tk5_civil_to_epoch(uint32_t cmd, void *arg)
    __attribute__((alias("fn_01e03c00")));

uint32_t fn_01e03cf6(void)
{
    uint32_t rtc_w[2];
    uint32_t dt_w[2];
    uint32_t copy_w[2];
    uint8_t *rtc_b = (uint8_t *)(void *)rtc_w;
    uint8_t *dt_b = (uint8_t *)(void *)dt_w;
    uint8_t *copy_b = (uint8_t *)(void *)copy_w;

    fn_01e03c00(19u, rtc_b);
    *(uint16_t *)(void *)(dt_b + 0) = *(const uint16_t *)(const void *)(rtc_b + 0);
    dt_b[2] = rtc_b[2];
    dt_b[3] = rtc_b[3];
    dt_b[4] = rtc_b[4];
    dt_b[5] = rtc_b[5];
    dt_b[6] = rtc_b[6];
    rom_memcpy(copy_b, dt_b, 8u);
    return fn_01e03c56(copy_b);
}
uint32_t tk5_settime_rtc_buf19(void)
    __attribute__((alias("fn_01e03cf6")));

uint32_t fn_01e03e6c(void)
{
    uint32_t (*fn_a)(void) = *(uint32_t (*volatile *)(void))(void *)(g_ram_4a70 + 220);
    uint32_t (*fn_b)(void);

    if (fn_a == NULL) {
        return 0u;
    }
    if (fn_a() == 0u) {
        return 0u;
    }
    fn_b = *(uint32_t (*volatile *)(void))(void *)(g_ram_4a70 + 224);
    if (fn_b == NULL) {
        return 0u;
    }
    return fn_b();
}
uint32_t tk5_fmt_log_wear(void)
    __attribute__((alias("fn_01e03e6c")));

int fn_01e03e8e(void)
{
    rom_memset(g_ram_3df0, 0, 32u);
    return fn_01e352c6((char *)(void *)g_ram_3df0, ro_01e37962, ro_01e37973, ro_01e3797f);
}
int tk5_yclib_rev_fill(void)
    __attribute__((alias("fn_01e03e8e")));

void fn_01e03eba(void)
{
    uint32_t mac_w[2];
    uint32_t name_w[10];
    uint32_t cal_w[2];
    uint8_t *mac = (uint8_t *)(void *)mac_w;
    char *name = (char *)(void *)name_w;
    uint8_t *cal = (uint8_t *)(void *)cal_w;
    uint32_t mode;
    const char *mode_str;
    uint32_t batt_pct;
    uint32_t batt_mv;
    uint32_t temp_raw;
    uint32_t wear_pct;
    uint32_t wear_st;
    const char *wear_str;

    fn_01e41a8a(mac);
    fn_01e03842();
    fn_01e352c6(name, ro_01e36322, (const char *)(void *)(g_ram_4240 + 170), ro_01e376fd);
    if (*(volatile uint32_t *)(void *)(g_ram_4240 + 96) != 2u) {
        return;
    }

    fn_01e03886(ro_01e364d2, name);
    fn_01e03886(ro_01e36339, (uint32_t)mac[5], (uint32_t)mac[4], (uint32_t)mac[3],
                (uint32_t)mac[2], (uint32_t)mac[1], (uint32_t)mac[0]);
    fn_01e03886(ro_01e36366, 30736u, 163u);
    fn_01e03886(ro_01e3637d, 1u, 20u, 1u);

    fn_01e03e54(cal);
    fn_01e03886(ro_01e36392, (uint32_t)*(const uint16_t *)(const void *)(cal + 0),
                (uint32_t)cal[2], (uint32_t)cal[3],
                (uint32_t)cal[4], (uint32_t)cal[5], (uint32_t)cal[6]);

    mode = *(volatile uint32_t *)(void *)(g_ram_08b4 + 8);
    if (mode <= 10u) {
        mode_str = *(const char *const *)(const void *)(ro_01e38818 + mode * 28u);
    } else {
        mode_str = ro_01e374de;
    }
    fn_01e03886(ro_01e363b7, mode_str);

    batt_pct = fn_01e0c4ee();
    batt_mv  = fn_01e0c4ea();
    fn_01e03886(ro_01e363ca, batt_pct, batt_mv);

    wear_pct = (uint32_t)*(volatile uint8_t *)(void *)(g_ram_29d8 + 253);
    temp_raw = (uint32_t)*(volatile uint16_t *)(void *)(g_ram_38b0 + 72);
    wear_st = fn_01e03e6c();
    if (wear_st == 4u) {
        wear_str = ro_01e363e4;
    } else if (fn_01e03e6c() == 5u) {
        wear_str = ro_01e363da;
    } else {
        wear_str = ro_01e363df;
    }
    fn_01e03886(ro_01e363e9, temp_raw, wear_pct, wear_str);

    fn_01e03e8e();
    fn_01e03886(ro_01e363c6, (const char *)(void *)g_ram_3df0);
}

void fn_01e03ff4(uint32_t arg)
{
    *(volatile uint32_t *)(void *)(g_ram_3ab0 + 356) = arg;
    fn_01e00e50(53u);
}

void fn_01e04004(uint32_t arg)
{
    *(volatile uint32_t *)(void *)(g_ram_3ab0 + 356) = arg;
    *(volatile uint16_t *)(void *)g_ram_3898 = 0u;
    *(volatile uint16_t *)(void *)g_ram_389c = 0u;
    fn_01e00e50(54u);
}

void fn_01e04026(uint32_t ts)
{
    uint32_t cal_w[2];
    uint32_t dt_w[2];
    uint8_t *cal = (uint8_t *)(void *)cal_w;
    uint8_t *dt = (uint8_t *)(void *)dt_w;

    fn_01e03d44(cal, ts);
    *(uint16_t *)(void *)(dt + 0) = *(const uint16_t *)(const void *)(cal + 0);
    dt[2] = cal[2];
    dt[3] = cal[3];
    dt[4] = cal[4];
    dt[5] = cal[5];
    dt[6] = cal[6];
    fn_01e03c00(20u, dt);
}

void fn_01e0406a(uint32_t ts)
{
    *(volatile uint32_t *)(void *)(g_ram_38b0 + 268) = ts;
    fn_01e04026(ts);
}

/* =========================================================================
 * 2. USERLOG & FatFS Flash/Mutex Primitives
 *    (fn_01e0408e, 40ba, 40c6, 4106, 415a, 4164, 418c, 41a0, 42ba, 42d0,
 *     4336, 43c2, 4446)
 * ========================================================================= */

void fn_01e0408e(uint8_t *fp)
{
    uint32_t attr_w[9];
    uint8_t *attr = (uint8_t *)(void *)attr_w;

    if (fp == NULL) {
        return;
    }
    rom_memset(attr, 0, 36u);
    fn_01e34376(fp, attr);
}
void tk5_userlog_call_04076(uint8_t *fp)
    __attribute__((alias("fn_01e0408e")));

void fn_01e040ba(void *mutex)
{
    if (mutex != NULL) {
        rom_os_mutex_pend(mutex, 0);
    }
}
void tk5_userlog_call_040c6(void *mutex)
    __attribute__((alias("fn_01e040ba")));

void fn_01e040c6(uint8_t *fp, uint32_t off)
{
    uint32_t attr_w[9];
    uint8_t *attr = (uint8_t *)(void *)attr_w;
    uint32_t addr;

    if (fp == NULL) {
        return;
    }
    rom_memset(attr, 0, 36u);
    fn_01e34376(fp, attr);
    addr = fn_01e343ac(attr_w[2]) + off;
    fn_01e023ae();
    fn_01e023bc(2u, addr);
    fn_01e343fe(fp, 0, 0);
}

int32_t fn_01e04106(uint8_t *fp)
{
    uint32_t attr_w[9];
    uint8_t *attr = (uint8_t *)(void *)attr_w;
    uint32_t rem;
    uint32_t addr;

    if (fp == NULL) {
        return -1;
    }
    rom_memset(attr, 0, 36u);
    fn_01e34376(fp, attr);
    rem = attr_w[1];
    addr = fn_01e343ac(attr_w[2]);
    while (rem != 0u) {
        fn_01e023ae();
        fn_01e023bc(2u, addr);
        rem -= 4096u;
        addr += 4096u;
    }
    fn_01e343fe(fp, 0, 0);
    return 0;
}

void fn_01e0415a(void *mutex)
{
    if (mutex != NULL) {
        rom_os_mutex_post(mutex);
    }
}
void tk5_userlog_call_041a0(void *mutex)
    __attribute__((alias("fn_01e0415a")));

void fn_01e04164(uint32_t item_id, void *buf, uint32_t len)
{
    void *mtx = *(void *volatile *)(void *)(g_ram_3cb0 + 132);

    fn_01e040ba(mtx);
    fn_01e35320(item_id & 0xFFFFu, buf, len & 0xFFFFu);
    fn_01e0415a(*(void *volatile *)(void *)(g_ram_3cb0 + 132));
}
void tk5_fatfs_locked_op(uint32_t item_id, void *buf, uint32_t len)
    __attribute__((alias("fn_01e04164")));

void fn_01e0418c(void)
{
    if (fn_01e040ae() != 0u) {
        fn_01e04164(34u, g_ram_2b24, 8u);
    }
}
void tk5_userlog_call_0415a(void)
    __attribute__((alias("fn_01e0418c")));

void fn_01e041a0(const char *fmt, ...)
{
    uint32_t tmp_w[32];
    uint32_t cal_w[2];
    uint32_t rec_w[16];
    uint8_t *tmp = (uint8_t *)(void *)tmp_w;
    uint8_t *cal = (uint8_t *)(void *)cal_w;
    uint8_t *rec = (uint8_t *)(void *)rec_w;
    uint8_t *fp;
    uint32_t ts;
    int n1;
    int n2;
    int32_t total;
    uint32_t cnt;
    va_list ap;

    fp = *(uint8_t *volatile *)(void *)(g_ram_38b0 + 328);
    if (fp == NULL) {
        return;
    }
    fn_01e0408e(fp);
    ts = fn_01e04076();
    fn_01e03d44(cal, ts);
    rec_w[0] = ts;
    n1 = fn_01e352c6((char *)(rec + 4), ro_01e36bab, 1u, 20u, 1u);

    va_start(ap, fmt);
    n2 = fn_01e352e4((char *)(rec + 4 + n1), 59 - n1, fmt, (void *)ap);
    va_end(ap);

    if (fn_01e040ae() == 0u) {
        return;
    }
    if (*(volatile uint8_t *)(void *)(g_ram_4240 + 233) != 0u) {
        return;
    }

    fn_01e040ba(*(void *volatile *)(void *)(g_ram_29d8 + 340));
    total = (int32_t)n1 + (int32_t)n2 + 5;
    if (total >= 63) {
        total = 63;
    }
    rec[total] = 0u;

    cnt = *(volatile uint32_t *)(void *)(g_ram_29d8 + 336);
    if (cnt >= 128u) {
        uint32_t off;
        fn_01e040c6(*(uint8_t *volatile *)(void *)(g_ram_38b0 + 328), 0u);
        for (off = 0u; off != 4096u; off += 128u) {
            fp = *(uint8_t *volatile *)(void *)(g_ram_38b0 + 328);
            fn_01e343fe(fp, (int32_t)(off + 4096u), 0);
            fp = *(uint8_t *volatile *)(void *)(g_ram_38b0 + 328);
            fn_01e343c0(fp, tmp, 128u);
            fp = *(uint8_t *volatile *)(void *)(g_ram_38b0 + 328);
            fn_01e343fe(fp, (int32_t)off, 0);
            fp = *(uint8_t *volatile *)(void *)(g_ram_38b0 + 328);
            fn_01e344d4(fp, tmp, 128u);
        }
        fn_01e040c6(*(uint8_t *volatile *)(void *)(g_ram_38b0 + 328), 4096u);
        cnt = 64u;
        *(volatile uint32_t *)(void *)(g_ram_29d8 + 336) = 64u;
    } else if (cnt == 0u) {
        fn_01e04106(*(uint8_t *volatile *)(void *)(g_ram_38b0 + 328));
        cnt = *(volatile uint32_t *)(void *)(g_ram_29d8 + 336);
    }

    fp = *(uint8_t *volatile *)(void *)(g_ram_38b0 + 328);
    fn_01e343fe(fp, (int32_t)(cnt << 6), 0);
    fp = *(uint8_t *volatile *)(void *)(g_ram_38b0 + 328);
    fn_01e344d4(fp, rec, (uint32_t)(total + 1));

    *(volatile uint32_t *)(void *)(g_ram_29d8 + 336) += 1u;
    fn_01e0418c();
    fn_01e0415a(*(void *volatile *)(void *)(g_ram_29d8 + 340));
}
void tk5_fmt_log_b(const char *fmt, ...)
    __attribute__((alias("fn_01e041a0")));

void fn_01e042ba(void)
{
    fn_0200587e();
}

uint32_t fn_01e042d0(void)
{
    uint32_t rec_w[3];
    uint8_t *rec = (uint8_t *)(void *)rec_w;
    uint32_t found = 0u;
    uint32_t off;
    uint32_t idx;
    int32_t miss = 0;

    if (fn_01e040ae() == 0u) {
        return 0u;
    }

    for (idx = 0u, off = 0u; idx <= 340u; idx++, off += 12u) {
        uint8_t *fp = *(uint8_t *volatile *)(void *)(g_ram_38b0 + 352);
        fn_01e343fe(fp, (int32_t)off, 0);
        fp = *(uint8_t *volatile *)(void *)(g_ram_38b0 + 352);
        fn_01e343c0(fp, rec, 12u);
        if (rec_w[0] == 0x55AA55AAu && ((uint8_t)(rec[4] + 15u) < 3u)) {
            found = 1u;
            miss = 0;
        } else {
            miss++;
            if (miss > 3) {
                break;
            }
        }
    }
    return found & 1u;
}

void fn_01e04336(void)
{
    uint32_t rec_w[3];
    uint8_t *rec = (uint8_t *)(void *)rec_w;
    uint8_t *fp;

    if (fn_01e040ae() == 0u) {
        return;
    }
    *(volatile uint16_t *)(void *)(g_ram_253c + 880) = 0u;
    rom_memset(rec, 0, 12u);
    rec_w[0] = 0x55AA55AAu;
    fp = *(uint8_t *volatile *)(void *)g_ram_3a10;
    fn_01e04106(fp);
    fp = *(uint8_t *volatile *)(void *)g_ram_3a10;
    fn_01e343fe(fp, 0, 0);
    fp = *(uint8_t *volatile *)(void *)g_ram_3a10;
    fn_01e344d4(fp, rec, 12u);
}
void tk5_fatfs_magic_write(void)
    __attribute__((alias("fn_01e04336")));

void fn_01e043c2(uint32_t stage, uint32_t start_ts, uint32_t dur)
{
    uint32_t rec_w[3];
    uint8_t *rec = (uint8_t *)(void *)rec_w;
    uint16_t cnt;
    uint8_t *fp;

    if (fn_01e040ae() == 0u) {
        return;
    }
    cnt = *(volatile uint16_t *)(void *)(g_ram_253c + 880);
    if ((uint16_t)(cnt - 1u) >= 340u) {
        *(volatile uint16_t *)(void *)(g_ram_253c + 880) = 0u;
        fn_01e04106(*(uint8_t *volatile *)(void *)(g_ram_38b0 + 352));
    }
    rec_w[0] = 0x55AA55AAu;
    rec[4] = (uint8_t)stage;
    fn_01e043b2(start_ts, rec + 5);
    fn_01e043a6(dur, rec + 9);

    cnt = *(volatile uint16_t *)(void *)(g_ram_253c + 880);
    fp = *(uint8_t *volatile *)(void *)(g_ram_38b0 + 352);
    fn_01e343fe(fp, (int32_t)((uint32_t)cnt * 12u), 0);
    fp = *(uint8_t *volatile *)(void *)(g_ram_38b0 + 352);
    fn_01e344d4(fp, rec, 12u);
    *(volatile uint16_t *)(void *)(g_ram_253c + 880) = (uint16_t)(cnt + 1u);
}

int fn_01e04446(void *buf, uint32_t item_id, uint32_t len)
{
    int ret;

    fn_01e040ba(*(void *volatile *)(void *)(g_ram_3cb0 + 132));
    ret = fn_01e353b8(item_id & 0xFFFFu, buf, len & 0xFFFFu);
    fn_01e0415a(*(void *volatile *)(void *)(g_ram_3cb0 + 132));
    return ret;
}
int tk5_fatfs_lock(void *buf, uint32_t item_id, uint32_t len)
    __attribute__((alias("fn_01e04446")));

/* =========================================================================
 * 3. History Slot Load / Clear / Flush Dispatchers
 *    (fn_01e044b0, 464a, 466a, 468a, 46aa, 46ca, 46f6, 4716, 477a, 478e,
 *     47a2, 480e, 4822, 4836)
 * ========================================================================= */

void fn_01e044b0(uint32_t slot)
{
    switch (slot) {
    case 1u:
        rom_memset(g_ram_29d8 + 1296, 0, 20u);
        fn_01e04446(g_ram_29d8 + 1296, 33u, 20u);
        break;
    case 2u:
        rom_memset(g_ram_29d8 + 1316, 0, 20u);
        fn_01e04446(g_ram_29d8 + 1316, 32u, 20u);
        break;
    case 3u: {
        uint8_t *hdr = g_ram_29d8 + 1444;
        uint32_t old_w3 = *(volatile uint32_t *)(void *)(hdr + 12);
        uint32_t old_w2 = *(volatile uint32_t *)(void *)(hdr + 8);
        uint32_t flag = 0u;
        uint32_t need_log = 0u;

        rom_memset(hdr, 0, 20u);
        fn_01e04446(hdr, 42u, 20u);
        if (*(volatile uint32_t *)(void *)(hdr + 12) >
            *(volatile uint32_t *)(void *)(hdr + 8)) {
            if (*(volatile uint8_t *)(void *)(g_ram_38b0 + 372) == 0u ||
                (fn_01e04076() - *(volatile uint32_t *)(void *)(g_ram_38b0 + 368)) >= 14400u) {
                *(volatile uint32_t *)(void *)(g_ram_38b0 + 368) = fn_01e04076();
                flag = 1u;
                need_log = 1u;
            }
        }
        if (need_log == 0u) {
            uint32_t stored_crc = *(volatile uint32_t *)(void *)(g_ram_29d8 + 1460);
            if (stored_crc != fn_01e04474(hdr, 16u, NULL)) {
                need_log = 1u;
            }
        }
        if (need_log != 0u) {
            uint32_t cur_w3;
            uint32_t cur_w2;
            uint32_t cur_crc;
            uint32_t calc_crc;

            fn_01e041a0(ro_01e36c2e, flag,
                        (uint32_t)*(volatile uint8_t *)(void *)(g_ram_38b0 + 364),
                        (uint32_t)*(volatile uint8_t *)(void *)(g_ram_38b0 + 372));
            cur_w3 = *(volatile uint32_t *)(void *)(hdr + 12);
            cur_w2 = *(volatile uint32_t *)(void *)(hdr + 8);
            cur_crc = *(volatile uint32_t *)(void *)(hdr + 16);
            calc_crc = fn_01e04474(hdr, 16u, NULL);
            fn_01e041a0(ro_01e36c5d, cur_w2, old_w2, cur_w3, old_w3, cur_crc, calc_crc);
            if (flag != 0u) {
                *(volatile uint8_t *)(void *)(g_ram_38b0 + 372) = 1u;
            }
        }
        break;
    }
    case 4u:
        rom_memset(g_ram_29d8 + 1336, 0, 20u);
        fn_01e04446(g_ram_29d8 + 1336, 35u, 20u);
        break;
    case 5u: {
        uint8_t *hdr = g_ram_29d8 + 1376;
        uint8_t *fp;
        uint32_t stored_crc;

        rom_memset(hdr, 0, 20u);
        fp = *(uint8_t *volatile *)(void *)(g_ram_38b0 + 336);
        fn_01e343fe(fp, 0, 0);
        fp = *(uint8_t *volatile *)(void *)(g_ram_38b0 + 336);
        fn_01e343c0(fp, hdr, 20u);
        stored_crc = *(volatile uint32_t *)(void *)(g_ram_29d8 + 1392);
        if (stored_crc != fn_01e04474(hdr, 16u, NULL)) {
            rom_memset(hdr, 0, 20u);
            *(volatile uint32_t *)(void *)(g_ram_29d8 + 1392) = fn_01e04474(hdr, 16u, NULL);
        }
        break;
    }
    case 6u:
        rom_memset(g_ram_29d8 + 332, 0, 8u);
        fn_01e04446(g_ram_29d8 + 332, 34u, 8u);
        if (*(volatile uint32_t *)(void *)(g_ram_29d8 + 332) != 0x12345678u) {
            rom_memset(g_ram_29d8 + 332, 0, 8u);
        }
        break;
    case 7u:
        rom_memset(g_ram_29d8 + 1572, 0, 20u);
        fn_01e04446(g_ram_29d8 + 1572, 37u, 20u);
        break;
    case 8u:
        rom_memset(g_ram_29d8 + 1660, 0, 20u);
        fn_01e04446(g_ram_29d8 + 1660, 38u, 20u);
        break;
    default:
        break;
    }
}
void tk5_fatfs_history_slot_ok(uint32_t slot)
    __attribute__((alias("fn_01e044b0")));

void fn_01e0464a(void)
{
    if (fn_01e040ae() != 0u) {
        rom_memset(g_ram_2ee8, 0, 20u);
        fn_01e04164(33u, g_ram_2ee8, 20u);
    }
}

void fn_01e0466a(void)
{
    if (fn_01e040ae() != 0u) {
        rom_memset(g_ram_2efc, 0, 20u);
        fn_01e04164(32u, g_ram_2efc, 20u);
    }
}

void fn_01e0468a(void)
{
    if (fn_01e040ae() != 0u) {
        rom_memset(g_ram_2f7c, 0, 20u);
        fn_01e04164(42u, g_ram_2f7c, 20u);
    }
}

void fn_01e046aa(void)
{
    if (fn_01e040ae() != 0u) {
        rom_memset(g_ram_2f10, 0, 20u);
        fn_01e04164(35u, g_ram_2f10, 20u);
    }
}

void fn_01e046ca(void)
{
    if (fn_01e040ae() != 0u) {
        fn_01e04106(*(uint8_t *volatile *)(void *)(g_ram_38b0 + 328));
        *(volatile uint32_t *)(void *)(g_ram_29d8 + 332) = 0x12345678u;
        *(volatile uint32_t *)(void *)(g_ram_29d8 + 336) = 0u;
        fn_01e0418c();
    }
}
void tk5_userlog_recovery(void)
    __attribute__((alias("fn_01e046ca")));

void fn_01e046f6(void)
{
    if (fn_01e040ae() != 0u) {
        rom_memset(g_ram_3054, 0, 20u);
        fn_01e04164(38u, g_ram_3054, 20u);
    }
}

void fn_01e04716(uint32_t slot)
{
    if (fn_01e040ae() == 0u) {
        return;
    }
    switch (slot) {
    case 1u:
        fn_01e0464a();
        break;
    case 2u:
        fn_01e0466a();
        break;
    case 3u:
        fn_01e0468a();
        break;
    case 4u:
        fn_01e046aa();
        break;
    case 5u:
        rom_memset(g_ram_2f38, 0, 20u);
        fn_01e04106(*(uint8_t *volatile *)(void *)(g_ram_38b0 + 336));
        break;
    case 6u:
        fn_01e046ca();
        break;
    case 7u:
        rom_memset(g_ram_2f38 + 196, 0, 20u);
        fn_01e04164(37u, g_ram_2f38 + 196, 20u);
        break;
    case 8u:
        fn_01e046f6();
        break;
    default:
        break;
    }
}

void fn_01e0477a(void)
{
    if (fn_01e040ae() != 0u) {
        fn_01e04164(33u, g_ram_2ee8, 20u);
    }
}

void fn_01e0478e(void)
{
    if (fn_01e040ae() != 0u) {
        fn_01e04164(32u, g_ram_2efc, 20u);
    }
}

void fn_01e047a2(void)
{
    uint8_t *hdr;

    if (fn_01e040ae() == 0u) {
        return;
    }
    hdr = g_ram_29d8 + 1444;
    *(volatile uint32_t *)(void *)(hdr + 16) = fn_01e04474(hdr, 16u, NULL);
    fn_01e04164(42u, hdr, 20u);
    if (*(volatile uint32_t *)(void *)(hdr + 12) <=
        *(volatile uint32_t *)(void *)(hdr + 8)) {
        return;
    }
    if (*(volatile uint8_t *)(void *)(g_ram_38b0 + 364) != 0u &&
        (fn_01e04076() - *(volatile uint32_t *)(void *)(g_ram_38b0 + 368)) < 14400u) {
        return;
    }
    *(volatile uint32_t *)(void *)(g_ram_38b0 + 368) = fn_01e04076();
    fn_01e041a0(ro_01e36bcd,
                *(volatile uint32_t *)(void *)(g_ram_29d8 + 1452),
                *(volatile uint32_t *)(void *)(g_ram_29d8 + 1456),
                (uint32_t)*(volatile uint8_t *)(void *)(g_ram_38b0 + 364),
                (uint32_t)*(volatile uint8_t *)(void *)(g_ram_38b0 + 372));
    *(volatile uint8_t *)(void *)(g_ram_38b0 + 364) = 1u;
}

void fn_01e0480e(void)
{
    if (fn_01e040ae() != 0u) {
        fn_01e04164(35u, g_ram_2f10, 20u);
    }
}

void fn_01e04822(void)
{
    if (fn_01e040ae() != 0u) {
        fn_01e04164(38u, g_ram_3054, 20u);
    }
}

void fn_01e04836(uint32_t slot)
{
    if (fn_01e040ae() == 0u) {
        return;
    }
    switch (slot) {
    case 1u:
        fn_01e0477a();
        break;
    case 2u:
        fn_01e0478e();
        break;
    case 3u:
        fn_01e047a2();
        break;
    case 4u:
        fn_01e0480e();
        break;
    case 5u: {
        uint8_t *buf = (uint8_t *)fn_01e32b3a(2048u);
        uint8_t *fp;

        if (buf == NULL) {
            return;
        }
        rom_memset(buf, 0, 2048u);
        fp = *(uint8_t *volatile *)(void *)(g_ram_38b0 + 336);
        fn_01e343fe(fp, 0, 0);
        fp = *(uint8_t *volatile *)(void *)(g_ram_38b0 + 336);
        if (fn_01e343c0(fp, buf, 2048u) == 2048u) {
            uint8_t *hdr = g_ram_29d8 + 1376;
            *(volatile uint32_t *)(void *)(g_ram_29d8 + 1392) = fn_01e04474(hdr, 16u, NULL);
            rom_memcpy(buf, hdr, 20u);
            fp = *(uint8_t *volatile *)(void *)(g_ram_38b0 + 336);
            fn_01e040c6(fp, 0u);
            fp = *(uint8_t *volatile *)(void *)(g_ram_38b0 + 336);
            fn_01e343fe(fp, 0, 0);
            fp = *(uint8_t *volatile *)(void *)(g_ram_38b0 + 336);
            fn_01e344d4(fp, buf, 2048u);
        }
        fn_01e32b90(buf);
        break;
    }
    case 6u:
        break;
    case 7u:
        fn_01e04164(37u, g_ram_29d8 + 1572, 20u);
        break;
    case 8u:
        fn_01e04822();
        break;
    default:
        break;
    }
}

/* =========================================================================
 * 4. Sleep Storage Verification, Write, Summary & Event Dispatcher
 *    (fn_01e048f4, 4a14, 4a18, 4c68, 4d9a, 4da0, 4db2, 4fb2)
 * ========================================================================= */

void fn_01e048f4(void)
{
    uint32_t rec_w[5];
    uint32_t sum_w[5];
    uint8_t *rec = (uint8_t *)(void *)rec_w;
    uint8_t *sum = (uint8_t *)(void *)sum_w;
    uint32_t total_cnt;
    uint32_t idx;
    uint32_t off;

    if (fn_01e0443a() == 0u) {
        return;
    }
    fn_01e044b0(5u);
    total_cnt = *(volatile uint32_t *)(void *)(g_ram_29d8 + 1384);
    if (total_cnt == 0u) {
        return;
    }

    rom_memset(sum, 0, 20u);
    sum_w[0] = 20u;
    off = 20u;
    for (idx = 0u; idx < total_cnt; idx++) {
        uint8_t *fp;
        uint16_t magic;
        uint16_t tail;
        uint32_t rec_ts;
        uint16_t rec_len;

        rom_memset(rec, 0, 20u);
        fp = *(uint8_t *volatile *)(void *)(g_ram_38b0 + 336);
        fn_01e343fe(fp, (int32_t)off, 0);
        fp = *(uint8_t *volatile *)(void *)(g_ram_38b0 + 336);
        fn_01e343c0(fp, rec, 20u);

        magic = *(const uint16_t *)(const void *)(rec + 0);
        tail = *(const uint16_t *)(const void *)(rec + 12);
        if (magic != 0xFAAFu || tail != 0xFFFFu) {
            goto corrupt;
        }
        sum_w[2] += 1u;
        rec_len = *(const uint16_t *)(const void *)(rec + 2);
        rec_ts = rec_w[1];
        sum_w[0] += (uint32_t)rec_len;
        if (rec_ts > fn_01e04076()) {
            goto corrupt;
        }
        off += (uint32_t)*(const uint16_t *)(const void *)(rec + 2);
    }

    {
        uint32_t old_len = *(volatile uint32_t *)(void *)(g_ram_29d8 + 1376);
        uint32_t old_cnt = *(volatile uint32_t *)(void *)(g_ram_29d8 + 1384);

        if (sum_w[2] != old_cnt || sum_w[0] != old_len) {
            uint8_t *hdr = g_ram_29d8 + 1376;
            fn_01e041a0(ro_01e368e9, sum_w[2], old_cnt, sum_w[0], old_len);
            *(volatile uint32_t *)(void *)(hdr + 8)  = sum_w[2];
            *(volatile uint32_t *)(void *)(hdr + 0)  = sum_w[0];
            *(volatile uint32_t *)(void *)(hdr + 12) = 0u;
            *(volatile uint32_t *)(void *)(hdr + 4)  = 20u;
            fn_01e04836(5u);
        }
    }
    return;

corrupt:
    fn_01e041a0(ro_01e368ca, rec_w[1],
                (uint32_t)*(const uint16_t *)(const void *)(rec + 0),
                (uint32_t)*(const uint16_t *)(const void *)(rec + 12));
    *(volatile uint8_t *)(void *)(g_ram_29d8 + 1607) = 1u;
    fn_01e03886(ro_01e371ef, *(volatile uint32_t *)(void *)(g_ram_29d8 + 1384));
    fn_01e041a0(ro_01e37213, *(volatile uint32_t *)(void *)(g_ram_29d8 + 1384));
    if (*(volatile uint32_t *)(void *)(g_ram_29d8 + 1384) != 0u) {
        fn_01e04716(5u);
    }
    fn_01e03886(ro_01e37226);
    *(volatile uint8_t *)(void *)(g_ram_29d8 + 1607) = 0u;
}

void fn_01e04a14(void)
{
    fn_0200587e();
}

void fn_01e04a18(uint8_t *hdr_in, const uint8_t *segs, uint32_t seg_cnt)
{
    uint32_t sum_w[5];
    uint32_t rec_w[5];
    uint8_t *sum = (uint8_t *)(void *)sum_w;
    uint8_t *rec = (uint8_t *)(void *)rec_w;
    uint8_t *buf;
    uint8_t *hdr;
    uint8_t *fp;
    uint32_t cur_cnt;
    uint32_t cur_len;
    uint32_t seg_bytes;
    uint32_t write_off;

    if (fn_01e0443a() == 0u) {
        return;
    }
    buf = (uint8_t *)fn_01e32b3a(2048u);
    if (buf == NULL) {
        fn_01e04a14();
    }
    rom_memset(buf, 0, 4u);
    *(volatile uint8_t *)(void *)(g_ram_29d8 + 1607) = 1u;

    cur_cnt = *(volatile uint32_t *)(void *)(g_ram_29d8 + 1384);
    cur_len = *(volatile uint32_t *)(void *)(g_ram_29d8 + 1376);
    if (cur_cnt > 7u || (cur_len + (seg_cnt << 3)) >= 2047u) {
        uint32_t unsent = cur_cnt - *(volatile uint32_t *)(void *)(g_ram_29d8 + 1388);
        if (unsent >= 4u) {
            unsent = 4u;
        }
        if (unsent == 0u) {
            fn_01e041a0(ro_01e37184);
            *(volatile uint32_t *)(void *)(g_ram_29d8 + 1384) = 0u;
        } else {
            int32_t total;
            rom_memset(sum, 0, 20u);
            total = (int32_t)*(volatile uint32_t *)(void *)(g_ram_29d8 + 1384);
            fp = *(uint8_t *volatile *)(void *)(g_ram_38b0 + 336);
            if (total >= 1 && fp != NULL) {
                int32_t keep = (total > (int32_t)unsent) ? (int32_t)unsent : total;
                int32_t rem = total;
                int32_t i;
                uint32_t off = 20u;

                for (i = 0; i < total; i++) {
                    uint16_t rec_len;
                    *(uint16_t *)(void *)(rec + 0) = 0u;
                    fp = *(uint8_t *volatile *)(void *)(g_ram_38b0 + 336);
                    fn_01e343fe(fp, (int32_t)off, 0);
                    fp = *(uint8_t *volatile *)(void *)(g_ram_38b0 + 336);
                    fn_01e343c0(fp, rec, 20u);
                    if (*(const uint16_t *)(const void *)(rec + 0) != 0xFAAFu) {
                        break;
                    }
                    if (rem <= keep) {
                        fp = *(uint8_t *volatile *)(void *)(g_ram_38b0 + 336);
                        fn_01e343fe(fp, (int32_t)off, 0);
                        rec_len = *(const uint16_t *)(const void *)(rec + 2);
                        fp = *(uint8_t *volatile *)(void *)(g_ram_38b0 + 336);
                        fn_01e343c0(fp, buf + 20u + sum_w[0], (uint32_t)rec_len);
                        sum_w[2] += 1u;
                        rec_len = *(const uint16_t *)(const void *)(rec + 2);
                        sum_w[0] += (uint32_t)rec_len;
                    } else {
                        rec_len = *(const uint16_t *)(const void *)(rec + 2);
                    }
                    off += (uint32_t)rec_len;
                    rem--;
                }
            }
            if (sum_w[2] != 0u && sum_w[0] >= 9u) {
                hdr = g_ram_29d8 + 1376;
                *(volatile uint32_t *)(void *)(hdr + 12) = 0u;
                *(volatile uint32_t *)(void *)(hdr + 8)  = sum_w[2];
                *(volatile uint32_t *)(void *)(hdr + 4)  = 20u;
                *(volatile uint32_t *)(void *)(hdr + 0)  = sum_w[0] + 20u;
                *(volatile uint32_t *)(void *)(hdr + 16) = fn_01e04474(hdr, 16u, NULL);
                rom_memcpy(buf, hdr, 20u);
                fp = *(uint8_t *volatile *)(void *)(g_ram_38b0 + 336);
                fn_01e04106(fp);
                fp = *(uint8_t *volatile *)(void *)(g_ram_38b0 + 336);
                fn_01e344d4(fp, buf, *(volatile uint32_t *)(void *)(hdr + 0));
            } else {
                rom_memset(buf, 0, 4u);
                *(volatile uint32_t *)(void *)(g_ram_29d8 + 1384) = 0u;
            }
        }
    } else {
        fp = *(uint8_t *volatile *)(void *)(g_ram_38b0 + 336);
        fn_01e343fe(fp, 0, 0);
        fp = *(uint8_t *volatile *)(void *)(g_ram_38b0 + 336);
        fn_01e34512(fp);
        fp = *(uint8_t *volatile *)(void *)(g_ram_38b0 + 336);
        fn_01e343c0(fp, buf, *(volatile uint32_t *)(void *)(g_ram_29d8 + 1376));
    }

    hdr = g_ram_29d8 + 1376;
    if (*(volatile uint32_t *)(void *)(g_ram_29d8 + 1384) == 0u) {
        fp = *(uint8_t *volatile *)(void *)(g_ram_38b0 + 336);
        fn_01e04106(fp);
        *(volatile uint32_t *)(void *)(hdr + 12) = 0u;
        *(volatile uint32_t *)(void *)(hdr + 8)  = 0u;
        *(volatile uint32_t *)(void *)(hdr + 4)  = 20u;
        *(volatile uint32_t *)(void *)(hdr + 0)  = 20u;
        write_off = 20u;
    } else {
        write_off = *(volatile uint32_t *)(void *)(hdr + 0);
    }

    *(uint16_t *)(void *)(hdr_in + 0) = 0xFAAFu;
    seg_bytes = seg_cnt << 3;
    *(uint16_t *)(void *)(hdr_in + 2) = (uint16_t)(seg_bytes + 20u);
    rom_memcpy(buf + write_off, hdr_in, 20u);
    rom_memcpy(buf + *(volatile uint32_t *)(void *)(hdr + 0) + 20u, segs, seg_bytes);

    *(volatile uint32_t *)(void *)(hdr + 8) += 1u;
    *(volatile uint32_t *)(void *)(hdr + 0) += (uint32_t)*(const uint16_t *)(const void *)(hdr_in + 2);
    *(volatile uint32_t *)(void *)(hdr + 16) = fn_01e04474(hdr, 16u, NULL);
    rom_memcpy(buf, hdr, 20u);

    fp = *(uint8_t *volatile *)(void *)(g_ram_38b0 + 336);
    fn_01e04106(fp);
    fp = *(uint8_t *volatile *)(void *)(g_ram_38b0 + 336);
    fn_01e343fe(fp, 0, 0);
    fp = *(uint8_t *volatile *)(void *)(g_ram_38b0 + 336);
    fn_01e344d4(fp, buf, *(volatile uint32_t *)(void *)(hdr + 0));

    {
        uint32_t sent = *(volatile uint32_t *)(void *)(hdr + 12);
        uint32_t cnt = *(volatile uint32_t *)(void *)(hdr + 8);
        fn_01e03886(ro_01e3719c, cnt, cnt - sent);
        fn_01e041a0(ro_01e371c8, *(volatile uint32_t *)(void *)(hdr + 8), seg_cnt);
    }

    fn_01e32b90(buf);
    *(volatile uint8_t *)(void *)(g_ram_29d8 + 1607) = 0u;
}

void fn_01e04c68(void)
{
    uint32_t rec_w[5];
    uint32_t cal_w[2];
    uint8_t *rec = (uint8_t *)(void *)rec_w;
    uint8_t *cal = (uint8_t *)(void *)cal_w;
    uint16_t cnt;

    if (fn_01e0443a() == 0u) {
        return;
    }
    fn_01e03e54(cal);
    if (cal[3] != g_ram_29a0[3] || cal[2] != g_ram_29a0[2]) {
        *(volatile uint8_t *)(void *)(g_ram_253c + 1087) = 0u;
    }
    *(volatile uint32_t *)(void *)(g_ram_29a0 + 4) = cal_w[1];
    *(volatile uint32_t *)(void *)(g_ram_29a0 + 0) = cal_w[0];

    fn_01e04c64();
    rom_memset(g_ram_253c + 660, 0, 24u);
    fn_01e044b0(5u);

    cnt = *(volatile uint16_t *)(void *)(g_ram_29d8 + 1384);
    if (cnt != 0u) {
        uint32_t ts1 = fn_01e04076();
        uint32_t ts2 = fn_01e04076();
        uint32_t day_base = ts2 - (ts2 % 86400u);
        uint32_t win_lo;
        uint32_t win_hi;
        uint32_t off = 20u;

        if (((ts1 % 86400u) >> 6) <= 1124u) {
            win_hi = day_base + 0xC4E0u;
            win_lo = day_base - 14400u;
        } else {
            win_lo = day_base + 72000u;
            win_hi = fn_01e04076();
        }

        while (cnt != 0u) {
            uint8_t *fp = *(uint8_t *volatile *)(void *)(g_ram_38b0 + 336);
            uint32_t rec_start;

            fn_01e343fe(fp, (int32_t)off, 0);
            fp = *(uint8_t *volatile *)(void *)(g_ram_38b0 + 336);
            fn_01e343c0(fp, rec, 20u);

            rec_start = rec_w[1];
            if (rec_start >= win_lo && rec_start < win_hi) {
                uint32_t min_start = *(volatile uint32_t *)(void *)(g_ram_253c + 672);
                uint32_t max_end = *(volatile uint32_t *)(void *)(g_ram_253c + 676);
                uint32_t rec_end = rec_w[2];
                uint32_t deep;
                uint32_t light;
                uint32_t rem;

                if ((min_start - 1u) >= rec_start) {
                    *(volatile uint32_t *)(void *)(g_ram_253c + 672) = rec_start;
                }
                if (max_end == 0u || rec_end > max_end) {
                    *(volatile uint32_t *)(void *)(g_ram_253c + 676) = rec_end;
                }
                deep = *(volatile uint32_t *)(void *)(g_ram_253c + 664) +
                       (uint32_t)*(const uint16_t *)(const void *)(rec + 16);
                *(volatile uint32_t *)(void *)(g_ram_253c + 664) = deep;
                light = *(volatile uint32_t *)(void *)(g_ram_253c + 668) +
                        (uint32_t)*(const uint16_t *)(const void *)(rec + 18);
                *(volatile uint32_t *)(void *)(g_ram_253c + 668) = light;
                rem = *(volatile uint32_t *)(void *)(g_ram_253c + 680) +
                      (uint32_t)*(const uint16_t *)(const void *)(rec + 14);
                *(volatile uint32_t *)(void *)(g_ram_253c + 680) = rem;
                *(volatile uint32_t *)(void *)(g_ram_253c + 660) = deep + rem + light;
            }
            off += (uint32_t)*(const uint16_t *)(const void *)(rec + 2);
            cnt--;
        }
    }
    *(volatile uint8_t *)(void *)(g_ram_253c + 1087) = 1u;
}

void fn_01e04d9a(void)
{
    fn_01e02e62(12u);
}
void tk5_sleep_wear_state(void)
    __attribute__((alias("fn_01e04d9a")));

void fn_01e04da0(void)
{
    *(volatile uint8_t *)(void *)(g_ram_4400 + 341) = 1u;
    fn_01e02e62(13u);
}

void fn_01e04db2(uint32_t now_ts)
{
    uint32_t copy_w[2];
    uint32_t evt_w[3];
    uint32_t cal2_w[2];
    uint32_t cal3_w[2];
    uint32_t cal_w[2];
    uint32_t rec_w[3];
    uint8_t *copy_b = (uint8_t *)(void *)copy_w;
    uint8_t *cal2 = (uint8_t *)(void *)cal2_w;
    uint8_t *cal3 = (uint8_t *)(void *)cal3_w;
    uint8_t *cal = (uint8_t *)(void *)cal_w;
    uint8_t *rec = (uint8_t *)(void *)rec_w;
    uint32_t win_lo = 0u;
    uint32_t win_hi = 0u;
    uint32_t hour;
    uint32_t off;
    uint32_t idx;
    int32_t miss;

    if (fn_01e040ae() == 0u) {
        return;
    }
    if (fn_01e042d0() == 0u) {
        return;
    }

    *(volatile uint16_t *)(void *)(g_ram_253c + 880) = 0u;
    fn_01e03e54(cal);
    hour = (uint32_t)cal[4];
    if ((hour & 252u) == 20u) {
        cal[4] = 20u;
        cal[5] = 0u;
        cal[6] = 0u;
        rom_memcpy(copy_b, cal, 8u);
        win_lo = fn_01e03c56(copy_b);
        win_hi = win_lo + 57600u;
    } else if (hour <= 11u) {
        cal[4] = 12u;
        cal[5] = 0u;
        cal[6] = 0u;
        rom_memcpy(copy_b, cal, 8u);
        win_hi = fn_01e03c56(copy_b);
        win_lo = win_hi - 57600u;
    } else if (hour <= 13u) {
        cal[4] = 12u;
        cal[5] = 0u;
        cal[6] = 0u;
        rom_memcpy(copy_b, cal, 8u);
        win_lo = fn_01e03c56(copy_b);
        win_hi = win_lo + 7200u;
    }

    miss = 0;
    for (idx = 0u, off = 0u; idx <= 340u; idx++, off += 12u) {
        uint8_t *fp = *(uint8_t *volatile *)(void *)(g_ram_38b0 + 352);

        fn_01e343fe(fp, (int32_t)off, 0);
        fp = *(uint8_t *volatile *)(void *)(g_ram_38b0 + 352);
        fn_01e343c0(fp, rec, 12u);

        if (rec_w[0] == 0x55AA55AAu) {
            uint8_t stage = rec[4];
            *(volatile uint16_t *)(void *)(g_ram_253c + 880) += 1u;
            miss = 0;
            if ((uint8_t)(stage + 15u) <= 4u) {
                uint32_t seg_ts;
                uint32_t dur;
                uint8_t *ctx;
                uint8_t *arr;
                uint32_t cnt;

                if (*(volatile uint32_t *)(void *)(g_ram_253c + 796) >= 50u) {
                    fn_01e04336();
                    return;
                }
                seg_ts = fn_01e0437e(rec + 5);
                fn_01e03d44(cal3, seg_ts);
                if (seg_ts >= win_lo && seg_ts <= win_hi) {
                    ctx = g_ram_253c + 788;
                    cnt = *(volatile uint32_t *)(void *)(ctx + 8);
                    arr = *(uint8_t *volatile *)(void *)(ctx + 0);
                    rom_memcpy(arr + (cnt << 3), rec + 4, 8u);
                    *(volatile uint32_t *)(void *)(ctx + 8) = cnt + 1u;
                    dur = fn_01e04396((uint32_t)rec[9], (uint32_t)rec[10], (uint32_t)rec[11]);
                    stage = rec[4];
                    if (stage == 241u) {
                        *(volatile uint32_t *)(void *)(g_ram_253c + 800) += dur;
                    } else if (stage == 243u) {
                        *(volatile uint32_t *)(void *)(g_ram_253c + 808) += dur;
                    } else if (stage == 242u) {
                        *(volatile uint32_t *)(void *)(ctx + 16) += dur;
                        arr = *(uint8_t *volatile *)(void *)(ctx + 0);
                        if (arr[0] == 242u) {
                            uint32_t first_ts = fn_01e0437e(arr + 1);
                            *(volatile uint32_t *)(void *)(g_ram_253c + 820) = first_ts;
                            fn_01e03d44(cal2, first_ts);
                        }
                    }
                }
            }
        } else {
            miss++;
            if (miss > 3) {
                break;
            }
        }
    }

    {
        uint32_t cnt = *(volatile uint32_t *)(void *)(g_ram_253c + 796);
        if (cnt != 0u) {
            uint8_t *arr = *(uint8_t *volatile *)(void *)(g_ram_253c + 788);
            const uint8_t *last = arr + (cnt << 3) - 7u;
            uint32_t last_ts = fn_01e0437e(last);
            uint32_t last_dur = fn_01e04396((uint32_t)last[4], (uint32_t)last[5], (uint32_t)last[6]);
            uint32_t end_ts = last_ts + last_dur;

            evt_w[1] = end_ts;
            if (((now_ts - end_ts) >> 4) <= 224u) {
                evt_w[2] = now_ts;
                evt_w[0] = 1u;
            } else {
                evt_w[2] = end_ts;
                evt_w[0] = 3u;
            }
            fn_01e04fb2(evt_w);
        }
    }
}

static void tk5_sleep_append_seg(uint8_t *ctx, uint32_t stage, uint32_t start_ts,
                                 uint32_t dur, uint32_t acc_off)
{
    uint8_t *arr = *(uint8_t *volatile *)(void *)(ctx + 0);
    uint32_t cnt = *(volatile uint32_t *)(void *)(ctx + 8);
    uint8_t *slot = arr + (cnt << 3);

    slot[0] = (uint8_t)stage;
    fn_01e043b2(start_ts, slot + 1);
    arr = *(uint8_t *volatile *)(void *)(ctx + 0);
    cnt = *(volatile uint32_t *)(void *)(ctx + 8);
    fn_01e043a6(dur, arr + (cnt << 3) + 5);
    if (acc_off != 0u) {
        *(volatile uint32_t *)(void *)(ctx + acc_off) += dur;
    }
    fn_01e043c2(stage, start_ts, dur & 0xFFFFu);

    cnt = *(volatile uint32_t *)(void *)(ctx + 8);
    *(volatile uint32_t *)(void *)(ctx + 8) = cnt + 1u;
    if ((cnt + 1u) == *(volatile uint32_t *)(void *)(ctx + 4)) {
        uint32_t new_cap = cnt + 51u;
        uint8_t *new_arr;
        *(volatile uint32_t *)(void *)(g_ram_253c + 792) = new_cap;
        new_arr = (uint8_t *)fn_01e32b3a(new_cap << 3);
        if (new_arr == NULL) {
            fn_01e042ba();
        }
        rom_memcpy(new_arr, *(uint8_t *volatile *)(void *)(ctx + 0),
                   (*(volatile uint32_t *)(void *)(ctx + 4) << 3) - 400u);
        fn_01e32b90(*(uint8_t *volatile *)(void *)(ctx + 0));
        *(uint8_t *volatile *)(void *)(ctx + 0) = new_arr;
    }
}

void fn_01e04fb2(const uint32_t *evt)
{
    uint32_t cal_a_w[2];
    uint32_t cal_b_w[2];
    uint8_t *cal_a = (uint8_t *)(void *)cal_a_w;
    uint8_t *cal_b = (uint8_t *)(void *)cal_b_w;
    uint8_t *ctx = g_ram_253c + 788;

    switch (evt[0]) {
    case 0u: {
        uint32_t start_ts = evt[1];
        void *arr;

        fn_01e03d44(cal_a, start_ts);
        fn_01e03886(ro_01e36638,
                    (uint32_t)*(const uint16_t *)(const void *)(cal_a + 0),
                    (uint32_t)cal_a[2], (uint32_t)cal_a[3],
                    (uint32_t)cal_a[4], (uint32_t)cal_a[5], (uint32_t)cal_a[6]);
        fn_01e041a0(ro_01e36662,
                    (uint32_t)cal_a[4], (uint32_t)cal_a[5], (uint32_t)cal_a[6]);

        rom_memset(ctx + 28, 0, 20u);
        *(volatile uint32_t *)(void *)(ctx + 32) = evt[1];
        *(volatile uint32_t *)(void *)(ctx + 4)  = 50u;
        *(volatile uint32_t *)(void *)(ctx + 20) = 0u;
        *(volatile uint32_t *)(void *)(ctx + 16) = 0u;
        *(volatile uint32_t *)(void *)(ctx + 12) = 0u;
        *(volatile uint32_t *)(void *)(ctx + 8)  = 0u;
        *(volatile uint16_t *)(void *)(ctx + 40) = 0xFFFFu;
        *(volatile uint32_t *)(void *)(ctx + 24) =
            *(volatile uint32_t *)(void *)(g_ram_253c + 552);
        arr = fn_01e32b3a(400u);
        *(void *volatile *)(void *)(ctx + 0) = arr;
        if (arr == NULL) {
            fn_01e042ba();
        }
        fn_01e042be();
        fn_01e04db2(evt[1]);
        break;
    }

    case 1u: {
        uint8_t *arr;
        uint32_t cnt;
        uint32_t start_ts;
        uint32_t dur;

        if (*(void *volatile *)(void *)(g_ram_253c + 788) == NULL) {
            return;
        }
        fn_01e03d44(cal_a, evt[1]);
        fn_01e03d44(cal_b, evt[2]);
        fn_01e041a0(ro_01e3667e,
                    (uint32_t)cal_a[4], (uint32_t)cal_a[5], (uint32_t)cal_a[6],
                    (uint32_t)cal_b[4], (uint32_t)cal_b[5], (uint32_t)cal_b[6]);
        fn_01e03886(ro_01e3667e,
                    (uint32_t)cal_a[4], (uint32_t)cal_a[5], (uint32_t)cal_a[6],
                    (uint32_t)cal_b[4], (uint32_t)cal_b[5], (uint32_t)cal_b[6]);

        *(volatile uint32_t *)(void *)(ctx + 24) =
            *(volatile uint32_t *)(void *)(g_ram_253c + 552);
        start_ts = evt[1];
        dur = evt[2] - start_ts;
        cnt = *(volatile uint32_t *)(void *)(ctx + 8);
        arr = *(uint8_t *volatile *)(void *)(ctx + 0);

        if (cnt != 0u) {
            uint8_t *prev = arr + ((cnt - 1u) << 3);
            if (prev[0] == 242u) {
                uint32_t prev_dur = fn_01e04396((uint32_t)prev[5], (uint32_t)prev[6], (uint32_t)prev[7]);
                uint32_t prev_end = fn_01e0437e(prev + 1) + prev_dur;
                uint32_t gap = start_ts - prev_end;
                if (gap <= 4u) {
                    uint32_t add = gap + dur;
                    uint32_t merged = add + prev_dur;
                    *(volatile uint32_t *)(void *)(g_ram_253c + 804) += add;
                    fn_01e043a6(merged, prev + 5);
                    fn_01e03886(ro_01e366b0, merged / 3600u, (merged % 3600u) / 60u, merged % 60u);
                    fn_01e043c2(242u, evt[1], dur & 0xFFFFu);
                    return;
                }
            }
        }
        tk5_sleep_append_seg(ctx, 242u, start_ts, dur, 16u);
        break;
    }

    case 2u: {
        uint8_t *arr;
        uint32_t cnt;
        uint32_t start_ts;
        uint32_t dur;

        if (*(void *volatile *)(void *)(g_ram_253c + 788) == NULL) {
            return;
        }
        fn_01e03d44(cal_a, evt[1]);
        fn_01e03d44(cal_b, evt[2]);
        fn_01e03886(ro_01e366e0,
                    (uint32_t)cal_a[4], (uint32_t)cal_a[5], (uint32_t)cal_a[6],
                    (uint32_t)cal_b[4], (uint32_t)cal_b[5], (uint32_t)cal_b[6]);

        *(volatile uint32_t *)(void *)(ctx + 24) =
            *(volatile uint32_t *)(void *)(g_ram_253c + 552);
        start_ts = evt[1];
        dur = evt[2] - start_ts;
        cnt = *(volatile uint32_t *)(void *)(ctx + 8);
        arr = *(uint8_t *volatile *)(void *)(ctx + 0);

        if (cnt != 0u) {
            uint8_t *prev = arr + ((cnt - 1u) << 3);
            if (prev[0] == 241u) {
                uint32_t prev_dur = fn_01e04396((uint32_t)prev[5], (uint32_t)prev[6], (uint32_t)prev[7]);
                uint32_t prev_end = fn_01e0437e(prev + 1) + prev_dur;
                uint32_t gap = start_ts - prev_end;
                if ((gap - 1u) <= 3u) {
                    uint32_t add = gap + dur;
                    uint32_t merged = add + prev_dur;
                    *(volatile uint32_t *)(void *)(g_ram_253c + 800) += add;
                    fn_01e043a6(merged, prev + 5);
                    fn_01e03886(ro_01e36711, merged / 3600u, (merged % 3600u) / 60u, merged % 60u);
                    fn_01e043c2(241u, evt[1], dur & 0xFFFFu);
                    return;
                }
            }
        }
        tk5_sleep_append_seg(ctx, 241u, start_ts, dur, 12u);
        break;
    }

    case 3u: {
        uint32_t end_ts;
        uint32_t start_ts;
        uint32_t dur;
        uint32_t tod;
        uint8_t *hdr_base;

        if (*(void *volatile *)(void *)(g_ram_253c + 788) == NULL) {
            return;
        }
        end_ts = evt[2];
        fn_01e03d44(cal_a, end_ts);
        fn_01e03886(ro_01e36800,
                    (uint32_t)*(const uint16_t *)(const void *)(cal_a + 0),
                    (uint32_t)cal_a[2], (uint32_t)cal_a[3],
                    (uint32_t)cal_a[4], (uint32_t)cal_a[5], (uint32_t)cal_a[6]);
        fn_01e041a0(ro_01e36825,
                    (uint32_t)cal_a[4], (uint32_t)cal_a[5], (uint32_t)cal_a[6]);

        hdr_base = g_ram_253c + 800;
        *(volatile uint32_t *)(void *)(hdr_base + 24) = end_ts;
        *(volatile uint16_t *)(void *)(hdr_base + 32) = (uint16_t)*(volatile uint32_t *)(void *)(hdr_base + 0);
        *(volatile uint16_t *)(void *)(hdr_base + 34) = (uint16_t)*(volatile uint32_t *)(void *)(hdr_base + 4);
        *(volatile uint16_t *)(void *)(hdr_base + 30) = (uint16_t)*(volatile uint32_t *)(void *)(hdr_base + 8);
        start_ts = *(volatile uint32_t *)(void *)(hdr_base + 20);
        fn_01e03e54(cal_a);

        tod = end_ts % 86400u;
        dur = end_ts - start_ts;
        if (((tod - 28800u) >> 6) <= 674u) {
            if ((dur - 660u) <= 0xFA8Bu) {
                fn_01e048f4();
                fn_01e04a18(ctx + 28,
                            *(const uint8_t *volatile *)(void *)(ctx + 0),
                            (uint32_t)*(volatile uint16_t *)(void *)(ctx + 8));
                fn_01e04c68();
            } else {
                fn_01e041a0(ro_01e3683b, ro_01e36bca, dur / 60u);
            }
        } else if (dur >= 660u) {
            fn_01e048f4();
            fn_01e04a18(ctx + 28,
                        *(const uint8_t *volatile *)(void *)(ctx + 0),
                        (uint32_t)*(volatile uint16_t *)(void *)(ctx + 8));
            fn_01e04c68();
        } else {
            fn_01e041a0(ro_01e36860, ro_01e36856);
        }

        fn_01e04336();
        fn_01e32b90(*(void *volatile *)(void *)(ctx + 0));
        *(volatile uint32_t *)(void *)(ctx + 0)  = 0u;
        *(volatile uint32_t *)(void *)(ctx + 4)  = 0u;
        *(volatile uint32_t *)(void *)(ctx + 8)  = 0u;
        *(volatile uint8_t *)(void *)(g_ram_253c + 836) = 0u;
        *(volatile uint32_t *)(void *)(ctx + 24) = 0u;
        fn_01e042be();
        break;
    }

    case 5u: {
        uint8_t *arr;
        uint32_t cnt;
        uint32_t start_ts;
        uint32_t dur;

        if (*(void *volatile *)(void *)(g_ram_253c + 788) == NULL) {
            return;
        }
        fn_01e03d44(cal_a, evt[1]);
        fn_01e03d44(cal_b, evt[2]);
        fn_01e041a0(ro_01e36740,
                    (uint32_t)cal_a[4], (uint32_t)cal_a[5], (uint32_t)cal_a[6],
                    (uint32_t)cal_b[4], (uint32_t)cal_b[5], (uint32_t)cal_b[6]);
        fn_01e03886(ro_01e36740,
                    (uint32_t)cal_a[4], (uint32_t)cal_a[5], (uint32_t)cal_a[6],
                    (uint32_t)cal_b[4], (uint32_t)cal_b[5], (uint32_t)cal_b[6]);

        *(volatile uint32_t *)(void *)(ctx + 24) =
            *(volatile uint32_t *)(void *)(g_ram_253c + 552);
        start_ts = evt[1];
        dur = evt[2] - start_ts;
        cnt = *(volatile uint32_t *)(void *)(ctx + 8);
        arr = *(uint8_t *volatile *)(void *)(ctx + 0);

        if (cnt != 0u) {
            uint8_t *prev = arr + ((cnt - 1u) << 3);
            if (prev[0] == 243u) {
                uint32_t prev_dur = fn_01e04396((uint32_t)prev[5], (uint32_t)prev[6], (uint32_t)prev[7]);
                uint32_t prev_end = fn_01e0437e(prev + 1) + prev_dur;
                uint32_t gap = start_ts - prev_end;
                if (gap <= 4u) {
                    uint32_t add = gap + dur;
                    uint32_t merged = add + prev_dur;
                    *(volatile uint32_t *)(void *)(g_ram_253c + 808) += add;
                    fn_01e043a6(merged, prev + 5);
                    fn_01e03886(ro_01e36770, merged / 3600u, (merged % 3600u) / 60u, merged % 60u);
                    fn_01e043c2(243u, evt[1], dur & 0xFFFFu);
                    return;
                }
            }
        }
        tk5_sleep_append_seg(ctx, 243u, start_ts, dur, 20u);
        break;
    }

    case 6u: {
        uint8_t *arr;
        uint32_t cnt;
        uint32_t start_ts;
        uint32_t dur;

        if (*(void *volatile *)(void *)(g_ram_253c + 788) == NULL) {
            return;
        }
        fn_01e03d44(cal_a, evt[1]);
        fn_01e03d44(cal_b, evt[2]);
        fn_01e041a0(ro_01e3679e,
                    (uint32_t)cal_a[4], (uint32_t)cal_a[5], (uint32_t)cal_a[6],
                    (uint32_t)cal_b[4], (uint32_t)cal_b[5], (uint32_t)cal_b[6]);
        fn_01e03886(ro_01e3679e,
                    (uint32_t)cal_a[4], (uint32_t)cal_a[5], (uint32_t)cal_a[6],
                    (uint32_t)cal_b[4], (uint32_t)cal_b[5], (uint32_t)cal_b[6]);

        *(volatile uint32_t *)(void *)(ctx + 24) =
            *(volatile uint32_t *)(void *)(g_ram_253c + 552);
        start_ts = evt[1];
        dur = evt[2] - start_ts;
        cnt = *(volatile uint32_t *)(void *)(ctx + 8);
        arr = *(uint8_t *volatile *)(void *)(ctx + 0);

        if (cnt != 0u) {
            uint8_t *prev = arr + ((cnt - 1u) << 3);
            if (prev[0] == 244u) {
                uint32_t prev_dur = fn_01e04396((uint32_t)prev[5], (uint32_t)prev[6], (uint32_t)prev[7]);
                uint32_t prev_end = fn_01e0437e(prev + 1) + prev_dur;
                uint32_t gap = start_ts - prev_end;
                if (gap <= 4u) {
                    uint32_t merged = prev_dur + dur + gap;
                    fn_01e043a6(merged, prev + 5);
                    fn_01e03886(ro_01e367d0, merged / 3600u, (merged % 3600u) / 60u, merged % 60u);
                    fn_01e043c2(244u, evt[1], dur & 0xFFFFu);
                    return;
                }
            }
        }
        tk5_sleep_append_seg(ctx, 244u, start_ts, dur, 0u);
        break;
    }

    case 7u: {
        uint32_t start_ts = evt[1];
        uint32_t end_ts = evt[2];
        uint32_t dur;
        uint32_t cnt;
        uint8_t *arr;
        uint8_t *slot;

        fn_01e03d44(cal_a, start_ts);
        fn_01e03d44(cal_b, end_ts);
        fn_01e041a0(ro_01e36879,
                    (uint32_t)cal_a[4], (uint32_t)cal_a[5], (uint32_t)cal_a[6],
                    (uint32_t)cal_b[4], (uint32_t)cal_b[5], (uint32_t)cal_b[6]);

        *(volatile uint32_t *)(void *)(ctx + 24) =
            *(volatile uint32_t *)(void *)(g_ram_253c + 552);
        cnt = *(volatile uint32_t *)(void *)(ctx + 8);
        arr = *(uint8_t *volatile *)(void *)(ctx + 0);
        slot = arr + (cnt << 3);
        slot[0] = 245u;
        fn_01e043b2(start_ts, slot + 1);
        dur = end_ts - start_ts;
        cnt = *(volatile uint32_t *)(void *)(ctx + 8);
        arr = *(uint8_t *volatile *)(void *)(ctx + 0);
        fn_01e043a6(dur, arr + (cnt << 3) + 5);
        *(volatile uint32_t *)(void *)(ctx + 16) += dur;
        *(volatile uint32_t *)(void *)(ctx + 8) += 1u;
        break;
    }

    case 9u: {
        void *arr = *(void *volatile *)(void *)(g_ram_253c + 788);
        if (arr != NULL) {
            fn_01e32b90(arr);
            *(void *volatile *)(void *)(g_ram_253c + 788) = NULL;
        }
        *(volatile uint32_t *)(void *)(g_ram_253c + 792) = 0u;
        *(volatile uint32_t *)(void *)(g_ram_253c + 796) = 0u;
        *(volatile uint32_t *)(void *)(g_ram_253c + 812) = 0u;
        *(volatile uint8_t *)(void *)(g_ram_253c + 836)  = 0u;
        fn_01e04336();
        break;
    }

    case 10u: {
        uint32_t wear = fn_01e03e6c();
        if ((wear | 1u) == 5u) {
            void (*cb)(uint32_t, uint32_t);
            fn_01e03886(ro_01e364ec, (wear == 4u) ? ro_01e364e4 : ro_01e364e7);
            cb = *(void (*volatile *)(uint32_t, uint32_t))(void *)(g_ram_4a70 + 212);
            cb(1u, (wear == 4u) ? 0u : 1u);
        } else if (*(volatile uint8_t *)(void *)(g_ram_4400 + 335) != 0u) {
            *(volatile uint16_t *)(void *)(g_ram_4400 + 330) += 1u;
        } else {
            *(volatile uint8_t *)(void *)(g_ram_4400 + 340) = 1u;
            fn_01e04d88();
            fn_01e04d9a();
        }
        break;
    }

    case 11u:
        if ((fn_01e03e6c() | 1u) != 5u) {
            fn_01e04da0();
        }
        break;

    case 4u:
    case 8u:
    default:
        fn_01e03886(ro_01e368a9);
        break;
    }
}
void tk5_sleep_evt_dispatch(const uint32_t *evt)
    __attribute__((alias("fn_01e04fb2")));

#else /* TK5_HOST_TEST */

typedef int tk5_userlog_fs_host_stub_t;

#endif /* !TK5_HOST_TEST */
