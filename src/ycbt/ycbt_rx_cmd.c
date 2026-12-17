/*
 * TK5-CFW Phase 3 — TU00 Slice S11 (0x01e101e2..0x01e1235e, 45 gates).
 *
 * Covers:
 *   - YCBT TX queue pump, history sync starter, log formatter & pager
 *     (fn_01e101e2, fn_01e10226, fn_01e10264, fn_01e10284, fn_01e10298,
 *      fn_01e102f4, fn_01e10482, fn_01e1052c, fn_01e10542, fn_01e1056a,
 *      fn_01e1058c, fn_01e10598, fn_01e105a4, fn_01e105b0, fn_01e108c4,
 *      fn_01e108ee, fn_01e10908, fn_01e1094a, fn_01e1095e)
 *   - Main YCBT RX command dispatcher (fn_01e10ab8), preserving all 3 CFW
 *     hooks:
 *       1) cmd 0x02 sub 0x00 -> fn_01e10cea (src/ycbt/deviceinfo.c, uses
 *          CONFIG_TK5_FW_MAJOR / CONFIG_TK5_FW_MINOR)
 *       2) cmd 0x05 sub 0x04 -> tk5_midsleep_userlog_wrap when
 *          CONFIG_TK5_MIDSLEEP_USERLOG is enabled (else fn_01e041a0)
 *   - TX completion / live PPG poll callbacks (fn_01e11d1a+C39 fn_01e11d20/
 *     fn_01e11d42, fn_01e11d4e, fn_01e11d62, fn_01e11dc2, fn_01e11dd8)
 *   - Deep-sleep / wakeup GPIO & PMU pin-quiesce helpers (fn_01e11e24,
 *     fn_01e11e7e, fn_01e11ec8, fn_01e11f06, fn_01e11f50, fn_01e11f8e,
 *     fn_01e11fd8, fn_01e12016, fn_01e12060, fn_01e1209e,
 *     fn_01e120e8+C40 fn_01e12286, fn_01e1229a, fn_01e122a6, fn_01e122c4,
 *     fn_01e12304+C41 fn_01e1234a, fn_01e1235e)
 *
 * Already-replaced gates in this address span (defined in fuel_lut.c or
 * deviceinfo.c) are intentionally omitted: fn_01e10228, fn_01e1024c,
 * fn_01e10cea, fn_01e11dc8, fn_01e11df8, fn_01e11dfa, fn_01e11dfc,
 * fn_01e122a4.
 */

#include <stddef.h>
#include <stdint.h>

#include "ac632n/rom_api.h"
#include "tk5/config.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

/* --------------------------------------------------------------------------
 * External firmware functions
 * -------------------------------------------------------------------------- */
extern void     fn_01e0066a(void);
extern void     fn_01e00804(void);
extern void     fn_01e0085e(void);
extern void     fn_01e00e0a(uint32_t handle);
extern void     fn_01e00e44(uint32_t ms);
extern uint32_t fn_01e00e50(uint32_t id);
extern uint32_t fn_01e03c56(const void *dt8);
extern void     fn_01e03d44(void *dt8_out, uint32_t epoch);
extern void     fn_01e03e54(void *dt8_out);
extern uint32_t fn_01e03e6c(void);
extern void     fn_01e0406a(void);
extern uint32_t fn_01e04076(void);
extern uint32_t fn_01e040ae(void);
extern void     fn_01e04164(uint32_t id, const void *buf, uint32_t len);
extern void     fn_01e041a0(const char *fmt, ...);
extern void     fn_01e042ba(void);
extern uint32_t fn_01e042d0(void);
extern void     fn_01e044b0(uint32_t kind);
extern void     fn_01e0477a(void);
extern void     fn_01e0478e(void);
extern void     fn_01e047a2(void);
extern void     fn_01e0480e(void);
extern void     fn_01e04822(void);
extern void     fn_01e04836(uint32_t kind);
extern void     fn_01e048f4(void);
extern void     fn_01e04c64(void);
extern void     fn_01e057ee(const void *cfg16);
extern void     fn_01e0591a(void);
extern void     fn_01e05a24(void);
extern uint32_t fn_01e05ae4(void);
extern void     fn_01e05af2(void);
extern void     fn_01e05bec(uint32_t id);
extern void     fn_01e05d50(void);
extern uint32_t fn_01e05d82(void);
extern void     fn_01e05e40(void);
extern void     fn_01e0678a(void *st);
extern void     fn_01e06ed0(uint32_t handle);
extern void     fn_01e06efc(uint32_t handle, uint32_t ms);
extern void     fn_01e07c60(void);
extern void     fn_01e07c64(void);
extern uint32_t fn_01e07fe0(void *slot, const void *name, uint32_t a2,
                            uint32_t period_ms, uint32_t a4, void (*cb)(void));
extern void     fn_01e09006(uint32_t epoch);
extern void     fn_01e09220(void);
extern uint32_t fn_01e092e4(void);
extern uint32_t fn_01e092f0(const void *buf, uint32_t len, const void *seed);
extern void     fn_01e09324(void *pkt, uint32_t len);
extern void     fn_01e093d4(void *pkt, uint32_t len);
extern uint32_t fn_01e09590(void);
extern void     fn_01e099b8(void);
extern void     fn_01e09c66(void *pkt, uint32_t len);
extern uint32_t fn_01e09d0a(void);
extern void     fn_01e09d0c(void *out12);
extern void     fn_01e09e52(void);
extern void     fn_01e09e5c(void);
extern void     fn_01e0a3a6(void);
extern void     fn_01e0a3fa(void);
extern void     fn_01e0ab1a(void);
extern void     fn_01e0b20c(void);
extern void     fn_01e0c5dc(void *out6);
extern void     fn_01e0c664(void);
extern void     fn_01e0cbea(void *dst, void *src);
extern void     fn_01e0e27e(void);
extern void     fn_01e0e5ee(void (*cb)(void), uint32_t ms);
extern void     fn_01e0e674(void);
extern void     fn_01e0e774(void);
extern uint32_t fn_01e0e7c2(uint32_t a0, uint32_t a1);
extern void     fn_01e0eadc(void);
extern void     fn_01e0ed18(uint32_t enable);
extern void     fn_01e0ed46(void);
extern void     fn_01e0ed5c(void);
extern uint32_t fn_01e0ed6e(void);
extern void     fn_01e0eed4(void);
extern void     fn_01e0efd4(void);
extern void     fn_01e0f01c(uint32_t mask);
extern void     fn_01e0f07c(const uint8_t *type2, const uint8_t *payload,
                            uint32_t payload_len);
extern void     fn_01e0f3b8(void);
extern uint32_t fn_01e0f536(void);
extern void     fn_01e0f582(uint32_t enable);
extern void     fn_01e0f5b0(uint32_t state, uint32_t sport_type);
extern void     fn_01e0f61e(void);
extern void     fn_01e0f680(void);
extern void     fn_01e0f898(uint32_t v, uint8_t *dst);
extern void     fn_01e0fa8e(void);
extern uint32_t fn_01e1024c(const uint8_t *p);
extern void     fn_01e10cea(uint8_t *frame, uint8_t *ram4240, uint8_t *ram0b10);
extern void     fn_01e11dfc(uint16_t *masks, int32_t bit);
extern uint32_t fn_01e2ad0c(uint32_t a, uint32_t b);
extern int32_t  fn_01e2b08e(uint32_t a, uint32_t b);
extern int32_t  fn_01e2b092(uint32_t a, uint32_t b);
extern uint32_t fn_01e2b3c2(uint32_t a, uint32_t b);
extern int32_t  fn_01e2b57c(uint32_t f);
extern uint32_t fn_01e2b602(int32_t x);
extern uint32_t fn_01e2b95c(uint32_t a, uint32_t b);
extern uint32_t fn_01e2baa6(uint32_t a, uint32_t b);
extern uint32_t fn_01e2bd22(uint32_t f);
extern uint32_t fn_01e2bd84(uint32_t u);
extern uint32_t fn_01e32430(void (*cb)(void), uint32_t a1, uint32_t a2);
extern uint32_t fn_01e3253c(uint32_t arg, void (*cb)(void), uint32_t ms);
extern void     fn_01e32590(uint32_t id);
extern void     fn_01e32592(uint32_t arg, void (*cb)(void), uint32_t ms);
extern void     fn_01e325a0(uint32_t id);
extern void    *fn_01e32b3a(uint32_t size);
extern void     fn_01e32b90(void *ptr);
extern void     fn_01e343c0(uint32_t fh, void *buf, uint32_t len);
extern void     fn_01e343fe(uint32_t fh, uint32_t off, uint32_t whence);
extern uint32_t fn_01e352c6(char *dst, const char *fmt, ...);
extern void     fn_01e35320(uint32_t id, const void *buf, uint32_t len);
extern int32_t  fn_01e353b8(uint32_t id, void *buf, uint32_t len);
extern void     fn_01e41a7c(const uint8_t *mac6);
extern void     fn_0200587e(void);

#if defined(CONFIG_TK5_MIDSLEEP_USERLOG) && CONFIG_TK5_MIDSLEEP_USERLOG
extern void tk5_midsleep_userlog_wrap(const char *fmt, uint32_t a, uint32_t b);
#endif

/* --------------------------------------------------------------------------
 * External rodata symbols
 * -------------------------------------------------------------------------- */
extern const char     ro_01e3646d[];
extern const char     ro_01e3648a[];
extern const char     ro_01e369ed[];
extern const char     ro_01e36a28[];
extern const char     ro_01e36ef7[];
extern const char     ro_01e3711d[];
extern const char     ro_01e376cb[];
extern const char     ro_01e376f8[];
extern const char     ro_01e376fd[];
extern const char     ro_01e37701[];
extern const char     ro_01e3771e[];
extern const char     ro_01e37741[];
extern const uint16_t ro_01e38c9c[];
extern uint32_t *const ro_01e39b08[];

/* Forward declarations for internal refs */
void fn_01e11d62(void);

/* --------------------------------------------------------------------------
 * fn_01e101e2 / fn_01e10226: YCBT TX queue pump
 * -------------------------------------------------------------------------- */
void fn_01e101e2(void)
{
    uint8_t *s42 = g_ram_4240;
    fn_01e00e0a(*(uint32_t *)(void *)(s42 + 240u));
    if (fn_01e09d0a() != 0u) {
        s42[274] = 0u;
        if (s42[233] != 0u) {
            fn_01e0fa8e();
        }
        return;
    }
    uint32_t item[3];
    fn_01e09d0c(item);
    fn_01e06ed0(*(uint32_t *)(void *)(s42 + 240u));
    fn_01e09c66((void *)(uintptr_t)item[1], (uint32_t)(uint16_t)item[2]);
}

void fn_01e10226(void)
{
    fn_01e101e2();
}

/* --------------------------------------------------------------------------
 * fn_01e10264 / fn_01e10284: delayed shutdown/reboot timer arm
 * -------------------------------------------------------------------------- */
void fn_01e10264(void (*cb)(void), uint32_t ms)
{
    fn_01e05d50();
    uint32_t tid = fn_01e3253c(0u, cb, ms);
    *(uint16_t *)(void *)(g_ram_3cb0 + 64u) = (uint16_t)tid;
}

void fn_01e10284(void)
{
    fn_01e05a24();
    fn_01e10264(fn_01e0eadc, 2000u);
}

/* --------------------------------------------------------------------------
 * fn_01e10298: format USERLOG 64-byte record into text line
 * -------------------------------------------------------------------------- */
uint32_t fn_01e10298(uint32_t idx, const uint8_t *rec, char *out)
{
    uint32_t ret = 0u;
    if (rec != NULL && out != NULL) {
        uint32_t epoch = 0u;
        rom_memcpy(&epoch, rec, 4u);
        uint32_t dt_w[2];
        uint8_t *dt = (uint8_t *)(void *)dt_w;
        fn_01e03d44(dt, epoch);
        ret = fn_01e352c6(out, ro_01e376cb, idx,
                          (uint32_t)*(uint16_t *)(void *)dt,
                          (uint32_t)dt[2], (uint32_t)dt[3],
                          (uint32_t)dt[4], (uint32_t)dt[5],
                          (uint32_t)dt[6], (const char *)(rec + 4u));
    }
    return ret & 0xffu;
}

/* --------------------------------------------------------------------------
 * fn_01e102f4: USERLOG paginated BLE transfer (cmd 0x02 sub 0x08)
 * -------------------------------------------------------------------------- */
void fn_01e102f4(void)
{
    uint8_t *s42 = g_ram_4240;
    uint8_t type2[2] = { 2u, 8u };

    if (*(uint16_t *)(void *)(s42 + 314u) == 0u) {
        fn_01e0a3a6();
        uint8_t *cfg = g_ram_29d8;
        *(uint16_t *)(void *)(s42 + 312u) =
            (uint16_t)*(uint32_t *)(void *)(cfg + 336u);
        uint32_t hdr_w[17];
        uint8_t *hdr = (uint8_t *)(void *)hdr_w;
        rom_memset(hdr, 0, 66u);
        hdr[0] = 1u;
        hdr[1] = (uint8_t)*(uint32_t *)(void *)(cfg + 336u);
        fn_01e0f07c(type2, hdr, 2u);
        if (*(uint16_t *)(void *)(s42 + 312u) != 0u) {
            s42[310] = 1u;
            *(uint16_t *)(void *)(s42 + 314u) =
                (uint16_t)(*(uint16_t *)(void *)(s42 + 314u) + 1u);
        }
        return;
    }

    uint16_t mtu = *(uint16_t *)(void *)(s42 + 92u);
    uint32_t rec_w[17];
    uint8_t *rec = (uint8_t *)(void *)rec_w;
    rom_memset(rec, 0, 66u);

    uint16_t total = *(uint16_t *)(void *)(s42 + 312u);
    uint16_t idx   = *(uint16_t *)(void *)(s42 + 314u);
    uint8_t *s38   = g_ram_38b0;

    if ((int32_t)(uint32_t)idx >= (int32_t)(uint32_t)total - 1) {
        uint32_t last_w[32];
        uint8_t *last = (uint8_t *)(void *)last_w;
        rom_memset(last + 1u, 0, 127u);
        last[0] = 255u;
        fn_01e343fe(*(uint32_t *)(void *)(s38 + 328u), (uint32_t)idx << 6, 0u);
        fn_01e343c0(*(uint32_t *)(void *)(s38 + 328u), rec, 64u);
        uint32_t n = fn_01e10298((uint32_t)s42[314], rec, (char *)(last + 1u));
        fn_01e0f07c(type2, last, n + 1u);
        *(uint16_t *)(void *)(s42 + 312u) = 0u;
        *(uint16_t *)(void *)(s42 + 314u) = 0u;
        s42[310] = 0u;
        return;
    }

    rec[0] = 2u;
    uint32_t cap = (uint32_t)(uint8_t)(mtu + 250u);
    uint8_t *out = (uint8_t *)fn_01e32b3a(cap);
    uint32_t line_w[32];
    char *line = (char *)(void *)line_w;
    rom_memset(line, 0, 128u);
    if (out == NULL) {
        return;
    }
    rom_memset(out, 0, cap);
    out[0] = rec[0];
    uint32_t pos = 1u;

    for (;;) {
        fn_01e04c64();
        fn_01e343fe(*(uint32_t *)(void *)(s38 + 328u),
                    (uint32_t)*(uint16_t *)(void *)(s42 + 314u) << 6, 0u);
        fn_01e343c0(*(uint32_t *)(void *)(s38 + 328u), rec, 64u);
        uint32_t dt_w[2];
        fn_01e03d44(dt_w, rec_w[0]);
        uint32_t n = fn_01e10298((uint32_t)s42[314], rec, line);
        uint32_t prev = pos & 0xffu;
        pos = n + prev;
        if (pos > cap) {
            fn_01e0f07c(type2, out, prev);
            fn_01e32b90(out);
            return;
        }
        uint16_t cur = *(uint16_t *)(void *)(s42 + 314u);
        int32_t  lim = (int32_t)(uint32_t)*(uint16_t *)(void *)(s42 + 312u) - 1;
        if ((int32_t)(uint32_t)cur >= lim) {
            fn_01e0f07c(type2, out, prev);
            fn_01e32b90(out);
            return;
        }
        *(uint16_t *)(void *)(s42 + 314u) = (uint16_t)(cur + 1u);
        rom_memcpy(out + prev, line, n + 1u);
    }
}

/* --------------------------------------------------------------------------
 * fn_01e10482: start/resume workout session
 * -------------------------------------------------------------------------- */
void fn_01e10482(uint32_t sport_type)
{
    uint8_t *s38 = g_ram_38b0;
    s38[23] = 0u;

    if (fn_01e05d82() == 0u) {
        uint32_t cfg_w[4];
        rom_memset(cfg_w, 0, 16u);
        cfg_w[1] = 17u;
        fn_01e057ee(cfg_w);
    }

    uint8_t *s3a = g_ram_3ab0;
    if (s3a[372] == 0u && s3a[368] == 0u) {
        rom_memset(g_ram_32d4, 0, 19u);
        uint32_t cal = fn_01e05ae4();
        uint8_t *w = s3a + 368u;
        *(uint32_t *)(void *)(w + 16u) = cal;
        *(uint32_t *)(void *)(w + 28u) = 0u;
        *(uint32_t *)(void *)(w + 40u) = 0u;
        *(uint32_t *)(void *)(w + 52u) = 0u;

        uint8_t *p25 = g_ram_253c;
        int32_t dist = fn_01e2b57c(*(uint32_t *)(void *)(p25 + 640u));
        *(int32_t *)(void *)(w + 20u)  = dist;
        *(uint32_t *)(void *)(w + 32u) = 0u;
        *(uint32_t *)(void *)(w + 44u) = 0u;
        *(uint32_t *)(void *)(w + 56u) = 0u;
        *(uint32_t *)(void *)(w + 12u) = *(uint32_t *)(void *)(p25 + 552u);
        *(uint32_t *)(void *)(w + 24u) = 0u;
        *(uint32_t *)(void *)(w + 36u) = 0u;
        *(uint32_t *)(void *)(w + 48u) = 0u;
        (void)fn_01e04076();
        *(uint32_t *)(void *)(w + 8u) = sport_type;
        w[4] = 0u;
        w[0] = 1u;
    }

    if (*(uint32_t *)(void *)(s38 + 424u) == 0u) {
        *(uint32_t *)(void *)(s38 + 424u) =
            fn_01e3253c(0u, fn_01e0f680, 1000u);
    }
}

/* --------------------------------------------------------------------------
 * fn_01e1052c / fn_01e10542 / fn_01e1056a / fn_01e1058c / 598 / 5a4
 * -------------------------------------------------------------------------- */
void fn_01e1052c(uint32_t rate_f32)
{
    fn_01e09e5c();
    *(uint32_t *)(void *)(g_ram_0844 + 56u) = rate_f32;
    fn_01e099b8();
}

void fn_01e10542(void)
{
    uint8_t *p = g_ram_306c;
    void *buf = *(void **)(void *)(p + 528u);
    if (buf != NULL) {
        fn_01e32b90(buf);
        *(void **)(void *)(p + 528u) = NULL;
    }
    *(uint32_t *)(void *)(p + 516u) = *(uint32_t *)(void *)(p + 520u);
    p[532] = 0u;
    p[534] = 0u;
}

void fn_01e1056a(void)
{
    fn_01e0e5ee(fn_01e0ed5c, 2000u);
    fn_01e0ed18(1u);
    g_ram_32cc[0] = 1u;
}

void fn_01e1058c(void)
{
    fn_01e10264(fn_01e0f3b8, 1000u);
}

void fn_01e10598(void)
{
    fn_01e10264(fn_01e0eed4, 1000u);
}

void fn_01e105a4(void)
{
    fn_01e10264(fn_01e0efd4, 1000u);
}

/* --------------------------------------------------------------------------
 * fn_01e105b0: BP calibration offset calculation & algorithm commit
 * -------------------------------------------------------------------------- */
void fn_01e105b0(uint32_t sbp, uint32_t dbp)
{
    uint32_t ok_d = ((uint8_t)(dbp - 30u) < 121u) ? 1u : 0u;
    uint32_t ok_s = ((uint8_t)(sbp - 60u) < 191u) ? 1u : 0u;
    uint32_t ok   = ok_s & ok_d;

    uint8_t *p = g_ram_0a88;
    uint8_t *ops = *(uint8_t **)(void *)p;
    if (p[62] == 0u || ops == NULL) {
        if (ok != 0u) {
            p[52] = (uint8_t)sbp;
            p[53] = (uint8_t)dbp;
            p[61] = 1u;
        }
        return;
    }
    if (ok == 0u) {
        return;
    }
    if (p[57] == 0u) {
        if (p[61] == 0u && p[52] != (uint8_t)sbp && p[53] != (uint8_t)dbp) {
            p[52] = (uint8_t)sbp;
            p[53] = (uint8_t)dbp;
            p[61] = 1u;
        }
        return;
    }

    uint8_t *prof = *(uint8_t **)(void *)(p + 24u);
    uint32_t wt_f = fn_01e2bd84((uint32_t)prof[1]);
    uint32_t ht   = (uint32_t)prof[0];
    uint32_t ht2  = fn_01e2b3c2(fn_01e2b602((int32_t)(ht * ht)), 1176256512u);
    uint32_t bmi  = fn_01e2b3c2(wt_f, ht2);

    uint32_t age = (uint32_t)prof[2];
    uint32_t age_term = 0u;
    if (age >= 30u) {
        if (age > 70u) {
            age_term = 1109393408u; /* 40.0f */
        } else {
            age_term = fn_01e2ad0c(fn_01e2bd84(age), 3253731328u); /* -30.0f */
        }
    }

    uint32_t bmi_term = 0u;
    if (fn_01e2b08e(bmi, 1099956224u) >= 0) { /* >= 18.0f */
        if (fn_01e2b092(bmi, 1105985536u) > 0) { /* > 29.5f */
            bmi_term = 1094189056u; /* 11.5f */
        } else {
            bmi_term = fn_01e2ad0c(bmi, 3247439872u); /* -18.0f */
        }
    }

    uint32_t sex = (uint32_t)prof[3];
    uint32_t x = fn_01e2ad0c(
        fn_01e2b95c(age_term, (sex != 0u) ? 1062501089u : 1058642330u),
        fn_01e2b95c(bmi_term, (sex != 0u) ? 1073322394u : 1074329027u));

    uint32_t base_sbp;
    uint32_t dbp_c0;
    uint32_t dbp_c1;

    if (sex != 0u) {
        uint32_t c2, c1, c0;
        if (age <= 35u) {
            c2 = 3164209781u; c1 = 1060330118u; c0 = 1120441467u;
        } else if (age <= 50u) {
            c2 = 1023329645u; c1 = 3201176699u; c0 = 1121753498u;
        } else if (age <= 60u) {
            c2 = 3178109369u; c1 = 1085397795u; c0 = 1100375654u;
        } else {
            c2 = 3182649955u; c1 = 1091262480u; c0 = 3261949542u;
        }
        uint32_t t2 = fn_01e2b95c(x, fn_01e2b95c(x, c2));
        uint32_t t1 = fn_01e2b95c(x, c1);
        base_sbp = fn_01e2ad0c(fn_01e2ad0c(t1, t2), c0);
        dbp_c0 = 1100118753u;
        dbp_c1 = 1057033395u;
    } else {
        uint32_t c2, c1, c0;
        if (age < 31u) {
            c0 = 1121524122u; c1 = 1061100192u; c2 = 996929018u;
        } else if (age < 46u) {
            c0 = 1121289503u; c1 = 1058476235u; c2 = 1011558751u;
        } else {
            c0 = 1116046623u; c1 = 1080331076u; c2 = 3173250687u;
        }
        uint32_t t2 = fn_01e2b95c(x, fn_01e2b95c(x, c2));
        uint32_t t1 = fn_01e2b95c(x, c1);
        base_sbp = fn_01e2ad0c(c0, fn_01e2ad0c(t2, t1));
        dbp_c0 = 1030016373u;
        dbp_c1 = 1059620441u;
    }

    uint32_t sbp_f   = fn_01e2bd84(sbp);
    uint32_t sbp_off = fn_01e2baa6(sbp_f, base_sbp);
    *(uint32_t *)(void *)(p + 32u) = sbp_off;

    uint32_t est_dbp = fn_01e2ad0c(fn_01e2b95c(sbp_f, dbp_c1), dbp_c0);
    uint32_t dbp_f   = fn_01e2bd84(dbp);
    uint32_t dbp_off = fn_01e2baa6(dbp_f, est_dbp);
    *(uint32_t *)(void *)(p + 36u) = dbp_off;
    *(uint32_t *)(void *)(p + 12u) = sbp_f;
    *(uint32_t *)(void *)(p + 4u)  = sbp_f;
    *(uint32_t *)(void *)(p + 16u) = dbp_f;
    *(uint32_t *)(void *)(p + 8u)  = dbp_f;
    p[59] = 1u;
    p[61] = 0u;

    int32_t msg[3];
    msg[0] = 1;
    msg[1] = fn_01e2b57c(fn_01e2b95c(sbp_off, 1148846080u)); /* * 1000.0f */
    msg[2] = fn_01e2b57c(fn_01e2b95c(dbp_off, 1148846080u));
    void (*commit)(uint32_t, const void *) =
        *(void (**)(uint32_t, const void *))(void *)(ops + 16u);
    commit(12u, msg);
}

/* --------------------------------------------------------------------------
 * fn_01e108c4 / fn_01e108ee / fn_01e10908 / fn_01e1094a
 * -------------------------------------------------------------------------- */
void fn_01e108c4(void)
{
    uint32_t has = fn_01e042d0();
    if (*(uint32_t *)(void *)(g_ram_253c + 788u) == 0u && has == 1u) {
        fn_01e041a0(ro_01e369ed);
        fn_01e09006(fn_01e04076());
    }
}

void fn_01e108ee(void)
{
    uint8_t *s42 = g_ram_4240;
    uint32_t h = *(uint32_t *)(void *)(s42 + 236u);
    if (h != 0u) {
        fn_01e00e0a(h);
        *(uint32_t *)(void *)(s42 + 252u) = 0u;
    }
}

void fn_01e10908(uint32_t ms)
{
    uint8_t *s42 = g_ram_4240;
    uint32_t h = *(uint32_t *)(void *)(s42 + 84u);
    if (h != 0u) {
        fn_01e06efc(h, ms);
        return;
    }
    if (fn_01e07fe0(s42 + 84u, ro_01e3648a, 0u, ms, 0u, fn_01e07c64) != 0u) {
        fn_01e06ed0(*(uint32_t *)(void *)(s42 + 84u));
    }
}

void fn_01e1094a(void)
{
    uint32_t h = *(uint32_t *)(void *)(g_ram_4240 + 236u);
    if (h != 0u) {
        fn_01e06ed0(h);
    }
}

/* --------------------------------------------------------------------------
 * fn_01e1095e: initialize history sync transfer state & arm timeout timer
 * -------------------------------------------------------------------------- */
void fn_01e1095e(uint32_t kind)
{
    uint8_t *s42 = g_ram_4240;
    *(uint32_t *)(void *)(s42 + 228u) = kind;
    s42[232] = 1u;
    *(uint32_t *)(void *)(s42 + 204u) = 0u;
    rom_memset(s42 + 214u, 0, 10u);

    uint32_t max_pay = (uint16_t)(*(uint16_t *)(void *)(s42 + 92u) - 6u);
    uint8_t *cfg = g_ram_29d8;

    switch (kind) {
    case 0u: {
        s42[275] = 1u;
        uint32_t rd  = *(uint32_t *)(void *)(cfg + 1348u);
        uint32_t wr  = *(uint32_t *)(void *)(cfg + 1344u);
        uint32_t cnt = wr - rd;
        *(uint16_t *)(void *)(s42 + 222u) = (uint16_t)rd;
        *(uint32_t *)(void *)(s42 + 200u) = cnt * 14u;
        *(uint16_t *)(void *)(s42 + 220u) = (uint16_t)cnt;
        *(uint16_t *)(void *)(s42 + 218u) = (uint16_t)(max_pay / 14u);
        *(uint16_t *)(void *)(s42 + 212u) =
            (uint16_t)((max_pay + cnt * 14u - 1u) / max_pay);
        break;
    }
    case 1u: {
        s42[279] = 1u;
        uint32_t rd  = *(uint32_t *)(void *)(cfg + 1380u);
        uint32_t wr  = *(uint32_t *)(void *)(cfg + 1376u);
        uint32_t tot = wr - rd;
        *(uint32_t *)(void *)(s42 + 200u) = tot;
        *(uint16_t *)(void *)(s42 + 212u) =
            (uint16_t)((tot + max_pay - 1u) / max_pay);
        break;
    }
    case 2u: {
        s42[281] = 1u;
        uint32_t rd  = *(uint32_t *)(void *)(cfg + 1308u);
        uint32_t wr  = *(uint32_t *)(void *)(cfg + 1304u);
        uint32_t tot = (wr - rd) * 6u;
        uint32_t cnt = tot / 6u;
        uint32_t per = max_pay / 6u;
        *(uint16_t *)(void *)(s42 + 222u) = (uint16_t)rd;
        *(uint32_t *)(void *)(s42 + 200u) = tot;
        *(uint16_t *)(void *)(s42 + 220u) = (uint16_t)cnt;
        *(uint16_t *)(void *)(s42 + 218u) = (uint16_t)per;
        *(uint16_t *)(void *)(s42 + 212u) =
            (uint16_t)(((uint16_t)cnt / per) + 1u);
        break;
    }
    case 3u: {
        s42[280] = 1u;
        uint32_t rd  = *(uint32_t *)(void *)(cfg + 1328u);
        uint32_t wr  = *(uint32_t *)(void *)(cfg + 1324u);
        uint32_t cnt = wr - rd;
        uint32_t per = (max_pay >> 3) & 0x1fffu;
        *(uint16_t *)(void *)(s42 + 222u) = (uint16_t)rd;
        *(uint32_t *)(void *)(s42 + 200u) = cnt << 3;
        *(uint16_t *)(void *)(s42 + 220u) = (uint16_t)cnt;
        *(uint16_t *)(void *)(s42 + 218u) = (uint16_t)per;
        *(uint16_t *)(void *)(s42 + 212u) =
            (uint16_t)(((uint16_t)cnt / per) + 1u);
        break;
    }
    case 21u: {
        s42[289] = 1u;
        uint32_t rd  = *(uint32_t *)(void *)(cfg + 1456u);
        uint32_t wr  = *(uint32_t *)(void *)(cfg + 1452u);
        uint32_t cnt = wr - rd;
        uint32_t per = max_pay / 20u;
        *(uint16_t *)(void *)(s42 + 222u) = (uint16_t)rd;
        *(uint32_t *)(void *)(s42 + 200u) = cnt * 20u;
        *(uint16_t *)(void *)(s42 + 220u) = (uint16_t)cnt;
        *(uint16_t *)(void *)(s42 + 218u) = (uint16_t)per;
        *(uint16_t *)(void *)(s42 + 212u) =
            (uint16_t)(((uint16_t)cnt / per) + 1u);
        break;
    }
    case 24u: {
        s42[277] = 1u;
        uint32_t rd  = *(uint32_t *)(void *)(cfg + 1672u);
        uint32_t wr  = *(uint32_t *)(void *)(cfg + 1668u);
        uint32_t cnt = wr - rd;
        *(uint16_t *)(void *)(s42 + 222u) = (uint16_t)rd;
        *(uint32_t *)(void *)(s42 + 200u) = cnt * 28u;
        *(uint16_t *)(void *)(s42 + 220u) = (uint16_t)cnt;
        *(uint16_t *)(void *)(s42 + 218u) = (uint16_t)(max_pay / 28u);
        *(uint16_t *)(void *)(s42 + 212u) =
            (uint16_t)((max_pay + cnt * 28u - 1u) / max_pay);
        break;
    }
    default:
        break;
    }

    fn_01e06ed0(*(uint32_t *)(void *)(s42 + 244u));
}

/* --------------------------------------------------------------------------
 * fn_01e10ab8: main YCBT RX frame dispatcher (preserves CFW hooks)
 * -------------------------------------------------------------------------- */
void fn_01e10ab8(uint8_t *frame, uint32_t len)
{
    if (len < 6u) {
        return;
    }

    int8_t   cmd_s   = (int8_t)frame[0];
    uint8_t  sub     = frame[1];
    uint8_t *pay     = frame + 4u;
    uint16_t flen    = (uint16_t)((uint16_t)frame[2] | ((uint16_t)frame[3] << 8));
    uint16_t pay_len = (uint16_t)(flen - 6u);
    uint8_t  type2[2];
    type2[0] = (uint8_t)cmd_s;
    type2[1] = sub;

    if ((uint32_t)flen != len) {
        uint8_t err = 253u;
        fn_01e0f07c(type2, &err, 1u);
        return;
    }

    if (cmd_s < 0) {
        cmd_s = (int8_t)((uint8_t)cmd_s & 0x7fu);
        type2[0] = (uint8_t)cmd_s;
        frame[0] = (uint8_t)cmd_s;
    } else {
        uint16_t rx_crc = (uint16_t)((uint16_t)frame[len - 2u] |
                                     ((uint16_t)frame[len - 1u] << 8));
        if ((uint16_t)fn_01e092f0(frame, len - 2u, NULL) != rx_crc) {
            uint8_t err = 255u;
            fn_01e0f07c(type2, &err, 1u);
            return;
        }
    }

    uint8_t  cmd = (uint8_t)cmd_s;
    uint8_t *s42 = g_ram_4240;
    uint8_t *p25 = g_ram_253c;
    uint8_t *cfg = g_ram_29d8;
    uint8_t *s38 = g_ram_38b0;
    uint8_t *s3e = g_ram_3ea0;
    uint8_t *p0b = g_ram_0b10;

    switch (cmd) {
    case 0u:
    case 4u:
    case 7u:
        return;

    /* ========================= CMD 0x01: SET ========================= */
    case 1u: {
        uint8_t st = 0u;
        switch (sub) {
        case 0u: {
            uint32_t prev_ep = fn_01e04076();
            uint32_t prev_dt_w[2];
            uint8_t *prev_dt = (uint8_t *)(void *)prev_dt_w;
            fn_01e03e54(prev_dt);

            uint32_t new_dt_w[2];
            uint8_t *new_dt = (uint8_t *)(void *)new_dt_w;
            rom_memcpy(new_dt, pay, 8u);
            uint32_t new_ep = fn_01e03c56(new_dt);
            fn_01e0406a();
            fn_01e0f07c(type2, &st, 1u);
            s42[273] = 1u;
            fn_01e05af2();
            fn_01e0a3fa();

            uint32_t cur_dt_w[2];
            uint8_t *cur_dt = (uint8_t *)(void *)cur_dt_w;
            fn_01e03e54(cur_dt);

            uint32_t diff = (new_ep < prev_ep) ? (prev_ep - new_ep) : (new_ep - prev_ep);
            if (diff > 3600u || prev_dt[3] != cur_dt[3]) {
                fn_01e09220();
                void *old = *(void **)(void *)(p25 + 788u);
                if (old != NULL) {
                    fn_01e32b90(old);
                }
                rom_memset(p25 + 788u, 0, 52u);
                if (p25[784] != 0u) {
                    *(uint32_t *)(void *)(p25 + 840u) = *(uint32_t *)(void *)(p25 + 552u);
                    *(uint32_t *)(void *)(p25 + 844u) = *(uint32_t *)(void *)(p25 + 640u);
                    *(uint32_t *)(void *)(p25 + 848u) = *(uint32_t *)(void *)(p25 + 644u);
                } else {
                    *(uint32_t *)(void *)(p25 + 840u) = 0u;
                    *(uint32_t *)(void *)(p25 + 844u) = 0u;
                    *(uint32_t *)(void *)(p25 + 848u) = 0u;
                }
            }
            return;
        }
        case 2u: {
            uint8_t ok = 0u;
            switch (frame[4]) {
            case 0u:
                *(uint32_t *)(void *)(cfg + 152u) = fn_01e1024c(frame + 5u);
                fn_01e0c664();
                ok = 1u;
                break;
            case 1u:
                *(uint32_t *)(void *)(cfg + 156u) = fn_01e1024c(frame + 5u);
                ok = 1u;
                break;
            case 2u:
                *(uint32_t *)(void *)(cfg + 160u) = fn_01e1024c(frame + 5u);
                ok = 1u;
                break;
            case 3u:
                *(uint16_t *)(void *)(cfg + 164u) = (uint16_t)frame[9];
                *(uint16_t *)(void *)(cfg + 166u) = (uint16_t)frame[10];
                ok = 1u;
                break;
            case 4u:
                *(uint16_t *)(void *)(cfg + 168u) = (uint16_t)frame[9];
                *(uint16_t *)(void *)(cfg + 170u) = (uint16_t)frame[10];
                ok = 1u;
                break;
            case 5u:
                *(uint32_t *)(void *)(cfg + 172u) = fn_01e1024c(frame + 5u);
                ok = 1u;
                break;
            default:
                st = 1u;
                break;
            }
            fn_01e0f07c(type2, &st, 1u);
            if (ok != 0u) {
                fn_01e0e27e();
            }
            return;
        }
        case 3u: {
            uint8_t ht  = frame[4];
            uint8_t sex = frame[6];
            uint8_t age = frame[7];
            uint8_t ok  = 0u;
            if ((uint8_t)(ht - 100u) <= 150u && sex <= 1u &&
                (uint8_t)(age - 6u) < 115u) {
                cfg[4] = ht;
                cfg[5] = frame[5];
                cfg[6] = age;
                cfg[7] = sex;
                ok = 1u;
            } else {
                st = 1u;
            }
            fn_01e0f07c(type2, &st, 1u);
            if (ok != 0u) {
                fn_01e0e27e();
            }
            return;
        }
        case 4u:
            *(uint32_t *)(void *)(cfg + 176u) = frame[4];
            *(uint32_t *)(void *)(cfg + 180u) = frame[5];
            *(uint32_t *)(void *)(cfg + 184u) = frame[6];
            *(uint32_t *)(void *)(cfg + 188u) = frame[7];
            fn_01e0f07c(type2, &st, 1u);
            fn_01e0e27e();
            return;
        case 9u:
            if (frame[4] >= 2u) {
                st = 1u;
            } else {
                s42[106] = frame[4];
            }
            fn_01e0f07c(type2, &st, 1u);
            return;
        case 12u: {
            uint8_t iv = frame[5];
            *(uint16_t *)(void *)(cfg + 270u) = iv;
            *(uint16_t *)(void *)(cfg + 284u) = iv;
            uint32_t w = *(uint32_t *)(void *)(cfg + 56u);
            w = (frame[4] != 0u) ? (w | 32u) : (w & ~32u);
            w = (w & ~(1u << 13)) | (((w >> 5) & 1u) << 13);
            *(uint32_t *)(void *)(cfg + 56u) = w;
            fn_01e0f07c(type2, &st, 1u);
            fn_01e0e27e();
            return;
        }
        case 14u:
            if (rom_strncmp((const char *)pay, ro_01e376f8, 4u) == 0) {
                s38[452] = 1u;
                fn_01e10284();
            } else {
                st = 1u;
            }
            fn_01e0f07c(type2, &st, 1u);
            return;
        case 21u: {
            uint8_t ok = 0u;
            if (frame[4] <= 5u) {
                cfg[253] = frame[4];
                g_ram_4a70[124] = frame[4];
                ok = 1u;
            } else {
                st = 1u;
            }
            fn_01e0f07c(type2, &st, 1u);
            if (ok != 0u) {
                fn_01e0e27e();
            }
            return;
        }
        case 23u: {
            if ((uint16_t)(len - 7u) <= 10u && s42[316] != 0u) {
                s3e[8] = (uint8_t)pay_len;
                uint8_t *name_dst = s3e + 9u;
                rom_memset(name_dst, 0, 12u);
                rom_memcpy(name_dst, pay, pay_len);
                if (fn_01e040ae() != 0u) {
                    fn_01e04164(40u, s3e, 40u);
                }
                uint32_t vbuf_w[8];
                uint8_t *vbuf = (uint8_t *)(void *)vbuf_w;
                rom_memset(vbuf, 0, 32u);
                int32_t rem = 3;
                int32_t next_rem;
                int32_t cmp;
                do {
                    fn_01e35320(101u, name_dst, 32u);
                    rom_memcpy(p0b + 268u, name_dst, 32u);
                    p0b[300] = 0u;
                    int32_t rd = fn_01e353b8(101u, vbuf, 32u);
                    if (rd < 32) {
                        cmp = 1;
                    } else {
                        uint32_t sl = rom_strlen((const char *)name_dst);
                        cmp = rom_strncmp((const char *)name_dst,
                                          (const char *)vbuf, sl);
                    }
                    next_rem = rem - 1;
                    if (rem < 1) {
                        break;
                    }
                    rem = next_rem;
                } while (cmp != 0);
                if (next_rem == -1) {
                    fn_01e041a0(ro_01e3646d);
                }
                fn_01e32592(0u, fn_01e07c60, 1500u);
            } else {
                st = 1u;
            }
            s42[316] = 0u;
            fn_01e0f07c(type2, &st, 1u);
            return;
        }
        case 31u:
            cfg[294] = (frame[4] != 0u) ? 1u : 0u;
            cfg[295] = frame[5];
            cfg[296] = frame[6];
            cfg[297] = frame[7];
            cfg[298] = frame[8];
            fn_01e0f07c(type2, &st, 1u);
            fn_01e0e27e();
            return;
        case 32u: {
            *(uint16_t *)(void *)(cfg + 284u) = frame[5];
            uint32_t w = *(uint32_t *)(void *)(cfg + 56u);
            w = (frame[4] != 0u) ? (w | 8192u) : (w & ~8192u);
            *(uint32_t *)(void *)(cfg + 56u) = w;
            fn_01e0f07c(type2, &st, 1u);
            fn_01e0e27e();
            return;
        }
        case 38u:
            fn_01e0f07c(type2, &st, 1u);
            return;
        case 52u:
            if (pay_len < 6u) {
                st = 1u;
            } else {
                fn_01e41a7c(pay);
                st = 0u;
            }
            fn_01e0f07c(type2, &st, 1u);
            fn_01e00e44(200u);
            fn_01e09e52();
            return;
        case 80u:
            s42[316] = 1u;
            st = 0u;
            fn_01e0f07c(type2, &st, 1u);
            return;
        default:
            st = 252u;
            fn_01e0f07c(type2, &st, 1u);
            return;
        }
    }

    /* ========================= CMD 0x02: GET ========================= */
    case 2u: {
        uint8_t st = 0u;
        switch (sub) {
        case 0u:
            /* Carved CFW leaf in src/ycbt/deviceinfo.c (CONFIG_TK5_FW_*). */
            fn_01e10cea(frame, s42, p0b);
            return;
        case 1u: {
            if (frame[4] != 71u || frame[5] != 70u) {
                st = 254u;
                fn_01e0f07c(type2, &st, 1u);
                return;
            }
            uint32_t rep_w[15];
            uint8_t *rep = (uint8_t *)(void *)rep_w;
            rom_memset(rep, 0, 60u);
            rep[0]  = 249u;
            rep[1]  = 11u;
            rep[3]  = 0u;
            rep[6]  = 12u;
            rep[7]  = 216u;
            rep[8]  = 16u;
            rep[9]  = (uint8_t)((rep[9] & 192u) | 20u);
            rep[10] = (uint8_t)((rep[10] & 248u) | 1u);
            rep[11] = 178u;
            rep[15] = (uint8_t)((rep[15] & 176u) | 15u);
            rep[16] = (uint8_t)(rep[16] & 15u);
            rep[23] = (uint8_t)(rep[23] | 5u);
            rep[17] = (uint8_t)((rep[17] & 232u) | 20u);
            rep[14] = (uint8_t)(rep[14] | 64u);
            rep[18] = (uint8_t)(rep[18] | 80u);
            rep[22] = (uint8_t)((rep[22] & 31u) | 96u);
            uint16_t mtu = *(uint16_t *)(void *)(s42 + 92u);
            rep[12] = (uint8_t)mtu;
            rep[13] = (uint8_t)(mtu >> 8);
            fn_01e0f07c(type2, rep, 60u);
            return;
        }
        case 2u: {
            if (frame[4] != 71u || frame[5] != 77u) {
                st = 254u;
                fn_01e0f07c(type2, &st, 1u);
                return;
            }
            uint8_t mac[6];
            fn_01e0c5dc(mac);
            fn_01e0f07c(type2, mac, 6u);
            return;
        }
        case 3u: {
            if (frame[4] != 71u || frame[5] != 80u) {
                st = 254u;
                fn_01e0f07c(type2, &st, 1u);
                return;
            }
            uint32_t name_w[8];
            char *name = (char *)(void *)name_w;
            rom_memset(name, 0, 32u);
            rom_strcpy(name, ro_01e376fd);
            uint16_t sl = (uint16_t)(rom_strlen(name) + 1u);
            fn_01e0f07c(type2, (const uint8_t *)name, sl);
            return;
        }
        case 8u:
            fn_01e102f4();
            return;
        case 11u:
        case 31u:
            return;
        case 12u: {
            uint8_t rep[14];
            rom_memset(rep, 0, 14u);
            uint32_t steps = *(uint32_t *)(void *)(p25 + 552u);
            rep[0] = (uint8_t)steps;
            rep[1] = (uint8_t)(steps >> 8);
            rep[2] = (uint8_t)(steps >> 16);
            uint32_t cal = fn_01e05ae4();
            rep[3] = (uint8_t)cal;
            rep[4] = (uint8_t)(cal >> 8);
            uint32_t dist = fn_01e2bd22(*(uint32_t *)(void *)(p25 + 640u));
            rep[5] = (uint8_t)dist;
            rep[6] = (uint8_t)(dist >> 8);
            fn_01e0f07c(type2, rep, 14u);
            return;
        }
        case 15u: {
            uint8_t rep[4] = { 1u, 2u, 3u, 4u };
            fn_01e0f07c(type2, rep, 4u);
            return;
        }
        case 16u:
        case 17u:
        case 18u:
        case 19u:
            fn_01e0f07c(type2, &st, 1u);
            return;
        case 27u:
            st = 4u;
            fn_01e0f07c(type2, &st, 1u);
            return;
        case 37u: {
            uint8_t rep[38];
            rom_memset(rep, 0, 38u);
            if (s38[316] != 0u) {
                rom_memcpy(rep, g_ram_29b0, 38u);
            }
            fn_01e0f07c(type2, rep, 38u);
            return;
        }
        default:
            st = 252u;
            fn_01e0f07c(type2, &st, 1u);
            return;
        }
    }

    /* ========================= CMD 0x03: CTRL ========================= */
    case 3u: {
        uint8_t st = 0u;
        switch (sub) {
        case 3u: {
            uint8_t sbp = frame[4];
            uint8_t dbp = frame[5];
            if ((uint8_t)(sbp - 60u) > 190u || (uint8_t)(dbp - 40u) > 110u) {
                st = 1u;
            } else {
                fn_01e105b0(sbp, dbp);
                fn_01e0e674();
            }
            fn_01e0f07c(type2, &st, 1u);
            return;
        }
        case 9u: {
            uint8_t kind = frame[5];
            if (kind > 5u || fn_01e0f536() != 0u) {
                st = 1u;
                fn_01e0f07c(type2, &st, 1u);
                return;
            }
            uint16_t mask = *(uint16_t *)(void *)(s42 + 260u);
            switch (kind) {
            case 0u:
                if (frame[4] != 0u) {
                    *(uint16_t *)(void *)(s42 + 260u) = (uint16_t)(mask | 1u);
                    s42[262] = frame[6];
                    *(uint32_t *)(void *)(s42 + 256u) = 0xffffffffu;
                } else {
                    *(uint16_t *)(void *)(s42 + 260u) = (uint16_t)(mask & ~1u);
                    s42[262] = 0u;
                }
                break;
            case 1u:
                if (frame[4] != 0u) {
                    *(uint16_t *)(void *)(s42 + 260u) = (uint16_t)(mask | 2u);
                    s42[263] = frame[6];
                } else {
                    *(uint16_t *)(void *)(s42 + 260u) = (uint16_t)(mask & ~2u);
                    s42[263] = 0u;
                }
                break;
            case 2u:
                if (frame[4] != 0u) {
                    *(uint16_t *)(void *)(s42 + 260u) = (uint16_t)(mask | 4u);
                    s42[264] = frame[6];
                } else {
                    *(uint16_t *)(void *)(s42 + 260u) = (uint16_t)(mask & ~4u);
                    s42[264] = 0u;
                }
                break;
            case 3u:
                if (frame[4] != 0u) {
                    *(uint16_t *)(void *)(s42 + 260u) = (uint16_t)(mask | 8u);
                    s42[265] = frame[6];
                } else {
                    *(uint16_t *)(void *)(s42 + 260u) = (uint16_t)(mask & ~8u);
                    s42[265] = 0u;
                }
                break;
            default:
                break;
            }
            fn_01e0e774();
            fn_01e0f07c(type2, &st, 1u);
            return;
        }
        case 10u: {
            uint8_t sel = frame[4];
            uint32_t fval = 0u;
            if (sel == 2u) {
                fval = *(uint32_t *)(void *)(s3e + 248u);
            } else if (sel == 1u) {
                fval = 1132068864u; /* 250.0f */
            } else if (sel == 0u) {
                fval = *(uint32_t *)(void *)(p0b + 24u);
            }
            uint32_t scaled = fn_01e2bd22(fn_01e2b95c(fval, 1120403456u)); /* *100 */
            uint8_t rep[5];
            rep[0] = (uint8_t)scaled;
            rep[1] = (uint8_t)(scaled >> 8);
            rep[2] = (uint8_t)(scaled >> 16);
            rep[3] = (uint8_t)(scaled >> 24);
            rep[4] = sel;
            fn_01e0f07c(type2, rep, 5u);
            return;
        }
        case 11u: {
            uint8_t sel = frame[5];
            if (sel >= 5u) {
                st = 1u;
                fn_01e0f07c(type2, &st, 1u);
                return;
            }
            switch (sel) {
            case 0u:
                s42[269] = (frame[4] != 0u) ? 1u : 0u;
                break;
            case 1u:
                s42[270] = (frame[4] != 0u) ? 1u : 0u;
                break;
            case 2u:
                s42[290] = (frame[4] != 0u) ? 1u : 0u;
                if (frame[4] != 0u) {
                    uint8_t *ring = p25 + 512u;
                    fn_01e0cbea(ring, p25);
                    ring[24] = 1u;
                    ring[22] = (frame[4] == 1u) ? 0u : 1u;
                    ring[23] = 0u;
                    void *buf = fn_01e32b3a(200u);
                    *(void **)(void *)(ring + 16u) = buf;
                    *(uint16_t *)(void *)(ring + 20u) =
                        (uint16_t)(*(uint16_t *)(void *)(s42 + 92u) - 6u);
                    if (buf == NULL) {
                        fn_01e042ba();
                    }
                } else {
                    void *buf = *(void **)(void *)(p25 + 528u);
                    if (buf != NULL && p25[536] != 0u) {
                        fn_01e32b90(buf);
                        *(void **)(void *)(p25 + 528u) = NULL;
                    }
                    *(uint32_t *)(void *)(p25 + 516u) =
                        *(uint32_t *)(void *)(p25 + 520u);
                    p25[534] = 0u;
                    p25[536] = 0u;
                    fn_01e1052c(1120403456u); /* 100.0f */
                }
                break;
            case 4u:
                s42[271] = (frame[4] != 0u) ? 1u : 0u;
                if (frame[4] != 0u) {
                    uint8_t *base = g_ram_306c;
                    uint8_t *ring = base + 512u;
                    fn_01e0cbea(ring, base);
                    ring[22] = 1u;
                    ring[20] = (frame[4] == 1u) ? 0u : 1u;
                    ring[21] = 0u;
                    void *buf = fn_01e32b3a(200u);
                    *(void **)(void *)(ring + 16u) = buf;
                    *(uint32_t *)(void *)(ring + 24u) =
                        (uint32_t)(uint16_t)(*(uint16_t *)(void *)(s42 + 92u) - 9u);
                    if (buf == NULL) {
                        fn_0200587e();
                    }
                    uint32_t mcfg_w[4];
                    rom_memset(mcfg_w, 0, 16u);
                    mcfg_w[1] = 32768u;
                    fn_01e057ee(mcfg_w);
                    fn_01e0e5ee(fn_01e11d62, 1000u);
                } else {
                    fn_01e10542();
                    fn_01e0591a();
                    fn_01e0b20c();
                }
                break;
            default:
                break;
            }
            fn_01e0f07c(type2, &st, 1u);
            return;
        }
        case 12u: {
            if (frame[5] > 37u || fn_01e09590() != 0u) {
                st = 1u;
            }
            fn_01e0f07c(type2, &st, 1u);
            if (st != 0u) {
                return;
            }
            uint8_t *s3a = g_ram_3ab0;
            switch (pay[0]) {
            case 0u:
                if (fn_01e0f536() == 0u) {
                    return;
                }
                if (fn_01e05d82() != 0u) {
                    *(uint16_t *)(void *)(s42 + 260u) &= (uint16_t)~2u;
                    s42[263] = 0u;
                }
                fn_01e0f61e();
                fn_01e0f582(0u);
                return;
            case 1u:
                if (pay[1] > 37u) {
                    return;
                }
                fn_01e0f582(0u);
                fn_01e0f61e();
                fn_01e10482(pay[1]);
                fn_01e0f582(1u);
                return;
            case 2u: {
                if (fn_01e0f536() == 0u || s3a[372] != 0u) {
                    return;
                }
                fn_01e00e0a(*(uint32_t *)(void *)(s42 + 236u));
                uint8_t sp_type = pay[1];
                uint8_t *w = s3a + 372u;
                *(uint32_t *)(void *)(w + 36u) = fn_01e05ae4();
                *(int32_t *)(void *)(w + 40u) =
                    fn_01e2b57c(*(uint32_t *)(void *)(p25 + 640u));
                *(uint32_t *)(void *)(w + 32u) =
                    *(uint32_t *)(void *)(p25 + 552u);
                w[0] = 1u;
                (void)fn_01e04076();
                fn_01e0591a();
                if (fn_01e0f536() != 0u) {
                    fn_01e0f5b0(2u, sp_type);
                }
                uint32_t tid = *(uint32_t *)(void *)(s38 + 424u);
                if (tid != 0u) {
                    fn_01e32590((uint16_t)tid);
                    *(uint32_t *)(void *)(s38 + 424u) = 0u;
                }
                return;
            }
            case 3u: {
                if (fn_01e0f536() == 0u || s3a[372] == 0u) {
                    return;
                }
                fn_01e06ed0(*(uint32_t *)(void *)(s42 + 236u));
                uint8_t sp_type = pay[1];
                uint8_t *w = s3a + 372u;
                *(uint32_t *)(void *)(w + 48u) = fn_01e05ae4();
                *(int32_t *)(void *)(w + 52u) =
                    fn_01e2b57c(*(uint32_t *)(void *)(p25 + 640u));
                *(uint32_t *)(void *)(w + 44u) =
                    *(uint32_t *)(void *)(p25 + 552u);
                w[0] = 0u;
                if (fn_01e0f536() != 0u) {
                    fn_01e0f5b0(3u, sp_type);
                }
                fn_01e10482(*(uint32_t *)(void *)(s3a + 376u));
                return;
            }
            default:
                return;
            }
        }
        case 14u:
            (void)fn_01e09590();
            if (frame[4] == 1u && fn_01e09590() == 0u) {
                fn_01e1056a();
            } else if (frame[4] == 0u && fn_01e0ed6e() != 0u) {
                fn_01e0ed46();
            } else {
                st = 1u;
            }
            fn_01e0f07c(type2, &st, 1u);
            return;
        case 22u:
            switch (frame[4]) {
            case 1u:
                s38[452] = 1u;
                fn_01e1058c();
                break;
            case 2u:
                s38[452] = 1u;
                fn_01e10598();
                break;
            case 3u:
                s38[452] = 1u;
                fn_01e105a4();
                break;
            case 4u:
                st = 252u;
                break;
            default:
                break;
            }
            fn_01e0f07c(type2, &st, 1u);
            return;
        case 42u:
            st = 0u;
            fn_01e0f07c(type2, &st, 1u);
            return;
        case 47u:
            st = (uint8_t)(fn_01e0e7c2(frame[5], frame[4]) ^ 1u);
            fn_01e0f07c(type2, &st, 1u);
            return;
        case 61u:
            fn_01e0f07c(type2, &st, 1u);
            fn_01e108c4();
            return;
        case 248u: {
            uint8_t sel = frame[4];
            if (sel == 2u) {
                uint32_t v = fn_01e2b3c2(
                    fn_01e2bd84(fn_01e1024c(frame + 5u)), 1120403456u);
                fn_01e1052c(v);
                sel = frame[4];
            } else if (sel == 0u) {
                *(uint32_t *)(void *)(p0b + 24u) = fn_01e2b3c2(
                    fn_01e2bd84(fn_01e1024c(frame + 5u)), 1120403456u);
            }
            uint8_t rep[2] = { 0u, sel };
            fn_01e0f07c(type2, rep, 2u);
            return;
        }
        case 249u: {
            uint8_t tmp[16];
            rom_memcpy(tmp, pay, 16u);
            uint8_t *dst = p0b + 56u;
            rom_memcpy(dst + 56u, tmp, 16u);
            dst[2] = tmp[5];
            dst[1] = tmp[6];
            dst[0] = tmp[7];
            dst[5] = tmp[2];
            dst[4] = tmp[3];
            dst[3] = tmp[4];
            uint8_t rep[17];
            rep[0] = 0u;
            rom_memcpy(rep + 1u, tmp, 16u);
            fn_01e0f07c(type2, rep, 17u);
            return;
        }
        case 250u:
            st = (rom_strcmp(*(const char *const *)(void *)(s3e + 216u),
                             ro_01e36a28) == 0)
                     ? 3u
                     : 1u;
            fn_01e0f07c(type2, &st, 1u);
            return;
        case 251u:
            fn_01e0f07c(type2, frame + 5u, 1u);
            return;
        default:
            st = 252u;
            fn_01e0f07c(type2, &st, 1u);
            return;
        }
    }

    /* ========================= CMD 0x05: HISTORY ========================= */
    case 5u: {
        uint8_t st = 0u;
        uint8_t zero2[2] = { 0u, 0u };
        if ((uint32_t)(sub - 1u) < 9u || sub == 45u || sub == 51u) {
            fn_01e108ee();
            uint32_t max_pay = (uint16_t)(*(uint16_t *)(void *)(s42 + 92u) - 6u);
            switch (sub) {
            case 1u:
            case 3u:
            case 5u:
            case 7u:
                fn_01e0f07c(type2, zero2, 2u);
                return;
            case 2u: {
                if (frame[4] == 0u) return;
                fn_01e044b0(4u);
                uint32_t rd = *(uint32_t *)(void *)(cfg + 1348u);
                uint32_t wr = *(uint32_t *)(void *)(cfg + 1344u);
                if (wr <= rd || s42[233] != 0u) {
                    fn_01e0f07c(type2, zero2, 2u);
                    return;
                }
                uint32_t cnt = wr - rd;
                uint32_t bytes = *(uint32_t *)(void *)(cfg + 1336u) -
                                 *(uint32_t *)(void *)(cfg + 1340u);
                uint32_t rep_w[3];
                uint8_t *rep = (uint8_t *)(void *)rep_w;
                rep[0] = (uint8_t)cnt;
                rep[1] = (uint8_t)(cnt >> 8);
                fn_01e0f898((max_pay + bytes - 1u) / max_pay, rep + 2u);
                fn_01e0f898(bytes, rep + 6u);
                fn_01e0f07c(type2, rep, 10u);
                fn_01e1095e(0u);
                return;
            }
            case 4u: {
                if (frame[4] == 0u) return;
                fn_01e048f4();
                uint32_t wr_cnt = *(uint32_t *)(void *)(cfg + 1384u);
                uint32_t rd_cnt = *(uint32_t *)(void *)(cfg + 1388u);
#if defined(CONFIG_TK5_MIDSLEEP_USERLOG) && CONFIG_TK5_MIDSLEEP_USERLOG
                tk5_midsleep_userlog_wrap(ro_01e37701, wr_cnt, rd_cnt);
#else
                fn_01e041a0(ro_01e37701, wr_cnt, rd_cnt);
#endif
                wr_cnt = *(uint32_t *)(void *)(cfg + 1384u);
                rd_cnt = *(uint32_t *)(void *)(cfg + 1388u);
                if (wr_cnt <= rd_cnt || s42[233] != 0u) {
                    fn_01e0f07c(type2, zero2, 2u);
                    return;
                }
                uint32_t cnt = wr_cnt - rd_cnt;
                uint32_t bytes = *(uint32_t *)(void *)(cfg + 1376u) -
                                 *(uint32_t *)(void *)(cfg + 1380u);
                uint32_t npkt = (max_pay + bytes - 1u) / max_pay;
                uint32_t rep_w[3];
                uint8_t *rep = (uint8_t *)(void *)rep_w;
                rep[0] = (uint8_t)cnt;
                rep[1] = (uint8_t)(cnt >> 8);
                fn_01e0f898(npkt, rep + 2u);
                fn_01e0f898(bytes, rep + 6u);
                fn_01e0f07c(type2, rep, 10u);
                uint32_t cnt2 = *(uint32_t *)(void *)(cfg + 1384u) -
                                *(uint32_t *)(void *)(cfg + 1388u);
                fn_01e041a0(ro_01e3771e, bytes, cnt2, npkt);
                fn_01e1095e(1u);
                return;
            }
            case 6u: {
                if (frame[4] == 0u) return;
                fn_01e044b0(1u);
                uint32_t rd = *(uint32_t *)(void *)(cfg + 1308u);
                uint32_t wr = *(uint32_t *)(void *)(cfg + 1304u);
                if (wr <= rd || s42[233] != 0u) {
                    fn_01e0f07c(type2, zero2, 2u);
                    return;
                }
                uint32_t cnt = wr - rd;
                uint32_t rep_w[3];
                uint8_t *rep = (uint8_t *)(void *)rep_w;
                rep[0] = (uint8_t)cnt;
                rep[1] = (uint8_t)(cnt >> 8);
                fn_01e0f898((max_pay + cnt * 6u - 1u) / max_pay, rep + 2u);
                fn_01e0f898(cnt * 6u, rep + 6u);
                fn_01e1095e(2u);
                fn_01e0f07c(type2, rep, 10u);
                return;
            }
            case 8u: {
                if (frame[4] == 0u) return;
                fn_01e044b0(2u);
                uint32_t rd = *(uint32_t *)(void *)(cfg + 1328u);
                uint32_t wr = *(uint32_t *)(void *)(cfg + 1324u);
                if (wr <= rd || s42[233] != 0u) {
                    fn_01e0f07c(type2, zero2, 2u);
                    return;
                }
                uint32_t cnt = wr - rd;
                uint32_t bytes = cnt << 3;
                uint32_t rep_w[3];
                uint8_t *rep = (uint8_t *)(void *)rep_w;
                rep[0] = (uint8_t)cnt;
                rep[1] = (uint8_t)(cnt >> 8);
                fn_01e0f898((max_pay + bytes - 1u) / max_pay, rep + 2u);
                fn_01e0f898(bytes, rep + 6u);
                fn_01e1095e(3u);
                fn_01e0f07c(type2, rep, 10u);
                return;
            }
            case 9u: {
                if (frame[4] == 0u) return;
                fn_01e044b0(3u);
                uint32_t rd = *(uint32_t *)(void *)(cfg + 1456u);
                uint32_t wr = *(uint32_t *)(void *)(cfg + 1452u);
                if (wr <= rd || s42[233] != 0u) {
                    fn_01e0f07c(type2, zero2, 2u);
                    return;
                }
                uint32_t cnt = wr - rd;
                uint32_t rep_w[3];
                uint8_t *rep = (uint8_t *)(void *)rep_w;
                rep[0] = (uint8_t)cnt;
                rep[1] = (uint8_t)(cnt >> 8);
                fn_01e0f898((max_pay + cnt * 20u - 1u) / max_pay, rep + 2u);
                fn_01e0f898(cnt * 20u, rep + 6u);
                fn_01e1095e(21u);
                fn_01e0f07c(type2, rep, 10u);
                return;
            }
            case 45u:
                if (frame[4] != 0u) {
                    fn_01e0f07c(type2, zero2, 2u);
                }
                return;
            case 51u: {
                if (frame[4] == 0u) return;
                fn_01e044b0(8u);
                uint32_t rd = *(uint32_t *)(void *)(cfg + 1672u);
                uint32_t wr = *(uint32_t *)(void *)(cfg + 1668u);
                if (wr <= rd || s42[233] != 0u) {
                    fn_01e0f07c(type2, zero2, 2u);
                    return;
                }
                uint32_t cnt = wr - rd;
                uint32_t rep_w[3];
                uint8_t *rep = (uint8_t *)(void *)rep_w;
                rep[0] = (uint8_t)cnt;
                rep[1] = (uint8_t)(cnt >> 8);
                fn_01e0f898((max_pay + cnt * 28u - 1u) / max_pay, rep + 2u);
                fn_01e0f898(cnt * 28u, rep + 6u);
                fn_01e1095e(24u);
                fn_01e0f07c(type2, rep, 10u);
                return;
            }
            default:
                return;
            }
        }

        switch (sub) {
        case 0u:
            fn_01e0f07c(type2, &st, 1u);
            if (pay[0] == 0u) {
                fn_01e1094a();
                fn_01e10908(5000u);
            } else {
                fn_01e108ee();
                fn_01e10908(10000u);
            }
            return;
        case 64u:
            if (frame[4] > 2u) {
                st = 1u;
            } else {
                cfg[1607] = 1u;
                if (frame[4] == 2u) {
                    uint32_t wr = *(uint32_t *)(void *)(cfg + 1344u);
                    if (wr > *(uint32_t *)(void *)(cfg + 1348u)) {
                        *(uint32_t *)(void *)(cfg + 1348u) = wr;
                        *(uint32_t *)(void *)(cfg + 1340u) =
                            *(uint32_t *)(void *)(cfg + 1336u);
                        fn_01e0480e();
                        fn_01e041a0(ro_01e3711d);
                    }
                }
                cfg[1607] = 0u;
                st = 0u;
            }
            fn_01e0f07c(type2, &st, 1u);
            return;
        case 65u:
            if (frame[4] > 2u) {
                st = 1u;
            } else {
                fn_01e041a0(ro_01e37741);
                *(uint32_t *)(void *)(cfg + 1388u) =
                    *(uint32_t *)(void *)(cfg + 1384u);
                *(uint32_t *)(void *)(cfg + 1380u) =
                    *(uint32_t *)(void *)(cfg + 1376u);
                fn_01e04836(5u);
                st = 0u;
            }
            fn_01e0f07c(type2, &st, 1u);
            return;
        case 66u:
            if (frame[4] > 2u) {
                st = 1u;
            } else {
                cfg[1607] = 1u;
                if (frame[4] == 2u) {
                    uint32_t wr = *(uint32_t *)(void *)(cfg + 1304u);
                    if (wr > *(uint32_t *)(void *)(cfg + 1308u)) {
                        *(uint32_t *)(void *)(cfg + 1308u) = wr;
                        *(uint32_t *)(void *)(cfg + 1300u) =
                            *(uint32_t *)(void *)(cfg + 1296u);
                        fn_01e0477a();
                    }
                }
                cfg[1607] = 0u;
                st = 0u;
            }
            fn_01e0f07c(type2, &st, 1u);
            return;
        case 67u:
            if (frame[4] > 2u) {
                st = 1u;
            } else {
                cfg[1607] = 1u;
                if (frame[4] == 2u) {
                    uint32_t wr = *(uint32_t *)(void *)(cfg + 1324u);
                    if (wr > *(uint32_t *)(void *)(cfg + 1328u)) {
                        *(uint32_t *)(void *)(cfg + 1328u) = wr;
                        *(uint32_t *)(void *)(cfg + 1320u) =
                            *(uint32_t *)(void *)(cfg + 1316u);
                        fn_01e0478e();
                        fn_01e041a0(ro_01e36ef7);
                    }
                }
                cfg[1607] = 0u;
                st = 0u;
            }
            fn_01e0f07c(type2, &st, 1u);
            fn_01e1094a();
            fn_01e10908(5000u);
            return;
        case 68u:
            if (frame[4] > 2u) {
                st = 1u;
            } else {
                uint32_t wr = *(uint32_t *)(void *)(cfg + 1452u);
                if (wr > *(uint32_t *)(void *)(cfg + 1456u)) {
                    *(uint32_t *)(void *)(cfg + 1456u) = wr;
                }
                fn_01e047a2();
                st = 0u;
            }
            fn_01e0f07c(type2, &st, 1u);
            fn_01e1094a();
            fn_01e10908(5000u);
            return;
        case 75u:
            if (frame[4] >= 4u) {
                st = 1u;
            }
            fn_01e0f07c(type2, &st, 1u);
            fn_01e1094a();
            fn_01e10908(5000u);
            return;
        case 78u:
            if (frame[4] <= 2u) {
                cfg[1607] = 1u;
                if (frame[4] == 2u) {
                    uint32_t wr = *(uint32_t *)(void *)(cfg + 1668u);
                    if (wr > *(uint32_t *)(void *)(cfg + 1672u)) {
                        *(uint32_t *)(void *)(cfg + 1672u) = wr;
                        *(uint32_t *)(void *)(cfg + 1664u) =
                            *(uint32_t *)(void *)(cfg + 1660u);
                        fn_01e04822();
                    }
                }
                cfg[1607] = 0u;
                st = 0u;
            } else if (frame[4] == 3u) {
                fn_01e0ab1a();
            } else {
                st = 1u;
            }
            fn_01e0f07c(type2, &st, 1u);
            return;
        case 128u:
            if (frame[4] >= 2u) {
                fn_01e1095e(*(uint32_t *)(void *)(s42 + 228u));
            }
            return;
        default:
            st = 252u;
            fn_01e0f07c(type2, &st, 1u);
            return;
        }
    }

    /* ========================= CMD 0x0C: SELF-TEST ========================= */
    case 12u: {
        uint8_t st = 252u;
        if (sub == 0u && frame[4] == 0u &&
            ((uint16_t)frame[5] | ((uint16_t)frame[6] << 8)) == 0u) {
            *(uint32_t *)(void *)(s38 + 312u) = 0u;
            fn_01e0f01c(0u);
            fn_01e05e40();
            return;
        }
        fn_01e0f07c(type2, &st, 1u);
        return;
    }

    default: {
        uint8_t st = 251u;
        fn_01e0f07c(type2, &st, 1u);
        return;
    }
    }
}

/* --------------------------------------------------------------------------
 * fn_01e11d1a (+ C39 fn_01e11d20, fn_01e11d42) / fn_01e11d4e / fn_01e11d62
 * -------------------------------------------------------------------------- */
void fn_01e11d1a(uint32_t err)
{
    if (err != 0u) {
        return;
    }
    uint8_t *s42 = g_ram_4240;
    if (s42[232] != 0u) {
        *(uint16_t *)(void *)(s42 + 232u) = 256u;
        fn_01e0fa8e();
        fn_01e10908(5000u);
        return;
    }
    if (s42[310] != 0u) {
        fn_01e102f4();
    }
}

void fn_01e11d20(void) {}
void fn_01e11d42(void) {}

void fn_01e11d4e(uint32_t err)
{
    fn_01e10908(5000u);
    if (err == 0u) {
        fn_01e101e2();
    }
}

void fn_01e11d62(void)
{
    uint32_t st_w[13];
    fn_01e0678a(st_w);
    if (fn_01e03e6c() == 5u) {
        st_w[0] = 5u;
    } else if (st_w[0] != 5u) {
        return;
    }

    fn_01e10542();
    fn_01e0591a();
    fn_01e0b20c();
    if (fn_01e092e4() != 0u) {
        uint8_t *pkt = (uint8_t *)fn_01e32b3a(20u);
        pkt[0] = 3u;
        pkt[1] = 20u;
        pkt[2] = 20u;
        pkt[3] = 0u;
        pkt[4] = 0u;
        pkt[5] = 1u;
        fn_01e09324(pkt, 20u);
        fn_01e093d4(pkt, 20u);
    }
}

/* --------------------------------------------------------------------------
 * fn_01e11dc2 / fn_01e11dd8
 * -------------------------------------------------------------------------- */
uint32_t fn_01e11dc2(void)
{
    return fn_01e00e50(77u);
}

void fn_01e11dd8(void)
{
    uint8_t *s38 = g_ram_38b0;
    uint32_t tid = *(uint32_t *)(void *)(s38 + 456u);
    if (tid != 0u) {
        fn_01e325a0((uint16_t)tid);
        *(uint32_t *)(void *)(s38 + 456u) = 0u;
    }
    fn_0200587e();
}

/* --------------------------------------------------------------------------
 * USB DP/DM & GPIO port high-Z / pull-disable quiesce helpers
 * -------------------------------------------------------------------------- */
void fn_01e11e24(uint32_t pin, uint32_t val)
{
    volatile uint32_t *usb = (volatile uint32_t *)(uintptr_t)0x001e5400u;
    if (pin >= 2u) {
        volatile uint32_t *c = (volatile uint32_t *)(uintptr_t)0x001e5a00u;
        *c &= ~1u;
        usb[9] |= 20480u;
        uint32_t bit = 1u << pin;
        usb[9] = (val != 0u) ? (usb[9] | bit) : (usb[9] & ~bit);
    } else {
        volatile uint32_t *c = (volatile uint32_t *)(uintptr_t)0x001e1800u;
        *c &= ~1u;
        usb[0] |= 20480u;
        uint32_t bit = 1u << (pin + 2u);
        usb[0] = (val != 0u) ? (usb[0] | bit) : (usb[0] & ~bit);
    }
}

void fn_01e11e7e(uint32_t port, uint32_t n, uint32_t mask)
{
    if (port >= 49u) {
        for (uint32_t i = 0u; i < n; i++) {
            fn_01e11e24(i + 49u, ((1u << i) & mask) ? 1u : 0u);
        }
        return;
    }
    volatile uint32_t *reg = ro_01e39b08[(port >> 4) & 0x0fffffffu];
    if (reg != NULL) {
        reg[2] |= mask;
    }
}

void fn_01e11ec8(uint32_t pin, uint32_t val)
{
    volatile uint32_t *usb = (volatile uint32_t *)(uintptr_t)0x001e5400u;
    if (pin >= 2u) {
        uint32_t bit = 1u << (pin + 2u);
        usb[9] = (val != 0u) ? (usb[9] | bit) : (usb[9] & ~bit);
    } else {
        uint32_t bit = 1u << (pin + 4u);
        usb[0] = (val != 0u) ? (usb[0] | bit) : (usb[0] & ~bit);
    }
}

void fn_01e11f06(uint32_t port, uint32_t n, uint32_t mask)
{
    if (port >= 49u) {
        for (uint32_t i = 0u; i < n; i++) {
            fn_01e11ec8(i + 49u, ((1u << i) & mask) ? 1u : 0u);
        }
        return;
    }
    volatile uint32_t *reg = ro_01e39b08[(port >> 4) & 0x0fffffffu];
    if (reg != NULL) {
        reg[4] &= mask;
    }
}

void fn_01e11f50(uint32_t pin, uint32_t val)
{
    volatile uint32_t *usb = (volatile uint32_t *)(uintptr_t)0x001e5400u;
    if (pin >= 2u) {
        uint32_t bit = 1u << (pin + 4u);
        usb[9] = (val != 0u) ? (usb[9] | bit) : (usb[9] & ~bit);
    } else {
        uint32_t bit = 1u << (pin + 6u);
        usb[0] = (val != 0u) ? (usb[0] | bit) : (usb[0] & ~bit);
    }
}

void fn_01e11f8e(uint32_t port, uint32_t n, uint32_t mask)
{
    if (port >= 49u) {
        for (uint32_t i = 0u; i < n; i++) {
            fn_01e11f50(i + 49u, ((1u << i) & mask) ? 1u : 0u);
        }
        return;
    }
    volatile uint32_t *reg = ro_01e39b08[(port >> 4) & 0x0fffffffu];
    if (reg != NULL) {
        reg[5] &= mask;
    }
}

void fn_01e11fd8(uint32_t pin, uint32_t val)
{
    volatile uint32_t *usb = (volatile uint32_t *)(uintptr_t)0x001e5400u;
    if (pin >= 2u) {
        uint32_t bit = 1u << (pin + 6u);
        usb[9] = (val != 0u) ? (usb[9] | bit) : (usb[9] & ~bit);
    } else {
        uint32_t bit = 1u << (pin + 8u);
        usb[0] = (val != 0u) ? (usb[0] | bit) : (usb[0] & ~bit);
    }
}

void fn_01e12016(uint32_t port, uint32_t n, uint32_t mask)
{
    if (port >= 49u) {
        for (uint32_t i = 0u; i < n; i++) {
            fn_01e11fd8(i + 49u, ((1u << i) & mask) ? 1u : 0u);
        }
        return;
    }
    volatile uint32_t *reg = ro_01e39b08[(port >> 4) & 0x0fffffffu];
    if (reg != NULL) {
        reg[3] &= mask;
    }
}

void fn_01e12060(uint32_t pin, uint32_t val)
{
    volatile uint32_t *usb = (volatile uint32_t *)(uintptr_t)0x001e5400u;
    if (pin >= 2u) {
        uint32_t bit = 1u << (pin + 8u);
        usb[9] = (val != 0u) ? (usb[9] | bit) : (usb[9] & ~bit);
    } else {
        uint32_t bit = 1u << (pin + 10u);
        usb[0] = (val != 0u) ? (usb[0] | bit) : (usb[0] & ~bit);
    }
}

void fn_01e1209e(uint32_t port, uint32_t n, uint32_t mask)
{
    if (port >= 49u) {
        for (uint32_t i = 0u; i < n; i++) {
            fn_01e12060(i + 49u, ((1u << i) & mask) ? 1u : 0u);
        }
        return;
    }
    volatile uint32_t *reg = ro_01e39b08[(port >> 4) & 0x0fffffffu];
    if (reg != NULL) {
        reg[8] &= mask;
    }
}

/* --------------------------------------------------------------------------
 * fn_01e120e8 (+ C40 fn_01e12286) / fn_01e1229a / fn_01e122a6 / fn_01e122c4
 * -------------------------------------------------------------------------- */
void fn_01e120e8(void)
{
    uint16_t masks[4];
    masks[0] = ro_01e38c9c[0];
    masks[1] = ro_01e38c9c[1];
    masks[2] = ro_01e38c9c[2];
    masks[3] = 0u;

    if ((*(volatile uint8_t *)(uintptr_t)0x001a1892u & 8u) != 0u) {
        masks[1] = 1019u;
    }
    if ((*(volatile uint8_t *)(uintptr_t)0x001a1848u & 1u) != 0u) {
        uint8_t v = *(volatile uint8_t *)(uintptr_t)0x001a18c0u;
        if ((uint8_t)(v - 1u) <= 9u) {
            fn_01e11dfc(masks, (int32_t)(uint8_t)(v - 1u));
        } else if ((uint8_t)(v - 11u) <= 9u) {
            fn_01e11dfc(masks, (int32_t)(uint8_t)(v + 5u));
        } else if ((uint8_t)(v - 21u) <= 4u) {
            fn_01e11dfc(masks, (int32_t)(uint8_t)(v + 11u));
        } else if ((uint32_t)(v - 26u) <= 3u) {
            /* Absorbed C40 fn_01e12286 */
            masks[3] = 0u;
        }
    }

    uint32_t m0 = masks[0];
    uint32_t m1 = masks[1];

    fn_01e11e7e(0u, 9u, m0 & 0xfffffffcu);
    uint32_t inv0 = (~m0) | 0xffff0003u;
    fn_01e11f06(0u, 9u, inv0);
    fn_01e11f8e(0u, 9u, inv0);
    fn_01e12016(0u, 9u, inv0);
    fn_01e1209e(0u, 9u, inv0);

    fn_01e11e7e(16u, 10u, m1 & 0xffffffcfu);
    uint32_t inv1 = (~m1) | 0xffff0030u;
    fn_01e11f06(16u, 10u, inv1);
    fn_01e11f8e(16u, 10u, inv1);
    fn_01e12016(16u, 10u, inv1);
    fn_01e1209e(16u, 10u, inv1);

    volatile uint32_t *u0  = (volatile uint32_t *)(uintptr_t)0x001e1800u;
    volatile uint32_t *u1  = (volatile uint32_t *)(uintptr_t)0x001e5a00u;
    volatile uint32_t *usb = (volatile uint32_t *)(uintptr_t)0x001e5400u;

    *u0 &= ~1u;
    usb[0] |= 20480u;
    usb[0] &= ~16u;
    usb[0] &= ~64u;
    *u0 &= ~1u;
    usb[0] |= 20480u;
    usb[0] |= 4u;
    usb[0] &= ~256u;
    usb[0] &= ~1024u;
    usb[0] &= ~32u;
    usb[0] &= ~128u;
    *u0 &= ~1u;
    usb[0] |= 20480u;
    usb[0] |= 8u;
    usb[0] &= ~512u;
    usb[0] &= ~2048u;

    *u1 &= ~1u;
    usb[9] |= 20480u;
    usb[9] &= ~16u;
    usb[9] &= ~64u;
    *u1 &= ~1u;
    usb[9] |= 20480u;
    usb[9] |= 4u;
    usb[9] &= ~256u;
    usb[9] &= ~1024u;
    usb[9] &= ~32u;
    usb[9] &= ~128u;
    *u1 &= ~1u;
    usb[9] |= 20480u;
    usb[9] |= 8u;
    usb[9] &= ~512u;
    usb[9] &= ~2048u;
}

void fn_01e12286(void) {}

void fn_01e1229a(uint32_t skip)
{
    if (skip != 1u) {
        fn_01e120e8();
    }
}

void fn_01e122a6(const uint8_t *cfg4)
{
    volatile uint8_t *pmu = (volatile uint8_t *)(uintptr_t)0x001a1830u;
    pmu[0]  = (uint8_t)(pmu[0] | 64u);
    pmu[8]  = cfg4[0];
    pmu[9]  = cfg4[1];
    pmu[26] = cfg4[2];
    pmu[27] = cfg4[3];
}

void fn_01e122c4(void)
{
    uint8_t cfg4[4];
    cfg4[0] = (uint8_t)((*(volatile uint32_t *)(uintptr_t)0x001e5414u >> 14) & 4u);
    cfg4[1] = 0u;
    cfg4[2] = 0u;
    cfg4[3] = 0u;
    fn_01e122a6(cfg4);
    fn_01e05bec(4u);
    fn_01e05bec(5u);
    fn_01e05bec(6u);
    fn_01e120e8();
}

/* --------------------------------------------------------------------------
 * fn_01e12304 (+ C41 fn_01e1234a) / fn_01e1235e: wakeup IRQ & callback table
 * -------------------------------------------------------------------------- */
void fn_01e12304(uint32_t a0, uint32_t pin)
{
    (void)a0;
    uint8_t *s3c = g_ram_3cb0;
    if (pin - 55u < 2u) {
        if (s3c[202] != 0u && *(uint32_t *)(void *)(s3c + 204u) == 0u) {
            *(uint32_t *)(void *)(s3c + 204u) =
                fn_01e32430(fn_01e0066a, 2u, 1u);
        }
        return;
    }
    if (pin == 53u && s3c[202] != 0u) {
        fn_01e0085e();
        if (*(uint32_t *)(void *)(s3c + 208u) == 0u) {
            /* Absorbed C41 fn_01e1234a */
            *(uint32_t *)(void *)(s3c + 208u) =
                fn_01e32430(fn_01e00804, 2u, 1u);
        }
    }
}

void fn_01e1234a(void) {}

void fn_01e1235e(uint32_t idx, uint32_t arg1)
{
    if (idx <= 7u) {
        void (*cb)(uint32_t, uint32_t) =
            *(void (**)(uint32_t, uint32_t))(void *)(g_ram_3cb0 + 288u + (idx << 2));
        if (cb != NULL) {
            cb(idx, arg1);
        }
    }
}

#else /* TK5_HOST_TEST */
typedef int tk5_ycbt_rx_cmd_host_stub_t;
#endif /* !TK5_HOST_TEST */
