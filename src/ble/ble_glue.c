/* TK5 OEM Tasks, BLE ATT/L2CAP Glue, AES-CCM, Buffer Pool & Format Serializer
 * (Slice S13 of asm/reloc/10_text1_tu00.S, lines 35973..39632,
 *  0x01e13d80..0x01e15c04).
 *
 * Dissolves all 43 unreplaced gates (skipping the 13 already in fuel_lut.c:
 * fn_01e13e56, fn_01e13e62, fn_01e13e8a, fn_01e146e2, fn_01e147ee,
 * fn_01e14834, fn_01e148f6, fn_01e153a0, fn_01e15452, fn_01e157ac,
 * fn_01e1584c, fn_01e158ce, fn_01e15bd8):
 *   fn_01e13d80, fn_01e13d92, fn_01e13e1e, fn_01e13e6e, fn_01e13eb6,
 *   fn_01e13f40, fn_01e14340 (+ absorbed C51 fn_01e1449a),
 *   fn_01e144a2 (+ absorbed C52 fn_01e1457e), fn_01e14580, fn_01e145ac,
 *   fn_01e1473c, fn_01e14762, fn_01e14792, fn_01e14868, fn_01e1489e,
 *   fn_01e14922, fn_01e1497c (+ absorbed C53 fn_01e1535c),
 *   fn_01e15360, fn_01e153b6, fn_01e153f8, fn_01e15546, fn_01e156d8,
 *   fn_01e15744 (+ alias tk5_obj_slot_pick_apply), fn_01e1576e, fn_01e15788,
 *   fn_01e157ba (+ alias tk5_obj_list_insert_if_fresh),
 *   fn_01e157e4 (+ alias tk5_algo_call_157e4), fn_01e1580c, fn_01e1582e,
 *   fn_01e1583e, fn_01e15846, fn_01e15860, fn_01e158aa, fn_01e158ac,
 *   fn_01e158e2, fn_01e15a5c, fn_01e15a6c (+ absorbed C54 fn_01e15bce),
 *   fn_01e15bd4 (+ alias tk5_algo_call_15bd4),
 *   fn_01e15c04 (+ alias tk5_algo_rom_20ed462).
 */

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

#include "ac632n/mmio.h"
#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

#define TK5_CSYNC() __asm__ volatile("csync" ::: "memory")

/* Hardware MMIO addresses used by Slice S13 */
#define TK5_P11_RTC_BASE     0x001A0FB3u /* 1707955 */
#define TK5_P11_RTC_CTRL     0x001A1FF3u /* base + 4160 */
#define TK5_P11_RTC_ACK      0x001A0F6Fu /* ctrl - 4228 */
#define TK5_P11_CAL_REG      0x001A0FADu /* 1707949 */
#define TK5_P33_TRIM_BASE    0x001A1843u /* 1707949 + 2198 */
#define TK5_P33_BIT1_REG     0x001A1817u /* 1710103 */
#define TK5_P33_BIT0_REG     0x001A1894u /* 1710228 */
#define TK5_P33_EFUSE_BASE   0x001A18B0u /* 1710256 */
#define TK5_AES_BASE         0x001E4300u /* 1983232 */
#define TK5_SYSCFG_MAGIC     0xAA55u

/* Stock rodata symbols (asm/reloc/20_rodata.S) */
extern const uint8_t ro_01e35f90[];
extern const char    ro_01e36440[];
extern const char    ro_01e36937[];
extern const char    ro_01e36a72[];
extern const char    ro_01e37558[];
extern const uint8_t ro_01e385b0[];
extern const uint8_t ro_01e387e8[];
extern const uint8_t ro_01e387f4[];
extern const uint8_t ro_01e38800[];
extern const uint8_t ro_01e38c40[];
extern const uint8_t ro_01e38c48[];
extern const uint8_t ro_01e39146[];

/* External C / asm callees */
extern void     fn_020056a8(void);
extern void     fn_02005860(void);
extern void     fn_02005864(void);
extern void     fn_0200587e(void);
extern void     fn_020058a2(uint32_t us);

extern void     fn_01e0025c(uint32_t mux);
extern void     fn_01e0028e(uint32_t ch);
extern uint32_t fn_01e002da(uint32_t denom, uint32_t numer);
extern void     fn_01e00304(uint16_t *tbl, uint32_t v);
extern void     fn_01e0031e(void);
extern void     fn_01e00402(void);
extern uint32_t fn_01e00438(void *obj);
extern void     fn_01e005a8(uint32_t mode);
extern void     fn_01e01e18(uint32_t seed, void *buf, uint32_t len, uint32_t flag);
extern uint32_t fn_01e01e62(const void *buf, uint32_t len);
extern void     fn_01e023ae(void);
extern void     fn_01e03998(uint32_t sel, uint8_t *out);
extern void     fn_01e03bd8(const uint8_t *dt);
extern void     fn_01e03bec(const uint8_t *dt);
extern void     fn_01e05d08(uint32_t flag);
extern void     fn_01e05ef6(void);
extern void     fn_01e06722(void);
extern void     fn_01e06756(void);
extern uint32_t fn_01e07638(void);
extern uint32_t fn_01e07a7e(uint32_t mode);
extern uint32_t fn_01e07aa4(void);
extern void     fn_01e09e26(void);
extern void     fn_01e09f3e(void);
extern void     fn_01e0a388(void *slot);
extern void     fn_01e0b0c4(uint32_t key, uint32_t val);
extern uint32_t fn_01e0b0fa(void);
extern uint32_t fn_01e0b114(uint32_t ch);
extern void     fn_01e0b174(void);
extern void     fn_01e0b256(void);
extern void     fn_01e0c81a(void);
extern void     fn_01e0d570(void);
extern void     fn_01e0ee86(void);
extern void     fn_01e0f9c2(const void *cfg);
extern void     fn_01e12930(uint32_t val);
extern void     fn_01e1296e(void);
extern void     fn_01e12ae4(void);
extern void     fn_01e1302e(void);
extern void     fn_01e13548(void);
extern void     fn_01e1378e(void);
extern void     fn_01e1379a(void);
extern void     fn_01e137a8(void);
extern void     fn_01e137c8(void);
extern void     fn_01e13bb2(void);
extern void     fn_01e13d60(void);
extern void     fn_01e13d70(void);
extern uint32_t fn_01e13e56(void);
extern uint32_t fn_01e13e62(void);
extern void     fn_01e13e8a(uint32_t key);
extern void     fn_01e146e2(void *obj);
extern uint32_t fn_01e147ee(const void *obj, uint32_t flags);
extern void    *fn_01e14834(uint32_t key);
extern uint32_t fn_01e148f6(void *obj, uint32_t key);
extern void     fn_01e153a0(const uint8_t *src, uint8_t *dst, uint32_t n);

extern uint32_t fn_01e2bfc4(const void *buf, uint32_t off);
extern uint32_t fn_01e2bfd2(void *it);
extern void    *fn_01e2bfee(void *it);
extern int32_t  fn_01e2c338(uint32_t op, uint32_t argc, ...);
extern void     fn_01e2c5c6(void *base, uint32_t off, uint32_t v);
extern void     fn_01e2c8dc(uint32_t mtu);
extern void     fn_01e2cae2(void);
extern void     fn_01e2cd08(void);
extern void     fn_01e2cd1e(void);
extern void     fn_01e2cd2e(void);
extern void     fn_01e2d414(void *it, void *list_head);
extern void     fn_01e2f6ae(void);
extern void     fn_01e2f992(uint32_t io_cap);
extern void     fn_01e2f9b4(void);
extern void     fn_01e2fad6(uint32_t auth_req);
extern void     fn_01e2faea(uint32_t min_k, uint32_t max_k);
extern void     fn_01e2fafc(uint32_t flag);
extern void     fn_01e2fb18(uint32_t flag);
extern void     fn_01e2fb48(void);
extern void     fn_01e2fb60(void);
extern void     fn_01e31ba0(void);
extern void     fn_01e31bb0(void *a, void *b);
extern uint32_t fn_01e32430(void (*cb)(void), uint32_t period, uint32_t prio);
extern uint32_t fn_01e3253c(void *priv, void (*cb)(void *), uint32_t ms);
extern uint32_t fn_01e32592(void *priv, void (*cb)(void *), uint32_t ms);
extern void     fn_01e3291e(uint32_t id, void *priv);
extern void    *fn_01e32b3a(uint32_t size);
extern void     fn_01e32b90(void *ptr);
extern void     fn_01e32d0c(uint32_t irq, uint32_t prio, void (*isr)(void));
extern void     fn_01e34224(void (*entry)(void), void *arg, const char *name);
extern void     fn_01e34ec0(void);
extern int32_t  fn_01e35320(uint32_t item_id, const void *buf, uint32_t len);
extern int32_t  fn_01e353b8(uint32_t item_id, void *buf, uint32_t len);
extern void     fn_01e35b68(void *intent);
extern uint32_t fn_01e3a614(uint32_t v);
extern void     fn_01e425f4(void *buf, uint32_t len);
extern void     fn_01e42c7e(void);

/* Forward declarations within Slice S13 */
void fn_01e15860(void *list_v);
void fn_01e15a6c(void);

/* -------------------------------------------------------------------------
 * 1. P33 / EFUSE / ADC / RTC Boot Calibration & Task Init
 * ------------------------------------------------------------------------- */

/* sub_01e13d80 (10_text1_tu00.S:35975) — enable P33 bit0 & select ADC mux 1 */
void fn_01e13d80(void)
{
    volatile uint8_t *reg = (volatile uint8_t *)(uintptr_t)TK5_P33_BIT0_REG;
    *reg = (uint8_t)(*reg | 1u);
    fn_01e0025c(1u);
}

/* sub_01e13d92 (10_text1_tu00.S:35988) — load & step P33 trim syscfg ID 99 */
uint32_t fn_01e13d92(void)
{
    uint8_t *base = g_ram_4400;
    uint8_t *buf = base + 128u;

    rom_memset(buf, 255, 132u);
    if (fn_01e353b8(99u, buf, 132u) < 1) {
        return 1u;
    }

    uint32_t b0 = base[256];
    uint32_t b1 = base[257];
    uint32_t b2 = base[258];
    uint32_t b3 = base[259];

    if (b1 == 255u || b3 == 255u || b0 == 255u || b2 == 255u) {
        return 1u;
    }

    uint32_t flags = *(uint32_t *)(void *)(g_ram_3ab0 + 4u);
    if ((flags & 0x03000800u) != 0u) {
        uint32_t next3 = b3 + 1u;
        if (next3 <= 14u) {
            if ((int32_t)(b3 - b1) > 1) {
                return 1u;
            }
            base[259] = (uint8_t)next3;
        }
        uint32_t next2 = b2 + 1u;
        if (next2 <= 14u) {
            if ((int32_t)(b2 - b0) > 1) {
                return 1u;
            }
            base[258] = (uint8_t)next2;
        }
        (void)fn_01e35320(99u, buf, 132u);
    }
    return 0u;
}

/* sub_01e13e1e (10_text1_tu00.S:36042) — read & cache 32-bit P33 eFuse word */
uint32_t fn_01e13e1e(void)
{
    uint32_t *slot = (uint32_t *)(void *)g_ram_38a0;
    uint32_t val = *slot;
    if (val != 0u) {
        return val;
    }

    volatile uint8_t *efuse = (volatile uint8_t *)(uintptr_t)TK5_P33_EFUSE_BASE;
    efuse[0] = 64u;

    uint32_t reg = 0u;
    uint32_t shift = 0u;
    val = 0u;
    do {
        efuse[1] = (uint8_t)(reg | 130u);
        uint32_t b = efuse[2];
        efuse[1] = 0u;
        val |= b << shift;
        shift += 8u;
        reg += 4u;
    } while (shift != 32u);

    *slot = val;
    return val;
}

/* sub_01e13e6e (10_text1_tu00.S:36093) — save trim pair to syscfg ID 99 */
int32_t fn_01e13e6e(uint32_t a, uint32_t b)
{
    uint8_t *buf = g_ram_4480;
    buf[131] = (uint8_t)a;
    buf[129] = (uint8_t)a;
    buf[130] = (uint8_t)b;
    buf[128] = (uint8_t)b;
    return fn_01e35320(99u, buf, 132u);
}

/* sub_01e13eb6 (10_text1_tu00.S:36138) — P11 RTC init & cold-boot sync */
void fn_01e13eb6(void)
{
    if ((g_ram_3ab0[7] & 4u) != 0u) {
        fn_01e1296e();
    }

    volatile uint8_t *reg = (volatile uint8_t *)(uintptr_t)TK5_P33_BIT1_REG;
    *reg = (uint8_t)(*reg | 2u);

    if (g_ram_38b0[34] != 0u) {
        fn_01e03bd8(ro_01e38c40);
        fn_01e03bec(ro_01e38c48);

        volatile uint8_t *rtc = (volatile uint8_t *)(uintptr_t)TK5_P11_RTC_BASE;
        rtc[14] = 0u;
        fn_01e12ae4();
        fn_02005860();
        rtc[0] = 3u;

        volatile uint8_t *ctrl = (volatile uint8_t *)(uintptr_t)TK5_P11_RTC_CTRL;
        volatile uint8_t *ack = (volatile uint8_t *)(uintptr_t)TK5_P11_RTC_ACK;
        ctrl[7] = 16u;
        for (;;) {
            TK5_CSYNC();
            if ((ctrl[1] & 16u) == 0u) {
                continue;
            }
            if (ack[0] == 3u) {
                break;
            }
        }
        ctrl[0] = 16u;
        fn_02005864();
    }

    uint32_t dt_w[2];
    dt_w[1] = 0u;
    dt_w[0] = 0u;
    fn_01e03998(3u, (uint8_t *)dt_w);
}

/* sub_01e13f40 (10_text1_tu00.S:36192) — board early boot, trim, ADC & syscfg */
void fn_01e13f40(void)
{
    fn_01e13548();
    fn_01e1378e();
    fn_01e1379a();
    fn_01e137a8();
    fn_01e137c8();
    fn_01e13bb2();
    fn_01e13d60();
    fn_01e13d70();
    fn_01e13d80();

    uint32_t need_cal = fn_01e13d92();
    uint32_t efuse_w = fn_01e13e1e();

    volatile uint8_t *cal_reg = (volatile uint8_t *)(uintptr_t)TK5_P11_CAL_REG;
    volatile uint8_t *trim_reg = (volatile uint8_t *)(uintptr_t)TK5_P33_TRIM_BASE;

    uint32_t trim_a;
    uint32_t trim_b;
    uint32_t save_ok;

    if (need_cal != 0u) {
        trim_a = ro_01e35f90[(efuse_w >> 24) & 3u];
        *cal_reg = (uint8_t)trim_a;

        uint32_t found = 0u;
        uint32_t lo = 15u;
        uint32_t hi = 240u;
        uint32_t mv = 0u;
        while (hi != 0u) {
            (void)trim_reg[1];
            trim_reg[1] = (uint8_t)(hi | lo);
            fn_020058a2(2000u);
            mv = fn_01e0b114(524301u);
            if (mv < 1050u) {
                found = lo;
                break;
            }
            hi -= 16u;
            lo -= 1u;
        }

        save_ok = 1u;
        uint32_t bump = ((mv < 1000u) ? 1u : 0u) & ((found < 15u) ? 1u : 0u);
        trim_b = found + bump;
        if ((uint32_t)(trim_b - 8u) >= 5u) {
            trim_b = 12u;
            save_ok = 0u;
        }
    } else {
        uint32_t v = fn_01e13e56();
        trim_a = (v < 4u) ? 7u : v;
        *cal_reg = (uint8_t)trim_a;
        save_ok = 1u;
        trim_b = fn_01e13e62();
    }

    (void)trim_reg[1];
    trim_reg[1] = (uint8_t)((trim_b << 4) | trim_b);
    fn_020058a2(2000u);
    (void)trim_reg[0];
    trim_reg[0] = (uint8_t)((trim_b + 250u) | 112u);

    if (save_ok != 0u && need_cal != 0u && trim_a != 255u &&
        (trim_b & 0xFFu) != 255u) {
        (void)fn_01e13e6e(trim_a, trim_b);
    }

    rom_memset(g_ram_4640, 255, 176u);

    uint8_t *cb_root = g_ram_3cb0;
    uint16_t *tbl_vbg = (uint16_t *)(void *)(cb_root + 418u);
    uint16_t *tbl_vbat = (uint16_t *)(void *)(cb_root + 384u);
    rom_memset(tbl_vbg, 0, 34u);
    rom_memset(tbl_vbat, 0, 34u);

    ac632n_mmio_write32(AC632N_MMIO_ADC_BASE, 0u);

    fn_01e13e8a(13u);
    fn_01e0b0c4(13u, 500u);
    fn_01e13e8a(327693u);
    fn_01e0b0c4(327693u, 500u);
    fn_01e13e8a(196621u);
    fn_01e0b0c4(196621u, 500u);

    fn_01e0028e(13u);
    uint32_t sum = 0u;
    for (uint32_t i = 17u; i != 0u; i--) {
        sum += fn_01e0b0fa();
    }
    fn_01e00304(tbl_vbg, (sum / 17u) & 0xFFFFu);

    fn_01e0028e(327693u);
    sum = 0u;
    for (uint32_t i = 17u; i != 0u; i--) {
        sum += fn_01e0b0fa();
    }
    fn_01e00304(tbl_vbat, (sum / 17u) & 0xFFFFu);

    fn_01e0028e(196621u);
    sum = 0u;
    for (uint32_t i = 17u; i != 0u; i--) {
        sum += fn_01e0b0fa();
    }
    uint32_t avg3 = sum / 17u;
    uint32_t vbg_val = fn_01e00438(tbl_vbg);
    uint32_t batt_mv = fn_01e002da(vbg_val, avg3);

    uint8_t *dev = g_ram_38b0;
    *(uint16_t *)(void *)(dev + 44u) = (uint16_t)batt_mv;

    fn_01e32d0c(23u, 0u, fn_01e00402);
    (void)fn_01e32430(fn_01e0031e, 5u, 0u);

    uint32_t name_w[32];
    uint8_t *name_buf = (uint8_t *)name_w;
    rom_memset(name_buf, 0, 128u);
    rom_memset(name_buf, 0, 128u);

    int32_t name_len = fn_01e353b8(101u, name_buf, 32u);
    uint8_t *fuel = g_ram_0b10;
    if (name_len >= 0) {
        uint8_t *dst_name = fuel + 268u;
        rom_memset(dst_name, 0, 32u);
        if (name_len >= 32) {
            rom_memcpy(dst_name, name_buf, 32u);
            fuel[299] = 0u;
        } else {
            rom_memcpy(dst_name, name_buf, (uint32_t)name_len);
        }
    }

    uint32_t cfg601;
    if (fn_01e353b8(601u, cb_root + 458u, 1u) >= 0) {
        cfg601 = cb_root[458];
    } else {
        cfg601 = 10u;
        cb_root[458] = 10u;
    }
    (void)fn_01e3a614(cfg601);

    cb_root[452] = 14u;
    cb_root[454] = 14u;
    *(uint16_t *)(void *)(cb_root + 480u) = 365u;
    *(uint32_t *)(void *)(cb_root + 476u) = 24248320u;

    uint32_t mac_w[3];
    uint8_t *zero6 = (uint8_t *)mac_w;
    uint8_t *mac6 = zero6 + 6u;
    *(uint32_t *)(void *)zero6 = 0u;
    *(uint16_t *)(void *)(zero6 + 4u) = 0u;

    int32_t mac_ret = fn_01e353b8(102u, mac6, 6u);
    if (mac_ret != 6 || rom_memcmp(mac6, ro_01e385b0, 6u) == 0 ||
        rom_memcmp(mac6, zero6, 6u) == 0) {
        fn_01e425f4(mac6, 6u);
        (void)fn_01e35320(102u, mac6, 6u);
    }

    (void)fn_01e353b8(102u, g_ram_3c64, 6u);
    if (rom_memcmp(g_ram_3c64, ro_01e385b0, 6u) == 0) {
        fn_01e425f4(g_ram_3c64, 6u);
        (void)fn_01e35320(102u, g_ram_3c64, 6u);
    }
    rom_memcpy(fuel + 300u, mac6, 6u);

    uint32_t cal9_w[3];
    uint8_t *cal9 = (uint8_t *)cal9_w;
    if (fn_01e353b8(607u, cal9, 9u) >= 1) {
        uint8_t *dst9 = fuel + 92u;
        *(uint16_t *)(void *)(dst9 + 0u) = *(uint16_t *)(void *)(cal9 + 0u);
        *(uint16_t *)(void *)(dst9 + 2u) = *(uint16_t *)(void *)(cal9 + 2u);
        *(uint16_t *)(void *)(dst9 + 4u) = *(uint16_t *)(void *)(cal9 + 4u);
        *(uint16_t *)(void *)(dst9 + 6u) = *(uint16_t *)(void *)(cal9 + 6u);
        dst9[8] = cal9[8];
    }

    fn_01e42c7e();
    fn_01e34ec0();
    fn_01e13eb6();

    uint8_t *hdr = dev + 208u;
    *(uint32_t *)(void *)hdr = 0u;
    rom_memset(hdr + 4u, 0, 4u);

    int32_t hdr_ret = fn_01e353b8(7u, hdr + 4u, 4u);
    uint32_t load_slots = 1u;
    if (hdr_ret < 1 || *(uint16_t *)(void *)(hdr + 4u) != TK5_SYSCFG_MAGIC) {
        if (fn_01e07a7e(255u) != 0u) {
            load_slots = 0u;
        }
    }

    if (load_slots != 0u) {
        uint32_t rec_w[3];
        uint8_t *rec = (uint8_t *)rec_w;
        uint32_t item_id = 2u;
        for (uint32_t off = 0u; off != 50u; off += 10u, item_id++) {
            uint8_t *slot = g_ram_3ea0 + 304u + off;
            rom_memset(slot, 0, 10u);
            rec_w[2] = 0u;
            rec_w[1] = 0u;
            rec_w[0] = 0u;
            if (fn_01e353b8(item_id & 0xFFFFu, rec, 12u) >= 1 &&
                *(uint16_t *)(void *)rec == TK5_SYSCFG_MAGIC) {
                rom_memcpy(slot, rec + 2u, 10u);
            }
        }

        if (dev[216] != 0u) {
            fn_01e12930(dev[214]);
            dev[216] = 1u;
        } else if (fn_01e07aa4() == 0u) {
            dev[216] = 1u;
        }
    }

    fn_01e005a8((cb_root[200] != 0u) ? 2u : 3u);
}

/* Cluster C51: sub_01e14340 + absorbed sub_01e1449a (10_text1_tu00.S:36580) */
void fn_01e14340(void)
{
    uint8_t *dev = g_ram_38b0;
    uint32_t mode = *(uint16_t *)(void *)(dev + 152u);

    if (mode != 0u && mode != 23040u) {
        uint32_t cnt = 6u;
        do {
            fn_01e1302e();
            cnt = (cnt - 1u) & 0xFFu;
        } while (cnt != 0u);
        fn_01e05d08(1u);
        fn_01e0ee86();
        for (;;) {
        }
    }

    uint8_t *cb_blk = dev + 384u;
    *(void (**)(void))(void *)(cb_blk + 8u) = fn_01e05ef6;
    dev[22] = 0u;
    fn_01e0f9c2(ro_01e387f4);

    *(void (**)(void))(void *)(cb_blk + 12u) = fn_01e06722;
    cb_blk[20] = 0u;
    cb_blk[16] = 0u;
    cb_blk[24] = 0u;
    fn_01e0f9c2(ro_01e38800);

    *(void (**)(void))(void *)(cb_blk + 0u) = fn_01e06756;
    cb_blk[4] = 0u;
    fn_01e0f9c2(ro_01e387e8);

    if (*(uint32_t *)(void *)(dev + 160u) == 0u) {
        fn_01e0a388(dev + 160u);
    }

    uint8_t *tbl = g_ram_08b4;
    uint8_t *cb_root = g_ram_3cb0;
    if (tbl[12] == 0u) {
        rom_memset(tbl, 0, 16u);
        uint32_t flags = cb_root[258];
        *(uint32_t *)(void *)(tbl + 8u) = 11u;
        tbl[12] = 1u;
        if ((flags & 64u) == 0u) {
            uint8_t *node = cb_root + 236u;
            rom_memset(node, 0, 24u);
            *(void (**)(void))(void *)node = fn_01e0c81a;
            node[22] = (uint8_t)(node[22] | 64u);
        }
    }

    fn_01e34224(fn_01e0b256, NULL, ro_01e36a72);
    fn_01e34224(fn_01e0d570, NULL, ro_01e37558);
    fn_01e34224(fn_01e09f3e, NULL, ro_01e36937);
    fn_020056a8();
    fn_01e09e26();

    if (cb_root[200] == 0u) {
        uint32_t low_cnt = 0u;
        uint32_t ok_cnt = 0u;
        for (;;) {
            fn_01e023ae();
            uint32_t mv = fn_01e07638();
            uint32_t thresh = *(uint16_t *)(void *)(cb_root + 480u);
            if (mv < thresh) {
                low_cnt = (low_cnt + 1u) & 0xFFu;
                ok_cnt = 0u;
                if (low_cnt >= 11u) {
                    /* Absorbed fn_01e1449a -> L_code_01e1448e */
                    rom_os_time_dly(100u);
                    fn_01e05d08(1u);
                    fn_01e0ee86();
                    for (;;) {
                    }
                }
            } else {
                ok_cnt = (ok_cnt + 1u) & 0xFFu;
                low_cnt = 0u;
                if (ok_cnt > 10u) {
                    break;
                }
            }
        }
    }

    fn_01e0b174();

    uint32_t intent[4];
    intent[2] = 0u;
    intent[3] = 0u;
    intent[0] = (uint32_t)(uintptr_t)ro_01e36440;
    intent[1] = 1u;
    fn_01e35b68(intent);
    cb_root[201] = 1u;
}

/* Inert stub for absorbed Cluster C51 tail fn_01e1449a */
void fn_01e1449a(void) {}

/* Cluster C52: sub_01e144a2 + absorbed sub_01e1457e (10_text1_tu00.S:36711) */
void fn_01e144a2(void)
{
    uint8_t *dev = g_ram_38b0;
    dev[4] = 0u;
    fn_01e2cae2();

    uint8_t *fuel = g_ram_0b10;
    uint8_t **sm_slot = (uint8_t **)(void *)(fuel + 160u);
    if (*sm_slot != NULL) {
        fn_01e2f6ae();
        fn_01e2f9b4();
        fn_01e2f992((uint32_t)((*sm_slot)[0] >> 4));
        fn_01e2fad6((uint32_t)(*sm_slot)[1]);
        fn_01e2faea((uint32_t)(*sm_slot)[2], (uint32_t)(*sm_slot)[3]);
        fn_01e2fafc((uint32_t)((*sm_slot)[0] & 1u));
        fn_01e2fb18((uint32_t)(((*sm_slot)[0] >> 2) & 1u));
        fn_01e2fb48();
        if ((((*sm_slot)[0] >> 4) | 4u) == 4u) {
            fn_01e2fb60();
        }
    }

    fn_01e31ba0();
    uint8_t *ota = g_ram_3ea0;
    void **cb_pair = *(void ***)(void *)(ota + 40u);
    fn_01e31bb0(cb_pair[0], cb_pair[1]);
    ota[54] = 1u;

    fn_01e2cd08();
    fn_01e2cd1e();

    uint32_t mtu = *(uint16_t *)(void *)(fuel + 144u);
    uint32_t extra = *(uint16_t *)(void *)(fuel + 146u);
    uint32_t pool_sz = mtu + extra + 188u;
    void *pool = *(void **)(void *)(dev + 92u);
    if (pool == NULL) {
        pool = fn_01e32b3a(pool_sz);
        *(void **)(void *)(dev + 92u) = pool;
        if (pool == NULL) {
            /* Absorbed fn_01e1457e */
            for (;;) {
            }
        }
        rom_memset(pool, 0, pool_sz);
        pool = *(void **)(void *)(dev + 92u);
        mtu = *(uint16_t *)(void *)(fuel + 144u);
    }

    fn_01e2c8dc(mtu);
    uint32_t mtu2 = *(uint16_t *)(void *)(fuel + 144u);
    (void)fn_01e2c338(24u, 3u, pool, pool_sz, mtu2);
    fn_01e2cd2e();
}

/* Inert stub for absorbed Cluster C52 tail fn_01e1457e */
void fn_01e1457e(void) {}

/* sub_01e14580 (10_text1_tu00.S:36802) — validate LE conn interval params */
uint32_t fn_01e14580(const void *params)
{
    uint32_t min_iv = fn_01e2bfc4(params, 0u);
    uint32_t max_iv = fn_01e2bfc4(params, 2u);
    if (min_iv > max_iv || min_iv < 6u) {
        return 1u;
    }
    if (*(volatile uint8_t *)(uintptr_t)24u == 0u) {
        return 1u;
    }
    return 0u;
}

/* -------------------------------------------------------------------------
 * 2. Hardware AES-128 ECB (0x001E4300)
 * ------------------------------------------------------------------------- */

/* sub_01e145ac (10_text1_tu00.S:36828) — HW AES-128 single-block encrypt */
void fn_01e145ac(const void *key_v, const void *plain_v, void *out_v)
{
    const uint8_t *key = (const uint8_t *)key_v;
    const uint8_t *plain = (const uint8_t *)plain_v;
    uint8_t *out = (uint8_t *)out_v;
    volatile uint32_t *aes = (volatile uint32_t *)(uintptr_t)TK5_AES_BASE;

    fn_02005860();

    aes[2] = ((uint32_t)key[12] << 24) | ((uint32_t)key[13] << 16) |
             ((uint32_t)key[14] << 8) | (uint32_t)key[15];
    aes[2] = ((uint32_t)key[8] << 24) | ((uint32_t)key[9] << 16) |
             ((uint32_t)key[10] << 8) | (uint32_t)key[11];
    aes[2] = ((uint32_t)key[4] << 24) | ((uint32_t)key[5] << 16) |
             ((uint32_t)key[6] << 8) | (uint32_t)key[7];
    aes[2] = ((uint32_t)key[0] << 24) | ((uint32_t)key[1] << 16) |
             ((uint32_t)key[2] << 8) | (uint32_t)key[3];
    aes[0] = 16u;
    while ((aes[0] & 32u) != 0u) {
    }

    aes[1] = ((uint32_t)plain[12] << 24) | ((uint32_t)plain[13] << 16) |
             ((uint32_t)plain[14] << 8) | (uint32_t)plain[15];
    aes[1] = ((uint32_t)plain[8] << 24) | ((uint32_t)plain[9] << 16) |
             ((uint32_t)plain[10] << 8) | (uint32_t)plain[11];
    aes[1] = ((uint32_t)plain[4] << 24) | ((uint32_t)plain[5] << 16) |
             ((uint32_t)plain[6] << 8) | (uint32_t)plain[7];
    aes[1] = ((uint32_t)plain[0] << 24) | ((uint32_t)plain[1] << 16) |
             ((uint32_t)plain[2] << 8) | (uint32_t)plain[3];
    aes[0] = 1u;
    while ((aes[0] & 4u) != 0u) {
    }

    out[0] = (uint8_t)aes[3];
    out[1] = (uint8_t)(aes[3] >> 8);
    out[2] = (uint8_t)(aes[3] >> 16);
    out[3] = (uint8_t)(aes[3] >> 24);
    out[4] = (uint8_t)aes[4];
    out[5] = (uint8_t)(aes[4] >> 8);
    out[6] = (uint8_t)(aes[4] >> 16);
    out[7] = (uint8_t)(aes[4] >> 24);
    out[8] = (uint8_t)aes[5];
    out[9] = (uint8_t)(aes[5] >> 8);
    out[10] = (uint8_t)(aes[5] >> 16);
    out[11] = (uint8_t)(aes[5] >> 24);
    out[12] = (uint8_t)aes[6];
    out[13] = (uint8_t)(aes[6] >> 8);
    out[14] = (uint8_t)(aes[6] >> 16);
    out[15] = (uint8_t)(aes[6] >> 24);

    fn_02005864();
}

/* -------------------------------------------------------------------------
 * 3. ATT Database UUID Matching, Read/Write Callbacks & Request Dispatcher
 * ------------------------------------------------------------------------- */

typedef uint32_t (*att_read_cb_t)(uint32_t con_handle, uint32_t attr_handle,
                                  uint32_t offset, uint8_t *buf,
                                  uint32_t buf_size);
typedef uint32_t (*att_write_cb_t)(uint32_t con_handle, uint32_t attr_handle,
                                   uint32_t tx_mode, uint32_t offset,
                                   const uint8_t *buf, uint32_t buf_size);

/* sub_01e1473c (10_text1_tu00.S:37018) — check if 128-bit UUID is BT SIG base */
uint32_t fn_01e1473c(const uint8_t *uuid128)
{
    if (rom_memcmp(uuid128, ro_01e39146, 12u) != 0) {
        return 0u;
    }
    uint32_t hi16 = (uint32_t)uuid128[14] | ((uint32_t)uuid128[15] << 8);
    return (hi16 == 0u) ? 1u : 0u;
}

/* sub_01e14762 (10_text1_tu00.S:37041) — match ATT iterator item against u16 UUID */
uint32_t fn_01e14762(const void *it_v, uint32_t uuid16)
{
    const uint8_t *it = (const uint8_t *)it_v;
    if (*(const uint16_t *)(const void *)(it + 8u) == 0u) {
        return 0u;
    }

    const uint8_t *uuid_ptr = *(const uint8_t *const *)(const void *)(it + 12u);
    uint32_t off = 0u;
    if ((it[7] & 2u) != 0u) {
        if (fn_01e1473c(uuid_ptr) == 0u) {
            return 0u;
        }
        off = 12u;
    }
    return (fn_01e2bfc4(uuid_ptr, off) == uuid16) ? 1u : 0u;
}

/* sub_01e14792 (10_text1_tu00.S:37072) — match ATT iterator item against 16/128-bit UUID */
uint32_t fn_01e14792(const void *it_v, const uint8_t *uuid, uint32_t uuid_len)
{
    const uint8_t *it = (const uint8_t *)it_v;
    if (*(const uint16_t *)(const void *)(it + 8u) == 0u) {
        return 0u;
    }

    if (uuid_len == 2u) {
        return fn_01e14762(it, fn_01e2bfc4(uuid, 0u));
    }

    if ((it[7] & 2u) != 0u) {
        const uint8_t *item_uuid = *(const uint8_t *const *)(const void *)(it + 12u);
        return (rom_memcmp(item_uuid, uuid, 16u) == 0) ? 1u : 0u;
    }

    if (fn_01e1473c(uuid) == 0u) {
        return 0u;
    }
    uint32_t u16 = fn_01e2bfc4(uuid, 12u);
    const uint8_t *item_uuid = *(const uint8_t *const *)(const void *)(it + 12u);
    return (u16 == fn_01e2bfc4(item_uuid, 0u)) ? 1u : 0u;
}

/* sub_01e14868 (10_text1_tu00.S:37195) — resolve dynamic ATT value length */
void fn_01e14868(void *it_v, uint32_t con_handle)
{
    uint8_t *it = (uint8_t *)it_v;
    if ((it[7] & 1u) == 0u) {
        return;
    }

    uint32_t handle = *(uint16_t *)(void *)(it + 8u);
    uint8_t *svc = (uint8_t *)fn_01e14834(handle);
    att_read_cb_t cb = *(att_read_cb_t *)(void *)((svc != NULL) ? (svc + 8u)
                                                                : g_ram_24a0);
    if (cb != NULL) {
        uint32_t len = cb(con_handle, handle, 0u, NULL, 0u);
        *(uint16_t *)(void *)(it + 16u) = (uint16_t)len;
    }
}

/* sub_01e1489e (10_text1_tu00.S:37228) — read ATT attribute value into buffer */
uint32_t fn_01e1489e(const void *it_v, uint32_t offset, uint8_t *buf,
                     uint32_t buf_size, uint32_t con_handle)
{
    const uint8_t *it = (const uint8_t *)it_v;
    if ((it[7] & 1u) == 0u) {
        uint32_t avail = (*(const uint16_t *)(const void *)(it + 16u) - offset) & 0xFFFFu;
        uint32_t copy_len = (avail <= buf_size) ? avail : (buf_size & 0xFFFFu);
        rom_memcpy(buf, *(const void *const *)(const void *)(it + 20u), copy_len);
        return copy_len;
    }

    uint32_t handle = *(const uint16_t *)(const void *)(it + 8u);
    uint8_t *svc = (uint8_t *)fn_01e14834(handle);
    att_read_cb_t cb = *(att_read_cb_t *)(void *)((svc != NULL) ? (svc + 8u)
                                                                : g_ram_24a0);
    if (cb == NULL) {
        return 0u;
    }
    return cb(con_handle, handle, offset, buf, buf_size);
}

/* sub_01e14922 (10_text1_tu00.S:37308) — broadcast ATT prepared-write execute/cancel */
void fn_01e14922(const void *att_conn_v, uint32_t tx_mode)
{
    const uint8_t *att_conn = (const uint8_t *)att_conn_v;
    uint8_t *db = g_ram_248c;
    uint32_t it[3];

    fn_01e2d414(it, db + 32u);
    while (fn_01e2bfd2(it) != 0u) {
        uint8_t *svc = (uint8_t *)fn_01e2bfee(it);
        att_write_cb_t cb = *(att_write_cb_t *)(void *)(svc + 12u);
        if (cb != NULL) {
            uint32_t con_handle = *(const uint16_t *)(const void *)att_conn;
            (void)cb(con_handle, 0u, tx_mode, 0u, NULL, 0u);
        }
    }

    att_write_cb_t def_cb = *(att_write_cb_t *)(void *)(db + 24u);
    if (def_cb != NULL) {
        uint32_t con_handle = *(const uint16_t *)(const void *)att_conn;
        (void)def_cb(con_handle, 0u, tx_mode, 0u, NULL, 0u);
    }
}

static uint32_t att_write_error(uint8_t *resp, uint32_t req_op,
                                uint32_t handle, uint32_t err)
{
    resp[0] = 1u;
    resp[1] = (uint8_t)req_op;
    fn_01e2c5c6(resp, 2u, handle);
    resp[4] = (uint8_t)err;
    return 5u;
}

static att_write_cb_t att_get_write_cb(uint32_t handle, uint8_t *db)
{
    uint8_t *svc = (uint8_t *)fn_01e14834(handle);
    return *(att_write_cb_t *)(void *)((svc != NULL) ? (svc + 12u) : (db + 24u));
}

/* Cluster C53: sub_01e1497c + absorbed sub_01e1535c (10_text1_tu00.S:37356) */
uint32_t fn_01e1497c(void *att_conn_v, const void *req_v, uint32_t req_len,
                     void *resp_v)
{
    uint8_t *att_conn = (uint8_t *)att_conn_v;
    const uint8_t *req = (const uint8_t *)req_v;
    uint8_t *resp = (uint8_t *)resp_v;
    uint8_t *db = g_ram_248c;
    uint32_t op = req[0];
    uint32_t mtu = *(uint16_t *)(void *)(att_conn + 2u);
    uint32_t con_handle = *(uint16_t *)(void *)(att_conn + 0u);

    switch (op) {
    case 2u: {
        uint32_t req_mtu = fn_01e2bfc4(req, 1u);
        uint32_t max_mtu = *(uint16_t *)(void *)(att_conn + 4u);
        if (req_mtu >= max_mtu) {
            req_mtu = max_mtu;
        }
        *(uint16_t *)(void *)(att_conn + 2u) = (uint16_t)req_mtu;
        resp[0] = 3u;
        fn_01e2c5c6(resp, 1u, *(uint16_t *)(void *)(att_conn + 2u));
        return 3u;
    }

    case 3u: {
        uint32_t rsp_mtu = fn_01e2bfc4(req, 1u);
        uint32_t max_mtu = *(uint16_t *)(void *)(att_conn + 4u);
        if (rsp_mtu >= max_mtu) {
            rsp_mtu = max_mtu;
        }
        *(uint16_t *)(void *)(att_conn + 2u) = (uint16_t)rsp_mtu;
        return 0u;
    }

    case 4u: {
        uint32_t start = fn_01e2bfc4(req, 1u);
        uint32_t end = fn_01e2bfc4(req, 3u);
        if (((start - 1u) & 0xFFFFu) >= end) {
            return att_write_error(resp, 4u, start, 1u);
        }

        uint32_t it_w[6];
        uint8_t *it = (uint8_t *)it_w;
        *(void **)(void *)it = *(void **)(void *)(db + 12u);
        uint32_t off = 1u;
        uint32_t pair_sz = 0u;

        while (*(void **)(void *)it != NULL) {
            fn_01e146e2(it);
            uint32_t h = *(uint16_t *)(void *)(it + 8u);
            if (((h - 1u) & 0xFFFFu) >= end) {
                break;
            }
            if (h < start) {
                continue;
            }
            uint32_t flags = *(uint16_t *)(void *)(it + 6u);
            uint32_t uuid_sz = ((flags & 512u) != 0u) ? 16u : 2u;
            if (off >= 2u && uuid_sz != pair_sz) {
                break;
            }
            if (off == 1u) {
                resp[1] = (uint8_t)(((flags & 512u) >> 9) + 1u);
                off = 2u;
                pair_sz = uuid_sz;
            }
            uint32_t next_off = off + 2u + pair_sz;
            if (next_off > mtu) {
                resp[0] = 5u;
                return off & 0xFFFFu;
            }
            fn_01e2c5c6(resp, off, h);
            rom_memcpy(resp + ((off + 2u) & 0xFFFFu),
                       *(const void *const *)(const void *)(it + 12u), pair_sz);
            off = next_off & 0xFFFFu;
        }

        if (off == 1u) {
            return att_write_error(resp, 4u, start, 10u);
        }
        resp[0] = 5u;
        return off & 0xFFFFu;
    }

    case 6u: {
        uint32_t start = fn_01e2bfc4(req, 1u);
        uint32_t end = fn_01e2bfc4(req, 3u);
        uint32_t attr_type = fn_01e2bfc4(req, 5u);
        if (((start - 1u) & 0xFFFFu) >= end) {
            return att_write_error(resp, 6u, start, 1u);
        }

        uint32_t it_w[6];
        uint8_t *it = (uint8_t *)it_w;
        *(void **)(void *)it = *(void **)(void *)(db + 12u);
        const uint8_t *val_ptr = req + 7u;
        uint32_t val_len = (req_len - 7u) & 0xFFFFu;
        uint32_t off = 1u;
        uint32_t in_group = 0u;
        uint32_t last_h = 0u;

        while (*(void **)(void *)it != NULL) {
            fn_01e146e2(it);
            uint32_t h = *(uint16_t *)(void *)(it + 8u);
            if (h != 0u && h < start) {
                continue;
            }
            if (h > end) {
                break;
            }
            uint32_t check_match = 1u;
            if (in_group != 0u) {
                if (h == 0u || fn_01e14762(it, 0x2800u) != 0u ||
                    fn_01e14762(it, 0x2801u) != 0u) {
                    fn_01e2c5c6(resp, off, last_h);
                    off = (off + 2u) & 0xFFFFu;
                    if (off + 4u > mtu) {
                        break;
                    }
                    in_group = 0u;
                    last_h = 0u;
                    if (h == 0u) {
                        check_match = 0u;
                    }
                }
            } else {
                in_group = 0u;
                last_h = 0u;
                if (h == 0u) {
                    check_match = 0u;
                }
            }
            if (check_match != 0u) {
                uint32_t m = fn_01e14762(it, attr_type);
                last_h = h;
                if (m != 0u &&
                    *(uint16_t *)(void *)(it + 16u) == val_len &&
                    rom_memcmp(val_ptr,
                               *(const void *const *)(const void *)(it + 20u),
                               val_len) == 0) {
                    fn_01e2c5c6(resp, off, h);
                    off = (off + 2u) & 0xFFFFu;
                    in_group = 1u;
                }
            }
        }

        if (off == 1u) {
            return att_write_error(resp, 6u, start, 10u);
        }
        resp[0] = 7u;
        return off & 0xFFFFu;
    }

    case 8u: {
        uint32_t uuid_len = (req_len < 8u) ? 2u : 16u;
        uint32_t start = fn_01e2bfc4(req, 1u);
        uint32_t end = fn_01e2bfc4(req, 3u);
        if (((start - 1u) & 0xFFFFu) >= end) {
            return att_write_error(resp, 8u, start, 1u);
        }

        uint32_t it_w[6];
        uint8_t *it = (uint8_t *)it_w;
        *(void **)(void *)it = *(void **)(void *)(db + 12u);
        if (*(void **)(void *)it == NULL) {
            return att_write_error(resp, 8u, start, 10u);
        }

        const uint8_t *uuid_ptr = req + 5u;
        uint32_t off = 1u;
        uint32_t first_unreadable = 0u;
        uint32_t pair_len = 0u;
        uint32_t att_err = 0u;

        while (*(void **)(void *)it != NULL) {
            fn_01e146e2(it);
            uint32_t h = *(uint16_t *)(void *)(it + 8u);
            att_err = 0u;
            if (h == 0u) {
                break;
            }
            if (h < start) {
                continue;
            }
            if (h > end) {
                break;
            }
            if (fn_01e14792(it, uuid_ptr, uuid_len) == 0u) {
                continue;
            }
            uint32_t flags = *(uint16_t *)(void *)(it + 6u);
            if ((flags & 2u) == 0u) {
                if ((first_unreadable & 0xFFFFu) == 0u) {
                    first_unreadable = h;
                }
                continue;
            }
            if ((flags & 1u) == 0u) {
                uint32_t e = fn_01e147ee(att_conn, flags);
                if (e != 0u) {
                    /* Absorbed fn_01e1535c */
                    att_err = e;
                    break;
                }
            }
            fn_01e14868(it, con_handle);
            uint32_t vlen = *(uint16_t *)(void *)(it + 16u);
            uint32_t item_sz = (vlen + 2u) & 0xFFFFu;
            if (off >= 2u && pair_len != item_sz) {
                break;
            }
            if (off == 1u) {
                resp[1] = (uint8_t)item_sz;
                off = 2u;
                pair_len = item_sz;
            }
            if (off + pair_len > mtu) {
                if (off > 2u) {
                    resp[0] = 9u;
                    return off & 0xFFFFu;
                }
                vlen = (mtu - 4u) & 0xFFFFu;
                *(uint16_t *)(void *)(it + 16u) = (uint16_t)vlen;
                resp[1] = (uint8_t)(mtu - 2u);
            }
            fn_01e2c5c6(resp, off, h);
            uint32_t data_off = (off + 2u) & 0xFFFFu;
            uint32_t n = fn_01e1489e(it, 0u, resp + data_off, vlen, con_handle);
            off = (data_off + n) & 0xFFFFu;
        }

        if (off >= 2u) {
            resp[0] = 9u;
            return off & 0xFFFFu;
        }
        if (att_err != 0u) {
            return att_write_error(resp, 8u, start, att_err);
        }
        if ((first_unreadable & 0xFFFFu) != 0u) {
            return att_write_error(resp, 8u, first_unreadable & 0xFFFFu, 2u);
        }
        return att_write_error(resp, 8u, start, 10u);
    }

    case 10u: {
        uint32_t h = fn_01e2bfc4(req, 1u);
        uint32_t it_w[6];
        uint8_t *it = (uint8_t *)it_w;
        if (fn_01e148f6(it, h) == 0u) {
            return att_write_error(resp, 10u, h, 1u);
        }
        uint32_t flags = *(uint16_t *)(void *)(it + 6u);
        if ((flags & 2u) == 0u) {
            return att_write_error(resp, 10u, h, 2u);
        }
        if ((flags & 1u) == 0u) {
            uint32_t e = fn_01e147ee(att_conn, flags);
            if (e != 0u) {
                return att_write_error(resp, 10u, h, e);
            }
        }
        fn_01e14868(it, con_handle);
        uint32_t vlen = *(uint16_t *)(void *)(it + 16u);
        if (vlen + 1u > mtu) {
            vlen = (mtu - 1u) & 0xFFFFu;
            *(uint16_t *)(void *)(it + 16u) = (uint16_t)vlen;
        }
        uint32_t off = 1u;
        if (vlen != 0u) {
            off = (fn_01e1489e(it, 0u, resp + 1u, vlen, con_handle) + 1u) &
                  0xFFFFu;
        }
        resp[0] = 11u;
        return off;
    }

    case 12u: {
        uint32_t h = fn_01e2bfc4(req, 1u);
        uint32_t blob_off = fn_01e2bfc4(req, 3u);
        uint32_t it_w[6];
        uint8_t *it = (uint8_t *)it_w;
        if (fn_01e148f6(it, h) == 0u) {
            return att_write_error(resp, 12u, h, 1u);
        }
        uint32_t flags = *(uint16_t *)(void *)(it + 6u);
        if ((flags & 2u) == 0u) {
            return att_write_error(resp, 12u, h, 2u);
        }
        if ((flags & 1u) == 0u) {
            uint32_t e = fn_01e147ee(att_conn, flags);
            if (e != 0u) {
                return att_write_error(resp, 12u, h, e);
            }
        }
        fn_01e14868(it, con_handle);
        uint32_t vlen = *(uint16_t *)(void *)(it + 16u);
        if (vlen < blob_off) {
            return att_write_error(resp, 12u, h, 7u);
        }
        if ((int32_t)(1u - blob_off + vlen) > (int32_t)mtu) {
            vlen = (mtu + blob_off - 1u) & 0xFFFFu;
            *(uint16_t *)(void *)(it + 16u) = (uint16_t)vlen;
        }
        int32_t rem = (int32_t)vlen - (int32_t)blob_off;
        uint32_t off = 1u;
        if (rem >= 1) {
            off = (fn_01e1489e(it, blob_off, resp + 1u, (uint32_t)rem & 0xFFFFu,
                               con_handle) + 1u) & 0xFFFFu;
        }
        resp[0] = 13u;
        return off;
    }

    case 14u: {
        uint32_t num_h = ((req_len + 131071u) >> 1) & 0xFFFFu;
        uint32_t off = 1u;
        uint32_t max_vlen = (mtu - 1u) & 0xFFFFu;
        for (uint32_t i = 0u; (int32_t)i < (int32_t)num_h; i++) {
            uint32_t h = fn_01e2bfc4(req + 1u, i * 2u);
            if (h == 0u) {
                return att_write_error(resp, 14u, 0u, 1u);
            }
            uint32_t it_w[6];
            uint8_t *it = (uint8_t *)it_w;
            if (fn_01e148f6(it, h) == 0u) {
                return att_write_error(resp, 14u, h, 1u);
            }
            uint32_t flags = *(uint16_t *)(void *)(it + 6u);
            if ((flags & 2u) == 0u) {
                return att_write_error(resp, 14u, h, 2u);
            }
            if ((flags & 1u) == 0u) {
                uint32_t e = fn_01e147ee(att_conn, flags);
                if (e != 0u) {
                    return att_write_error(resp, 14u, h, e);
                }
            }
            fn_01e14868(it, con_handle);
            uint32_t vlen = *(uint16_t *)(void *)(it + 16u);
            if (vlen + off > mtu) {
                *(uint16_t *)(void *)(it + 16u) = (uint16_t)max_vlen;
                vlen = max_vlen;
            }
            uint32_t n = fn_01e1489e(it, 0u, resp + off, vlen, con_handle);
            off = (off + n) & 0xFFFFu;
        }
        resp[0] = 15u;
        return off;
    }

    case 16u: {
        uint32_t uuid_len = (req_len < 8u) ? 2u : 16u;
        uint32_t start = fn_01e2bfc4(req, 1u);
        uint32_t end = fn_01e2bfc4(req, 3u);
        if (((start - 1u) & 0xFFFFu) >= end) {
            return att_write_error(resp, 16u, start, 1u);
        }
        const uint8_t *uuid_ptr = req + 5u;
        uint32_t u16_off = 0u;
        if (req_len >= 8u) {
            if (fn_01e1473c(uuid_ptr) == 0u) {
                return att_write_error(resp, 16u, start, 16u);
            }
            u16_off = 12u;
        }
        if ((fn_01e2bfc4(uuid_ptr, u16_off) & ~1u) != 0x2800u) {
            return att_write_error(resp, 16u, start, 16u);
        }

        uint32_t it_w[6];
        uint8_t *it = (uint8_t *)it_w;
        *(void **)(void *)it = *(void **)(void *)(db + 12u);
        uint32_t off = 1u;
        uint32_t in_group = 0u;
        uint32_t grp_start = 0u;
        uint32_t grp_end = 0u;
        uint32_t pair_len = 0u;
        const void *grp_val = NULL;

        while (*(void **)(void *)it != NULL) {
            fn_01e146e2(it);
            uint32_t h = *(uint16_t *)(void *)(it + 8u);
            if (h != 0u && h < start) {
                continue;
            }
            if (h > end) {
                break;
            }
            uint32_t check_match = 1u;
            if (in_group != 0u) {
                if (h == 0u || fn_01e14762(it, 0x2800u) != 0u ||
                    fn_01e14762(it, 0x2801u) != 0u) {
                    fn_01e2c5c6(resp, off, grp_start);
                    fn_01e2c5c6(resp, (off + 2u) & 0xFFFFu, grp_end);
                    uint32_t data_off = (off + 4u) & 0xFFFFu;
                    uint32_t val_sz = pair_len - 4u;
                    rom_memcpy(resp + data_off, grp_val, val_sz);
                    off = (data_off + val_sz) & 0xFFFFu;
                    if (off + pair_len > mtu) {
                        break;
                    }
                    in_group = 0u;
                    grp_end = 0u;
                    if (h == 0u) {
                        check_match = 0u;
                    }
                }
            } else {
                in_group = 0u;
                grp_end = 0u;
                if (h == 0u) {
                    check_match = 0u;
                }
            }
            if (check_match != 0u) {
                uint32_t m = fn_01e14792(it, uuid_ptr, uuid_len);
                grp_end = h;
                if (m != 0u) {
                    uint32_t item_sz =
                        (*(uint16_t *)(void *)(it + 16u) + 4u) & 0xFFFFu;
                    if (off >= 2u && item_sz != pair_len) {
                        break;
                    }
                    if (off == 1u) {
                        resp[1] = (uint8_t)item_sz;
                        off = 2u;
                        pair_len = item_sz;
                    }
                    grp_val = *(const void *const *)(const void *)(it + 20u);
                    in_group = 1u;
                    grp_start = h;
                }
            }
        }

        if (off == 1u) {
            return att_write_error(resp, 16u, start, 10u);
        }
        resp[0] = 17u;
        return off & 0xFFFFu;
    }

    case 18u: {
        uint32_t h = fn_01e2bfc4(req, 1u);
        uint32_t it_w[6];
        uint8_t *it = (uint8_t *)it_w;
        if (fn_01e148f6(it, h) == 0u) {
            return att_write_error(resp, 18u, h, 1u);
        }
        att_write_cb_t cb = att_get_write_cb(h, db);
        uint32_t flags = *(uint16_t *)(void *)(it + 6u);
        if (cb == NULL || (flags & 8u) == 0u || (flags & 256u) == 0u) {
            return att_write_error(resp, 18u, h, 3u);
        }
        uint32_t e = fn_01e147ee(att_conn, flags);
        if (e != 0u) {
            return att_write_error(resp, 18u, h, e);
        }
        uint32_t werr = cb(con_handle, h, 0u, 0u, req + 3u,
                           (req_len - 3u) & 0xFFFFu);
        if ((werr & 0xFFu) != 0u) {
            return att_write_error(resp, 18u, h, werr);
        }
        resp[0] = 19u;
        return 1u;
    }

    case 22u: {
        uint32_t h = fn_01e2bfc4(req, 1u);
        uint32_t prep_off = fn_01e2bfc4(req, 3u);
        att_write_cb_t cb = att_get_write_cb(h, db);
        if (cb == NULL) {
            return att_write_error(resp, 22u, h, 3u);
        }
        uint32_t it_w[6];
        uint8_t *it = (uint8_t *)it_w;
        if (fn_01e148f6(it, h) == 0u) {
            return att_write_error(resp, 22u, h, 1u);
        }
        uint32_t flags = *(uint16_t *)(void *)(it + 6u);
        if ((flags & 8u) == 0u || (flags & 256u) == 0u) {
            return att_write_error(resp, 22u, h, 3u);
        }
        uint32_t e = fn_01e147ee(att_conn, flags);
        if (e != 0u) {
            return att_write_error(resp, 22u, h, e);
        }
        uint32_t werr = cb(con_handle, h, 1u, prep_off, req + 5u,
                           (req_len - 5u) & 0xFFFFu);
        uint32_t err8 = werr & 0xFFu;
        if (err8 != 0u) {
            if (err8 != 13u && err8 != 7u) {
                return att_write_error(resp, 22u, h, werr);
            }
            uint32_t cur_err = db[28];
            if ((err8 == 13u && cur_err != err8) ||
                (err8 == 7u && cur_err == 0u)) {
                db[28] = (uint8_t)err8;
                *(uint16_t *)(void *)(db + 30u) = (uint16_t)h;
            }
        }
        rom_memcpy(resp, req, req_len);
        resp[0] = 23u;
        return req_len & 0xFFFFu;
    }

    case 24u: {
        if (req[1] == 0u) {
            fn_01e14922(att_conn, 3u);
            resp[0] = 25u;
            return 1u;
        }
        if (db[28] == 0u) {
            uint32_t list_it[3];
            fn_01e2d414(list_it, db + 32u);
            while (fn_01e2bfd2(list_it) != 0u) {
                uint8_t *svc = (uint8_t *)fn_01e2bfee(list_it);
                att_write_cb_t cb = *(att_write_cb_t *)(void *)(svc + 12u);
                if (cb != NULL) {
                    uint32_t r = cb(con_handle, 0u, 4u, 0u, NULL, 0u);
                    if ((r & 0xFFu) != 0u) {
                        db[28] = (uint8_t)r;
                        goto exec_write_fail;
                    }
                }
            }
            att_write_cb_t def_cb = *(att_write_cb_t *)(void *)(db + 24u);
            if (def_cb != NULL) {
                uint32_t r = def_cb(con_handle, 0u, 4u, 0u, NULL, 0u);
                db[28] = (uint8_t)r;
                if ((r & 0xFFu) != 0u) {
                    goto exec_write_fail;
                }
            } else {
                db[28] = 0u;
            }
            fn_01e14922(att_conn, 2u);
            resp[0] = 25u;
            return 1u;
        }
    exec_write_fail: {
        fn_01e14922(att_conn, 3u);
        uint32_t err = db[28];
        uint32_t err_h = *(uint16_t *)(void *)(db + 30u);
        db[28] = 0u;
        *(uint16_t *)(void *)(db + 30u) = 0u;
        return att_write_error(resp, 24u, err_h, err);
    }
    }

    case 82u: {
        uint32_t h = fn_01e2bfc4(req, 1u);
        att_write_cb_t cb = att_get_write_cb(h, db);
        if (cb != NULL) {
            uint32_t it_w[6];
            uint8_t *it = (uint8_t *)it_w;
            if (fn_01e148f6(it, h) != 0u) {
                uint32_t flags = *(uint16_t *)(void *)(it + 6u);
                if ((flags & 260u) == 260u &&
                    fn_01e147ee(att_conn, flags) == 0u) {
                    (void)cb(con_handle, h, 0u, 0u, req + 3u,
                             (req_len - 3u) & 0xFFFFu);
                }
            }
        }
        return 0u;
    }

    default:
        return 0u;
    }
}

/* Inert stub for absorbed Cluster C53 tail fn_01e1535c */
void fn_01e1535c(void) {}

/* -------------------------------------------------------------------------
 * 4. Buffer Pool, Name Hash, Task Registry & Format Serializer
 * ------------------------------------------------------------------------- */

/* sub_01e15360 (10_text1_tu00.S:38444) — initialize aligned variable-block pool */
void *fn_01e15360(void *buf, uint32_t size)
{
    uintptr_t addr = (uintptr_t)buf;
    if ((addr & 3u) != 0u) {
        uint32_t pad = 4u - (uint32_t)(addr & 3u);
        addr += pad;
        size -= pad;
    }
    if ((addr & 3u) != 0u) {
        fn_0200587e();
    }

    uint8_t *p = (uint8_t *)addr;
    *(uint16_t *)(void *)(p + 24u) = (uint16_t)(size - 28u);
    *(void **)(void *)(p + 0u) = p;
    *(void **)(void *)(p + 4u) = p;
    *(void **)(void *)(p + 12u) = p + 16u;
    *(void **)(void *)(p + 16u) = p + 8u;
    *(void **)(void *)(p + 20u) = p + 8u;
    *(void **)(void *)(p + 8u) = p + 16u;
    return p;
}

/* sub_01e153b6 (10_text1_tu00.S:38492) — dual forward/reverse CRC16 string hash */
uint32_t fn_01e153b6(const char *s)
{
    uint32_t len = (uint32_t)rom_strlen(s);
    uint32_t fwd = fn_01e01e62(s, len);
    uint32_t rev_w[(len + 3u) >> 2];
    fn_01e153a0((const uint8_t *)s, (uint8_t *)rev_w, len);
    uint32_t rev = fn_01e01e62(rev_w, len);
    return (fwd & 0xFFFFu) | (rev << 16);
}

/* sub_01e153f8 (10_text1_tu00.S:38523) — register named callback node on list */
uint32_t fn_01e153f8(void *node_v, const char *name, void (*cb)(void *),
                     void *list_v)
{
    uint8_t *node = (uint8_t *)node_v;
    uint8_t *list = (uint8_t *)list_v;
    uint32_t hash = fn_01e153b6(name);

    uint8_t *cur = *(uint8_t **)(void *)list;
    while (cur != list) {
        if (fn_01e153b6(*(const char *const *)(const void *)(cur + 12u)) == hash) {
            return 0u;
        }
        cur = *(uint8_t **)(void *)cur;
    }

    uint8_t *head = *(uint8_t **)(void *)list;
    *(void (**)(void *))(void *)(node + 16u) = cb;
    node[21] = 1u;
    node[22] = 0u;
    *(const char **)(void *)(node + 12u) = name;
    *(void **)(void *)(node + 8u) = list;

    if (head == list) {
        uint32_t (*init_cb)(void (*)(void *)) =
            *(uint32_t (**)(void (*)(void *)))(void *)(list + 8u);
        uint32_t err = init_cb(fn_01e15860);
        if (err != 0u) {
            return err;
        }
    }

    uint8_t *prev = *(uint8_t **)(void *)(list + 4u);
    *(void **)(void *)(list + 4u) = node;
    *(void **)(void *)(node + 0u) = list;
    *(void **)(void *)(node + 4u) = prev;
    *(void **)(void *)(prev + 0u) = node;
    return 0u;
}

/* sub_01e15546 (10_text1_tu00.S:38701) — BT HCI/LL varargs packet serializer */
int32_t fn_01e15546(uint8_t *buf, const char *fmt, va_list ap)
{
    uint8_t *p = buf;
    uint32_t last_len = 0u;

    for (; *fmt != '\0'; fmt++) {
        int32_t ch = (int8_t)*fmt;
        switch (ch) {
        case '1':
            *p++ = (uint8_t)va_arg(ap, uint32_t);
            break;
        case '2':
        case 'H': {
            uint32_t v = va_arg(ap, uint32_t);
            p[0] = (uint8_t)v;
            p[1] = (uint8_t)(v >> 8);
            p += 2;
            break;
        }
        case '3': {
            uint32_t v = va_arg(ap, uint32_t);
            p[0] = (uint8_t)v;
            p[1] = (uint8_t)(v >> 8);
            p[2] = (uint8_t)(v >> 16);
            p += 3;
            break;
        }
        case '4': {
            uint32_t v = va_arg(ap, uint32_t);
            p[0] = (uint8_t)v;
            p[1] = (uint8_t)(v >> 8);
            p[2] = (uint8_t)(v >> 16);
            p[3] = (uint8_t)(v >> 24);
            p += 4;
            break;
        }
        case 'A': {
            const void *src = va_arg(ap, const void *);
            rom_memcpy(p, src, 6u);
            p += 6;
            break;
        }
        case 'B': {
            const void *src = va_arg(ap, const void *);
            rom_memcpy(p, src, last_len);
            p += last_len;
            break;
        }
        case 'C': {
            const void *src = va_arg(ap, const void *);
            int32_t n = (int32_t)(int8_t)fmt[1] * 100 +
                        (int32_t)(int8_t)fmt[2] * 10 +
                        (int32_t)(int8_t)fmt[3] - 5328;
            rom_memcpy(p, src, (uint32_t)n);
            p += n;
            fmt += 3;
            break;
        }
        case 'L':
            last_len = va_arg(ap, uint32_t);
            break;
        case 'S': {
            const char *s = va_arg(ap, const char *);
            rom_strcpy((char *)p, s);
            p += rom_strlen(s);
            break;
        }
        case 'b': {
            int32_t n = (int32_t)(int8_t)fmt[1] * 10 +
                        (int32_t)(int8_t)fmt[2] - 528;
            fmt += 2;
            while (n != 0) {
                *p++ = (uint8_t)va_arg(ap, uint32_t);
                n--;
            }
            break;
        }
        case 'c': {
            const void *src = va_arg(ap, const void *);
            int32_t n = (int32_t)(int8_t)fmt[1] * 10 +
                        (int32_t)(int8_t)fmt[2] - 528;
            rom_memcpy(p, src, (uint32_t)n);
            p += n;
            fmt += 2;
            break;
        }
        case 'l':
            last_len = va_arg(ap, uint32_t);
            *p++ = (uint8_t)last_len;
            break;
        default:
            break;
        }
    }
    return (int32_t)(p - buf);
}

/* sub_01e156d8 (10_text1_tu00.S:38894) — allocate aligned block from pool */
uint8_t *fn_01e156d8(void *pool_v, uint32_t size)
{
    uint8_t *pool = (uint8_t *)pool_v;
    uint32_t total = size + 16u;
    if ((total & 3u) != 0u) {
        total += 4u - (total & 3u);
    }

    uint8_t *ret = NULL;
    fn_02005860();

    uint8_t *free_head = pool + 8u;
    uint8_t *blk = *(uint8_t **)(void *)free_head;
    while (blk != free_head) {
        uint32_t blk_sz = *(uint16_t *)(void *)(blk + 8u);
        if (blk_sz >= total) {
            uint8_t *next = *(uint8_t **)(void *)(blk + 0u);
            uint8_t *prev = *(uint8_t **)(void *)(blk + 4u);
            uint32_t alloc_sz;
            if (blk_sz > total + 12u) {
                uint8_t *rem = blk + total;
                *(uint16_t *)(void *)(rem + 8u) = (uint16_t)(blk_sz - total);
                *(void **)(void *)(next + 4u) = rem;
                *(void **)(void *)(rem + 0u) = next;
                next = rem;
                alloc_sz = total;
            } else {
                alloc_sz = blk_sz;
            }
            *(void **)(void *)(next + 4u) = prev;
            *(void **)(void *)(prev + 0u) = next;
            *(void **)(void *)(blk + 8u) = pool;
            blk[14] = 0u;
            *(uint16_t *)(void *)(blk + 12u) = (uint16_t)alloc_sz;
            blk[15] = 0u;
            *(void **)(void *)(blk + 0u) = blk;
            *(void **)(void *)(blk + 4u) = blk;
            ret = blk + 16u;
            break;
        }
        blk = *(uint8_t **)(void *)(blk + 0u);
    }

    fn_02005864();
    return ret;
}

/* tk5_obj_slot_pick_apply / sub_01e15744 (10_text1_tu00.S:38951) */
void *fn_01e15744(uint32_t pool_id, uint32_t size)
{
    void **slot = (void **)(void *)(g_ram_3ab0 + ((pool_id != 0u) ? 72u : 68u));
    if (*slot == NULL) {
        fn_0200587e();
    }
    return fn_01e156d8(*slot, size);
}
void *tk5_obj_slot_pick_apply(uint32_t pool_id, uint32_t size)
    __attribute__((alias("fn_01e15744")));

/* sub_01e1576e (10_text1_tu00.S:38979) — IRQ-safe intrusive list push tail */
void fn_01e1576e(void *q_v, void *node_v)
{
    uint8_t *q = (uint8_t *)q_v;
    uint8_t *node = (uint8_t *)node_v;

    fn_02005860();
    uint8_t *prev = *(uint8_t **)(void *)(q + 4u);
    *(void **)(void *)(q + 4u) = node;
    *(void **)(void *)(node + 0u) = q;
    *(void **)(void *)(node + 4u) = prev;
    *(void **)(void *)(prev + 0u) = node;
    fn_02005864();
}

/* sub_01e15788 (10_text1_tu00.S:38997) — IRQ-safe intrusive list pop head */
void *fn_01e15788(void *q_v)
{
    uint8_t *q = (uint8_t *)q_v;
    uint8_t *head = *(uint8_t **)(void *)(q + 0u);
    if (head == q) {
        return NULL;
    }

    fn_02005860();
    uint8_t *next = *(uint8_t **)(void *)(head + 0u);
    uint8_t *prev = *(uint8_t **)(void *)(head + 4u);
    *(void **)(void *)(next + 4u) = prev;
    *(void **)(void *)(prev + 0u) = next;
    *(void **)(void *)(head + 0u) = head;
    *(void **)(void *)(head + 4u) = head;
    fn_02005864();
    return head;
}

/* tk5_obj_list_insert_if_fresh / sub_01e157ba (10_text1_tu00.S:39034) */
void fn_01e157ba(void *buf_v)
{
    uint8_t *hdr = (uint8_t *)buf_v - 16u;

    fn_02005860();
    hdr[14] = 0u;
    uint8_t ref = hdr[15];
    hdr[15] = (uint8_t)(ref + 1u);
    if (ref == 0u) {
        uint8_t *pool = *(uint8_t **)(void *)(hdr + 8u);
        uint8_t *prev = *(uint8_t **)(void *)(pool + 4u);
        *(void **)(void *)(pool + 4u) = hdr;
        *(void **)(void *)(hdr + 0u) = pool;
        *(void **)(void *)(hdr + 4u) = prev;
        *(void **)(void *)(prev + 0u) = hdr;
    }
    fn_02005864();
}
void tk5_obj_list_insert_if_fresh(void *buf_v)
    __attribute__((alias("fn_01e157ba")));

/* tk5_algo_call_157e4 / sub_01e157e4 (10_text1_tu00.S:39062) — signal & wake */
void fn_01e157e4(void *node_v)
{
    uint8_t *node = (uint8_t *)node_v;

    fn_02005860();
    node[22] = 0u;
    if (node[21] != 255u) {
        node[21] = (uint8_t)(node[21] + 1u);
    }
    fn_02005864();

    uint8_t *list = *(uint8_t **)(void *)(node + 8u);
    void (*wake)(void) = *(void (**)(void))(void *)(list + 20u);
    wake();
}
void tk5_algo_call_157e4(void *node_v)
    __attribute__((alias("fn_01e157e4")));

/* sub_01e1580c (10_text1_tu00.S:39088) — zeroed heap allocation with assert */
void *fn_01e1580c(uint32_t size)
{
    void *p = fn_01e32b3a(size);
    if (p != NULL) {
        rom_memset(p, 0, size);
    } else {
        fn_0200587e();
    }
    return p;
}

/* sub_01e1582e (10_text1_tu00.S:39110) — zeroed heap alloc wrapper */
void *fn_01e1582e(uint32_t size)
{
    void *p = fn_01e1580c(size);
    if (p == NULL) {
        fn_0200587e();
    }
    return p;
}

/* sub_01e1583e (10_text1_tu00.S:39125) — schedule one-shot sys_timer */
uint32_t fn_01e1583e(uint32_t ms, void (*cb)(void *))
{
    return fn_01e3253c(NULL, cb, ms);
}

/* sub_01e15846 (10_text1_tu00.S:39135) — bind priv arg to sys_timer handle */
void fn_01e15846(uint32_t timer_id, void *arg)
{
    fn_01e3291e(timer_id & 0xFFFFu, arg);
}

/* sub_01e15860 (10_text1_tu00.S:39159) — run pending callbacks & sleep vote */
void fn_01e15860(void *list_v)
{
    uint8_t *list = (uint8_t *)list_v;
    uint8_t *node = *(uint8_t **)(void *)(list + 0u);

    while (node != list) {
        uint8_t *next = *(uint8_t **)(void *)(node + 0u);
        if (node[21] != 0u) {
            void (*cb)(void *) = *(void (**)(void *))(void *)(node + 16u);
            cb(node);
        }
        node = next;
    }

    node = *(uint8_t **)(void *)(list + 0u);
    int32_t min_vote = 0;
    if (node != list) {
        min_vote = 255;
        while (node != list) {
            if (node[21] != 0u) {
                if (node[22] == 0u) {
                    return;
                }
                fn_0200587e();
            }
            int32_t vote = (int32_t)node[22];
            if (min_vote > vote) {
                min_vote = vote;
            }
            node = *(uint8_t **)(void *)(node + 0u);
        }
    }

    void (*sleep_cb)(uint32_t, uint32_t) =
        *(void (**)(uint32_t, uint32_t))(void *)(list + 16u);
    sleep_cb(0u, (uint32_t)min_vote & 0xFFu);
}

/* sub_01e158aa (10_text1_tu00.S:39205) — tail-call thunk to fn_01e15860 */
void fn_01e158aa(void *list_v)
{
    fn_01e15860(list_v);
}

/* sub_01e158ac (10_text1_tu00.S:39213) — update task node sleep vote/pending */
void fn_01e158ac(void *node_v, uint32_t flag)
{
    uint8_t *node = (uint8_t *)node_v;

    fn_02005860();
    node[22] = (uint8_t)flag;
    if (flag == 0u) {
        uint8_t pending = node[21];
        node[21] = (pending == 0u) ? 0u : (uint8_t)(pending - 1u);
    }
    fn_02005864();
}

/* -------------------------------------------------------------------------
 * 5. Hardware AES-CCM (0x001E4300), License Timer & Heap Thunks
 * ------------------------------------------------------------------------- */

/* sub_01e158e2 (10_text1_tu00.S:39252) — HW AES-CCM encrypt (dir=0) / decrypt (dir!=0) */
void fn_01e158e2(void *key_v, const void *nonce_v, const void *aad_v,
                 uint32_t aad_len, const void *in_v, uint32_t len,
                 void *out_v, void *mic_v, uint32_t mic_len, uint32_t dir)
{
    const uint8_t *key = (const uint8_t *)key_v;
    const uint8_t *nonce = (const uint8_t *)nonce_v;
    const uint8_t *aad = (const uint8_t *)aad_v;
    uint8_t *mic = (uint8_t *)mic_v;
    volatile uint32_t *aes = (volatile uint32_t *)(uintptr_t)TK5_AES_BASE;

    fn_02005860();
    TK5_CSYNC();

    aes[11] = len;

    aes[2] = ((uint32_t)key[3] << 24) | ((uint32_t)key[2] << 16) |
             ((uint32_t)key[1] << 8) | (uint32_t)key[0];
    aes[2] = ((uint32_t)key[7] << 24) | ((uint32_t)key[6] << 16) |
             ((uint32_t)key[5] << 8) | (uint32_t)key[4];
    aes[2] = ((uint32_t)key[11] << 24) | ((uint32_t)key[10] << 16) |
             ((uint32_t)key[9] << 8) | (uint32_t)key[8];
    aes[2] = ((uint32_t)key[15] << 24) | ((uint32_t)key[14] << 16) |
             ((uint32_t)key[13] << 8) | (uint32_t)key[12];
    aes[0] = 16u;

    uint32_t con;
    if (aad_len == 0u) {
        con = aes[0] & ~2048u;
    } else {
        if (aad_len != 1u) {
            fn_0200587e();
        }
        con = aes[0] | 2048u;
    }
    aes[0] = con;

    while ((aes[0] & 32u) != 0u) {
    }

    aes[12] = mic_len;

    aes[7] = ((uint32_t)nonce[3] << 24) | ((uint32_t)nonce[2] << 16) |
             ((uint32_t)nonce[1] << 8) | (uint32_t)nonce[0];
    aes[7] = ((uint32_t)nonce[7] << 24) | ((uint32_t)nonce[6] << 16) |
             ((uint32_t)nonce[5] << 8) | (uint32_t)nonce[4];
    aes[7] = ((uint32_t)nonce[11] << 24) | ((uint32_t)nonce[10] << 16) |
             ((uint32_t)nonce[9] << 8) | (uint32_t)nonce[8];
    aes[7] = (uint32_t)nonce[12];

    aes[8] = (uint32_t)aad[0];

    if (dir == 0u) {
        aes[9] = (uint32_t)(uintptr_t)in_v;
        aes[10] = (uint32_t)(uintptr_t)out_v;
        aes[0] |= 65536u;
    } else {
        aes[9] = (uint32_t)(uintptr_t)out_v;
        aes[10] = (uint32_t)(uintptr_t)in_v;
        aes[0] |= 262144u;
    }

    while ((int32_t)aes[0] >= 0) {
    }
    aes[0] |= 1073741824u;

    mic[0] = (uint8_t)(aes[13] >> 24);
    mic[1] = (uint8_t)(aes[13] >> 16);
    mic[2] = (uint8_t)(aes[13] >> 8);
    mic[3] = (uint8_t)aes[13];
    mic[4] = (uint8_t)(aes[14] >> 24);
    mic[5] = (uint8_t)(aes[14] >> 16);
    mic[6] = (uint8_t)(aes[14] >> 8);
    mic[7] = (uint8_t)aes[14];
    mic[8] = (uint8_t)(aes[15] >> 24);
    mic[9] = (uint8_t)(aes[15] >> 16);
    mic[10] = (uint8_t)(aes[15] >> 8);
    mic[11] = (uint8_t)aes[15];
    mic[12] = (uint8_t)(aes[16] >> 24);
    mic[13] = (uint8_t)(aes[16] >> 16);
    mic[14] = (uint8_t)(aes[16] >> 8);
    mic[15] = (uint8_t)aes[16];

    fn_02005864();
}

/* sub_01e15a5c (10_text1_tu00.S:39424) — arm 8000 ms periodic license timer */
uint32_t fn_01e15a5c(void)
{
    return fn_01e32592(NULL, (void (*)(void *))(void *)fn_01e15a6c, 8000u);
}

/* Cluster C54: sub_01e15a6c + absorbed sub_01e15bce (10_text1_tu00.S:39435) */
void fn_01e15a6c(void)
{
    uint32_t *lic_slot = (uint32_t *)(void *)g_ram_0a80;
    uint32_t saved_slot = *lic_slot;
    volatile uint32_t *trng = (volatile uint32_t *)(uintptr_t)AC632N_MMIO_RAND_BASE;

    uint32_t seed_hi = trng[0] | 0x80000000u;
    volatile uint32_t sp64 = seed_hi;
    uint32_t tag = sp64;
    uint32_t dec_w[8];
    uint8_t *dec = (uint8_t *)dec_w;
    uint32_t key_w;

    if ((int32_t)sp64 < 0) {
        key_w = sp64;
        dec_w[4] = key_w;
    } else {
        rom_memcpy(dec, (const void *)(uintptr_t)sp64, 32u);
        tag = fn_01e01e62((const void *)(uintptr_t)sp64, 32u);
        key_w = dec_w[4];
    }

    fn_01e01e18(key_w & 0xFFFFu, dec, 32u, 0u);
    dec_w[4] = key_w;

    uint32_t crc = fn_01e01e62(dec + 6u, 26u);
    if (crc == *(uint16_t *)(void *)(dec + 4u)) {
        *lic_slot = sp64 ^ 0xF36D4D98u;
    } else {
        *lic_slot ^= (uint32_t)dec[7];
    }

    const uint32_t magic_jlys = 0x53594C4Au; /* 1398360906 */
    uint32_t hdr_w = dec_w[0];
    uint32_t xor_w = (hdr_w == magic_jlys) ? key_w : trng[1];
    *lic_slot ^= xor_w;

    uint32_t ver_h = *(uint16_t *)(void *)(dec + 30u);
    uint32_t b7 = dec[7];
    if (ver_h != 15u) {
        *lic_slot = (*lic_slot ^ b7) ^ trng[0];
    }
    if (b7 == 1u) {
        hdr_w = key_w;
    }
    *lic_slot ^= hdr_w;

    if ((int32_t)sp64 >= 0) {
        fn_01e15a6c();
    }

    uint32_t cur_slot = *lic_slot;
    if (tag == seed_hi && saved_slot != cur_slot) {
        *lic_slot = saved_slot;
        const uint32_t lic_xor = 0xF36D4D98u; /* 4083955352 */
        if (*lic_slot == lic_xor) {
            return;
        }
        *lic_slot ^= lic_xor;
        uint32_t blk_w[8];
        uint8_t *blk = (uint8_t *)blk_w;
        rom_memcpy(blk, (const void *)(uintptr_t)(*lic_slot), 32u);
        uint32_t blk_key = blk_w[4];
        fn_01e01e18(blk_key & 0xFFFFu, blk, 32u, 0u);
        blk_w[4] = blk_key;

        if (blk_w[0] == magic_jlys && blk[7] == 1u &&
            *(uint16_t *)(void *)(blk + 30u) == 15u &&
            fn_01e01e62(blk + 6u, 26u) == *(uint16_t *)(void *)(blk + 4u)) {
            uint32_t boot_id =
                *(volatile uint16_t *)(uintptr_t)(0x0800u + 28u);
            uint32_t exp_id = *(uint16_t *)(void *)(blk + 26u);
            uint32_t mask_id = *(uint16_t *)(void *)(blk + 24u);
            if (((boot_id ^ exp_id) & mask_id & 0xFFFFu) == 0u) {
                /* Absorbed fn_01e15bce */
                *lic_slot = lic_xor;
                return;
            }
        }
    }

    (void)trng[1];
    volatile uint32_t *wipe = (volatile uint32_t *)(uintptr_t)0x0000FF00u;
    uint32_t cnt = 0u;
    do {
        *wipe++ = trng[0];
        uint32_t lim = (trng[1] % 24u) + 5u;
        cnt++;
        if (cnt >= lim) {
            break;
        }
    } while (1);
    fn_01e15a6c();
}

/* Inert stub for absorbed Cluster C54 tail fn_01e15bce */
void fn_01e15bce(void) {}

/* tk5_algo_call_15bd4 / sub_01e15bd4 (10_text1_tu00.S:39590) — free thunk */
void fn_01e15bd4(void *ptr)
{
    fn_01e32b90(ptr);
}
void tk5_algo_call_15bd4(void *ptr)
    __attribute__((alias("fn_01e15bd4")));

/* tk5_algo_rom_20ed462 / sub_01e15c04 (10_text1_tu00.S:39625) — malloc thunk */
void *fn_01e15c04(uint32_t size)
{
    return fn_01e32b3a(size);
}
void *tk5_algo_rom_20ed462(uint32_t size)
    __attribute__((alias("fn_01e15c04")));
#else
typedef int tk5_ble_glue_host_stub_t;
#endif
