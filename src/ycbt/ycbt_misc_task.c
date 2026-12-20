/*
 * TK5-CFW Phase 3 — TU00 Slice S08 (0x01e0b0fa..0x01e0cc0c, 40 gates).
 *
 * Covers:
 *   - SAR/ADC MMIO spin + battery calibration init (fn_01e0b0fa, fn_01e0b114,
 *     fn_01e0b174)
 *   - Measurement timer / indirect callback dispatch (fn_01e0b20c, fn_01e0b23a,
 *     absorbed C27 fn_01e0b254)
 *   - misc_task main event loop + usage-log / synthetic-record generator
 *     (fn_01e0b256, absorbed C28 fn_01e0c39c, fn_01e0c3a4)
 *   - BLE GATT service callbacks, notification handlers, low-battery timer,
 *     mock live-HR/BP/health feed, sensor/algo registry & ioctl
 *     (fn_01e0c3ba..fn_01e0cc0c, absorbed C29 fn_01e0c660, C30 fn_01e0c844)
 *
 * Already-replaced gates in this address span (defined in src/power/fuel_lut.c)
 * are intentionally omitted: fn_01e0c47c, fn_01e0c4ea, fn_01e0c4ee, fn_01e0c4fe,
 * fn_01e0c574, fn_01e0c5a0, fn_01e0c84c, fn_01e0cbd2, fn_01e0cbde, fn_01e0cbe2,
 * fn_01e0cbea, fn_01e0cbfa.
 */

#include <stddef.h>
#include <stdint.h>

#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

/* --------------------------------------------------------------------------
 * External firmware functions
 * -------------------------------------------------------------------------- */
extern void     fn_01e0028e(uint32_t ch);
extern uint32_t fn_01e002da(uint32_t ref_avg, uint32_t ch_avg);
extern void     fn_01e00e44(uint32_t ms);
extern void     fn_01e00e50(uint32_t msg);
extern void     fn_01e023ae(void);
extern void     fn_01e02e74(void);
extern void     fn_01e03886(const char *fmt, ...);
extern uint32_t fn_01e03c56(const void *dt8);
extern void     fn_01e03d44(void *dt8_out, uint32_t epoch);
extern uint32_t fn_01e03e6c(void);
extern void     fn_01e03eba(void);
extern void     fn_01e04026(uint32_t ts);
extern uint32_t fn_01e04076(void);
extern uint32_t fn_01e040ae(void);
extern void     fn_01e04164(uint32_t id, const void *buf, uint32_t len);
extern void     fn_01e041a0(const char *fmt, ...);
extern uint32_t fn_01e0443a(void);
extern int32_t  fn_01e04446(void *buf, uint32_t id, uint32_t len);
extern uint32_t fn_01e04474(const void *buf, uint32_t len, uint32_t seed);
extern void     fn_01e044b0(uint32_t idx);
extern void     fn_01e046ca(void);
extern void     fn_01e04716(uint32_t kind);
extern void     fn_01e04822(void);
extern void     fn_01e04a18(void *hdr, void *segs, uint32_t seg_count);
extern void     fn_01e04c64(void);
extern void     fn_01e04c68(void);
extern void     fn_01e04d9a(void);
extern void     fn_01e05908(void);
extern void     fn_01e05a24(void);
extern void     fn_01e05af2(void);
extern void     fn_01e05b9c(uint32_t val);
extern void     fn_01e05cae(uint32_t arg);
extern void     fn_01e05cde(uint32_t arg);
extern uint32_t fn_01e05d82(void);
extern void     fn_01e05ef6(uint32_t evt, const void *data, uint32_t len);
extern void     fn_01e06722(uint32_t evt, const void *data, uint32_t len);
extern void     fn_01e06756(uint32_t evt, const void *data, uint32_t len);
extern void     fn_01e0684c(uint32_t val, uint8_t *out3);
extern void     fn_01e068dc(uint32_t id, uint32_t enable);
extern void     fn_01e06ed0(uint32_t handle);
extern void     fn_01e075f4(void);
extern uint32_t fn_01e0774a(void);
extern void     fn_01e07922(uint32_t arg);
extern uint32_t fn_01e07d24(uint32_t a, uint32_t b, uint32_t c, uint32_t d);
extern void     fn_01e07fe0(void *slot, const void *name, uint32_t a2,
                            uint32_t period_ms, uint32_t a4, void (*cb)(void));
extern uint32_t fn_01e08106(void);
extern void     fn_01e08286(uint32_t hr_f32, uint32_t *sbp_f32, uint32_t *dbp_f32);
extern void     fn_01e088ee(void);
extern void     fn_01e08902(void);
extern void     fn_01e08efa(const void *rec);
extern uint32_t fn_01e092b8(void);
extern uint32_t fn_01e092f0(const void *buf, uint32_t len, uint32_t seed);
extern void     fn_01e09342(void);
extern uint32_t fn_01e09590(void);
extern void     fn_01e09bd4(void);
extern uint32_t fn_01e0a358(const void *path);
extern void     fn_01e0a388(void *ptr);
extern void     fn_01e0a3a6(void);
extern void     fn_01e0a3d6(void);
extern void     fn_01e0a448(void);
extern uint32_t fn_01e0a550(void);
extern uint32_t fn_01e0a562(void);
extern uint32_t fn_01e0a56e(void);
extern void     fn_01e0a578(uint32_t mask);
extern void     fn_01e0a59e(uint32_t kind);
extern void     fn_01e0a5fc(void);
extern uint32_t fn_01e0a65c(void *hdr, void *segs, uint32_t stage,
                            uint32_t ts, uint32_t dur);
extern void     fn_01e0a6f2(uint32_t a0, uint32_t hr, uint32_t ts);
extern void     fn_01e0a8ca(uint32_t a0, uint32_t sbp, uint32_t dbp,
                            uint32_t hr, uint32_t ts);
extern void     fn_01e0a9f0(const void *rec);
extern void     fn_01e0ab1a(void);
extern void     fn_01e0ab6e(const void *rec);
extern void     fn_01e0ac96(void);
extern void     fn_01e0b0c4(uint32_t ch, uint32_t val);
extern uint32_t fn_01e0c84c(void);
extern int32_t  fn_01e2a99e(void);
extern uint32_t fn_01e2ad0c(uint32_t a, uint32_t b);
extern uint32_t fn_01e2b3c2(uint32_t a, uint32_t b);
extern uint32_t fn_01e2b602(int32_t x);
extern uint32_t fn_01e2b95c(uint32_t a, uint32_t b);
extern uint32_t fn_01e2bd22(uint32_t f);
extern uint32_t fn_01e2bd84(uint32_t u);
extern int32_t  fn_01e2c338(uint32_t op, uint32_t argc, ...);
extern uint32_t fn_01e3253c(void *priv, void (*cb)(void), uint32_t ms);
extern void     fn_01e32590(uint32_t id);
extern uint32_t fn_01e32592(void *priv, void (*cb)(void), uint32_t ms);
extern void     fn_01e325a0(uint32_t id);
extern void     fn_01e32622(uint32_t id, uint32_t ms);
extern void     fn_01e343c0(uint32_t fh, void *buf, uint32_t len);
extern void     fn_01e343fe(uint32_t fh, uint32_t off, uint32_t whence);
extern void     fn_01e344d4(uint32_t fh, const void *buf, uint32_t len);
extern void     fn_01e352c6(char *dst, const char *fmt, ...);
extern void     fn_01e41a8a(void *mac_out);

/* --------------------------------------------------------------------------
 * External rodata symbols
 * -------------------------------------------------------------------------- */
extern const char    ro_01e3645e[];
extern const char    ro_01e365c0[];
extern const char    ro_01e365ed[];
extern const char    ro_01e36a7c[];
extern const char    ro_01e36a81[];
extern const char    ro_01e36a86[];
extern const char    ro_01e36a8d[];
extern const char    ro_01e36a91[];
extern const char    ro_01e36a95[];
extern const char    ro_01e36a99[];
extern const char    ro_01e36aa0[];
extern const char    ro_01e36ac2[];
extern const char    ro_01e36afc[];
extern const char    ro_01e36b39[];
extern const char    ro_01e36b6d[];
extern const char    ro_01e36c84[];
extern const char    ro_01e36c9a[];
extern const char    ro_01e36cb3[];
extern const char    ro_01e36cd2[];
extern const char    ro_01e36cf2[];
extern const char    ro_01e36d14[];
extern const char    ro_01e36d32[];
extern const char    ro_01e36d56[];
extern const char    ro_01e36d74[];
extern const char    ro_01e36dc1[];
extern const char    ro_01e36de3[];
extern const char    ro_01e36df7[];
extern const char    ro_01e36e11[];
extern const char    ro_01e36e33[];
extern const char    ro_01e36e47[];
extern const char    ro_01e36e8f[];
extern const char    ro_01e36eb9[];
extern const char    ro_01e36ed5[];
extern const char    ro_01e37131[];
extern const char    ro_01e37142[];
extern const char    ro_01e37167[];
extern const char    ro_01e37245[];
extern const char    ro_01e3726a[];
extern const char    ro_01e3728a[];
extern const char    ro_01e372a5[];
extern const char    ro_01e37308[];
extern const char    ro_01e3732e[];
extern const char    ro_01e3734c[];
extern const char    ro_01e3736a[];
extern const char    ro_01e3737c[];
extern const char    ro_01e373a6[];
extern const char    ro_01e377b4[];
extern const uint8_t ro_01e38632[];
extern const uint8_t ro_01e38688[];
extern const uint8_t ro_01e3881c[];
extern const uint8_t ro_01e39174[];
extern const uint8_t ro_01e39394[];
extern const uint8_t ro_01e39668[];
extern const uint8_t ro_01e39698[];
extern const uint8_t ro_01e396c0[];
extern const uint8_t ro_01e396f0[];
extern const uint8_t ro_01e39738[];
extern const uint8_t ro_01e39848[];
extern const uint8_t ro_01e39870[];
extern const uint8_t ro_01e39a7c[];
extern const uint8_t ro_01e39aa4[];

/* Forward declarations for internal callbacks referenced before definition */
void fn_01e0c3a4(void);
void fn_01e0c4a2(void);
void fn_01e0c4e4(void);
void fn_01e0c7fc(void);

/* --------------------------------------------------------------------------
 * fn_01e0b0fa / tk5_delay_mmio_spin_b0fa: SAR ADC sample spin-wait
 * -------------------------------------------------------------------------- */
uint32_t fn_01e0b0fa(void)
{
    volatile uint32_t *adc = (volatile uint32_t *)(uintptr_t)0x001e3100u;
    while ((int8_t)(uint8_t)adc[0] >= 0) {
    }
    uint32_t val = adc[1];
    __asm__ volatile("nop");
    adc[0] |= 64u;
    return (uint32_t)(uint16_t)val;
}
uint32_t tk5_delay_mmio_spin_b0fa(void) __attribute__((alias("fn_01e0b0fa")));

/* --------------------------------------------------------------------------
 * fn_01e0b114: sample ref ch13 (10x) & target ch (10x), pass averages to 02da
 * -------------------------------------------------------------------------- */
uint32_t fn_01e0b114(uint32_t ch)
{
    uint32_t ref_sum = 0u;
    uint32_t ch_sum  = 0u;
    uint32_t i;

    fn_01e0b0c4(13u, 20u);
    fn_01e0028e(13u);
    for (i = 0u; i < 10u; i++) {
        ref_sum += fn_01e0b0fa();
        fn_01e023ae();
    }
    fn_01e0b0c4(13u, 500u);

    fn_01e0b0c4(ch, 20u);
    fn_01e0028e(ch);
    for (i = 0u; i < 10u; i++) {
        ch_sum += fn_01e0b0fa();
        fn_01e023ae();
    }
    fn_01e0b0c4(ch, 500u);

    return fn_01e002da(ref_sum / 10u, ch_sum / 10u);
}

/* --------------------------------------------------------------------------
 * fn_01e0b174: battery calibration + 10s poll timer init
 * -------------------------------------------------------------------------- */
void fn_01e0b174(void)
{
    uint8_t *b10 = g_ram_0b10;
    uint32_t tmp = 0u;

    if (*(uint32_t *)(void *)(b10 + 20u) == 0xffffffffu) {
        if (fn_01e04446(&tmp, 36u, 4u) >= 1) {
            *(uint32_t *)(void *)(b10 + 20u) = tmp;
        }
    }

    fn_01e07922(0u);
    (void)fn_01e0b114(327693u);

    uint8_t *s38 = g_ram_38b0;
    if (*(uint32_t *)(void *)(s38 + 196u) == 0u) {
        *(uint32_t *)(void *)(s38 + 196u) =
            fn_01e3253c(NULL, (void (*)(void))fn_01e07922, 10000u);
    }

    uint8_t *s3c = g_ram_3cb0;
    for (uint32_t i = 0u; i < 5u; i++) {
        s3c[44] = 0u;
        b10[1]  = (uint8_t)fn_01e0774a();
    }

    uint32_t tid = *(uint32_t *)(void *)(s38 + 188u);
    if (tid != 0u) {
        fn_01e32622((uint16_t)tid, 10000u);
    } else {
        *(uint32_t *)(void *)(s38 + 188u) =
            fn_01e3253c(NULL, fn_01e075f4, 10000u);
    }
}

/* --------------------------------------------------------------------------
 * fn_01e0b20c / tk5_meas_call_3253c: stop measurement timer & clear callback
 * -------------------------------------------------------------------------- */
void fn_01e0b20c(void)
{
    uint16_t tid = *(uint16_t *)(void *)g_ram_32e8;
    if (tid != 0u) {
        fn_01e32590((uint32_t)tid);
        *(uint16_t *)(void *)g_ram_32e8 = 0u;
        *(uint16_t *)(void *)g_ram_32ec = 0u;
        *(uint32_t *)(void *)g_ram_32f0 = 0u;
        fn_01e0a578(4096u);
    }
}
void tk5_meas_call_3253c(void) __attribute__((alias("fn_01e0b20c")));

/* --------------------------------------------------------------------------
 * fn_01e0b23a (+ C27 fn_01e0b254): dispatch measurement tick callback
 * -------------------------------------------------------------------------- */
void fn_01e0b23a(void)
{
    void (*cb)(uint32_t) = *(void (**)(uint32_t))(void *)g_ram_32f0;
    if (cb == NULL) {
        fn_01e0b20c();
        return;
    }
    uint16_t cnt = (uint16_t)(*(uint16_t *)(void *)g_ram_32ec + 1u);
    *(uint16_t *)(void *)g_ram_32ec = cnt;
    cb((uint32_t)cnt);
}

void fn_01e0b254(void)
{
    fn_01e0b20c();
}

/* --------------------------------------------------------------------------
 * Helper for fn_01e0b256: append reset-reason token to 40-byte stack buffer
 * -------------------------------------------------------------------------- */
static void append_rst_tag(char *buf, const char *tag)
{
    uint32_t len = rom_strlen(buf);
    fn_01e352c6(buf + len, ro_01e36a81, tag);
}

/* --------------------------------------------------------------------------
 * fn_01e0b256 (+ C28 fn_01e0c39c): misc_task entry & infinite event loop
 * -------------------------------------------------------------------------- */
void fn_01e0b256(void)
{
    uint8_t *s38 = g_ram_38b0;
    uint32_t *fhs = (uint32_t *)(void *)(s38 + 328u);

    fhs[1] = fn_01e0a358(ro_01e36c84);
    fhs[2] = fn_01e0a358(ro_01e36c9a);
    fhs[3] = fn_01e0a358(ro_01e36cb3);
    fhs[0] = fn_01e0a358(ro_01e36cd2);
    fhs[4] = fn_01e0a358(ro_01e36cf2);
    fhs[5] = fn_01e0a358(ro_01e36d14);
    fhs[6] = fn_01e0a358(ro_01e36d32);
    fhs[7] = fn_01e0a358(ro_01e36d56);
    fhs[8] = fn_01e0a358(ro_01e36d74);

    for (uint32_t i = 0u; i < 9u; i++) {
        fn_01e044b0(i);
    }
    fn_01e00e44(200u);

    uint8_t *cfg = g_ram_29d8;
    if (cfg[1608] == 0u) {
        uint8_t *s3c = g_ram_3cb0;
        if (s3c[144] == 0u) {
            s3c[144] = 1u;
            fn_01e0a388(s3c + 132u);
        }
        if (fn_01e040ae() != 0u) {
            if (*(uint32_t *)(void *)(cfg + 340u) == 0u) {
                fn_01e0a388(cfg + 340u);
            }
            fn_01e0a3a6();
            (void)fn_01e04446(cfg, 39u, 332u);
            uint32_t crc = fn_01e04474(cfg, 328u, 0u);
            if (*(uint32_t *)(void *)cfg != 163u ||
                crc != *(uint32_t *)(void *)(cfg + 328u) ||
                cfg[324] != 0u) {
                fn_01e05a24();
                rom_memcpy(cfg, ro_01e38688, 332u);
                cfg[324] = 0u;
                *(uint32_t *)(void *)(cfg + 328u) =
                    fn_01e04474(cfg, 328u, 0u);
                fn_01e04164(39u, cfg, 332u);
                fn_01e0a3d6();
            }
            cfg[1605] = 1u;
            if (fn_01e040ae() != 0u) {
                uint8_t *s3e = g_ram_3ea0;
                (void)fn_01e04446(s3e, 40u, 40u);
                if (*(uint32_t *)(void *)s3e != 287454023u) {
                    rom_memset(s3e, 0, 40u);
                    *(uint32_t *)(void *)s3e = 287454023u;
                    fn_01e04164(40u, s3e, 40u);
                }
                s3e[34] = 0u;
            }
            fn_01e0a448();
            fn_01e03eba();
            cfg[1608] = 1u;
        } else {
            rom_memcpy(cfg, ro_01e38688, 332u);
        }
    }

    if (*(uint32_t *)(void *)(s38 + 268u) == 0u) {
        uint32_t dt_w[2];
        rom_memcpy(dt_w, ro_01e38632, 8u);
        uint32_t init_ep = fn_01e03c56(dt_w);
        *(uint32_t *)(void *)(s38 + 268u) = init_ep;
        fn_01e04026(init_ep);
    }
    s38[272] = 1u;

    if (s38[316] == 0u) {
        uint32_t last_rec_w[11];
        uint8_t *last_rec = (uint8_t *)(void *)last_rec_w;
        uint32_t cur_rec_w[11];
        uint8_t *cur_rec = (uint8_t *)(void *)cur_rec_w;
        uint32_t off = 0u;
        uint32_t cnt = 0u;
        uint32_t idx = 0u;
        int valid_any = 1;

        rom_memset(g_ram_29b0, 0, 38u);
        rom_memset(last_rec, 0, 44u);

        while (idx <= 92u) {
            rom_memset(cur_rec, 0, 44u);
            if (fn_01e040ae() == 0u) {
                valid_any = -1;
                break;
            }
            fn_01e343fe(*(uint32_t *)(void *)(s38 + 356u), off, 0u);
            fn_01e343c0(*(uint32_t *)(void *)(s38 + 356u), cur_rec, 44u);
            uint32_t crc = fn_01e04474(cur_rec, 40u, 0u);
            if (*(uint16_t *)(void *)cur_rec != 4660u ||
                crc != *(uint32_t *)(void *)(cur_rec + 40u)) {
                if (off == 0u) {
                    /* Absorbed C28 fn_01e0c39c */
                    (void)fn_01e0a550();
                    valid_any = 0;
                }
                break;
            }
            rom_memcpy(last_rec, cur_rec, 44u);
            off += 44u;
            cnt += 1u;
            idx += 1u;
        }

        if (valid_any >= 0) {
            if (valid_any > 0) {
                *(uint16_t *)(void *)(s38 + 76u) = (uint16_t)cnt;
                rom_memcpy(g_ram_29b0, last_rec + 2u, 38u);
            }
            s38[316] = 1u;
            *(uint16_t *)(void *)(s38 + 74u) = 0u;
        }
    }

    if (*(uint32_t *)(void *)(s38 + 308u) == 0u) {
        fn_01e07fe0(s38 + 308u, ro_01e36a7c, 0u, 1000u, 1u, fn_01e0c3a4);
        fn_01e06ed0(*(uint32_t *)(void *)(s38 + 308u));
    }

    {
        uint32_t rst_a = fn_01e0a562();
        uint32_t rst_b = fn_01e0a56e();
        uint32_t rst_buf_w[10];
        char *rst_buf = (char *)(void *)rst_buf_w;
        rom_memset(rst_buf, 0, 40u);

        if ((rst_b & 32u) != 0u)      append_rst_tag(rst_buf, ro_01e3645e);
        if ((rst_b & 1024u) != 0u)    append_rst_tag(rst_buf, ro_01e36a86);
        if ((rst_b & 2048u) != 0u)    append_rst_tag(rst_buf, ro_01e36a8d);
        if ((rst_b & 65536u) != 0u)   append_rst_tag(rst_buf, ro_01e36a91);
        if ((rst_b & 131072u) != 0u)  append_rst_tag(rst_buf, ro_01e36a95);
        if ((rst_b & 524288u) != 0u)  append_rst_tag(rst_buf, ro_01e377b4);
        uint32_t masked = rst_b & 1772576u;
        if ((rst_b & 1048576u) != 0u) append_rst_tag(rst_buf, ro_01e36a99);

        fn_01e041a0(ro_01e36aa0, rst_b, masked, rst_a, rst_buf);
    }
    fn_01e0a578(1024u);

    uint8_t *b10 = g_ram_0b10;
    uint8_t *s3a = g_ram_3ab0;

    for (;;) {
        uint32_t msg[16];
        fn_01e04c64();
        int ret = rom_os_taskq_pend(NULL, (int *)msg, 16);
        if (ret != 13 || msg[0] != 4u) {
            continue;
        }

        uint32_t cmd = msg[1];
        if (cmd == 37u) {
            uint16_t tid = *(uint16_t *)(void *)(b10 + 208u);
            if (tid == 0u) {
                continue;
            }
            fn_01e325a0((uint32_t)tid);
            *(uint16_t *)(void *)(b10 + 208u) = 0u;
            if (b10[228] != 0u) {
                b10[228] = 0u;
                fn_01e0b174();
                if (b10[222] != 0u && fn_01e09590() != 0u) {
                    volatile uint8_t *p = (volatile uint8_t *)(uintptr_t)0x001a181au;
                    *p = (uint8_t)(*p | 1u);
                }
            } else {
                if (fn_01e09590() == 0u) {
                    fn_01e0b174();
                } else {
                    fn_01e00e44(10u);
                    if (fn_01e09590() != 0u) {
                        fn_01e068dc(3u, 0u);
                        fn_01e068dc(4u, 0u);
                        b10[222] = 1u;
                        fn_01e068dc((b10[1] < 100u) ? 3u : 4u, 1u);
                    }
                    b10[228] = 1u;
                    volatile uint8_t *p = (volatile uint8_t *)(uintptr_t)0x001a181au;
                    *p = (uint8_t)(*p & (uint8_t)~1u);
                    *(uint16_t *)(void *)(b10 + 208u) =
                        (uint16_t)fn_01e32592(NULL, fn_01e0c4e4, 1500u);
                }
            }
        } else if (cmd == 77u) {
            fn_01e0b23a();
        } else if (cmd == 53u) {
            fn_01e0ac96();
        } else if (cmd == 75u) {
            fn_01e05af2();
        } else if (cmd == 55u) {
            uint32_t mode = *(uint32_t *)(void *)(s3a + 356u);
            if (mode == 24u) {
                fn_01e0ab1a();
            } else if (mode == 255u) {
                uint32_t cnt = *(uint32_t *)(void *)(g_ram_29d8 + 336u);
                fn_01e03886(ro_01e3728a, cnt);
                if (*(uint32_t *)(void *)(g_ram_29d8 + 336u) != 0u) {
                    fn_01e046ca();
                }
                fn_01e03886(ro_01e372a5);
            }
        } else if (cmd == 44u) {
            if (g_ram_253c[1085] != 0u) {
                fn_01e05b9c(30u);
            }
            uint32_t prev_ep = *(uint32_t *)(void *)(s38 + 268u);
            uint32_t now_ep  = fn_01e04076();
            uint16_t same_cnt = (uint16_t)(*(uint16_t *)(void *)(s38 + 68u) + 1u);
            if (prev_ep != now_ep) {
                same_cnt = 0u;
            }
            *(uint16_t *)(void *)(s38 + 68u) = same_cnt;

            uint32_t cur_ep;
            if (s38[272] != 0u) {
                cur_ep = fn_01e04076();
            } else {
                cur_ep = *(uint32_t *)(void *)(s38 + 268u) + 1u;
            }
            *(uint32_t *)(void *)(s38 + 268u) = cur_ep;

            uint32_t min_tick = 0u;
            uint32_t day_tick = 0u;
            if ((cur_ep % 60u) == 0u) {
                min_tick = 1u;
                fn_01e0a59e(1u);
                if (((cur_ep % 86400u) | (cur_ep % 3600u)) == 0u) {
                    fn_01e0a59e(3u);
                    day_tick = 1u;
                }
            }

            uint32_t last_ep = *(uint32_t *)(void *)(s38 + 276u);
            if (last_ep != 0u) {
                uint32_t dt_cur_w[2];
                uint32_t dt_old_w[2];
                uint8_t *dt_cur = (uint8_t *)(void *)dt_cur_w;
                uint8_t *dt_old = (uint8_t *)(void *)dt_old_w;
                fn_01e03d44(dt_cur, *(uint32_t *)(void *)(s38 + 268u));
                uint32_t cur_min = dt_cur[5];
                uint32_t cur_yr  = *(uint16_t *)(void *)dt_cur;
                uint32_t cur_mo  = dt_cur[2];
                uint32_t cur_day = dt_cur[3];

                fn_01e03d44(dt_old, last_ep);
                uint32_t old_yr  = *(uint16_t *)(void *)dt_old;
                uint32_t old_mo  = dt_old[2];
                uint32_t old_day = dt_old[3];

                uint32_t same_ymd = (cur_day == old_day) &&
                                    (cur_mo == old_mo) &&
                                    (cur_yr == old_yr);
                if ((same_ymd | day_tick) == 0u) {
                    fn_01e0a59e(3u);
                    fn_01e041a0(ro_01e365c0, old_yr, old_mo, old_day,
                                cur_yr, cur_mo, cur_day);
                } else {
                    uint32_t same_min = (cur_min == (uint32_t)dt_old[5]);
                    if ((same_min | min_tick) == 0u) {
                        fn_01e0a59e(1u);
                        if ((*(uint32_t *)(void *)(s38 + 268u) % 3600u) == 0u) {
                            fn_01e041a0(ro_01e365ed);
                        }
                    }
                }
            }
            *(uint32_t *)(void *)(s38 + 276u) = *(uint32_t *)(void *)(s38 + 268u);

            if (fn_01e0443a() == 0u || s38[316] == 0u) {
                continue;
            }

            uint8_t *u29 = g_ram_29b0;
            uint32_t u_dur   = *(uint32_t *)(void *)(u29 + 4u);
            uint32_t u_start = *(uint32_t *)(void *)(u29 + 0u);
            if ((u_start | u_dur) == 0u && u29[28] == 0u) {
                uint32_t ep = fn_01e04076();
                *(uint32_t *)(void *)(u29 + 0u) = ep;
                u29[28] = b10[1];
                u_dur   = *(uint32_t *)(void *)(u29 + 4u);
            }
            *(uint32_t *)(void *)(u29 + 4u) = u_dur + 1u;
            u29[29] = b10[1];
            if (fn_01e05d82() != 0u) {
                *(uint32_t *)(void *)(u29 + 20u) += 1u;
            }

            uint16_t sec_cnt = (uint16_t)(*(uint16_t *)(void *)(s38 + 74u) + 1u);
            *(uint16_t *)(void *)(s38 + 74u) = sec_cnt;
            if (sec_cnt >= 60u) {
                *(uint16_t *)(void *)(s38 + 74u) = 0u;
                if (s38[316] != 0u) {
                    int do_write = 1;
                    if (*(uint16_t *)(void *)(s38 + 76u) >= 93u) {
                        if (fn_01e0a550() != 0u) {
                            do_write = 0;
                        } else {
                            *(uint16_t *)(void *)(s38 + 76u) = 0u;
                        }
                    }
                    if (do_write) {
                        uint32_t rec_w[11];
                        uint8_t *rec = (uint8_t *)(void *)rec_w;
                        rom_memset(rec + 2u, 0, 42u);
                        *(uint16_t *)(void *)rec = 4660u;
                        rom_memcpy(rec + 2u, u29, 38u);
                        *(uint32_t *)(void *)(rec + 40u) =
                            fn_01e04474(rec, 40u, 0u);
                        if (fn_01e040ae() != 0u) {
                            uint32_t woff = (uint16_t)(
                                *(uint16_t *)(void *)(s38 + 76u) * 44u);
                            fn_01e343fe(*(uint32_t *)(void *)(s38 + 356u),
                                        woff, 0u);
                            fn_01e344d4(*(uint32_t *)(void *)(s38 + 356u),
                                        rec, 44u);
                        }
                        *(uint16_t *)(void *)(s38 + 76u) =
                            (uint16_t)(*(uint16_t *)(void *)(s38 + 76u) + 1u);
                    }
                }
            }

            if (fn_01e09590() != 0u) {
                s38[320] = 1u;
                if (*(uint32_t *)(void *)(s38 + 324u) == 0u) {
                    *(uint32_t *)(void *)(s38 + 324u) = fn_01e04076();
                }
            } else if (s38[320] != 0u) {
                if (s38[316] != 0u &&
                    (fn_01e04076() - *(uint32_t *)(void *)(s38 + 324u)) >= 601u) {
                    uint32_t dt_w[2];
                    uint8_t *dt = (uint8_t *)(void *)dt_w;
                    fn_01e03d44(dt, *(uint32_t *)(void *)(u29 + 0u));
                    fn_01e04c64();
                    fn_01e041a0(ro_01e36ac2,
                                (uint32_t)*(uint16_t *)(void *)dt,
                                (uint32_t)dt[2], (uint32_t)dt[3],
                                (uint32_t)dt[4], (uint32_t)dt[5],
                                (uint32_t)u29[28]);

                    uint32_t t_a = *(uint32_t *)(void *)(u29 + 4u);
                    uint32_t t_b = *(uint32_t *)(void *)(u29 + 8u);
                    fn_01e041a0(ro_01e36afc,
                                t_a / 3600u, (t_a % 3600u) / 60u, t_a % 60u,
                                t_b / 3600u, (t_b % 3600u) / 60u, t_b % 60u);

                    uint32_t t_c = *(uint32_t *)(void *)(u29 + 16u);
                    uint32_t t_d = *(uint32_t *)(void *)(u29 + 12u);
                    fn_01e041a0(ro_01e36b39,
                                t_c / 3600u, (t_c % 3600u) / 60u, t_c % 60u,
                                t_d / 3600u, (t_d % 3600u) / 60u, t_d % 60u);

                    uint32_t t_e = *(uint32_t *)(void *)(u29 + 20u);
                    uint32_t t_f = *(uint32_t *)(void *)(u29 + 24u);
                    uint32_t t_g = (uint32_t)*(uint16_t *)(void *)(u29 + 30u) |
                                   ((uint32_t)*(uint16_t *)(void *)(u29 + 32u) << 16);
                    fn_01e041a0(ro_01e36b6d,
                                t_e / 3600u, (t_e % 3600u) / 60u, t_e % 60u,
                                t_f,
                                t_g / 3600u, (t_g % 3600u) / 60u, t_g % 60u);

                    rom_memset(u29, 0, 38u);
                    *(uint32_t *)(void *)(u29 + 0u) = fn_01e04076();
                    u29[28] = b10[1];
                }
                if (s38[320] != 0u) {
                    s38[320] = 0u;
                    *(uint32_t *)(void *)(s38 + 324u) = 0u;
                }
            }
        } else if (cmd == 54u) {
            uint32_t mode = *(uint32_t *)(void *)(s3a + 356u);
            switch (mode) {
            case 0u: {
                if (fn_01e0443a() == 0u) {
                    fn_01e03886(ro_01e37131);
                    break;
                }
                if (*(uint16_t *)(void *)g_ram_3898 == 0u) {
                    *(uint16_t *)(void *)g_ram_3898 = 288u;
                    uint32_t ep = fn_01e04076();
                    uint32_t existing = *(uint32_t *)(void *)(g_ram_29d8 + 1344u);
                    uint32_t target   = *(uint16_t *)(void *)g_ram_3898;
                    *(uint32_t *)(void *)(s3a + 364u) = ep + 4294448896u;
                    *(uint16_t *)(void *)g_ram_389c = 0u;
                    fn_01e03886(ro_01e37142, target, existing);
                    fn_01e04716(4u);
                }
                uint16_t tid = *(uint16_t *)(void *)g_ram_3894;
                if (tid != 0u) {
                    fn_01e325a0((uint32_t)tid);
                    *(uint16_t *)(void *)g_ram_3894 = 0u;
                }
                uint32_t cur = *(uint16_t *)(void *)g_ram_389c;
                if (cur >= (uint32_t)*(uint16_t *)(void *)g_ram_3898) {
                    fn_01e03886(ro_01e37167);
                    fn_01e0a5fc();
                    break;
                }
                uint32_t rec_w[4];
                uint8_t *rec = (uint8_t *)(void *)rec_w;
                uint32_t ts = *(uint32_t *)(void *)(s3a + 364u);
                *(uint32_t *)(void *)(rec + 0u)  = ts;
                *(uint32_t *)(void *)(rec + 4u)  = ts + 1800u;
                *(uint16_t *)(void *)(rec + 8u)  = (uint16_t)(((cur * 15u) % 100u) + 200u);
                *(uint16_t *)(void *)(rec + 10u) = (uint16_t)(200u - ((cur * 5u) % 50u));
                *(uint16_t *)(void *)(rec + 12u) = (uint16_t)((cur % 15u) + 20u);
                fn_01e08efa(rec);
                *(uint32_t *)(void *)(s3a + 364u) = ts + 1800u;
                *(uint16_t *)(void *)g_ram_389c   = (uint16_t)(cur + 1u);
                *(uint16_t *)(void *)g_ram_3894   =
                    (uint16_t)fn_01e32592(NULL, fn_01e0c4a2, 10u);
                break;
            }
            case 1u: {
                if (fn_01e0443a() == 0u) {
                    fn_01e03886(ro_01e37131);
                    break;
                }
                fn_01e03886(ro_01e37245, *(uint32_t *)(void *)(g_ram_29d8 + 1384u));
                uint32_t ep   = fn_01e04076();
                uint32_t base = (ep + 4294700896u) - (ep % 86400u);
                uint32_t pat  = 22u;
                uint32_t hdr_w[5];
                uint32_t segs_w[14];
                uint8_t *hdr  = (uint8_t *)(void *)hdr_w;
                uint8_t *segs = (uint8_t *)(void *)segs_w;
                for (int32_t n = 0; n < 8; n += 2) {
                    if (pat == 22u) {
                        uint32_t t = base;
                        t = fn_01e0a65c(hdr, segs, 0u, t, 0u);
                        t = fn_01e0a65c(hdr, segs, 1u, t, 3600u);
                        t = fn_01e0a65c(hdr, segs, 5u, t, 1800u);
                        t = fn_01e0a65c(hdr, segs, 1u, t, 3600u);
                        t = fn_01e0a65c(hdr, segs, 2u, t, 1800u);
                        t = fn_01e0a65c(hdr, segs, 5u, t, 1800u);
                        t = fn_01e0a65c(hdr, segs, 1u, t, 3600u);
                        t = fn_01e0a65c(hdr, segs, 5u, t, 1800u);
                        *(uint32_t *)(void *)(hdr + 8u) = t;
                        fn_01e04a18(hdr, segs, *(uint16_t *)(void *)(hdr + 2u));

                        t = t + 3600u;
                        t = fn_01e0a65c(hdr, segs, 0u, t, 0u);
                        t = fn_01e0a65c(hdr, segs, 1u, t, 1800u);
                        t = fn_01e0a65c(hdr, segs, 6u, t, 1800u);
                        t = fn_01e0a65c(hdr, segs, 1u, t, 1800u);
                        t = fn_01e0a65c(hdr, segs, 2u, t, 1800u);
                        t = fn_01e0a65c(hdr, segs, 5u, t, 1800u);
                        t = fn_01e0a65c(hdr, segs, 1u, t, 3600u);
                        *(uint32_t *)(void *)(hdr + 8u) = t;
                        fn_01e04a18(hdr, segs, *(uint16_t *)(void *)(hdr + 2u));
                    } else {
                        uint32_t t = base + 3600u;
                        t = fn_01e0a65c(hdr, segs, 0u, t, 0u);
                        t = fn_01e0a65c(hdr, segs, 1u, t, 7200u);
                        t = fn_01e0a65c(hdr, segs, 2u, t, 3600u);
                        t = fn_01e0a65c(hdr, segs, 5u, t, 1800u);
                        t = fn_01e0a65c(hdr, segs, 6u, t, 1800u);
                        t = fn_01e0a65c(hdr, segs, 1u, t, 1800u);
                        t = fn_01e0a65c(hdr, segs, 2u, t, 1800u);
                        *(uint32_t *)(void *)(hdr + 8u) = t;
                        fn_01e04a18(hdr, segs, *(uint16_t *)(void *)(hdr + 2u));

                        t = t + 3600u;
                        t = fn_01e0a65c(hdr, segs, 0u, t, 0u);
                        t = fn_01e0a65c(hdr, segs, 1u, t, 3600u);
                        t = fn_01e0a65c(hdr, segs, 2u, t, 1800u);
                        t = fn_01e0a65c(hdr, segs, 5u, t, 1800u);
                        t = fn_01e0a65c(hdr, segs, 6u, t, 1800u);
                        t = fn_01e0a65c(hdr, segs, 1u, t, 3600u);
                        t = fn_01e0a65c(hdr, segs, 5u, t, 1800u);
                        t = fn_01e0a65c(hdr, segs, 6u, t, 1800u);
                        *(uint32_t *)(void *)(hdr + 8u) = t;
                        fn_01e04a18(hdr, segs, *(uint16_t *)(void *)(hdr + 2u));
                    }
                    pat  = (pat == 22u) ? 23u : 22u;
                    base += 86400u;
                }
                fn_01e04c68();
                fn_01e03886(ro_01e3726a);
                fn_01e0a5fc();
                break;
            }
            case 2u: {
                if (fn_01e0443a() == 0u) {
                    break;
                }
                if (*(uint16_t *)(void *)g_ram_3898 == 0u) {
                    *(uint16_t *)(void *)g_ram_3898 = 1008u;
                    uint32_t ep = fn_01e04076();
                    uint32_t existing = *(uint32_t *)(void *)(g_ram_29d8 + 1304u);
                    uint32_t target   = *(uint16_t *)(void *)g_ram_3898;
                    *(uint32_t *)(void *)(s3a + 364u) = ep + 4294362496u;
                    *(uint16_t *)(void *)g_ram_389c = 0u;
                    fn_01e03886(ro_01e36dc1, target, existing);
                    fn_01e04716(1u);
                }
                uint16_t tid = *(uint16_t *)(void *)g_ram_3894;
                if (tid != 0u) {
                    fn_01e325a0((uint32_t)tid);
                    *(uint16_t *)(void *)g_ram_3894 = 0u;
                }
                uint32_t cur = *(uint16_t *)(void *)g_ram_389c;
                if (cur >= (uint32_t)*(uint16_t *)(void *)g_ram_3898) {
                    fn_01e03886(ro_01e36df7);
                    fn_01e0a5fc();
                    break;
                }
                uint32_t ts = *(uint32_t *)(void *)(s3a + 364u);
                fn_01e0a6f2(5u, ((cur % 6u) * 10u) + 60u, ts);
                *(uint32_t *)(void *)(s3a + 364u) = ts + 600u;
                cur = (uint16_t)(cur + 1u);
                *(uint16_t *)(void *)g_ram_389c   = (uint16_t)cur;
                *(uint16_t *)(void *)g_ram_3894   =
                    (uint16_t)fn_01e32592(NULL, fn_01e0c4a2, 10u);
                if ((cur % 150u) == 0u) {
                    uint32_t tot = *(uint16_t *)(void *)g_ram_3898;
                    fn_01e03886(ro_01e36de3, (cur * 100u) / tot);
                }
                break;
            }
            case 3u: {
                if (fn_01e0443a() == 0u) {
                    break;
                }
                if (*(uint16_t *)(void *)g_ram_3898 == 0u) {
                    *(uint16_t *)(void *)g_ram_3898 = 1024u;
                    uint32_t ep = fn_01e04076();
                    uint32_t existing = *(uint32_t *)(void *)(g_ram_29d8 + 1324u);
                    uint32_t target   = *(uint16_t *)(void *)g_ram_3898;
                    *(uint32_t *)(void *)(s3a + 364u) = ep - 614400u;
                    *(uint16_t *)(void *)g_ram_389c = 0u;
                    fn_01e03886(ro_01e36e11, target, existing);
                    fn_01e04716(2u);
                }
                uint16_t tid = *(uint16_t *)(void *)g_ram_3894;
                if (tid != 0u) {
                    fn_01e325a0((uint32_t)tid);
                    *(uint16_t *)(void *)g_ram_3894 = 0u;
                }
                uint32_t cur = *(uint16_t *)(void *)g_ram_389c;
                if (cur >= (uint32_t)*(uint16_t *)(void *)g_ram_3898) {
                    fn_01e03886(ro_01e36e47);
                    fn_01e0a5fc();
                    break;
                }
                uint32_t ts = *(uint32_t *)(void *)(s3a + 364u);
                uint32_t m  = cur % 6u;
                fn_01e0a8ca(0u, (m * 10u) + 90u, (m << 3) + 60u,
                            (m * 10u) + 60u, ts);
                *(uint32_t *)(void *)(s3a + 364u) = ts + 600u;
                cur = (uint16_t)(cur + 1u);
                *(uint16_t *)(void *)g_ram_389c   = (uint16_t)cur;
                *(uint16_t *)(void *)g_ram_3894   =
                    (uint16_t)fn_01e32592(NULL, fn_01e0c4a2, 10u);
                if ((cur % 150u) == 0u) {
                    uint32_t tot = *(uint16_t *)(void *)g_ram_3898;
                    fn_01e03886(ro_01e36e33, (cur * 100u) / tot);
                }
                break;
            }
            case 21u: {
                if (fn_01e0443a() == 0u) {
                    break;
                }
                if (*(uint16_t *)(void *)g_ram_3898 == 0u) {
                    *(uint16_t *)(void *)g_ram_3898 = 504u;
                    uint32_t ep = fn_01e04076();
                    uint32_t existing = *(uint32_t *)(void *)(g_ram_29d8 + 1452u);
                    uint32_t target   = *(uint16_t *)(void *)g_ram_3898;
                    *(uint32_t *)(void *)(s3a + 364u) = ep + 4294664896u;
                    *(uint16_t *)(void *)g_ram_389c = 0u;
                    fn_01e03886(ro_01e36e8f, target, existing);
                    fn_01e04716(3u);
                }
                uint16_t tid = *(uint16_t *)(void *)g_ram_3894;
                if (tid != 0u) {
                    fn_01e325a0((uint32_t)tid);
                    *(uint16_t *)(void *)g_ram_3894 = 0u;
                }
                uint32_t cur = *(uint16_t *)(void *)g_ram_389c;
                if (cur >= (uint32_t)*(uint16_t *)(void *)g_ram_3898) {
                    fn_01e03886(ro_01e36ed5);
                    fn_01e0a5fc();
                    break;
                }
                uint32_t rec_w[5];
                uint8_t *rec = (uint8_t *)(void *)rec_w;
                rom_memset(rec, 0, 20u);
                *(uint32_t *)(void *)rec = *(uint32_t *)(void *)(s3a + 364u);
                rec[14] = 15u;
                rec[9]  = (uint8_t)((fn_01e2a99e() % 9) + 90);
                fn_01e0a9f0(rec);
                *(uint32_t *)(void *)(s3a + 364u) += 600u;
                cur = (uint16_t)(cur + 1u);
                *(uint16_t *)(void *)g_ram_389c   = (uint16_t)cur;
                *(uint16_t *)(void *)g_ram_3894   =
                    (uint16_t)fn_01e32592(NULL, fn_01e0c4a2, 10u);
                if ((cur % 150u) == 0u) {
                    uint32_t tot = *(uint16_t *)(void *)g_ram_3898;
                    fn_01e03886(ro_01e36eb9, (cur * 100u) / tot);
                }
                break;
            }
            case 22u: {
                if (fn_01e0443a() == 0u) {
                    fn_01e03886(ro_01e3736a);
                    break;
                }
                uint32_t rec_w[5];
                uint8_t *rec = (uint8_t *)(void *)rec_w;
                rom_memset(rec, 0, 20u);
                *(uint32_t *)(void *)rec = fn_01e04076();
                rec[14] = 15u;
                rec[9]  = (uint8_t)((fn_01e2a99e() % 9) + 90);
                fn_01e0a9f0(rec);
                break;
            }
            case 23u:
                break;
            case 24u: {
                if (fn_01e0443a() == 0u) {
                    fn_01e03886(ro_01e3736a);
                    break;
                }
                uint8_t *c29 = g_ram_29d8;
                fn_01e03886(ro_01e3737c, *(uint32_t *)(void *)(c29 + 1668u));
                if (*(uint32_t *)(void *)(c29 + 1668u) != 0u) {
                    fn_01e0ab1a();
                }
                uint32_t ep = fn_01e04076();
                uint32_t ts = (ep - (ep % 600u)) + 4294794496u;
                uint32_t dt_w[2];
                fn_01e03d44(dt_w, ts);

                uint32_t rec_w[7];
                uint8_t *rec = (uint8_t *)(void *)rec_w;
                uint32_t foff = 0u;
                for (uint32_t i = 0u; i < 288u; i++) {
                    rec_w[6] = 0u;
                    rec_w[5] = 0u;
                    rec_w[4] = 0u;
                    uint8_t a = (uint8_t)((i & 3u) + 1u);
                    uint8_t b = (uint8_t)(i % 9u);
                    uint8_t c = (uint8_t)((i & 3u) + 5u);
                    rec[4]  = a;
                    rec[5]  = b;
                    rec[6]  = c;
                    rec[7]  = b;
                    rec[8]  = a;
                    rec[9]  = b;
                    rec[10] = c;
                    rec[11] = b;
                    uint32_t d = i % 10u;
                    rec[12] = (uint8_t)(d + 251u);
                    rec[13] = (uint8_t)(i & 7u);
                    *(uint16_t *)(void *)(rec + 14u) = (uint16_t)(d + 30u);
                    *(uint32_t *)(void *)(rec + 0u)  = ts;
                    uint32_t crc16 = fn_01e092f0(rec, 26u, 0u);
                    rec[26] = (uint8_t)crc16;
                    rec[27] = (uint8_t)(crc16 >> 8);
                    fn_01e343fe(*(uint32_t *)(void *)(s38 + 360u), foff, 0u);
                    fn_01e344d4(*(uint32_t *)(void *)(s38 + 360u), rec, 28u);
                    foff += 28u;
                    ts   += 600u;
                }
                uint32_t *hdr29 = (uint32_t *)(void *)(g_ram_29d8 + 1660u);
                hdr29[3] = 0u;
                hdr29[2] = 288u;
                hdr29[1] = 20u;
                hdr29[0] = 8084u;
                fn_01e04822();
                fn_01e03886(ro_01e373a6);
                break;
            }
            case 25u: {
                if (fn_01e0443a() == 0u) {
                    fn_01e03886(ro_01e3736a);
                    break;
                }
                uint32_t rec_w[7];
                uint8_t *rec = (uint8_t *)(void *)rec_w;
                rom_memset(rec + 4u, 0, 24u);
                rec[8] = (uint8_t)((fn_01e2a99e() % 4) + 1);
                rec[9] = (uint8_t)(fn_01e2a99e() % 9);
                *(uint32_t *)(void *)rec = fn_01e04076();
                fn_01e0ab6e(rec);
                break;
            }
            case 255u: {
                if (fn_01e0443a() == 0u) {
                    break;
                }
                if (*(uint16_t *)(void *)g_ram_3898 == 0u) {
                    fn_01e044b0(6u);
                    uint32_t existing = *(uint32_t *)(void *)(g_ram_29d8 + 336u);
                    *(uint16_t *)(void *)g_ram_3898 = 5u;
                    *(uint16_t *)(void *)g_ram_389c = 0u;
                    fn_01e03886(ro_01e37308, existing, 5u);
                }
                uint16_t tid = *(uint16_t *)(void *)g_ram_3894;
                if (tid != 0u) {
                    fn_01e325a0((uint32_t)tid);
                    *(uint16_t *)(void *)g_ram_3894 = 0u;
                }
                uint32_t cur = *(uint16_t *)(void *)g_ram_389c;
                if (cur >= (uint32_t)*(uint16_t *)(void *)g_ram_3898) {
                    fn_01e03886(ro_01e3734c);
                    break;
                }
                uint32_t cnt29 = *(uint32_t *)(void *)(g_ram_29d8 + 336u);
                cur = (uint16_t)(cur + 1u);
                *(uint16_t *)(void *)g_ram_389c = (uint16_t)cur;
                fn_01e041a0(ro_01e3732e, cnt29, cur);
                *(uint16_t *)(void *)g_ram_3894 =
                    (uint16_t)fn_01e32592(NULL, fn_01e0c4a2, 10u);
                break;
            }
            default:
                break;
            }
            if (fn_01e05d82() != 0u) {
                fn_01e02e74();
            }
        }
    }
}

void fn_01e0c39c(void) {}

/* --------------------------------------------------------------------------
 * fn_01e0c3a4: 1s RTC tick timer callback
 * -------------------------------------------------------------------------- */
void fn_01e0c3a4(void)
{
    fn_01e00e50(44u);
    *(uint16_t *)(void *)g_ram_29ac =
        (uint16_t)(*(uint16_t *)(void *)g_ram_29ac + 1u);
}

/* --------------------------------------------------------------------------
 * fn_01e0c3ba: YCBT BLE stream reassembly & notify dispatcher
 * -------------------------------------------------------------------------- */
void fn_01e0c3ba(uint32_t evt, const void *data, uint32_t len)
{
    uint8_t *s3a = g_ram_3ab0;

    switch (evt) {
    case 1u: {
        uint8_t *ops = *(uint8_t **)(void *)(s3a + 472u);
        void *(*alloc_fn)(uint32_t) =
            *(void *(**)(uint32_t))(void *)(ops + 12u);
        void (*rx_fn)(void *) = *(void (**)(void *))(void *)(ops + 0u);
        if (alloc_fn == NULL || rx_fn == NULL) {
            return;
        }
        uint16_t total = *(uint16_t *)(void *)(s3a + 500u);
        uint8_t *buf;
        if (total == 0u) {
            uint32_t hdr_w;
            rom_memcpy(&hdr_w, data, 4u);
            total = *(uint16_t *)(void *)((uint8_t *)&hdr_w + 2u);
            *(uint16_t *)(void *)(s3a + 500u) = total;
            *(uint16_t *)(void *)(s3a + 502u) = 0u;
            buf = (uint8_t *)alloc_fn((uint32_t)total);
            *(void **)(void *)(s3a + 496u) = buf;
            total = *(uint16_t *)(void *)(s3a + 500u);
        } else {
            buf = *(uint8_t **)(void *)(s3a + 496u);
        }
        uint16_t off = *(uint16_t *)(void *)(s3a + 502u);
        int32_t  rem = (int32_t)(uint32_t)total - (int32_t)(uint32_t)off;
        uint32_t n   = (rem < (int32_t)len) ? (uint32_t)rem : len;
        rom_memcpy(buf + off, data, n);
        off = (uint16_t)(off + n);
        *(uint16_t *)(void *)(s3a + 502u) = off;
        total = *(uint16_t *)(void *)(s3a + 500u);
        if (total <= off) {
            void *pkt = *(void **)(void *)(s3a + 496u);
            ops = *(uint8_t **)(void *)(s3a + 472u);
            rx_fn = *(void (**)(void *))(void *)(ops + 0u);
            rx_fn(pkt);
            ops = *(uint8_t **)(void *)(s3a + 472u);
            void (*free_fn)(void *) = *(void (**)(void *))(void *)(ops + 16u);
            free_fn(*(void **)(void *)(s3a + 496u));
            *(uint32_t *)(void *)(s3a + 500u) = 0u;
            *(uint32_t *)(void *)(s3a + 496u) = 0u;
        }
        break;
    }
    case 2u:
        rom_memcpy(s3a + 476u, data, 1u);
        break;
    case 3u:
        rom_memcpy(s3a + 477u, data, 1u);
        break;
    case 4u:
        fn_01e09342();
        break;
    case 5u:
        fn_01e09bd4();
        break;
    default:
        break;
    }
}

/* --------------------------------------------------------------------------
 * fn_01e0c4a2 / fn_01e0c4a8 / fn_01e0c4e4 / fn_01e0c4f8
 * -------------------------------------------------------------------------- */
void fn_01e0c4a2(void)
{
    fn_01e00e50(54u);
}

void fn_01e0c4a8(void)
{
    uint8_t *p = g_ram_0bd8;
    rom_memset(p, 0, 32u);
    p[29] = 1u;
    *(uint16_t *)(void *)(p + 8u) =
        (uint16_t)fn_01e32592(NULL, fn_01e0c4e4, 3500u);
    fn_01e05cde(1u);
    fn_01e05cae(0u);
    fn_01e05cae(1u);
}

void fn_01e0c4e4(void)
{
    fn_01e00e50(37u);
}

void fn_01e0c4f8(void)
{
    fn_01e00e50(75u);
}

/* --------------------------------------------------------------------------
 * fn_01e0c500 / fn_01e0c526 / fn_01e0c54c / fn_01e0c580 / fn_01e0c5b2
 * -------------------------------------------------------------------------- */
void fn_01e0c500(void)
{
    uint8_t *s38 = g_ram_38b0;
    if (*(uint32_t *)(void *)(s38 + 384u) != 0u && s38[388] != 0u) {
        fn_01e06756(2u, NULL, 0u);
    }
    s38[388] = 0u;
}

void fn_01e0c526(uint32_t handle, uint16_t *out_len, void *out_buf)
{
    if (handle == 113u) {
        uint8_t v = 3u;
        if (out_buf != NULL) {
            rom_memcpy(out_buf, &v, 1u);
        }
        *out_len = 1u;
    }
}

void fn_01e0c54c(uint32_t handle, uint32_t flags)
{
    if (handle == 111u) {
        uint8_t en = (uint8_t)(flags & 1u);
        uint8_t *s38 = g_ram_38b0;
        s38[388] = en;
        if (*(uint32_t *)(void *)(s38 + 384u) != 0u) {
            fn_01e06756(2u - en, NULL, 0u);
        }
    }
}

void fn_01e0c580(uint32_t handle, uint32_t len, const void *data)
{
    if (handle == 21u && *(uint32_t *)(void *)(g_ram_38b0 + 392u) != 0u) {
        fn_01e05ef6(1u, data, len);
    }
}

void fn_01e0c5b2(void)
{
    uint8_t *s38 = g_ram_38b0;
    if (*(uint32_t *)(void *)(s38 + 396u) != 0u && s38[400] != 0u) {
        fn_01e06722(2u, NULL, 0u);
    }
    s38[404] = 0u;
    s38[400] = 0u;
}

/* --------------------------------------------------------------------------
 * fn_01e0c5dc / fn_01e0c5e4 (+ C29 fn_01e0c660)
 * -------------------------------------------------------------------------- */
void fn_01e0c5dc(void *mac_out)
{
    fn_01e41a8a(mac_out);
}

void fn_01e0c5e4(uint32_t handle, uint16_t *out_len, void *out_buf)
{
    if (handle == 32u) {
        if (out_buf != NULL) {
            rom_memcpy(out_buf, g_ram_0b38, 4u);
        }
        *out_len = 4u;
    } else if (handle == 29u) {
        if (out_buf != NULL) {
            rom_memcpy(out_buf, g_ram_0b38 + 62u, 10u);
        }
        *out_len = 10u;
    } else if (handle == 27u) {
        uint8_t *s38 = g_ram_38b0;
        uint8_t *mac = g_ram_3c6a;
        if (s38[408] == 0u) {
            uint8_t raw[6];
            fn_01e0c5dc(raw);
            for (int32_t i = 5; i >= 0; i--) {
                mac[5 - i] = raw[i];
            }
            s38[408] = 1u;
        }
        if (out_buf != NULL) {
            rom_memcpy(out_buf, mac, 6u);
        }
        *out_len = 6u;
    }
}

void fn_01e0c660(void) {}

/* --------------------------------------------------------------------------
 * fn_01e0c664 / fn_01e0c6a0 / fn_01e0c6d4 / fn_01e0c712 / fn_01e0c748 / fn_01e0c76a
 * -------------------------------------------------------------------------- */
void fn_01e0c664(uint32_t val24)
{
    uint8_t *b10 = g_ram_0b10;
    b10[40] = 1u;
    fn_01e0684c(val24, b10 + 41u);
    if (g_ram_38b0[404] != 0u) {
        (void)fn_01e2c338(10u, 4u, 32u, b10 + 40u, 4u, 2u);
    }
}

void fn_01e0c6a0(uint32_t handle, uint32_t len, const void *data)
{
    if (handle == 32u && len == 4u && ((const uint8_t *)data)[0] == 1u) {
        uint8_t *b38 = g_ram_0b38;
        rom_memcpy(b38, data, 4u);
        uint32_t v = (uint32_t)b38[1] |
                     ((uint32_t)b38[2] << 8) |
                     ((uint32_t)b38[3] << 16);
        fn_01e0c664(v);
    }
}

void fn_01e0c6d4(uint32_t handle, uint32_t flags)
{
    uint8_t *s38 = g_ram_38b0;
    uint32_t base;
    uint8_t *slot;

    if (handle == 33u) {
        slot = s38 + 404u;
        base = 4u;
    } else if (handle == 30u) {
        slot = s38 + 400u;
        base = 2u;
    } else {
        return;
    }

    uint8_t en = (uint8_t)((flags & 2u) >> 1);
    *slot = en;
    if (*(uint32_t *)(void *)(s38 + 396u) != 0u) {
        fn_01e06722((uint8_t)(base - en), NULL, 0u);
    }
}

void fn_01e0c712(const void *src)
{
    uint16_t h = 0u;
    rom_memcpy(&h, src, 2u);
    uint32_t evt;
    if (h == 12u) {
        evt = 4u;
    } else if (h == 17u) {
        evt = 5u;
    } else {
        return;
    }
    if (*(uint32_t *)(void *)(g_ram_38b0 + 412u) != 0u) {
        fn_01e0c3ba(evt, NULL, 0u);
    }
}
void tk5_meas_half_mode_dispatch(const void *src)
    __attribute__((alias("fn_01e0c712")));

void fn_01e0c748(uint32_t handle, uint32_t len, const void *data)
{
    if ((handle == 15u || handle == 12u) &&
        *(uint32_t *)(void *)(g_ram_38b0 + 412u) != 0u) {
        fn_01e0c3ba(1u, data, len);
    }
}

void fn_01e0c76a(uint32_t handle, uint32_t flags)
{
    uint8_t v = 0u;
    uint32_t evt;

    if (handle == 18u) {
        evt = 3u;
    } else if (handle == 13u) {
        evt = 2u;
    } else {
        return;
    }

    v = (uint8_t)((flags >> 1) & 1u);
    if (v == 0u && evt == 3u) {
        uint8_t *s42 = g_ram_4240;
        if (*(uint32_t *)(void *)(s42 + 96u) == 2u) {
            (void)fn_01e2c338(5u, 1u, (uint32_t)*(uint16_t *)(void *)(s42 + 94u));
        }
    }
    if (*(uint32_t *)(void *)(g_ram_38b0 + 412u) != 0u) {
        fn_01e0c3ba(evt, &v, 1u);
    }
}

/* --------------------------------------------------------------------------
 * fn_01e0c7c4 / fn_01e0c7fc / fn_01e0c81a (+ C30 fn_01e0c844)
 * -------------------------------------------------------------------------- */
void fn_01e0c7c4(void)
{
    if (g_ram_0b10[1] > 9u) {
        return;
    }
    if (fn_01e09590() != 0u) {
        return;
    }
    if (fn_01e092b8() != 0u) {
        return;
    }
    if (*(uint16_t *)(void *)g_ram_3068 != 0u) {
        return;
    }
    *(uint16_t *)(void *)g_ram_3068 =
        (uint16_t)fn_01e3253c(NULL, fn_01e0c7fc, 10000u);
}

void fn_01e0c7fc(void)
{
    uint16_t tid = *(uint16_t *)(void *)g_ram_3068;
    if (tid != 0u) {
        fn_01e32590((uint32_t)tid);
        *(uint16_t *)(void *)g_ram_3068 = 0u;
    }
    fn_01e068dc(1u, 1u);
}

void fn_01e0c81a(uint32_t key)
{
    const uint8_t *tbl = ro_01e3881c;
    for (int32_t i = 0; i <= 10; i++) {
        uint8_t entry_key = tbl[i * 28];
        if ((uint32_t)entry_key == key && ((1926u >> (uint32_t)i) & 1u) != 0u) {
            fn_01e068dc((uint32_t)i, 0u);
            return;
        }
    }
}

void fn_01e0c844(void) {}

/* --------------------------------------------------------------------------
 * fn_01e0c874 / fn_01e0c896 / fn_01e0c994
 * -------------------------------------------------------------------------- */
uint32_t fn_01e0c874(void)
{
    fn_01e088ee();
    uint8_t *p = *(uint8_t **)(void *)(g_ram_3ab0 + 300u);
    uint32_t res = (p != NULL) ? (uint32_t)*(uint16_t *)(void *)(p + 174u) : 0u;
    fn_01e08902();
    return res;
}

void fn_01e0c896(void)
{
    uint8_t *s44 = g_ram_4400;
    if (s44[344] != 0u) {
        return;
    }

    (void)fn_01e2a99e();
    int32_t r8  = fn_01e2a99e();
    int32_t r12 = fn_01e2a99e();
    int32_t r11 = fn_01e2a99e();
    int32_t r13 = fn_01e2a99e();
    int32_t r10 = fn_01e2a99e();
    int32_t r9  = fn_01e2a99e();
    int32_t r4  = (fn_01e2a99e() % 50) + 20;
    (void)fn_01e2a99e();

    uint8_t *dst = s44 + 378u;
    *(uint16_t *)(void *)(dst + 10u) = (uint16_t)r4;
    s44[307] = (uint8_t)r4;

    uint8_t v;
    v = (uint8_t)((r12 % 10) + 30);
    dst[0] = (uint8_t)(v / 10u);
    dst[1] = (uint8_t)(v % 10u);

    v = (uint8_t)((r13 % 10) + 53);
    dst[4] = (uint8_t)(v / 10u);
    dst[5] = (uint8_t)(v % 10u);

    v = (uint8_t)((r11 % 10) + 50);
    dst[2] = (uint8_t)(v / 10u);
    dst[3] = (uint8_t)(v % 10u);

    v = (uint8_t)((r8 % 10) + 58);
    dst[6] = (uint8_t)(v / 10u);
    dst[7] = (uint8_t)(v % 10u);

    uint32_t fa = fn_01e2b602((r10 % 5) + 2);
    uint32_t fb = fn_01e2b602((r9 % 5) + 1);
    uint32_t inv = fn_01e2b3c2(1065353216u /* 1.0f */, fb);
    uint32_t sum = fn_01e2ad0c(fa, inv);
    dst[8] = (uint8_t)fn_01e2bd22(sum);
    dst[9] = (uint8_t)(fn_01e2bd22(fn_01e2b95c(sum, 1092616192u /* 10.0f */)) % 10u);

    rom_memcpy(s44 + 390u, dst, 12u);
}

static uint8_t mock_hr_sample(void)
{
    uint32_t val  = fn_01e0c874();
    int32_t  base = (val > 60u) ? 120 : 78;
    int32_t  mod  = (val > 60u) ? 10  : 5;
    return (uint8_t)((fn_01e2a99e() % mod) + base);
}

void fn_01e0c994(void)
{
    uint32_t ok  = fn_01e0443a();
    uint8_t *s4a = g_ram_4a70;
    uint32_t (*cb_active)(void) = *(uint32_t (**)(void))(void *)(s4a + 176u);
    if (cb_active == NULL || ok == 0u) {
        return;
    }

    uint8_t *s44 = g_ram_4400;
    if (fn_01e03e6c() != 5u && cb_active() != 0u) {
        uint8_t running = s44[335];
        if (running == 0u || *(uint32_t *)(void *)(s44 + 276u) == 7u) {
            if (running != 0u) {
                fn_01e05908();
            }
            s44[343] = 1u;
            s44[338] = 1u;
            s44[340] = (fn_01e0c84c() != 0u || fn_01e08106() != 0u) ? 1u : 0u;
            fn_01e04d9a();
            return;
        }

        uint8_t hr = s44[280];
        if (hr != 0u) {
            hr = mock_hr_sample();
            s44[280] = hr;
        }
        if (hr == 0u) {
            hr = mock_hr_sample();
        }
        s44[280] = hr;

        uint32_t sbp_f32 = 0u;
        uint32_t dbp_f32 = 0u;
        fn_01e08286(fn_01e2bd84((uint32_t)hr), &sbp_f32, &dbp_f32);

        void (*cb_hr)(uint32_t) = *(void (**)(uint32_t))(void *)(s4a + 172u);
        if (cb_hr != NULL) {
            cb_hr((uint32_t)s44[280]);
        }

        void (*cb_bp)(uint32_t, uint32_t, uint32_t) =
            *(void (**)(uint32_t, uint32_t, uint32_t))(void *)(s4a + 168u);
        if (cb_bp != NULL) {
            uint32_t sbp = fn_01e2bd22(sbp_f32);
            uint32_t dbp = fn_01e2bd22(dbp_f32);
            cb_bp((uint32_t)s44[280], sbp, dbp);
        }

        fn_01e0c896();
        void (*cb_hlth)(void *) = *(void (**)(void *))(void *)(s4a + 180u);
        if (cb_hlth != NULL) {
            cb_hlth(s44 + 378u);
        }
        *(uint16_t *)(void *)(s44 + 330u) =
            (uint16_t)(*(uint16_t *)(void *)(s44 + 330u) + 1u);
        return;
    }

    uint32_t (*cb_stop)(void) = *(uint32_t (**)(void))(void *)(s4a + 208u);
    if (cb_stop == NULL || cb_stop() == 0u) {
        return;
    }
    if (s44[335] == 0u) {
        s44[340] = 1u;
        fn_01e04d9a();
        return;
    }
    *(uint16_t *)(void *)(s44 + 330u) =
        (uint16_t)(*(uint16_t *)(void *)(s44 + 330u) + 1u);
}

/* --------------------------------------------------------------------------
 * fn_01e0caba / fn_01e0cb12 / fn_01e0cb76: sensor & algorithm registries
 * -------------------------------------------------------------------------- */
void fn_01e0caba(const void *desc)
{
    if (desc == NULL) {
        return;
    }
    const void **tbl = (const void **)(void *)g_ram_4080;
    for (uint32_t i = 0u; i < 16u; i++) {
        fn_01e088ee();
        const void *cur = tbl[i];
        fn_01e08902();
        if (cur == desc) {
            return;
        }
    }
    for (uint32_t i = 0u; i < 16u; i++) {
        fn_01e088ee();
        if (tbl[i] == NULL) {
            tbl[i] = desc;
            *(uint32_t *)(void *)(g_ram_3ab0 + 324u) += 1u;
            fn_01e08902();
            return;
        }
        fn_01e08902();
    }
}

void fn_01e0cb12(const void *desc)
{
    if (desc == NULL) {
        return;
    }
    const void **tbl   = (const void **)(void *)g_ram_4380;
    uint32_t    *state = (uint32_t *)(void *)g_ram_4400;
    for (uint32_t i = 0u; i < 32u; i++) {
        fn_01e088ee();
        const void *cur = tbl[i];
        fn_01e08902();
        if (cur == desc) {
            return;
        }
    }
    for (uint32_t i = 0u; i < 32u; i++) {
        fn_01e088ee();
        if (tbl[i] == NULL) {
            state[i] = 0u;
            tbl[i]   = desc;
            *(uint32_t *)(void *)(g_ram_3ab0 + 332u) += 1u;
            fn_01e08902();
            return;
        }
        fn_01e08902();
    }
}

void fn_01e0cb76(void)
{
    fn_01e0caba(ro_01e39aa4);
    fn_01e0caba(ro_01e396c0);
    fn_01e0caba(ro_01e396f0);
    fn_01e0caba(ro_01e39394);
    fn_01e0cb12(ro_01e39a7c);
    fn_01e0cb12(ro_01e39848);
    fn_01e0cb12(ro_01e39738);
    fn_01e0cb12(ro_01e39174);
    fn_01e0cb12(ro_01e39668);
    fn_01e0cb12(ro_01e39870);
    fn_01e0cb12(ro_01e39698);
}

/* --------------------------------------------------------------------------
 * fn_01e0cbe6 / fn_01e0cc0c
 * -------------------------------------------------------------------------- */
uint32_t fn_01e0cbe6(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    return fn_01e07d24(a, b, c, d);
}

uint32_t fn_01e0cc0c(void *dev, uint32_t cmd, void *arg)
{
    if (dev == NULL) {
        return 5u;
    }
    uint8_t *d = (uint8_t *)dev;
    uint8_t *ops = *(uint8_t **)(void *)(d + 4u);
    uint32_t (*ioctl_fn)(void *, uint32_t *) =
        *(uint32_t (**)(void *, uint32_t *))(void *)(ops + 32u);
    if (ioctl_fn == NULL) {
        return 5u;
    }
    uint32_t pkt[2];
    pkt[0] = cmd;
    pkt[1] = (uint32_t)(uintptr_t)arg;
    return ioctl_fn(dev, pkt);
}

#else /* TK5_HOST_TEST */
typedef int tk5_ycbt_misc_task_host_stub_t;
#endif /* !TK5_HOST_TEST */
