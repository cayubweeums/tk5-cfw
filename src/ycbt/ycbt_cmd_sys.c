/*
 * TK5 OEM YCBT Userlog/System Commands, Power/Charger/Sleep Control & ADV Pack.
 * Dissolves the 46 unreplaced gates of Slice S05 in asm/reloc/10_text1_tu00.S
 * (lines 10471..13103, 0x01e05726..0x01e06d28) into native C with stock parity.
 *
 * Absorbed shared-frame clusters (all tails verified zero external callers):
 *   C14: fn_01e057ee + fn_01e05882
 *   C15: fn_01e05cae + fn_01e05cd0
 *   C16: fn_01e05cde + fn_01e05cf6
 *   C17: fn_01e05ef6 + fn_01e0671a
 *
 * Already-replaced gates in L10471..13103 (live in src/power/fuel_lut.c):
 *   fn_01e05ae4, fn_01e05d82, fn_01e05e86, fn_01e0684c,
 *   fn_01e068be, fn_01e069a8, fn_01e069b4, fn_01e06c1a.
 */

#include <stddef.h>
#include <stdint.h>

#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

#define TK5_CSYNC() __asm__ volatile("csync" ::: "memory")

static inline uint32_t tk5_read_icfg(void)
{
    uint32_t v;
    __asm__ volatile("%0 = icfg" : "=r"(v));
    return v;
}

/* Stock rodata strings & tables (asm/reloc/20_rodata.S) */
extern const char    ro_01e36042[];
extern const char    ro_01e3604e[];
extern const char    ro_01e36057[];
extern const char    ro_01e36060[];
extern const char    ro_01e3606b[];
extern const char    ro_01e36079[];
extern const char    ro_01e36084[];
extern const char    ro_01e36092[];
extern const char    ro_01e360a0[];
extern const char    ro_01e360b1[];
extern const char    ro_01e360bc[];
extern const char    ro_01e360c8[];
extern const char    ro_01e360d3[];
extern const char    ro_01e360dd[];
extern const char    ro_01e360eb[];
extern const char    ro_01e360fc[];
extern const char    ro_01e3610c[];
extern const char    ro_01e36118[];
extern const char    ro_01e36123[];
extern const char    ro_01e3612d[];
extern const char    ro_01e36139[];
extern const char    ro_01e36141[];
extern const char    ro_01e3614b[];
extern const char    ro_01e36156[];
extern const char    ro_01e36160[];
extern const char    ro_01e36171[];
extern const char    ro_01e36182[];
extern const char    ro_01e36190[];
extern const char    ro_01e3619e[];
extern const char    ro_01e361b2[];
extern const char    ro_01e361cb[];
extern const char    ro_01e361d3[];
extern const char    ro_01e361dc[];
extern const char    ro_01e361ea[];
extern const char    ro_01e361f6[];
extern const char    ro_01e36201[];
extern const char    ro_01e3620d[];
extern const char    ro_01e36218[];
extern const char    ro_01e36224[];
extern const char    ro_01e36243[];
extern const char    ro_01e36251[];
extern const char    ro_01e3625d[];
extern const char    ro_01e3627a[];
extern const char    ro_01e36297[];
extern const char    ro_01e362a3[];
extern const char    ro_01e362b2[];
extern const char    ro_01e362bf[];
extern const char    ro_01e362cc[];
extern const char    ro_01e362df[];
extern const char    ro_01e362f0[];
extern const char    ro_01e36301[];
extern const char    ro_01e36313[];
extern const char    ro_01e3643b[];
extern const char    ro_01e36440[];
extern const char    ro_01e36462[];
extern const char    ro_01e364a0[];
extern const char    ro_01e364c1[];
extern const char    ro_01e364d5[];
extern const char    ro_01e36937[];
extern const char    ro_01e3693f[];
extern const char    ro_01e36954[];
extern const char    ro_01e36977[];
extern const char    ro_01e36988[];
extern const char    ro_01e36a03[];
extern const char    ro_01e36a1a[];
extern const char    ro_01e36bb7[];
extern const char    ro_01e373cb[];
extern const char    ro_01e373e6[];
extern const char    ro_01e37408[];
extern const char    ro_01e3742f[];
extern const char    ro_01e37454[];
extern const char    ro_01e37479[];
extern const char    ro_01e37490[];
extern const char    ro_01e374a9[];
extern const char    ro_01e374c9[];
extern const char    ro_01e3776d[];
extern const char    ro_01e377f2[];
extern const char    ro_01e37a00[];
extern const char    ro_01e38006[];
extern const uint8_t ro_01e385f4[];
extern const uint8_t ro_01e38613[];
extern const uint8_t ro_01e38688[];
extern const uint8_t ro_01e38818[];

/* External firmware / SDK callees */
extern uint32_t    fn_01e0049e(uint32_t ch);
extern void        fn_01e004c8(uint32_t level);
extern void        fn_01e004ea(void);
extern void        fn_01e005a8(uint32_t mode);
extern void        fn_01e0063a(uint32_t evt_sub);
extern void        fn_01e00768(void);
extern void        fn_01e0085e(void);
extern uint32_t    fn_01e00e0a(uint8_t *t);
extern void        fn_01e00e34(void);
extern void        fn_01e00e44(uint32_t ms);
extern void        fn_01e00e50(uint32_t msg);
extern void        fn_01e014e4(uint32_t handle);
extern void        fn_01e023ae(void);
extern void        fn_01e02dda(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);
extern void        fn_01e02e3a(void);
extern void        fn_01e02e62(uint32_t cmd);
extern void        fn_01e02e74(void);
extern void        fn_01e0341e(uint32_t enable);
extern void        fn_01e0346e(uint32_t enable);
extern void        fn_01e03842(void);
extern void        fn_01e03886(const char *fmt, ...);
extern uint32_t    fn_01e03c56(const uint8_t *dt);
extern uint32_t    fn_01e03d44(uint8_t *out, uint32_t ts);
extern void        fn_01e03e54(uint8_t *out);
extern uint32_t    fn_01e03e6c(void);
extern void        fn_01e03eba(void);
extern void        fn_01e03ff4(uint32_t arg);
extern void        fn_01e04004(uint32_t arg);
extern void        fn_01e0406a(uint32_t ts);
extern uint32_t    fn_01e04076(void);
extern uint8_t     fn_01e040ae(void);
extern int32_t     fn_01e04106(uint8_t *fp);
extern void        fn_01e04164(uint32_t item_id, void *buf, uint32_t len);
extern void        fn_01e041a0(const char *fmt, ...);
extern uint32_t    fn_01e0437e(const uint8_t *p);
extern uint32_t    fn_01e04396(uint32_t b0, uint32_t b1, uint32_t b2);
extern uint32_t    fn_01e0443a(void);
extern uint32_t    fn_01e04474(const uint8_t *buf, uint32_t len, const uint32_t *seed_ptr);
extern void        fn_01e0464a(void);
extern void        fn_01e0466a(void);
extern void        fn_01e0468a(void);
extern void        fn_01e046aa(void);
extern void        fn_01e046f6(void);
extern void        fn_01e04716(uint32_t slot);
extern void        fn_01e04836(uint32_t slot);
extern void        fn_01e04d9a(void);
extern void        fn_01e04da0(void);
extern void        fn_01e04fb2(const uint32_t *evt);
extern int32_t     fn_01e05ae4(void);
extern uint32_t    fn_01e05d82(void);
extern void        fn_01e05e86(uint32_t *obj);
extern void        fn_01e0684c(uint32_t v, uint8_t *dst);
extern uint32_t    fn_01e068be(uint32_t mask);
extern uint32_t    fn_01e069a8(void);
extern void        fn_01e069b4(uint32_t v);
extern uint32_t    fn_01e075ea(void);
extern uint32_t    fn_01e0c4ee(void);
extern void        fn_01e0ee86(void *priv);
extern void        fn_01e0f0d2(void *priv);
extern void        fn_01e11dd8(void *priv);
extern void        fn_01e2a9d2(void *dst, const char *src, uint32_t len);
extern uint32_t    fn_01e2bd22(uint32_t fbits);
extern void        fn_01e2c338(uint32_t cmd, uint32_t argc, ...);
extern int         fn_01e2c76e(void);
extern void        fn_01e2c83c(void);
extern void        fn_01e3225c(uint32_t id);
extern uint32_t    fn_01e32430(void (*cb)(void), uint32_t period, uint32_t list_idx);
extern void        fn_01e32440(uint32_t id);
extern uint32_t    fn_01e3253c(void *priv, void (*cb)(void *), uint32_t period);
extern void        fn_01e32590(uint32_t id);
extern uint32_t    fn_01e32592(void *priv, void (*cb)(void *), uint32_t period);
extern void        fn_01e325a0(uint32_t id);
extern void        fn_01e32b90(void *ptr);
extern void        fn_01e33cc6(void *evt);
extern void        fn_01e33d70(void);
extern void        fn_01e34376(uint8_t *fp, uint8_t *attr);
extern uint32_t    fn_01e343c0(uint8_t *fp, void *buf, uint32_t len);
extern int32_t     fn_01e343fe(uint8_t *fp, int32_t off, int32_t orig);
extern uint32_t    fn_01e344d4(uint8_t *fp, const void *buf, uint32_t len);
extern void       *fn_01e359a0(void);
extern void        fn_01e35b68(void *intent);
extern void        fn_01e3a5f8(uint32_t v);
extern void        fn_01e41a7c(void *ptr);
extern void        fn_01e41a8a(void *addr_out);
extern void        fn_01e4484a(const char *tag);
extern const char *fn_020056a8(void);
extern void        fn_02005860(void);
extern void        fn_02005864(void);
extern void        fn_0200587e(void);
extern uint32_t    fn_0200588e(void);

/* Forward declarations for intra-file calls & timer callbacks */
void     fn_01e05908(void);
void     fn_01e0591a(void);
uint32_t fn_01e059b0(uint8_t *obj);
void     fn_01e059fe(void);
void     fn_01e05a24(void);
void     fn_01e05af2(void);
void     fn_01e05b9c(int32_t msg);
void     fn_01e05be8(void);
void     fn_01e05bec(uint32_t bit_idx);
void     fn_01e05c1c(void);
void     fn_01e05c40(void);
void     fn_01e05c84(void);
void     fn_01e05cae(uint32_t en);
void     fn_01e05cde(uint32_t en);
void     fn_01e05d08(uint32_t skip_probe);
void     fn_01e05d2c(uint32_t val);
void     fn_01e05d50(void);
void     fn_01e05d8e(uint32_t mode, uint32_t on);
void     fn_01e05dfa(void);
void     fn_01e05e40(void);
void     fn_01e05e9e(void);
int32_t  fn_01e05ed0(uint8_t *fp);
void     fn_01e0678a(uint8_t *dst);
void     fn_01e06806(void *priv);
void     fn_01e06858(void *priv);
void     fn_01e068dc(uint32_t idx, uint32_t on);
void     fn_01e06a7a(void);
void     fn_01e06ad2(uint32_t a, uint32_t b);
void     fn_01e06b0a(uint32_t sub);
void     fn_01e06bf4(void *priv);

/* =========================================================================
 * 1. Synthetic Sleep Padding, Userlog Reset & Measure Start/Stop (C14)
 * ========================================================================= */

/* sub_01e05726 (10_text1_tu00.S:10476) — synthetic sleep stage injection */
void fn_01e05726(uint32_t mode)
{
    uint32_t *cursor = (uint32_t *)(void *)g_ram_29a8;
    uint32_t evt[3] = {0u, 0u, 0u};
    uint32_t ts;

    switch (mode) {
    case 0u: {
        uint32_t dt_w[2];
        uint8_t *dt = (uint8_t *)dt_w;
        fn_01e03e54(dt);
        if ((uint8_t)(dt[4] - 9u) <= 10u) {
            uint32_t dt2_w[2];
            dt[4] = 23u;
            dt[3] = (uint8_t)(dt[3] - 1u);
            rom_memcpy(dt2_w, dt, 8u);
            fn_01e0406a(fn_01e03c56((const uint8_t *)dt2_w));
        }
        ts = fn_01e04076();
        *cursor = ts;
        evt[1] = ts;
        evt[2] = ts;
        evt[0] = 0u;
        break;
    }
    case 1u:
    case 5u:
        ts = *cursor;
        evt[1] = ts;
        ts += 3600u;
        *cursor = ts;
        evt[2] = ts;
        evt[0] = 1u;
        break;
    case 2u:
    case 6u:
        ts = *cursor;
        evt[1] = ts;
        ts += 4200u;
        *cursor = ts;
        evt[2] = ts;
        evt[0] = 2u;
        break;
    case 3u:
    case 7u:
        ts = *cursor;
        evt[1] = ts;
        ts += 4800u;
        *cursor = ts;
        evt[2] = ts;
        evt[0] = 5u;
        break;
    case 4u:
    case 8u:
        ts = *cursor;
        evt[1] = ts;
        ts += 3000u;
        *cursor = ts;
        evt[2] = ts;
        evt[0] = 6u;
        break;
    case 9u:
        ts = *cursor;
        evt[1] = ts;
        ts += 300u;
        *cursor = ts;
        evt[2] = ts;
        evt[0] = 3u;
        break;
    default:
        ts = *cursor;
        break;
    }

    fn_01e0406a(ts);
    fn_01e04fb2(evt);
}

/* sub_01e057de (10_text1_tu00.S:10571) — request history/log delete */
void fn_01e057de(uint32_t kind)
{
    *(uint32_t *)(void *)(g_ram_3ab0 + 356u) = kind;
    fn_01e00e50(55u);
}

/* Cluster C14: sub_01e057ee + absorbed fragment sub_01e05882
 * (10_text1_tu00.S:10582..10711) — configure & start PPG/ECG/SpO2 measure */
void fn_01e057ee(const void *cfg)
{
    uint8_t *base = g_ram_4400;
    base[342] = 0u;
    rom_memcpy(base + 260u, cfg, 16u);

    uint32_t flags = *(uint32_t *)(void *)(base + 264u);
    if ((flags & 2u) != 0u) {
        *(uint32_t *)(void *)(base + 272u) = 1u;
    } else if ((flags & 64u) != 0u) {
        *(uint32_t *)(void *)(base + 272u) = 4u;
    } else if ((flags & 25u) != 0u) {
        *(uint32_t *)(void *)(base + 272u) = 2u;
    } else if ((flags & 4u) != 0u) {
        *(uint32_t *)(void *)(base + 272u) = 3u;
    } else if ((flags & 1024u) != 0u) {
        *(uint32_t *)(void *)(base + 272u) = 7u;
    } else if ((flags & 16384u) != 0u) {
        *(uint32_t *)(void *)(base + 272u) = 8u;
    } else if ((int16_t)(flags & 0xFFFFu) < 0) {
        *(uint32_t *)(void *)(base + 272u) = 13u;
    } else if ((flags & 196608u) != 0u) {
        *(uint32_t *)(void *)(base + 272u) = 14u;
    }

    uint8_t *sub = base + 332u;
    sub[6] = 0u;
    sub[8] = 0u;
    sub[11] = 0u;
    if (sub[3] != 0u) {
        void (*cb)(uint32_t) = *(void (**)(uint32_t))(void *)(sub + 40u);
        if (cb != NULL) {
            cb(0u);
        }
    }

    if ((base[268] & 4u) == 0u && fn_01e03e6c() == 5u) {
        fn_01e03886(ro_01e364a0);
        *(uint32_t *)(void *)(base + 368u) = 5u;
        return;
    }

    /* Absorbed C14 fragment fn_01e05882 */
    switch (*(uint32_t *)(void *)(base + 272u)) {
    case 1u:
        base[295] = 0u;
        base[296] = 0u;
        *(uint32_t *)(void *)(base + 368u) = 1u;
        fn_01e02e62(10u);
        break;
    case 2u:
        base[280] = 0u;
        base[294] = 0u;
        *(uint32_t *)(void *)(base + 368u) = 1u;
        fn_01e04d9a();
        break;
    case 3u:
        *(uint32_t *)(void *)(base + 368u) = 1u;
        fn_01e02e62(14u);
        break;
    case 4u:
        *(uint32_t *)(void *)(base + 368u) = 1u;
        fn_01e02e62(16u);
        break;
    case 7u:
        *(uint32_t *)(void *)(base + 312u) = 0u;
        *(uint32_t *)(void *)(base + 368u) = 1u;
        fn_01e02e62(24u);
        break;
    case 8u:
        *(uint32_t *)(void *)(base + 312u) = 0u;
        *(uint32_t *)(void *)(base + 368u) = 1u;
        fn_01e02e62(71u);
        break;
    case 13u:
        *(uint32_t *)(void *)(base + 368u) = 1u;
        fn_01e02e62(20u);
        break;
    case 14u:
        fn_01e02e62(76u);
        break;
    default:
        break;
    }
}

/* Inert gate stub for absorbed Cluster C14 fragment fn_01e05882 */
void fn_01e05882(void) {}

/* sub_01e05908 (10_text1_tu00.S:10718) — stop mode 7 measure */
void fn_01e05908(void)
{
    g_ram_4400[341] = 1u;
    fn_01e02e62(25u);
}

/* tk5_led_pwm_stop / sub_01e0591a (10_text1_tu00.S:10730) — stop active measure */
void fn_01e0591a(void)
{
    uint8_t *base = g_ram_4400;
    switch (*(uint32_t *)(void *)(base + 272u)) {
    case 1u:
        *(uint32_t *)(void *)(base + 368u) = 6u;
        base[341] = 1u;
        fn_01e02e62(11u);
        break;
    case 3u:
        *(uint32_t *)(void *)(base + 368u) = 6u;
        base[341] = 1u;
        fn_01e02e62(15u);
        break;
    case 4u:
        *(uint32_t *)(void *)(base + 368u) = 6u;
        fn_01e02e62(17u);
        break;
    case 7u:
        *(uint32_t *)(void *)(base + 368u) = 6u;
        fn_01e05908();
        break;
    case 8u:
        *(uint32_t *)(void *)(base + 368u) = 6u;
        base[341] = 1u;
        fn_01e02e62(72u);
        break;
    case 13u:
        *(uint32_t *)(void *)(base + 368u) = 6u;
        base[341] = 1u;
        fn_01e02e62(21u);
        break;
    case 14u:
        fn_01e02e62(9u);
        break;
    default:
        *(uint32_t *)(void *)(base + 368u) = 6u;
        fn_01e04da0();
        break;
    }

    rom_memset(base + 260u, 0, 16u);
}

/* =========================================================================
 * 2. Timer Object Teardown, Factory Reset & Power-Down Helpers (C15, C16)
 * ========================================================================= */

/* sub_01e059b0 (10_text1_tu00.S:10811) — delete & free wrapped timer object */
uint32_t fn_01e059b0(uint8_t *obj)
{
    if (obj == NULL) {
        return 0u;
    }
    if (obj[17] != 0u && *(uint32_t *)(void *)(obj + 8u) != 0u) {
        uint32_t tid = *(uint32_t *)(void *)(obj + 8u) & 0xFFFFu;
        if (obj[16] != 0u) {
            fn_01e3225c(tid);
        } else {
            fn_01e32440(tid);
        }
        rom_memset(obj, 0, 20u);
        fn_01e32b90(obj);
        return 1u;
    }
    rom_memset(obj, 0, 20u);
    fn_01e32b90(obj);
    return 0u;
}

/* tk5_delay_flag376_clear_059fe / sub_01e059fe (10_text1_tu00.S:10856) */
void fn_01e059fe(void)
{
    g_ram_38b0[376] = 1u;
    uint8_t *t = *(uint8_t **)(void *)(g_ram_38b0 + 380u);
    if (t != NULL) {
        fn_01e00e0a(t);
        fn_01e059b0(*(uint8_t **)(void *)(g_ram_38b0 + 380u));
        *(void **)(void *)(g_ram_38b0 + 380u) = NULL;
    }
}
void tk5_delay_flag376_clear_059fe(void)
    __attribute__((alias("fn_01e059fe")));

/* sub_01e05a24 (10_text1_tu00.S:10878) — reset syscfg & wipe userlog files */
void fn_01e05a24(void)
{
    if (fn_01e040ae() != 0u) {
        fn_01e041a0(ro_01e36bb7);
        rom_memcpy(g_ram_29d8, ro_01e38688, 332u);
        g_ram_29d8[324] = 1u;
        *(uint32_t *)(void *)(g_ram_29d8 + 328u) =
            fn_01e04474(g_ram_29d8, 328u, NULL);
        fn_01e04164(39u, g_ram_29d8, 332u);
    }

    uint8_t **fps = (uint8_t **)(void *)(g_ram_38b0 + 336u);
    fn_01e04106(*(uint8_t **)(void *)(g_ram_38b0 + 332u));
    fn_01e0468a();

    uint32_t zero_w[1] = {0u};
    for (uint32_t i = 0u; i < 7u; i++) {
        fn_01e04164(i + 43u, zero_w, 1u);
    }

    fn_01e0464a();
    fn_01e04106(fps[0]);
    fn_01e04106(fps[1]);
    fn_01e0466a();
    fn_01e04106(fps[2]);
    fn_01e046aa();
    fn_01e04106(fps[3]);
    fn_01e04106(fps[4]);
    fn_01e04106(fps[5]);
    fn_01e04716(7u);
    fn_01e046f6();
    fn_01e04106(fps[6]);
}

/* tk5_ble_probe_a / sub_01e05af2 (10_text1_tu00.S:10958) — append step snapshot */
void fn_01e05af2(void)
{
    if (g_ram_38b0[376] != 0u) {
        return;
    }
    if (fn_01e0443a() == 0u || fn_01e040ae() == 0u) {
        return;
    }

    uint16_t *cnt_p = (uint16_t *)(void *)(g_ram_38b0 + 78u);
    if ((uint16_t)(*cnt_p - 1u) >= 127u) {
        *cnt_p = 0u;
        fn_01e343fe(*(uint8_t **)(void *)(g_ram_38b0 + 348u), 0, 0);
        fn_01e04106(*(uint8_t **)(void *)(g_ram_38b0 + 348u));
    }

    uint32_t rec_w[8];
    uint8_t *rec = (uint8_t *)rec_w;
    rom_memset(rec + 12u, 0, 20u);
    *(uint16_t *)(void *)(rec + 0u) = 4660u;
    *(uint32_t *)(void *)(rec + 4u) = fn_01e04076();
    *(uint32_t *)(void *)(rec + 8u) = *(uint32_t *)(void *)(g_ram_253c + 552u);
    *(uint32_t *)(void *)(rec + 16u) = *(uint32_t *)(void *)(g_ram_253c + 640u);
    *(uint16_t *)(void *)(rec + 2u) = (uint16_t)fn_01e05ae4();
    *(uint32_t *)(void *)(rec + 28u) = fn_01e04474(rec, 28u, NULL);

    uint32_t off = ((uint32_t)*cnt_p) << 5;
    fn_01e343fe(*(uint8_t **)(void *)(g_ram_38b0 + 348u), (int32_t)off, 0);
    fn_01e344d4(*(uint8_t **)(void *)(g_ram_38b0 + 348u), rec, 32u);
    *cnt_p = (uint16_t)(*cnt_p + 1u);
}
void tk5_ble_probe_a(void)
    __attribute__((alias("fn_01e05af2")));

/* sub_01e05b9c (10_text1_tu00.S:11027) — post message to gs_task with retry */
void fn_01e05b9c(int32_t msg)
{
    int32_t arg = msg;
    int32_t tries = 0;

    for (;;) {
        int ret = rom_os_taskq_post_type(ro_01e36937, 2, 1, &arg);
        if ((tk5_read_icfg() & 255u) != 0u) {
            break;
        }
        uint32_t irq_dis = fn_0200588e();
        if (ret == 0 || irq_dis != 0u) {
            break;
        }
        if (rom_strcmp(fn_020056a8(), ro_01e36937) == 0) {
            break;
        }
        if (tries > 20) {
            break;
        }
        rom_os_time_dly(1u);
        tries += 1;
    }
}

/* sub_01e05be8 (10_text1_tu00.S:11064) — post msg 32 to gs_task */
void fn_01e05be8(void)
{
    fn_01e05b9c(32);
}

/* tk5_pwr_rom_mask_sync_a / sub_01e05bec (10_text1_tu00.S:11073) */
void fn_01e05bec(uint32_t bit_idx)
{
    uint32_t mask = 1u << bit_idx;
    uint8_t lo = (uint8_t)mask;
    uint8_t hi = (uint8_t)(mask >> 8);

    fn_02005860();
    TK5_CSYNC();
    volatile uint8_t *p = (volatile uint8_t *)(uintptr_t)0x001A1850u;
    p[9] = hi;
    p[8] = lo;
    p[1] = (uint8_t)(p[1] & (uint8_t)~hi);
    p[0] = (uint8_t)(p[0] & (uint8_t)~lo);
    fn_02005864();
}
void tk5_pwr_rom_mask_sync_a(uint32_t bit_idx)
    __attribute__((alias("fn_01e05bec")));

/* tk5_pwr_mask_clear_by_shift / sub_01e05c1c (10_text1_tu00.S:11099) */
void fn_01e05c1c(void)
{
    for (uint32_t i = 0u; i < 12u; i++) {
        uint8_t **tbl = *(uint8_t ***)(void *)(g_ram_3ab0 + 16u);
        if (tbl[i][4] == 0u) {
            fn_01e05bec(i & 0xFFu);
        }
    }
}
void tk5_pwr_mask_clear_by_shift(void)
    __attribute__((alias("fn_01e05c1c")));

/* sub_01e05c40 (10_text1_tu00.S:11124) — quiesce PPG/sensor subsystem */
void fn_01e05c40(void)
{
    if (g_ram_38b0[236] == 0u) {
        return;
    }
    uint8_t *p232 = *(uint8_t **)(void *)(g_ram_38b0 + 232u);
    if (p232 != NULL && *(uint32_t *)(void *)(p232 + 28u) != 2u) {
        fn_01e05c1c();
    }
    uint8_t *t240 = *(uint8_t **)(void *)(g_ram_38b0 + 240u);
    if (t240 != NULL) {
        fn_01e00e0a(t240);
        fn_01e059b0(*(uint8_t **)(void *)(g_ram_38b0 + 240u));
        *(void **)(void *)(g_ram_38b0 + 240u) = NULL;
    }
    uint8_t *p244 = *(uint8_t **)(void *)(g_ram_38b0 + 244u);
    void (*cb)(void) = *(void (**)(void))(void *)(p244 + 4u);
    if (cb != NULL) {
        cb();
    }
    g_ram_38b0[236] = 0u;
}

/* tk5_pwr_flag_clear_helper / sub_01e05c84 (10_text1_tu00.S:11158) */
void fn_01e05c84(void)
{
    if (g_ram_38b0[228] != 0u) {
        fn_01e05c40();
        g_ram_38b0[228] = 0u;
    }
    if (g_ram_3ab0[469] != 0u) {
        *(uint16_t *)(void *)(g_ram_3ab0 + 468u) = 0u;
    }
}
void tk5_pwr_flag_clear_helper(void)
    __attribute__((alias("fn_01e05c84")));

/* Cluster C15: sub_01e05cae + absorbed fragment sub_01e05cd0
 * (10_text1_tu00.S:11182..11208) — toggle power rail GPIO @ 0x1E5000 bit 1 */
void fn_01e05cae(uint32_t en)
{
    volatile uint32_t *gpio = (volatile uint32_t *)(uintptr_t)0x001E5000u;
    if (en != 0u) {
        fn_01e00e44(200u);
        gpio[0] |= 2u;
        gpio[2] &= ~2u;
        fn_01e00e44(100u);
    } else {
        /* Absorbed C15 fragment fn_01e05cd0 */
        gpio[0] &= ~2u;
        gpio[2] &= ~2u;
    }
}

/* Inert gate stub for absorbed Cluster C15 fragment fn_01e05cd0 */
void fn_01e05cd0(void) {}

/* Cluster C16: tk5_pwr_mmio_delay / sub_01e05cde + absorbed fragment sub_01e05cf6
 * (10_text1_tu00.S:11215..11240) — toggle power rail GPIO @ 0x1E5100 bit 5 */
void fn_01e05cde(uint32_t en)
{
    volatile uint32_t *gpio = (volatile uint32_t *)(uintptr_t)0x001E5100u;
    if (en != 0u) {
        gpio[0] &= ~32u;
        gpio[2] &= ~32u;
    } else {
        /* Absorbed C16 fragment fn_01e05cf6 */
        gpio[0] |= 32u;
        gpio[2] &= ~32u;
        fn_01e00e44(250u);
    }
}
void tk5_pwr_mmio_delay(uint32_t en)
    __attribute__((alias("fn_01e05cde")));

/* Inert gate stub for absorbed Cluster C16 fragment fn_01e05cf6 */
void fn_01e05cf6(void) {}

/* sub_01e05d08 (10_text1_tu00.S:11247) — full peripheral shutdown sequence */
void fn_01e05d08(uint32_t skip_probe)
{
    fn_01e00e34();
    if (skip_probe == 0u) {
        fn_01e05af2();
    }
    fn_01e059fe();
    fn_01e05be8();
    fn_01e02e74();
    fn_01e05c84();
    fn_01e02e3a();
    fn_01e05cae(0u);
    fn_01e05cde(0u);
}

/* sub_01e05d2c (10_text1_tu00.S:11270) — notify system "POW" event */
void fn_01e05d2c(uint32_t sub)
{
    uint32_t evt_w[6];
    uint8_t *evt = (uint8_t *)evt_w;
    *(uint16_t *)(void *)(evt + 0u) = 4u;
    *(uint32_t *)(void *)(evt + 4u) = 1347376896u;
    evt[8] = (uint8_t)sub;
    *(uint32_t *)(void *)(evt + 12u) = 0u;
    fn_01e33cc6(evt);
}

/* =========================================================================
 * 3. Self-Check, Noise-Check & File Size Helper
 * ========================================================================= */

/* sub_01e05d50 (10_text1_tu00.S:11290) — stop self-check timer & free ctx */
void fn_01e05d50(void)
{
    uint16_t tid = *(uint16_t *)(void *)(g_ram_3cb0 + 64u);
    if (tid != 0u) {
        fn_01e32590((uint32_t)tid);
        *(uint16_t *)(void *)(g_ram_3cb0 + 64u) = 0u;
    }
    void *p = *(void **)(void *)(g_ram_3cb0 + 60u);
    if (p != NULL) {
        fn_01e32b90(p);
        *(void **)(void *)(g_ram_3cb0 + 60u) = NULL;
    }
    rom_memset(g_ram_3cb0 + 60u, 0, 12u);
}

/* sub_01e05d8e (10_text1_tu00.S:11327) — LED / measure override toggle */
void fn_01e05d8e(uint32_t mode, uint32_t on)
{
    if (on != 0u) {
        uint32_t cfg_w[4];
        uint8_t *cfg = (uint8_t *)cfg_w;
        rom_memset(cfg, 0, 16u);
        uint32_t d = mode - 1u;
        if (d <= 2u) {
            *(uint32_t *)(void *)(cfg + 4u) = (d << 16) + 65536u;
        }
        if (fn_01e05d82() != 0u && (g_ram_4400[266] & 3u) == 0u) {
            return;
        }
        *(uint16_t *)(void *)(cfg + 8u) = 15u;
        fn_01e057ee(cfg);
        g_ram_3cb0[258] |= 16u;
    } else {
        if (fn_01e05d82() != 0u && (g_ram_4400[266] & 3u) != 0u) {
            fn_01e0591a();
        }
        g_ram_3cb0[258] &= (uint8_t)~16u;
    }
}

/* sub_01e05dfa (10_text1_tu00.S:11376) — clear LED priority & timer state */
void fn_01e05dfa(void)
{
    uint8_t f = g_ram_3cb0[258];
    *(uint32_t *)(void *)(g_ram_08b4 + 0u) = 0u;
    *(uint32_t *)(void *)(g_ram_08b4 + 8u) = 0u;

    if ((f & 64u) != 0u) {
        g_ram_3cb0[258] = (uint8_t)(f & 240u);
        fn_01e05d8e(3u, 0u);
        uint16_t tid = *(uint16_t *)(void *)(g_ram_3cb0 + 240u);
        if (tid != 0u) {
            fn_01e325a0((uint32_t)tid);
            *(uint16_t *)(void *)(g_ram_3cb0 + 240u) = 0u;
        }
        g_ram_3cb0[258] &= (uint8_t)~32u;
    }
}

/* sub_01e05e40 (10_text1_tu00.S:11407) — start factory self-check */
void fn_01e05e40(void)
{
    fn_01e05d50();
    *(uint16_t *)(void *)(g_ram_38b0 + 70u) |= 4096u;
    g_ram_38b0[304] = 0u;
    *(uint16_t *)(void *)(g_ram_3cb0 + 66u) = (uint16_t)g_ram_38b0[315];
    *(uint32_t *)(void *)(g_ram_38b0 + 312u) = 0u;
    fn_01e05dfa();
    if (*(uint16_t *)(void *)(g_ram_3cb0 + 64u) == 0u) {
        *(uint16_t *)(void *)(g_ram_3cb0 + 64u) =
            (uint16_t)fn_01e3253c(NULL, fn_01e0f0d2, 200u);
    }
}

/* sub_01e05e9e (10_text1_tu00.S:11456) — init noise-check stats */
void fn_01e05e9e(void)
{
    uint8_t *b = g_ram_2800;
    b[381] = 0u;
    b[383] = 0u;
    b[382] = 1u;
    b[384] = 0u;
    fn_01e05e86((uint32_t *)(void *)(b + 0u));
    fn_01e05e86((uint32_t *)(void *)(b + 20u));
    fn_01e05e86((uint32_t *)(void *)(b + 40u));
    rom_memset(b + 388u, 0, 28u);
}

/* sub_01e05ed0 (10_text1_tu00.S:11483) — query FatFS file size */
int32_t fn_01e05ed0(uint8_t *fp)
{
    if (fp == NULL) {
        return -1;
    }
    uint32_t attr_w[9];
    rom_memset(attr_w, 0, 36u);
    fn_01e34376(fp, (uint8_t *)attr_w);
    return (int32_t)attr_w[1];
}

/* =========================================================================
 * 4. Debug / Test Command Parser (C17)
 * ========================================================================= */

/* Cluster C17: sub_01e05ef6 + absorbed fragment sub_01e0671a
 * (10_text1_tu00.S:11509..12215) — ASCII debug command dispatcher */
void fn_01e05ef6(uint32_t type, const char *cmd, uint32_t len)
{
    if (type != 1u) {
        return;
    }

    if (rom_strncmp(cmd, ro_01e36042, len) == 0) {
        fn_01e03eba();
        return;
    }
    if (rom_strncmp(cmd, ro_01e3604e, len) == 0) {
        fn_01e03ff4(2u);
        return;
    }
    if (rom_strncmp(cmd, ro_01e36057, len) == 0) {
        fn_01e03ff4(3u);
        return;
    }
    if (rom_strncmp(cmd, ro_01e36060, len) == 0) {
        fn_01e04004(2u);
        fn_01e03886(ro_01e3606b);
        return;
    }
    if (rom_strncmp(cmd, ro_01e36079, len) == 0) {
        fn_01e04004(3u);
        fn_01e03886(ro_01e36084);
        return;
    }
    if (rom_strncmp(cmd, ro_01e36092, len) == 0) {
        fn_01e04004(1u);
        fn_01e03886(ro_01e360a0);
        return;
    }
    if (rom_strncmp(cmd, ro_01e360b1, len) == 0) {
        fn_01e05726(0u);
        fn_01e05726(1u);
        fn_01e05726(2u);
        fn_01e05726(3u);
        fn_01e05726(4u);
        fn_01e05726(1u);
        fn_01e05726(2u);
        fn_01e05726(3u);
        fn_01e05726(1u);
        return;
    }
    if (rom_strncmp(cmd, ro_01e360bc, len) == 0) {
        fn_01e05726((uint32_t)g_ram_38b0[21]);
        uint8_t cur = g_ram_38b0[21];
        g_ram_38b0[21] = (cur > 8u) ? 0u : (uint8_t)(cur + 1u);
        return;
    }
    if (rom_strncmp(cmd, ro_01e360c8, len) == 0) {
        g_ram_38b0[21] = 0u;
        return;
    }
    if (rom_strncmp(cmd, ro_01e360d3, len) == 0) {
        fn_01e03886(ro_01e3693f, (uint32_t)fn_01e040ae());
        if (fn_01e040ae() == 0u) {
            return;
        }
        uint32_t sum_241 = 0u;
        uint32_t sum_242 = 0u;
        uint32_t sum_243 = 0u;
        int32_t miss = 0;
        uint32_t off = 0u;
        for (uint32_t idx = 0u; idx <= 340u; idx++, off += 12u) {
            uint32_t rec_w[3];
            uint8_t *rec = (uint8_t *)rec_w;
            fn_01e343fe(*(uint8_t **)(void *)(g_ram_38b0 + 352u), (int32_t)off, 0);
            fn_01e343c0(*(uint8_t **)(void *)(g_ram_38b0 + 352u), rec, 12u);
            if (rec_w[0] != 1437209140u) {
                miss += 1;
                if (miss > 3) {
                    break;
                }
                continue;
            }
            miss = 0;
            if ((uint8_t)(rec[4] + 15u) > 3u) {
                continue;
            }
            uint32_t dur = fn_01e04396(rec[9], rec[10], rec[11]);
            uint32_t ts = fn_01e0437e(rec + 5u);
            uint32_t dt_w[2];
            uint8_t *dt = (uint8_t *)dt_w;
            fn_01e03d44(dt, ts);
            fn_01e03886(ro_01e36954,
                        (uint32_t)*(uint16_t *)(void *)dt,
                        (uint32_t)dt[2], (uint32_t)dt[3],
                        (uint32_t)dt[4], (uint32_t)dt[5], (uint32_t)dt[6]);
            fn_01e03886(ro_01e36977, (uint32_t)rec[4], dur);
            uint8_t tag = rec[4];
            if (tag == 241u) {
                sum_241 += dur;
            } else if (tag == 243u) {
                sum_243 += dur;
            } else if (tag == 242u) {
                sum_242 += dur;
            }
        }
        fn_01e03886(ro_01e36988, sum_242, sum_241, sum_243);
        return;
    }
    if (rom_strncmp(cmd, ro_01e360dd, len) == 0) {
        fn_01e04004(0u);
        fn_01e03886(ro_01e360eb);
        return;
    }
    if (rom_strncmp(cmd, ro_01e360fc, len) == 0) {
        fn_01e04004(21u);
        return;
    }
    if (rom_strncmp(cmd, ro_01e3610c, len) == 0) {
        fn_01e04004(255u);
        return;
    }
    if (rom_strncmp(cmd, ro_01e36118, len) == 0) {
        fn_01e057de(255u);
        return;
    }
    if (rom_strncmp(cmd, ro_01e36123, len) == 0) {
        fn_01e03ff4(255u);
        fn_01e03886(ro_01e3612d);
        return;
    }
    if (rom_strncmp(cmd, ro_01e36139, len) == 0) {
        uint32_t cfg_w[4];
        rom_memset(cfg_w, 0, 16u);
        cfg_w[1] = 1u;
        fn_01e057ee(cfg_w);
        return;
    }
    if (rom_strncmp(cmd, ro_01e36141, len) == 0) {
        uint32_t cfg_w[4];
        rom_memset(cfg_w, 0, 16u);
        cfg_w[1] = 4u;
        fn_01e057ee(cfg_w);
        return;
    }
    if (rom_strncmp(cmd, ro_01e3614b, len) == 0) {
        fn_01e0591a();
        return;
    }
    if (rom_strncmp(cmd, ro_01e36156, len) == 0) {
        fn_01e03886(ro_01e36160, 1u, 20u, 1u);
        fn_01e03886(ro_01e36171, fn_01e069a8());
        fn_01e03886(ro_01e36182, fn_01e03e6c());
        return;
    }
    if (rom_strncmp(cmd, ro_01e36190, len) == 0) {
        fn_01e03ff4(21u);
        return;
    }
    if (rom_strncmp(cmd, ro_01e3619e, len) == 0) {
        fn_01e03886(ro_01e361b2);
        fn_01e04004(22u);
        return;
    }
    if (rom_strncmp(cmd, ro_01e361cb, len) == 0) {
        fn_01e03886(ro_01e361d3);
        fn_0200587e();
        return;
    }
    if (rom_strncmp(cmd, ro_01e361dc, len) == 0) {
        fn_01e041a0(ro_01e3776d);
        fn_01e059fe();
        fn_01e023ae();
        fn_01e05a24();
        if (*(uint32_t *)(void *)(g_ram_38b0 + 456u) == 0u) {
            *(uint32_t *)(void *)(g_ram_38b0 + 456u) =
                fn_01e32592(NULL, fn_01e11dd8, 500u);
        }
        return;
    }
    if (rom_strncmp(cmd, ro_01e361ea, len) == 0) {
        fn_01e041a0(ro_01e36462);
        fn_01e05d08(0u);
        fn_01e05d2c(2u);
        fn_01e3225c((uint32_t)*(uint16_t *)(void *)(g_ram_38b0 + 192u));
        *(uint32_t *)(void *)(g_ram_38b0 + 192u) = 0u;
        return;
    }
    if (rom_strncmp(cmd, ro_01e361f6, len) == 0) {
        fn_01e05e40();
        return;
    }
    if (rom_strncmp(cmd, ro_01e36201, len) == 0) {
        fn_01e05e9e();
        return;
    }
    if (rom_strncmp(cmd, ro_01e3620d, len) == 0) {
        const char *gs = *(const char **)(void *)(g_ram_3ea0 + 216u);
        if (rom_strcmp(gs, ro_01e37a00) == 0 ||
            rom_strcmp(gs, ro_01e38006) == 0) {
            fn_01e03886(ro_01e36a03, gs,
                        *(uint32_t *)(void *)(g_ram_3ea0 + 240u));
        } else {
            fn_01e03886(ro_01e36a1a);
        }
        if (g_ram_38b0[248] != 0u) {
            fn_01e03886(ro_01e364c1,
                        *(uint32_t *)(void *)(g_ram_3ea0 + 84u));
        } else if (g_ram_38b0[252] != 0u) {
            fn_01e03886(ro_01e364c1,
                        *(uint32_t *)(void *)(g_ram_3ea0 + 128u));
        } else {
            fn_01e03886(ro_01e364d5);
        }
        fn_01e03886(ro_01e36218, 1u, 20u);
        uint32_t dt_w[2];
        uint8_t *dt = (uint8_t *)dt_w;
        fn_01e03d44(dt, fn_01e04076());
        fn_01e03886(ro_01e36224,
                    (uint32_t)*(uint16_t *)(void *)dt,
                    (uint32_t)dt[2], (uint32_t)dt[3],
                    (uint32_t)dt[4], (uint32_t)dt[5], (uint32_t)dt[6]);
        return;
    }

    size_t plen = rom_strlen(ro_01e36243);
    if (rom_strncmp(cmd, ro_01e36243, plen) == 0) {
        int32_t rem = (int32_t)(len - (uint32_t)plen);
        uint32_t mins = 0u;
        if (rem >= 1) {
            const uint8_t *s = (const uint8_t *)cmd + plen;
            for (int32_t i = 0; i < rem; i++) {
                uint8_t d = (uint8_t)(s[i] - 48u);
                if (d > 9u) {
                    fn_01e03886(ro_01e36251);
                    mins = 0u;
                    break;
                }
                mins = mins * 10u + (uint32_t)d;
            }
        }
        uint32_t dt_w[2];
        uint8_t *dt = (uint8_t *)dt_w;
        fn_01e03d44(dt, fn_01e04076());
        fn_01e03886(ro_01e3625d,
                    (uint32_t)*(uint16_t *)(void *)dt,
                    (uint32_t)dt[2], (uint32_t)dt[3],
                    (uint32_t)dt[4], (uint32_t)dt[5], (uint32_t)dt[6]);
        fn_01e0406a(fn_01e04076() + (mins & 0xFFFFu) * 60u);
        fn_01e03d44(dt, fn_01e04076());
        fn_01e03886(ro_01e3627a,
                    (uint32_t)*(uint16_t *)(void *)dt,
                    (uint32_t)dt[2], (uint32_t)dt[3],
                    (uint32_t)dt[4], (uint32_t)dt[5], (uint32_t)dt[6]);
        return;
    }
    if (rom_strncmp(cmd, ro_01e36297, len) == 0) {
        fn_01e03ff4(26u);
        return;
    }
    if (rom_strncmp(cmd, ro_01e362a3, len) == 0) {
        uint8_t *st = g_ram_29d8;
        uint32_t *s1 = (uint32_t *)(void *)(st + 1304u);
        fn_01e03886(ro_01e373cb, s1[0], s1[1]);
        if (s1[0] != 0u && s1[1] != 0u) {
            s1[1] = 0u;
            fn_01e04836(1u);
        }

        uint32_t *s2 = (uint32_t *)(void *)(st + 1324u);
        int32_t sz2 = fn_01e05ed0(*(uint8_t **)(void *)(g_ram_38b0 + 340u));
        fn_01e03886(ro_01e373e6, s2[0], s2[1], sz2);
        if (s2[1] != 0u) {
            s2[1] = 0u;
            fn_01e04836(2u);
        }

        uint32_t *s3 = (uint32_t *)(void *)(st + 1452u);
        int32_t sz3 = fn_01e05ed0(*(uint8_t **)(void *)(g_ram_38b0 + 332u));
        fn_01e03886(ro_01e37408, s3[0], s3[1], sz3);
        if (s3[1] != 0u) {
            s3[1] = 0u;
            fn_01e04836(3u);
        }

        uint32_t *s4 = (uint32_t *)(void *)(st + 1344u);
        int32_t sz4 = fn_01e05ed0(*(uint8_t **)(void *)(g_ram_38b0 + 344u));
        fn_01e03886(ro_01e3742f, s4[0], s4[1], sz4);
        if (s4[1] != 0u) {
            s4[1] = 0u;
            fn_01e04836(4u);
        }

        uint32_t *s5 = (uint32_t *)(void *)(st + 1384u);
        int32_t sz5 = fn_01e05ed0(*(uint8_t **)(void *)(g_ram_38b0 + 336u));
        fn_01e03886(ro_01e37454, s5[0], s5[1], sz5);
        if (s5[1] != 0u) {
            s5[1] = 0u;
            *(uint32_t *)(void *)(st + 1380u) = 20u;
            fn_01e04836(5u);
        }

        fn_01e03886(ro_01e37479);
        return;
    }
    if (rom_strncmp(cmd, ro_01e362b2, len) == 0) {
        fn_01e03886(ro_01e37490);
        *(uint32_t *)(void *)(g_ram_3ab0 + 360u) = 95047680u;
        fn_01e04004(0u);
        return;
    }
    if (rom_strncmp(cmd, ro_01e362bf, len) == 0) {
        fn_01e03886(ro_01e374a9, *(uint32_t *)(void *)(g_ram_3ab0 + 360u));
        *(uint32_t *)(void *)(g_ram_3ab0 + 360u) = 0u;
        return;
    }
    if (rom_strncmp(cmd, ro_01e362cc, len) == 0) {
        fn_01e04004(24u);
        return;
    }
    if (rom_strncmp(cmd, ro_01e362df, len) == 0) {
        fn_01e04004(25u);
        return;
    }
    if (rom_strncmp(cmd, ro_01e362f0, len) == 0) {
        fn_01e03ff4(24u);
        return;
    }
    if (rom_strncmp(cmd, ro_01e36301, len) == 0) {
        /* Absorbed C17 fragment fn_01e0671a */
        fn_01e057de(24u);
        return;
    }

    fn_01e03886(ro_01e36313, len, cmd);
}

/* Inert gate stub for absorbed Cluster C17 fragment fn_01e0671a */
void fn_01e0671a(void) {}

/* =========================================================================
 * 5. Live Telemetry Timers, LED Priority Arbitrator & Charger/Power Events
 * ========================================================================= */

/* tk5_delay_half_arm_mode / sub_01e06722 (10_text1_tu00.S:12222) */
void fn_01e06722(uint32_t mode)
{
    uint16_t *slot = (uint16_t *)(void *)g_ram_253a;
    if (mode == 2u) {
        if (*slot != 0u) {
            fn_01e32590((uint32_t)*slot);
            *slot = 0u;
        }
    } else if (mode == 1u) {
        if (*slot == 0u) {
            *slot = (uint16_t)fn_01e3253c(NULL, fn_01e06858, 2000u);
        }
    }
}
void tk5_delay_half_arm_mode(uint32_t mode)
    __attribute__((alias("fn_01e06722")));

/* sub_01e06756 (10_text1_tu00.S:12251) — arm/stop 1s bio telemetry timer */
void fn_01e06756(uint32_t mode)
{
    uint16_t *slot = (uint16_t *)(void *)g_ram_2538;
    if (mode == 2u) {
        if (*slot != 0u) {
            fn_01e32590((uint32_t)*slot);
            *slot = 0u;
        }
    } else if (mode == 1u) {
        if (*slot == 0u) {
            *slot = (uint16_t)fn_01e3253c(NULL, fn_01e06806, 1000u);
        }
    }
}

/* sub_01e0678a (10_text1_tu00.S:12278) — snapshot 52B bio metrics struct */
void fn_01e0678a(uint8_t *dst)
{
    if (dst == NULL) {
        return;
    }
    rom_memset(dst, 0, 52u);
    uint8_t *src = g_ram_4518;
    *(uint32_t *)(void *)(dst + 0u) = *(uint32_t *)(void *)(src + 88u);
    dst[4] = src[0];
    dst[5] = src[1];
    dst[6] = src[2];
    dst[7] = src[13];
    for (uint32_t i = 0u; i < 13u; i++) {
        dst[8u + i] = src[15u + i];
    }
    *(uint32_t *)(void *)(dst + 24u) = *(uint32_t *)(void *)(src + 32u);
    rom_memcpy(dst + 40u, src + 110u, 12u);
    rom_memcpy(dst + 28u, src + 98u, 12u);
}

/* tk5_delay_half_arm_mode_2538 / sub_01e06806 (10_text1_tu00.S:12340) */
void fn_01e06806(void *priv)
{
    (void)priv;
    uint32_t bio_w[13];
    uint8_t *bio = (uint8_t *)bio_w;
    rom_memset(bio, 0, 52u);
    fn_01e0678a(bio);
    if (g_ram_38b0[388] != 0u) {
        uint32_t pkt_w[1];
        uint8_t *pkt = (uint8_t *)pkt_w;
        pkt[0] = 4u;
        pkt[1] = bio[7];
        fn_01e2c338(10u, 4u, 110u, pkt, 2u, 1u);
    }
}
void tk5_delay_half_arm_mode_2538(void *priv)
    __attribute__((alias("fn_01e06806")));

/* sub_01e06858 (10_text1_tu00.S:12392) — 2s steps/cal/dist BLE notify */
void fn_01e06858(void *priv)
{
    (void)priv;
    uint32_t cal_f = *(uint32_t *)(void *)(g_ram_253c + 640u);
    uint32_t steps = *(uint32_t *)(void *)(g_ram_253c + 552u);
    uint32_t dist = (uint32_t)fn_01e05ae4();
    uint8_t *b = g_ram_0b10;

    b[102] = 7u;
    fn_01e0684c(steps, b + 103u);
    fn_01e0684c(fn_01e2bd22(cal_f), b + 106u);
    fn_01e0684c(dist, b + 109u);

    if (g_ram_38b0[400] != 0u) {
        fn_01e2c338(10u, 4u, 29u, b + 102u, 10u, 2u);
    }
}

/* sub_01e068dc (10_text1_tu00.S:12456) — LED pattern priority arbitrator */
void fn_01e068dc(uint32_t idx, uint32_t on)
{
    uint32_t *st = (uint32_t *)(void *)g_ram_08b4;
    fn_01e03886(ro_01e374c9, idx, on, st[0]);

    if (idx > 10u) {
        return;
    }

    uint32_t old_mask = st[0];
    uint32_t bit = 1u << idx;
    uint32_t sel_idx;

    if ((old_mask & bit) == 0u && on != 0u) {
        st[0] = old_mask | bit;
        sel_idx = idx;
    } else {
        uint32_t new_mask = (on != 0u) ? (old_mask | bit) : (old_mask & ~bit);
        st[0] = new_mask;
        if (old_mask == new_mask) {
            uint8_t cur_led =
                ((g_ram_3cb0[258] & 32u) != 0u) ? g_ram_3cb0[257] : 0u;
            uint8_t top_led = 0u;
            for (uint32_t m = 2048u; m != 0u; m >>= 1) {
                if ((m & old_mask) != 0u) {
                    uint32_t bidx = fn_01e068be(m);
                    if (bidx <= 10u) {
                        top_led = ro_01e38818[bidx * 28u + 4u];
                    }
                    break;
                }
            }
            if (cur_led == top_led) {
                return;
            }
        }
        if (new_mask == 0u) {
            sel_idx = 0u;
        } else {
            uint32_t m = 2048u;
            while (m != 0u && (new_mask & m) == 0u) {
                m >>= 1;
            }
            if (m == 0u) {
                return;
            }
            sel_idx = fn_01e068be(m);
        }
    }

    if (sel_idx > 10u) {
        return;
    }
    if (st[2] == sel_idx) {
        return;
    }

    const uint8_t *ent = ro_01e38818 + sel_idx * 28u;
    fn_01e02dda((uint32_t)ent[4],
                *(const uint32_t *)(const void *)(ent + 8u),
                *(const uint32_t *)(const void *)(ent + 12u),
                *(const uint32_t *)(const void *)(ent + 16u),
                (uint32_t)ent[20]);
    st[2] = sel_idx;
}

/* sub_01e069c6 (10_text1_tu00.S:12574) — charger plug/unplug app event handler */
uint32_t fn_01e069c6(uint32_t arg0, uint32_t ev, const uint32_t *info)
{
    (void)arg0;
    uint8_t *base = g_ram_38b0;

    if (ev == 5u) {
        fn_01e068dc(3u, 0u);
        fn_01e068dc(4u, 0u);
        if (*(uint16_t *)(void *)(base + 60u) != 0u) {
            fn_01e32590((uint32_t)*(uint16_t *)(void *)(base + 60u));
            *(uint16_t *)(void *)(base + 60u) = 0u;
        }
        base[8] = 0u;
        (void)*(volatile uint16_t *)(void *)(base + 60u);
        return 0u;
    }

    if (ev != 1u || info == NULL || info[1] != 2u) {
        return 0u;
    }

    fn_01e4484a(ro_01e377f2);
    if ((int32_t)fn_01e075ea() < 100) {
        fn_01e068dc(3u, 1u);
        base[8] = 0u;
    } else {
        fn_01e068dc(4u, 1u);
        base[8] = 1u;
    }

    uint32_t prev_ts = *(uint32_t *)(void *)(base + 164u);
    uint32_t now_ts = fn_01e04076();
    uint32_t cnt = *(uint32_t *)(void *)(base + 168u);
    uint32_t next_cnt = (prev_ts >= (now_ts - 5u)) ? (cnt + 1u) : 0u;
    *(uint32_t *)(void *)(base + 168u) = next_cnt;

    if ((int32_t)next_cnt >= 9) {
        *(uint32_t *)(void *)(base + 168u) = 0u;
        *(uint32_t *)(void *)(base + 164u) = 0u;
        fn_0200587e();
    }

    *(uint32_t *)(void *)(base + 164u) = fn_01e04076();
    if (*(uint16_t *)(void *)(base + 60u) == 0u) {
        *(uint16_t *)(void *)(base + 60u) =
            (uint16_t)fn_01e3253c(NULL, fn_01e06bf4, 2000u);
    }
    if (fn_01e069a8() == 0u) {
        fn_01e069b4(1u);
    }
    return 0u;
}

/* sub_01e06a7a (10_text1_tu00.S:12654) — stop charge timers & PMU bit */
void fn_01e06a7a(void)
{
    if (g_ram_38b0[2] != 1u) {
        volatile uint8_t *p = (volatile uint8_t *)(uintptr_t)0x001A181Au;
        p[0] &= (uint8_t)~1u;
    }
    fn_01e0085e();
    fn_01e0063a(1u);

    uint32_t *t208 = (uint32_t *)(void *)(g_ram_3cb0 + 208u);
    if (*t208 != 0u) {
        fn_01e3225c(*t208 & 0xFFFFu);
        *t208 = 0u;
    }
    uint32_t *t212 = (uint32_t *)(void *)(g_ram_3cb0 + 212u);
    if (*t212 != 0u) {
        fn_01e3225c(*t212 & 0xFFFFu);
        *t212 = 0u;
    }
}

/* tk5_delay_probe_dual_pack / sub_01e06ad2 (10_text1_tu00.S:12691) */
void fn_01e06ad2(uint32_t a, uint32_t b)
{
    uint32_t intent[4] = {0u, 0u, 0u, 0u};
    uint32_t *cur = (uint32_t *)fn_01e359a0();
    if (cur != NULL) {
        intent[0] = cur[3];
        intent[1] = 169552896u;
        fn_01e35b68(intent);
    }
    intent[0] = a;
    intent[1] = b;
    fn_01e35b68(intent);
}
void tk5_delay_probe_dual_pack(uint32_t a, uint32_t b)
    __attribute__((alias("fn_01e06ad2")));

/* sub_01e06b0a (10_text1_tu00.S:12724) — charge/app state switch */
void fn_01e06b0a(uint32_t sub)
{
    switch ((uint8_t)sub) {
    case 0u:
        fn_01e005a8(2u);
        break;
    case 2u:
        fn_01e06a7a();
        break;
    case 4u: {
        uint32_t *t208 = (uint32_t *)(void *)(g_ram_3cb0 + 208u);
        if (*t208 != 0u) {
            fn_01e3225c(*t208 & 0xFFFFu);
            *t208 = 0u;
        }
        uint32_t v = (fn_01e0049e(327693u) << 2) >> 1;
        if (v >= 1505u) {
            uint8_t *cfg = *(uint8_t **)(void *)(g_ram_3cb0 + 196u);
            fn_01e004c8((uint32_t)cfg[4]);
        } else {
            fn_01e004c8(0u);
            uint32_t *t212 = (uint32_t *)(void *)(g_ram_3cb0 + 212u);
            if (*t212 == 0u) {
                *t212 = fn_01e32430(fn_01e004ea, 1000u, 1u);
            }
        }
        fn_01e00768();
        {
            volatile uint8_t *p = (volatile uint8_t *)(uintptr_t)0x001A181Au;
            p[0] |= 1u;
        }
        fn_01e0063a(0u);
        const char **cur = (const char **)fn_01e359a0();
        if (cur != NULL && rom_strcmp(cur[3], ro_01e3643b) != 0) {
            fn_01e06ad2((uint32_t)(uintptr_t)ro_01e3643b, 2u);
        }
        break;
    }
    case 5u: {
        fn_01e06a7a();
        fn_01e005a8(3u);
        const char **cur = (const char **)fn_01e359a0();
        if (cur != NULL && rom_strcmp(cur[3], ro_01e3643b) == 0) {
            fn_01e06ad2((uint32_t)(uintptr_t)ro_01e36440, 1u);
        }
        break;
    }
    default:
        break;
    }
}

/* sub_01e06bd8 (10_text1_tu00.S:12812) — "CHG" system event handler */
uint32_t fn_01e06bd8(uint32_t arg0, const uint8_t *evt)
{
    (void)arg0;
    if (*(const uint16_t *)(const void *)(evt + 0u) == 4u &&
        *(const uint32_t *)(const void *)(evt + 4u) == 1128810240u) {
        fn_01e06b0a((uint32_t)evt[8]);
    }
    return 0u;
}

/* sub_01e06bf4 (10_text1_tu00.S:12830) — 2s charge-full poll timer cb */
void fn_01e06bf4(void *priv)
{
    (void)priv;
    if (g_ram_38b0[8] != 0u) {
        return;
    }
    if ((int32_t)fn_01e075ea() < 100) {
        return;
    }
    fn_01e068dc(3u, 0u);
    fn_01e068dc(4u, 1u);
    g_ram_38b0[8] = 1u;
}

/* sub_01e06c2c (10_text1_tu00.S:12865) — BT stack boot init event handler */
uint32_t fn_01e06c2c(uint32_t arg0, uint32_t ev, const uint32_t *info)
{
    (void)arg0;
    if (ev == 1u && info != NULL && info[1] == 1u) {
        if (g_ram_38b0[176] == 0u) {
            g_ram_38b0[176] = 1u;
            fn_01e4484a(ro_01e377f2);
            fn_01e3a5f8(*(uint32_t *)(void *)g_ram_560c);

            uint32_t mac_w[2];
            uint8_t *mac = (uint8_t *)mac_w;
            rom_memcpy(mac, g_ram_0b10 + 300u, 6u);
            fn_01e41a7c(mac);

            *(uint8_t **)(void *)(g_ram_38b0 + 88u) = g_ram_0b10 + 144u;
            rom_memset(g_ram_38b0 + 58u, 0, 2u);
            rom_memset(g_ram_38b0 + 3u, 0, 1u);

            uint32_t v = *(uint32_t *)(void *)(g_ram_0b10 + 152u);
            rom_memset(g_ram_3ea0 + 40u, 0, 44u);
            *(uint32_t *)(void *)(g_ram_3ea0 + 40u) = v;
            fn_01e2c76e();
        }
        fn_01e33d70();
    }
    return 0u;
}

/* tk5_pwr_quiesce_a / sub_01e06cc0 (10_text1_tu00.S:12920) — BLE quiesce */
void fn_01e06cc0(void)
{
    g_ram_38b0[172] = 1u;
    fn_01e0346e(0u);
    fn_01e0346e(0u);
    fn_01e0341e(0u);
    if (*(void **)(void *)(g_ram_38b0 + 92u) != NULL) {
        fn_01e2c338(24u, 3u, 0u, 0u, 0u);
        fn_01e32b90(*(void **)(void *)(g_ram_38b0 + 92u));
        *(void **)(void *)(g_ram_38b0 + 92u) = NULL;
    }
    fn_01e2c83c();
    fn_01e32592(NULL, fn_01e0ee86, 300u);
}
void tk5_pwr_quiesce_a(void)
    __attribute__((alias("fn_01e06cc0")));

/* sub_01e06d16 (10_text1_tu00.S:12960) — disconnect active BLE handle */
void fn_01e06d16(void)
{
    uint16_t h = *(uint16_t *)(void *)(g_ram_38b0 + 62u);
    if (h != 0u) {
        fn_01e014e4((uint32_t)h);
    }
}

/* =========================================================================
 * 6. BLE Advertising & Scan-Response Payload Builder
 * ========================================================================= */

/* sub_01e06d28 (10_text1_tu00.S:12974) — build ADV (idx=0) or SCAN_RSP (idx=1) */
uint32_t fn_01e06d28(void *dst, uint32_t idx)
{
    if (idx == 0u) {
        uint32_t adv_w[8];
        uint8_t *adv = (uint8_t *)adv_w;
        rom_memcpy(adv, ro_01e385f4, 31u);
        fn_01e03842();
        uint32_t nlen = (uint32_t)rom_strlen((const char *)g_ram_42ea);
        adv[9] = (uint8_t)(nlen + 1u);
        fn_01e03842();
        fn_01e2a9d2(adv + 11u, (const char *)g_ram_42ea, nlen & 0xFFu);
        uint32_t out_len = (nlen + 11u) & 0xFFu;
        rom_memcpy(dst, adv, out_len);
        return out_len;
    }

    if (idx == 1u) {
        uint32_t rsp_w[8];
        uint32_t pay_w[7];
        uint32_t bio_w[13];
        uint32_t mac_w[2];
        uint8_t *rsp = (uint8_t *)rsp_w;
        uint8_t *pay = (uint8_t *)pay_w;
        uint8_t *bio = (uint8_t *)bio_w;
        uint8_t *mac = (uint8_t *)mac_w;

        rom_memcpy(rsp, ro_01e38613, 31u);
        rom_memset(pay, 0, 27u);
        rom_memset(bio, 0, 52u);
        fn_01e0678a(bio);

        uint32_t sleep_sec = *(uint32_t *)(void *)(g_ram_253c + 660u);
        mac_w[0] = 0u;
        *(uint16_t *)(void *)(mac + 4u) = 0u;
        fn_01e41a8a(mac);

        for (int32_t i = 5; i >= 0; i--) {
            pay[21 + (5 - i)] = mac[i];
        }

        uint32_t cal = fn_01e2bd22(*(uint32_t *)(void *)(g_ram_253c + 640u));
        pay[0] = (uint8_t)cal;
        pay[1] = (uint8_t)(cal >> 8);

        uint32_t raw_min = sleep_sec / 60u;
        uint32_t mins = ((raw_min & 65472u) > 959u) ? 959u : (raw_min & 0xFFFFu);
        uint32_t hrs = mins / 60u;
        uint32_t rem_div6 = (mins % 60u) / 6u;
        pay[2] = (uint8_t)((rem_div6 & 0x0Fu) | ((hrs & 0x0Fu) << 4));

        uint32_t steps = *(uint32_t *)(void *)(g_ram_253c + 552u);
        pay[12] = (uint8_t)steps;
        pay[13] = (uint8_t)(steps >> 8);

        uint32_t dist = (uint32_t)fn_01e05ae4();
        pay[16] = (uint8_t)dist;
        pay[17] = (uint8_t)(dist >> 8);

        pay[14] = bio[7];
        pay[10] = bio[10];
        pay[11] = bio[11];
        pay[15] = bio[15];
        pay[18] = (uint8_t)fn_01e0c4ee();

        pay[3] = 1u;
        pay[4] = 1u;
        pay[5] = 20u;
        pay[6] = g_ram_3ec3[0];
        pay[7] = g_ram_3ec3[1];
        pay[8] = g_ram_3ec3[2];

        rom_memcpy(rsp + 4u, pay, 27u);
        rom_memcpy(dst, rsp, 31u);
        return 31u;
    }

    return 0u;
}

#else /* TK5_HOST_TEST */

typedef int tk5_ycbt_cmd_sys_host_stub_t;

#endif /* !TK5_HOST_TEST */
