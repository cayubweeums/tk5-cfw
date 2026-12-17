/* Power & battery fuel gauge: stock 12-point LUT, EMA step, directional hysteresis.
 *
 * Verified against stock 1.20 disassembly:
 *   - LUT rodata @ 0x01E38550..0x01E385AF (12 points / 11 segments, 10 mV units)
 *   - Linear interpolation: fn_01e0774a (mv < 330 -> 0, mv > 405 -> 100)
 *   - Directional hysteresis: fn_01e07922 / .L_01e07940
 *   - Scaled 0..9 bar level: fn_01e0779a
 *   - 50/50 VBAT average step: fn_01e077b6
 */
#ifndef TK5_POWER_H
#define TK5_POWER_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define TK5_POWER_LUT_POINTS 12u
#define TK5_POWER_LUT_SEGS   (TK5_POWER_LUT_POINTS - 1u)
#define TK5_POWER_MV_FLOOR   330u /* 3.30 V (in 10 mV units) */
#define TK5_POWER_MV_CEIL    405u /* 4.05 V (mv > 405 -> 100%) */

/* Stock FUN_01e095d6 coarse/fine math (src/power/delay.c). */
#define TK5_POWER_DELAY_TICKS_PER_SEC 1000000u
#define TK5_POWER_DELAY_FINE_MAX      999u

typedef struct {
    int32_t mv;  /* voltage in 10 mV units (330 = 3.30 V) */
    int32_t pct; /* battery percentage (0..100) */
} tk5_fuel_lut_point_t;

typedef struct {
    uint16_t vbat_avg_mv;
    uint8_t  battery_pct;
    uint8_t  is_charging;
    uint8_t  filter_init;
    uint32_t ema_state;
} tk5_power_ctx_t;

/* Stock 12-point battery LUT (0x01E38550..0x01E385AF). */
extern const tk5_fuel_lut_point_t tk5_power_fuel_lut[TK5_POWER_LUT_POINTS];

/* Linear interpolation over the stock 12-point LUT (matches fn_01e0774a). */
uint8_t  tk5_power_pct_from_mv(uint32_t mv_10mv);

/* Pure-integer fixed-point EMA step:
 *   out = prev + (sample - prev) * alpha_num / alpha_den  (symmetric on sign).
 * Avoids soft-float libcalls on freestanding q32s. */
uint32_t tk5_power_ema_step(uint32_t prev, uint32_t sample,
                            uint32_t alpha_num, uint32_t alpha_den);

/* Stock fn_01e077b6 VBAT average step: first sample seeds, else (prev + sample) >> 1. */
uint16_t tk5_power_vbat_avg_step(uint16_t prev_mv, uint16_t sample_mv);

/* Stock .L_01e07940 directional hysteresis predicate:
 *   charging    -> write iff new_pct > stored_pct
 *   discharging -> write iff new_pct < stored_pct */
int      tk5_power_hysteresis_should_write(uint8_t stored_pct,
                                           uint8_t new_pct,
                                           uint8_t is_charging);
uint8_t  tk5_power_hysteresis_step(uint8_t stored_pct,
                                   uint8_t new_pct,
                                   uint8_t is_charging);

/* Stock fn_01e0779a scaled level: pct < 5 ? 0 : (pct - 5) / 10. */
uint8_t  tk5_power_scaled_level(uint8_t pct);

/* Floor/ceil gate before LUT: 0 / 100 / -1 (use LUT). */
int      tk5_power_pct_in_range(uint16_t mv_10mv);

/* Stock fn_01e09590 charge bit extract: (status >> 3) & 1. */
int      tk5_power_charge_from_status(uint8_t status_byte);

/* Stock fn_01e0f01c / fn_01e0f068: word OR / AND-NOT (host-safe). */
uint32_t tk5_power_mask_or(uint32_t word, uint32_t mask);
uint32_t tk5_power_mask_clear(uint32_t word, uint32_t mask);

/* Stock FUN_01e095d6 coarse/fine helpers (no MMIO). */
uint32_t tk5_power_delay_deadline(uint32_t ticks, uint32_t param);
uint32_t tk5_power_delay_coarse_units(uint32_t param_ms);
int      tk5_power_delay_use_os(uint32_t param_ms);

/* Stock FUN_01e44612 u8 quotient loop (no MMIO). */
uint8_t  tk5_power_u8_quot_loop(uint32_t dividend, uint32_t thresh, uint32_t lim);

/* Host-safe FUN_01e07954 compare/select (mode_ge==0 → min, else → max). */
uint8_t  tk5_power_minmax_track_step(uint8_t sample, uint8_t stored,
                                     uint32_t mode_ge);

#if !defined(TK5_HOST_TEST)
/* Stock ABI REPLACE exports (device builds only). */
uint8_t fn_01e0774a(void);          /* sample + LUT */
uint8_t fn_01e075ea(void);          /* g_ram_0b10[1] batt % */
uint8_t tk5_fuel_pct_ram(void);     /* alias of fn_01e075ea */
uint8_t fn_01e0779a(void);          /* scaled bar from g_ram_0b10[1] */
uint8_t tk5_fuel_b10_scaled_div(void); /* alias of fn_01e0779a */
int     fn_01e09590(void);          /* REPLACE: charge bit @0x1A1819 */
int     tk5_charge_flag(void);      /* alias of fn_01e09590 */
void    fn_01e00abc(void);          /* REPLACE: [g_ram_24d0]=[g_ram_5610] */
void    tk5_pwr_word_mirror_00abc(void); /* alias of fn_01e00abc */
void    fn_01e0f01c(uint32_t mask); /* REPLACE: [g_ram_38b0+312] |= mask */
void    fn_01e0f068(uint32_t mask); /* REPLACE: [g_ram_38b0+312] &= ~mask */
uint8_t fn_01e44612(uint32_t dividend, uint32_t thresh, uint32_t lim);
uint8_t tk5_fuel_u8_quot_loop_4612(uint32_t dividend, uint32_t thresh,
                                   uint32_t lim); /* alias of fn_01e44612 */
void    fn_01e41a9a(void); /* REPLACE: word pair @g_ram_161c */
void    fn_01e42710(void); /* REPLACE: [g_ram_16e0]=&fn_01e440fe */
void    fn_01e2cd1e(void); /* REPLACE: [g_ram_21fc]=&fn_01e0109c */
void    tk5_delay_slot_store_cd1e(void); /* alias of fn_01e2cd1e */
void    fn_01e31ba0(void); /* REPLACE: [g_ram_248c+52]=&fn_01e0109c */
void    fn_01e1584c(uint8_t *dst, uint32_t n); /* REPLACE: fill from TRNG */
void    fn_01e2d414(uint32_t *obj, uint32_t *src); /* REPLACE: obj link fill */
void    tk5_obj_half_probe_arm(uint32_t *obj, uint32_t *src); /* alias */
void    fn_01e069b4(uint32_t v); /* REPLACE: cond store @g_ram_3ab0+468 */
void    fn_01e0f898(uint32_t v, uint8_t *dst); /* REPLACE: LE u32 store */
void    tk5_live_store_u32(uint32_t v, uint8_t *dst); /* alias of fn_01e0f898 */
void    fn_01e0f8a8(uint32_t v, uint8_t *dst); /* REPLACE: LE u16 store */
void    tk5_live_store_u16(uint32_t v, uint8_t *dst); /* alias of fn_01e0f8a8 */
uint32_t fn_01e05d82(void); /* REPLACE: LED ready @g_ram_4400+335 */
uint32_t tk5_led_ready_05d82(void); /* alias of fn_01e05d82 */
uint32_t fn_01e09c84(uint32_t cur); /* REPLACE: settime slot bump */
uint32_t tk5_settime_slot_bump(uint32_t cur); /* alias of fn_01e09c84 */
void    fn_01e04d88(void); /* REPLACE: clear g_ram_4a70[33]/[113] */
void    tk5_led_clear_bytes_04d88(void); /* alias of fn_01e04d88 */
void    fn_01e0cbfa(void); /* REPLACE: set g_ram_4a70[33]/[113]=1 */
uint32_t fn_01e03782(void); /* REPLACE: mode probe h[+152]==0x5A02 */
uint32_t tk5_delay_mode_probe_5a02(void); /* alias of fn_01e03782 */
uint32_t fn_01e0387a(void); /* REPLACE: g_ram_3ab0[477] */
uint32_t tk5_adv_call_0387a(void); /* alias of fn_01e0387a */
void    fn_01e158ce(void); /* REPLACE: arm g_ram_7020[48] if [50] */
void    tk5_led_slot7020_arm_158ce(void); /* alias of fn_01e158ce */
void    fn_01e0684c(uint32_t v, uint8_t *dst); /* REPLACE: LE 3-byte store */
void    tk5_meas_call_0684c(uint32_t v, uint8_t *dst); /* alias of fn_01e0684c */
uint32_t fn_01e04396(uint32_t b0, uint32_t b1, uint32_t b2); /* REPLACE: pack u24 */
uint32_t tk5_load_u32(uint32_t b0, uint32_t b1, uint32_t b2); /* stock .set alias */
uint32_t fn_01e11dc8(void); /* REPLACE: half nonzero @g_ram_32e8 */
uint32_t tk5_meas_half_probe_11dc8(void); /* alias of fn_01e11dc8 */
uint32_t fn_01e16690(uint32_t a, uint32_t b, uint32_t c); /* REPLACE: pack3 BE */
uint32_t tk5_algo_pack3_16690(uint32_t a, uint32_t b, uint32_t c); /* alias */
void    fn_01e182dc(void *obj); /* REPLACE: clear algo obj fields */
void    tk5_algo_obj_clear_fields_182dc(void *obj); /* alias of fn_01e182dc */
void    fn_01e24bf8(void *obj, uint32_t v); /* REPLACE: wear obj fields init */
void    tk5_wear_obj_fields_init_24bf8(void *obj, uint32_t v); /* alias */
void    fn_01e3ca18(void); /* REPLACE: store fn_01e033e6 @g_ram_1548 */
void    tk5_algo_slot_cb_3ca18(void); /* alias of fn_01e3ca18 */
void    fn_01e3caf6(void); /* REPLACE: saturate-bump @g_ram_4e6c */
void    tk5_algo_byte_bump_caf6(void); /* alias of fn_01e3caf6 */
void    fn_01e3c904(uint32_t v); /* REPLACE: gated half-add @g_ram_1148 */
void    tk5_algo_table1148_half_pack_emit(uint32_t v); /* stock .set alias */
void    fn_01e2c2ec(void *start, void *node); /* REPLACE: list unlink */
void    tk5_bt_list_unlink_c2ec(void *start, void *node); /* soft-name alias */
uint32_t fn_01e33b9c(void *obj, uint32_t lim); /* REPLACE: span ge lim */
uint32_t tk5_algo_obj_span_ge_33b9c(void *obj, uint32_t lim); /* alias */
void    fn_01e40b34(void *obj, uint32_t bit); /* REPLACE: clear bit @obj+116 */
void    tk5_algo_obj_method_mid(void *obj, uint32_t bit); /* stock .set alias */
void    fn_01e153a0(uint8_t *src, uint8_t *dst, uint32_t n); /* REPLACE: rev byte copy */
void    tk5_history_rev_copy_153a0(uint8_t *src, uint8_t *dst, uint32_t n); /* soft-name alias */
uint32_t fn_01e21bbc(void); /* REPLACE: word[obj+184] via g_ram_3ab0[300] */
uint32_t tk5_wear_obj_word184_load(void); /* soft-name alias */
void    fn_01e05e86(uint32_t *obj); /* REPLACE: fill ±INT_MAX bounds +10 */
void    tk5_adv_fill_bounds10_05e86(uint32_t *obj); /* stock .set alias */
uint32_t fn_01e1024c(const uint8_t *obj); /* REPLACE: LE pack b0|b1<<8|b2<<16|b3<<24 */
uint32_t tk5_history_be_pack_1024c(const uint8_t *obj); /* soft-name alias */
void    fn_01e00cc8(uint16_t value, uint32_t mode, uint32_t index); /* REPLACE: half store @g_ram_38b0 */
void    tk5_boot_half_store_00cc8(uint16_t value, uint32_t mode, uint32_t index); /* soft-name alias */
uint32_t fn_01e15e8c(void); /* REPLACE: nonzero b[obj+228] via g_ram_3ab0[300] */
uint32_t tk5_wear_obj_byte228_probe(void); /* stock .set alias */
void    fn_01e33b00(void *obj, uint32_t v, uint32_t add); /* REPLACE: slot field fill */
void    tk5_algo_slot_fill256(void *obj, uint32_t v, uint32_t add); /* soft-name alias */
uint32_t fn_01e0a33e(uint32_t idx, uint32_t val); /* REPLACE: slot store @g_ram_3cb0 */
uint32_t tk5_settime_slot_store_a33e(uint32_t idx, uint32_t val); /* stock .set alias */
void    fn_01e09204(void); /* REPLACE: fill 20 words from g_ram_253c[+552] */
void    tk5_settime_half_fill_9204(void); /* stock .set alias */
void    fn_01e3a5f8(uint32_t v); /* REPLACE: scale bytes @g_ram_1148 */
void    tk5_algo_half1148_add_c904(uint32_t v); /* stock .set alias of 3a5f8 — NOT 3c904 */
uint32_t fn_01e35576(void); /* REPLACE: return 1 */
void    fn_01e44926(void); /* REPLACE: g_ram_5600[0]=1 */
uint32_t fn_01e068be(uint32_t mask); /* REPLACE: bit-index scan or 0x800 */
uint32_t tk5_meas_bit_scan_68be(uint32_t mask); /* soft-name alias */
uint32_t fn_01e08106(void); /* REPLACE: BPHR evt-a probe */
uint32_t tk5_bphr_evta_probe(void); /* stock .set alias */
void    fn_01e00b8e(void); /* REPLACE: empty rts */
void    fn_01e01d62(void); /* REPLACE: empty rts */
void    fn_01e01d64(void); /* REPLACE: empty rts */
void    fn_01e01d66(void); /* REPLACE: empty rts */
void    fn_01e01d90(void); /* REPLACE: empty rts */
void    fn_01e0362a(void); /* REPLACE: empty rts */
void    fn_01e0c4fe(void); /* REPLACE: empty rts */
void    fn_01e0e4f6(void); /* REPLACE: empty rts */
void    fn_01e11df8(void); /* REPLACE: empty rts */
void    fn_01e11dfa(void); /* REPLACE: empty rts */
void    fn_01e122a4(void); /* REPLACE: empty rts */
void    fn_01e123d2(void); /* REPLACE: empty rts */
void    fn_01e123d4(void); /* REPLACE: empty rts */
void    fn_01e26cc0(void); /* REPLACE: empty rts */
uint32_t fn_01e01d92(void); /* REPLACE: return 0 */
void    fn_01e2f570(void); /* REPLACE: empty rts */
void    fn_01e2f604(void); /* REPLACE: empty rts */
void    fn_01e33922(void); /* REPLACE: empty rts */
void    fn_01e33b7e(void); /* REPLACE: empty rts */
void    fn_01e3cd18(void); /* REPLACE: empty rts */
void    fn_01e40dd4(void); /* REPLACE: empty rts */
void    fn_01e426f6(void); /* REPLACE: empty rts */
uint32_t fn_01e00434(void); /* REPLACE: return 1 */
uint32_t fn_01e00b76(void); /* REPLACE: return 1 */
uint32_t fn_01e00b7a(void); /* REPLACE: return 1 */
uint32_t fn_01e015ba(void); /* REPLACE: return 0 */
uint32_t fn_01e015ca(void); /* REPLACE: return 0 */
uint32_t fn_01e07c58(void); /* REPLACE: return 0 */
uint32_t fn_01e07c5c(void); /* REPLACE: return 0 */
uint32_t fn_01e092dc(void); /* REPLACE: return 0 */
uint32_t fn_01e092e0(void); /* REPLACE: return 0 */
uint32_t fn_01e095d2(void); /* REPLACE: return 9 */
uint32_t fn_01e0cbde(void); /* REPLACE: return 0 */
uint32_t fn_01e0cbe2(void); /* REPLACE: return 0 */
uint32_t fn_01e0e4c0(void); /* REPLACE: return 0 */
uint32_t fn_01e0e4c4(void); /* REPLACE: return 1 */
uint32_t fn_01e12ae0(void); /* REPLACE: return 1 */
uint32_t fn_01e12b4c(void); /* REPLACE: return 1 */
uint32_t fn_01e12fb6(void); /* REPLACE: return 0 */
uint32_t fn_01e21f7e(void); /* REPLACE: return 0 */
uint32_t fn_01e2f532(void); /* REPLACE: return 0 */
uint32_t fn_01e2f536(void); /* REPLACE: return 0 */
uint32_t fn_01e2f53a(void); /* REPLACE: return 0 */
uint32_t fn_01e2f5f8(void); /* REPLACE: return 0 */
uint32_t fn_01e2f5fc(void); /* REPLACE: return 0 */
uint32_t fn_01e2f600(void); /* REPLACE: return 0 */
uint32_t fn_01e2f606(void); /* REPLACE: return 0 */
uint32_t fn_01e2f60a(void); /* REPLACE: return 0 */
uint32_t fn_01e2f60e(void); /* REPLACE: return 0 */
uint32_t fn_01e2f612(void); /* REPLACE: return 0 */
uint32_t fn_01e2f616(void); /* REPLACE: return 0 */
uint32_t fn_01e2f61a(void); /* REPLACE: return 0 */
uint32_t fn_01e2f61e(void); /* REPLACE: return 0 */
uint32_t fn_01e2f622(void); /* REPLACE: return 0 */
uint32_t fn_01e2f626(void); /* REPLACE: return 0 */
uint32_t fn_01e2f62a(void); /* REPLACE: return 0 */
uint32_t fn_01e2f62e(void); /* REPLACE: return 0 */
uint32_t fn_01e2f632(void); /* REPLACE: return 0 */
uint32_t fn_01e2f636(void); /* REPLACE: return 0 */
uint32_t fn_01e2f63a(void); /* REPLACE: return 0 */
uint32_t fn_01e2f63e(void); /* REPLACE: return 0 */
uint32_t fn_01e32d5a(void); /* REPLACE: return 0 */
uint32_t fn_01e3426e(void); /* REPLACE: return 0 */
uint32_t fn_01e3531c(void); /* REPLACE: return 0 */
uint32_t fn_01e3ccf6(void); /* REPLACE: return 0 */
uint32_t fn_01e3ccfa(void); /* REPLACE: return 0 */
uint32_t fn_01e3ccfe(void); /* REPLACE: return 0 */
uint32_t fn_01e3cd1a(void); /* REPLACE: return 0 */
uint32_t fn_01e3cd1e(void); /* REPLACE: return 0 */
uint32_t fn_01e3cd2c(void); /* REPLACE: return 0 */
uint32_t fn_01e42c90(void); /* REPLACE: return 0 */
uint32_t fn_01e00d30(void); /* REPLACE: return g_ram_3ea0[54] */
uint32_t fn_01e2f40e(void); /* REPLACE: return h[g_ram_10cc] */
uint32_t fn_01e410ba(void); /* REPLACE: return h[g_ram_1608] */
uint32_t fn_01e42706(void); /* REPLACE: return [g_ram_16dc] */
uint32_t fn_01e41ab2(void); /* REPLACE: return h[g_ram_161c+66] */
uint32_t fn_01e41abe(void); /* REPLACE: return g_ram_161c[64] */
uint32_t fn_01e2a7dc(void); /* REPLACE: return 2143289344 */
uint32_t fn_01e34540(void); /* REPLACE: return 131072 */
uint32_t fn_01e0c4ee(void); /* REPLACE: return g_ram_0b10[1] */
uint32_t fn_01e0a56e(void); /* REPLACE: return [g_ram_3ab0+4] */
uint32_t fn_01e015ce(void); /* REPLACE: return g_ram_3ab0[80] */
uint32_t fn_01e185b8(void); /* REPLACE: return g_ram_3ab0[192] */
uint32_t fn_01e092b8(void); /* REPLACE: return g_ram_3ab0[248] */
uint32_t fn_01e13e62(void); /* REPLACE: return g_ram_4400[258] */
uint32_t fn_01e02f82(void); /* REPLACE: return g_ram_38b0[136] */
uint32_t fn_01e13e56(void); /* REPLACE: return g_ram_4400[259] */
uint32_t fn_01e0443a(void); /* REPLACE: return g_ram_4240[273] */
uint32_t fn_01e069a8(void); /* REPLACE: return g_ram_3ab0[468] */
uint32_t fn_01e092e4(void); /* REPLACE: return g_ram_3ab0[476] */
uint32_t fn_01e0f536(void); /* REPLACE: return g_ram_4240[292] */
uint32_t fn_01e3c94e(void); /* REPLACE: return signed h[g_ram_1148+10] */
uint32_t fn_01e0383a(void); /* REPLACE: return &g_ram_2534 */
uint32_t fn_01e0a332(void); /* REPLACE: return g_ram_38b0[304] */
uint32_t fn_01e0a562(void); /* REPLACE: return h[g_ram_38b0+80] */
uint32_t fn_01e0e4b4(void); /* REPLACE: return [g_ram_29d8+248] */
uint32_t fn_01e0ed6e(void); /* REPLACE: return g_ram_32cc[0] */
uint32_t fn_01e01994(uint32_t v); /* REPLACE: bswap16 low half */
void fn_01e043a6(uint32_t v, uint8_t *dst); /* REPLACE: LE u24 store */
void fn_01e043b2(uint32_t v, uint8_t *dst); /* REPLACE: LE u32 store */
uint32_t fn_01e06c1a(void); /* REPLACE: 1 & ~g_ram_38b0[172] */
uint32_t fn_01e09b7a(uint32_t *obj); /* REPLACE: obj[2]-obj[1] */
void fn_01e09a12(uint32_t bits); /* REPLACE: OR into h[g_ram_38b0+72] */
void fn_01e09a24(uint32_t bits); /* REPLACE: AND-NOT into h[g_ram_38b0+72] */
void fn_01e0c574(void); /* REPLACE: clear g_ram_38b0[22] */
void fn_01e137c8(void); /* REPLACE: clear g_ram_7020[52] */
uint32_t fn_01e02d9a(void); /* REPLACE: clear [g_ram_38b0+104]; return 1 */
void fn_01e00518(uint32_t v); /* REPLACE: store byte g_ram_3344[0] */
uint32_t fn_01e01516(uint32_t unused, uint32_t v); /* REPLACE: [g_ram_3ea0+80]=r1; return 0 */
uint32_t fn_01e015a2(uint32_t unused, uint32_t v); /* REPLACE: [g_ram_3ea0+76]=r1; return 0 */
uint32_t fn_01e015ae(uint32_t unused, uint32_t v); /* REPLACE: [g_ram_3ea0+72]=r1; return 0 */
uint32_t fn_01e015be(uint32_t unused, uint32_t v); /* REPLACE: [g_ram_2530]=r1; return 0 */
void fn_01e3cd22(uint32_t v); /* REPLACE: [g_ram_4e74]=r0 */
uint32_t fn_01e00b7e(void); /* REPLACE: return g_ram_24d4[0]==0 */
uint32_t fn_01e036d8(void); /* REPLACE: return g_ram_38b0[7]==0 */
void fn_01e042be(void); /* REPLACE: clear g_ram_4548 fields */
void tk5_crc_obj_clear_05700(void); /* alias of fn_01e042be */
uint32_t fn_01e1271e(uint32_t v); /* REPLACE: (uint16_t)(v-1)<127 */
uint32_t fn_01e028f6(void); /* REPLACE: [g_ram_3ea0+412]==33 */
uint32_t fn_01e0e2bc(void); /* REPLACE: [g_ram_29d8+236]==1 */
void fn_01e0c5a0(uint32_t cmd, uint32_t bits); /* REPLACE: if cmd==24 store bit */
uint32_t fn_01e32676(void); /* REPLACE: [g_ram_0a74]*10 */
void fn_01e42c7e(void); /* REPLACE: [g_ram_520c+8]=&g_ram_0b6c */
void fn_01e2f438(void); /* REPLACE: clear g_ram_1fc0[533] */
void fn_01e0cbea(uint32_t *obj, uint32_t v); /* REPLACE: init obj if v!=0 */
uint32_t fn_01e02cf4(uint32_t unused, uint32_t mode, uint32_t addend); /* REPLACE: accum store */
void fn_01e13d60(void); /* REPLACE: [g_ram_3ab0+12]=&fn_01e12304 */
void fn_01e13d70(void); /* REPLACE: [g_ram_3ab0+8]=&fn_01e1235e */
void fn_01e2f984(uint32_t v); /* REPLACE: b[[g_ram_1104]+320]=r0 */
uint32_t fn_01e157ac(uint8_t *base, uint32_t off); /* REPLACE: LE u16 pack */
void fn_01e137a8(void); /* REPLACE: install cbs into g_ram_7350 */
uint32_t fn_01e12e78(void); /* REPLACE: bit5 of P11_SYS_1F53 */
void fn_01e1302e(void); /* REPLACE: OR bit6 P11_SYS_1F08 */
void fn_01e1303c(void); /* REPLACE: clear bit4 P11_SYS_1F08 */
void fn_01e130f2(void); /* REPLACE: store 28,0 to P11_SYS_1F08 */
void fn_01e1378e(void); /* REPLACE: clear P33_REG_17C8 */
void fn_01e1379a(void); /* REPLACE: clear bit3 P33_REG_1812 */
uint32_t fn_01e1753e(uint32_t *obj); /* REPLACE: obj[2]-obj[1] */
uint32_t fn_01e1bddc(uint32_t *obj); /* REPLACE: obj[2]-obj[1] */
uint32_t fn_01e1dac6(void); /* REPLACE: clear g_ram_46f0 fields; return 0 */
uint32_t fn_01e26e9e(void); /* REPLACE: clear [g_ram_3ab0+336]; return 0 */
uint32_t fn_01e2703a(uint32_t v); /* REPLACE: clear sign bit */
uint32_t fn_01e2a97a(uint32_t a, uint32_t b); /* REPLACE: insert sign bit */
uint32_t fn_01e2a982(uint32_t v); /* REPLACE: abs */
void fn_01e2a98a(uint32_t v); /* REPLACE: store via *g_ram_0c90 */
void tk5_fatfs_c90_store_a98a(uint32_t v); /* alias of fn_01e2a98a */
uint32_t fn_01e2bfc4(uint8_t *base, uint32_t off); /* REPLACE: LE u16 pack */
void fn_01e2c5b6(uint8_t *obj, uint32_t v); /* REPLACE: BE store u32 @+12 */
void fn_01e2c5c6(void *base, uint32_t off, uint32_t v); /* REPLACE: LE u16 store */
void tk5_fatfs_half_fill_c5c6(void *pkt, uint32_t n, uint32_t arg); /* alias */
void fn_01e2c738(uint16_t *p); /* REPLACE: store half 16 */
uint32_t fn_01e2cab4(void); /* REPLACE: 1 & ~g_ram_10c0[0] */
void fn_01e2cae2(void); /* REPLACE: clear low3 g_ram_23b4[181] */
void tk5_fatfs_flag_and_cae2(void); /* alias of fn_01e2cae2 */
void fn_01e2cfb2(void *base, uint32_t off, uint32_t v); /* REPLACE: LE u16 twin */
uint32_t fn_01e2e4e0(void); /* REPLACE: OR bit8 g_ram_2220+274; return 0 */
uint32_t fn_01e2e4f6(void); /* REPLACE: clear bit8 g_ram_2220+274; return 0 */
void fn_01e2e9aa(void *obj, void *buf); /* REPLACE: reverse-copy 16B */
void tk5_fatfs_obj_pack_e9aa(void *obj, void *buf); /* alias */
void fn_01e2e9bc(void *obj, void *buf); /* REPLACE: reverse-copy 6B */
void tk5_fatfs_obj_pack_e9bc(void *obj, void *buf); /* alias */
uint32_t fn_01e2e9ce(uint32_t arg); /* REPLACE: return !arg */
void fn_01e2ea54(void *obj, void *buf); /* REPLACE: reverse-copy 6B twin */
void fn_01e2eb08(void *obj, void *buf); /* REPLACE: reverse-copy 7B */
void fn_01e2ec28(void *obj, void *buf); /* REPLACE: reverse-copy 8B */
void fn_01e2f4be(void *obj, void *buf); /* REPLACE: reverse-copy 3B */
uint32_t fn_01e2f4d0(uint8_t *base, uint32_t off); /* REPLACE: BE u16 pack */
uint32_t fn_01e2f6cc(void); /* REPLACE: probe *g_ram_246c[0]==255 */
void fn_01e2f874(int32_t idx); /* REPLACE: store 255 via g_ram_246c[idx] */
uint32_t fn_01e0437e(const uint8_t *p); /* REPLACE: LE u32 load */
uint32_t tk5_store_u24(const uint8_t *p); /* alias (misnamed stock .set) */
uint32_t fn_01e2ca9c(uint8_t *base, uint32_t off); /* REPLACE: LE u32 pack */
uint32_t fn_01e2eaf0(uint8_t *base, uint32_t off); /* REPLACE: BE u32 pack */
void fn_01e2fafc(uint32_t v); /* REPLACE: bit14 RMW via *g_ram_1104+314 */
void tk5_fatfs_head1104_half_rmw(uint32_t v); /* alias */
void fn_01e2fb18(uint32_t v); /* REPLACE: bits8-11 RMW via *g_ram_1104+314 */
uint32_t fn_01e2c8dc(uint32_t v); /* REPLACE: clamp [23,517] → g_ram_10cc */
void tk5_settime_half_clamp_store_c8dc(uint32_t v); /* alias */
uint32_t fn_01e2e68a(void); /* REPLACE: bit18 of g_ram_10d0[+17] LE word */
void fn_01e2f992(uint32_t v); /* REPLACE: RMW *g_ram_1104[+314] low byte */
void fn_01e3e840(void *obj); /* REPLACE: scale half1148 into *[obj]+292 */
void tk5_algo_obj_scale_e840(void *obj); /* alias */
void fn_01e10228(void); /* REPLACE: clear g_ram_4240 fields */
void fn_01e0a640(uint8_t *dst, uint32_t b0, uint32_t w, uint32_t h); /* REPLACE: pack 8B */
void fn_01e2cce4(uint32_t v, uint32_t sel); /* REPLACE: store into g_ram_2208 slot */
uint32_t fn_01e444b8(uint32_t thresh); /* REPLACE: fuel LUT band → g_ram_5604 */
uint32_t fn_01e0c84c(void); /* REPLACE: measure gate */
uint32_t tk5_meas_gate(void); /* alias */
uint32_t fn_01e0eab6(void); /* REPLACE: g_ram_38b0[452] ? 3 : 0 */
uint32_t fn_01e44126(uint32_t unused, uint32_t mode, uint32_t val); /* REPLACE: 3ab0[+124] */
uint32_t fn_01e2c208(void); /* REPLACE: scan *g_ram_2350+96 */
int32_t fn_01e01020(uint32_t key); /* REPLACE: match g_ram_38ea */
void fn_01e02e9c(uint32_t unused, uint32_t mode, uint8_t *obj); /* REPLACE: arm 38b0[136] */
void fn_01e2cf44(uint32_t **head, uint32_t *node); /* REPLACE: list prepend */
void fn_01e2ceac(uint32_t *node); /* REPLACE: prepend onto *g_ram_21f4 */
uint32_t fn_01e2bfd2(uint32_t *stk); /* REPLACE: fatfs half_probe */
void *tk5_fatfs_half_probe(void *stk); /* alias */
uint32_t fn_01e2bfee(uint32_t *stk); /* REPLACE: fatfs half_open */
void *tk5_fatfs_half_open(void *stk); /* alias */
uint32_t fn_01e2b06c(uint32_t a, uint32_t b); /* REPLACE: softfloat NaN flags OR */
uint32_t fn_01e03126(uint16_t *out_half); /* REPLACE: probe *g_ram_3ea0[+44] */
void *tk5_fuel_byte9_store_03126(uint16_t *out_half); /* alias */
uint32_t fn_01e03148(uint16_t *out_half); /* REPLACE: sibling store b[+8] */
uint32_t fn_01e3a614(uint32_t v); /* REPLACE: clamp half @g_ram_1148 */
void fn_01e13e8a(uint32_t key); /* REPLACE: claim slot in g_ram_4640 */
uint32_t fn_01e0209e(void); /* REPLACE: fuel slot thresh gt */
void *tk5_fuel_slot_thresh_gt(void); /* alias */
uint32_t fn_01e300ec(uint32_t mode); /* REPLACE: fatfs flag compare */
uint32_t fn_01e43faa(uint32_t unused, uint32_t mode, uint32_t val); /* REPLACE: 3ab0[+108] */
uint32_t fn_01e327ac(void); /* REPLACE: empty-list probe @3cb0+172 */
uint32_t fn_01e34d48(uint32_t *obj, uint32_t val, uint32_t mode); /* REPLACE: vfs cursor */
uint32_t fn_01e34e12(uint32_t *obj, uint8_t *out); /* REPLACE: vfs field copy */
void fn_01e3ceee(uint8_t *obj); /* REPLACE: clear b[obj+620] */
void fn_01e2faea(uint32_t lo, uint32_t hi); /* REPLACE: head1104 byte pair */
void tk5_fatfs_head1104_byte_pair_faea(uint32_t lo, uint32_t hi); /* alias */
void fn_01e3cb7a(void); /* REPLACE: g_ram_1564[+8/+12]=12 */
void fn_01e426f8(void); /* REPLACE: clear bit1 @g_ram_16dc */
void fn_01e2fad6(uint32_t v); /* REPLACE: head1104 clear byte pair */
void tk5_fatfs_head1104_byte_clear_fad6(uint32_t v); /* alias */
uint32_t fn_01e34d6a(uint32_t *obj); /* REPLACE: vfs load inner+12 */
uint32_t fn_01e34d78(uint32_t *obj); /* REPLACE: vfs load inner+0 */
uint32_t fn_01e3fd84(uint32_t *obj); /* REPLACE: claim word@+116 */
void fn_01e2fb60(void); /* REPLACE: install &fn_01e00c8c @*1104+408 */
void fn_01e00304(uint16_t *tbl, uint32_t v); /* REPLACE: halfword ring store */
uint32_t fn_01e32ca8(const uint8_t *p); /* REPLACE: magic HDLE/IDLE pack */
uint32_t tk5_boot_magic_hdle_32ca8(const uint8_t *p); /* alias */
void fn_01e2c590(uint8_t *base, uint32_t off, uint32_t v); /* REPLACE: LE u32 store */
void tk5_fatfs_pkt_tail_fbce(uint8_t *base, uint32_t off, uint32_t v); /* alias */
void fn_01e11dfc(uint8_t *base, int32_t bit); /* REPLACE: clear bit in half bank */
void fn_01e2c8fc(uint32_t v); /* REPLACE: RMW bit18 @g_ram_10d0[+17] */
uint32_t fn_01e3ab24(uint32_t thresh); /* REPLACE: scan g_ram_1148[+20..] */
uint32_t fn_01e3fd54(uint32_t key); /* REPLACE: algo list find-by-half */
uint32_t tk5_algo_list_find_by_half(uint32_t key); /* alias */
void fn_01e2c5d6(uint32_t key); /* REPLACE: clear matching slots @*g_ram_2350 */
uint32_t fn_01e426aa(uint32_t key); /* REPLACE: probe g_ram_536d slot */
int32_t fn_01e00c9a(uint32_t arg); /* REPLACE: half probe @g_ram_38b0 */
void *fn_01e3d2c0(void *obj, int32_t v); /* REPLACE: clamp store obj+471 */
void *tk5_algo_obj_clamp_store_d2c0(void *obj, int32_t v); /* alias */
void fn_01e17ea4(uint32_t ts); /* REPLACE: clear bit in g_ram_3ab0 sleep bank */
uint32_t fn_01e21f82(uint32_t ts); /* REPLACE: spo2/sleep window gate @g_ram_3cb0 */
void fn_01e2a9d2(uint8_t *dst, const uint8_t *src, uint32_t n); /* REPLACE: strncpy+zeropad */
void tk5_fatfs_strncpy_zeropad(uint8_t *dst, const uint8_t *src, uint32_t n); /* alias */
int32_t fn_01e34eee(uint8_t **pp); /* REPLACE: parse decimal digits */
int32_t tk5_algo_parse_digits(uint8_t **pp); /* alias */
void fn_01e32314(void *node, void *sentinel); /* REPLACE: sorted list insert key24 */
void tk5_settime_list_insert_key24(void *node, void *sentinel); /* alias */
uint32_t fn_01e21f10(uint32_t ts); /* REPLACE: hour-window gate @g_ram_0ad5/3ab0 */
uint32_t fn_01e147ee(const uint8_t *obj, uint32_t flags); /* REPLACE: BLE glue status code */
uint32_t fn_01e04474(const uint8_t *buf, uint32_t len, const uint32_t *seed_ptr); /* REPLACE: CRC32 */
uint32_t tk5_fatfs_crc32(const uint8_t *buf, uint32_t len, const uint32_t *seed_ptr); /* alias */
uint32_t fn_01e240d0(void *table, int32_t idx_in); /* REPLACE: wear table index clamp/%25 */
uint32_t tk5_wear_table_index_40d0(void *table, int32_t idx_in); /* alias */
uint32_t fn_01e079f0(uint32_t year, uint32_t month, uint32_t day); /* REPLACE: weekday 1..7 */
void fn_01e01e18(uint32_t seed, uint8_t *buf, uint32_t len, uint32_t flag); /* REPLACE: XOR stream */
void fn_01e3402e(uint8_t *base, uint32_t size); /* REPLACE: userlog obj arena align/init */
void tk5_userlog_obj_arena_init_402e(uint8_t *base, uint32_t size); /* alias */
uint32_t fn_01e09cf6(void); /* REPLACE: g_ram_3cb0[+48]==[+52] */
uint32_t tk5_settime_rom_copy12(void); /* alias */
void fn_01e2c940(uint32_t key4, uint32_t half, uint32_t mode); /* REPLACE: FatFS slot half-table */
int32_t fn_01e09b0c(uint32_t *obj, int32_t sample, uint8_t *flag); /* REPLACE: PPG window minmax */
void fn_01e3e2ea(uint32_t *obj, uint32_t a, uint32_t b); /* REPLACE: store pair @+480/+484 */
void fn_01e427f0(uint8_t *obj); /* REPLACE: delay/crypto 16B nibble shuffle */
void tk5_delay_obj_nibble_shuffle_27f0(uint8_t *obj); /* alias */
void fn_01e01040(uint32_t key, uint32_t val); /* REPLACE: store byte via 01020 */
void fn_01e09bb0(uint32_t *obj, uint32_t val); /* REPLACE: ring push word */
void fn_01e09b90(uint32_t *obj, uint32_t *out); /* REPLACE: ring pop word */
void fn_01e1be04(uint32_t *obj, uint32_t val); /* REPLACE: ring push word */
void fn_01e1bde4(uint32_t *obj, uint32_t *out); /* REPLACE: ring pop word */
void fn_01e26d18(uint32_t *obj, uint32_t val); /* REPLACE: ring push half */
void fn_01e17546(uint32_t *obj, uint16_t *out); /* REPLACE: ring pop half */
uint32_t fn_01e09c90(void); /* REPLACE: settime slot ring gate */
uint32_t tk5_settime_slot_ring_gate(void); /* alias */
void fn_01e42ea0(uint32_t key, uint8_t *buf, uint32_t len, uint32_t off, uint32_t chunk); /* REPLACE: XOR chunk xfer */
void fn_01e1be24(uint32_t *obj, const uint32_t *triple); /* REPLACE: ring drain3+push3 */
void fn_01e300aa(uint8_t *xor_src, void *obj_b, void *obj_a, uint32_t tail_b,
                 uint32_t mid_b, uint8_t *dst); /* REPLACE: 16B XOR pad via 2eb08 */
void fn_01e26d3a(uint32_t *obj, const int16_t *triple); /* REPLACE: ring half drain3+push3 */
void fn_01e146e2(uint32_t *obj); /* REPLACE: obj header parse via 2bfc4 */
uint32_t fn_01e148f6(uint32_t *obj, uint32_t key); /* REPLACE: walk headers via 146e2 */
uint32_t fn_01e09b82(uint32_t *obj); /* REPLACE: ring free slots via 09b7a */
void fn_01e080a0(void); /* REPLACE: arm g_ram_3ab0[468]=1 if empty */
void fn_01e080b0(void); /* REPLACE: twin of 080a0 */
uint32_t fn_01e0959e(void); /* REPLACE: 0443a && !charge */
uint32_t fn_01e14834(uint32_t key); /* REPLACE: range find via 2d414/2bfd2/2bfee */
uint32_t fn_01e2c00e(uint32_t key); /* REPLACE: half-key find via 2bfd2/2bfee */
uint32_t fn_01e3100a(uint32_t key); /* REPLACE: nibble high via 2c00e */
uint32_t fn_01e31b56(uint32_t key); /* REPLACE: node+120 via 2c00e */
uint32_t tk5_algo_call_2c00e(uint32_t key); /* alias */
uint32_t fn_01e30fe8(uint32_t key); /* REPLACE: byte[+81] via 2c00e */
uint32_t fn_01e31024(uint32_t key); /* REPLACE: word[+92] via 2c00e */
uint32_t fn_01e2ec3a(uint32_t key); /* REPLACE: class byte via 2c00e */
uint32_t fn_01e2c73e(void); /* REPLACE: slot-scan then 2c00e live? */
uint32_t fn_01e31bfa(uint32_t key); /* REPLACE: bitfield via 31b56 */
uint32_t fn_01e014cc(uint32_t key); /* REPLACE: g_ram_38b0[01020+3] */
uint32_t fn_01e2c6f6(void); /* REPLACE: slot-scan flag via 2c00e */
uint32_t fn_01e03924(uint32_t days, uint16_t *out); /* REPLACE: days→Y/M/D */
uint32_t fn_01e03a9e(const uint16_t *ymd); /* REPLACE: Y/M/D→days */
void fn_01e079d8(uint16_t *ymd, uint32_t delta); /* REPLACE: add days via 03a9e/03924 */
void fn_01e41a22(void); /* REPLACE: clear node+328/+332 via 3fd54 */
void fn_01e07a3c(uint16_t *ymd, uint32_t mask); /* REPLACE: next-day via 079f0/079d8 */
void fn_01e41a3e(uint32_t ctx); /* REPLACE: install cb via 3fd54 */
void fn_01e44290(void); /* REPLACE: clear +140 then 41a22 */
void fn_01e442a0(uint32_t a, uint32_t b); /* REPLACE: store then 41a3e */
uint32_t fn_01e09d0a(void); /* REPLACE: alias → 09cf6 */
uint32_t fn_01e0c4ea(void); /* REPLACE: call → 07678 */
void fn_01e2d420(uint32_t *obj); /* REPLACE: 2d414(obj, g_ram_1fc0) */
void fn_01e2c2fe(void *node); /* REPLACE: 2c2ec(g_ram_10c8, node) */
void fn_01e2f0e4(void *node); /* REPLACE: 2c2ec(g_ram_1fc4, node) */
void fn_01e3d304(void); /* REPLACE: clamp store via 3d2c0 if obj[+620] */
void fn_01e3aa5a(uint32_t v); /* REPLACE: g_ram_1148[3]=v then 3d304 */
void fn_01e091c4(uint32_t a, uint32_t b, uint32_t c, uint32_t d); /* REPLACE: PPG LE3 packs via 0684c */
void fn_01e0ed06(uint32_t bit); /* REPLACE: RMW bit4 @g_ram_29d8+56 */
uint32_t fn_01e0a578(uint32_t mask); /* REPLACE: clear bits @g_ram_38b0+70 */
uint32_t tk5_pwr_delay4096_decl(uint32_t mask); /* alias of fn_01e0a578 */
uint32_t fn_01e00438(void *obj); /* REPLACE: mean of 16 halfs @obj+2 */
void fn_01e182ec(void *obj); /* REPLACE: algo buf reset */
void tk5_algo_buf_reset(void *obj); /* alias of fn_01e182ec */
void fn_01e18318(void); /* REPLACE: clear+reset via 182dc/182ec */
uint32_t fn_01e03c42(uint32_t year, uint32_t month); /* REPLACE: leap-adj day xor */
uint32_t fn_01e03c38(uint32_t year, uint32_t month); /* REPLACE: month days via 03c42 */
uint32_t tk5_month_days(uint32_t year, uint32_t month); /* alias of fn_01e03c38 */
void fn_01e2cad0(void **head, void *node); /* REPLACE: empty-list init */
void fn_01e2cac4(void **head, void *node); /* REPLACE: find-or-init via 2cad0 */
uint64_t fn_01e2b926(uint32_t a, uint32_t b, uint32_t c, uint32_t d); /* REPLACE: __muldi3 dual-out r0:r1 */
uint64_t tk5_fatfs_cross_mul_pack(uint32_t a, uint32_t b, uint32_t c, uint32_t d); /* alias */
void fn_01e2cad8(void *node); /* REPLACE: 2cac4(g_ram_1fc4, node) */
void fn_01e2cd08(void); /* REPLACE: install 0109c cb then 2cac4 */
uint32_t fn_01e21bce(void); /* REPLACE: return 0 (tip-only inbound) */
uint32_t fn_01e33bae(void); /* REPLACE: return 0 (tip-only inbound) */
void fn_01e2fb36(void *node); /* REPLACE: 2cac4(*g_ram_1104+396, node) */
void fn_01e2fb48(void); /* REPLACE: install 00be6 cb then 2fb36 */
uint32_t fn_01e2bd84(uint32_t d); /* REPLACE: float60 prep clz/mantissa */
uint32_t tk5_algo_f60_prep(uint32_t d); /* alias of fn_01e2bd84 */
uint32_t fn_01e0cbd2(void); /* REPLACE: tipcall 32676 then 2bd84 */
uint32_t fn_01e2b602(uint32_t d); /* REPLACE: signed i32→IEEE float pack */
int32_t fn_01e2aff2(uint32_t a, uint32_t b); /* REPLACE: IEEE cmp (NaN→+1) */
int32_t fn_01e2b032(uint32_t a, uint32_t b); /* REPLACE: IEEE cmp (NaN→−1) */
int32_t tk5_fatfs_ieee_cmp(uint32_t a, uint32_t b); /* alias of fn_01e2b032 */
int32_t fn_01e2b08c(uint32_t a, uint32_t b); /* alias trampoline → 2aff2 */
int32_t fn_01e2b08e(uint32_t a, uint32_t b); /* alias trampoline → 2aff2 */
int32_t fn_01e2b090(uint32_t a, uint32_t b); /* alias trampoline → 2aff2 */
int32_t fn_01e2b092(uint32_t a, uint32_t b); /* alias trampoline → 2b032 */
uint32_t fn_01e03c56(const uint8_t *dt); /* REPLACE: civil→epoch via 03c38 */
uint32_t tk5_settime_day_jump(const uint8_t *dt); /* alias of fn_01e03c56 */
uint32_t fn_01e2bd22(uint32_t f); /* REPLACE: IEEE→u32 trunc */
int32_t fn_01e2b57c(uint32_t f); /* REPLACE: IEEE→i32 trunc */
uint32_t fn_01e2a99e(void); /* REPLACE: LCG seed update via 64×64 */
void fn_01e1f2ba(uint32_t *slot); /* REPLACE: IEEE clamp via 2b092/2b08e */
uint32_t fn_01e2ad04(uint32_t lo); /* REPLACE: clz(lo)|32 */
uint32_t fn_01e2acfc(uint32_t lo, uint32_t hi); /* REPLACE: 64-bit clz */
uint32_t tk5_fatfs_clz32(uint32_t lo, uint32_t hi); /* alias of 2acfc */
int32_t fn_01e27166(uint32_t f); /* REPLACE: IEEE→i32 round-near */
int32_t fn_01e05ae4(void); /* REPLACE: trampoline → 27166(*g_ram_253c+644) */
int32_t fn_01e2ae9c(uint32_t a_lo, uint32_t a_hi, uint32_t b_lo, uint32_t b_hi); /* REPLACE: IEEE64 cmp NaN→+1 */
int32_t fn_01e2afea(uint32_t a_lo, uint32_t a_hi, uint32_t b_lo, uint32_t b_hi); /* alias → 2ae9c */
int32_t fn_01e2afec(uint32_t a_lo, uint32_t a_hi, uint32_t b_lo, uint32_t b_hi); /* alias → 2ae9c */
int32_t fn_01e2afee(uint32_t a_lo, uint32_t a_hi, uint32_t b_lo, uint32_t b_hi); /* alias → 2ae9c */
int32_t fn_01e2af24(uint32_t a_lo, uint32_t a_hi, uint32_t b_lo, uint32_t b_hi); /* REPLACE: IEEE64 cmp NaN→−1 */
int32_t fn_01e2aff0(uint32_t a_lo, uint32_t a_hi, uint32_t b_lo, uint32_t b_hi); /* alias → 2af24 */
uint32_t fn_01e03d44(uint8_t *out, uint32_t ts); /* REPLACE: epoch→civil 8B window */
void fn_01e03e54(uint8_t *out); /* REPLACE: rtc buf→03d44 via asm 03cf6 */
uint32_t fn_01e2b95c(uint32_t a, uint32_t b); /* REPLACE: IEEE float32 mul */
uint32_t fn_01e2ba9a(uint32_t v); /* REPLACE: softfloat mul epilogue return */
uint32_t tk5_algo_f60_op_7226(uint32_t a, uint32_t b); /* alias of 2b95c */
uint32_t fn_01e2afae(uint32_t a_lo, uint32_t a_hi, uint32_t b_lo, uint32_t b_hi); /* REPLACE: IEEE64 either-NaN */
uint32_t fn_01e04076(void); /* REPLACE: rtc epoch → g_ram_38b0+268 */
uint32_t fn_01e04088(void); /* REPLACE: load g_ram_38b0+268 (dissolves goto from 04076) */
void fn_01e0c47c(void); /* REPLACE: 10-min charge pulse via 04076/09590 */
uint32_t fn_01e0d53a(void); /* REPLACE: rtc − [g_ram_4400+320] */
uint32_t fn_01e0e2d0(uint32_t hour, uint32_t mode); /* REPLACE: hour-window stamp via 04076 */
uint32_t fn_01e17c16(void); /* REPLACE: return 0 (pair with 17c04) */
uint32_t fn_01e17c04(void); /* REPLACE: indirect fn @g_ram_3ab0[+184]+208 */
uint32_t fn_01e1821c(void); /* REPLACE: return 0 (pair with 1820a) */
uint32_t fn_01e1820a(void); /* REPLACE: indirect fn @g_ram_3ab0[+184]+204 */
uint32_t fn_01e182d8(void); /* REPLACE: return 0 (pair with 182c6) */
uint32_t fn_01e182c6(void); /* REPLACE: indirect fn @g_ram_3ab0[+184]+200 */
uint32_t fn_01e2ad0c(uint32_t a, uint32_t b); /* REPLACE: IEEE float32 add */
uint32_t fn_01e2baa6(uint32_t a, uint32_t b); /* REPLACE: float32 sub via 2ad0c */
uint32_t fn_01e2ae64(uint32_t a, uint32_t b); /* REPLACE stub: mid-entry folded */
uint32_t fn_01e2ae6c(uint32_t a, uint32_t b); /* REPLACE stub: mid-entry folded */
uint32_t fn_01e164e6(uint32_t seed, uint32_t *vals, uint32_t n); /* REPLACE: walk sub+abs+cmp */
void fn_01e07650(uint32_t a, uint32_t b, uint32_t *slot); /* REPLACE: EMA blend a*b+(1-b)*slot */
uint32_t fn_01e26f3e(uint32_t f); /* REPLACE: OEM float trunc/round twin */
uint32_t fn_01e2a750(uint32_t f); /* REPLACE: libgcc float trunc/round twin */
uint32_t fn_01e178dc(uint32_t *obj, uint32_t *a, uint32_t *b, uint32_t v); /* REPLACE: mul/add slot walk */
uint32_t fn_01e17566(uint32_t *obj, uint32_t *a, uint32_t *b, uint32_t v); /* REPLACE: twin mul/add walk */
uint32_t fn_01e297e0(uint32_t x, uint32_t y, uint32_t mode); /* REPLACE: softfloat poly mul/add/sub */
uint32_t fn_01e29154(uint32_t x, uint32_t y); /* REPLACE: softfloat poly twin of 297e0 */
void fn_01e23f70(uint32_t *obj, uint8_t *opt, uint32_t v); /* REPLACE: IMU sleep SpO2 float walk */
uint32_t fn_01e2a7e4(uint32_t f, int32_t scale); /* REPLACE: libgcc float scale/ldexp */
uint32_t fn_01e2a856(uint32_t exp, uint32_t f); /* REPLACE: mid-entry stub (cluster) */
uint32_t fn_01e2a866(int32_t exp, uint32_t f, int32_t scale); /* REPLACE: mid-entry stub */
uint32_t fn_01e2a87c(int32_t exp, uint32_t f); /* REPLACE: mid-entry stub */
void fn_01e0b0c4(uint32_t key, uint32_t val); /* REPLACE: PPG measure-time slot find */
void fn_01e0b0e2(uint32_t val, uint32_t *slot); /* REPLACE: PPG slot store (with 0b0c4) */
uint32_t fn_01e16f24(uint32_t *obj, uint32_t v); /* REPLACE: BLE glue float ring */
uint32_t fn_01e16f9e(void); /* REPLACE: mid-entry stub for 16f24 */
uint32_t fn_01e2803e(uint32_t f); /* REPLACE: IEEE float sqrt */
uint32_t fn_01e280c8(uint32_t f); /* REPLACE: mid-entry stub (neg path) */
uint32_t fn_01e27410(uint32_t f); /* REPLACE: trampoline → 2803e */
uint32_t fn_01e2b3c2(uint32_t a, uint32_t b); /* REPLACE: softfloat float32 div */
uint32_t fn_01e2b534(uint32_t a, uint32_t b); /* REPLACE: mid-entry stub (0/x) */
uint32_t fn_01e24110(uint32_t *obj, uint32_t x); /* REPLACE: IMU float slot blend */
uint32_t fn_01e08124(uint32_t n); /* REPLACE: PPG measure poly → i32 */
void fn_01e24166(uint32_t *arr, uint32_t n, uint32_t *out_var, uint32_t *out_mean); /* REPLACE: mean/var */
uint32_t fn_01e177ea(uint32_t *obj, uint32_t v); /* REPLACE: BLE float ring push/stats */
uint32_t fn_01e07638(void); /* REPLACE: raw ADC sample helper */
uint32_t fn_01e07678(void); /* REPLACE: fuel sample raw */
uint32_t fn_01e0049e(uint32_t key); /* asm: leave untipped (goto 004b6) */
uint32_t fn_01e1761c(uint32_t *obj, uint32_t sample, uint32_t *out); /* REPLACE: BLE float window gate */
uint32_t fn_01e298c8(uint32_t x, uint32_t y, uint32_t mode); /* REPLACE: softfloat atan-like poly */
uint32_t fn_01e17996(uint32_t *obj, uint32_t v); /* REPLACE: BLE float gate via 178dc */
uint32_t fn_01e20cd4(uint32_t key); /* REPLACE: scale key → g_ram_3ab0[+340] */
uint32_t fn_01e26cc2(uint32_t key); /* REPLACE: store key + scale → g_ram_3ab0 */
uint32_t fn_01e1663c(uint32_t n); /* REPLACE: BLE clamp/store via 1651c */
void fn_01e0cc0c(uint32_t key, uint32_t mode, void *out); /* asm: leave (rom/indir) */
uint32_t fn_01e1651c(uint32_t a, uint32_t b); /* asm: leave (rom/indir) */
uint32_t fn_01e1ae8a(uint32_t a, uint32_t b, uint32_t c, uint32_t d); /* REPLACE: softfloat scale→1ad62 */
uint32_t fn_01e26fc8(uint32_t x); /* REPLACE: softfloat range dispatch twin */
uint32_t fn_01e271b6(uint32_t x); /* REPLACE: softfloat range dispatch twin */
uint32_t fn_01e1ad62(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e); /* asm: leave (ro-lit) */
int32_t fn_01e27d7a(uint32_t x, uint32_t *y); /* REPLACE: IEEE32 __ieee754_rem_pio2f */
uint32_t fn_01e2741c(uint32_t x); /* REPLACE: softfloat log-like poly */
uint32_t fn_01e27408(uint32_t x); /* REPLACE: trampoline → 2741c */
void fn_01e0cc2a(uint32_t idx, uint32_t mode, void *out); /* REPLACE: slot→0cc0c */
uint32_t fn_01e2703e(uint32_t x); /* REPLACE: log-poly then /const via 2b3c2 */
void fn_01e24da6(void); /* REPLACE: IMU sleep SpO2 gate via 1ad62 */
/* q32s scalar uint64_t returns in r0:r1; struct returns use hidden r0 sret. */
typedef uint64_t tk5_u32x2;
tk5_u32x2 fn_01e2babe(uint32_t n_lo, uint32_t n_hi, uint32_t d_lo, uint32_t d_hi,
                      uint32_t *rem); /* REPLACE: udivmoddi4 dual-out */
tk5_u32x2 fn_01e2bcb6(uint32_t n_lo, uint32_t n_hi, uint32_t d_lo, uint32_t d_hi); /* REPLACE: rem via 2babe */
uint32_t fn_01e12fe8(uint32_t arg); /* REPLACE: ceil(cross_mul(slot,arg)/1e6) */
void fn_01e2fbce(void *buf, uint32_t n); /* asm: leave (call-rN sink) */
void fn_01e2fc0a(uint32_t b0, uint32_t u16, uint32_t b4, void *obj6); /* REPLACE: pkt14→2fbce */
void fn_01e2ffd0(uint32_t b0, uint32_t u16, uint32_t b4, void *obj6, uint32_t word11); /* REPLACE: pkt14+u32→2fbce */
void fn_01e3000a(uint8_t *pkt); /* REPLACE: FatFS pkt state demux→2fc0a/2ffd0 */
tk5_u32x2 fn_01e2ae76(uint32_t lo, uint32_t hi, uint32_t count); /* REPLACE: ashldi64 */
tk5_u32x2 fn_01e2b662(uint32_t lo, uint32_t hi, uint32_t count); /* REPLACE: lshrdi64 */
uint32_t fn_01e2acd4(uint32_t *obj); /* REPLACE: obj renorm12 via 2acfc+2ae76 */
uint32_t fn_01e2b396(uint32_t *obj); /* REPLACE: alias → 2acd4 (inline-clz twin) */
uint32_t fn_01e2b8fa(uint32_t *obj); /* REPLACE: alias → 2acd4 (soft clz_normalize_b) */
tk5_u32x2 fn_01e2bd58(uint32_t v); /* REPLACE: u32→IEEE64 pair */
tk5_u32x2 fn_01e2bd7e(void); /* REPLACE: zero pair epilogue for 2bd58 */
tk5_u32x2 fn_01e2b5c8(int32_t v); /* REPLACE: i32→IEEE64 pair */
tk5_u32x2 fn_01e2b5fc(void); /* REPLACE: zero pair epilogue for 2b5c8 */
tk5_u32x2 fn_01e2bcca(uint32_t f32); /* REPLACE: f32→IEEE64 via tip 2ae76 */
int32_t fn_01e2b538(uint32_t lo, uint32_t hi); /* REPLACE: IEEE64→i32 via 2b662/2b926 */
uint32_t fn_01e2bdd8(uint32_t lo, uint32_t hi); /* REPLACE: IEEE64→IEEE32 via 2b662/2ae76 */
tk5_u32x2 fn_01e26f3a(uint32_t lo, uint32_t hi); /* REPLACE: IEEE64 fabs (clear sign bit) */
tk5_u32x2 fn_01e2a88e(void); /* REPLACE: IEEE64 +qNaN pair */
tk5_u32x2 fn_01e2a972(uint32_t x_lo, uint32_t x_hi, uint32_t y_lo, uint32_t y_hi); /* REPLACE: IEEE64 copysign */
tk5_u32x2 fn_01e2ba9e(uint32_t a_lo, uint32_t a_hi, uint32_t b_lo, uint32_t b_hi); /* REPLACE: IEEE64 sub -> asm 2a9fe */
void *fn_01e32b3a(uint32_t size); /* asm: leave alloc */
void fn_01e2f6e2(int32_t idx, uint32_t *out_type, void *out6, void *out16); /* asm: leave rom_memcpy/memset */
void fn_01e2f742(int32_t idx, void *out_h, void *out8, void *out16,
                 void *out_a, void *out_b, void *out_c); /* asm: leave rom_memcpy */
int32_t fn_01e33c9e(void); /* REPLACE: VFS/BLE 292B alloc+init via 32b3a/33b00 */
int32_t fn_01e33cc2(void); /* REPLACE: -12 epilogue for 33c9e */
void fn_01e2fc3c(uint32_t b0, uint32_t u16, uint32_t b4, void *obj6, uint32_t idx); /* REPLACE: pkt19 -> 2fbce */
uint32_t fn_01e19e6c(const uint32_t *src, int32_t n, uint32_t *dst); /* REPLACE: stride-16 to 8 copy */
uint32_t fn_01e19e96(void); /* REPLACE: error epilogue for 19e6c */
uint32_t fn_01e35c3a(const uint8_t *a, const uint8_t *b); /* REPLACE: wildcard '?'/'*' byte-walk cmp */
uint32_t fn_01e35c6c(void); /* REPLACE: match-0 epilogue for 35c3a */
void fn_01e2fc96(uint32_t status); /* REPLACE: head1104 state update -> 2fc3c/2fc0a */
void fn_01e2fd74(uint32_t u16, uint32_t b4, void *obj6, uint32_t w11); /* REPLACE: pkt16 -> 2fbce */
void tk5_fatfs_pkt_sp_fill14(uint32_t u16, uint32_t b4, void *obj6, uint32_t w11);
tk5_u32x2 fn_01e2b68a(uint32_t a_lo, uint32_t a_hi, uint32_t b_lo, uint32_t b_hi); /* REPLACE: IEEE64 mul */
void fn_01e2b8cc(void); /* REPLACE: inert mid-entry of 2b68a */
tk5_u32x2 fn_01e2a9fe(uint32_t a_lo, uint32_t a_hi, uint32_t b_lo, uint32_t b_hi); /* REPLACE: IEEE64 add */
void fn_01e2acac(void); /* REPLACE: inert mid-entry of 2a9fe */
void fn_01e2acc0(void); /* REPLACE: inert mid-entry of 2a9fe */
tk5_u32x2 fn_01e2b094(uint32_t a_lo, uint32_t a_hi, uint32_t b_lo, uint32_t b_hi); /* REPLACE: IEEE64 div */
void fn_01e2b356(void); /* REPLACE: inert mid-entry of 2b094 */
void fn_01e2b390(void); /* REPLACE: inert mid-entry of 2b094 */
tk5_u32x2 fn_01e2a898(uint32_t x_lo, uint32_t x_hi, int32_t n); /* REPLACE: IEEE64 scalbn */
void fn_01e2a926(void); /* REPLACE: inert mid-entry of 2a898 */
void fn_01e2a93a(void); /* REPLACE: inert mid-entry of 2a898 */
void fn_01e2a956(void); /* REPLACE: inert mid-entry of 2a898 */
tk5_u32x2 fn_01e28e5e(uint32_t x_lo, uint32_t x_hi); /* REPLACE: IEEE64 sqrt */
tk5_u32x2 fn_01e27418(uint32_t x_lo, uint32_t x_hi); /* REPLACE: alias -> fn_01e28e5e */
void fn_01e28f94(void); /* REPLACE: inert mid-entry of 28e5e */
tk5_u32x2 fn_01e28faa(uint32_t x_lo, uint32_t x_hi, uint32_t y_lo, uint32_t y_hi); /* REPLACE: IEEE64 __kernel_cos */
void fn_01e28fce(void); /* REPLACE: inert mid-entry of 28faa */
tk5_u32x2 fn_01e2a23c(uint32_t x_lo, uint32_t x_hi, uint32_t y_lo, uint32_t y_hi, uint32_t iy); /* REPLACE: IEEE64 __kernel_sin */
tk5_u32x2 fn_01e2a3a2(uint32_t x_lo, uint32_t x_hi, uint32_t y_lo, uint32_t y_hi, int32_t iy); /* REPLACE: IEEE64 __kernel_tan */
uint32_t fn_01e276d4(uint32_t x, uint32_t y); /* REPLACE: IEEE32 __ieee754_powf */
uint32_t fn_01e2740c(uint32_t x, uint32_t y); /* REPLACE: alias -> fn_01e276d4 */
void fn_01e277b0(void); /* REPLACE: inert mid-entry of 276d4 */
void fn_01e27ce6(void); /* REPLACE: inert mid-entry of 276d4 */
tk5_u32x2 fn_01e280d8(uint32_t x_lo, uint32_t x_hi, uint32_t y_lo, uint32_t y_hi); /* REPLACE: IEEE64 __ieee754_pow */
tk5_u32x2 fn_01e27414(uint32_t x_lo, uint32_t x_hi, uint32_t y_lo, uint32_t y_hi); /* REPLACE: alias -> fn_01e280d8 */
void fn_01e28126(void); /* REPLACE: inert mid-entry of 280d8 */
void fn_01e28a5a(void); /* REPLACE: inert mid-entry of 280d8 */
tk5_u32x2 fn_01e27050(uint32_t x_lo, uint32_t x_hi); /* REPLACE: IEEE64 floor */
tk5_u32x2 fn_01e26eae(uint32_t x_lo, uint32_t x_hi); /* REPLACE: IEEE64 cos */
tk5_u32x2 fn_01e27330(uint32_t x_lo, uint32_t x_hi); /* REPLACE: IEEE64 sin */
tk5_u32x2 fn_01e273b6(uint32_t x_lo, uint32_t x_hi); /* REPLACE: IEEE64 tan */
void *fn_01e19b42(int32_t order, uint32_t cutoff_f32, uint32_t fs_f32); /* REPLACE: HRM Hamming-sinc FIR init */
int32_t fn_01e28a66(uint32_t x_lo, uint32_t x_hi, uint32_t *y); /* REPLACE: IEEE64 __ieee754_rem_pio2 */
int32_t fn_01e2927c(const uint32_t *x, uint32_t *y, int32_t e0, int32_t nx, int32_t prec,
                    const int32_t *ipio2); /* REPLACE: IEEE32 __kernel_rem_pio2f */
int32_t fn_01e29b40(const uint32_t *x, uint32_t *y, int32_t e0, int32_t nx, int32_t prec,
                    const int32_t *ipio2); /* REPLACE: IEEE64 __kernel_rem_pio2 */
tk5_u32x2 fn_01e2baae(uint32_t n_lo, uint32_t n_hi, uint32_t d_lo, uint32_t d_hi); /* REPLACE: __udivdi3 via 2babe (100% tu09.S) */
void fn_01e35cc2(void); /* REPLACE: system init table & list setup (tu17.S) */
void fn_01e35d8a(void); /* REPLACE: system taskq main loop (100% tu17.S) */
void fn_01e42baa(const uint8_t *src, uint8_t *dst); /* REPLACE: crypto slot copy (text2_tu02) */
void fn_01e42c0c(void); /* REPLACE: inert tail of 42baa */
void fn_01e42c1c(void); /* REPLACE: crypto MMIO trigger+wait */
void fn_01e42c32(const uint8_t *ctx); /* REPLACE: crypto slot flush */
void fn_01e42c56(const uint8_t *ctx); /* REPLACE: crypto slot arm (100% text2_tu02) */
int32_t fn_01e15452(const char *fmt, const uint32_t *args); /* REPLACE: BLE fmt length parser */
void fn_01e15bd8(void); /* REPLACE: free algo ctx pointers via 15bd4 */
void fn_01e33cc6(const uint8_t *ev); /* REPLACE: system event post (tu14.S) */
void fn_01e33d70(void); /* REPLACE: clear event hub flag3 */
int32_t fn_01e33d86(void); /* REPLACE: init event hub & spawn task */
void fn_01e33df0(void); /* REPLACE: event hub dispatch task loop */
void fn_01e33fa2(void); /* REPLACE: inert epilogue of 33df0 */
void fn_01e33faa(void); /* REPLACE: register task on event hub */
void fn_01e34080(uint8_t *ptr); /* REPLACE: arena block free + coalesce */
void fn_01e340c6(void); /* REPLACE: inert mid-entry of 34080 */
void fn_01e34140(void); /* REPLACE: inert trap of 34080 */
void fn_01e34146(void **head); /* REPLACE: free all blocks in list */
void *fn_01e34166(uint8_t *arena, uint32_t size); /* REPLACE: arena block alloc (100% tu14.S) */
#endif

#ifdef __cplusplus
}
#endif

#endif /* TK5_POWER_H */
