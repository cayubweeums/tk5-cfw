/*
 * TK5 OEM YCBT Advertising, BLE ATT/GATT Callbacks, Battery FSM, Alarm,
 * Bit-Banged I2C, BP Estimator, PPG Measure Events & Step/Sleep Logging.
 *
 * Dissolves all 56 unreplaced gates of Slice S06 in asm/reloc/10_text1_tu00.S
 * (lines 13104..17051, 0x01e06ea0..0x01e0917a) into native C with stock parity.
 *
 * Absorbed cross-gate shared-frame clusters (all tails verified zero external callers):
 *   C18: fn_01e073c2 + fn_01e0746c
 *   C19: fn_01e07bee + fn_01e07c02 + fn_01e07c46
 *   C20: fn_01e07fe0 + fn_01e08016
 *   C21: fn_01e081b2 + fn_01e08270
 *   C22: fn_01e08934 + fn_01e08950 + fn_01e08e5a
 *   C23: fn_01e090bc + fn_01e0917a
 *
 * Already-replaced gates in L13104..17051 (live in src/power/fuel_lut.c):
 *   fn_01e075ea, fn_01e07638, fn_01e07650, fn_01e07678, fn_01e0774a,
 *   fn_01e0779a, fn_01e079d8, fn_01e079f0, fn_01e07a3c, fn_01e07c58,
 *   fn_01e07c5c, fn_01e080a0, fn_01e080b0, fn_01e08106, fn_01e08124.
 */

#include <stddef.h>
#include <stdint.h>

#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

/* Stock rodata strings & tables (asm/reloc/20_rodata.S) */
extern const uint8_t ro_01e35e48[];
extern const uint8_t ro_01e35e5c[];
extern const uint8_t ro_01e35e60[];
extern const uint8_t ro_01e36447[];
extern const uint8_t ro_01e3648f[];
extern const uint8_t ro_01e36493[];
extern const uint8_t ro_01e36500[];
extern const uint8_t ro_01e36516[];
extern const uint8_t ro_01e36528[];
extern const uint8_t ro_01e3654f[];
extern const uint8_t ro_01e36604[];
extern const uint8_t ro_01e3661f[];
extern const uint8_t ro_01e378a8[];
extern const uint8_t ro_01e37988[];
extern const uint8_t ro_01e38268[];
extern const uint8_t ro_01e384e4[];
extern const uint8_t ro_01e3850c[];
extern const uint8_t ro_01e38513[];
extern const uint8_t ro_01e3851b[];
extern const uint8_t ro_01e38527[];
extern const uint8_t ro_01e3852e[];
extern const uint8_t ro_01e38534[];
extern const uint8_t ro_01e3853a[];
extern const uint8_t ro_01e38540[];
extern const uint8_t ro_01e391b0[];

/* External firmware / SDK callees */
extern void     fn_01e004c8(uint32_t level);
extern void     fn_01e00ce0(uint32_t conn_handle, uint32_t val, uint32_t flag);
extern void     fn_01e00e0a(void *t);
extern void     fn_01e00e9a(uint32_t mode);
extern void     fn_01e00eea(void);
extern void     fn_01e01040(uint32_t conn_handle, uint32_t val);
extern void     fn_01e01056(void);
extern uint32_t fn_01e014cc(uint32_t conn_handle);
extern void     fn_01e02e74(void);
extern void     fn_01e0346e(uint32_t enable);
extern uint32_t fn_01e0379a(uint32_t conn_handle, uint32_t att_handle);
extern void     fn_01e0379e(void *priv);
extern void     fn_01e0382c(void *priv);
extern void     fn_01e03842(void);
extern void     fn_01e03886(const char *fmt, ...);
extern void     fn_01e03a40(uint32_t en);
extern uint32_t fn_01e03a9e(const uint16_t *ymd);
extern void     fn_01e03c00(uint32_t cmd, void *arg);
extern uint32_t fn_01e03c56(const uint8_t *dt);
extern void     fn_01e03d44(uint8_t *out, uint32_t ts);
extern void     fn_01e03e54(uint8_t *out);
extern uint32_t fn_01e04076(void);
extern void     fn_01e0408e(void *fp);
extern void     fn_01e040ba(void *lock);
extern void     fn_01e04106(void *fp);
extern void     fn_01e0415a(void *lock);
extern void     fn_01e04164(uint32_t id, const void *buf, uint32_t len);
extern void     fn_01e041a0(const char *fmt, ...);
extern void     fn_01e042ba(void);
extern uint32_t fn_01e042d0(void);
extern uint32_t fn_01e0443a(void);
extern void     fn_01e0480e(void);
extern void     fn_01e04a14(void);
extern void     fn_01e04da0(void);
extern void     fn_01e04db2(uint32_t ts);
extern void     fn_01e04fb2(const uint32_t *evt);
extern void     fn_01e059b0(void *t);
extern void     fn_01e05af2(void);
extern void     fn_01e05d08(uint32_t flag);
extern void     fn_01e05d2c(uint32_t mode);
extern void     fn_01e0678a(void *out_state);
extern void     fn_01e06b0a(uint32_t code);
extern void     fn_01e06cc0(void);
extern void     fn_01e06d16(void);
extern uint32_t fn_01e06d28(void *dst, uint32_t idx);

/* Already-replaced S06 helpers in src/power/fuel_lut.c */
extern uint32_t fn_01e07638(void);
extern uint8_t  fn_01e0774a(void);
extern uint8_t  fn_01e0779a(void);
extern void     fn_01e079d8(uint16_t *ymd, uint32_t delta);
extern void     fn_01e07a3c(uint16_t *ymd, uint32_t mask);
extern uint32_t fn_01e08106(void);
extern uint32_t fn_01e08124(uint32_t n);

/* Soft-float, RNG & BLE/SDK helpers */
extern int32_t  fn_01e2a99e(void);
extern uint32_t fn_01e2ad0c(uint32_t a, uint32_t b);
extern int32_t  fn_01e2aff2(uint32_t a, uint32_t b);
extern int32_t  fn_01e2b032(uint32_t a, uint32_t b);
extern int32_t  fn_01e2b08e(uint32_t a, uint32_t b);
extern int32_t  fn_01e2b092(uint32_t a, uint32_t b);
extern uint32_t fn_01e2b3c2(uint32_t a, uint32_t b);
extern uint32_t fn_01e2b602(int32_t x);
extern uint32_t fn_01e2b95c(uint32_t a, uint32_t b);
extern uint32_t fn_01e2baa6(uint32_t a, uint32_t b);
extern uint32_t fn_01e2bd22(uint32_t f);
extern uint32_t fn_01e2bd84(uint32_t x);
extern uint32_t fn_01e2bfc4(const void *buf, uint32_t off);
extern int32_t  fn_01e2c338(uint32_t cmd, uint32_t argc, ...);
extern void     fn_01e2c8dc(uint32_t mtu);
extern void     fn_01e2c8fc(uint32_t flag);
extern void     fn_01e2c940(uint32_t conn_handle, uint32_t att_handle, uint32_t val);
extern uint32_t *fn_01e2ca9c(const void *buf, uint32_t off);
extern void     L_code_01e31b46(void);
extern void     fn_01e31b7c(uint32_t conn_handle);
extern void     fn_01e3225c(uint32_t id);
extern uint32_t fn_01e32430(void (*cb)(void), uint32_t period, uint32_t prio);
extern void     fn_01e32440(uint32_t id);
extern uint32_t fn_01e3253c(void *priv, void (*cb)(void *), uint32_t period);
extern void     fn_01e32590(uint32_t id);
extern uint32_t fn_01e32592(void *priv, void (*cb)(void *), uint32_t period);
extern void     fn_01e325a0(uint32_t id);
extern uint32_t fn_01e325a2(void (*cb)(void), uint32_t period, uint32_t prio);
extern void     fn_01e325b2(uint32_t id, uint32_t period);
extern void     fn_01e32622(uint32_t id, uint32_t period);
extern uint32_t fn_01e32676(void);
extern void    *fn_01e32b3a(uint32_t size);
extern void     fn_01e32b90(void *ptr);
extern uint32_t fn_01e343c0(void *fp, void *buf, uint32_t len);
extern int32_t  fn_01e343fe(void *fp, int32_t off, int32_t orig);
extern uint32_t fn_01e344d4(void *fp, const void *buf, uint32_t len);
extern int32_t  fn_01e35320(uint32_t item_id, const void *buf, uint32_t len);
extern void     fn_0200587e(void);
extern void     fn_020058a2(uint32_t us);

/* Forward declarations for mutual/later S06 callers */
void     fn_01e075b8(void *priv);
void     fn_01e077b6(void);
void     fn_01e07c80(void);
void     fn_01e07cd6(void);
uint32_t fn_01e07fe0(void **out, const void *name, uint32_t unused,
                     uint32_t period, uint32_t mode, void (*cb)(void));

/* =========================================================================
 * 1. fn_01e06ea0 (alias tk5_adv_slot_prep)
 * ========================================================================= */
int32_t fn_01e06ea0(void)
{
    uint8_t *slot = g_ram_42ac;
    uint32_t n0 = fn_01e06d28(slot, 0u);
    (void)fn_01e2c338(3u, 2u, n0, slot);
    slot += 31u;
    uint32_t n1 = fn_01e06d28(slot, 1u);
    return fn_01e2c338(4u, 2u, n1, slot);
}

int32_t tk5_adv_slot_prep(void) __attribute__((alias("fn_01e06ea0")));

/* =========================================================================
 * 2. fn_01e06ed0 — start soft-timer descriptor
 * ========================================================================= */
uint32_t fn_01e06ed0(uint8_t *t)
{
    if (t == NULL) {
        return 0u;
    }
    if (t[17] == 0u) {
        return 0u;
    }
    if (*(uint32_t *)(void *)(t + 8u) != 0u) {
        return 0u;
    }
    uint32_t period = *(uint32_t *)(void *)(t + 0u);
    void (*cb)(void) = *(void (**)(void))(void *)(t + 4u);
    uint32_t id;
    if (t[16] != 0u) {
        id = fn_01e32430(cb, period, 0u);
    } else {
        id = fn_01e325a2(cb, period, 0u);
    }
    *(uint32_t *)(void *)(t + 8u) = id;
    return 1u;
}

/* =========================================================================
 * 3. fn_01e06efc — reschedule soft-timer descriptor
 * ========================================================================= */
uint32_t fn_01e06efc(uint8_t *t, uint32_t period)
{
    if (t == NULL) {
        return 0u;
    }
    if (t[17] == 0u) {
        return 0u;
    }
    uint32_t id = *(uint32_t *)(void *)(t + 8u);
    uint8_t mode = t[16];
    if (id != 0u) {
        if (mode != 0u) {
            fn_01e325b2(id & 0xFFFFu, period);
            return 1u;
        }
        fn_01e32440(id & 0xFFFFu);
        void (*cb)(void) = *(void (**)(void))(void *)(t + 4u);
        *(uint32_t *)(void *)(t + 8u) = fn_01e325a2(cb, period, 0u);
        return 1u;
    }
    void (*cb)(void) = *(void (**)(void))(void *)(t + 4u);
    if (mode != 0u) {
        *(uint32_t *)(void *)(t + 8u) = fn_01e32430(cb, period, 0u);
    } else {
        *(uint32_t *)(void *)(t + 8u) = fn_01e325a2(cb, period, 0u);
    }
    return 1u;
}

/* =========================================================================
 * 4. fn_01e06f40 — configure & start fast advertising + timers
 * ========================================================================= */
void fn_01e06f40(void)
{
    (void)fn_01e06ea0();
    (void)fn_01e2c338(2u, 3u, 800u, 0u, 7u);
    fn_01e00e9a(1u);

    g_ram_4240[100] = 0u;
    g_ram_4240[104] = 0u;

    uint8_t *t0 = *(uint8_t **)(void *)(g_ram_4240 + 80u);
    if (t0 != NULL) {
        (void)fn_01e06efc(t0, 0xEA60u);
    } else {
        (void)fn_01e07fe0((void **)(void *)(g_ram_4240 + 80u), ro_01e36493, 0u,
                          0xEA60u, 0u, fn_01e07c80);
        (void)fn_01e06ed0(*(uint8_t **)(void *)(g_ram_4240 + 80u));
    }

    uint8_t *t1 = *(uint8_t **)(void *)(g_ram_38b0 + 220u);
    if (t1 != NULL) {
        (void)fn_01e06efc(t1, 0xEA60u);
    } else {
        (void)fn_01e07fe0((void **)(void *)(g_ram_38b0 + 220u), ro_01e3648f, 0u,
                          0xEA60u, 1u, fn_01e07cd6);
        (void)fn_01e06ed0(*(uint8_t **)(void *)(g_ram_38b0 + 220u));
    }
}

/* =========================================================================
 * 5. fn_01e06fe2 (alias tk5_pwr_i2c_pad_isolate)
 * ========================================================================= */
void fn_01e06fe2(void)
{
    volatile uint32_t *p = (volatile uint32_t *)(uintptr_t)1986568u;
    p[0] |= 128u;
    p[2] &= ~128u;
    p[3] &= ~128u;
    p[1] &= ~128u;
    p[0] |= 256u;
    p[2] &= ~256u;
    p[3] &= ~256u;
    p[1] &= ~256u;
}

void tk5_pwr_i2c_pad_isolate(void) __attribute__((alias("fn_01e06fe2")));

/* =========================================================================
 * 6. fn_01e07016 (alias tk5_pwr_i2c_rom_down)
 * ========================================================================= */
void fn_01e07016(void)
{
    if (g_ram_38b0[224] != 0u) {
        (void)rom_os_mutex_del(g_ram_4150, 0);
        fn_01e06fe2();
        g_ram_38b0[224] = 0u;
    }
}

void tk5_pwr_i2c_rom_down(void) __attribute__((alias("fn_01e07016")));

/* =========================================================================
 * 7. fn_01e0703c — system/BLE/key/power event handler
 * ========================================================================= */
uint32_t fn_01e0703c(uint32_t a0, const uint8_t *evt)
{
    (void)a0;
    uint16_t type = *(const uint16_t *)(const void *)(evt + 0u);

    if (type == 16u) {
        uint32_t tag = *(const uint32_t *)(const void *)(evt + 4u);
        if (tag == 1212369152u) {
            if (evt[8] == 254u && *(const uint32_t *)(const void *)(evt + 16u) == 0u) {
                fn_01e2c8fc(0u);
                fn_0200587e();
            }
            return 0u;
        }
        if (tag != 1129270784u || evt[8] != 3u) {
            return 0u;
        }
        fn_01e03842();
        uint32_t slen = (uint32_t)rom_strlen((const char *)(void *)g_ram_42ea);
        uint32_t clamped = ((slen & 254u) > 29u) ? 29u : (slen & 0xFFu);
        g_ram_0b10[0] = (uint8_t)(((slen & 254u) > 29u) ? 29u : slen);
        uint8_t *name_dst = g_ram_0b10 + 168u;
        (void)rom_memcpy(name_dst, g_ram_42ea, clamped);
        name_dst[g_ram_0b10[0]] = 0u;
        *(uint16_t *)(void *)(g_ram_38b0 + 62u) = 0u;
        *(const uint8_t **)(void *)(g_ram_3ea0 + 48u) = ro_01e38268;
        *(uint16_t *)(void *)(g_ram_3ea0 + 52u) = 614u;
        L_code_01e31b46();
        fn_01e0346e(1u);
        fn_01e2c8dc(185u);
        (void)fn_01e2c338(1u, 1u, 0u);
        fn_01e06f40();
        (void)fn_01e2c338(1u, 1u, 1u);
        return 0u;
    }

    if (type == 4u) {
        uint32_t tag = *(const uint32_t *)(const void *)(evt + 4u);
        if (tag == 1128810240u) {
            fn_01e06b0a((uint32_t)evt[8]);
            return 0u;
        }
        if (tag == 1212238848u) {
            fn_01e06cc0();
            return 0u;
        }
        if (tag != 1347376896u) {
            return 0u;
        }
        switch (evt[8]) {
        case 0u:
        case 5u: {
            uint32_t tid = *(uint32_t *)(void *)(g_ram_38b0 + 184u);
            if (tid != 0u) {
                fn_01e32590(tid & 0xFFFFu);
                *(uint32_t *)(void *)(g_ram_38b0 + 184u) = 0u;
            }
            break;
        }
        case 1u:
            if (*(uint32_t *)(void *)(g_ram_38b0 + 184u) == 0u) {
                *(uint32_t *)(void *)(g_ram_38b0 + 184u) =
                    fn_01e3253c((void *)(uintptr_t)1u,
                                (void (*)(void *))(void *)fn_01e05d2c,
                                0xEA60u);
            }
            break;
        case 2u: {
            uint32_t tid;
            tid = *(uint32_t *)(void *)(g_ram_38b0 + 188u);
            if (tid != 0u) {
                fn_01e32590(tid & 0xFFFFu);
                *(uint32_t *)(void *)(g_ram_38b0 + 188u) = 0u;
            }
            tid = *(uint32_t *)(void *)(g_ram_38b0 + 192u);
            if (tid != 0u) {
                fn_01e3225c(tid & 0xFFFFu);
                *(uint32_t *)(void *)(g_ram_38b0 + 192u) = 0u;
            }
            tid = *(uint32_t *)(void *)(g_ram_38b0 + 196u);
            if (tid != 0u) {
                fn_01e32590(tid & 0xFFFFu);
                *(uint32_t *)(void *)(g_ram_38b0 + 196u) = 0u;
            }
            tid = *(uint32_t *)(void *)(g_ram_38b0 + 184u);
            if (tid != 0u) {
                fn_01e32590(tid & 0xFFFFu);
                *(uint32_t *)(void *)(g_ram_38b0 + 184u) = 0u;
            }
            fn_01e041a0((const char *)ro_01e36447);
            fn_01e05d08(1u);
            fn_01e07016();
            rom_os_time_dly(200u);
            fn_01e06cc0();
            break;
        }
        default:
            break;
        }
        return 0u;
    }

    if (type == 1u) {
        if (*(const uint32_t *)(const void *)(evt + 4u) != 1262835968u) {
            return 0u;
        }
        uint8_t b10 = evt[10];
        uint8_t b12 = evt[12];
        if (b10 == 5u) {
            if (b12 == 3u || b12 == 0u) {
                fn_01e06cc0();
            }
            return 0u;
        }
        if (b10 == 0u && b12 == 0u) {
            fn_01e06d16();
            return 0u;
        }
        if (b10 == 0u && b12 == 1u) {
            (void)rom_memset(g_ram_3ab0 + 456u, 0, 8u);
            if (*(void **)(void *)(g_ram_3ab0 + 456u) == NULL) {
                *(void **)(void *)(g_ram_3ab0 + 456u) = fn_01e32b3a(18u);
            }
            *(uint32_t *)(void *)(g_ram_38b0 + 156u) =
                fn_01e3253c(NULL, fn_01e0379e, 1000u);
            (void)fn_01e32592(NULL, fn_01e0382c, 0xC350u);
        }
    }
    return 0u;
}

/* =========================================================================
 * 8. fn_01e07246 — GATT ATT read callback
 * ========================================================================= */
uint32_t fn_01e07246(uint32_t conn_handle, uint32_t att_handle,
                     uint32_t offset, uint8_t *buf, uint32_t buf_size)
{
    uint16_t ret_len = 0u;
    const uint8_t *str_src = NULL;
    const uint8_t *fix_src = NULL;
    uint32_t fix_len = 0u;

    switch (att_handle) {
    case 13u:
    case 18u:
    case 30u:
    case 33u:
    case 111u:
        if (buf != NULL) {
            buf[0] = (uint8_t)fn_01e0379a(conn_handle, att_handle);
            buf[1] = 0u;
        }
        return 2u;

    case 27u:
    case 29u:
    case 32u:
    case 113u: {
        uint8_t *node = *(uint8_t **)(void *)(g_ram_4240 + 88u);
        while (node != NULL) {
            void (*cb)(uint32_t, uint16_t *, uint8_t *) =
                *(void (**)(uint32_t, uint16_t *, uint8_t *))(void *)(node + 4u);
            if (cb != NULL) {
                cb(att_handle, &ret_len, buf);
            }
            node = *(uint8_t **)(void *)node;
        }
        return (uint32_t)ret_len;
    }

    case 36u:
        str_src = ro_01e38540;
        break;
    case 38u:
        fix_src = ro_01e38513;
        fix_len = 8u;
        break;
    case 40u:
        str_src = ro_01e3851b;
        break;
    case 42u:
        str_src = ro_01e38527;
        break;
    case 44u:
        str_src = ro_01e3852e;
        break;
    case 46u:
        str_src = ro_01e38534;
        break;
    case 48u:
        str_src = ro_01e3853a;
        break;
    case 52u:
        fix_src = ro_01e3850c;
        fix_len = 7u;
        break;
    default:
        return 0u;
    }

    if (fix_src != NULL) {
        if (offset < fix_len && buf != NULL && (offset + buf_size) <= fix_len) {
            (void)rom_memcpy(buf, fix_src + offset, buf_size);
            return buf_size & 0xFFFFu;
        }
        return fix_len;
    }

    uint32_t slen = (uint32_t)rom_strlen((const char *)str_src) & 0xFFFFu;
    if (offset < slen && buf != NULL && (offset + buf_size) <= slen) {
        (void)rom_memcpy(buf, str_src + offset, buf_size);
        return buf_size & 0xFFFFu;
    }
    return slen;
}

/* =========================================================================
 * 9. fn_01e0735e — arm connection parameter update
 * ========================================================================= */
void fn_01e0735e(uint32_t conn_handle)
{
    uint32_t nz = (conn_handle != 0u) ? 1u : 0u;
    if (*(uint16_t *)(void *)(g_ram_3ea0 + 62u) != 0u) {
        return;
    }
    if ((nz & ~(uint32_t)g_ram_38b0[180]) == 0u) {
        return;
    }
    *(uint16_t *)(void *)(g_ram_3ea0 + 62u) = (uint16_t)conn_handle;
    *(const uint8_t **)(void *)(g_ram_3ea0 + 56u) = ro_01e384e4;
    g_ram_3ea0[60] = 80u;
    fn_01e01056();
    g_ram_38b0[180] = 1u;
}

/* =========================================================================
 * 10. fn_01e0739c — CCCD update + conn param sync
 * ========================================================================= */
void fn_01e0739c(uint32_t conn_handle, uint32_t att_handle, uint32_t val)
{
    fn_01e2c940(conn_handle, att_handle, val);
    if (fn_01e014cc(conn_handle) != 33u) {
        fn_01e01040(conn_handle, 33u);
        fn_01e00ce0(conn_handle, 33u, 1u);
    }
}

/* =========================================================================
 * 11 & 12. C18: fn_01e073c2 (absorbs fn_01e0746c) — GATT ATT write callback
 * ========================================================================= */
uint32_t fn_01e073c2(uint32_t conn_handle, uint32_t att_handle,
                     uint32_t mode, uint32_t offset,
                     uint8_t *buf, uint32_t buf_size)
{
    (void)mode;
    (void)offset;
    uint32_t d = att_handle - 7u;

    if (d <= 26u) {
        uint32_t bit = 1u << d;
        if ((bit & 75630656u) != 0u) {
            goto cccd_write;
        }
        if ((bit & 33571104u) != 0u) {
            uint8_t *node = *(uint8_t **)(void *)(g_ram_4240 + 88u);
            while (node != NULL) {
                void (*cb)(uint32_t, uint32_t, uint8_t *) =
                    *(void (**)(uint32_t, uint32_t, uint8_t *))(void *)(node + 8u);
                if (cb != NULL) {
                    cb(att_handle, buf_size, buf);
                }
                node = *(uint8_t **)(void *)node;
            }
            return 0u;
        }
        if (d == 0u) {
            fn_01e0735e(conn_handle);
            fn_01e0739c(conn_handle, 7u, (uint32_t)buf[0]);
            return 0u;
        }
    }

    if (att_handle == 111u) {
        goto cccd_write;
    }
    if (att_handle == 130u) {
        /* Absorbed fn_01e0746c */
        void (*cb)(uint32_t, uint8_t *, uint32_t) =
            *(void (**)(uint32_t, uint8_t *, uint32_t))(void *)(g_ram_3ea0 + 76u);
        if (cb != NULL) {
            cb(0u, buf, buf_size);
        }
        return 0u;
    }
    if (att_handle == 133u) {
        uint8_t *rcsp = g_ram_3ea0 + 64u;
        *(uint16_t *)(void *)(rcsp + 0u) = (uint16_t)conn_handle;
        *(uint16_t *)(void *)(rcsp + 2u) = 132u;
        rcsp[4] = 0u;
        fn_01e0739c(conn_handle, 133u, (uint32_t)buf[0]);
        fn_01e00eea();
    }
    return 0u;

cccd_write:
    fn_01e0739c(conn_handle, att_handle, (uint32_t)buf[0]);
    {
        uint32_t b0 = (uint32_t)buf[0];
        uint8_t *node = *(uint8_t **)(void *)(g_ram_4240 + 88u);
        while (node != NULL) {
            void (*cb)(uint32_t, uint32_t) =
                *(void (**)(uint32_t, uint32_t))(void *)(node + 12u);
            if (cb != NULL) {
                cb(att_handle, b0);
            }
            node = *(uint8_t **)(void *)node;
        }
    }
    return 0u;
}

void fn_01e0746c(void) {}

/* =========================================================================
 * 13. fn_01e0747a — BLE GATT/HCI connection & MTU event handler
 * ========================================================================= */
uint32_t fn_01e0747a(uint32_t evt, const uint8_t *pkt)
{
    if (evt == 1u) {
        uint16_t h = (uint16_t)fn_01e2bfc4(pkt, 0u);
        *(uint16_t *)(void *)(g_ram_38b0 + 62u) = h;
        g_ram_38b0[180] = 0u;
        if (*(uint16_t *)(void *)(g_ram_38b0 + 64u) == 0u) {
            *(uint16_t *)(void *)(g_ram_38b0 + 64u) =
                (uint16_t)fn_01e32592(NULL, fn_01e075b8, 1000u);
            h = *(uint16_t *)(void *)(g_ram_38b0 + 62u);
        }
        fn_01e31b7c((uint32_t)h);
        fn_01e0739c((uint32_t)*(uint16_t *)(void *)(g_ram_38b0 + 62u), 65534u, 2u);
        return 0u;
    }

    if (evt == 2u) {
        uint32_t cur = (uint32_t)*(uint16_t *)(void *)(g_ram_38b0 + 62u);
        if (cur != fn_01e2bfc4(pkt, 0u)) {
            return 0u;
        }
        *(uint16_t *)(void *)(g_ram_38b0 + 62u) = 0u;
        fn_01e00e9a(0u);
        *(uint16_t *)(void *)(g_ram_4240 + 92u) = 20u;
        g_ram_4240[106] = 2u;
        uintptr_t p = (uintptr_t)ro_01e35e48;
        uintptr_t end = (uintptr_t)ro_01e35e5c;
        while (p < end) {
            void (*cb)(void) = *(void (**)(void))p;
            cb();
            p += 4u;
        }
        g_ram_4240[104] = 0u;
        fn_01e06f40();
        (void)fn_01e2c338(1u, 1u, 1u);
        return 0u;
    }

    if (evt == 5u) {
        if (pkt[3] != 15u) {
            return 0u;
        }
        uint32_t h = fn_01e2bfc4(pkt, 0u);
        fn_01e0739c(h, 133u, 1u);
        fn_01e0739c(h, 13u, 2u);
        fn_01e0739c(h, 18u, 2u);
        fn_01e0739c(h, 65534u, 2u);
        fn_01e0735e(h);
        return 0u;
    }

    if (evt == 32u) {
        *(uint16_t *)(void *)(g_ram_4240 + 92u) = (uint16_t)fn_01e2bfc4(pkt, 2u);
        return 0u;
    }

    if (evt == 144u) {
        uint32_t *dst = fn_01e2ca9c(pkt, 2u);
        *dst = 888888u;
        return 0u;
    }

    if (evt == 65u) {
        uint16_t mtu = (uint16_t)fn_01e2bfc4(pkt, 2u);
        uintptr_t p = (uintptr_t)ro_01e35e5c;
        uintptr_t end = (uintptr_t)ro_01e35e60;
        while (p < end) {
            void (*cb)(uint16_t *) = *(void (**)(uint16_t *))p;
            cb(&mtu);
            p += 4u;
        }
    }
    return 0u;
}

/* =========================================================================
 * 14. fn_01e075b8 — delayed conn-param-update timer callback
 * ========================================================================= */
void fn_01e075b8(void *priv)
{
    (void)priv;
    fn_01e0735e((uint32_t)*(uint16_t *)(void *)(g_ram_38b0 + 62u));
    uint32_t tid = (uint32_t)*(uint16_t *)(void *)(g_ram_38b0 + 64u);
    if (tid != 0u) {
        fn_01e325a0(tid);
        *(uint16_t *)(void *)(g_ram_38b0 + 64u) = 0u;
    }
}

/* =========================================================================
 * 15. fn_01e075d6 — persist battery percent to VM item 36
 * ========================================================================= */
void fn_01e075d6(uint32_t val)
{
    uint32_t v = val;
    fn_01e04164(36u, &v, 4u);
}

/* =========================================================================
 * 16. fn_01e075f4 — arm battery polling timer + reschedule outer timer
 * ========================================================================= */
void fn_01e075f4(void)
{
    if (*(uint32_t *)(void *)(g_ram_38b0 + 192u) == 0u) {
        *(uint32_t *)(void *)(g_ram_38b0 + 192u) =
            fn_01e32430(fn_01e077b6, 10u, 1u);
    }
    uint32_t id = *(uint32_t *)(void *)(g_ram_38b0 + 188u) & 0xFFFFu;
    uint32_t period = (g_ram_3cb0[200] != 0u) ? 0xEA60u : 30000u;
    fn_01e32622(id, period);
}

/* =========================================================================
 * 17. fn_01e077b6 — battery level & low-power / shutdown state machine
 * ========================================================================= */
void fn_01e077b6(void)
{
    uint32_t prev = (uint32_t)*(uint16_t *)(void *)(g_ram_38b0 + 66u);
    uint32_t mv = fn_01e07638();
    if (prev != 0u) {
        mv = (mv + prev) >> 1;
    }
    *(uint16_t *)(void *)(g_ram_38b0 + 66u) = (uint16_t)mv;

    uint32_t pct = (uint32_t)fn_01e0774a();
    g_ram_38b0[9] = fn_01e0779a();
    uint8_t cnt = (uint8_t)(g_ram_38b0[10] + 1u);
    g_ram_38b0[10] = cnt;

    if (pct <= 5u) {
        g_ram_38b0[11] = (uint8_t)(g_ram_38b0[11] + 1u);
        if (g_ram_38b0[200] == 0u) {
            g_ram_38b0[12] = (uint8_t)(g_ram_38b0[12] + 1u);
        }
    } else if (pct <= 10u) {
        if (g_ram_38b0[200] == 0u) {
            g_ram_38b0[12] = (uint8_t)(g_ram_38b0[12] + 1u);
        }
    }

    if (*(uint16_t *)(void *)(g_ram_38b0 + 66u) >= 300u) {
        g_ram_38b0[13] = (uint8_t)(g_ram_38b0[13] + 1u);
    }

    if (cnt < 2u) {
        return;
    }

    uint32_t st17;
    if (g_ram_3cb0[200] != 0u) {
        fn_01e05d2c(5u);
        if (g_ram_38b0[13] >= 2u) {
            uint8_t *cfg = *(uint8_t **)(void *)(g_ram_3cb0 + 196u);
            fn_01e004c8((uint32_t)cfg[4]);
        }
        st17 = (uint32_t)g_ram_38b0[17];
    } else if (g_ram_38b0[11] >= 2u) {
        uint8_t c14 = (uint8_t)(g_ram_38b0[14] + 1u);
        g_ram_38b0[14] = c14;
        g_ram_38b0[15] = 0u;
        g_ram_38b0[16] = 0u;
        g_ram_38b0[17] = 2u;
        if (c14 <= 6u) {
            g_ram_38b0[10] = 0u;
            g_ram_38b0[11] = 0u;
            g_ram_38b0[12] = 0u;
            g_ram_38b0[13] = 0u;
            return;
        }
        g_ram_38b0[14] = 0u;
        fn_01e05af2();
        fn_01e05d2c(2u);
        fn_01e3225c((uint32_t)*(uint16_t *)(void *)(g_ram_38b0 + 192u));
        *(uint32_t *)(void *)(g_ram_38b0 + 192u) = 0u;
        st17 = (uint32_t)g_ram_38b0[17];
    } else if (g_ram_38b0[12] >= 2u) {
        uint8_t c15 = (uint8_t)(g_ram_38b0[15] + 1u);
        g_ram_38b0[15] = c15;
        g_ram_38b0[14] = 0u;
        g_ram_38b0[16] = 0u;
        g_ram_38b0[17] = 1u;
        uint32_t trig = (g_ram_38b0[200] != 0u) ? ((c15 > 4u) ? 1u : 0u)
                                                : ((c15 > 1u) ? 1u : 0u);
        if (trig == 1u) {
            g_ram_38b0[200] = 1u;
            g_ram_38b0[15] = 0u;
            if (*(uint32_t *)(void *)(g_ram_38b0 + 184u) == 0u) {
                fn_01e05d2c(1u);
            }
        }
        st17 = (uint32_t)g_ram_38b0[17];
    } else {
        uint8_t c16 = (uint8_t)(g_ram_38b0[16] + 1u);
        g_ram_38b0[16] = c16;
        g_ram_38b0[15] = 0u;
        g_ram_38b0[14] = 0u;
        st17 = (uint32_t)g_ram_38b0[17];
        if (c16 >= 3u && st17 != 0u) {
            g_ram_38b0[17] = 0u;
            fn_01e05d2c(0u);
            st17 = (uint32_t)g_ram_38b0[17];
        }
    }

    g_ram_38b0[10] = 0u;
    g_ram_38b0[11] = 0u;
    g_ram_38b0[12] = 0u;
    g_ram_38b0[13] = 0u;
    if (st17 == 2u) {
        return;
    }

    fn_01e3225c((uint32_t)*(uint16_t *)(void *)(g_ram_38b0 + 192u));
    *(uint32_t *)(void *)(g_ram_38b0 + 192u) = 0u;
    g_ram_38b0[9] = fn_01e0779a();
    if (g_ram_38b0[9] != g_ram_0842[0] || g_ram_38b0[18] != g_ram_3cb0[200]) {
        fn_01e05d2c(3u);
    }
    g_ram_38b0[18] = g_ram_3cb0[200];
    g_ram_0842[0] = g_ram_38b0[9];
}

/* =========================================================================
 * 18. fn_01e07922 — periodic battery percent sample & async VM save
 * ========================================================================= */
void fn_01e07922(void)
{
    uint32_t now = fn_01e32676();
    uint32_t prev = *(uint32_t *)(void *)(g_ram_38b0 + 204u);
    if (prev != 0u && ((now - prev) >> 4) < 625u) {
        return;
    }
    *(uint32_t *)(void *)(g_ram_38b0 + 204u) = fn_01e32676();
    uint32_t pct = (uint32_t)fn_01e0774a();
    uint32_t cur = (uint32_t)g_ram_0b10[1];
    if (g_ram_3cb0[200] != 0u) {
        if (pct > cur) {
            g_ram_0b10[1] = (uint8_t)pct;
            cur = pct;
        }
    } else {
        if (pct < cur) {
            g_ram_0b10[1] = (uint8_t)pct;
            cur = pct;
        }
    }
    if (pct == cur) {
        return;
    }
    int msg[3];
    msg[0] = (int)(uintptr_t)fn_01e075d6;
    msg[1] = 1;
    msg[2] = (int)cur;
    (void)rom_os_taskq_post_type((const char *)ro_01e378a8, 3145728, 3, msg);
}

/* =========================================================================
 * 19. fn_01e07994 — persist 10-byte alarm slot to VM (magic 0xAA55)
 * ========================================================================= */
uint32_t fn_01e07994(const void *src, uint32_t idx)
{
    uint32_t buf_w[3];
    uint8_t *buf = (uint8_t *)(void *)buf_w;
    (void)rom_memset(buf + 2u, 0, 10u);
    *(uint16_t *)(void *)buf = 0xAA55u;
    (void)rom_memcpy(buf + 2u, src, 10u);
    int32_t ret = fn_01e35320(idx + 2u, buf, 12u);
    return (ret < 1) ? 1u : 0u;
}

/* =========================================================================
 * 20. fn_01e07a7e — persist active alarm index to VM item 7 (magic 0xAA55)
 * ========================================================================= */
uint32_t fn_01e07a7e(uint32_t idx)
{
    *(uint16_t *)(void *)g_ram_3984 = 0xAA55u;
    g_ram_3984[2] = (uint8_t)idx;
    int32_t ret = fn_01e35320(7u, g_ram_3984, 4u);
    return (ret < 1) ? 1u : 0u;
}

/* =========================================================================
 * 21. fn_01e07aa4 — schedule nearest enabled RTC alarm across 5 slots
 * ========================================================================= */
uint32_t fn_01e07aa4(void)
{
    uint32_t dt_w[2];
    dt_w[0] = 0u;
    dt_w[1] = 0u;
    uint8_t *dt = (uint8_t *)(void *)dt_w;
    fn_01e03c00(19u, dt);

    uint8_t *slot = g_ram_3ea0 + 304u;
    uint32_t best_idx = 255u;
    uint32_t best_diff = 0xFFFFFFFFu;

    for (uint32_t i = 0u; i <= 4u; i++, slot += 10u) {
        if (slot[0] == 0u) {
            continue;
        }
        uint32_t now_pk = (fn_01e03a9e((const uint16_t *)(const void *)dt) << 17) |
                          (((uint32_t)dt[4] & 31u) << 12) |
                          (((uint32_t)dt[5] & 63u) << 6) |
                          ((uint32_t)dt[6] & 63u);
        uint16_t *al_ymd = (uint16_t *)(void *)(slot + 2u);
        uint32_t al_pk = (fn_01e03a9e(al_ymd) << 17) |
                         (((uint32_t)slot[6] & 31u) << 12) |
                         (((uint32_t)slot[7] & 63u) << 6) |
                         ((uint32_t)slot[8] & 63u);
        uint32_t cand_idx = i;
        if (al_pk <= now_pk) {
            *(uint16_t *)(void *)(slot + 2u) = *(uint16_t *)(void *)dt;
            slot[4] = dt[2];
            slot[5] = dt[3];
            fn_01e079d8(al_ymd, 1u);
            fn_01e07a3c(al_ymd, (uint32_t)slot[1]);
            uint32_t days = fn_01e03a9e(al_ymd);
            uint32_t h = (uint32_t)slot[6];
            uint32_t m = (uint32_t)slot[7];
            uint32_t s = (uint32_t)slot[8];
            if (fn_01e07994(slot, i & 0xFFu) != 0u) {
                return 1u;
            }
            al_pk = (days << 17) | ((h & 31u) << 12) | ((m & 63u) << 6) | (s & 63u);
        } else if (slot[1] > 1u) {
            fn_01e07a3c(al_ymd, (uint32_t)slot[1]);
            uint32_t days = fn_01e03a9e(al_ymd);
            uint32_t h = (uint32_t)slot[6];
            uint32_t m = (uint32_t)slot[7];
            uint32_t s = (uint32_t)slot[8];
            if (fn_01e07994(slot, i & 0xFFu) != 0u) {
                return 1u;
            }
            al_pk = (days << 17) | ((h & 31u) << 12) | ((m & 63u) << 6) | (s & 63u);
        }
        uint32_t diff = al_pk - now_pk;
        if (diff < best_diff) {
            best_diff = diff;
            best_idx = cand_idx;
        }
    }

    uint32_t sel = best_idx & 0xFFu;
    if (sel >= 6u) {
        fn_01e03a40(0u);
    }
    uint8_t *s = g_ram_3ea0 + sel * 10u;
    if (s[304] != 0u) {
        fn_01e03c00(22u, s + 306u);
        if (sel != (uint32_t)g_ram_38b0[214]) {
            if (fn_01e07a7e(sel) != 0u) {
                return 1u;
            }
        }
    }
    return 0u;
}

/* =========================================================================
 * 22, 23, 24. C19: fn_01e07bee (absorbs fn_01e07c02, fn_01e07c46)
 * ========================================================================= */
void fn_01e07bee(const uint8_t *evt)
{
    if (*(const uint32_t *)(const void *)(evt + 4u) != 1095519488u) {
        return;
    }
    if (evt[8] != 0u) {
        return;
    }
    /* Absorbed fn_01e07c02 */
    uint32_t idx = (uint32_t)evt[12];
    uint8_t *slot = g_ram_3ea0 + idx * 10u + 304u;
    if (slot[1] != 0u) {
        if (fn_01e07aa4() != 0u) {
            return;
        }
    } else {
        if (idx > 4u) {
            return;
        }
        if (slot[0] != 0u) {
            slot[0] = 0u;
            if (fn_01e07994(slot, idx) != 0u) {
                return;
            }
            if (fn_01e07aa4() != 0u) {
                return;
            }
        }
    }
    /* Absorbed fn_01e07c46 */
    void (*cb)(uint32_t) = *(void (**)(uint32_t))(void *)(g_ram_38b0 + 208u);
    if (cb != NULL) {
        cb(idx);
    }
}

void fn_01e07c02(void) {}
void fn_01e07c46(void) {}

/* =========================================================================
 * 25. fn_01e07c60 — soft-reset trampoline
 * ========================================================================= */
void fn_01e07c60(void)
{
    fn_0200587e();
}

/* =========================================================================
 * 26. fn_01e07c64 — stop and free secondary adv timer
 * ========================================================================= */
void fn_01e07c64(void)
{
    void *t = *(void **)(void *)(g_ram_4240 + 84u);
    if (t != NULL) {
        fn_01e00e0a(t);
        fn_01e059b0(*(void **)(void *)(g_ram_4240 + 84u));
        *(void **)(void *)(g_ram_4240 + 84u) = NULL;
    }
}

/* =========================================================================
 * 27. fn_01e07c80 (alias tk5_advt_arm) — switch to slow 1000 ms advertising
 * ========================================================================= */
void fn_01e07c80(void)
{
    if (g_ram_4240[100] != 0u) {
        return;
    }
    if (*(uint32_t *)(void *)(g_ram_4240 + 96u) == 2u) {
        return;
    }
    (void)fn_01e2c338(1u, 1u, 0u);
    (void)fn_01e06ea0();
    (void)fn_01e2c338(2u, 3u, 1600u, 0u, 7u);
    fn_01e00e9a(1u);
    (void)fn_01e2c338(1u, 1u, 1u);
    fn_01e00e9a(1u);
    g_ram_4240[100] = 1u;
}

void tk5_advt_arm(void) __attribute__((alias("fn_01e07c80")));

/* =========================================================================
 * 28. fn_01e07cd6 — refresh ADV payload and restart advertising
 * ========================================================================= */
void fn_01e07cd6(void)
{
    if (*(uint32_t *)(void *)(g_ram_4240 + 96u) == 2u) {
        return;
    }
    uint32_t slow = (uint32_t)g_ram_4240[100];
    (void)fn_01e2c338(1u, 1u, 0u);
    (void)fn_01e06ea0();
    (void)fn_01e2c338(2u, 3u, (slow != 0u) ? 1600u : 800u, 0u, 7u);
    fn_01e00e9a(1u);
    (void)fn_01e2c338(1u, 1u, 1u);
}

/* =========================================================================
 * 29. fn_01e07d24 — constant 5
 * ========================================================================= */
uint32_t fn_01e07d24(void)
{
    return 5u;
}

/* =========================================================================
 * 30..36. Bit-banged I2C master on GPIO port 0x1E5000 (SCL=bit7, SDA=bit8)
 * ========================================================================= */
void fn_01e07d28(uint32_t bus)
{
    (void)bus;
    volatile uint32_t *p = (volatile uint32_t *)(uintptr_t)1986560u;
    p[0] |= 256u;
    p[2] &= ~256u;
    fn_020058a2(3u);
    p[0] |= 128u;
    p[2] &= ~128u;
    fn_020058a2(6u);
    p[0] &= ~256u;
    p[2] &= ~256u;
    fn_020058a2(3u);
    p[0] &= ~128u;
    p[2] &= ~128u;
    fn_020058a2(3u);
}

uint32_t fn_01e07d76(uint32_t bus, uint32_t byte)
{
    (void)bus;
    volatile uint32_t *p = (volatile uint32_t *)(uintptr_t)1986560u;
    p[0] &= ~128u;
    p[2] &= ~128u;

    for (uint32_t i = 0u; i != 8u; i++) {
        uint32_t out = p[0];
        if (((128u >> i) & byte) != 0u) {
            out |= 256u;
        } else {
            out &= ~256u;
        }
        p[0] = out;
        p[2] &= ~256u;
        fn_020058a2(3u);
        p[0] |= 128u;
        p[2] &= ~128u;
        fn_020058a2(6u);
        p[0] &= ~128u;
        p[2] &= ~128u;
        fn_020058a2(3u);
    }

    p[2] |= 256u;
    p[0] &= ~128u;
    p[2] &= ~128u;
    fn_020058a2(3u);
    p[0] |= 128u;
    p[2] &= ~128u;
    fn_020058a2(3u);
    uint32_t in_val = p[1];
    fn_020058a2(3u);
    p[0] &= ~128u;
    p[2] &= ~128u;
    fn_020058a2(3u);
    p[2] &= ~256u;
    p[0] &= ~256u;
    p[2] &= ~256u;
    return 1u & ~(in_val >> 8);
}

void fn_01e07e36(uint32_t bus)
{
    (void)bus;
    volatile uint32_t *p = (volatile uint32_t *)(uintptr_t)1986560u;
    p[0] &= ~256u;
    p[2] &= ~256u;
    fn_020058a2(3u);
    p[0] |= 128u;
    p[2] &= ~128u;
    fn_020058a2(6u);
    p[0] |= 256u;
    p[2] &= ~256u;
    fn_020058a2(3u);
}

int32_t fn_01e07e72(uint32_t bus, const uint8_t *buf, int32_t len)
{
    if (buf == NULL || len == 0) {
        return -1;
    }
    int32_t i = 0;
    while (i < len) {
        if (fn_01e07d76(bus, (uint32_t)buf[i]) == 0u) {
            return i;
        }
        i++;
    }
    return i;
}

uint32_t fn_01e07e98(uint32_t bus, uint32_t ack)
{
    (void)bus;
    volatile uint32_t *p = (volatile uint32_t *)(uintptr_t)1986560u;
    p[2] |= 256u;
    uint32_t acc = 0u;
    for (uint32_t n = 8u; (n & 255u) != 0u; n--) {
        fn_020058a2(3u);
        p[0] |= 128u;
        p[2] &= ~128u;
        fn_020058a2(3u);
        uint32_t in_val = p[1];
        fn_020058a2(3u);
        p[0] &= ~128u;
        p[2] &= ~128u;
        fn_020058a2(3u);
        acc = (acc << 1) | ((in_val >> 8) & 1u);
    }

    p[2] &= ~256u;
    if (ack != 0u) {
        p[0] &= ~256u;
    } else {
        p[0] |= 256u;
    }
    p[2] &= ~256u;
    fn_020058a2(3u);
    p[0] |= 128u;
    p[2] &= ~128u;
    fn_020058a2(6u);
    p[0] &= ~128u;
    p[2] &= ~128u;
    fn_020058a2(3u);
    return acc & 0xFFu;
}

uint32_t tk5_i2c_byte_via_helper(uint32_t bus, uint32_t ack)
    __attribute__((alias("fn_01e07e98")));

int32_t fn_01e07f30(uint32_t bus, uint8_t *buf, int32_t len)
{
    if (buf == NULL || len == 0) {
        return -1;
    }
    int32_t last = len - 1;
    for (int32_t i = 0; i < last; i++) {
        buf[i] = (uint8_t)fn_01e07e98(bus, 1u);
    }
    buf[last] = (uint8_t)fn_01e07e98(bus, 0u);
    return len;
}

int32_t tk5_i2c_fill_via_helper(uint32_t bus, uint8_t *buf, int32_t len)
    __attribute__((alias("fn_01e07f30")));

int32_t fn_01e07f64(uint32_t addr7, const uint8_t *wbuf, int32_t wlen,
                    uint8_t *rbuf, int32_t rlen)
{
    if (g_ram_38b0[224] == 0u) {
        return -1;
    }
    (void)rom_os_mutex_pend(g_ram_4150, 0);

    int32_t ret = 0;
    if (wbuf != NULL && wlen != 0) {
        fn_01e07d28(0u);
        if (fn_01e07d76(0u, (addr7 << 1) & 0xFFu) == 0u) {
            fn_01e07e36(0u);
            ret = -2;
            goto unlock;
        }
        (void)fn_01e07e72(0u, wbuf, wlen);
    }
    if (rbuf != NULL && rlen != 0) {
        uint32_t raddr = ((addr7 << 1) | 1u) & 0xFFu;
        fn_01e07d28(0u);
        if (fn_01e07d76(0u, raddr) == 0u) {
            fn_01e07e36(0u);
            ret = -2;
            goto unlock;
        }
        (void)fn_01e07f30(0u, rbuf, rlen);
    }
    fn_01e07e36(0u);

unlock:
    (void)rom_os_mutex_post(g_ram_4150);
    return ret;
}

int32_t tk5_i2c_probe_xfer(uint32_t addr7, const uint8_t *wbuf, int32_t wlen,
                           uint8_t *rbuf, int32_t rlen)
    __attribute__((alias("fn_01e07f64")));

/* =========================================================================
 * 37 & 38. C20: fn_01e07fe0 (alias tk5_i2c_slot20_alloc_fill, absorbs fn_01e08016)
 * ========================================================================= */
uint32_t fn_01e07fe0(void **out, const void *name, uint32_t unused,
                     uint32_t period, uint32_t mode, void (*cb)(void))
{
    (void)unused;
    if (out == NULL) {
        return 0u;
    }
    uint8_t *obj = (uint8_t *)fn_01e32b3a(20u);
    (void)rom_memset(obj, 0, 20u);
    *(uint32_t *)(void *)(obj + 0u) = period;
    *(void (**)(void))(void *)(obj + 4u) = cb;
    *(const void **)(void *)(obj + 12u) = name;
    obj[16] = (uint8_t)mode;
    obj[17] = 1u;
    *out = obj;
    return 1u;
}

uint32_t tk5_i2c_slot20_alloc_fill(void **out, const void *name, uint32_t unused,
                                   uint32_t period, uint32_t mode, void (*cb)(void))
    __attribute__((alias("fn_01e07fe0")));

void fn_01e08016(void) {}

/* =========================================================================
 * 39 & 40. fn_01e0801a, fn_01e08046 — PPG sensor IRQ/timer dispatch
 * ========================================================================= */
void fn_01e0801a(uint32_t evt)
{
    if (evt != 4u) {
        return;
    }
    void (**slot)(uint32_t) = *(void (***)(uint32_t))(void *)(g_ram_38b0 + 244u);
    void (*cb)(uint32_t) = *slot;
    if (cb == NULL) {
        return;
    }
    uint8_t *ctx = *(uint8_t **)(void *)(g_ram_38b0 + 232u);
    uint32_t mode = *(uint32_t *)(void *)(ctx + 24u);
    if (mode == 8u) {
        cb(28u);
    } else if (mode == 6u) {
        cb(26u);
    }
}

void fn_01e08046(void)
{
    void (**slot)(uint32_t) = *(void (***)(uint32_t))(void *)(g_ram_38b0 + 244u);
    void (*cb)(uint32_t) = *slot;
    if (cb == NULL) {
        return;
    }
    uint8_t *ctx = *(uint8_t **)(void *)(g_ram_38b0 + 232u);
    uint32_t mode = *(uint32_t *)(void *)(ctx + 24u);
    if (mode == 8u) {
        cb(28u);
    } else if (mode == 6u) {
        cb(26u);
    }
}

/* =========================================================================
 * 41. fn_01e0806e — PPG GPIO pin poll
 * ========================================================================= */
uint32_t fn_01e0806e(void)
{
    if (g_ram_3ab0[469] == 0u || g_ram_3ab0[468] == 0u) {
        return 0u;
    }
    uint32_t v = ((*(volatile uint32_t *)(uintptr_t)1986820u >> 4) & 1u) | 4u;
    if (v != *(uint32_t *)(void *)(g_ram_3ab0 + 464u)) {
        *(uint32_t *)(void *)(g_ram_3ab0 + 464u) = v;
    }
    return v & 0xFFu;
}

/* =========================================================================
 * 42. fn_01e080c0 — clear measurement accumulator block g_ram_4518
 * ========================================================================= */
void fn_01e080c0(void)
{
    g_ram_4518[0] = 0u;
    g_ram_4518[1] = 0u;
    g_ram_4518[2] = 0u;
    *(uint32_t *)(void *)(g_ram_4518 + 4u) = 0u;
    *(uint32_t *)(void *)(g_ram_4518 + 8u) = 0u;
    *(uint32_t *)(void *)(g_ram_4518 + 32u) = 0u;
    (void)rom_memset(g_ram_4518 + 13u, 0, 16u);
    (void)rom_memset(g_ram_4518 + 68u, 0, 20u);
    (void)rom_memset(g_ram_4518 + 98u, 0, 12u);
    (void)rom_memset(g_ram_4518 + 110u, 0, 12u);
}

/* =========================================================================
 * 43. fn_01e08194 — stop active measure timer if flagged
 * ========================================================================= */
void fn_01e08194(void)
{
    if (g_ram_4400[338] != 0u) {
        fn_01e04da0();
        g_ram_4400[338] = 0u;
        g_ram_4400[343] = 0u;
    }
}

/* =========================================================================
 * 44 & 45. C21: fn_01e081b2 (absorbs fn_01e08270) — init BP estimator state
 * ========================================================================= */
void fn_01e081b2(uint8_t *dev, uint32_t flag)
{
    uint8_t b61 = g_ram_0a88[61];
    uint8_t b53 = 0u;
    uint8_t b52 = 0u;
    if (b61 != 0u) {
        b53 = g_ram_0a88[53];
        b52 = g_ram_0a88[52];
    }

    (void)rom_memset(g_ram_0a88, 0, 64u);
    g_ram_0a88[61] = b61;
    g_ram_0a88[52] = b52;
    g_ram_0a88[53] = b53;

    uint8_t *cfg = *(uint8_t **)(void *)(dev + 12u);
    g_ram_0a88[56] = (uint8_t)*(uint32_t *)(void *)(cfg + 44u);
    *(uint8_t **)(void *)(g_ram_0a88 + 0u) = dev;
    *(uint32_t *)(void *)(g_ram_0a88 + 28u) = flag;
    g_ram_0a88[57] = 0u;
    *(const uint8_t **)(void *)(g_ram_0a88 + 24u) = ro_01e391b0;

    uint8_t *d0 = *(uint8_t **)(void *)(dev + 0u);
    const uint8_t *user = *(const uint8_t **)(void *)(d0 + 8u);
    if (user == NULL) {
        return;
    }

    uint8_t *cal = *(uint8_t **)(void *)(cfg + 0u);
    if (cal == NULL || *(uint32_t *)(void *)cal != 1u) {
        cal = *(uint8_t **)(void *)(cfg + 56u);
        if (cal != NULL && *(uint32_t *)(void *)cal != 1u) {
            cal = NULL;
        }
    }
    if (cal != NULL) {
        *(uint32_t *)(void *)(g_ram_0a88 + 32u) =
            fn_01e2b3c2(fn_01e2b602(*(int32_t *)(void *)(cal + 4u)), 1148846080u);
        *(uint32_t *)(void *)(g_ram_0a88 + 36u) =
            fn_01e2b3c2(fn_01e2b602(*(int32_t *)(void *)(cal + 8u)), 1148846080u);
        g_ram_0a88[59] = 1u;
    }

    /* Validate user profile [height, weight, age] — absorbs fn_01e08270 */
    uint8_t u0 = (uint8_t)(user[0] - 50u);
    uint32_t u1 = (uint32_t)user[1];
    if (u0 <= 200u && u1 >= 5u && (u1 - 251u) >= 5u &&
        (uint8_t)(user[2] - 5u) <= 145u) {
        g_ram_0a88[58] = 1u;
        *(const uint8_t **)(void *)(g_ram_0a88 + 24u) = user;
        g_ram_0a88[62] = 1u;
    } else {
        *(const uint8_t **)(void *)(g_ram_0a88 + 24u) = ro_01e391b0;
        g_ram_0a88[58] = 1u;
        g_ram_0a88[62] = 1u;
    }
}

void fn_01e08270(void) {}

/* =========================================================================
 * 46. fn_01e08286 — blood pressure estimator (soft-float parity)
 * ========================================================================= */
uint32_t fn_01e08286(uint32_t hr_f, uint32_t *sbp_out, uint32_t *dbp_out)
{
    uint8_t *st = g_ram_0a88;
    if (st[62] == 0u) {
        uint8_t *dev = *(uint8_t **)(void *)g_ram_46f0;
        if (dev == NULL) {
            return 0u;
        }
        fn_01e081b2(dev, 1u);
    }

    uint32_t dbp_val;
    if (fn_01e2b092(hr_f, 0u) < 1 || st[58] == 0u) {
        uint32_t prev_sbp = *(uint32_t *)(void *)(st + 4u);
        int32_t cmp_s = fn_01e2b08e(prev_sbp, 1114636288u);
        int32_t rnd_s = fn_01e2a99e();
        if (cmp_s > -1) {
            *sbp_out = fn_01e2ad0c(prev_sbp, fn_01e2b602(rnd_s % 5));
        } else {
            *sbp_out = fn_01e2b602((rnd_s % 6) + 100);
        }
        uint32_t prev_dbp = *(uint32_t *)(void *)(st + 8u);
        int32_t cmp_d = fn_01e2b08e(prev_dbp, 1106247680u);
        int32_t rnd_d = fn_01e2a99e();
        if (cmp_d > -1) {
            dbp_val = fn_01e2ad0c(prev_dbp, fn_01e2b602(rnd_d % 5));
        } else {
            dbp_val = fn_01e2b602((rnd_d % 6) + 65);
        }
        goto clamp_bp;
    }

    {
        const uint8_t *user = *(const uint8_t **)(void *)(st + 24u);
        uint32_t h_cm = (uint32_t)user[0];
        st[54] = (uint8_t)fn_01e2bd22(hr_f);
        uint32_t w_f = fn_01e2bd84((uint32_t)user[1]);
        uint32_t h2_f = fn_01e2b3c2(fn_01e2bd84(h_cm * h_cm), 1176256512u);
        uint32_t bmi_f = fn_01e2b3c2(w_f, h2_f);

        uint32_t age = (uint32_t)user[2];
        uint32_t age_f;
        if (age < 30u) {
            age_f = 1106247680u;
        } else {
            age_f = fn_01e2bd84((age < 70u) ? age : 70u);
        }

        int32_t bmi_lt185 = fn_01e2b08e(bmi_f, 1099956224u);
        int32_t bmi_gt295 = fn_01e2b092(bmi_f, 1105985536u);
        uint32_t sex = (uint32_t)user[3];
        uint32_t k_bmi = (sex != 0u) ? 1073322394u : 1074329027u;
        uint32_t bmi_c = (bmi_gt295 > 0) ? 1105985536u : bmi_f;
        uint32_t bmi_adj = (bmi_lt185 < 0) ? 0u : fn_01e2ad0c(bmi_c, 3247439872u);
        uint32_t t_bmi = fn_01e2b95c(bmi_adj, k_bmi);
        uint32_t age_off = fn_01e2ad0c(age_f, 3253731328u);
        uint32_t k_age = (sex != 0u) ? 1062501089u : 1058642330u;
        uint32_t score = fn_01e2ad0c(fn_01e2b95c(age_off, k_age), t_bmi);

        uint32_t hr_adj;
        if (fn_01e2aff2(hr_f, 1120403456u) <= 0) {
            hr_adj = fn_01e2b95c(fn_01e2ad0c(hr_f, 3265921024u), 1051931443u);
        } else if (fn_01e2aff2(hr_f, 1123024896u) <= 0) {
            hr_adj = fn_01e2ad0c(
                fn_01e2b95c(fn_01e2ad0c(hr_f, 3267887104u), 1058642330u),
                1083283866u);
        } else {
            hr_adj = fn_01e2ad0c(
                fn_01e2b95c(fn_01e2ad0c(hr_f, 3270508544u), 1045220557u),
                1101293158u);
        }

        uint32_t cal_s = (st[59] != 0u) ? *(uint32_t *)(void *)(st + 32u) : 0u;
        uint32_t cal_d = (st[59] != 0u) ? *(uint32_t *)(void *)(st + 36u) : 0u;

        uint32_t sbp_raw;
        uint32_t dbp_raw;
        if (sex == 0u) {
            uint32_t c2, c1, c0;
            if (age < 31u) {
                c2 = 996929018u;
                c1 = 1061100192u;
                c0 = 1121524122u;
            } else if (age < 46u) {
                c2 = 1011558751u;
                c1 = 1058476235u;
                c0 = 1121289503u;
            } else {
                c2 = 3173250687u;
                c1 = 1080331076u;
                c0 = 1116046623u;
            }
            uint32_t q = fn_01e2b95c(score, fn_01e2b95c(score, c2));
            uint32_t lin = fn_01e2b95c(score, c1);
            uint32_t base = fn_01e2ad0c(cal_s, fn_01e2ad0c(c0, fn_01e2ad0c(q, lin)));
            uint32_t jitter = fn_01e2b3c2(fn_01e2b602(fn_01e2a99e() % 5), 1092616192u);
            sbp_raw = fn_01e2ad0c(hr_adj, fn_01e2ad0c(base, jitter));
            *sbp_out = sbp_raw;
            dbp_raw = fn_01e2ad0c(
                cal_d, fn_01e2ad0c(1030016373u, fn_01e2b95c(sbp_raw, 1059620441u)));
        } else {
            uint32_t poly;
            if (age <= 35u) {
                uint32_t q = fn_01e2b95c(score, fn_01e2b95c(score, 3164209781u));
                poly = fn_01e2ad0c(
                    fn_01e2ad0c(fn_01e2b95c(score, 1060330118u), q), 1120441467u);
            } else if (age <= 50u) {
                uint32_t q = fn_01e2b95c(score, fn_01e2b95c(score, 1023329645u));
                poly = fn_01e2ad0c(
                    fn_01e2ad0c(q, fn_01e2b95c(score, 3201176699u)), 1121753498u);
            } else if (age <= 60u) {
                uint32_t q = fn_01e2b95c(score, fn_01e2b95c(score, 3178109369u));
                poly = fn_01e2ad0c(
                    fn_01e2ad0c(fn_01e2b95c(score, 1085397795u), q), 1100375654u);
            } else {
                uint32_t q = fn_01e2b95c(score, fn_01e2b95c(score, 3182649955u));
                poly = fn_01e2ad0c(
                    fn_01e2ad0c(fn_01e2b95c(score, 1091262480u), q), 3261949542u);
            }
            uint32_t base = fn_01e2ad0c(cal_s, poly);
            uint32_t jitter = fn_01e2b3c2(fn_01e2b602(fn_01e2a99e() % 5), 1092616192u);
            sbp_raw = fn_01e2ad0c(hr_adj, fn_01e2ad0c(base, jitter));
            *sbp_out = sbp_raw;
            dbp_raw = fn_01e2ad0c(
                cal_d, fn_01e2ad0c(1100118753u, fn_01e2b95c(sbp_raw, 1057033395u)));
        }

        *dbp_out = dbp_raw;

        if (st[59] == 0u) {
            uint32_t s = *sbp_out;
            uint32_t d = dbp_raw;
            switch (st[56]) {
            case 0u:
                if (fn_01e2b08e(s, 1119092736u) >= 0) {
                    uint32_t ns = fn_01e2ad0c(
                        fn_01e2b95c(fn_01e2ad0c(s, 3265921024u), 1056964608u),
                        1118437376u);
                    d = fn_01e2ad0c(d, fn_01e2b3c2(fn_01e2baa6(ns, s), 1077936128u));
                    s = ns;
                }
                break;
            case 1u:
                if (fn_01e2b032(s, 1119092736u) < 0 ||
                    fn_01e2aff2(s, 1124859904u) >= 1) {
                    uint32_t ns = fn_01e2ad0c(
                        fn_01e2b95c(fn_01e2ad0c(s, 3269853184u), 1056964608u),
                        1122369536u);
                    d = fn_01e2ad0c(d, fn_01e2b3c2(fn_01e2baa6(ns, s), 1077936128u));
                    s = ns;
                }
                break;
            case 2u:
                if (fn_01e2b092(s, 1124859904u) < 1 ||
                    fn_01e2aff2(s, 1126170624u) >= 1) {
                    uint32_t ns = fn_01e2ad0c(
                        fn_01e2b3c2(s, 1077936128u), 1120403456u);
                    d = fn_01e2ad0c(d, fn_01e2b3c2(fn_01e2baa6(ns, s), 1077936128u));
                    s = ns;
                }
                break;
            case 3u:
                if (fn_01e2b092(s, 1126170624u) < 1 ||
                    fn_01e2aff2(s, 1127481344u) >= 1) {
                    uint32_t ns = fn_01e2ad0c(
                        fn_01e2b3c2(s, 1077936128u), 1122107392u);
                    d = fn_01e2ad0c(d, fn_01e2b3c2(fn_01e2baa6(ns, s), 1077936128u));
                    s = ns;
                }
                break;
            case 4u:
                if (fn_01e2b092(s, 1127481344u) <= 0) {
                    uint32_t ns = fn_01e2ad0c(
                        fn_01e2b3c2(s, 1077936128u), 1123811328u);
                    d = fn_01e2ad0c(d, fn_01e2b3c2(fn_01e2baa6(ns, s), 1077936128u));
                    s = ns;
                }
                break;
            default:
                break;
            }
            *sbp_out = s;
            *dbp_out = d;
        }

        uint32_t ds = fn_01e2b602(fn_01e2a99e() % 5);
        *sbp_out = fn_01e2baa6(*sbp_out, ds);
        uint32_t dd = fn_01e2b602(fn_01e2a99e() % 3);
        dbp_val = fn_01e2baa6(*dbp_out, dd);
    }

clamp_bp:
    *dbp_out = dbp_val;
    {
        uint32_t s = *sbp_out;
        uint32_t d = dbp_val;
        if (fn_01e2b092(s, 1132068864u) <= 0 &&
            fn_01e2b08e(s, 1114636288u) >= 0 &&
            fn_01e2b092(d, 1125515264u) <= 0 &&
            fn_01e2b08e(d, 1106247680u) > -1) {
            return 1u;
        }
        if (fn_01e2b092(s, 1132068864u) > 0) {
            *sbp_out = 1132068864u;
            d = *dbp_out;
        } else if (fn_01e2b08e(s, 1114636288u) <= -1) {
            *sbp_out = fn_01e2b602((fn_01e2a99e() % 5) + 60);
            d = *dbp_out;
        }
        if (fn_01e2b092(d, 1125515264u) >= 1) {
            *dbp_out = 1125515264u;
            return 1u;
        }
        if (fn_01e2b08e(d, 1106247680u) <= -1) {
            *dbp_out = fn_01e2b602((fn_01e2a99e() % 5) + 30);
        }
        return 1u;
    }
}

/* =========================================================================
 * 47, 48, 49. fn_01e088ee, fn_01e08902, fn_01e08916 — sensor mutex & read
 * ========================================================================= */
void fn_01e088ee(void)
{
    void *lock = *(void **)(void *)(g_ram_38b0 + 160u);
    if (lock != NULL) {
        fn_01e040ba(lock);
    }
}

void fn_01e08902(void)
{
    void *lock = *(void **)(void *)(g_ram_38b0 + 160u);
    if (lock != NULL) {
        fn_01e0415a(lock);
    }
}

uint32_t fn_01e08916(void)
{
    fn_01e088ee();
    uint8_t *p = *(uint8_t **)(void *)(g_ram_3ab0 + 300u);
    uint32_t val = (p != NULL) ? (uint32_t)*(uint16_t *)(void *)(p + 196u) : 0u;
    fn_01e08902();
    return val;
}

/* =========================================================================
 * 50, 51, 52. C22: fn_01e08934 (absorbs fn_01e08950, fn_01e08e5a)
 * ========================================================================= */
static void tk5_meas_minmax_u8(uint8_t *slot, uint8_t val, uint32_t last_off)
{
    slot[0] = val;
    slot[last_off] = val;
    if (slot[1] <= val) {
        slot[1] = val;
    }
    uint8_t mn = (slot[2] == 0u) ? val : slot[2];
    if ((uint8_t)(val - 1u) < mn) {
        mn = val;
    }
    slot[2] = mn;
}

void fn_01e08934(uint32_t evt_id, const uint8_t *data)
{
    uint32_t (*hook)(uint32_t, const uint8_t *) =
        *(uint32_t (**)(uint32_t, const uint8_t *))(void *)(g_ram_38b0 + 256u);
    if (hook != NULL && hook(evt_id, data) != 0u) {
        return;
    }
    if (evt_id > 32u) {
        return;
    }

    uint8_t *m = g_ram_4400;
    uint8_t *algo = g_ram_4a70;
    uint8_t *ea = g_ram_3ea0;

    switch (evt_id) {
    case 0u: {
        uint32_t flags = *(uint32_t *)(void *)(m + 264u);
        if ((flags & 4096u) != 0u) {
            return;
        }
        uint8_t hr = data[10];
        tk5_meas_minmax_u8(m + 280u, hr, 13u);
        if (fn_01e08106() == 0u) {
            m[334] = 1u;
        }
        if ((flags & 8u) != 0u) {
            tk5_meas_minmax_u8(m + 303u, data[16], 3u);
        }
        if ((flags & 5u) == 5u) {
            uint32_t spo2 = (uint32_t)data[13];
            if (spo2 <= 94u) {
                spo2 = fn_01e08124((uint32_t)hr);
            }
            tk5_meas_minmax_u8(m + 299u, (uint8_t)spo2, 3u);
        }
        if (*(uint32_t *)(void *)(m + 276u) != 2u) {
            *(uint32_t *)(void *)(m + 368u) = 3u;
            return;
        }
        int32_t cnt = *(int32_t *)(void *)(m + 324u) + 1;
        *(int32_t *)(void *)(m + 324u) = cnt;
        if (cnt >= 2) {
            uint32_t (*cb196)(uint32_t, uint32_t) =
                *(uint32_t (**)(uint32_t, uint32_t))(void *)(algo + 196u);
            if (cb196 != NULL) {
                m[294] = (uint8_t)(cb196((uint32_t)hr, (uint32_t)m[294]) ^ 1u);
                cnt = *(int32_t *)(void *)(m + 324u);
            }
        }
        if (cnt >= 4 && (*(const uint16_t *)(const void *)(data + 8u) > 2u ||
                         fn_01e08106() == 0u)) {
            /* Absorbed fn_01e08e5a */
            if (m[341] == 0u) {
                *(uint32_t *)(void *)(m + 368u) = 4u;
            }
            if (m[338] != 0u && m[344] != 0u) {
                uint8_t hr0 = m[280];
                uint32_t sbp_f = 0u;
                uint32_t dbp_f = 0u;
                fn_01e08194();
                (void)fn_01e08286(fn_01e2bd84((uint32_t)hr0), &sbp_f, &dbp_f);
                m[303] = data[16];
                m[306] = data[16];
                uint32_t sbp = fn_01e2bd22(sbp_f);
                m[295] = (uint8_t)sbp;
                m[297] = (uint8_t)sbp;
                uint32_t dbp = fn_01e2bd22(dbp_f);
                m[296] = (uint8_t)dbp;
                m[298] = (uint8_t)dbp;
                uint32_t spo2 = (uint32_t)data[13];
                if (spo2 <= 94u) {
                    spo2 = fn_01e08124((uint32_t)m[280]);
                }
                m[299] = (uint8_t)spo2;
                m[302] = (uint8_t)spo2;
                void (*cb172)(uint32_t) =
                    *(void (**)(uint32_t))(void *)(algo + 172u);
                if (cb172 != NULL) {
                    cb172((uint32_t)hr0);
                }
                void (*cb168)(uint32_t, uint32_t, uint32_t) =
                    *(void (**)(uint32_t, uint32_t, uint32_t))(void *)(algo + 168u);
                if (cb168 != NULL) {
                    cb168((uint32_t)hr0, sbp, dbp);
                }
                void (*cb180)(uint8_t *) =
                    *(void (**)(uint8_t *))(void *)(algo + 180u);
                if (cb180 != NULL) {
                    cb180(m + 378u);
                }
            }
        } else {
            *(uint32_t *)(void *)(m + 368u) = 3u;
        }
        /* L_code_01e08aa2 */
        if (*(void **)(void *)(m + 260u) != NULL) {
            uint32_t snap_w[13];
            uint8_t *snap = (uint8_t *)(void *)snap_w;
            fn_01e0678a(snap);
            void (*cb260)(uint8_t *) = *(void (**)(uint8_t *))(void *)(m + 260u);
            cb260(snap);
        }
        return;
    }

    case 1u: {
        m[295] = data[11];
        m[297] = data[11];
        m[296] = data[12];
        m[298] = data[12];
        uint32_t flags = *(uint32_t *)(void *)(m + 264u);
        if ((flags & 2u) == 0u) {
            return;
        }
        int32_t cnt = *(int32_t *)(void *)(m + 324u);
        if ((flags & 64u) == 0u) {
            cnt += 1;
            *(int32_t *)(void *)(m + 324u) = cnt;
        }
        uint32_t st = 3u;
        if (cnt >= 4 && (*(const uint16_t *)(const void *)(data + 8u) > 2u ||
                         fn_01e08106() == 0u)) {
            if (m[341] != 0u) {
                goto case1_cb;
            }
            st = 4u;
        }
        *(uint32_t *)(void *)(m + 368u) = st;
    case1_cb:
        if (*(void **)(void *)(m + 260u) != NULL) {
            uint32_t snap_w[13];
            uint8_t *snap = (uint8_t *)(void *)snap_w;
            fn_01e0678a(snap);
            void (*cb260)(uint8_t *) = *(void (**)(uint8_t *))(void *)(m + 260u);
            cb260(snap);
        }
        return;
    }

    case 2u: {
        *(uint32_t *)(void *)(m + 368u) = 3u;
        tk5_meas_minmax_u8(m + 299u, data[13], 3u);
        (void)fn_01e08916();
        if ((*(uint32_t *)(void *)(m + 264u) & 4u) != 0u &&
            *(void **)(void *)(m + 260u) != NULL) {
            uint32_t snap_w[13];
            uint8_t *snap = (uint8_t *)(void *)snap_w;
            fn_01e0678a(snap);
            void (*cb260)(uint8_t *) = *(void (**)(uint8_t *))(void *)(m + 260u);
            cb260(snap);
        }
        int32_t cnt = *(int32_t *)(void *)(m + 324u) + 1;
        *(int32_t *)(void *)(m + 324u) = cnt;
        int cmp = rom_strcmp(*(const char **)(void *)(ea + 84u),
                             (const char *)ro_01e37988);
        int32_t lim = (cmp == 0) ? 5 : 3;
        uint32_t st = 3u;
        if (cnt > lim) {
            if (m[341] != 0u) {
                return;
            }
            st = 4u;
        }
        *(uint32_t *)(void *)(m + 368u) = st;
        return;
    }

    case 3u:
        *(uint32_t *)(void *)(m + 368u) = 3u;
        m[307] = data[14];
        return;

    case 4u:
    case 6u:
        m[308] = data[15];
        return;

    case 5u:
        m[307] = data[14];
        return;

    case 9u: {
        void (*cb160)(uint32_t, uint32_t) =
            *(void (**)(uint32_t, uint32_t))(void *)(algo + 160u);
        if (data[28] != 0u) {
            m[336] = 1u;
            *(uint32_t *)(void *)(m + 324u) = 0u;
            if (cb160 != NULL) {
                cb160(0u, 0u);
            }
        } else {
            m[336] = 0u;
            *(uint32_t *)(void *)(m + 324u) = 0u;
            if (cb160 != NULL) {
                cb160((uint32_t)m[337] ^ 1u, 1u);
            }
        }
        return;
    }

    case 12u: {
        void (*cb184)(uint8_t *) = *(void (**)(uint8_t *))(void *)(algo + 184u);
        if (cb184 != NULL) {
            uint32_t tmp_w[3];
            uint8_t *tmp = (uint8_t *)(void *)tmp_w;
            (void)rom_memcpy(tmp, data, 12u);
            cb184(tmp);
        }
        return;
    }

    case 13u: {
        uint32_t wstate = *(const uint32_t *)(const void *)(data + 20u);
        fn_01e03886((const char *)ro_01e36516, wstate,
                    (uint32_t)*(const uint16_t *)(const void *)(data + 8u));
        if ((wstate - 1u) < 2u) {
            if (m[342] != 0u) {
                return;
            }
            if ((m[264] & 16u) != 0u) {
                uint16_t c = (uint16_t)(*(uint16_t *)(void *)(m + 332u) + 1u);
                *(uint16_t *)(void *)(m + 332u) = c;
                if (c < 3u) {
                    return;
                }
            }
            *(uint32_t *)(void *)(m + 368u) = 5u;
            m[334] = 0u;
            fn_01e02e74();
            void (*cb160)(uint32_t, uint32_t) =
                *(void (**)(uint32_t, uint32_t))(void *)(algo + 160u);
            if (cb160 != NULL) {
                cb160(1u, (uint32_t)m[336] ^ 1u);
            }
            if (*(void **)(void *)(m + 260u) != NULL) {
                uint32_t snap_w[13];
                uint8_t *snap = (uint8_t *)(void *)snap_w;
                fn_01e0678a(snap);
                void (*cb260)(uint8_t *) = *(void (**)(uint8_t *))(void *)(m + 260u);
                cb260(snap);
            }
            uint32_t (*cb220)(void) = *(uint32_t (**)(void))(void *)(algo + 220u);
            if (cb220 != NULL) {
                uint32_t r = cb220();
                void (*cb216)(uint32_t) =
                    *(void (**)(uint32_t))(void *)(algo + 216u);
                if (cb216 != NULL && (r ^ 1u) != 0u) {
                    cb216(1u);
                }
            }
            if ((m[340] | m[338]) == 0u) {
                return;
            }
            m[340] = 0u;
            m[338] = 0u;
            void (*cb228)(const uint8_t *) =
                *(void (**)(const uint8_t *))(void *)(algo + 228u);
            if (cb228 != NULL) {
                cb228(ro_01e36528);
            }
            uint32_t (*cb200)(void) = *(uint32_t (**)(void))(void *)(algo + 200u);
            void (*cb204)(void) = *(void (**)(void))(void *)(algo + 204u);
            if (cb200 != NULL && cb204 != NULL && cb200() != 0u) {
                uint8_t c328 = (uint8_t)(m[328] + 1u);
                m[328] = c328;
                if (c328 >= 3u) {
                    cb204();
                    m[328] = 0u;
                }
            }
        } else if (wstate == 0u) {
            m[337] = 1u;
            m[334] = 1u;
            void (*cb160)(uint32_t, uint32_t) =
                *(void (**)(uint32_t, uint32_t))(void *)(algo + 160u);
            if (cb160 != NULL) {
                cb160(0u, (uint32_t)m[336] ^ 1u);
            }
            m[340] = 0u;
            uint16_t cnt = (uint16_t)(*(uint16_t *)(void *)(m + 330u) + 1u);
            *(uint16_t *)(void *)(m + 330u) = cnt;
            m[328] = 0u;
            *(uint16_t *)(void *)(m + 332u) = 0u;
            fn_01e03886((const char *)ro_01e3654f, (uint32_t)cnt);
            if (m[338] == 0u && m[339] == 0u &&
                *(uint32_t *)(void *)(m + 264u) == 0u) {
                fn_01e02e74();
            }
        }
        return;
    }

    case 17u: {
        uint32_t val = *(const uint32_t *)(const void *)(data + 0u);
        fn_01e03886((const char *)ro_01e36500, val / 100u, val % 100u,
                    (uint32_t)*(const uint16_t *)(const void *)(data + 8u));
        return;
    }

    case 21u: {
        uint8_t c344 = (uint8_t)(m[344] + 1u);
        m[344] = c344;
        if (c344 < 2u) {
            *(uint32_t *)(void *)(m + 368u) = 3u;
        } else if (m[341] == 0u) {
            *(uint32_t *)(void *)(m + 368u) = 4u;
        }
        uint8_t *dst = m + 378u;
        uint16_t h28 = *(const uint16_t *)(const void *)(data + 28u);
        *(uint16_t *)(void *)(dst + 10u) = h28;
        m[307] = (uint8_t)h28;
        const uint8_t *p = data + 32u;
        dst[0] = (uint8_t)(p[0] / 10u);
        dst[1] = (uint8_t)(p[0] % 10u);
        dst[4] = (uint8_t)(p[1] / 10u);
        dst[5] = (uint8_t)(p[1] % 10u);
        dst[2] = (uint8_t)(p[2] / 10u);
        dst[3] = (uint8_t)(p[2] % 10u);
        dst[6] = (uint8_t)(p[3] / 10u);
        dst[7] = (uint8_t)(p[3] % 10u);
        uint32_t f0 = *(const uint32_t *)(const void *)(data + 0u);
        dst[8] = (uint8_t)fn_01e2bd22(f0);
        dst[9] = (uint8_t)(fn_01e2bd22(fn_01e2b95c(f0, 1092616192u)) % 10u);
        (void)rom_memcpy(m + 390u, m + 378u, 12u);
        return;
    }

    case 22u:
        if (fn_01e08106() == 0u) {
            m[334] = 1u;
        }
        *(uint32_t *)(void *)(m + 312u) = *(const uint32_t *)(const void *)(data + 8u);
        return;

    case 26u:
        m[280] = data[10];
        m[293] = data[10];
        m[295] = data[11];
        m[297] = data[11];
        m[296] = data[12];
        m[298] = data[12];
        return;

    case 30u: {
        uint32_t id = *(const uint32_t *)(const void *)(data + 24u);
        if (id == 8u) {
            (void)rom_memcpy(ea + 128u, data, 44u);
        } else if (id == 7u) {
            (void)rom_memcpy(ea + 172u, data, 44u);
        } else if (id == 6u) {
            (void)rom_memcpy(ea + 84u, data, 44u);
        }
        void (*cb244)(const uint8_t *) =
            *(void (**)(const uint8_t *))(void *)(algo + 244u);
        if (cb244 != NULL) {
            cb244(data);
        }
        *(uint32_t *)(void *)(algo + 120u) =
            *(const uint32_t *)(const void *)(data + 12u);
        return;
    }

    case 32u: {
        void (*cb188)(uint8_t *) = *(void (**)(uint8_t *))(void *)(algo + 188u);
        if (cb188 != NULL) {
            uint32_t tmp_w[6];
            uint8_t *tmp = (uint8_t *)(void *)tmp_w;
            (void)rom_memcpy(tmp, data, 24u);
            cb188(tmp);
        }
        return;
    }

    default:
        return;
    }
}

void fn_01e08950(void) {}
void fn_01e08e5a(void) {}

/* =========================================================================
 * 53. fn_01e08efa — append 14-byte step history record (with ring rotation)
 * ========================================================================= */
void fn_01e08efa(const void *rec14)
{
    if (fn_01e0443a() == 0u) {
        return;
    }
    uint8_t *h = g_ram_29d8;
    h[1607] = 1u;
    uint32_t prev_cnt = *(uint32_t *)(void *)(h + 1344u);
    void **fpp = (void **)(void *)(g_ram_38b0 + 344u);
    fn_01e0408e(*fpp);

    uint32_t total = *(uint32_t *)(void *)(h + 1344u);
    uint32_t cur_cnt;
    if (prev_cnt < 288u) {
        cur_cnt = total;
        if (cur_cnt == 0u) {
            fn_01e04106(*fpp);
            cur_cnt = *(uint32_t *)(void *)(h + 1344u);
        }
    } else {
        uint32_t sent = *(uint32_t *)(void *)(h + 1348u);
        uint32_t keep = total - sent;
        if (keep >= 192u) {
            keep = 192u;
        }
        if (keep != 0u) {
            uint32_t drop_mod = (total - keep) % 48u;
            uint32_t bytes = keep * 14u;
            void *tmp = fn_01e32b3a(bytes);
            if (tmp == NULL) {
                fn_01e04a14();
            }
            (void)fn_01e343fe(*fpp, (int32_t)(drop_mod * 14u), 0);
            (void)fn_01e343c0(*fpp, tmp, bytes);
            fn_01e04106(*fpp);
            (void)fn_01e343fe(*fpp, 0, 0);
            (void)fn_01e344d4(*fpp, tmp, bytes);
            fn_01e32b90(tmp);
            uint32_t *hdr = (uint32_t *)(void *)(h + 1336u);
            hdr[3] = 0u;
            hdr[2] = keep;
            hdr[1] = 20u;
            hdr[0] = bytes + 20u;
            cur_cnt = keep;
        } else {
            fn_01e04106(*fpp);
            uint32_t *hdr = (uint32_t *)(void *)(h + 1336u);
            hdr[3] = 0u;
            hdr[2] = 0u;
            hdr[0] = 20u;
            hdr[1] = 20u;
            fn_01e04106(*fpp);
            cur_cnt = *(uint32_t *)(void *)(h + 1344u);
        }
    }

    (void)fn_01e343fe(*fpp, (int32_t)(cur_cnt * 14u), 0);
    (void)fn_01e344d4(*fpp, rec14, 14u);
    uint32_t *hdr = (uint32_t *)(void *)(h + 1336u);
    hdr[2] += 1u;
    hdr[0] += 14u;
    fn_01e0480e();
    h[1607] = 0u;
}

/* =========================================================================
 * 54. fn_01e09006 — allocate sleep session buffer & emit start event
 * ========================================================================= */
void fn_01e09006(uint32_t ts)
{
    *(uint16_t *)(void *)(g_ram_454a + 0u) =
        (uint16_t)(*(uint16_t *)(void *)(g_ram_454a + 0u) + 1u);
    *(uint16_t *)(void *)(g_ram_454a + 2u) = 0u;

    if ((((ts % 86400u) + 4294924096u) >> 7) <= 224u) {
        uint32_t dt_w[2];
        uint32_t dt2_w[2];
        uint8_t *dt = (uint8_t *)(void *)dt_w;
        uint8_t *dt2 = (uint8_t *)(void *)dt2_w;
        fn_01e03d44(dt, ts);
        dt[4] = 12u;
        dt[5] = 0u;
        dt[6] = 0u;
        (void)rom_memcpy(dt2, dt, 8u);
        ts = fn_01e03c56(dt2);
    }

    uint8_t *s = g_ram_253c;
    if (*(uint32_t *)(void *)(s + 788u) != 0u) {
        return;
    }

    uint8_t *blk = s + 788u;
    (void)rom_memset(blk + 28u, 0, 20u);
    *(uint32_t *)(void *)(blk + 4u) = 50u;
    *(uint32_t *)(void *)(blk + 8u) = 0u;
    *(uint32_t *)(void *)(blk + 12u) = 0u;
    *(uint32_t *)(void *)(blk + 16u) = 0u;
    *(uint16_t *)(void *)(blk + 40u) = 65535u;
    *(uint32_t *)(void *)(blk + 20u) = 0u;
    *(uint32_t *)(void *)(blk + 24u) = *(uint32_t *)(void *)(s + 552u);
    void *buf = fn_01e32b3a(400u);
    *(void **)(void *)(blk + 0u) = buf;
    if (buf == NULL) {
        fn_01e042ba();
    }
    fn_01e04db2(ts);
    uint32_t evt[3];
    evt[0] = 3u;
    evt[1] = 0u;
    evt[2] = ts;
    fn_01e04fb2(evt);
}

/* =========================================================================
 * 55 & 56. C23: fn_01e090bc (absorbs fn_01e0917a) — 1-min step & sleep tick
 * ========================================================================= */
void fn_01e090bc(void)
{
    uint8_t *s = g_ram_253c;
    if (s[1085] == 0u) {
        return;
    }
    uint32_t idx = (uint32_t)s[556];
    uint32_t steps = *(uint32_t *)(void *)(s + 552u);
    *(uint32_t *)(void *)(s + 560u + (idx << 2)) = steps;
    uint8_t next = (uint8_t)(idx + 1u);
    s[556] = (next > 19u) ? 0u : next;

    if (fn_01e0443a() != 0u) {
        uint32_t ts = fn_01e04076();
        uint32_t interval = (uint32_t)*(uint16_t *)(void *)(g_ram_29d8 + 280u);
        if (((ts / 60u) % interval) == 0u) {
            uint32_t cur_steps = *(uint32_t *)(void *)(s + 552u);
            uint32_t diff = cur_steps - *(uint32_t *)(void *)(s + 840u);
            if (diff != 0u) {
                uint8_t *rec = s + 844u;
                *(uint32_t *)(void *)(rec + 8u) = ts - 1800u;
                *(uint32_t *)(void *)(rec + 12u) = ts;
                *(uint16_t *)(void *)(rec + 16u) = (uint16_t)diff;
                uint32_t dcal = fn_01e2bd22(
                    fn_01e2baa6(*(uint32_t *)(void *)(s + 640u),
                                *(uint32_t *)(void *)(rec + 0u)));
                *(uint16_t *)(void *)(rec + 18u) = (uint16_t)dcal;
                uint32_t ddist = fn_01e2bd22(
                    fn_01e2baa6(*(uint32_t *)(void *)(s + 644u),
                                *(uint32_t *)(void *)(rec + 4u)));
                *(uint16_t *)(void *)(rec + 20u) = (uint16_t)ddist;
                fn_01e08efa(rec + 8u);
                cur_steps = *(uint32_t *)(void *)(s + 552u);
            }
            *(uint32_t *)(void *)(s + 840u) = cur_steps;
            *(uint32_t *)(void *)(s + 844u) = *(uint32_t *)(void *)(s + 640u);
            *(uint32_t *)(void *)(s + 848u) = *(uint32_t *)(void *)(s + 644u);
        }
    } else {
        *(uint32_t *)(void *)(s + 840u) = steps;
    }

    if (fn_01e0443a() == 0u) {
        return;
    }
    uint32_t dt_w[2];
    fn_01e03e54((uint8_t *)(void *)dt_w);
    uint32_t ts = fn_01e04076();
    if (*(uint32_t *)(void *)(s + 788u) != 0u) {
        return;
    }

    /* Absorbed fn_01e0917a */
    const uint8_t *msg;
    if ((((ts % 86400u) - 28800u) >> 6) <= 674u) {
        if (fn_01e042d0() == 0u) {
            return;
        }
        msg = ro_01e36604;
    } else {
        uint32_t dsteps = *(uint32_t *)(void *)(s + 552u) -
                          *(uint32_t *)(void *)(s + 812u);
        if (dsteps < 101u) {
            return;
        }
        if (fn_01e042d0() == 0u) {
            return;
        }
        msg = ro_01e3661f;
    }
    fn_01e041a0((const char *)msg);
    fn_01e09006(fn_01e04076());
}

void fn_01e0917a(void) {}

#else /* TK5_HOST_TEST */

typedef int tk5_ycbt_adv_meas_host_stub_t;

#endif /* !TK5_HOST_TEST */
