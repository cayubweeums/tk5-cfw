/*
 * TK5 OEM PPG Measure, Sensor Driver/Algo Scheduler, BLE Chunk TX & History Storage.
 * Dissolves all 49 unreplaced gates of Slice S07 in asm/reloc/10_text1_tu00.S
 * (lines 17099..20688, 0x01e09220..0x01e0ac96) into native C with stock parity.
 *
 * Absorbed cross-gate shared-frame clusters (all tails verified zero external callers):
 *   C24: fn_01e095d6 + fn_01e09612
 *   C25: fn_01e099b8 + fn_01e099f8 + fn_01e09a08
 *   C26: fn_01e0a9f0 + fn_01e0ab00
 *
 * Already-replaced gates in L17099..20688 (live in fuel_lut.c / crc16.c / sys_timer.c):
 *   fn_01e092b8, fn_01e092dc, fn_01e092e0, fn_01e092e4, fn_01e092f0, fn_01e09324,
 *   fn_01e09590, fn_01e0959e, fn_01e095d2, fn_01e09a12, fn_01e09a24, fn_01e09b0c,
 *   fn_01e09b7a, fn_01e09b82, fn_01e09b90, fn_01e09bb0, fn_01e09c84, fn_01e09c90,
 *   fn_01e09cf6, fn_01e09d0a, fn_01e0a332, fn_01e0a33e, fn_01e0a562, fn_01e0a56e,
 *   fn_01e0a578, fn_01e0a59e, fn_01e0a640.
 */

#include <stddef.h>
#include <stdint.h>

#include "ac632n/rom_api.h"
#include "tk5/power.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

/* Stock rodata strings & tables (asm/reloc/20_rodata.S) */
extern const uint8_t ro_01e3691a[];
extern const uint8_t ro_01e3699b[];
extern const uint8_t ro_01e369b8[];
extern const uint8_t ro_01e369cc[];
extern const uint8_t ro_01e36a30[];
extern const uint8_t ro_01e36a47[];
extern const uint8_t ro_01e36c2a[];
extern const uint8_t ro_01e36d91[];
extern const uint8_t ro_01e36e61[];
extern const uint8_t ro_01e36f08[];
extern const uint8_t ro_01e36f2e[];
extern const uint8_t ro_01e36f4e[];
extern const uint8_t ro_01e36f82[];
extern const uint8_t ro_01e36f99[];
extern const uint8_t ro_01e36fba[];
extern const uint8_t ro_01e36fd5[];
extern const uint8_t ro_01e37004[];
extern const uint8_t ro_01e37025[];
extern const uint8_t ro_01e37040[];
extern const uint8_t ro_01e37070[];
extern const uint8_t ro_01e37084[];
extern const uint8_t ro_01e37099[];
extern const uint8_t ro_01e370c4[];
extern const uint8_t ro_01e370e6[];
extern const uint8_t ro_01e37109[];
extern const uint8_t ro_01e372bb[];
extern const uint8_t ro_01e372e4[];
extern const uint8_t ro_01e374c4[];
extern const uint8_t ro_01e3765b[];
extern const uint8_t ro_01e3775b[];
extern const uint8_t ro_01e379f0[];
extern const uint8_t ro_01e37a00[];
extern const uint8_t ro_01e38006[];
extern const uint8_t ro_01e38640[];
extern const uint8_t ro_01e387d4[];

/* External firmware / SDK / softfloat callees */
extern uint32_t fn_01e00e0a(uint8_t *t);
extern void     fn_01e00e44(uint32_t ms);
extern uint32_t fn_01e0387a(void);
extern void     fn_01e03886(const char *fmt, ...);
extern uint32_t fn_01e03d44(uint8_t *out, uint32_t ts);
extern uint32_t fn_01e03e6c(void);
extern void     fn_01e04004(uint32_t arg);
extern void     fn_01e0406a(uint32_t ts);
extern uint32_t fn_01e04076(void);
extern uint8_t  fn_01e040ae(void);
extern void     fn_01e040ba(void *mutex);
extern int32_t  fn_01e04106(void *fp);
extern void     fn_01e0415a(void *mutex);
extern void     fn_01e04164(uint32_t item_id, void *buf, uint32_t len);
extern void     fn_01e041a0(const char *fmt, ...);
extern uint32_t fn_01e0443a(void);
extern int32_t  fn_01e04446(void *buf, uint32_t item_id, uint32_t len);
extern uint32_t fn_01e04474(const uint8_t *buf, uint32_t len, const uint32_t *seed_ptr);
extern void     fn_01e046ca(void);
extern void     fn_01e0477a(void);
extern void     fn_01e0478e(void);
extern void     fn_01e047a2(void);
extern void     fn_01e04822(void);
extern void     fn_01e04a14(void);
extern void     fn_01e04c64(void);
extern void     fn_01e04c68(void);
extern void     fn_01e04fb2(const uint32_t *evt);
extern uint32_t fn_01e059b0(uint8_t *obj);
extern int32_t  fn_01e05ae4(void);
extern void     fn_01e05b9c(int32_t msg);
extern void     fn_01e05be8(void);
extern void     fn_01e068dc(uint32_t idx, uint32_t on);
extern uint32_t fn_01e06ed0(void *tmr);
extern void     fn_01e07016(void);
extern int32_t  fn_01e07f64(uint32_t addr, void *wbuf, uint32_t wlen, void *rbuf, uint32_t rlen);
extern void    *fn_01e07fe0(void **slot, const char *name, uint32_t unused, uint32_t period,
                            uint32_t mode, void *cb);
extern void     fn_01e088ee(void);
extern void     fn_01e08902(void);
extern void     fn_01e091c4(uint32_t a, uint32_t b, uint32_t c, uint32_t d);
extern void     fn_01e09204(void);
extern uint32_t fn_01e092e4(void);
extern uint16_t fn_01e092f0(const uint8_t *data, int len, const uint16_t *seed_opt);
extern void     fn_01e09324(uint8_t *buf, int len);
extern void     fn_01e09a12(uint32_t bits);
extern void     fn_01e09a24(uint32_t bits);
extern int32_t  fn_01e09b0c(uint32_t *obj, int32_t sample, uint8_t *flag);
extern uint32_t fn_01e09b7a(uint32_t *obj);
extern uint32_t fn_01e09b82(uint32_t *obj);
extern void     fn_01e09b90(uint32_t *obj, uint32_t *out);
extern void     fn_01e09bb0(uint32_t *obj, uint32_t val);
extern uint32_t fn_01e09c84(uint32_t cur);
extern uint32_t fn_01e09c90(void);
extern uint32_t fn_01e09cf6(void);
extern uint32_t fn_01e09d0a(void);
extern void     fn_01e0a640(uint8_t *dst, uint32_t b0, uint32_t w, uint32_t h);
extern void     fn_01e0c4f8(void);
extern void     fn_01e26cc0(void);
extern uint32_t fn_01e2ad0c(uint32_t a, uint32_t b);
extern int32_t  fn_01e2b092(uint32_t a, uint32_t b);
extern int32_t  fn_01e2b57c(uint32_t f);
extern uint64_t fn_01e2b5c8(int32_t x);
extern uint32_t fn_01e2bd22(uint32_t f);
extern uint32_t fn_01e2bd84(uint32_t u);
extern int32_t  fn_01e2c338(uint32_t cmd, uint32_t argc, ...);
extern void    *fn_01e32b3a(uint32_t size);
extern void     fn_01e32b90(void *ptr);
extern uint32_t fn_01e32d08(void);
extern void    *fn_01e34288(const char *path, const char *mode);
extern void     fn_01e34376(void *fp, void *attr);
extern uint32_t fn_01e343c0(void *fp, void *buf, uint32_t len);
extern int32_t  fn_01e343fe(void *fp, int32_t off, int32_t orig);
extern uint32_t fn_01e344d4(void *fp, const void *buf, uint32_t len);
extern void     fn_01e34512(void *fp);
extern void     fn_0200587e(void);

/* Forward declarations for intra-file calls */
void     fn_01e09220(void);
uint32_t fn_01e09342(void);
void     fn_01e093d4(void *buf, uint32_t len);
void     fn_01e095d6(uint32_t us);
uint32_t fn_01e09628(int32_t idx);
uint32_t fn_01e09660(uint32_t *cfg, int32_t *out_idx);
uint32_t fn_01e09808(uint32_t idx, uint32_t mask);
uint32_t fn_01e098f4(uint32_t idx);
int32_t  fn_01e099b8(void);
uint32_t fn_01e09a38(uint32_t idx, void **out_frame);
void     fn_01e09bd0(void);
uint32_t fn_01e09bd4(void);
void     fn_01e09c66(void *buf, uint32_t len);
void     fn_01e09caa(const void *item);
void     fn_01e09d0c(void *out);
void     fn_01e09d3c(void *buf, uint32_t len);
void     fn_01e09da0(uint32_t sub, const void *payload, uint32_t len);
uint32_t fn_01e09de0(void);
uint32_t fn_01e09e26(void);
void     fn_01e09e4c(void);
uint32_t fn_01e09e52(void);
void     fn_01e09e5c(void);
void     fn_01e09e92(uint32_t idx, uint32_t mask);
void     fn_01e0a3fa(void);

/* =========================================================================
 * 1. Step Day-Bank Reset, Accel Calibration Readout & I2C Status Wrapper
 * ========================================================================= */

/* tk5_settime_clear_day_bank @ 0x01e09220 (10_text1_tu00.S:17104) */
void fn_01e09220(void)
{
    uint8_t *base = g_ram_253c;
    uint8_t *bank = base + 552u;

    fn_01e041a0((const char *)ro_01e3691a, *(uint32_t *)(void *)(bank + 0u));
    base[1086] = 0u;
    *(uint32_t *)(void *)(bank + 0u) = 0u;
    *(uint32_t *)(void *)(bank + 88u) = 0u;
    *(uint32_t *)(void *)(bank + 92u) = 0u;
    *(uint32_t *)(void *)(base + 840u) = 0u;
    *(uint32_t *)(void *)(base + 844u) = 0u;
    *(uint32_t *)(void *)(base + 848u) = 0u;
    bank[4] = 0u;
    rom_memset(bank + 8u, 0, 80u);

    uint32_t dist_u = fn_01e2bd22(*(uint32_t *)(void *)(bank + 88u));
    uint32_t steps = *(uint32_t *)(void *)(bank + 0u);
    int32_t batt = fn_01e05ae4();
    uint32_t goal = *(uint32_t *)(void *)(g_ram_29d8 + 152u);
    fn_01e091c4(steps, dist_u, (uint32_t)batt, goal);
    fn_01e09204();
}
void tk5_settime_clear_day_bank(void) __attribute__((alias("fn_01e09220")));

/* sub_01e0927e @ 0x01e0927e (10_text1_tu00.S:17146) */
void fn_01e0927e(void)
{
    uint8_t *base = g_ram_253c;
    uint32_t acc = *(uint32_t *)(void *)(base + 812u);

    if (acc != 0u) {
        *(uint32_t *)(void *)(base + 812u) = acc - *(uint32_t *)(void *)(base + 552u);
    }
    fn_01e09220();
    fn_01e04c68();
}

/* sub_01e0929e @ 0x01e0929e (10_text1_tu00.S:17164) */
uint32_t fn_01e0929e(void *dst)
{
    uint8_t *base = g_ram_253c;

    if (dst != NULL) {
        rom_memcpy(dst, base + 1096u, 28u);
    }
    return (uint32_t)base[1089];
}

/* tk5_i2c_call_status_92c4 @ 0x01e092c4 (10_text1_tu00.S:17190) */
uint32_t fn_01e092c4(uint32_t addr, void *wbuf, uint32_t wlen, void *rbuf, uint32_t rlen)
{
    return (fn_01e07f64(addr, wbuf, wlen, rbuf, rlen) == 0) ? 0u : 9u;
}
uint32_t tk5_i2c_call_status_92c4(uint32_t addr, void *wbuf, uint32_t wlen, void *rbuf,
                                  uint32_t rlen)
    __attribute__((alias("fn_01e092c4")));

/* =========================================================================
 * 2. BLE GATT Chunk TX Channels & Sensor Event Callback
 * ========================================================================= */

/* sub_01e09342 @ 0x01e09342 (10_text1_tu00.S:17292) */
uint32_t fn_01e09342(void)
{
    uint8_t *root = g_ram_3ab0;
    uint8_t *ch = root + 472u;
    uint16_t off = *(uint16_t *)(void *)(ch + 14u);
    uint16_t total = *(uint16_t *)(void *)(ch + 12u);
    uint16_t mtu = *(uint16_t *)(void *)(g_ram_4240 + 92u);
    uint16_t chunk = (uint16_t)(total - off);

    if (chunk >= mtu) {
        chunk = mtu;
    }

    uint8_t *ops = *(uint8_t **)(void *)(ch + 0u);
    void (*free_cb)(void *) = *(void (**)(void *))(void *)(ops + 16u);
    if (free_cb == NULL) {
        return 14u;
    }
    void (*done_cb)(uint32_t) = *(void (**)(uint32_t))(void *)(ops + 4u);
    if (done_cb == NULL) {
        return 14u;
    }

    uint8_t *buf = *(uint8_t **)(void *)(root + 480u);
    if (chunk != 0u) {
        int32_t res = fn_01e2c338(10u, 4u, 12u, (uint32_t)(uintptr_t)(buf + off),
                                  (uint32_t)chunk, 2u);
        uint16_t new_off = (uint16_t)(*(uint16_t *)(void *)(root + 486u) + chunk);
        *(uint16_t *)(void *)(root + 486u) = new_off;
        uint32_t ret = (res == 0) ? 0u : 3u;

        if (new_off >= *(uint16_t *)(void *)(root + 484u)) {
            uint8_t *ops2 = *(uint8_t **)(void *)(ch + 0u);
            void *p = *(void **)(void *)(ch + 8u);
            void (*f2)(void *) = *(void (**)(void *))(void *)(ops2 + 16u);
            f2(p);
            *(uint32_t *)(void *)(ch + 12u) = 0u;
            *(uint32_t *)(void *)(ch + 8u) = 0u;
        }
        return ret;
    }

    if (buf != NULL) {
        free_cb(buf);
        *(uint32_t *)(void *)(ch + 12u) = 0u;
        *(uint32_t *)(void *)(ch + 8u) = 0u;
        ops = *(uint8_t **)(void *)(ch + 0u);
        done_cb = *(void (**)(uint32_t))(void *)(ops + 4u);
    }
    done_cb(0u);
    return 0u;
}

/* sub_01e093d4 @ 0x01e093d4 (10_text1_tu00.S:17365) */
void fn_01e093d4(void *buf, uint32_t len)
{
    uint8_t *root = g_ram_3ab0;

    if (root[476] != 0u) {
        *(void **)(void *)(root + 480u) = buf;
        *(uint16_t *)(void *)(root + 484u) = (uint16_t)len;
        *(uint16_t *)(void *)(root + 486u) = 0u;
        fn_01e09342();
    }
}

/* sub_01e093f2 @ 0x01e093f2 (10_text1_tu00.S:17384) */
void fn_01e093f2(uint32_t evt, uint8_t *data)
{
    uint8_t *base = g_ram_253c;

    if (evt == 7u) {
        uint32_t step_delta = *(uint32_t *)(void *)(data + 0u);
        if (step_delta != 0u) {
            int32_t cal_i = fn_01e2b57c(*(uint32_t *)(void *)(data + 8u));
            int32_t dist_i = fn_01e2b57c(*(uint32_t *)(void *)(data + 4u));
            fn_01e03886((const char *)ro_01e3699b, step_delta, cal_i, dist_i);

            uint32_t sd = *(uint32_t *)(void *)(data + 0u);
            uint8_t *bank = base + 552u;
            uint32_t total_steps = *(uint32_t *)(void *)(bank + 0u) + sd;
            *(uint32_t *)(void *)(bank + 0u) = total_steps;

            uint32_t dist_f = *(uint32_t *)(void *)(data + 4u);
            uint32_t total_dist = fn_01e2ad0c(dist_f, *(uint32_t *)(void *)(bank + 88u));
            *(uint32_t *)(void *)(bank + 88u) = total_dist;

            uint32_t cal_f = *(uint32_t *)(void *)(data + 8u);
            uint32_t total_cal = fn_01e2ad0c(cal_f, *(uint32_t *)(void *)(bank + 92u));
            *(uint32_t *)(void *)(bank + 92u) = total_cal;

            uint32_t *acc = (uint32_t *)(void *)g_ram_39c8;
            acc[0] += sd;
            acc[1] = fn_01e2ad0c(dist_f, acc[1]);
            acc[2] = fn_01e2ad0c(cal_f, acc[2]);

            if (base[1086] == 0u) {
                uint32_t ok = fn_01e0443a();
                uint32_t goal = *(uint32_t *)(void *)(g_ram_29d8 + 152u);
                if (total_steps >= goal && ok == 1u) {
                    base[1086] = 1u;
                }
            }

            uint32_t dist_u = fn_01e2bd22(total_dist);
            int32_t batt = fn_01e05ae4();
            fn_01e091c4(total_steps, dist_u, (uint32_t)batt,
                        *(uint32_t *)(void *)(g_ram_29d8 + 152u));
        }

        *(uint16_t *)(void *)(base + 654u) = *(uint16_t *)(void *)(data + 12u);
        *(uint16_t *)(void *)(base + 656u) = *(uint16_t *)(void *)(data + 14u);
        *(uint16_t *)(void *)(base + 658u) = *(uint16_t *)(void *)(data + 16u);
        return;
    }

    if (evt == 8u) {
        fn_01e03886((const char *)ro_01e369b8, *(uint32_t *)(void *)(data + 0u));
        fn_01e04fb2((const uint32_t *)(void *)data);
        return;
    }

    if (evt == 18u) {
        if (fn_01e092e4() != 0u) {
            uint8_t *pkt = (uint8_t *)fn_01e32b3a(7u);
            if (pkt != NULL) {
                pkt[0] = 4u;
                pkt[1] = 3u;
                pkt[2] = 7u;
                pkt[3] = 0u;
                pkt[4] = 2u;
                fn_01e09324(pkt, 7);
                uint32_t len = (uint32_t)pkt[2] | ((uint32_t)pkt[3] << 8);
                fn_01e093d4(pkt, len);
            }
        }
        return;
    }

    if (evt == 20u) {
        fn_01e03886((const char *)ro_01e369cc, (uint32_t)data[18], (uint32_t)base[836]);
        base[1088] = data[18];
        return;
    }

    if (evt == 30u && *(uint32_t *)(void *)(data + 24u) == 1u) {
        uint8_t *ota = g_ram_3ea0;
        rom_memcpy(ota + 216u, data, 44u);
        const char *name = *(const char **)(void *)(ota + 216u);
        if (rom_strcmp(name, (const char *)ro_01e379f0) == 0) {
            return;
        }
        uint32_t val;
        if (rom_strcmp(name, (const char *)ro_01e37a00) == 0) {
            val = 1095237632u;
        } else if (rom_strcmp(name, (const char *)ro_01e38006) == 0) {
            val = 1092616192u;
        } else {
            return;
        }
        *(uint32_t *)(void *)(g_ram_0844 + 56u) = val;
        *(uint32_t *)(void *)(ota + 248u) = val;
    }
}

/* sub_01e095b2 @ 0x01e095b2 (10_text1_tu00.S:17570) */
uint32_t fn_01e095b2(uint8_t *out_flag)
{
    uint32_t st = fn_01e03e6c();
    *out_flag = (st != 0u) ? 1u : 0u;
    return (fn_01e03e6c() == 4u) ? 1u : 0u;
}

/* =========================================================================
 * 3. Hardware Microsecond / OS Tick Delay (C24)
 * ========================================================================= */

/* tk5_delay_deadline @ 0x01e095d6 (10_text1_tu00.S:17601, absorbs fn_01e09612) */
void fn_01e095d6(uint32_t us)
{
    if (tk5_power_delay_use_os(us)) {
        rom_os_time_dly(tk5_power_delay_coarse_units(us));
        return;
    }

    volatile uint32_t *tmr = (volatile uint32_t *)(uintptr_t)1967104u;
    tmr[0] = 16384u;
    tmr[1] = 0u;
    tmr[2] = tk5_power_delay_deadline(*(uint32_t *)(void *)g_ram_5610, us);
    tmr[0] = 1u;
    while ((int16_t)(tmr[0] & 0xFFFFu) >= 0) {
    }
    tmr[0] = 16384u;
}
void tk5_delay_deadline(uint32_t us) __attribute__((alias("fn_01e095d6")));

/* Absorbed C24 tail (zero external callers) */
void fn_01e09612(void) {}

/* sub_01e09626 @ 0x01e09626 (10_text1_tu00.S:17640) */
void fn_01e09626(uint32_t us)
{
    fn_01e095d6(us);
}

/* =========================================================================
 * 4. Sensor Driver / Algo Slot Manager (C25)
 * ========================================================================= */

/* sub_01e09628 @ 0x01e09628 (10_text1_tu00.S:17648) */
uint32_t fn_01e09628(int32_t idx)
{
    fn_01e088ee();
    if (idx >= 0) {
        uint8_t *slot = g_ram_3654 + (uint32_t)idx * 36u;
        if (slot[32] != 0u) {
            rom_memset(slot, 0, 36u);
            fn_01e08902();
            return 0u;
        }
    }
    fn_01e08902();
    return 1u;
}

/* tk5_algo_table_slot_bind_helper @ 0x01e09660 (10_text1_tu00.S:17676) */
uint32_t fn_01e09660(uint32_t *cfg, int32_t *out_idx)
{
    if (cfg == NULL || out_idx == NULL) {
        return 5u;
    }

    int32_t slot_idx = 0;
    uint8_t *slot = NULL;
    uint8_t *p = g_ram_3664;
    for (; slot_idx < 16; slot_idx++, p += 36u) {
        fn_01e088ee();
        if (p[16] == 0u) {
            slot = p - 16u;
            rom_memset(slot, 0, 36u);
            p[16] = 1u;
            fn_01e08902();
            break;
        }
        fn_01e08902();
    }

    if (slot == NULL) {
        *out_idx = -1;
        return 8u;
    }

    uint32_t *sw = (uint32_t *)(void *)slot;
    sw[0] = (uint32_t)(uintptr_t)cfg;
    uint32_t *bus = (uint32_t *)(uintptr_t)cfg[0];
    sw[2] = cfg[0];
    sw[3] = cfg[1];
    uint32_t cb = cfg[3];
    if (cb == 0u) {
        cb = (uint32_t)(uintptr_t)fn_01e26cc0;
    }
    sw[4] = cb;
    sw[7] = cfg[5];

    uint8_t *root = g_ram_3ab0;
    uint32_t *drv_tbl = (uint32_t *)(void *)g_ram_4080;
    if (root[320] == 0u) {
        for (uint32_t i = 0u; i < 16u; i++) {
            if (drv_tbl[i] != 0u) {
                (*(uint32_t *)(void *)(root + 324u))++;
            }
        }
        root[320] = 1u;
    }
    if (root[328] == 0u) {
        uint32_t *algo_tbl = (uint32_t *)(void *)(g_ram_4240 + 320u);
        for (uint32_t i = 0u; i < 32u; i++) {
            if (algo_tbl[i] != 0u) {
                (*(uint32_t *)(void *)(root + 332u))++;
            }
        }
        root[328] = 1u;
    }

    if (*(uint32_t *)(void *)(root + 324u) == 0u) {
        fn_01e09628(slot_idx);
        *out_idx = -1;
        return 1u;
    }

    if (bus != NULL && bus[3] != 0u) {
        ((void (*)(void))(uintptr_t)bus[3])();
    }

    int matched = 0;
    for (uint32_t i = 0u; i < 16u; i++) {
        uint32_t *drv = (uint32_t *)(uintptr_t)drv_tbl[16u + i];
        if (drv != NULL && sw[7] == drv[11]) {
            sw[1] = (uint32_t)(uintptr_t)drv;
            if (drv[0] != 0u && ((int32_t (*)(void *))(uintptr_t)drv[0])(slot) == 0) {
                matched = 1;
            } else {
                drv_tbl[16u + i] = 0u;
            }
            break;
        }
    }

    if (!matched) {
        for (uint32_t i = 0u; i < 16u; i++) {
            uint32_t *drv = (uint32_t *)(uintptr_t)drv_tbl[i];
            sw[1] = (uint32_t)(uintptr_t)drv;
            if (drv != NULL && drv[11] == sw[7] && drv[0] != 0u) {
                if (((int32_t (*)(void *))(uintptr_t)drv[0])(slot) == 0) {
                    for (uint32_t j = 0u; j < 16u; j++) {
                        if (drv_tbl[16u + j] == 0u) {
                            drv_tbl[16u + j] = sw[1];
                            break;
                        }
                    }
                    matched = 1;
                    break;
                }
            }
        }
    }

    if (!matched) {
        uint32_t *b2 = (uint32_t *)(uintptr_t)sw[2];
        if (b2 != NULL && b2[4] != 0u) {
            ((void (*)(void))(uintptr_t)b2[4])();
        }
        fn_01e09628(slot_idx);
        *out_idx = -1;
        return 1u;
    }

    uint32_t *drv = (uint32_t *)(uintptr_t)sw[1];
    if (drv[1] != 0u) {
        uint32_t err = ((uint32_t (*)(void *))(uintptr_t)drv[1])(slot);
        if (err != 0u) {
            uint32_t *b2 = (uint32_t *)(uintptr_t)sw[2];
            if (b2 != NULL && b2[4] != 0u) {
                ((void (*)(void))(uintptr_t)b2[4])();
            }
            fn_01e09628(slot_idx);
            *out_idx = -1;
            return err;
        }
        drv = (uint32_t *)(uintptr_t)sw[1];
    }

    if (drv[2] != 0u) {
        uint32_t err = ((uint32_t (*)(void *))(uintptr_t)drv[2])(slot);
        if (err != 0u) {
            uint32_t *b2 = (uint32_t *)(uintptr_t)sw[2];
            if (b2 != NULL && b2[4] != 0u) {
                ((void (*)(void))(uintptr_t)b2[4])();
            }
            uint32_t *d2 = (uint32_t *)(uintptr_t)sw[1];
            if (d2 != NULL && d2[6] != 0u) {
                ((void (*)(void *))(uintptr_t)d2[6])(slot);
            }
            fn_01e09628(slot_idx);
            *out_idx = -1;
            return err;
        }
    }

    *out_idx = slot_idx;
    return 0u;
}
uint32_t tk5_algo_table_slot_bind_helper(uint32_t *cfg, int32_t *out_idx)
    __attribute__((alias("fn_01e09660")));

/* tk5_algo_table_slot_enable_helper @ 0x01e09808 (10_text1_tu00.S:17881) */
uint32_t fn_01e09808(uint32_t idx, uint32_t mask)
{
    if (idx > 15u || mask == 0u) {
        return 6u;
    }

    uint8_t *slot = g_ram_3654 + idx * 36u;
    if (slot[32] == 0u) {
        return 6u;
    }

    uint8_t *root = g_ram_3ab0;
    if (*(uint32_t *)(void *)(root + 332u) == 0u) {
        return 6u;
    }

    uint32_t *sw = (uint32_t *)(void *)slot;
    uint32_t *algo_tbl = (uint32_t *)(void *)g_ram_4380;
    uint32_t *algo_act = (uint32_t *)(void *)g_ram_4400;
    uint32_t any_ok = 0u;

    for (uint32_t prio = 0u; prio < 4u; prio++) {
        int32_t seen = 0;
        for (uint32_t i = 0u; i < 32u; i++) {
            uint32_t *a = (uint32_t *)(uintptr_t)algo_tbl[i];
            if (a == NULL || a[9] != prio) {
                continue;
            }
            seen++;
            if (seen > *(int32_t *)(void *)(root + 332u)) {
                break;
            }
            if (a[0] == 0u) {
                continue;
            }
            if (((1u << sw[7]) & a[8]) == 0u) {
                continue;
            }
            uint32_t m = a[6] & mask;
            uint32_t not_excl = ~sw[6];
            if ((m & not_excl) == 0u) {
                continue;
            }
            uint32_t drv_caps = ((uint32_t *)(uintptr_t)sw[1])[10];
            if ((m & drv_caps) == 0u) {
                continue;
            }
            uint32_t req = (m & drv_caps) & not_excl;
            if (req == 0u) {
                continue;
            }
            if (((int32_t (*)(void *, uint32_t *))(uintptr_t)a[0])(slot, &req) == 0) {
                sw[5] |= req;
                uint32_t *a2 = (uint32_t *)(uintptr_t)algo_tbl[i];
                sw[6] |= (a2[7] & req);
                algo_act[i] |= req;
                any_ok = 1u;
            }
        }
    }

    return 1u & ~any_ok;
}
uint32_t tk5_algo_table_slot_enable_helper(uint32_t idx, uint32_t mask)
    __attribute__((alias("fn_01e09808")));

/* tk5_algo_table_slot_release_helper @ 0x01e098f4 (10_text1_tu00.S:17978) */
uint32_t fn_01e098f4(uint32_t idx)
{
    if (idx > 15u) {
        return 6u;
    }

    uint8_t *slot = g_ram_3654 + idx * 36u;
    if (slot[32] == 0u) {
        return 6u;
    }

    uint32_t *sw = (uint32_t *)(void *)slot;
    uint8_t *root = g_ram_3ab0;
    if (*(int32_t *)(void *)(root + 332u) >= 1) {
        uint32_t *algo_tbl = (uint32_t *)(void *)g_ram_4380;
        uint32_t *algo_act = (uint32_t *)(void *)g_ram_4400;
        int32_t seen = 0;
        for (uint32_t i = 0u; i < 32u; i++) {
            uint32_t *a = (uint32_t *)(uintptr_t)algo_tbl[i];
            if (a == NULL) {
                continue;
            }
            seen++;
            if (seen > *(int32_t *)(void *)(root + 332u)) {
                break;
            }
            if (a[2] == 0u) {
                continue;
            }
            if (((1u << sw[7]) & a[8]) == 0u) {
                continue;
            }
            if (algo_act[i] == 0u) {
                continue;
            }
            ((void (*)(void *, uint32_t *))(uintptr_t)a[2])(slot, &algo_act[i]);
            algo_act[i] = 0u;
        }
        sw[6] = 0u;
        sw[5] = 0u;
    }

    uint32_t *drv = (uint32_t *)(uintptr_t)sw[1];
    if (drv[7] != 0u) {
        ((void (*)(void *))(uintptr_t)drv[7])(slot);
        drv = (uint32_t *)(uintptr_t)sw[1];
    }
    if (drv != NULL && drv[6] != 0u) {
        ((void (*)(void *))(uintptr_t)drv[6])(slot);
    }
    uint32_t *bus = (uint32_t *)(uintptr_t)sw[2];
    if (bus != NULL && bus[4] != 0u) {
        ((void (*)(void))(uintptr_t)bus[4])();
    }
    return fn_01e09628((int32_t)idx);
}
uint32_t tk5_algo_table_slot_release_helper(uint32_t idx)
    __attribute__((alias("fn_01e098f4")));

/* tk5_meas_free_ish @ 0x01e099b8 (10_text1_tu00.S:18067, absorbs fn_01e099f8, fn_01e09a08) */
int32_t fn_01e099b8(void)
{
    uint8_t *base = g_ram_253c;

    if (base[1085] != 0u) {
        return -4;
    }

    uint32_t steps = *(uint32_t *)(void *)(base + 552u);
    if (steps != 0u) {
        *(uint32_t *)(void *)(base + 840u) = steps;
        *(uint32_t *)(void *)(base + 844u) = *(uint32_t *)(void *)(base + 640u);
        *(uint32_t *)(void *)(base + 848u) = *(uint32_t *)(void *)(base + 644u);
    }

    int32_t *handle = (int32_t *)(void *)g_ram_08b0;
    if (fn_01e09660((uint32_t *)(uintptr_t)ro_01e38640, handle) != 0u) {
        return -1;
    }

    if (fn_01e09808((uint32_t)*handle, 3u) != 0u) {
        fn_01e098f4((uint32_t)*handle);
        return -2;
    }

    base[1085] = 1u;
    return 0;
}
int32_t tk5_meas_free_ish(void) __attribute__((alias("fn_01e099b8")));

/* Absorbed C25 tails (zero external callers) */
void fn_01e099f8(void) {}
void fn_01e09a08(void) {}

/* sub_01e09a38 @ 0x01e09a38 (10_text1_tu00.S:18149) */
uint32_t fn_01e09a38(uint32_t idx, void **out_frame)
{
    if (idx > 15u) {
        return 6u;
    }

    uint8_t *slot = g_ram_3654 + idx * 36u;
    if (slot[32] == 0u) {
        return 6u;
    }

    uint32_t *sw = (uint32_t *)(void *)slot;
    uint32_t *drv = (uint32_t *)(uintptr_t)sw[1];
    if (drv[3] == 0u) {
        return 1u;
    }

    uint32_t err = ((uint32_t (*)(void *, void **))(uintptr_t)drv[3])(slot, out_frame);
    if (err != 0u) {
        return err;
    }

    drv = (uint32_t *)(uintptr_t)sw[1];
    uint8_t *root = g_ram_3ab0;
    int run_algos = 0;
    if (drv[4] != 0u) {
        if (((int32_t (*)(void *, void *))(uintptr_t)drv[4])(slot, *out_frame) == 0 &&
            *(int32_t *)(void *)(root + 332u) > 0) {
            run_algos = 1;
        }
    } else if (*(int32_t *)(void *)(root + 332u) >= 1) {
        run_algos = 1;
    }

    if (run_algos) {
        uint32_t *algo_tbl = (uint32_t *)(void *)g_ram_4380;
        uint32_t *algo_act = (uint32_t *)(void *)g_ram_4400;
        for (uint32_t prio = 0u; prio < 4u; prio++) {
            int32_t seen = 0;
            for (uint32_t i = 0u; i < 32u; i++) {
                uint32_t *a = (uint32_t *)(uintptr_t)algo_tbl[i];
                if (a == NULL || a[9] != prio || a[1] == 0u) {
                    continue;
                }
                seen++;
                if (seen > *(int32_t *)(void *)(root + 332u)) {
                    break;
                }
                if (((1u << sw[7]) & a[8]) == 0u || algo_act[i] == 0u) {
                    continue;
                }
                ((void (*)(void *, void *))(uintptr_t)a[1])(slot, *out_frame);
            }
        }
    }

    drv = (uint32_t *)(uintptr_t)sw[1];
    if (drv[5] != 0u) {
        ((void (*)(void *, void *))(uintptr_t)drv[5])(slot, *out_frame);
    }
    return 0u;
}

/* =========================================================================
 * 5. Live TX Queue, Second BLE Channel, I2C Power & PPG Main Task
 * ========================================================================= */

/* sub_01e09bd0 @ 0x01e09bd0 (10_text1_tu00.S:18373) */
void fn_01e09bd0(void)
{
    fn_0200587e();
}

/* sub_01e09bd4 @ 0x01e09bd4 (10_text1_tu00.S:18381) */
uint32_t fn_01e09bd4(void)
{
    uint8_t *root = g_ram_3ab0;
    uint8_t *ch = root + 472u;
    uint16_t off = *(uint16_t *)(void *)(ch + 22u);
    uint16_t total = *(uint16_t *)(void *)(ch + 20u);
    uint16_t mtu = *(uint16_t *)(void *)(g_ram_4240 + 92u);
    uint16_t chunk = (uint16_t)(total - off);

    if (chunk >= mtu) {
        chunk = mtu;
    }

    uint8_t *ops = *(uint8_t **)(void *)(ch + 0u);
    void (*free_cb)(void *) = *(void (**)(void *))(void *)(ops + 16u);
    if (free_cb == NULL) {
        return 14u;
    }
    void (*done_cb)(uint32_t) = *(void (**)(uint32_t))(void *)(ops + 8u);
    if (done_cb == NULL) {
        return 14u;
    }

    uint8_t *buf = *(uint8_t **)(void *)(root + 488u);
    if (chunk != 0u) {
        int32_t res = fn_01e2c338(10u, 4u, 17u, (uint32_t)(uintptr_t)(buf + off),
                                  (uint32_t)chunk, 2u);
        uint16_t new_off = (uint16_t)(*(uint16_t *)(void *)(root + 494u) + chunk);
        *(uint16_t *)(void *)(root + 494u) = new_off;
        uint32_t ret = (res == 0) ? 0u : 3u;

        if (new_off >= *(uint16_t *)(void *)(root + 492u)) {
            uint8_t *ops2 = *(uint8_t **)(void *)(ch + 0u);
            void *p = *(void **)(void *)(ch + 16u);
            void (*f2)(void *) = *(void (**)(void *))(void *)(ops2 + 16u);
            f2(p);
            *(uint32_t *)(void *)(ch + 20u) = 0u;
            *(uint32_t *)(void *)(ch + 16u) = 0u;
        }
        return ret;
    }

    if (buf != NULL) {
        free_cb(buf);
        *(uint32_t *)(void *)(ch + 20u) = 0u;
        *(uint32_t *)(void *)(ch + 16u) = 0u;
        ops = *(uint8_t **)(void *)(ch + 0u);
        done_cb = *(void (**)(uint32_t))(void *)(ops + 8u);
    }
    done_cb(0u);
    return 0u;
}

/* sub_01e09c66 @ 0x01e09c66 (10_text1_tu00.S:18454) */
void fn_01e09c66(void *buf, uint32_t len)
{
    uint8_t *root = g_ram_3ab0;

    if (root[477] != 0u) {
        *(void **)(void *)(root + 488u) = buf;
        *(uint16_t *)(void *)(root + 492u) = (uint16_t)len;
        *(uint16_t *)(void *)(root + 494u) = 0u;
        fn_01e09bd4();
    }
}

/* sub_01e09caa @ 0x01e09caa (10_text1_tu00.S:18506) */
void fn_01e09caa(const void *item)
{
    if (fn_01e09c90() != 0u) {
        return;
    }

    uint32_t *ring = (uint32_t *)(void *)g_ram_3cb0;
    uint32_t wr = ring[13];
    ring[13] = fn_01e09c84(wr);
    rom_memcpy(g_ram_4890 + 224u + wr * 12u, item, 12u);

    uint32_t rd = ring[12];
    uint32_t nw = ring[13];
    uint32_t depth = (nw >= rd) ? (nw - rd) : (nw + 21u - rd);
    if (ring[14] < depth) {
        ring[14] = depth;
    }
}

/* tk5_settime_slot_store12 @ 0x01e09d0c (10_text1_tu00.S:18569) */
void fn_01e09d0c(void *out)
{
    if (fn_01e09cf6() != 0u) {
        return;
    }

    uint32_t *ring = (uint32_t *)(void *)g_ram_3cb0;
    uint32_t rd = ring[12];
    ring[12] = fn_01e09c84(rd);
    rom_memcpy(out, g_ram_4890 + 224u + rd * 12u, 12u);
}
void tk5_settime_slot_store12(void *out) __attribute__((alias("fn_01e09d0c")));

/* tk5_live_free_ish @ 0x01e09d3c (10_text1_tu00.S:18596) */
void fn_01e09d3c(void *buf, uint32_t len)
{
    if (fn_01e0387a() == 0u) {
        if (buf != NULL && len != 0u) {
            fn_01e32b90(buf);
        }
        return;
    }

    uint32_t item[3];
    item[0] = 1u;
    item[1] = (uint32_t)(uintptr_t)buf;
    item[2] = len;

    uint8_t *adv = g_ram_4240;
    if (adv[274] == 0u) {
        adv[274] = 1u;
        fn_01e06ed0(*(void **)(void *)(adv + 240u));
        fn_01e09c66(buf, (uint16_t)len);
        return;
    }

    if (fn_01e09c90() != 0u) {
        while (fn_01e09d0a() == 0u) {
            uint32_t tmp[3];
            fn_01e09d0c(tmp);
            if (tmp[1] == 0u) {
                fn_01e09bd0();
            }
            fn_01e32b90((void *)(uintptr_t)tmp[1]);
        }
    }
    fn_01e09caa(item);
}
void tk5_live_free_ish(void *buf, uint32_t len) __attribute__((alias("fn_01e09d3c")));

/* sub_01e09da0 @ 0x01e09da0 (10_text1_tu00.S:18653) */
void fn_01e09da0(uint32_t sub, const void *payload, uint32_t len)
{
    uint32_t total = len + 6u;
    uint8_t *buf = (uint8_t *)fn_01e32b3a(total);

    if (buf == NULL) {
        fn_01e09bd0();
    }
    buf[0] = 6u;
    buf[1] = (uint8_t)sub;
    buf[2] = (uint8_t)total;
    buf[3] = (uint8_t)(total >> 8);
    rom_memcpy(buf + 4u, payload, len);
    fn_01e09324(buf, (int)total);

    uint32_t len16 = (uint16_t)total;
    if (len16 != 0u && buf != NULL) {
        fn_01e09d3c(buf, len16);
    }
}

/* tk5_pwr_i2c_up @ 0x01e09de0 (10_text1_tu00.S:18691) */
uint32_t fn_01e09de0(void)
{
    volatile uint32_t *port = (volatile uint32_t *)(uintptr_t)1986560u;

    port[2] &= ~128u;
    port[5] &= ~128u;
    port[3] |= 128u;
    port[0] |= 128u;
    port[2] &= ~128u;
    port[2] &= ~256u;
    port[5] &= ~256u;
    port[3] |= 256u;
    port[0] |= 256u;
    port[2] &= ~256u;
    port[4] |= 128u;
    port[4] |= 256u;
    return 0u;
}
uint32_t tk5_pwr_i2c_up(void) __attribute__((alias("fn_01e09de0")));

/* tk5_pwr_i2c_down @ 0x01e09e26 (10_text1_tu00.S:18727) */
uint32_t fn_01e09e26(void)
{
    uint8_t *dev = g_ram_38b0;

    if (dev[224] == 0u) {
        rom_os_mutex_create(g_ram_4150);
        fn_01e09de0();
        dev[224] = 1u;
    }
    return 1u;
}
uint32_t tk5_pwr_i2c_down(void) __attribute__((alias("fn_01e09e26")));

/* sub_01e09e4c @ 0x01e09e4c (10_text1_tu00.S:18749) */
void fn_01e09e4c(void)
{
    fn_01e05b9c(31);
}

/* sub_01e09e52 @ 0x01e09e52 (10_text1_tu00.S:18758) */
uint32_t fn_01e09e52(void)
{
    fn_0200587e();
    return 1u;
}

/* tk5_meas_tail_099b8 @ 0x01e09e5c (10_text1_tu00.S:18769) */
void fn_01e09e5c(void)
{
    uint8_t *base = g_ram_253c;

    if (base[1085] == 0u) {
        return;
    }
    base[1085] = 0u;

    uint8_t *tmr = *(uint8_t **)(void *)(base + 544u);
    if (tmr != NULL) {
        fn_01e00e0a(tmr);
        fn_01e059b0(*(uint8_t **)(void *)(base + 544u));
        *(uint32_t *)(void *)(base + 544u) = 0u;
    }
    fn_01e098f4(*(uint32_t *)(void *)g_ram_08b0);
}
void tk5_meas_tail_099b8(void) __attribute__((alias("fn_01e09e5c")));

/* sub_01e09e92 @ 0x01e09e92 (10_text1_tu00.S:18796) */
void fn_01e09e92(uint32_t idx, uint32_t mask)
{
    if (idx > 15u || mask == 0u) {
        return;
    }

    uint8_t *slot = g_ram_3654 + idx * 36u;
    if (slot[32] == 0u) {
        return;
    }

    uint8_t *root = g_ram_3ab0;
    if (*(uint32_t *)(void *)(root + 332u) == 0u) {
        return;
    }

    uint32_t *sw = (uint32_t *)(void *)slot;
    uint32_t *algo_tbl = (uint32_t *)(void *)g_ram_4380;
    uint32_t *algo_act = (uint32_t *)(void *)g_ram_4400;
    int32_t seen = 0;

    for (uint32_t i = 0u; i < 32u; i++) {
        uint32_t *a = (uint32_t *)(uintptr_t)algo_tbl[i];
        if (a == NULL) {
            continue;
        }
        seen++;
        if (seen > *(int32_t *)(void *)(root + 332u)) {
            break;
        }
        if (a[2] == 0u) {
            continue;
        }
        if (((1u << sw[7]) & a[8]) == 0u) {
            continue;
        }
        uint32_t req = algo_act[i] & mask;
        if (req == 0u) {
            continue;
        }
        if (((int32_t (*)(void *, uint32_t *))(uintptr_t)a[2])(slot, &req) == 0) {
            sw[5] ^= req;
            algo_act[i] ^= req;
            uint32_t *a2 = (uint32_t *)(uintptr_t)algo_tbl[i];
            sw[6] &= ~(a2[7] & req);
        }
    }
}

/* sub_01e09f3e @ 0x01e09f3e (10_text1_tu00.S:18865) */
void fn_01e09f3e(void)
{
    uint8_t *base = g_ram_253c;
    uint8_t *dev = g_ram_38b0;

    rom_memset(base, 0, 1124u);
    fn_01e095d6(2000000u);
    if (fn_01e099b8() == -1) {
        fn_01e09a12(4u);
    } else {
        fn_01e09a24(4u);
    }

    uint16_t flags = *(uint16_t *)(void *)(dev + 72u);
    if (flags != 0u && fn_01e0443a() == 0u) {
        if ((flags & 4u) != 0u) {
            fn_01e068dc(5u, 1u);
        } else if ((flags & 1u) != 0u) {
            fn_01e068dc(6u, 1u);
        }
        fn_01e041a0((const char *)ro_01e3775b, (uint32_t)*(uint16_t *)(void *)(dev + 72u));
    }

    fn_01e04c68();
    fn_01e04c64();

    void *frame_ptr = NULL;
    int msg[16];

    for (;;) {
        int ret = rom_os_taskq_pend(NULL, msg, 16);
        if (ret != 13 || msg[0] != 2) {
            fn_01e04c64();
            continue;
        }

        uint32_t sub = (uint32_t)msg[1];
        fn_01e04c64();

        switch (sub) {
        case 30u: {
            uint32_t rc = fn_01e09a38(*(uint32_t *)(void *)g_ram_08b0, &frame_ptr);
            if (rc != 0u) {
                int32_t err_cnt = *(int32_t *)(void *)(dev + 292u) + 1;
                *(int32_t *)(void *)(dev + 292u) = err_cnt;
                if (err_cnt >= 3) {
                    *(uint32_t *)(void *)(dev + 292u) = 0u;
                    fn_01e07016();
                    fn_01e09e26();
                    fn_01e05be8();
                    fn_01e09e4c();
                    fn_01e09e52();
                }
            } else {
                uint32_t *fp = (uint32_t *)frame_ptr;
                uint32_t *holder = (uint32_t *)(uintptr_t)fp[1];
                int16_t *samples = (int16_t *)(uintptr_t)holder[0];
                rom_memcpy(base + 884u, samples, 6u);

                if (base[1090] != 0u) {
                    uint32_t cnt = (uint32_t)*(uint16_t *)(void *)fp;
                    if (samples != NULL && cnt != 0u) {
                        uint8_t fx = 0u;
                        uint8_t fy = 0u;
                        uint8_t fz = 0u;
                        int32_t sx = 0;
                        int32_t sy = 0;
                        int32_t sz = 0;
                        int16_t *p = samples;

                        for (uint32_t k = 0u; k < cnt; k++, p += 3) {
                            int32_t rx = fn_01e09b0c((uint32_t *)(void *)(base + 708u),
                                                     (int32_t)p[0], &fx);
                            int32_t ry = fn_01e09b0c((uint32_t *)(void *)(base + 728u),
                                                     (int32_t)p[1], &fy);
                            int32_t rz = fn_01e09b0c((uint32_t *)(void *)(base + 748u),
                                                     (int32_t)p[2], &fz);
                            if (fx != 0u && fy != 0u && fz != 0u) {
                                base[1090] = 0u;
                                *(int32_t *)(void *)(base + 1096u) = rx;
                                *(int32_t *)(void *)(base + 1100u) = ry;
                                *(int32_t *)(void *)(base + 1104u) = rz;
                                fn_01e03886((const char *)ro_01e36a30, rx, ry, rz);
                                if (rz < 5 || ry < 5 || rx < 5 || rx > 80 || ry > 80 || rz >= 81) {
                                    base[1089] = 0u;
                                } else if ((rx | ry | rz) >= 0) {
                                    base[1089] = 1u;
                                }
                            }
                            sx += (int32_t)p[0];
                            sy += (int32_t)p[1];
                            sz += (int32_t)p[2];
                        }

                        sx /= (int32_t)cnt;
                        sy /= (int32_t)cnt;
                        sz /= (int32_t)cnt;

                        int32_t sq = sx * sx + sy * sy + sz * sz;
                        uint64_t sq_d = fn_01e2b5c8(sq);
                        uint64_t rt_d = fn_01e27418((uint32_t)sq_d, (uint32_t)(sq_d >> 32));
                        int32_t mag = fn_01e2b538((uint32_t)rt_d, (uint32_t)(rt_d >> 32));
                        int32_t ax = (int32_t)fn_01e2a982((uint32_t)sx);
                        int32_t ay = (int32_t)fn_01e2a982((uint32_t)sy);
                        int32_t az = (int32_t)fn_01e2a982((uint32_t)sz);

                        *(int32_t *)(void *)(base + 1120u) = mag;
                        *(int32_t *)(void *)(base + 1108u) = sx;
                        *(int32_t *)(void *)(base + 1112u) = sy;
                        *(int32_t *)(void *)(base + 1116u) = sz;

                        uint8_t ok_axis = (ax <= 1300 && (uint32_t)(ax - 301) >= 399u &&
                                           ay <= 1300 && (uint32_t)(ay - 301) >= 399u &&
                                           az <= 1300 && (uint32_t)(az - 301) >= 399u)
                                              ? 1u
                                              : 0u;
                        base[1091] = ok_axis;

                        uint8_t tries = base[1092];
                        if (tries <= 2u && (ok_axis == 0u || base[1089] == 0u)) {
                            base[1092] = (uint8_t)(tries + 1u);
                            base[1090] = 1u;
                        }
                    }
                }

                rom_memcpy(base + 648u, samples, 6u);

                if (base[536] != 0u) {
                    uint32_t *fp2 = (uint32_t *)frame_ptr;
                    uint8_t *sbuf = (uint8_t *)(uintptr_t)((uint32_t *)(uintptr_t)fp2[1])[0];
                    for (uint32_t idx = 0u; idx < ((uint32_t *)frame_ptr)[0]; idx++) {
                        if (*(void **)(void *)(base + 528u) != NULL && base[536] != 0u) {
                            uint32_t *ring = (uint32_t *)(void *)(base + 512u);
                            if (fn_01e09b82(ring) <= 2u) {
                                uint32_t drop = fn_01e09b82(ring) - 3u;
                                uint32_t dummy = 0u;
                                while (drop != 0u) {
                                    fn_01e09b90(ring, &dummy);
                                    drop++;
                                }
                            }
                            int16_t *sp_cur = (int16_t *)(void *)(sbuf + idx * 6u);
                            fn_01e09bb0(ring, (uint32_t)(int32_t)sp_cur[0]);
                            fn_01e09bb0(ring, (uint32_t)(int32_t)sp_cur[1]);
                            fn_01e09bb0(ring, (uint32_t)(int32_t)sp_cur[2]);

                            uint32_t lim = *(uint16_t *)(void *)(base + 532u);
                            if (lim <= 166u) {
                                lim = 166u;
                            }
                            int32_t thresh = (int32_t)(lim - (uint32_t)base[534]) - 1;
                            if (thresh >= 200) {
                                thresh = 200;
                            }
                            int32_t avail = (int32_t)(fn_01e09b7a(ring) << 1) + 5;
                            if (avail >= thresh) {
                                uint8_t *tx = *(uint8_t **)(void *)(base + 528u);
                                tx[0] = 2u;
                                uint32_t pos;
                                if (base[534] != 0u) {
                                    uint8_t seq = base[535];
                                    base[535] = (uint8_t)(seq + 1u);
                                    tx[1] = seq;
                                    pos = 2u;
                                } else {
                                    pos = 1u;
                                }
                                int32_t ntri = thresh / 6;
                                for (int32_t t = 0; t < ntri; t++) {
                                    uint32_t vx = 0u;
                                    uint32_t vy = 0u;
                                    uint32_t vz = 0u;
                                    fn_01e09b90(ring, &vx);
                                    fn_01e09b90(ring, &vy);
                                    fn_01e09b90(ring, &vz);
                                    tx[pos + 0u] = (uint8_t)vx;
                                    tx[pos + 1u] = (uint8_t)(vx >> 8);
                                    tx[pos + 2u] = (uint8_t)vy;
                                    tx[pos + 3u] = (uint8_t)(vy >> 8);
                                    tx[pos + 4u] = (uint8_t)vz;
                                    tx[pos + 5u] = (uint8_t)(vz >> 8);
                                    pos += 6u;
                                }
                                uint32_t pay_len =
                                    ((uint32_t)base[534] | (uint32_t)(ntri * 6)) + 1u;
                                fn_01e09da0(8u, tx, pay_len);
                            }
                        }
                    }
                }

                *(uint32_t *)(void *)(dev + 292u) = 0u;
            }

            uint32_t ticks = *(uint32_t *)(void *)(dev + 296u) + 1u;
            *(uint32_t *)(void *)(dev + 296u) = ticks;
            uint32_t tot = *(uint32_t *)(void *)(dev + 300u) + *(uint32_t *)frame_ptr;
            *(uint32_t *)(void *)(dev + 300u) = tot;
            if (ticks >= 15u) {
                if (tot <= 19u) {
                    fn_01e07016();
                    fn_01e09e26();
                    fn_01e05be8();
                    fn_01e09e4c();
                    fn_01e09e52();
                }
                *(uint32_t *)(void *)(dev + 296u) = 0u;
                *(uint32_t *)(void *)(dev + 300u) = 0u;
            }
            break;
        }
        case 31u:
            fn_01e099b8();
            break;
        case 32u:
            fn_01e09e5c();
            break;
        case 34u:
            fn_01e03886((const char *)ro_01e36a47);
            fn_01e09e92(*(uint32_t *)(void *)g_ram_08b0, 2u);
            break;
        default:
            break;
        }
    }
}

/* =========================================================================
 * 6. VFS Open/Mutex Helpers, RTC Checkpoint Recovery & Sleep Record Pack
 * ========================================================================= */

/* sub_01e0a358 @ 0x01e0a358 (10_text1_tu00.S:19292) */
void *fn_01e0a358(const char *path)
{
    uint32_t attr_w[9];
    rom_memset(attr_w, 0, 36u);

    void *fp = fn_01e34288(path, (const char *)ro_01e36c2a);
    if (fp != NULL) {
        fn_01e34376(fp, attr_w);
    }
    return fp;
}

/* sub_01e0a388 @ 0x01e0a388 (10_text1_tu00.S:19319) */
uint32_t fn_01e0a388(void **out_mutex)
{
    if (out_mutex == NULL) {
        return 0u;
    }

    void *m = fn_01e32b3a(80u);
    int rc = rom_os_mutex_create(m);
    *out_mutex = m;
    return (rc == 0) ? 1u : 0u;
}

/* sub_01e0a3a6 @ 0x01e0a3a6 (10_text1_tu00.S:19341) */
void fn_01e0a3a6(void)
{
    if (fn_01e040ae() == 0u) {
        return;
    }

    uint32_t *hdr = (uint32_t *)(void *)g_ram_2b24;
    fn_01e04446(hdr, 34u, 8u);
    if (hdr[0] != 305419896u || hdr[1] >= 129u) {
        fn_01e046ca();
    }
}

/* sub_01e0a3d6 @ 0x01e0a3d6 (10_text1_tu00.S:19365) */
int32_t fn_01e0a3d6(void)
{
    uint8_t *dev = g_ram_38b0;

    *(uint16_t *)(void *)(dev + 78u) = 0u;
    fn_01e343fe(*(void **)(void *)(dev + 348u), 0, 0);
    return fn_01e04106(*(void **)(void *)(dev + 348u));
}

/* sub_01e0a3fa @ 0x01e0a3fa (10_text1_tu00.S:19383) */
void fn_01e0a3fa(void)
{
    uint8_t *dev = g_ram_38b0;

    dev[376] = 0u;
    if (*(uint32_t *)(void *)(dev + 380u) != 0u) {
        return;
    }
    if (fn_01e0443a() == 0u || fn_01e040ae() == 0u) {
        return;
    }

    fn_01e07fe0((void **)(void *)(dev + 380u), (const char *)ro_01e374c4, 0u, 30000u, 1u,
                (void *)(uintptr_t)fn_01e0c4f8);
    fn_01e06ed0(*(void **)(void *)(dev + 380u));
}

/* sub_01e0a448 @ 0x01e0a448 (10_text1_tu00.S:19415) */
void fn_01e0a448(void)
{
    if (fn_01e040ae() == 0u) {
        return;
    }

    uint8_t *dev = g_ram_38b0;
    *(uint16_t *)(void *)(dev + 78u) = 0u;

    uint32_t best_w[8];
    uint8_t *best = (uint8_t *)(void *)best_w;
    rom_memset(best, 0, 32u);

    for (uint32_t i = 0u; i <= 127u; i++) {
        uint32_t cur_w[8];
        uint8_t *cur = (uint8_t *)(void *)cur_w;
        rom_memset(cur, 0, 32u);
        fn_01e343fe(*(void **)(void *)(dev + 348u), (int32_t)(i * 32u), 0);
        fn_01e343c0(*(void **)(void *)(dev + 348u), cur, 32u);
        uint32_t crc = fn_01e04474(cur, 28u, NULL);
        if (*(uint16_t *)(void *)cur != 4660u || crc != cur_w[7]) {
            break;
        }
        *(uint16_t *)(void *)(dev + 78u) = (uint16_t)(i + 1u);
        rom_memcpy(best, cur, 32u);
    }

    if (*(uint16_t *)(void *)best == 4660u) {
        g_ram_4240[273] = 1u;
        uint32_t ts = best_w[1] + 5u;
        if (ts <= fn_01e04076()) {
            ts = fn_01e04076();
        }
        fn_01e0406a(ts);

        uint32_t dist_f = best_w[4];
        int32_t cmp = fn_01e2b092(dist_f, 1008981770u);
        uint16_t cal_u16 = *(uint16_t *)(void *)(best + 2u);
        uint32_t steps = best_w[2];
        if (cmp > 0 || steps != 0u || cal_u16 != 0u) {
            uint8_t *base = g_ram_253c;
            uint8_t *bank = base + 552u;
            *(uint32_t *)(void *)(bank + 0u) = steps;
            *(uint32_t *)(void *)(bank + 88u) = dist_f;
            uint32_t cal_f = fn_01e2bd84((uint32_t)cal_u16);
            *(uint32_t *)(void *)(bank + 92u) = cal_f;
            *(uint32_t *)(void *)(base + 840u) = steps;
            *(uint32_t *)(void *)(base + 844u) = dist_f;
            *(uint32_t *)(void *)(base + 848u) = cal_f;
            fn_01e09204();
            if (*(uint32_t *)(void *)(bank + 0u) > *(uint32_t *)(void *)(g_ram_29d8 + 152u)) {
                base[1086] = 1u;
            }
        }
    }

    fn_01e0a3fa();
}

/* sub_01e0a550 @ 0x01e0a550 (10_text1_tu00.S:19519) */
void fn_01e0a550(void)
{
    fn_01e04106(*(void **)(void *)(g_ram_38b0 + 356u));
}

/* sub_01e0a5fc @ 0x01e0a5fc (10_text1_tu00.S:19614) */
void fn_01e0a5fc(void)
{
    uint8_t *root = g_ram_3ab0;
    uint32_t v = *(uint32_t *)(void *)(root + 360u);

    if ((v >> 12) != 23205u) {
        return;
    }
    uint32_t next = (v & 63u) + 1u;
    if (next > 4u) {
        next = 0u;
    }
    *(uint32_t *)(void *)(root + 360u) = 95047680u | next;
    fn_01e32d08();

    const uint32_t *tbl = (const uint32_t *)(const void *)ro_01e387d4;
    fn_01e04004(tbl[next]);
}

/* sub_01e0a65c @ 0x01e0a65c (10_text1_tu00.S:19663) */
uint32_t fn_01e0a65c(uint8_t *hdr, uint8_t *arr, uint32_t kind, uint32_t ts, uint32_t dur)
{
    switch (kind) {
    case 0u:
        rom_memset(hdr, 0, 20u);
        *(uint16_t *)(void *)(hdr + 12u) = 65535u;
        *(uint32_t *)(void *)(hdr + 4u) = ts;
        return ts;
    case 1u:
        fn_01e0a640(arr + ((uint32_t)*(uint16_t *)(void *)(hdr + 2u) << 3), 242u, ts, dur);
        (*(uint16_t *)(void *)(hdr + 2u))++;
        *(uint16_t *)(void *)(hdr + 18u) =
            (uint16_t)(*(uint16_t *)(void *)(hdr + 18u) + (uint16_t)dur);
        return ts + dur;
    case 2u:
        fn_01e0a640(arr + ((uint32_t)*(uint16_t *)(void *)(hdr + 2u) << 3), 241u, ts, dur);
        (*(uint16_t *)(void *)(hdr + 2u))++;
        *(uint16_t *)(void *)(hdr + 16u) =
            (uint16_t)(*(uint16_t *)(void *)(hdr + 16u) + (uint16_t)dur);
        return ts + dur;
    case 3u:
        *(uint32_t *)(void *)(hdr + 8u) = ts;
        return ts;
    case 5u:
        fn_01e0a640(arr + ((uint32_t)*(uint16_t *)(void *)(hdr + 2u) << 3), 243u, ts, dur);
        (*(uint16_t *)(void *)(hdr + 2u))++;
        *(uint16_t *)(void *)(hdr + 14u) =
            (uint16_t)(*(uint16_t *)(void *)(hdr + 14u) + (uint16_t)dur);
        return ts + dur;
    case 6u:
        fn_01e0a640(arr + ((uint32_t)*(uint16_t *)(void *)(hdr + 2u) << 3), 244u, ts, dur);
        (*(uint16_t *)(void *)(hdr + 2u))++;
        return ts + dur;
    default:
        return ts;
    }
}

/* =========================================================================
 * 7. History Storage Append, Truncation & Debug Dump (C26)
 * ========================================================================= */

/* sub_01e0a6f2 @ 0x01e0a6f2 (10_text1_tu00.S:19754) */
void fn_01e0a6f2(uint32_t a0, uint32_t a1, uint32_t ts)
{
    if (fn_01e0443a() == 0u) {
        return;
    }

    uint8_t *hist = g_ram_29d8;
    hist[1607] = 1u;

    uint32_t cnt = *(uint32_t *)(void *)(hist + 1304u);
    uint32_t cur_cnt = cnt;
    uint32_t *meta = (uint32_t *)(void *)(hist + 1296u);

    if (cnt >= 1008u) {
        uint32_t diff = cnt - *(uint32_t *)(void *)(hist + 1308u);
        uint32_t keep = (diff < 144u) ? diff : 144u;
        if (keep == 0u) {
            uint16_t zero16 = 0u;
            for (uint32_t k = 0u; k < 7u; k++) {
                fn_01e04164(43u + k, &zero16, 1u);
            }
            cur_cnt = 0u;
            meta[3] = 0u;
            meta[2] = 0u;
            meta[1] = 6u;
            meta[0] = 6u;
        } else {
            uint32_t blk_idx = (cnt - 144u) / 144u;
            uint8_t *b864 = (uint8_t *)fn_01e32b3a(864u);
            if (b864 == NULL) {
                fn_01e04a14();
            }
            rom_memset(b864, 0, 864u);

            uint32_t keep_bytes = keep * 6u;
            uint8_t *bkeep = (uint8_t *)fn_01e32b3a(keep_bytes);
            if (bkeep == NULL) {
                fn_01e04a14();
            }
            rom_memset(bkeep, 0, keep_bytes);

            fn_01e04446(b864, (uint32_t)(uint16_t)blk_idx + 43u, 864u);
            if (diff <= 143u) {
                uint32_t rem = (cnt - keep) % 144u;
                rom_memcpy(bkeep, b864 + rem * 6u, keep_bytes);
                fn_01e04164(43u, bkeep, keep_bytes);
            } else {
                fn_01e04164(43u, b864, 864u);
            }
            fn_01e32b90(bkeep);
            fn_01e32b90(b864);

            uint16_t zero16 = 0u;
            for (uint32_t k = 1u; k <= 6u; k++) {
                fn_01e04164(43u + k, &zero16, 1u);
            }
            meta[3] = 0u;
            meta[2] = keep;
            meta[1] = 6u;
            meta[0] = keep_bytes + 6u;
            cur_cnt = keep;
        }
    }

    uint32_t rec_w[2];
    uint8_t *rec = (uint8_t *)(void *)rec_w;
    rec[4] = (uint8_t)a0;
    rec[5] = (uint8_t)a1;
    if (ts <= 767836799u) {
        ts = fn_01e04076();
        cur_cnt = *(uint32_t *)(void *)(hist + 1304u);
    }
    rec_w[0] = ts;

    uint32_t page = cur_cnt / 144u;
    uint32_t slot = cur_cnt % 144u;
    uint8_t *buf = (uint8_t *)fn_01e32b3a(864u);
    if (buf == NULL) {
        fn_01e04a14();
    }
    rom_memset(buf, 0, 2u);

    uint32_t vm_id = (uint32_t)(uint8_t)page + 43u;
    if (slot != 0u) {
        uint32_t off = slot * 6u;
        fn_01e04446(buf, vm_id, off);
        rom_memcpy(buf + off, rec, 6u);
    } else {
        rom_memcpy(buf, rec, 6u);
    }

    fn_01e04164(vm_id, buf, 864u);
    meta[2] += 1u;
    meta[0] += 6u;
    fn_01e32b90(buf);
    fn_01e0477a();

    uint32_t tot = meta[2];
    fn_01e03886((const char *)ro_01e36d91, a1, a0, tot, tot - meta[3]);
}

/* sub_01e0a8ca @ 0x01e0a8ca (10_text1_tu00.S:19945) */
void fn_01e0a8ca(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t ts)
{
    if (fn_01e0443a() == 0u) {
        return;
    }

    uint8_t *hist = g_ram_29d8;
    uint8_t *dev = g_ram_38b0;
    hist[1607] = 1u;

    uint32_t cnt = *(uint32_t *)(void *)(hist + 1324u);
    if (cnt >= 1024u) {
        uint32_t diff = cnt - *(uint32_t *)(void *)(hist + 1328u);
        uint32_t keep = (diff < 144u) ? diff : 144u;
        if (keep == 0u) {
            fn_01e04106(*(void **)(void *)(dev + 340u));
        } else {
            uint32_t start = cnt - keep;
            uint32_t nbytes = keep << 3;
            uint8_t *buf = (uint8_t *)fn_01e32b3a(nbytes);
            if (buf == NULL) {
                fn_01e04a14();
            }
            rom_memset(buf, 0, nbytes);
            void **fpp = (void **)(void *)(dev + 340u);
            fn_01e343fe(*fpp, (int32_t)((start << 3) & 524280u), 0);
            fn_01e343c0(*fpp, buf, nbytes);
            fn_01e04106(*fpp);
            fn_01e343fe(*fpp, 0, 0);
            fn_01e344d4(*fpp, buf, nbytes);
            if (buf != NULL) {
                fn_01e32b90(buf);
            }
        }
        *(uint32_t *)(void *)(hist + 1328u) = 0u;
        *(uint32_t *)(void *)(hist + 1324u) = keep;
    }

    if (ts <= 767836799u) {
        ts = fn_01e04076();
    }

    uint32_t rec_w[2];
    uint8_t *rec = (uint8_t *)(void *)rec_w;
    rec_w[0] = ts;
    rec[4] = (uint8_t)a0;
    rec[5] = (uint8_t)a1;
    rec[6] = (uint8_t)a2;
    rec[7] = (uint8_t)a3;

    uint32_t dt_w[2];
    fn_01e03d44((uint8_t *)(void *)dt_w, ts);
    (void)fn_01e04076();

    uint32_t cur = *(uint32_t *)(void *)(hist + 1324u);
    if (cur == 0u) {
        fn_01e04106(*(void **)(void *)(dev + 340u));
        cur = *(uint32_t *)(void *)(hist + 1324u);
    }

    fn_01e343fe(*(void **)(void *)(dev + 340u), (int32_t)(cur << 3), 0);
    fn_01e344d4(*(void **)(void *)(dev + 340u), rec, 8u);

    uint32_t *meta = (uint32_t *)(void *)(hist + 1316u);
    meta[2] += 1u;
    meta[0] += 8u;
    fn_01e0478e();
}

/* sub_01e0a9f0 @ 0x01e0a9f0 (10_text1_tu00.S:20058, absorbs fn_01e0ab00) */
void fn_01e0a9f0(uint8_t *rec20)
{
    if (fn_01e0443a() == 0u) {
        return;
    }

    uint8_t *hist = g_ram_29d8;
    uint8_t *dev = g_ram_38b0;
    uint32_t *meta = (uint32_t *)(void *)(hist + 1444u);
    uint32_t cnt = *(uint32_t *)(void *)(hist + 1452u);

    if (cnt >= 504u) {
        uint32_t diff = cnt - *(uint32_t *)(void *)(hist + 1456u);
        uint32_t keep = (diff < 72u) ? diff : 72u;
        if (keep == 0u) {
            if (fn_01e04106(*(void **)(void *)(dev + 332u)) != 0) {
                return;
            }
            meta[3] = 0u;
            meta[2] = 0u;
            meta[1] = 0u;
            meta[0] = 0u;
        } else {
            uint32_t nbytes = keep * 20u;
            uint8_t *buf = (uint8_t *)fn_01e32b3a(nbytes);
            if (buf == NULL) {
                fn_01e04a14();
            }
            void **fpp = (void **)(void *)(dev + 332u);
            fn_01e343fe(*fpp, (int32_t)((meta[2] - keep) * 20u), 0);
            fn_01e34512(*fpp);
            fn_01e343c0(*fpp, buf, nbytes);
            fn_01e04106(*fpp);
            fn_01e343fe(*fpp, 0, 0);
            fn_01e34512(*fpp);
            fn_01e344d4(*fpp, buf, nbytes);
            fn_01e32b90(buf);
            meta[3] = 0u;
            meta[2] = keep;
            meta[1] = 0u;
            meta[0] = nbytes;
        }
    }

    uint16_t crc = fn_01e092f0(rec20, 18, NULL);
    rec20[18] = (uint8_t)crc;
    rec20[19] = (uint8_t)(crc >> 8);

    void *fp = *(void **)(void *)(dev + 332u);
    if (fp == NULL) {
        return;
    }

    uint32_t cur = *(uint32_t *)(void *)(hist + 1452u);
    if (cur == 0u) {
        fn_01e04106(fp);
        meta[3] = 0u;
        meta[2] = 0u;
        meta[1] = 0u;
        meta[0] = 0u;
        fp = *(void **)(void *)(dev + 332u);
    }

    fn_01e343fe(fp, (int32_t)(uint16_t)(cur * 20u), 0);
    uint32_t wr = fn_01e344d4(*(void **)(void *)(dev + 332u), rec20, 20u);
    meta[2] += 1u;
    meta[0] += 20u;
    fn_01e047a2();
    fn_01e041a0((const char *)ro_01e36e61, meta[2], meta[3], wr);
}

/* Absorbed C26 tail (zero external callers) */
void fn_01e0ab00(void) {}

/* sub_01e0ab1a @ 0x01e0ab1a (10_text1_tu00.S:20185) */
void fn_01e0ab1a(void)
{
    uint8_t *hist = g_ram_29d8;

    hist[1607] = 1u;
    fn_01e03886((const char *)ro_01e372bb, *(uint32_t *)(void *)(hist + 1668u));
    if (*(uint32_t *)(void *)(hist + 1668u) != 0u) {
        fn_01e04106(*(void **)(void *)(g_ram_38b0 + 360u));
        uint32_t *meta = (uint32_t *)(void *)(hist + 1660u);
        meta[3] = 0u;
        meta[2] = 0u;
        meta[0] = 20u;
        meta[1] = 20u;
        fn_01e04822();
    }
    fn_01e03886((const char *)ro_01e372e4);
    hist[1607] = 0u;
}

/* sub_01e0ab6e @ 0x01e0ab6e (10_text1_tu00.S:20219) */
void fn_01e0ab6e(const void *rec28)
{
    if (fn_01e0443a() == 0u) {
        return;
    }

    uint8_t *hist = g_ram_29d8;
    uint8_t *dev = g_ram_38b0;
    hist[1607] = 1u;

    uint32_t cnt = *(uint32_t *)(void *)(hist + 1668u);
    uint32_t keep = cnt;
    uint32_t *meta = (uint32_t *)(void *)(hist + 1660u);

    if (cnt >= 288u) {
        uint32_t diff = cnt - *(uint32_t *)(void *)(hist + 1672u);
        keep = (diff < 48u) ? diff : 48u;
        if (keep == 0u) {
            fn_01e04106(*(void **)(void *)(dev + 360u));
            meta[3] = 0u;
            meta[2] = 0u;
            meta[0] = 20u;
            meta[1] = 20u;
            fn_01e04106(*(void **)(void *)(dev + 360u));
        } else {
            uint32_t start = cnt - keep;
            uint32_t nbytes = keep * 28u;
            uint8_t *buf = (uint8_t *)fn_01e32b3a(nbytes);
            if (buf == NULL) {
                fn_01e04a14();
            }
            void **fpp = (void **)(void *)(dev + 360u);
            fn_01e343fe(*fpp, (int32_t)((uint32_t)(uint16_t)start * 28u), 0);
            fn_01e343c0(*fpp, buf, nbytes);
            fn_01e04106(*fpp);
            fn_01e343fe(*fpp, 0, 0);
            fn_01e344d4(*fpp, buf, nbytes);
            fn_01e32b90(buf);
            meta[3] = 0u;
            meta[2] = keep;
            meta[1] = 20u;
            meta[0] = nbytes + 20u;
        }
    } else if (keep == 0u) {
        fn_01e04106(*(void **)(void *)(dev + 360u));
    }

    uint32_t ts = fn_01e04076();
    uint32_t local_w[7];
    uint8_t *local = (uint8_t *)(void *)local_w;
    rom_memcpy(local, rec28, 28u);
    local_w[0] = ts;

    uint16_t crc = fn_01e092f0(local, 26, NULL);
    local[26] = (uint8_t)crc;
    local[27] = (uint8_t)(crc >> 8);

    uint32_t cur = *(uint32_t *)(void *)(hist + 1668u);
    fn_01e343fe(*(void **)(void *)(dev + 360u), (int32_t)(cur * 28u), 0);
    fn_01e344d4(*(void **)(void *)(dev + 360u), local, 28u);

    meta[2] += 1u;
    meta[0] += 28u;
    fn_01e04822();
    hist[1607] = 0u;
}

/* sub_01e0ac96 @ 0x01e0ac96 (10_text1_tu00.S:20338) */
void fn_01e0ac96(void)
{
    uint32_t mode = *(uint32_t *)(void *)(g_ram_3ab0 + 356u);
    uint8_t *hist = g_ram_29d8;
    uint8_t *dev = g_ram_38b0;

    if (mode == 2u) {
        int32_t cnt = *(int32_t *)(void *)(hist + 1304u);
        fn_01e03886((const char *)ro_01e36f99, cnt, *(uint32_t *)(void *)(hist + 1308u));
        if (cnt != 0) {
            uint8_t *buf = (uint8_t *)fn_01e32b3a(864u);
            if (buf != NULL) {
                for (uint32_t blk = 0u; blk < 7u; blk++) {
                    rom_memset(buf, 0, 864u);
                    fn_01e040ba(*(void **)(void *)(hist + 340u));
                    fn_01e04446(buf, blk + 43u, 864u);
                    fn_01e0415a(*(void **)(void *)(hist + 340u));

                    int32_t rem = cnt - (int32_t)(blk * 144u);
                    uint8_t *p = buf;
                    for (int32_t j = 0; j <= 143 && j < rem; j++, p += 6) {
                        uint32_t ts = (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
                                      ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
                        uint32_t dt_w[2];
                        uint8_t *dt = (uint8_t *)(void *)dt_w;
                        fn_01e03d44(dt, ts);
                        fn_01e03886((const char *)ro_01e36fd5,
                                    (uint32_t)*(uint16_t *)(void *)dt, (uint32_t)dt[2],
                                    (uint32_t)dt[3], (uint32_t)dt[4], (uint32_t)dt[5],
                                    (uint32_t)dt[6], (uint32_t)p[5], (uint32_t)p[4]);
                        fn_01e00e44(100u);
                        fn_01e04c64();
                    }
                }
                fn_01e32b90(buf);
            }
        }
        fn_01e03886((const char *)ro_01e36fba);
        return;
    }

    if (mode == 3u) {
        int32_t cnt = *(int32_t *)(void *)(hist + 1324u);
        fn_01e03886((const char *)ro_01e37004, cnt, *(uint32_t *)(void *)(hist + 1328u));
        if (cnt != 0) {
            for (int32_t i = 0; i < cnt; i++) {
                uint32_t rec_w[2];
                uint8_t *rec = (uint8_t *)(void *)rec_w;
                fn_01e343fe(*(void **)(void *)(dev + 340u), i * 8, 0);
                fn_01e343c0(*(void **)(void *)(dev + 340u), rec, 8u);

                uint32_t dt_w[2];
                uint8_t *dt = (uint8_t *)(void *)dt_w;
                fn_01e03d44(dt, rec_w[0]);
                fn_01e03886((const char *)ro_01e37040,
                            (uint32_t)*(uint16_t *)(void *)dt, (uint32_t)dt[2], (uint32_t)dt[3],
                            (uint32_t)dt[4], (uint32_t)dt[5], (uint32_t)dt[6], (uint32_t)rec[5],
                            (uint32_t)rec[6], (uint32_t)rec[7]);
                fn_01e00e44(100u);
                fn_01e04c64();
            }
        }
        fn_01e03886((const char *)ro_01e37025);
        return;
    }

    if (mode == 255u) {
        uint32_t cnt = *(uint32_t *)(void *)(hist + 336u);
        fn_01e03886((const char *)ro_01e37070, cnt);
        if (cnt != 0u) {
            fn_01e040ba(*(void **)(void *)(hist + 340u));
            for (uint32_t i = 0u; i != cnt; i++) {
                uint32_t rec_w[16];
                uint8_t *rec = (uint8_t *)(void *)rec_w;
                fn_01e343fe(*(void **)(void *)(dev + 328u), (int32_t)(i * 64u), 0);
                fn_01e343c0(*(void **)(void *)(dev + 328u), rec, 64u);

                uint32_t dt_w[2];
                uint8_t *dt = (uint8_t *)(void *)dt_w;
                fn_01e03d44(dt, rec_w[0]);
                fn_01e03886((const char *)ro_01e37099, i,
                            (uint32_t)*(uint16_t *)(void *)dt, (uint32_t)dt[2], (uint32_t)dt[3],
                            (uint32_t)dt[4], (uint32_t)dt[5], (uint32_t)dt[6],
                            (const char *)(rec + 4u));
                fn_01e00e44(100u);
                fn_01e04c64();
            }
            fn_01e0415a(*(void **)(void *)(hist + 340u));
        }
        fn_01e03886((const char *)ro_01e37084);
        return;
    }

    if (mode == 24u) {
        uint32_t cnt = *(uint32_t *)(void *)(hist + 1668u);
        fn_01e03886((const char *)ro_01e370c4, cnt);
        if (cnt == 0u) {
            fn_01e03886((const char *)ro_01e370e6);
            return;
        }
        for (uint32_t i = 0u; i < cnt; i++) {
            uint32_t rec_w[7];
            uint8_t *rec = (uint8_t *)(void *)rec_w;
            fn_01e343fe(*(void **)(void *)(dev + 360u), (int32_t)(i * 28u), 0);
            fn_01e343c0(*(void **)(void *)(dev + 360u), rec, 28u);

            uint32_t dt_w[2];
            uint8_t *dt = (uint8_t *)(void *)dt_w;
            fn_01e03d44(dt, rec_w[0]);
            fn_01e03886((const char *)ro_01e3765b,
                        (uint32_t)*(uint16_t *)(void *)dt, (uint32_t)dt[2], (uint32_t)dt[3],
                        (uint32_t)dt[4], (uint32_t)dt[5], (uint32_t)dt[6],
                        (uint32_t)rec[4], (uint32_t)rec[5], (uint32_t)rec[8], (uint32_t)rec[9],
                        (uint32_t)rec[6], (uint32_t)rec[7], (uint32_t)rec[10], (uint32_t)rec[11],
                        (int32_t)(int8_t)rec[12], (uint32_t)rec[13],
                        (uint32_t)*(uint16_t *)(void *)(rec + 14u));
            fn_01e00e44(100u);
            fn_01e04c64();
        }
        fn_01e03886((const char *)ro_01e37109);
        return;
    }

    if (mode == 21u) {
        int32_t cnt = *(int32_t *)(void *)(hist + 1452u);
        fn_01e03886((const char *)ro_01e36f08, cnt, *(uint32_t *)(void *)(hist + 1456u));
        if (cnt != 0) {
            for (int32_t i = 0; i < cnt && (uint32_t)i < 504u; i++) {
                uint32_t rec_w[5];
                uint8_t *rec = (uint8_t *)(void *)rec_w;
                rom_memset(rec, 0, 20u);

                fn_01e040ba(*(void **)(void *)(hist + 340u));
                fn_01e343fe(*(void **)(void *)(dev + 332u), i * 20, 0);
                fn_01e343c0(*(void **)(void *)(dev + 332u), rec, 20u);
                fn_01e0415a(*(void **)(void *)(hist + 340u));

                uint16_t crc = fn_01e092f0(rec, 18, NULL);
                uint16_t exp = (uint16_t)((uint32_t)rec[18] | ((uint32_t)rec[19] << 8));
                if (crc == exp) {
                    uint32_t dt_w[2];
                    uint8_t *dt = (uint8_t *)(void *)dt_w;
                    fn_01e03d44(dt, rec_w[0]);
                    fn_01e03886((const char *)ro_01e36f4e,
                                (uint32_t)*(uint16_t *)(void *)dt, (uint32_t)dt[2],
                                (uint32_t)dt[3], (uint32_t)dt[4], (uint32_t)dt[5],
                                (uint32_t)dt[6], (uint32_t)rec[9], (uint32_t)rec[13],
                                (uint32_t)rec[14]);
                } else {
                    fn_01e03886((const char *)ro_01e36f82);
                }
                fn_01e00e44(100u);
                fn_01e04c64();
            }
        }
        fn_01e03886((const char *)ro_01e36f2e);
    }
}

#else
typedef int tk5_ycbt_rtc_sched_host_stub_t;
#endif
