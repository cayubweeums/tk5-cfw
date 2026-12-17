/* TK5 GH3018 / SC7R30 PPG HAL & Sensor Drivers
 * (Slice S09 of asm/reloc/10_text1_tu00.S, lines 23534..26696).
 *
 * Dissolves all 41 unreplaced gates in 0x01e0cc48..0x01e0e9a2:
 *   fn_01e0cc48 (tk5_bphr_evt16_continue),
 *   fn_01e0d462 (tk5_bphr_evt16_setup),
 *   fn_01e0d4de (tk5_bphr_evt16_open),
 *   fn_01e0d526, fn_01e0d54e,
 *   fn_01e0d570 (+ absorbed C31 fn_01e0dd9c),
 *   fn_01e0deba (icfg), fn_01e0df0e, fn_01e0df12, fn_01e0df16,
 *   fn_01e0e08e, fn_01e0e110, fn_01e0e214, fn_01e0e21e,
 *   fn_01e0e27e (tk5_hist_flag13_tail_goto), fn_01e0e2a8,
 *   fn_01e0e31c (csync),
 *   fn_01e0e380 (csync, tk5_charge_bits_or),
 *   fn_01e0e3ac (tk5_meas_type_walk),
 *   fn_01e0e3d4, fn_01e0e494, fn_01e0e4c8, fn_01e0e4e0, fn_01e0e4e4,
 *   fn_01e0e4ec,
 *   fn_01e0e4f8 (+ absorbed C32 fn_01e0e5d8 w/ indirect tail-call),
 *   fn_01e0e5ee, fn_01e0e62a, fn_01e0e644, fn_01e0e674, fn_01e0e6b2,
 *   fn_01e0e6cc (tk5_measure_enable_bit),
 *   fn_01e0e70c, fn_01e0e726, fn_01e0e760,
 *   fn_01e0e774 (tk5_live_flags_bit5_tail_off),
 *   fn_01e0e7c2 (tk5_live_arm),
 *   fn_01e0e93e,
 *   fn_01e0e9a2 (tk5_live_tx_alt_09d3c).
 *
 * Already implemented in src/power/fuel_lut.c (NOT duplicated here):
 *   fn_01e0d53a, fn_01e0e2bc, fn_01e0e2d0, fn_01e0e4b4,
 *   fn_01e0e4c0, fn_01e0e4c4, fn_01e0e4f6.
 */

#include <stddef.h>
#include <stdint.h>

#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

#define TK5_CSYNC() __asm__ volatile("csync" ::: "memory")

static inline uint32_t tk5_read_icfg(void)
{
    uint32_t val;
    __asm__ volatile("%0 = icfg" : "=r"(val));
    return val;
}

/* Rodata symbols (asm/reloc/20_rodata.S) */
extern const uint8_t ro_01e36498[];
extern const uint8_t ro_01e3655f[];
extern const uint8_t ro_01e3656f[];
extern const uint8_t ro_01e36580[];
extern const uint8_t ro_01e36587[];
extern const uint8_t ro_01e3658e[];
extern const uint8_t ro_01e36595[];
extern const uint8_t ro_01e37558[];
extern const uint8_t ro_01e37562[];
extern const uint8_t ro_01e37585[];
extern const uint8_t ro_01e375a7[];
extern const uint8_t ro_01e3764e[];
extern const uint8_t ro_01e37988[];
extern const uint8_t ro_01e3894c[];
extern const uint8_t ro_01e38974[];
extern const uint8_t ro_01e3899c[];

/* External C / asm callees & callback targets */
extern void        fn_01e00e44(uint32_t ms);
extern void        fn_01e02e62(uint32_t cmd);
extern void        fn_01e03886(const char *fmt, ...);
extern void        fn_01e03d44(void *dt8_out, uint32_t epoch);
extern void        fn_01e03e8e(void);
extern uint32_t    fn_01e04076(void);
extern uint32_t    fn_01e040ae(void);
extern void        fn_01e04164(uint32_t id, const void *buf, uint32_t len);
extern void        fn_01e041a0(const char *fmt, ...);
extern uint32_t    fn_01e0443a(void);
extern uint32_t    fn_01e04474(const uint8_t *buf, uint32_t len, const uint32_t *seed_ptr);
extern void        fn_01e04c64(void);
extern void        fn_01e04d88(void);
extern void        fn_01e057ee(const void *cfg16);
extern void        fn_01e0591a(void);
extern void        fn_01e05c40(void);
extern void        fn_01e05d8e(uint32_t ch, uint32_t on);
extern void        fn_01e0678a(void *out_state);
extern uint32_t    fn_01e069a8(void);
extern void        fn_01e069b4(uint32_t v);
extern void        fn_01e06ed0(uint32_t handle);
extern void        fn_01e07016(void);
extern int32_t     fn_01e07f64(uint32_t addr, const void *wbuf, uint32_t wlen,
                               void *rbuf, uint32_t rlen);
extern uint32_t    fn_01e07fe0(void *slot, const void *name, uint32_t a2,
                               uint32_t period_ms, uint32_t repeat, void (*cb)(void));
extern void        fn_01e0801a(void);
extern void        fn_01e08046(void);
extern void        fn_01e0806e(void);
extern void        fn_01e080a0(void);
extern void        fn_01e080b0(void);
extern uint32_t    fn_01e08106(void);
extern uint32_t    fn_01e08124(uint32_t hr);
extern void        fn_01e08194(void);
extern void        fn_01e08286(uint32_t hr_f32, uint32_t *sbp_f32, uint32_t *dbp_f32);
extern void        fn_01e088ee(void);
extern void        fn_01e08902(void);
extern void        fn_01e08916(void);
extern void        fn_01e08934(void);
extern uint32_t    fn_01e092e4(void);
extern void        fn_01e09324(void *pkt, uint32_t len);
extern void        fn_01e093d4(void *pkt, uint32_t len);
extern int         fn_01e09590(void);
extern void        fn_01e095d6(uint32_t us);
extern uint32_t    fn_01e09660(void *drv, void *handle_out);
extern uint32_t    fn_01e09808(int32_t handle, uint32_t mask);
extern void        fn_01e098f4(int32_t handle);
extern void        fn_01e09a12(uint32_t bits);
extern void        fn_01e09a24(uint32_t bits);
extern uint32_t    fn_01e09a38(int32_t handle, void *pkt_out);
extern uint32_t    fn_01e09b7a(uint32_t *obj);
extern uint32_t    fn_01e09b82(void *ring);
extern void        fn_01e09b90(void *ring, void *val_out);
extern void        fn_01e09bb0(void *ring, uint32_t val);
extern void        fn_01e09d3c(void *buf, uint32_t len);
extern void        fn_01e09da0(uint32_t cmd, const void *buf, uint32_t len);
extern uint32_t    fn_01e09e26(void);
extern uint32_t    fn_01e0a33e(uint32_t idx, uint32_t val);
extern void        fn_01e0a578(uint32_t mask);
extern void        fn_01e0a6f2(uint32_t a0, uint32_t hr, uint32_t ts);
extern void        fn_01e0a8ca(uint32_t a0, uint32_t sbp, uint32_t dbp,
                               uint32_t hr, uint32_t ts);
extern void        fn_01e0a9f0(const void *rec);
extern void        fn_01e0ab6e(const void *rec);
extern void        fn_01e0b20c(void);
extern uint32_t    fn_01e0c84c(void);
extern void        fn_01e0c874(void);
extern void        fn_01e0c896(void);
extern void        fn_01e0cbea(uint32_t *obj, uint32_t v);
extern void        fn_01e0cbfa(void);
extern void        fn_01e0cc2a(int32_t handle, uint32_t cmd, void *arg);
extern uint32_t    fn_01e0d53a(void);
extern uint32_t    fn_01e0e2bc(void);
extern uint32_t    fn_01e0e2d0(uint32_t hour, uint32_t mode);
extern uint32_t    fn_01e0e4b4(void);
extern uint32_t    fn_01e0e4c0(void);
extern uint32_t    fn_01e0e4c4(void);
extern void        fn_01e0e9c0(void);
extern void        fn_01e0eb1c(void);
extern void        fn_01e0ec04(void);
extern void        fn_01e0ef18(void);
extern void        fn_01e0f402(void);
extern void        fn_01e0f8b0(void);
extern void        fn_01e11dc2(void);
extern uint32_t    fn_01e11dc8(void);
extern void        fn_01e12378(uint32_t en);
extern void        fn_01e15e08(void);
extern int32_t     fn_01e2a99e(void);
extern uint32_t    fn_01e2b3c2(uint32_t a, uint32_t b);
extern uint32_t    fn_01e2b602(int32_t x);
extern uint32_t    fn_01e2bd22(uint32_t x);
extern uint32_t    fn_01e2bd84(uint32_t x);
extern uint32_t    fn_01e3253c(void *priv, void (*cb)(void), uint32_t ms);
extern uint32_t    fn_01e32592(void *priv, void (*cb)(void), uint32_t ms);
extern void        fn_01e325a0(uint32_t id);
extern void       *fn_01e3298e(uint32_t size);
extern void       *fn_01e32b3a(uint32_t size);
extern void        fn_01e32b90(void *ptr);
extern const char *fn_020056a8(void);
extern void        fn_02005860(void);
extern void        fn_02005864(void);
extern uint32_t    fn_0200588e(void);

/* Forward declarations for internal S09 functions referenced before definition */
void     fn_01e0deba(uint32_t msg);
uint32_t fn_01e0df0e(void);
void     fn_01e0df12(void);
void     fn_01e0df16(uint32_t v0, uint32_t v1, uint32_t v2);
uint32_t fn_01e0e08e(void);
void     fn_01e0e110(uint32_t hr, uint32_t sbp, uint32_t dbp);
void     fn_01e0e214(uint32_t hr);
void     fn_01e0e21e(const uint8_t *src);
void     fn_01e0e27e(void);
void     fn_01e0e2a8(const void *src);
void     fn_01e0e31c(uint32_t enable);
void     fn_01e0e380(uint32_t bit);
void     fn_01e0e3ac(uint32_t type);
void     fn_01e0e3d4(void);
void     fn_01e0e494(const uint8_t *src);
void     fn_01e0e93e(uint32_t mtype, uint32_t status);

/* -------------------------------------------------------------------------
 * 1. fn_01e0cc48 / tk5_bphr_evt16_continue (10_text1_tu00.S:23539)
 * ------------------------------------------------------------------------- */
uint32_t fn_01e0cc48(uint32_t mode, uint32_t en_ppg, uint32_t mask_ppg,
                     uint32_t en_ecg, uint32_t mask_ecg)
{
    uint32_t err_sum;
    uint32_t not_en_ppg;
    uint32_t not_en_ecg;

    if (g_ram_4400[335] != 0u) {
        return 3u;
    }

    not_en_ecg = en_ecg ^ 1u;
    not_en_ppg = en_ppg ^ 1u;
    err_sum = 0u;

    for (;;) {
        uint32_t gate;
        uint32_t use_ppg;
        uint32_t skip_ecg;
        uint32_t use_combo;
        uint32_t retry;
        uint8_t *cfg_combo;
        uint8_t *cfg_ppg;
        uint32_t dbg;

        if (g_ram_38b0[260] == 0u) {
            fn_01e09a12(1u);
            if (g_ram_38b0[252] == 0u &&
                fn_01e09660(g_ram_4a70 + 80u, g_ram_0b10 + 36u) != 1u) {
                uint8_t *drv = *(uint8_t *volatile *)(void *)(g_ram_4a70 + 80u);
                void (*delay_fn)(uint32_t) =
                    *(void (**)(uint32_t))(void *)(drv + 8u);
                if (delay_fn != NULL) {
                    delay_fn(10000u);
                }
                fn_01e098f4(*(int32_t *)(void *)(g_ram_0b10 + 36u));
                *(int32_t *)(void *)(g_ram_0b10 + 36u) = -1;
                g_ram_38b0[252] = 1u;
                fn_01e09a24(3u);
            } else {
                if (en_ppg != 0u && g_ram_38b0[248] == 0u &&
                    fn_01e09660(g_ram_4a70, g_ram_0b10 + 28u) != 1u) {
                    uint8_t *drv = *(uint8_t *volatile *)(void *)(g_ram_4a70 + 0u);
                    void (*delay_fn)(uint32_t) =
                        *(void (**)(uint32_t))(void *)(drv + 8u);
                    if (delay_fn != NULL) {
                        delay_fn(10000u);
                    }
                    fn_01e098f4(*(int32_t *)(void *)(g_ram_0b10 + 28u));
                    *(int32_t *)(void *)(g_ram_0b10 + 28u) = -1;
                    g_ram_38b0[248] = 1u;
                    fn_01e09a24(1u);
                }
                if (en_ecg != 0u && g_ram_38b0[264] == 0u &&
                    fn_01e09660(g_ram_4a70 + 40u, g_ram_0b10 + 32u) != 1u) {
                    fn_01e098f4(*(int32_t *)(void *)(g_ram_0b10 + 32u));
                    *(int32_t *)(void *)(g_ram_0b10 + 32u) = -1;
                    g_ram_38b0[264] = 1u;
                    fn_01e09a24(2u);
                }
            }
            if (g_ram_38b0[252] == 0u &&
                g_ram_38b0[248] == 0u &&
                g_ram_38b0[264] == 0u) {
                return 1u;
            }
            g_ram_38b0[260] = 1u;
        }

        gate = (fn_01e0c84c() != 0u) ? 1u : 0u;
        use_ppg = 0u;
        skip_ecg = 1u;
        use_combo = 0u;

        cfg_combo = *(uint8_t *volatile *)(void *)(g_ram_4a70 + 84u);
        cfg_combo[28] = (uint8_t)gate;
        cfg_ppg = *(uint8_t *volatile *)(void *)(g_ram_4a70 + 4u);
        cfg_ppg[28] = (uint8_t)gate;

        switch (mode - 1u) {
        case 0u: /* mode 1 */
            if (g_ram_38b0[252] != 0u) {
                uint32_t (*cb)(void);
                *(uint32_t *)(void *)(cfg_combo + 100u) = 0u;
                g_ram_4400[337] = (uint8_t)(cfg_combo[28] ^ 1u);
                *(uint32_t *)(void *)(cfg_combo + 96u) = 1092616192u;
                cfg_combo[30] = 5u;
                cfg_combo[31] = 4u;
                cb = *(uint32_t (**)(void))(void *)(g_ram_4a70 + 252u);
                if (cb != NULL) {
                    uint32_t v = cb();
                    uint8_t *c = *(uint8_t *volatile *)(void *)(g_ram_4a70 + 84u);
                    *(uint32_t *)(void *)(c + 44u) = v;
                }
                use_combo = 1u;
            } else if (g_ram_38b0[248] != 0u) {
                const char *name;
                uint32_t (*cb)(void);
                *(uint32_t *)(void *)(cfg_ppg + 96u) = 1092616192u;
                name = *(const char *volatile *)(void *)(g_ram_3ea0 + 84u);
                if (rom_strcmp(name, (const char *)ro_01e36580) == 0 ||
                    rom_strcmp(name, (const char *)ro_01e36587) == 0) {
                    cfg_ppg[30] = 1u;
                    cfg_ppg[31] = 1u;
                } else {
                    cfg_ppg[30] = 5u;
                    cfg_ppg[31] = 4u;
                }
                cb = *(uint32_t (**)(void))(void *)(g_ram_4a70 + 252u);
                if (cb != NULL) {
                    uint32_t v = cb();
                    uint8_t *c = *(uint8_t *volatile *)(void *)(g_ram_4a70 + 84u);
                    *(uint32_t *)(void *)(c + 44u) = v;
                }
                use_ppg = 1u;
                use_combo = 0u;
                skip_ecg = 1u;
            }
            break;

        case 1u: /* mode 2 */
            if (g_ram_38b0[252] != 0u) {
                *(uint32_t *)(void *)(cfg_combo + 100u) = 0u;
                g_ram_4400[337] = (uint8_t)(cfg_combo[28] ^ 1u);
                *(uint16_t *)(void *)(g_ram_4a70 + 96u) = 10u;
                *(uint32_t *)(void *)(cfg_combo + 96u) = 1103626240u;
                cfg_combo[30] = 5u;
                cfg_combo[31] = 4u;
                use_combo = 1u;
            } else if (g_ram_38b0[248] != 0u) {
                uint8_t *cfg_ecg = *(uint8_t *volatile *)(void *)(g_ram_4a70 + 44u);
                uint8_t c30 = 5u;
                uint8_t c31 = 4u;
                g_ram_4400[337] = (uint8_t)(cfg_ecg[28] ^ 1u);
                *(uint32_t *)(void *)(cfg_ppg + 96u) = 1103626240u;
                if (g_ram_4a70[33] == 0u) {
                    const char *name =
                        *(const char *volatile *)(void *)(g_ram_3ea0 + 84u);
                    if (rom_strcmp(name, (const char *)ro_01e36580) == 0 ||
                        rom_strcmp(name, (const char *)ro_01e36587) == 0 ||
                        (*(uint32_t *)(void *)(g_ram_4a70 + 24u) == 2u &&
                         rom_strcmp(name, (const char *)ro_01e37988) == 0)) {
                        c30 = 1u;
                        c31 = 1u;
                    }
                }
                cfg_ppg[30] = c30;
                cfg_ppg[31] = c31;
                use_ppg = 1u;
                use_combo = 0u;
                skip_ecg = 1u;
            }
            break;

        case 2u: /* mode 3 */
            if (g_ram_38b0[252] != 0u) {
                *(uint32_t *)(void *)(cfg_combo + 100u) = 0u;
                g_ram_4400[337] = (uint8_t)(cfg_combo[28] ^ 1u);
                *(uint16_t *)(void *)(g_ram_4a70 + 96u) = 30u;
                *(uint32_t *)(void *)(cfg_combo + 96u) = 1103626240u;
                cfg_combo[30] = 7u;
                cfg_combo[31] = 4u;
                use_combo = 1u;
            } else if (g_ram_38b0[248] != 0u) {
                uint8_t *cfg_ecg = *(uint8_t *volatile *)(void *)(g_ram_4a70 + 44u);
                uint32_t (*cb)(void);
                const char *name;
                g_ram_4400[337] = (uint8_t)(cfg_ecg[28] ^ 1u);
                *(uint32_t *)(void *)(cfg_ppg + 96u) = 1103626240u;
                cb = *(uint32_t (**)(void))(void *)(g_ram_4a70 + 248u);
                if (cb != NULL) {
                    uint32_t v = cb();
                    cfg_ppg = *(uint8_t *volatile *)(void *)(g_ram_4a70 + 4u);
                    *(uint32_t *)(void *)(cfg_ppg + 12u) = v;
                }
                name = *(const char *volatile *)(void *)(g_ram_3ea0 + 84u);
                if (rom_strcmp(name, (const char *)ro_01e37988) == 0 ||
                    rom_strcmp(name, (const char *)ro_01e3658e) == 0) {
                    cfg_ppg[30] = 6u;
                } else {
                    cfg_ppg[30] = 7u;
                }
                cfg_ppg[31] = 4u;
                use_ppg = 1u;
                use_combo = 0u;
                skip_ecg = 1u;
            }
            break;

        case 3u: /* mode 4 */
        {
            uint32_t (*cb)(void) =
                *(uint32_t (**)(void))(void *)(g_ram_4a70 + 192u);
            uint32_t val = (cb != NULL) ? cb() : 0u;
            if (g_ram_38b0[252] != 0u) {
                uint8_t *c = *(uint8_t *volatile *)(void *)(g_ram_4a70 + 84u);
                *(uint32_t *)(void *)(c + 100u) = 2u;
                *(uint16_t *)(void *)(g_ram_4a70 + 96u) = 50u;
                *(uint32_t *)(void *)(c + 96u) = 1132068864u;
                c[70] = (uint8_t)val;
                use_combo = 1u;
            } else if (g_ram_38b0[264] != 0u) {
                uint8_t *c = *(uint8_t *volatile *)(void *)(g_ram_4a70 + 44u);
                *(uint32_t *)(void *)(c + 100u) = 2u;
                *(uint32_t *)(void *)(c + 96u) = 1132068864u;
                c[70] = (uint8_t)val;
                skip_ecg = 0u;
            }
            break;
        }

        case 4u: /* mode 5 */
            if (g_ram_38b0[252] != 0u) {
                *(uint32_t *)(void *)(cfg_combo + 100u) = 0u;
                g_ram_4400[337] = (uint8_t)(cfg_combo[28] ^ 1u);
                *(uint16_t *)(void *)(g_ram_4a70 + 96u) = 40u;
                *(uint32_t *)(void *)(cfg_combo + 96u) = 1120403456u;
                cfg_combo[30] = 5u;
                cfg_combo[31] = 4u;
                use_combo = 1u;
            } else if (g_ram_38b0[248] != 0u) {
                uint8_t *cfg_ecg = *(uint8_t *volatile *)(void *)(g_ram_4a70 + 44u);
                g_ram_4400[337] = (uint8_t)(cfg_ecg[28] ^ 1u);
                *(uint32_t *)(void *)(cfg_ppg + 96u) = 1120403456u;
                cfg_ppg[30] = 5u;
                cfg_ppg[31] = 4u;
                use_ppg = 1u;
                use_combo = 0u;
                skip_ecg = 1u;
            }
            break;

        case 5u: /* mode 6 */
            if (g_ram_38b0[252] != 0u) {
                use_combo = 1u;
                *(uint32_t *)(void *)(cfg_combo + 100u) = 1u;
                g_ram_4400[337] = (uint8_t)(cfg_combo[28] ^ 1u);
                *(uint16_t *)(void *)(g_ram_4a70 + 96u) = 6u;
                *(uint32_t *)(void *)(cfg_combo + 96u) = 1132068864u;
                cfg_combo[30] = 1u;
                cfg_combo[31] = 1u;
            } else {
                if (g_ram_38b0[248] != 0u) {
                    g_ram_4400[337] = (uint8_t)(gate ^ 1u);
                    *(uint32_t *)(void *)(cfg_ppg + 96u) = 1120403456u;
                    cfg_ppg[30] = 5u;
                    cfg_ppg[31] = 4u;
                    use_ppg = 1u;
                }
                if (g_ram_38b0[264] != 0u) {
                    uint32_t (*cb)(void) =
                        *(uint32_t (**)(void))(void *)(g_ram_4a70 + 192u);
                    uint32_t val;
                    uint8_t *c;
                    skip_ecg = 0u;
                    val = (cb != NULL) ? cb() : 0u;
                    c = *(uint8_t *volatile *)(void *)(g_ram_4a70 + 44u);
                    *(uint32_t *)(void *)(c + 96u) = 1132068864u;
                    c[70] = (uint8_t)val;
                    *(uint32_t *)(void *)(c + 100u) = 2u;
                }
            }
            break;

        case 6u:  /* mode 7 */
        case 11u: /* mode 12 */
            break;

        case 7u: /* mode 8 */
            if (g_ram_38b0[252] != 0u) {
                *(uint32_t *)(void *)(cfg_combo + 100u) = 3u;
                *(uint16_t *)(void *)(g_ram_4a70 + 96u) = 40u;
                *(uint32_t *)(void *)(cfg_combo + 96u) = 1084227584u;
                use_combo = 1u;
            } else if (g_ram_38b0[264] != 0u) {
                uint8_t *c = *(uint8_t *volatile *)(void *)(g_ram_4a70 + 44u);
                *(uint32_t *)(void *)(c + 100u) = 3u;
                skip_ecg = 0u;
            }
            break;

        case 8u: /* mode 9 */
            if (g_ram_38b0[252] != 0u) {
                g_ram_4400[337] = (uint8_t)(cfg_combo[28] ^ 1u);
                *(uint32_t *)(void *)(cfg_combo + 100u) = 4u;
                *(uint16_t *)(void *)(g_ram_4a70 + 96u) = 80u;
                *(uint32_t *)(void *)(cfg_combo + 96u) = 1112014848u;
                cfg_combo[30] = 5u;
                cfg_combo[31] = 4u;
                use_combo = 1u;
            }
            break;

        case 9u: /* mode 10 */
            if (g_ram_38b0[252] != 0u) {
                uint32_t (*cb)(void) =
                    *(uint32_t (**)(void))(void *)(g_ram_4a70 + 192u);
                uint32_t val = 0u;
                if (cb != NULL) {
                    val = cb();
                    cfg_combo = *(uint8_t *volatile *)(void *)(g_ram_4a70 + 84u);
                }
                *(uint32_t *)(void *)(cfg_combo + 100u) = 5u;
                *(uint16_t *)(void *)(g_ram_4a70 + 96u) = 100u;
                *(uint32_t *)(void *)(cfg_combo + 96u) = 1132068864u;
                cfg_combo[70] = (uint8_t)val;
                use_combo = 1u;
            }
            break;

        case 10u: /* mode 11 */
            if (g_ram_38b0[252] != 0u) {
                uint32_t (*cb)(void) =
                    *(uint32_t (**)(void))(void *)(g_ram_4a70 + 192u);
                uint32_t val = 0u;
                if (cb != NULL) {
                    val = cb();
                    cfg_combo = *(uint8_t *volatile *)(void *)(g_ram_4a70 + 84u);
                }
                g_ram_4400[337] = (uint8_t)(cfg_combo[28] ^ 1u);
                *(uint32_t *)(void *)(cfg_combo + 100u) = 6u;
                *(uint16_t *)(void *)(g_ram_4a70 + 96u) = 100u;
                *(uint32_t *)(void *)(cfg_combo + 96u) = 1132068864u;
                cfg_combo[30] = 5u;
                cfg_combo[31] = 4u;
                cfg_combo[70] = (uint8_t)val;
                use_combo = 1u;
            }
            break;

        case 12u: /* mode 13 */
            if (g_ram_38b0[252] != 0u) {
                uint32_t g;
                *(uint32_t *)(void *)(cfg_combo + 100u) = 0u;
                *(uint32_t *)(void *)(cfg_combo + 16u) =
                    (uint32_t)(uintptr_t)(g_ram_0b10 + 56u);
                cfg_combo[30] = g_ram_0b10[112];
                cfg_combo[31] = g_ram_0b10[113];
                g = fn_01e0c84c();
                cfg_combo[28] = (g != 0u) ? 1u : 0u;
                g_ram_4400[337] = (g == 0u) ? 1u : 0u;
                *(uint16_t *)(void *)(g_ram_4a70 + 96u) = 10u;
                *(uint32_t *)(void *)(cfg_combo + 96u) =
                    *(uint32_t *)(void *)(g_ram_0b10 + 24u);
                use_combo = 1u;
            } else if (g_ram_38b0[248] != 0u) {
                uint32_t g;
                *(uint32_t *)(void *)(cfg_ppg + 16u) =
                    (uint32_t)(uintptr_t)(g_ram_0b10 + 56u);
                cfg_ppg[30] = g_ram_0b10[112];
                cfg_ppg[31] = g_ram_0b10[113];
                g = fn_01e0c84c();
                cfg_ppg[28] = (g != 0u) ? 1u : 0u;
                g_ram_4400[337] = (g == 0u) ? 1u : 0u;
                *(uint32_t *)(void *)(cfg_ppg + 96u) =
                    *(uint32_t *)(void *)(g_ram_0b10 + 24u);
                use_ppg = 1u;
            }
            break;

        case 13u: /* mode 14 */
            if (g_ram_38b0[252] != 0u) {
                uint32_t fl;
                uint8_t c30 = 1u;
                *(uint32_t *)(void *)(cfg_combo + 100u) = 0u;
                *(uint16_t *)(void *)(g_ram_4a70 + 96u) = 10u;
                *(uint32_t *)(void *)(cfg_combo + 96u) = 1112014848u;
                cfg_combo[28] = 0u;
                cfg_combo[30] = 0u;
                fl = *(uint32_t *)(void *)(g_ram_4400 + 264u);
                use_combo = 1u;
                if ((fl & 65536u) != 0u) {
                    cfg_combo[30] = 2u;
                    cfg_combo[31] = 2u;
                    c30 = 3u;
                }
                if ((fl & 131072u) != 0u) {
                    cfg_combo[30] = c30;
                    cfg_combo[31] = 1u;
                }
                fn_01e0cbfa();
                mask_ppg = 0u;
            } else {
                uint32_t fl;
                uint8_t c30 = 1u;
                *(uint32_t *)(void *)(cfg_ppg + 100u) = 0u;
                *(uint16_t *)(void *)(g_ram_4a70 + 16u) = 10u;
                *(uint32_t *)(void *)(cfg_ppg + 96u) = 1112014848u;
                cfg_ppg[28] = 0u;
                cfg_ppg[30] = 0u;
                fl = *(uint32_t *)(void *)(g_ram_4400 + 264u);
                use_ppg = 1u;
                if ((fl & 65536u) != 0u) {
                    cfg_ppg[30] = 2u;
                    cfg_ppg[31] = 2u;
                    c30 = 3u;
                }
                if ((fl & 131072u) != 0u) {
                    cfg_ppg[30] = c30;
                    cfg_ppg[31] = 1u;
                }
                fn_01e0cbfa();
                mask_ppg = 0u;
            }
            break;

        default:
            use_combo = 0u;
            break;
        }

        dbg = *(uint16_t *)(void *)(g_ram_4400 + 268u);
        if ((dbg & 2u) != 0u) {
            (*(uint8_t *volatile *)(void *)(g_ram_4a70 + 4u))[28] = 0u;
            (*(uint8_t *volatile *)(void *)(g_ram_4a70 + 84u))[28] = 0u;
        }
        if ((dbg & 1u) != 0u) {
            mask_ppg &= ~64u;
        }
        if ((dbg & 8u) != 0u) {
            fn_01e0cbfa();
            dbg = *(uint16_t *)(void *)(g_ram_4400 + 268u);
        }
        fn_01e03886(
            (const char *)ro_01e36595,
            mask_ppg,
            (uint32_t)(*(uint8_t *volatile *)(void *)(g_ram_4a70 + 4u))[28],
            (uint32_t)g_ram_4a70[33],
            dbg);
        *(uint16_t *)(void *)(g_ram_4400 + 268u) = 0u;

        retry = 0u;
        if (use_combo != 0u) {
            uint32_t err = fn_01e09660(g_ram_4a70 + 80u, g_ram_0b10 + 36u);
            if (err != 0u) {
                fn_01e09a12(3u);
                g_ram_38b0[252] = 0u;
                *(int32_t *)(void *)(g_ram_0b10 + 36u) = -1;
                retry = 1u;
            } else {
                uint32_t m = mask_ppg | mask_ecg;
                if (m != 0u) {
                    err = fn_01e09808(*(int32_t *)(void *)(g_ram_0b10 + 36u), m);
                    if (err != 0u) {
                        fn_01e098f4(*(int32_t *)(void *)(g_ram_0b10 + 36u));
                        *(int32_t *)(void *)(g_ram_0b10 + 36u) = -1;
                    } else {
                        g_ram_4400[335] = 1u;
                        *(uint32_t *)(void *)(g_ram_4400 + 316u) = m;
                        err = 0u;
                    }
                } else {
                    g_ram_4400[335] = 1u;
                    err = 0u;
                }
                retry = 0u;
            }
            err_sum += err;
        } else {
            if ((((use_ppg == 0u) ? 1u : 0u) | not_en_ppg) == 0u) {
                uint32_t err = fn_01e09660(g_ram_4a70, g_ram_0b10 + 28u);
                if (err != 0u) {
                    fn_01e09a12(1u);
                    *(int32_t *)(void *)(g_ram_0b10 + 28u) = -1;
                    g_ram_38b0[248] = 0u;
                    retry = 1u;
                } else {
                    uint32_t started = 1u;
                    if (mask_ppg != 0u) {
                        err = fn_01e09808(*(int32_t *)(void *)(g_ram_0b10 + 28u), mask_ppg);
                        if (err != 0u) {
                            fn_01e098f4(*(int32_t *)(void *)(g_ram_0b10 + 28u));
                            *(int32_t *)(void *)(g_ram_0b10 + 28u) = -1;
                            retry = 0u;
                            started = 0u;
                        } else {
                            g_ram_4400[335] = 1u;
                            *(uint32_t *)(void *)(g_ram_4400 + 316u) = mask_ppg;
                        }
                    } else {
                        g_ram_4400[335] = 1u;
                    }
                    if (started != 0u) {
                        if (((uint32_t)g_ram_4a70[33] | (uint32_t)g_ram_4a70[113]) != 0u) {
                            uint16_t cur_led = 0u;
                            uint16_t led3[3];
                            uint16_t q;
                            fn_01e0cc2a(*(int32_t *)(void *)(g_ram_0b10 + 28u), 11u, &cur_led);
                            q = (uint16_t)((uint32_t)cur_led / 10u);
                            led3[0] = q;
                            led3[1] = q;
                            led3[2] = q;
                            fn_01e0cc2a(*(int32_t *)(void *)(g_ram_0b10 + 28u), 10u, led3);
                        }
                        retry = 0u;
                        err = 0u;
                    }
                }
                err_sum += err;
            }

            if ((not_en_ecg | skip_ecg) == 0u) {
                uint32_t err = fn_01e09660(g_ram_4a70 + 40u, g_ram_0b10 + 32u);
                if (err != 0u) {
                    fn_01e09a12(2u);
                    *(int32_t *)(void *)(g_ram_0b10 + 32u) = -1;
                    g_ram_38b0[264] = 0u;
                    retry = 1u;
                } else if (mask_ecg != 0u) {
                    err = fn_01e09808(*(int32_t *)(void *)(g_ram_0b10 + 32u), mask_ecg);
                    if (err != 0u) {
                        fn_01e098f4(*(int32_t *)(void *)(g_ram_0b10 + 32u));
                        *(int32_t *)(void *)(g_ram_0b10 + 32u) = -1;
                    } else {
                        g_ram_4400[335] = 1u;
                        *(uint32_t *)(void *)(g_ram_4400 + 316u) = mask_ecg;
                        err = 0u;
                    }
                } else {
                    g_ram_4400[335] = 1u;
                    err = 0u;
                }
                err_sum += err;
            }
        }

        if (retry == 0u) {
            break;
        }
    }

    g_ram_4400[336] = 0u;
    if (g_ram_4400[335] != 0u) {
        g_ram_4400[341] = 0u;
        *(uint32_t *)(void *)(g_ram_4400 + 276u) = mode;
    }

    if (err_sum != 0u) {
        void (*err_cb)(uint32_t, uint32_t) =
            *(void (**)(uint32_t, uint32_t))(void *)(g_ram_4a70 + 160u);
        if (err_cb != NULL) {
            err_cb(2u, 2u);
        }
        return 3u;
    }

    *(uint32_t *)(void *)(g_ram_4400 + 320u) = fn_01e04076();
    *(uint32_t *)(void *)(g_ram_4400 + 368u) = 1u;
    return 0u;
}
uint32_t tk5_bphr_evt16_continue(uint32_t mode, uint32_t en_ppg, uint32_t mask_ppg,
                                 uint32_t en_ecg, uint32_t mask_ecg)
    __attribute__((alias("fn_01e0cc48")));

/* -------------------------------------------------------------------------
 * 2. fn_01e0d462 / tk5_bphr_evt16_setup (10_text1_tu00.S:24353)
 * ------------------------------------------------------------------------- */
void fn_01e0d462(void)
{
    int32_t h_ppg;

    if (g_ram_4400[335] == 0u) {
        return;
    }

    g_ram_4400[341] = 1u;
    h_ppg = *(int32_t *)(void *)(g_ram_0b10 + 28u);
    if (h_ppg >= 0) {
        fn_01e098f4(h_ppg);
        *(int32_t *)(void *)(g_ram_0b10 + 28u) = -1;
        rom_memset(g_ram_3ef4 + 44u, 0, 44u);
    } else {
        int32_t h_ecg = *(int32_t *)(void *)(g_ram_0b10 + 32u);
        int32_t h_combo;
        if (h_ecg >= 0) {
            fn_01e098f4(h_ecg);
            *(int32_t *)(void *)(g_ram_0b10 + 32u) = -1;
            rom_memset(g_ram_3ef4, 0, 44u);
        }
        h_combo = *(int32_t *)(void *)(g_ram_0b10 + 36u);
        if (h_combo >= 0) {
            fn_01e098f4(h_combo);
            *(int32_t *)(void *)(g_ram_0b10 + 36u) = -1;
            rom_memset(g_ram_3ef4 + 44u, 0, 44u);
        }
    }

    g_ram_4400[337] = 0u;
    g_ram_4400[336] = 0u;
    g_ram_4400[335] = 0u;
    *(uint32_t *)(void *)(g_ram_4400 + 316u) = 0u;
    *(uint32_t *)(void *)(g_ram_4400 + 276u) = 0u;
    fn_01e04d88();
}
void tk5_bphr_evt16_setup(void) __attribute__((alias("fn_01e0d462")));

/* -------------------------------------------------------------------------
 * 3. fn_01e0d4de / tk5_bphr_evt16_open (10_text1_tu00.S:24405)
 * ------------------------------------------------------------------------- */
void fn_01e0d4de(void)
{
    uint8_t *base = g_ram_4400 + 280u;

    base[0] = 0u;
    base[15] = 0u;
    base[16] = 0u;
    base[19] = 0u;
    base[23] = 0u;
    base[28] = 0u;
    base[27] = 0u;
    *(uint32_t *)(void *)(base + 44u) = 0u;
    g_ram_4400[344] = 0u;
    g_ram_4400[341] = 0u;
    *(uint32_t *)(void *)(base + 36u) = 0u;
    base[14] = 0u;
    *(uint32_t *)(void *)(base + 88u) = 0u;
    *(uint16_t *)(void *)(base + 56u) = 0u;
    *(uint32_t *)(void *)(base + 52u) = 0u;
    rom_memset(base + 68u, 0, 20u);
    rom_memset(base + 98u, 0, 12u);
}
void tk5_bphr_evt16_open(void) __attribute__((alias("fn_01e0d4de")));

/* -------------------------------------------------------------------------
 * 4. fn_01e0d526 (10_text1_tu00.S:24441)
 * ------------------------------------------------------------------------- */
void fn_01e0d526(const void *src)
{
    if (src != NULL) {
        rom_memcpy(g_ram_455c, src, 20u);
    }
}

/* -------------------------------------------------------------------------
 * 5. fn_01e0d54e (10_text1_tu00.S:24469)
 * ------------------------------------------------------------------------- */
uint32_t fn_01e0d54e(void)
{
    uint8_t *obj;
    uint32_t res;

    fn_01e088ee();
    obj = *(uint8_t *volatile *)(void *)(g_ram_3ab0 + 300u);
    if (obj != NULL) {
        res = *(const volatile uint16_t *)(const void *)(obj + 168u);
    } else {
        res = 0u;
    }
    fn_01e08902();
    return res;
}

/* -------------------------------------------------------------------------
 * 6+7. fn_01e0d570 (C31: absorbs fn_01e0dd9c) (10_text1_tu00.S:24489..25332)
 * ------------------------------------------------------------------------- */
void fn_01e0d570(void)
{
    uint32_t cfg_w[64];
    uint8_t *cfg = (uint8_t *)(void *)cfg_w;
    int msg[16];

    rom_memset(g_ram_306c, 0, 592u);
    rom_memset(g_ram_306c, 0, 592u);
    *(uint32_t *)(void *)(g_ram_306c + 536u) = 14u;
    fn_01e0cbea((uint32_t *)(void *)(g_ram_306c + 512u),
                (uint32_t)(uintptr_t)g_ram_306c);
    fn_01e00e44(200u);

    rom_memset(cfg, 0, 256u);
    rom_memcpy(cfg + 0u, ro_01e3894c, 40u);
    rom_memcpy(cfg + 40u, ro_01e38974, 40u);
    rom_memcpy(cfg + 80u, ro_01e3899c, 40u);

    cfg[124] = g_ram_29d8[253];
    cfg[125] = 5u;
    cfg[126] = 4u;
    cfg[127] = 6u;
    cfg[128] = 4u;

    *(uint32_t *)(void *)(cfg + 136u) = (uint32_t)(uintptr_t)&fn_01e0deba;
    *(uint32_t *)(void *)(cfg + 232u) = (uint32_t)(uintptr_t)&fn_01e0df0e;
    *(uint32_t *)(void *)(cfg + 236u) = (uint32_t)(uintptr_t)&fn_01e0df12;
    *(uint32_t *)(void *)(cfg + 164u) = (uint32_t)(uintptr_t)&fn_01e0df16;
    *(uint32_t *)(void *)(cfg + 176u) = (uint32_t)(uintptr_t)&fn_01e0e08e;
    *(uint32_t *)(void *)(cfg + 168u) = (uint32_t)(uintptr_t)&fn_01e0e110;
    *(uint32_t *)(void *)(cfg + 172u) = (uint32_t)(uintptr_t)&fn_01e0e214;
    *(uint32_t *)(void *)(cfg + 180u) = (uint32_t)(uintptr_t)&fn_01e0e21e;
    *(uint32_t *)(void *)(cfg + 184u) = (uint32_t)(uintptr_t)&fn_01e0e2a8;
    *(uint32_t *)(void *)(cfg + 192u) = (uint32_t)(uintptr_t)&fn_01e0e2bc;
    *(uint32_t *)(void *)(cfg + 196u) = (uint32_t)(uintptr_t)&fn_01e0e2d0;
    *(uint32_t *)(void *)(cfg + 212u) = (uint32_t)(uintptr_t)&fn_01e15e08;
    *(uint32_t *)(void *)(cfg + 216u) = (uint32_t)(uintptr_t)&fn_01e069b4;
    *(uint32_t *)(void *)(cfg + 220u) = (uint32_t)(uintptr_t)&fn_01e069a8;
    *(uint32_t *)(void *)(cfg + 224u) = (uint32_t)(uintptr_t)&fn_01e0806e;
    *(uint32_t *)(void *)(cfg + 228u) = (uint32_t)(uintptr_t)&fn_01e041a0;
    *(uint32_t *)(void *)(cfg + 244u) = (uint32_t)(uintptr_t)&fn_01e0e494;
    *(uint32_t *)(void *)(cfg + 252u) = (uint32_t)(uintptr_t)&fn_01e0e4b4;

    *(uint32_t *)(void *)(g_ram_38b0 + 256u) = (uint32_t)(uintptr_t)&fn_01e0e4c0;
    *(uint32_t *)(void *)(g_ram_3cb0 + 0u) = (uint32_t)(uintptr_t)&fn_01e0deba;
    *(uint32_t *)(void *)(g_ram_3cb0 + 4u) = (uint32_t)(uintptr_t)&fn_01e0e4c4;
    if (g_ram_38b0[228] == 0u) {
        *(uint32_t *)(void *)(g_ram_38b0 + 244u) = (uint32_t)(uintptr_t)g_ram_3cb0;
        g_ram_38b0[228] = 1u;
    }

    if (g_ram_3ab0[469] == 0u) {
        volatile uint32_t *gpio_b = (volatile uint32_t *)(uintptr_t)1986824u;
        rom_memset(g_ram_3ab0 + 464u, 0, 8u);
        g_ram_3ab0[469] = 1u;
        gpio_b[0] |= 16u;
        gpio_b[2] &= ~16u;
        gpio_b[3] &= ~16u;
        gpio_b[1] |= 16u;
        fn_01e0a33e(5u, (uint32_t)(uintptr_t)&fn_01e080a0);
        fn_01e0a33e(6u, (uint32_t)(uintptr_t)&fn_01e080b0);
        fn_01e0e3ac(20u);
        fn_01e0e380(5u);
        fn_01e0e380(6u);
    }

    fn_01e12378(1u);
    rom_memset(g_ram_4400 + 260u, 0, 144u);
    rom_memcpy(g_ram_4a70, cfg, 256u);
    *(uint32_t *)(void *)(g_ram_4a70 + 12u) = (uint32_t)(uintptr_t)&fn_01e08934;
    *(uint32_t *)(void *)(g_ram_4a70 + 52u) = (uint32_t)(uintptr_t)&fn_01e08934;
    *(uint32_t *)(void *)(g_ram_4a70 + 92u) = (uint32_t)(uintptr_t)&fn_01e08934;
    fn_01e03e8e();
    fn_01e02e62(8u);

    for (;;) {
        int ret = rom_os_taskq_pend(NULL, msg, 16);
        uint32_t cmd;

        fn_01e04c64();
        if (ret != 13 || msg[0] != 1) {
            continue;
        }
        cmd = (uint32_t)msg[1];

        if (cmd >= 8u && cmd <= 28u) {
            switch (cmd) {
            case 8u:
                fn_01e0cbfa();
                if (fn_01e0cc48(0u, 1u, 0u, 0u, 0u) == 0u) {
                    uint8_t *drv = *(uint8_t *volatile *)(void *)(g_ram_4a70 + 0u);
                    void (*delay_fn)(uint32_t) =
                        *(void (**)(uint32_t))(void *)(drv + 8u);
                    if (delay_fn != NULL) {
                        delay_fn(50000u); /* 0xC350 */
                    }
                }
                fn_01e04d88();
                fn_01e0d462();
                break;

            case 9u:
            case 11u:
            case 13u:
            case 15u:
            case 17u:
            case 19u:
            case 21u:
            case 23u:
            case 25u:
                fn_01e0d462();
                break;

            case 10u:
            {
                uint32_t ev;
                uint32_t fl;
                uint32_t b3;
                uint32_t m;
                if (g_ram_4400[335] != 0u) {
                    fn_01e0d462();
                }
                fn_01e0d4de();
                ev = fn_01e08106();
                fl = *(uint32_t *)(void *)(g_ram_4400 + 264u);
                b3 = ((fl & 2u) != 0u) ? 8u : ((fl << 3) & 8u);
                m = ((fl << 3) & 16u) | (((ev != 0u) ? 1u : 0u) << 6) | b3;
                if (fn_01e0cc48(1u, 1u, m, 0u, 0u) != 0u) {
                    fn_01e0d462();
                    *(uint32_t *)(void *)(g_ram_4400 + 368u) = 5u;
                }
                break;
            }

            case 12u:
            {
                uint32_t ev;
                uint32_t b0;
                uint32_t fl;
                uint32_t b11;
                uint32_t m;
                if (g_ram_4400[335] != 0u) {
                    fn_01e0d462();
                }
                fn_01e0d4de();
                ev = (fn_01e08106() != 0u) ? 1u : 0u;
                b0 = 8u;
                if (g_ram_4400[340] != 0u && g_ram_4400[338] == 0u) {
                    b0 = ((uint32_t)g_ram_4400[339] << 3) & 0xFFu;
                }
                fl = *(uint32_t *)(void *)(g_ram_4400 + 264u);
                b11 = ((fl & 4096u) != 0u)
                          ? 2048u
                          : (((uint32_t)g_ram_4400[343] & 1u) << 11);
                m = b11 | b0 | (ev << 6);
                if (fn_01e0cc48(2u, 1u, m, 0u, 0u) != 0u) {
                    fn_01e0d462();
                    *(uint32_t *)(void *)(g_ram_4400 + 368u) = 5u;
                }
                break;
            }

            case 14u:
            {
                uint32_t m;
                if (g_ram_4400[335] != 0u) {
                    fn_01e0d462();
                }
                fn_01e0d4de();
                m = (fn_01e08106() != 0u) ? 96u : 32u;
                if (fn_01e0cc48(3u, 1u, m, 0u, 0u) != 0u) {
                    fn_01e0d462();
                    *(uint32_t *)(void *)(g_ram_4400 + 368u) = 5u;
                }
                break;
            }

            case 16u:
            {
                uint32_t fl;
                uint32_t a;
                uint32_t b;
                if (g_ram_4400[335] != 0u) {
                    fn_01e0d462();
                }
                fn_01e0d4de();
                fl = *(uint32_t *)(void *)(g_ram_4400 + 264u);
                a = ((fl & 1u) != 0u) ? 16384u : ((fl << 5) & 16384u);
                b = ((fl << 3) & 16384u) | ((fl >> 5) & 16u) | (((fl >> 7) & 1u) << 13);
                if (fn_01e0cc48(4u, 0u, 0u, 1u, b | a) != 0u) {
                    fn_01e0d462();
                    *(uint32_t *)(void *)(g_ram_4400 + 368u) = 5u;
                }
                break;
            }

            case 18u:
                if (g_ram_4400[335] != 0u) {
                    if (*(uint32_t *)(void *)(g_ram_4400 + 276u) == 5u) {
                        break;
                    }
                    fn_01e0d462();
                }
                fn_01e0d4de();
                if (fn_01e0cc48(5u, 1u, 72u, 0u, 0u) != 0u) {
                    fn_01e0d462();
                    *(uint32_t *)(void *)(g_ram_4400 + 368u) = 5u;
                }
                break;

            case 20u:
                if (g_ram_4400[335] != 0u) {
                    if (*(uint32_t *)(void *)(g_ram_4400 + 276u) == 13u) {
                        break;
                    }
                    fn_01e0d462();
                }
                fn_01e0d4de();
                if (fn_01e0cc48(13u, 1u, 0u, 0u, 0u) != 0u) {
                    fn_01e0d462();
                    *(uint32_t *)(void *)(g_ram_4400 + 368u) = 5u;
                }
                break;

            case 22u:
                if (g_ram_4400[335] != 0u) {
                    if (*(uint32_t *)(void *)(g_ram_4400 + 276u) == 6u) {
                        break;
                    }
                    fn_01e0d462();
                }
                fn_01e0d4de();
                if (fn_01e0cc48(6u, 1u, 72u, 1u, 0u) != 0u) {
                    fn_01e0d462();
                    *(uint32_t *)(void *)(g_ram_4400 + 368u) = 5u;
                }
                break;

            case 24u:
                if (g_ram_4400[335] != 0u) {
                    fn_01e0d462();
                }
                fn_01e0d4de();
                if (fn_01e0cc48(8u, 0u, 0u, 1u, 4096u) != 0u) {
                    fn_01e0d462();
                    *(uint32_t *)(void *)(g_ram_4400 + 368u) = 5u;
                }
                *(uint32_t *)(void *)(g_ram_4400 + 320u) = fn_01e04076();
                break;

            case 26u:
            {
                uint8_t *pkt = NULL;
                uint32_t err;
                if (g_ram_4400[341] != 0u) {
                    break;
                }
                err = fn_01e09a38(*(int32_t *)(void *)(g_ram_0b10 + 28u), &pkt);
                if (err == 9u) {
                    void (*cb_a)(void) =
                        *(void (**)(void))(void *)(g_ram_4a70 + 232u);
                    void (*cb_b)(void) =
                        *(void (**)(void))(void *)(g_ram_4a70 + 236u);
                    int32_t tries = 3;
                    if (cb_a != NULL && cb_b != NULL) {
                        cb_b();
                        cb_a();
                    }
                    for (;;) {
                        err = fn_01e09a38(*(int32_t *)(void *)(g_ram_0b10 + 28u), &pkt);
                        if (err == 0u) {
                            break;
                        }
                        tries -= 1;
                        if (tries == 0) {
                            break;
                        }
                    }
                    if (err == 0u && tries >= 1) {
                        break;
                    }
                    {
                        void (*log_cb)(const void *, uint32_t) =
                            *(void (**)(const void *, uint32_t))(void *)(g_ram_4a70 + 228u);
                        if (log_cb != NULL) {
                            log_cb(ro_01e3655f, (err == 0u) ? 0u : err);
                        }
                    }
                    fn_01e0d462();
                    fn_01e0d4de();
                    g_ram_4400[340] = 0u;
                    g_ram_4400[338] = 0u;
                    g_ram_4400[339] = 0u;
                    break;
                }
                if (err != 0u) {
                    break;
                }
                {
                    uint8_t *arr = *(uint8_t **)(void *)(*(uint8_t **)(void *)(pkt + 4u));
                    uint32_t cnt = *(uint32_t *)(void *)pkt;
                    uint32_t i;
                    uint8_t *p;
                    fn_01e0d526(arr);
                    p = arr;
                    for (i = 0u; i < cnt; i++) {
                        uint8_t c = (uint8_t)(g_ram_38b0[19] + 1u);
                        g_ram_38b0[19] = (c > 25u) ? 0u : c;
                        if (g_ram_4400[337] != 0u) {
                            void (*cb)(uint32_t, uint32_t, uint32_t) =
                                *(void (**)(uint32_t, uint32_t, uint32_t))(void *)(g_ram_4a70 + 164u);
                            if (cb != NULL) {
                                cb(*(uint32_t *)(void *)(p + 0u),
                                   *(uint32_t *)(void *)(p + 8u),
                                   *(uint32_t *)(void *)(p + 4u));
                            }
                        }
                        p += 20u;
                    }
                }
                if ((*(uint32_t *)(void *)(g_ram_4400 + 264u) & 196624u) != 0u) {
                    break;
                }
                if (g_ram_4400[338] != 0u) {
                    uint32_t active;
                    uint32_t hr;
                    uint32_t sbp_f;
                    uint32_t dbp_f;
                    uint32_t sbp_u;
                    uint32_t dbp_u;
                    void (*cb1)(uint32_t);
                    void (*cb3)(uint32_t, uint32_t, uint32_t);
                    void (*cb_p)(void *);
                    if (fn_01e0d53a() < 56u) {
                        break;
                    }
                    fn_01e0c874();
                    active = fn_01e0d54e();
                    fn_01e08916();
                    fn_01e08194();
                    hr = g_ram_4400[280];
                    if (hr == 0u) {
                        uint32_t base_hr = (active != 0u) ? 85u : 70u;
                        uint8_t hr_b;
                        uint32_t rr;
                        uint32_t spo2;
                        hr = base_hr + (uint32_t)(fn_01e2a99e() % 5);
                        g_ram_4400[280] = (uint8_t)hr;
                        g_ram_4400[293] = (uint8_t)hr;
                        hr_b = (uint8_t)hr;
                        rr = fn_01e2bd22(fn_01e2b3c2(fn_01e2b602((int32_t)hr_b), 1083808154u));
                        g_ram_4400[303] = (uint8_t)rr;
                        g_ram_4400[306] = (uint8_t)rr;
                        spo2 = fn_01e08124((uint32_t)hr_b);
                        g_ram_4400[299] = (uint8_t)spo2;
                        g_ram_4400[302] = (uint8_t)spo2;
                    }
                    fn_01e08286(fn_01e2bd84((uint32_t)(uint8_t)hr), &sbp_f, &dbp_f);
                    sbp_u = fn_01e2bd22(sbp_f);
                    g_ram_4400[295] = (uint8_t)sbp_u;
                    g_ram_4400[297] = (uint8_t)sbp_u;
                    dbp_u = fn_01e2bd22(dbp_f);
                    g_ram_4400[296] = (uint8_t)dbp_u;
                    g_ram_4400[298] = (uint8_t)dbp_u;
                    cb1 = *(void (**)(uint32_t))(void *)(g_ram_4a70 + 172u);
                    if (cb1 != NULL) {
                        cb1((uint32_t)g_ram_4400[280]);
                    }
                    cb3 = *(void (**)(uint32_t, uint32_t, uint32_t))(void *)(g_ram_4a70 + 168u);
                    if (cb3 != NULL) {
                        cb3((uint32_t)g_ram_4400[280], sbp_u, dbp_u);
                    }
                    fn_01e0c896();
                    cb_p = *(void (**)(void *))(void *)(g_ram_4a70 + 180u);
                    if (cb_p != NULL) {
                        cb_p(g_ram_4400 + 378u);
                    }
                } else {
                    /* Absorbed C31: fn_01e0dd9c */
                    if (*(uint32_t *)(void *)(g_ram_4400 + 276u) == 3u) {
                        const char *name =
                            *(const char *volatile *)(void *)(g_ram_3ea0 + 84u);
                        if (rom_strcmp(name, (const char *)ro_01e37988) == 0) {
                            break;
                        }
                        if (fn_01e0d53a() < 46u) {
                            break;
                        }
                        if ((g_ram_4400[265] & 32u) != 0u) {
                            break;
                        }
                        if (g_ram_4400[299] == 0u) {
                            uint32_t hr = g_ram_4400[280];
                            uint32_t spo2;
                            if (hr == 0u) {
                                uint32_t base_hr;
                                fn_01e0c874();
                                base_hr = (fn_01e0d54e() != 0u) ? 85u : 70u;
                                fn_01e08916();
                                hr = base_hr + (uint32_t)(fn_01e2a99e() % 5);
                                g_ram_4400[280] = (uint8_t)hr;
                                g_ram_4400[293] = (uint8_t)hr;
                            }
                            spo2 = fn_01e08124((uint32_t)(uint8_t)hr);
                            g_ram_4400[299] = (uint8_t)spo2;
                            g_ram_4400[302] = (uint8_t)spo2;
                        }
                    } else {
                        uint32_t hr;
                        if (fn_01e0d53a() < 46u) {
                            break;
                        }
                        if ((*(uint32_t *)(void *)(g_ram_4400 + 264u) & 8272u) != 0u ||
                            g_ram_4400[339] != 0u) {
                            break;
                        }
                        hr = g_ram_4400[280];
                        if (hr == 0u) {
                            uint32_t base_hr;
                            uint32_t rr;
                            fn_01e0c874();
                            base_hr = (fn_01e0d54e() != 0u) ? 85u : 70u;
                            fn_01e08916();
                            hr = base_hr + (uint32_t)(fn_01e2a99e() % 5);
                            g_ram_4400[280] = (uint8_t)hr;
                            g_ram_4400[293] = (uint8_t)hr;
                            rr = fn_01e2bd22(
                                fn_01e2b3c2(fn_01e2b602((int32_t)(uint8_t)hr), 1083808154u));
                            g_ram_4400[303] = (uint8_t)rr;
                            g_ram_4400[306] = (uint8_t)rr;
                        }
                        if (((uint32_t)g_ram_4400[295] | (uint32_t)g_ram_4400[296]) == 0u) {
                            uint32_t sbp_f;
                            uint32_t dbp_f;
                            uint32_t sbp_u;
                            uint32_t dbp_u;
                            fn_01e08286(fn_01e2bd84((uint32_t)(uint8_t)hr), &sbp_f, &dbp_f);
                            sbp_u = fn_01e2bd22(sbp_f);
                            g_ram_4400[295] = (uint8_t)sbp_u;
                            g_ram_4400[297] = (uint8_t)sbp_u;
                            dbp_u = fn_01e2bd22(dbp_f);
                            g_ram_4400[296] = (uint8_t)dbp_u;
                            g_ram_4400[298] = (uint8_t)dbp_u;
                        }
                    }
                    *(uint32_t *)(void *)(g_ram_4400 + 368u) = 4u;
                    if (*(uint32_t *)(void *)(g_ram_4400 + 260u) != 0u) {
                        uint32_t st_w[13];
                        void (*cb)(void *);
                        fn_01e0678a(st_w);
                        cb = *(void (**)(void *))(void *)(g_ram_4400 + 260u);
                        cb(st_w);
                    }
                }
                break;
            }

            case 27u:
            {
                uint8_t *pkt = NULL;
                if (g_ram_4400[341] != 0u) {
                    break;
                }
                fn_01e09a38(*(int32_t *)(void *)(g_ram_0b10 + 32u), &pkt);
                break;
            }

            case 28u:
            {
                uint8_t *pkt = NULL;
                if (g_ram_4400[341] != 0u) {
                    break;
                }
                if (fn_01e09a38(*(int32_t *)(void *)(g_ram_0b10 + 36u), &pkt) == 0u) {
                    uint8_t *base = *(uint8_t **)(void *)(*(uint8_t **)(void *)(pkt + 4u));
                    uint32_t i = 0u;
                    uint8_t *p = base;
                    while (i < *(uint32_t *)(void *)pkt) {
                        uint8_t *c84 = *(uint8_t *volatile *)(void *)(g_ram_4a70 + 84u);
                        if ((*(uint32_t *)(void *)(c84 + 100u) & ~1u) != 2u) {
                            uint8_t c;
                            fn_01e0d526(base);
                            c = (uint8_t)(g_ram_38b0[20] + 1u);
                            g_ram_38b0[20] = c;
                            if (c >= 26u) {
                                fn_01e03886((const char *)ro_01e3656f,
                                            *(uint32_t *)(void *)(p + 0u),
                                            *(uint32_t *)(void *)(p + 4u),
                                            *(uint32_t *)(void *)(p + 8u));
                                g_ram_38b0[20] = 0u;
                            }
                        }
                        if (g_ram_4400[336] == 0u && g_ram_4400[337] != 0u) {
                            void (*cb)(uint32_t, uint32_t, uint32_t) =
                                *(void (**)(uint32_t, uint32_t, uint32_t))(void *)(g_ram_4a70 + 164u);
                            if (cb != NULL) {
                                cb(*(uint32_t *)(void *)(p + 0u),
                                   *(uint32_t *)(void *)(p + 8u),
                                   *(uint32_t *)(void *)(p + 4u));
                            }
                        }
                        p += 20u;
                        i += 1u;
                    }
                }
                if ((g_ram_4400[264] & 16u) != 0u) {
                    break;
                }
                if (g_ram_4400[338] != 0u) {
                    uint32_t active;
                    uint32_t hr;
                    uint32_t sbp_f;
                    uint32_t dbp_f;
                    uint32_t sbp_u;
                    uint32_t dbp_u;
                    void (*cb1)(uint32_t);
                    void (*cb3)(uint32_t, uint32_t, uint32_t);
                    void (*cb_p)(void *);
                    if (fn_01e0d53a() < 56u) {
                        break;
                    }
                    fn_01e0c874();
                    active = fn_01e0d54e();
                    fn_01e08916();
                    fn_01e08194();
                    hr = g_ram_4400[280];
                    if (hr == 0u) {
                        uint32_t base_hr = (active != 0u) ? 85u : 70u;
                        uint8_t hr_b;
                        uint32_t rr;
                        uint32_t spo2;
                        hr = base_hr + (uint32_t)(fn_01e2a99e() % 5);
                        g_ram_4400[280] = (uint8_t)hr;
                        g_ram_4400[293] = (uint8_t)hr;
                        hr_b = (uint8_t)hr;
                        rr = fn_01e2bd22(fn_01e2b3c2(fn_01e2b602((int32_t)hr_b), 1083808154u));
                        g_ram_4400[303] = (uint8_t)rr;
                        g_ram_4400[306] = (uint8_t)rr;
                        spo2 = fn_01e08124((uint32_t)hr_b);
                        g_ram_4400[299] = (uint8_t)spo2;
                        g_ram_4400[302] = (uint8_t)spo2;
                    }
                    fn_01e08286(fn_01e2bd84((uint32_t)(uint8_t)hr), &sbp_f, &dbp_f);
                    sbp_u = fn_01e2bd22(sbp_f);
                    g_ram_4400[295] = (uint8_t)sbp_u;
                    g_ram_4400[297] = (uint8_t)sbp_u;
                    dbp_u = fn_01e2bd22(dbp_f);
                    g_ram_4400[296] = (uint8_t)dbp_u;
                    g_ram_4400[298] = (uint8_t)dbp_u;
                    cb1 = *(void (**)(uint32_t))(void *)(g_ram_4a70 + 172u);
                    if (cb1 != NULL) {
                        cb1((uint32_t)g_ram_4400[280]);
                    }
                    cb3 = *(void (**)(uint32_t, uint32_t, uint32_t))(void *)(g_ram_4a70 + 168u);
                    if (cb3 != NULL) {
                        cb3((uint32_t)g_ram_4400[280], sbp_u, dbp_u);
                    }
                    fn_01e0c896();
                    cb_p = *(void (**)(void *))(void *)(g_ram_4a70 + 180u);
                    if (cb_p != NULL) {
                        cb_p(g_ram_4400 + 378u);
                    }
                } else {
                    uint32_t mode = *(uint32_t *)(void *)(g_ram_4400 + 276u);
                    uint32_t elapsed = fn_01e0d53a();
                    if (mode == 3u) {
                        if (elapsed < 46u) {
                            break;
                        }
                        if ((g_ram_4400[265] & 32u) != 0u) {
                            break;
                        }
                        if (g_ram_4400[299] == 0u) {
                            uint32_t hr = g_ram_4400[280];
                            uint32_t spo2;
                            if (hr == 0u) {
                                uint32_t base_hr;
                                fn_01e0c874();
                                base_hr = (fn_01e0d54e() != 0u) ? 85u : 70u;
                                fn_01e08916();
                                hr = base_hr + (uint32_t)(fn_01e2a99e() % 5);
                                g_ram_4400[280] = (uint8_t)hr;
                                g_ram_4400[293] = (uint8_t)hr;
                            }
                            spo2 = fn_01e08124((uint32_t)(uint8_t)hr);
                            g_ram_4400[299] = (uint8_t)spo2;
                            g_ram_4400[302] = (uint8_t)spo2;
                        }
                    } else {
                        uint32_t hr;
                        if (elapsed < 46u) {
                            break;
                        }
                        if ((*(uint32_t *)(void *)(g_ram_4400 + 264u) & 8272u) != 0u ||
                            g_ram_4400[339] != 0u) {
                            break;
                        }
                        hr = g_ram_4400[280];
                        if (hr == 0u) {
                            uint32_t base_hr;
                            uint32_t rr;
                            fn_01e0c874();
                            base_hr = (fn_01e0d54e() != 0u) ? 85u : 70u;
                            fn_01e08916();
                            hr = base_hr + (uint32_t)(fn_01e2a99e() % 5);
                            g_ram_4400[280] = (uint8_t)hr;
                            g_ram_4400[293] = (uint8_t)hr;
                            rr = fn_01e2bd22(
                                fn_01e2b3c2(fn_01e2b602((int32_t)(uint8_t)hr), 1083808154u));
                            g_ram_4400[303] = (uint8_t)rr;
                            g_ram_4400[306] = (uint8_t)rr;
                        }
                        if (((uint32_t)g_ram_4400[295] | (uint32_t)g_ram_4400[296]) == 0u) {
                            uint32_t sbp_f;
                            uint32_t dbp_f;
                            uint32_t sbp_u;
                            uint32_t dbp_u;
                            fn_01e08286(fn_01e2bd84((uint32_t)(uint8_t)hr), &sbp_f, &dbp_f);
                            sbp_u = fn_01e2bd22(sbp_f);
                            g_ram_4400[295] = (uint8_t)sbp_u;
                            g_ram_4400[297] = (uint8_t)sbp_u;
                            dbp_u = fn_01e2bd22(dbp_f);
                            g_ram_4400[296] = (uint8_t)dbp_u;
                            g_ram_4400[298] = (uint8_t)dbp_u;
                        }
                    }
                    *(uint32_t *)(void *)(g_ram_4400 + 368u) = 4u;
                    if (*(uint32_t *)(void *)(g_ram_4400 + 260u) != 0u) {
                        uint32_t st_w[13];
                        void (*cb)(void *);
                        fn_01e0678a(st_w);
                        cb = *(void (**)(void *))(void *)(g_ram_4400 + 260u);
                        cb(st_w);
                    }
                }
                break;
            }

            default:
                break;
            }
        } else if (cmd == 71u) {
            if (g_ram_4400[335] != 0u) {
                fn_01e0d462();
            }
            fn_01e0d4de();
            if (fn_01e0cc48(9u, 0u, 0u, 0u, 4096u) != 0u) {
                fn_01e0d462();
                *(uint32_t *)(void *)(g_ram_4400 + 368u) = 5u;
            }
            *(uint32_t *)(void *)(g_ram_4400 + 320u) = fn_01e04076();
        } else if (cmd == 72u) {
            fn_01e0d462();
        } else if (cmd == 76u) {
            if (g_ram_4400[335] != 0u) {
                fn_01e0d462();
            }
            if (fn_01e0cc48(14u, 1u, 0u, 0u, 0u) != 0u) {
                fn_01e0d462();
                *(uint32_t *)(void *)(g_ram_4400 + 368u) = 5u;
            }
            *(uint32_t *)(void *)(g_ram_4400 + 320u) = fn_01e04076();
        }
    }
}

/* C31 inert stub — shared-frame continuation absorbed into fn_01e0d570 */
void fn_01e0dd9c(void) {}

/* -------------------------------------------------------------------------
 * 8. fn_01e0deba (10_text1_tu00.S:25339) — post msg to ppg task w/ icfg check
 * ------------------------------------------------------------------------- */
void fn_01e0deba(uint32_t msg)
{
    int arg = (int)msg;
    int32_t tries = 0;

    for (;;) {
        int ret = rom_os_taskq_post_type((const char *)ro_01e37558, 1, 1, &arg);
        if ((tk5_read_icfg() & 255u) != 0u) {
            break;
        }
        if (fn_0200588e() != 0u || ret == 0) {
            break;
        }
        {
            int cmp = rom_strcmp(fn_020056a8(), (const char *)ro_01e37558);
            if (tries > 20 || cmp == 0) {
                break;
            }
        }
        rom_os_time_dly(1u);
        tries += 1;
    }
}

/* -------------------------------------------------------------------------
 * 9. fn_01e0df0e (10_text1_tu00.S:25380) — thunk to fn_01e09e26
 * ------------------------------------------------------------------------- */
uint32_t fn_01e0df0e(void)
{
    return fn_01e09e26();
}

/* -------------------------------------------------------------------------
 * 10. fn_01e0df12 (10_text1_tu00.S:25388) — thunk to fn_01e07016
 * ------------------------------------------------------------------------- */
void fn_01e0df12(void)
{
    fn_01e07016();
}

/* -------------------------------------------------------------------------
 * 11. fn_01e0df16 (10_text1_tu00.S:25396) — raw PPG ring pack & BLE notify
 * ------------------------------------------------------------------------- */
void fn_01e0df16(uint32_t v0, uint32_t v1, uint32_t v2)
{
    uint32_t mask = g_ram_0b10[112];
    uint32_t cnt = 0u;
    uint32_t stride = 0u;
    uint32_t i;
    uint8_t *ring;
    uint32_t cap;
    int32_t limit;
    int32_t avail;
    uint8_t *buf;
    uint32_t hdr_len;
    int32_t frames;
    uint8_t *dst;
    int32_t f;
    uint32_t off;

    for (i = 0u; i < 8u; i++) {
        if (((1u << i) & mask) != 0u) {
            cnt += 1u;
            stride += 4u;
        }
    }

    if (*(uint32_t *)(void *)(g_ram_306c + 528u) == 0u ||
        g_ram_306c[534] == 0u) {
        return;
    }

    ring = g_ram_306c + 512u;
    if (fn_01e09b82(ring) < cnt) {
        uint32_t rem = fn_01e09b82(ring) - cnt;
        while (rem != 0u) {
            uint32_t discard;
            fn_01e09b90(ring, &discard);
            rem += 1u;
        }
    }

    if ((mask & 1u) != 0u) {
        fn_01e09bb0(ring, v0);
    }
    if ((mask & 4u) != 0u) {
        fn_01e09bb0(ring, v1);
    }
    if ((mask & 2u) != 0u) {
        fn_01e09bb0(ring, v2);
    }

    cap = *(uint32_t *)(void *)(ring + 24u);
    if (cap <= 162u) {
        cap = 162u;
    }
    limit = (int32_t)(cap - (uint32_t)ring[20] - 1u);
    if (limit >= 200) {
        limit = 200;
    }

    avail = (int32_t)((fn_01e09b7a((uint32_t *)(void *)ring) << 2) + stride);
    if (avail <= limit) {
        return;
    }

    buf = *(uint8_t *volatile *)(void *)(g_ram_306c + 528u);
    buf[0] = (uint8_t)mask;
    if (g_ram_306c[532] != 0u) {
        uint8_t seq = g_ram_306c[533];
        g_ram_306c[533] = (uint8_t)(seq + 1u);
        buf[1] = seq;
        hdr_len = 2u;
    } else {
        hdr_len = 1u;
    }

    frames = limit / (int32_t)stride;
    dst = buf + hdr_len;
    off = 0u;
    for (f = 0; f < frames; f++) {
        uint32_t sub = 0u;
        if ((mask & 1u) != 0u) {
            uint32_t val;
            fn_01e09b90(ring, &val);
            dst[off + 0u] = (uint8_t)val;
            dst[off + 1u] = (uint8_t)(val >> 8);
            dst[off + 2u] = (uint8_t)(val >> 16);
            dst[off + 3u] = (uint8_t)(val >> 24);
            sub = 4u;
        }
        if ((mask & 4u) != 0u) {
            uint32_t val;
            uint32_t idx = off + sub;
            fn_01e09b90(ring, &val);
            dst[idx + 0u] = (uint8_t)val;
            dst[idx + 1u] = (uint8_t)(val >> 8);
            dst[idx + 2u] = (uint8_t)(val >> 16);
            dst[idx + 3u] = (uint8_t)(val >> 24);
            sub += 4u;
        }
        if ((mask & 2u) != 0u) {
            uint32_t val;
            uint32_t idx = off + sub;
            fn_01e09b90(ring, &val);
            dst[idx + 0u] = (uint8_t)val;
            dst[idx + 1u] = (uint8_t)(val >> 8);
            dst[idx + 2u] = (uint8_t)(val >> 16);
            dst[idx + 3u] = (uint8_t)(val >> 24);
        }
        off += stride;
    }

    fn_01e09da0(15u, buf,
                (uint32_t)g_ram_306c[532] + (uint32_t)frames * stride + 1u);
}

/* -------------------------------------------------------------------------
 * 12. fn_01e0e08e (10_text1_tu00.S:25559) — periodic monitor schedule gate
 * ------------------------------------------------------------------------- */
uint32_t fn_01e0e08e(void)
{
    volatile uint32_t *state = (volatile uint32_t *)(void *)g_ram_32bc;
    uint32_t ts;
    uint32_t period;

    if (fn_01e0443a() == 0u) {
        if (*state != 1u) {
            *state = 1u;
            fn_01e041a0((const char *)ro_01e37562);
        }
        return 0u;
    }

    if (fn_01e09590() != 0) {
        if (*state != 2u) {
            *state = 2u;
            fn_01e041a0((const char *)ro_01e37585);
        }
        return 0u;
    }

    if (*state != 0u) {
        *state = 0u;
        fn_01e041a0((const char *)ro_01e375a7);
    }

    ts = fn_01e04076();
    if ((g_ram_29d8[56] & 32u) == 0u) {
        return 0u;
    }
    period = *(const volatile uint16_t *)(const void *)(g_ram_29d8 + 270u);
    if (period == 0u) {
        return 0u;
    }
    return (((ts / 60u) % period) == 0u) ? 1u : 0u;
}

/* -------------------------------------------------------------------------
 * 13. fn_01e0e110 (10_text1_tu00.S:25609) — log periodic HR/BP/SpO2 record
 * ------------------------------------------------------------------------- */
void fn_01e0e110(uint32_t hr, uint32_t sbp, uint32_t dbp)
{
    uint32_t rec1_w[5];
    uint8_t *rec1 = (uint8_t *)(void *)rec1_w;
    uint32_t st_w[13];
    uint8_t *st = (uint8_t *)(void *)st_w;
    uint32_t rec2_w[5];
    uint8_t *rec2 = (uint8_t *)(void *)rec2_w;
    uint32_t dt8_w[2];
    uint32_t b24;
    uint32_t v9;
    uint8_t v_hr;
    uint8_t v_sbp;
    uint8_t v_dbp;
    uint8_t v_spo2;
    uint8_t v_rr;
    uint8_t v_hrv;
    uint32_t ts;

    rom_memset(rec1, 0, 20u);
    rec1[2] = (uint8_t)hr;
    rec1[3] = (uint8_t)sbp;
    rec1[4] = (uint8_t)dbp;
    *(uint16_t *)(void *)(rec1 + 0u) =
        (uint16_t)(*(const volatile uint32_t *)(const void *)(g_ram_253c + 552u));
    rec1[5] = (uint8_t)fn_01e08124(hr);
    rec1[6] = (uint8_t)fn_01e2bd22(fn_01e2b3c2(fn_01e2bd84(hr), 1083808154u));

    fn_01e0678a(st);
    b24 = st[20];
    if (b24 == 0u) {
        b24 = (uint32_t)((fn_01e2a99e() % 50) + 20);
    }
    rec1[7] = (uint8_t)b24;

    v9 = (uint32_t)((fn_01e2a99e() % 5) + 2);
    rec1[8] = (uint8_t)v9;
    rec1[9] = 0u;

    v_hrv = rec1[7];
    v_rr = rec1[6];
    v_spo2 = rec1[5];
    v_dbp = rec1[4];
    v_hr = rec1[2];
    v_sbp = rec1[3];

    if (v_hr != 0u) {
        fn_01e0a8ca(1u, (uint32_t)v_sbp, (uint32_t)v_dbp, (uint32_t)v_hr, 0u);
    }

    rom_memset(rec2, 0, 20u);
    *(uint16_t *)(void *)(rec2 + 4u) =
        (uint16_t)(*(const volatile uint32_t *)(const void *)(g_ram_253c + 552u));
    rec2[6] = v_hr;
    rec2[7] = v_sbp;
    rec2[8] = v_dbp;
    rec2[9] = v_spo2;
    rec2[10] = v_rr;
    rec2[11] = v_hrv;
    rec2[12] = (uint8_t)v9;
    rec2[13] = 0u;
    rec2[14] = 15u;

    ts = fn_01e04076();
    *(uint32_t *)(void *)(rec2 + 0u) = ts;
    fn_01e03d44(dt8_w, ts);
    (void)fn_01e04076();
    fn_01e0a9f0(rec2);
}

/* -------------------------------------------------------------------------
 * 14. fn_01e0e214 (10_text1_tu00.S:25700) — store HR sample
 * ------------------------------------------------------------------------- */
void fn_01e0e214(uint32_t hr)
{
    fn_01e0a6f2(0u, hr, 0u);
}

/* -------------------------------------------------------------------------
 * 15. fn_01e0e21e (10_text1_tu00.S:25711) — repack & commit 12-B record
 * ------------------------------------------------------------------------- */
void fn_01e0e21e(const uint8_t *src)
{
    uint32_t buf_w[7];
    uint8_t *buf = (uint8_t *)(void *)buf_w;

    if (src == NULL) {
        return;
    }

    rom_memset(buf, 0, 28u);
    buf[10] = src[6];
    buf[11] = src[7];
    buf[4] = src[0];
    buf[5] = src[1];
    buf[6] = src[2];
    buf[7] = src[3];
    buf[8] = src[4];
    buf[9] = src[5];
    *(uint16_t *)(void *)(buf + 14u) =
        *(const uint16_t *)(const void *)(src + 10u);
    buf[12] = src[8];
    buf[13] = src[9];
    fn_01e0ab6e(buf);
}

/* -------------------------------------------------------------------------
 * 16. fn_01e0e27e / tk5_hist_flag13_tail_goto (10_text1_tu00.S:25754)
 * ------------------------------------------------------------------------- */
void fn_01e0e27e(void)
{
    if (fn_01e040ae() == 0u) {
        return;
    }
    *(uint32_t *)(void *)(g_ram_29d8 + 328u) =
        fn_01e04474(g_ram_29d8, 328u, NULL);
    fn_01e04164(39u, g_ram_29d8, 332u);
}
void tk5_hist_flag13_tail_goto(void) __attribute__((alias("fn_01e0e27e")));

/* -------------------------------------------------------------------------
 * 17. fn_01e0e2a8 (10_text1_tu00.S:25778)
 * ------------------------------------------------------------------------- */
void fn_01e0e2a8(const void *src)
{
    rom_memcpy(g_ram_29e0, src, 12u);
    fn_01e0e27e();
}

/* -------------------------------------------------------------------------
 * 18. fn_01e0e31c (10_text1_tu00.S:25839) — P33 GPIO wakeup mask w/ csync
 * ------------------------------------------------------------------------- */
void fn_01e0e31c(uint32_t enable)
{
    volatile uint8_t *reg = (volatile uint8_t *)(uintptr_t)1710162u;
    uint32_t i;

    fn_02005860();
    TK5_CSYNC();

    for (i = 0u; i < 12u; i++) {
        uint8_t *const *tbl =
            *(uint8_t *const *volatile *)(void *)(g_ram_3ab0 + 16u);
        if (tbl[i][4] == 0u) {
            uint32_t m = 1u << i;
            uint16_t m16 = (uint16_t)m;
            uint8_t hi = (uint8_t)(m16 >> 8);
            if (enable != 0u) {
                reg[1] = (uint8_t)(reg[1] | hi);
                reg[0] = (uint8_t)(reg[0] | (uint8_t)m16);
            } else {
                reg[1] = (uint8_t)(reg[1] & (uint8_t)~hi);
                reg[0] = (uint8_t)(reg[0] & (uint8_t)(m16 ^ 0xFFu));
            }
            reg[7] = (uint8_t)(m >> 8);
            reg[6] = (uint8_t)m;
        }
    }

    fn_02005864();
}

/* -------------------------------------------------------------------------
 * 19. fn_01e0e380 / tk5_charge_bits_or (10_text1_tu00.S:25888) — w/ csync
 * ------------------------------------------------------------------------- */
void fn_01e0e380(uint32_t bit)
{
    uint32_t m = 1u << bit;
    uint8_t hi = (uint8_t)(m >> 8);
    uint8_t lo = (uint8_t)m;
    volatile uint8_t *reg = (volatile uint8_t *)(uintptr_t)1710160u;

    fn_02005860();
    TK5_CSYNC();

    reg[9] = hi;
    reg[8] = lo;
    reg[1] = (uint8_t)(reg[1] | hi);
    reg[0] = (uint8_t)(reg[0] | lo);

    fn_02005864();
}
void tk5_charge_bits_or(uint32_t bit) __attribute__((alias("fn_01e0e380")));

/* -------------------------------------------------------------------------
 * 20. fn_01e0e3ac / tk5_meas_type_walk (10_text1_tu00.S:25914)
 * ------------------------------------------------------------------------- */
void fn_01e0e3ac(uint32_t type)
{
    uint32_t i;

    for (i = 0u; i < 12u; i++) {
        uint8_t *const *tbl =
            *(uint8_t *const *volatile *)(void *)(g_ram_3ab0 + 16u);
        if ((uint32_t)tbl[i][4] == type) {
            fn_01e0e380(i & 0xFFu);
        }
    }
}
void tk5_meas_type_walk(uint32_t type) __attribute__((alias("fn_01e0e3ac")));

/* -------------------------------------------------------------------------
 * 21. fn_01e0e3d4 (10_text1_tu00.S:25940) — arm PPG INT GPIO / poll timer
 * ------------------------------------------------------------------------- */
void fn_01e0e3d4(void)
{
    uint32_t mode;

    if (g_ram_38b0[228] == 0u) {
        return;
    }

    *(uint32_t *)(void *)(g_ram_38b0 + 232u) =
        (uint32_t)(uintptr_t)(g_ram_306c + 548u);
    if (g_ram_38b0[236] != 0u) {
        return;
    }

    mode = *(uint32_t *)(void *)(g_ram_306c + 576u);
    if (mode < 2u) {
        uint32_t pull = g_ram_306c[589];
        volatile uint32_t *gpio_a = (volatile uint32_t *)(uintptr_t)1986568u;
        uint32_t v;

        gpio_a[0] |= 1u;
        v = gpio_a[2];
        gpio_a[2] = (pull != 0u) ? (v | 1u) : (v & ~1u);
        gpio_a[3] &= ~1u;
        gpio_a[1] |= 1u;

        if (mode == 1u) {
            fn_01e0e31c(0u);
        } else if (mode == 0u) {
            fn_01e0e31c(1u);
        }

        *(uint32_t *)(void *)(g_ram_3cb0 + 304u) =
            (uint32_t)(uintptr_t)&fn_01e0801a;
        fn_01e0e3ac(0u);
    } else if (mode == 2u) {
        if (g_ram_306c[591] != 0u &&
            *(uint32_t *)(void *)(g_ram_38b0 + 240u) == 0u) {
            uint32_t period =
                *(uint32_t *)(void *)(g_ram_306c + 564u) / 1000u;
            fn_01e07fe0(g_ram_38b0 + 240u, ro_01e36498, 0u, period, 1u,
                        fn_01e08046);
            fn_01e06ed0(*(uint32_t *)(void *)(g_ram_38b0 + 240u));
        }
    }

    g_ram_38b0[236] = 1u;
}

/* -------------------------------------------------------------------------
 * 22. fn_01e0e494 (10_text1_tu00.S:26013) — apply 44-B PPG config block
 * ------------------------------------------------------------------------- */
void fn_01e0e494(const uint8_t *src)
{
    rom_memcpy(g_ram_3290, src, 44u);
    if (*(const uint32_t *)(const void *)(src + 24u) != 7u) {
        fn_01e05c40();
        fn_01e0e3d4();
    }
}

/* -------------------------------------------------------------------------
 * 23. fn_01e0e4c8 (10_text1_tu00.S:26060) — I2C xfer adapter (0 or 9)
 * ------------------------------------------------------------------------- */
uint32_t fn_01e0e4c8(uint32_t addr, const void *wbuf, uint32_t wlen,
                     void *rbuf, uint32_t rlen)
{
    return (fn_01e07f64(addr, wbuf, wlen, rbuf, rlen) == 0) ? 0u : 9u;
}

/* -------------------------------------------------------------------------
 * 24. fn_01e0e4e0 (10_text1_tu00.S:26079) — thunk to fn_01e095d6
 * ------------------------------------------------------------------------- */
void fn_01e0e4e0(uint32_t us)
{
    fn_01e095d6(us);
}

/* -------------------------------------------------------------------------
 * 25. fn_01e0e4e4 (10_text1_tu00.S:26087) — enable PPG INT & return 0
 * ------------------------------------------------------------------------- */
uint32_t fn_01e0e4e4(void)
{
    fn_01e0e3d4();
    return 0u;
}

/* -------------------------------------------------------------------------
 * 26. fn_01e0e4ec (10_text1_tu00.S:26098) — disable PPG INT & return 0
 * ------------------------------------------------------------------------- */
uint32_t fn_01e0e4ec(void)
{
    fn_01e05c40();
    return 0u;
}

/* -------------------------------------------------------------------------
 * 27+28. fn_01e0e4f8 (C32: absorbs fn_01e0e5d8 w/ indirect tail-call)
 *        (10_text1_tu00.S:26117..26218)
 * ------------------------------------------------------------------------- */
void fn_01e0e4f8(void)
{
    uint16_t tid = *(volatile uint16_t *)(void *)(g_ram_3cb0 + 240u);
    uint32_t st;

    if (tid != 0u) {
        fn_01e325a0((uint32_t)tid);
        *(volatile uint16_t *)(void *)(g_ram_3cb0 + 240u) = 0u;
    }

    st = (uint32_t)g_ram_3cb0[258] & 15u;
    if (st == 3u) {
        uint32_t dur = *(uint32_t *)(void *)(g_ram_3cb0 + 244u);
        fn_01e05d8e(*(uint32_t *)(void *)(g_ram_3cb0 + 252u),
                    (dur != 0u) ? 1u : 0u);
        g_ram_3cb0[258] = (uint8_t)((g_ram_3cb0[258] & 240u) | 1u);
        dur = *(uint32_t *)(void *)(g_ram_3cb0 + 244u);
        if (dur == 0u) {
            return;
        }
        {
            uint8_t cnt = g_ram_3cb0[256];
            if (cnt != 0u && cnt != 255u) {
                g_ram_3cb0[256] = (uint8_t)(cnt - 1u);
            }
        }
        if (dur == 268435455u) {
            return;
        }
        *(volatile uint16_t *)(void *)(g_ram_3cb0 + 240u) =
            (uint16_t)fn_01e32592(NULL, fn_01e0e4f8, dur);
    } else if (st == 2u) {
        fn_01e05d8e(*(uint32_t *)(void *)(g_ram_3cb0 + 252u), 1u);
        g_ram_3cb0[258] = (uint8_t)((g_ram_3cb0[258] & 240u) | 1u);
        *(volatile uint16_t *)(void *)(g_ram_3cb0 + 240u) =
            (uint16_t)fn_01e32592(NULL, fn_01e0e4f8,
                                  *(uint32_t *)(void *)(g_ram_3cb0 + 244u));
    } else if (st == 1u) {
        uint8_t cnt;
        fn_01e05d8e(3u, 0u);
        cnt = g_ram_3cb0[256];
        if (cnt == 0u) {
            /* Absorbed C32: fn_01e0e5d8 (indirect tail-call goto r1) */
            void (*done_cb)(uint32_t);
            g_ram_3cb0[258] = (uint8_t)(g_ram_3cb0[258] & (uint8_t)~32u);
            done_cb = *(void (**)(uint32_t))(void *)(g_ram_3cb0 + 236u);
            if (done_cb != NULL) {
                done_cb((uint32_t)g_ram_3cb0[257]);
            }
            return;
        }
        if (cnt != 255u) {
            g_ram_3cb0[256] = (uint8_t)(cnt - 1u);
        }
        g_ram_3cb0[258] = (uint8_t)((g_ram_3cb0[258] & 240u) | 2u);
        *(volatile uint16_t *)(void *)(g_ram_3cb0 + 240u) =
            (uint16_t)fn_01e32592(NULL, fn_01e0e4f8,
                                  *(uint32_t *)(void *)(g_ram_3cb0 + 248u));
    } else {
        fn_01e05d8e(3u, 0u);
        g_ram_3cb0[258] = (uint8_t)(g_ram_3cb0[258] & (uint8_t)~32u);
    }
}

/* C32 inert stub — shared-frame continuation absorbed into fn_01e0e4f8 */
void fn_01e0e5d8(void) {}

/* -------------------------------------------------------------------------
 * 29. fn_01e0e5ee (10_text1_tu00.S:26225) — arm measure soft-timer callback
 * ------------------------------------------------------------------------- */
void fn_01e0e5ee(void *cb, uint32_t ms)
{
    uint16_t tid;

    if (cb == NULL || ms < 100u) {
        return;
    }

    fn_01e0b20c();
    tid = (uint16_t)fn_01e3253c(NULL, fn_01e11dc2, ms);
    *(volatile uint16_t *)(void *)g_ram_32e8 = tid;
    if (tid == 0u) {
        return;
    }

    *(volatile uint16_t *)(void *)g_ram_32ec = 0u;
    *(volatile uint32_t *)(void *)g_ram_32f0 = (uint32_t)(uintptr_t)cb;
}

/* -------------------------------------------------------------------------
 * 30. fn_01e0e62a (10_text1_tu00.S:26252) — stop HR live measurement
 * ------------------------------------------------------------------------- */
void fn_01e0e62a(void)
{
    if (fn_01e11dc8() == 0u) {
        return;
    }
    fn_01e0591a();
    fn_01e0b20c();
    fn_01e0a578(4096u);
}

/* -------------------------------------------------------------------------
 * 31. fn_01e0e644 (10_text1_tu00.S:26268) — stop SpO2 live measurement
 * ------------------------------------------------------------------------- */
void fn_01e0e644(void)
{
    void *buf;

    if (fn_01e11dc8() == 0u) {
        return;
    }
    fn_01e0591a();
    fn_01e0b20c();
    buf = *(void *volatile *)(void *)(g_ram_38b0 + 420u);
    if (buf != NULL) {
        fn_01e32b90(buf);
        *(void *volatile *)(void *)(g_ram_38b0 + 420u) = NULL;
    }
    fn_01e0a578(4096u);
}

/* -------------------------------------------------------------------------
 * 32. fn_01e0e674 (10_text1_tu00.S:26291) — start BP live measurement
 * ------------------------------------------------------------------------- */
void fn_01e0e674(void)
{
    uint32_t cfg[4];

    rom_memset(cfg, 0, 16u);
    cfg[1] = 2u;
    fn_01e057ee(cfg);
    fn_01e0e5ee((void *)(uintptr_t)&fn_01e0e9c0, 1000u);
    rom_memset(g_ram_32c0, 0, 5u);
    g_ram_32c0[3] = 3u;
}

/* -------------------------------------------------------------------------
 * 33. fn_01e0e6b2 (10_text1_tu00.S:26321) — stop BP live measurement
 * ------------------------------------------------------------------------- */
void fn_01e0e6b2(void)
{
    if (fn_01e11dc8() == 0u) {
        return;
    }
    fn_01e0591a();
    fn_01e0b20c();
    fn_01e0a578(4096u);
}

/* -------------------------------------------------------------------------
 * 34. fn_01e0e6cc / tk5_measure_enable_bit (10_text1_tu00.S:26337)
 * ------------------------------------------------------------------------- */
void fn_01e0e6cc(void)
{
    uint32_t cfg[4];

    rom_memset(cfg, 0, 16u);
    cfg[1] = 4097u;
    fn_01e057ee(cfg);
    rom_memset(g_ram_32c5, 0, 5u);
    g_ram_32c5[2] = 3u;
    fn_01e0e5ee((void *)(uintptr_t)&fn_01e0ec04, 1000u);
}
void tk5_measure_enable_bit(void) __attribute__((alias("fn_01e0e6cc")));

/* -------------------------------------------------------------------------
 * 35. fn_01e0e70c (10_text1_tu00.S:26369) — stop HRV live measurement
 * ------------------------------------------------------------------------- */
void fn_01e0e70c(void)
{
    if (fn_01e11dc8() == 0u) {
        return;
    }
    fn_01e0591a();
    fn_01e0b20c();
    fn_01e0a578(4096u);
}

/* -------------------------------------------------------------------------
 * 36. fn_01e0e726 (10_text1_tu00.S:26385) — start stress live measurement
 * ------------------------------------------------------------------------- */
void fn_01e0e726(void)
{
    uint32_t cfg[4];

    rom_memset(g_ram_32d0, 0, 3u);
    rom_memset(cfg, 0, 16u);
    cfg[1] = 4097u;
    fn_01e057ee(cfg);
    fn_01e0e5ee((void *)(uintptr_t)&fn_01e0ef18, 1000u);
}

/* -------------------------------------------------------------------------
 * 37. fn_01e0e760 (10_text1_tu00.S:26412) — stop stress live measurement
 * ------------------------------------------------------------------------- */
void fn_01e0e760(void)
{
    fn_01e0591a();
    fn_01e0b20c();
    fn_01e0a578(4096u);
}

/* -------------------------------------------------------------------------
 * 38. fn_01e0e774 / tk5_live_flags_bit5_tail_off (10_text1_tu00.S:26425)
 * ------------------------------------------------------------------------- */
void fn_01e0e774(void)
{
    uint16_t flags = (uint16_t)(
        *(const volatile uint16_t *)(const void *)(g_ram_4240 + 260u) |
        *(const volatile uint16_t *)(const void *)(g_ram_4240 + 300u));
    uint32_t handle;

    if (flags == 0u) {
        return;
    }

    handle = *(volatile uint32_t *)(void *)(g_ram_4240 + 236u);
    if (handle == 0u) {
        *(volatile uint32_t *)(void *)(g_ram_4240 + 252u) = 0u;
        fn_01e07fe0(g_ram_4240 + 236u, ro_01e3764e, 0u, 1000u, 1u,
                    fn_01e0f8b0);
        handle = *(volatile uint32_t *)(void *)(g_ram_4240 + 236u);
    }
    fn_01e06ed0(handle);
}
void tk5_live_flags_bit5_tail_off(void) __attribute__((alias("fn_01e0e774")));

/* -------------------------------------------------------------------------
 * 39. fn_01e0e7c2 / tk5_live_arm (10_text1_tu00.S:26462)
 * ------------------------------------------------------------------------- */
uint32_t fn_01e0e7c2(uint32_t mtype, uint32_t start)
{
    volatile uint16_t *mask_p;

    if (start > 2u || (start != 0u && fn_01e09590() != 0)) {
        (void)fn_01e09590();
        return 0u;
    }
    if (mtype > 12u) {
        return 0u;
    }

    mask_p = (volatile uint16_t *)(void *)(g_ram_4240 + 300u);
    switch (mtype) {
    case 0u:
        if (start != 0u) {
            uint32_t cfg[4];
            *mask_p = (uint16_t)(*mask_p | 1u);
            g_ram_4240[263] = 1u;
            rom_memset(cfg, 0, 16u);
            cfg[1] = 1u;
            fn_01e057ee(cfg);
            rom_memset(g_ram_38b0 + 416u, 0, 4u);
            g_ram_38b0[417] = 3u;
            fn_01e0e5ee((void *)(uintptr_t)&fn_01e0eb1c, 1000u);
        } else {
            *mask_p = (uint16_t)(*mask_p & (uint16_t)~1u);
            g_ram_4240[263] = 0u;
            fn_01e0e62a();
        }
        break;

    case 1u:
        if (start != 0u) {
            *mask_p = (uint16_t)(*mask_p | 2u);
            g_ram_4240[265] = 1u;
            fn_01e0e674();
        } else {
            *mask_p = (uint16_t)(*mask_p & (uint16_t)~2u);
            g_ram_4240[265] = 0u;
            fn_01e0e6b2();
        }
        break;

    case 2u:
        if (start != 0u) {
            uint32_t cfg[4];
            uint8_t *buf;
            *mask_p = (uint16_t)(*mask_p | 4u);
            g_ram_4240[264] = 1u;
            rom_memset(cfg, 0, 16u);
            cfg[1] = 4u;
            fn_01e057ee(cfg);
            buf = *(uint8_t *volatile *)(void *)(g_ram_38b0 + 420u);
            if (buf == NULL) {
                buf = (uint8_t *)fn_01e32b3a(10u);
                *(uint8_t *volatile *)(void *)(g_ram_38b0 + 420u) = buf;
                if (buf == NULL) {
                    fn_01e0591a();
                    fn_01e0e93e(2u, 2u);
                    break;
                }
            }
            rom_memset(buf, 0, 10u);
            buf = *(uint8_t *volatile *)(void *)(g_ram_38b0 + 420u);
            *(uint16_t *)(void *)buf = 0u;
            buf[6] = 3u;
            fn_01e0e5ee((void *)(uintptr_t)&fn_01e0f402, 1000u);
        } else {
            *mask_p = (uint16_t)(*mask_p & (uint16_t)~4u);
            g_ram_4240[264] = 0u;
            fn_01e0e644();
        }
        break;

    case 4u:
        break;

    case 10u:
        if (start != 0u) {
            *mask_p = (uint16_t)(*mask_p | 1024u);
            g_ram_4240[267] = 1u;
            fn_01e0e6cc();
        } else {
            *mask_p = (uint16_t)(*mask_p & (uint16_t)~1024u);
            g_ram_4240[267] = 0u;
            fn_01e0e70c();
        }
        break;

    case 12u:
        if (start != 0u) {
            *mask_p = (uint16_t)(*mask_p | 4096u);
            g_ram_4240[278] = 1u;
            fn_01e0e726();
        } else {
            *mask_p = (uint16_t)(*mask_p & (uint16_t)~4096u);
            g_ram_4240[278] = 0u;
            fn_01e0e760();
        }
        break;

    default:
        return 0u;
    }

    fn_01e0e774();
    return 1u;
}
uint32_t tk5_live_arm(uint32_t mtype, uint32_t start)
    __attribute__((alias("fn_01e0e7c2")));

/* -------------------------------------------------------------------------
 * 40. fn_01e0e93e (10_text1_tu00.S:26635) — send live measurement stop pkt
 * ------------------------------------------------------------------------- */
void fn_01e0e93e(uint32_t mtype, uint32_t status)
{
    uint16_t mask;
    uint8_t *pkt;
    uint32_t pkt_len;

    if (fn_01e092e4() == 0u || mtype > 13u) {
        return;
    }

    mask = *(const volatile uint16_t *)(const void *)(g_ram_4240 + 300u);
    if (((uint32_t)mask & (1u << mtype)) == 0u) {
        return;
    }

    g_ram_4240[303] = (uint8_t)status;
    pkt = (uint8_t *)fn_01e3298e(8u);
    if (pkt == NULL) {
        return;
    }

    fn_01e0e7c2(mtype, 0u);
    pkt[0] = 4u;
    pkt[1] = 14u;
    pkt[3] = 0u;
    pkt[2] = 8u;
    pkt[4] = (uint8_t)mtype;
    pkt[5] = (uint8_t)status;
    fn_01e09324(pkt, 8u);
    pkt_len = (uint32_t)pkt[2] | ((uint32_t)pkt[3] << 8);
    fn_01e093d4(pkt, pkt_len);
}

/* -------------------------------------------------------------------------
 * 41. fn_01e0e9a2 / tk5_live_tx_alt_09d3c (10_text1_tu00.S:26681)
 * ------------------------------------------------------------------------- */
void fn_01e0e9a2(void *buf, uint32_t len)
{
    if (buf == NULL) {
        return;
    }
    if (len != 0u && g_ram_4240[233] == 0u) {
        fn_01e09d3c(buf, len);
        return;
    }
    fn_01e32b90(buf);
}
void tk5_live_tx_alt_09d3c(void *buf, uint32_t len)
    __attribute__((alias("fn_01e0e9a2")));

#else
typedef int tk5_ppg_hal_drv_host_stub_t;
#endif /* !TK5_HOST_TEST */
