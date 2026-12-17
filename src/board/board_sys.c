/* TK5 Board / OTA Power Handshake, Exif/Config Flash Sync, BLE Pool Free & Debug Log
 * (Slice S03 of asm/reloc/10_text1_tu00.S, lines 5409..7058).
 *
 * Dissolves all 47 unreplaced gates in 0x01e02d0a..0x01e03886 (1,051 insns):
 *   fn_01e02d0a (+ alias tk5_pwr_e5_pack6_call), fn_01e02d3e,
 *   fn_01e02da8 (+ alias tk5_pwr_mode_slot_apply), fn_01e02dda, fn_01e02e3a,
 *   fn_01e02e62, fn_01e02e74, fn_01e02e84,
 *   fn_01e02eb6 (+ alias tk5_led_gated_op230), fn_01e02ede, fn_01e02f58,
 *   fn_01e02f8e, fn_01e02f96, fn_01e02fe8, fn_01e0309a,
 *   fn_01e0316a (+ alias tk5_wear_slot_init_02fe8), fn_01e031b0, fn_01e031b6,
 *   fn_01e033b2, fn_01e033b6,
 *   fn_01e033e6 (+ alias tk5_pwr_opcode_copy16_then),
 *   fn_01e0341e (+ absorbed Cluster C13 fragment fn_01e0343c), fn_01e0346e,
 *   fn_01e03470, fn_01e03474, fn_01e034e0, fn_01e034fa, fn_01e03574,
 *   fn_01e03576, fn_01e03596,
 *   fn_01e035a0 (+ alias tk5_algo_call_035a6),
 *   fn_01e035a6 (+ alias tk5_algo_obj_mode8_arm), fn_01e035b0, fn_01e035d4,
 *   fn_01e035f4, fn_01e035fe, fn_01e0362c, fn_01e0368c, fn_01e036e8,
 *   fn_01e036f6 (+ alias tk5_algo_slot_3ab0_bind), fn_01e03744, fn_01e0379a,
 *   fn_01e0379e, fn_01e0382c, fn_01e03842,
 *   fn_01e03886 (+ alias tk5_pack_u24).
 *
 * (Already replaced in src/power/fuel_lut.c: fn_01e02d9a, fn_01e02e9c,
 *  fn_01e02f82, fn_01e03126, fn_01e03148, fn_01e0362a, fn_01e036d8,
 *  fn_01e03782, fn_01e0383a, fn_01e0387a.)
 */

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

#include "ac632n/mmio.h"
#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

/* Rodata strings & tables (asm/reloc/20_rodata.S) */
extern const uint8_t ro_01e35f88[]; /* BT shutdown hook table start (8 B/entry) */
extern const uint8_t ro_01e35f90[]; /* BT shutdown hook table end */
extern const char    ro_01e35fc1[]; /* "mnt/sdfile/res/config.dat" */
extern const char    ro_01e35fdb[]; /* "mnt/sdfile/app/exif" */
extern const char    ro_01e35fef[]; /* "ver_info" */
extern const char    ro_01e35ff8[]; /* "reset_io" */
extern const char    ro_01e36001[]; /* "pilot_lamp_io" */
extern const char    ro_01e3600f[]; /* "link_key" */
extern const char    ro_01e36018[]; /* "power_io" */
extern const char    ro_01e36021[]; /* "mnt/sdfile/res/md5.bin" */
extern const char    ro_01e36038[]; /* "bredr" */
extern const char    ro_01e3647e[]; /* "%s %02X%02X" */
extern const char    ro_01e377df[]; /* "r" */
extern const uint8_t ro_01e38040[]; /* 5x 16-byte config.dat -> exif descriptors */
extern const uint8_t ro_01e38090[]; /* 22x 6-byte exif flash record geometry */
extern const uint8_t ro_01e38190[]; /* 16-byte OTA mode 0x5A05 config blob */
extern const uint8_t ro_01e381a0[]; /* 16-byte OTA mode 0x5A09 config blob */

/* External C / asm callees */
extern void     fn_01e005a8(uint32_t mode);
extern void     fn_01e00ce0(uint32_t a0, uint32_t a1, uint32_t a2);
extern void     fn_01e00d3c(uint32_t flag);
extern void     fn_01e00df2(void);
extern void     fn_01e014e4(uint32_t conn_handle);
extern int32_t  fn_01e01526(uint32_t conn_handle, uint32_t att_handle,
                            const void *data, uint32_t len, uint32_t op_type);
extern uint32_t fn_01e0176a(uint32_t cmd, int argc, ...);
extern uint32_t fn_01e0193c(uint32_t opcode, uint32_t seq, const void *buf,
                            uint32_t len);
extern void     fn_01e0199c(void);
extern uint32_t fn_01e01dac(uint32_t opcode, const void *buf, uint32_t len,
                            uint32_t need_rsp);
extern uint32_t fn_01e01e62(const void *buf, uint32_t len);
extern uint32_t fn_01e023bc(uint32_t cmd, uint32_t addr);
extern uint32_t fn_01e0251a(const void *src, uint32_t addr, uint32_t len);
extern void     fn_01e02528(void *dst, uint32_t addr, uint32_t len);
extern void     fn_01e0270c(uint32_t magic, void (*prep_cb)(void *),
                            void (*reset_cb)(void));
extern uint32_t fn_01e03126(uint16_t *out_half);
extern uint32_t fn_01e03148(uint16_t *out_half);
extern void     fn_01e0362a(void);
extern uint32_t fn_01e0387a(void);
extern uint32_t fn_01e06d28(void *dst, uint32_t idx);
extern void     fn_01e0e4f8(void *priv);
extern uint32_t fn_01e2c03c(uint32_t conn_handle, uint32_t att_handle);
extern int32_t  fn_01e2c338(uint32_t op, uint32_t argc, ...);
extern void     fn_01e2c738(uint16_t *out_len);
extern uint32_t fn_01e2c73e(void);
extern void     fn_01e32590(uint32_t id);
extern uint32_t fn_01e32592(void *priv, void (*cb)(void *), uint32_t period);
extern void     fn_01e325a0(uint32_t id);
extern void    *fn_01e32b3a(uint32_t size);
extern void     fn_01e32b90(void *ptr);
extern void    *fn_01e34288(const char *path, const char *mode);
extern void     fn_01e34376(void *fp, void *attr);
extern uint32_t fn_01e343ac(uint32_t v);
extern uint32_t fn_01e343c0(void *fp, void *buf, uint32_t len);
extern int32_t  fn_01e343fe(void *fp, int32_t off, int32_t orig);
extern int32_t  fn_01e3444a(void *fp);
extern int      fn_01e352c6(char *dst, const char *fmt, ...);
extern int      fn_01e352e4(char *dst, int remain, const char *fmt, void *ap);
extern void     fn_01e3ca18(void);
extern void     fn_01e41a8a(void *addr_out);
extern void     fn_01e41a96(void);
extern int32_t  fn_01e42638(void);
extern void     fn_01e42c94(void);
extern void     fn_01e43f36(const void *cfg);
extern void     fn_01e43f80(void);
extern void     fn_02005860(void);
extern void     fn_02005864(void);
extern void     fn_0200587e(void);

/* 1. tk5_pwr_e5_pack6_call (10_text1_tu00.S:5414) — send RCSP 0xE5 block read req */
uint32_t fn_01e02d0a(uint32_t unused, uint32_t offset, uint32_t len)
{
    (void)unused;
    uint8_t pkt[6];
    pkt[0] = (uint8_t)(offset >> 24);
    pkt[1] = (uint8_t)(offset >> 16);
    pkt[2] = (uint8_t)(offset >> 8);
    pkt[3] = (uint8_t)offset;
    pkt[4] = (uint8_t)(len >> 8);
    pkt[5] = (uint8_t)len;
    return fn_01e01dac(229u, pkt, 6u, 1u);
}
uint32_t tk5_pwr_e5_pack6_call(uint32_t unused, uint32_t offset, uint32_t len)
    __attribute__((alias("fn_01e02d0a")));

/* 2. sub_01e02d3e (10_text1_tu00.S:5442) — synchronous OTA block read with retry */
uint32_t fn_01e02d3e(uint32_t arg0, void *dst, uint32_t len)
{
    volatile uint32_t *st_p = (volatile uint32_t *)(void *)(g_ram_38b0 + 108u);
    volatile uint32_t *got_p = (volatile uint32_t *)(void *)(g_ram_38b0 + 112u);
    volatile uint32_t *off_p = (volatile uint32_t *)(void *)(g_ram_38b0 + 104u);

    *st_p = 1u;
    *got_p = 0u;
    *(void **)(void *)(g_ram_38b0 + 116u) = dst;

    (void)fn_01e02d0a(arg0, *off_p, len);

    uint32_t got = *got_p;
    uint32_t st = *st_p;
    uint32_t retry = 0u;

    for (;;) {
        if (st == 0u && got == len) {
            if (len == 0xFFFFu) {
                return 0xFFFFu;
            }
            *off_p += len;
            return len;
        }
        uint32_t (*wait_cb)(uint32_t) =
            *(uint32_t (**)(uint32_t))(void *)(g_ram_38b0 + 124u);
        if (wait_cb == NULL) {
            return 0xFFFFu;
        }
        (void)wait_cb(0u);
        st = *st_p;
        got = *got_p;
        if (st == 0u && got == len) {
            continue;
        }
        uint32_t cur = retry & 0xFFu;
        retry++;
        if (cur > 3u) {
            return 0xFFFFu;
        }
    }
}

/* 3. tk5_pwr_mode_slot_apply (10_text1_tu00.S:5503) — complete OTA read/done wait */
void fn_01e02da8(uint32_t mode, const void *src, uint32_t len)
{
    volatile uint32_t *st_p = (volatile uint32_t *)(void *)(g_ram_38b0 + 108u);
    if (mode != *st_p) {
        return;
    }
    if (mode == 2u) {
        *st_p = 0u;
    } else if (mode == 1u) {
        void *dst = *(void **)(void *)(g_ram_38b0 + 116u);
        if (dst != NULL) {
            rom_memcpy(dst, src, len);
            *(volatile uint32_t *)(void *)(g_ram_38b0 + 112u) = len;
            *st_p = 0u;
        }
    }
    void (*post_cb)(uint32_t) =
        *(void (**)(uint32_t))(void *)(g_ram_38b0 + 128u);
    if (post_cb != NULL) {
        post_cb(0u);
    }
}
void tk5_pwr_mode_slot_apply(uint32_t mode, const void *src, uint32_t len)
    __attribute__((alias("fn_01e02da8")));

/* 4. sub_01e02dda (10_text1_tu00.S:5532) — schedule 50ms deferred notify slot */
void fn_01e02dda(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
    uint8_t *slot = g_ram_3cb0 + 240u;
    uint8_t flags = slot[18];
    if ((flags & 64u) == 0u) {
        return;
    }
    uint16_t tid = *(uint16_t *)(void *)(slot + 0u);
    if (tid != 0u) {
        fn_01e325a0((uint32_t)tid);
        *(uint16_t *)(void *)(slot + 0u) = 0u;
        flags = slot[18];
    }
    slot[17] = (uint8_t)a0;
    *(uint32_t *)(void *)(slot + 12u) = a1;
    *(uint32_t *)(void *)(slot + 4u) = a2;
    *(uint32_t *)(void *)(slot + 8u) = a3;
    slot[16] = (uint8_t)a4;
    slot[18] = (uint8_t)((flags & 208u) | 35u);
    *(uint16_t *)(void *)(slot + 0u) =
        (uint16_t)fn_01e32592(NULL, fn_01e0e4f8, 50u);
}

/* 5. sub_01e02e3a (10_text1_tu00.S:5571) — clear 08b4 state & kick mode-3 timer */
void fn_01e02e3a(void)
{
    if (g_ram_08b4[12] != 0u) {
        rom_memset(g_ram_08b4, 0, 16u);
        fn_01e02dda(0u, 3u, 0u, 0u, 0u);
    }
}

/* 6. sub_01e02e62 (10_text1_tu00.S:5596) — invoke g_ram_4a70+136 event hook */
void fn_01e02e62(uint32_t ev)
{
    void (*cb)(uint32_t) = *(void (**)(uint32_t))(void *)(g_ram_4a70 + 136u);
    if (cb != NULL) {
        cb(ev);
    }
}

/* 7. sub_01e02e74 (10_text1_tu00.S:5610) — flag g_ram_4400[341]=1 and emit ev 9 */
void fn_01e02e74(void)
{
    g_ram_4400[341] = 1u;
    fn_01e02e62(9u);
}

/* 8. sub_01e02e84 (10_text1_tu00.S:5622) — bind OTA post/wait callbacks */
void fn_01e02e84(void *post_cb, void *wait_cb)
{
    fn_01e02e3a();
    fn_01e02e74();
    *(void **)(void *)(g_ram_38b0 + 128u) = post_cb;
    *(void **)(void *)(g_ram_38b0 + 124u) = wait_cb;
}

/* 9. tk5_led_gated_op230 (10_text1_tu00.S:5655) — send RCSP 0xE6 OTA status rsp */
uint32_t fn_01e02eb6(uint32_t unused, uint32_t status)
{
    (void)unused;
    if (g_ram_38b0[140] == 0u) {
        return 0u;
    }
    uint8_t b = (uint8_t)status;
    return fn_01e0193c(230u, (uint32_t)g_ram_38b0[6], &b, 1u);
}
uint32_t tk5_led_gated_op230(uint32_t unused, uint32_t status)
    __attribute__((alias("fn_01e02eb6")));

/* 10. sub_01e02ede (10_text1_tu00.S:5680) — map OTA result code & send finish */
uint32_t fn_01e02ede(uint32_t err)
{
    uint32_t code;
    if ((int8_t)(err & 0xFFu) >= 0) {
        if (err == 0u) {
            code = 0x80u;
        } else if (err == 1u) {
            code = 3u;
        } else {
            code = 2u;
        }
    } else {
        uint32_t m = err & 0xFFFFFF7Fu;
        code = 0x80u;
        if (m <= 23u) {
            uint32_t bit = 1u << m;
            if ((bit & 1270u) != 0u) {
                code = 4u;
            } else if ((bit & 264u) != 0u) {
                code = 1u;
            } else if (m == 23u) {
                code = 9u;
            }
        }
    }

    volatile uint32_t *st_p = (volatile uint32_t *)(void *)(g_ram_38b0 + 108u);
    *st_p = 2u;

    if (*(void **)(void *)(g_ram_38b0 + 120u) != NULL) {
        (void)fn_01e02d0a(0u, 0u, 0u);
    }

    while (*st_p != 0u) {
        uint32_t (*wait_cb)(uint32_t) =
            *(uint32_t (**)(uint32_t))(void *)(g_ram_38b0 + 124u);
        if (wait_cb == NULL) {
            break;
        }
        if (wait_cb(0u) == 11u) {
            break;
        }
    }

    if (*(void **)(void *)(g_ram_38b0 + 132u) != NULL) {
        (void)fn_01e02eb6(0u, code & 0xFFu);
    }
    return 1u;
}

/* 11. sub_01e02f58 (10_text1_tu00.S:5742) — send RCSP 0xE8 32-bit BE status */
uint32_t fn_01e02f58(uint32_t unused, uint32_t val)
{
    (void)unused;
    uint8_t pkt[4];
    pkt[0] = (uint8_t)(val >> 24);
    pkt[1] = (uint8_t)(val >> 16);
    pkt[2] = (uint8_t)(val >> 8);
    pkt[3] = (uint8_t)val;
    return fn_01e01dac(232u, pkt, 4u, 1u);
}

/* 12. sub_01e02f8e (10_text1_tu00.S:5775) — post app_core cmd 7 (0 args) */
uint32_t fn_01e02f8e(void)
{
    return fn_01e0176a(7u, 0);
}

/* 13. sub_01e02f96 (10_text1_tu00.S:5785) — probe mnt/sdfile/app/exif bounds */
void fn_01e02f96(void)
{
    void *fp = fn_01e34288(ro_01e35fdb, ro_01e377df);
    if (fp != NULL) {
        uint32_t attr[9];
        rom_memset(attr, 0, sizeof(attr));
        fn_01e34376(fp, attr);
        *(uint32_t *)(void *)(g_ram_3ab0 + 348u) = fn_01e343ac(attr[2]);
        *(uint32_t *)(void *)(g_ram_3ab0 + 352u) = attr[1];
    } else {
        *(uint32_t *)(void *)(g_ram_3ab0 + 348u) = 0u;
        *(uint32_t *)(void *)(g_ram_3ab0 + 352u) = 0u;
    }
}

/* 14. sub_01e02fe8 (10_text1_tu00.S:5821) — read named entry from config.dat */
uint32_t fn_01e02fe8(const char *name, void *out_buf, uint32_t max_len,
                     uint16_t *out_len)
{
    uint32_t hdr_w[8];
    uint32_t ent_w[8];
    uint8_t *hdr = (uint8_t *)hdr_w;
    uint8_t *ent = (uint8_t *)ent_w;

    *out_len = 0u;
    void *fp = fn_01e34288(ro_01e35fc1, ro_01e377df);
    if (fp == NULL) {
        return 3u;
    }
    if (fn_01e343c0(fp, hdr, 32u) != 32u) {
        return 3u;
    }

    uint32_t off = 32u;
    uint32_t err = 0u;
    uint32_t i = 0u;
    uint32_t idx;

    for (;;) {
        uint32_t count = *(const uint16_t *)(const void *)(hdr + 12u);
        idx = i & 0xFFFFu;
        if (idx >= count) {
            break;
        }
        /* Exact stock seek argument order: (fp, 0, off) */
        (void)fn_01e343fe(fp, 0, (int32_t)off);
        if (fn_01e343c0(fp, ent, 32u) != 32u) {
            return 3u;
        }
        size_t n = rom_strlen(name);
        if (rom_memcmp(ent + 16u, name, n) == 0) {
            uint32_t ent_len = ent_w[2];
            err = 4u;
            if (max_len >= ent_len) {
                uint32_t ent_off = ent_w[1];
                *out_len = (uint16_t)ent_len;
                err = 0u;
                (void)fn_01e343fe(fp, (int32_t)ent_off, 0);
                uint32_t got = fn_01e343c0(fp, out_buf, ent_len);
                if (got != ent_w[2]) {
                    return 3u;
                }
            }
            break;
        }
        i++;
        off += 32u;
    }

    if ((uint32_t)*(const uint16_t *)(const void *)(hdr + 12u) == idx) {
        return 5u;
    }
    return err;
}

/* 15. sub_01e0309a (10_text1_tu00.S:5901) — write CRC-tagged exif slot if blank */
void fn_01e0309a(uint32_t id, const void *src, uint32_t len)
{
    uint16_t buf_h[386];
    uint8_t *buf = (uint8_t *)buf_h;

    if (id > 21u) {
        return;
    }
    const uint8_t *desc = ro_01e38090 + id * 6u;
    uint32_t max_payload = *(const uint16_t *)(const void *)(desc + 2u);
    if (max_payload < len) {
        return;
    }
    uint32_t exif_base = *(const uint32_t *)(const void *)(g_ram_3ab0 + 348u);
    uint32_t total_len = *(const uint16_t *)(const void *)(desc + 0u);
    uint32_t flash_off = *(const uint16_t *)(const void *)(desc + 4u);
    uint32_t flash_addr = exif_base + flash_off;

    fn_01e02528(buf, flash_addr, total_len);
    if (buf_h[0] != 0xFFFFu && buf_h[1] != 0xFFFFu) {
        return;
    }

    rom_memset(buf + 4u, 0, max_payload);
    rom_memcpy(buf + 4u, src, len);
    buf_h[1] = (uint16_t)len;
    buf_h[0] = (uint16_t)fn_01e01e62(buf + 4u, len);
    (void)fn_01e0251a(buf, flash_addr, total_len);
}

/* 16. tk5_wear_slot_init_02fe8 (10_text1_tu00.S:6009) — lazy-load ver_info BE u16 */
uint32_t fn_01e0316a(uint32_t idx)
{
    uint16_t *len_p = (uint16_t *)(void *)g_ram_24d6;
    if (*len_p == 0u) {
        (void)fn_01e02fe8(ro_01e35fef, g_ram_24d6 + 2u, 16u, len_p);
    }
    if (idx == 0u) {
        return ((uint32_t)g_ram_24d6[2] << 8) | (uint32_t)g_ram_24d6[3];
    }
    if (idx == 1u) {
        return ((uint32_t)g_ram_24d6[4] << 8) | (uint32_t)g_ram_24d6[5];
    }
    if (idx == 2u) {
        return ((uint32_t)g_ram_24d6[6] << 8) | (uint32_t)g_ram_24d6[7];
    }
    return 0xFFFFu;
}
uint32_t tk5_wear_slot_init_02fe8(uint32_t idx)
    __attribute__((alias("fn_01e0316a")));

/* 17. sub_01e031b0 (10_text1_tu00.S:6050) — copy into OTA handoff ctx+40 */
void *fn_01e031b0(void *dst, const void *src, uint32_t len)
{
    return rom_memcpy((uint8_t *)dst + 40u, src, len);
}

/* 18. sub_01e031b6 (10_text1_tu00.S:6059) — rebuild exif flash area before OTA */
void fn_01e031b6(void *ctx)
{
    fn_01e02f96();

    uint32_t exif_addr = *(const uint32_t *)(const void *)(g_ram_3ab0 + 348u);
    if (exif_addr == 0u) {
        (void)fn_01e031b0(ctx, &exif_addr, 4u);
        return;
    }

    uint32_t exif_size = *(const uint32_t *)(const void *)(g_ram_3ab0 + 352u);
    if ((exif_size >> 12) == 0u) {
        for (;;) {
        }
    }

    (void)fn_01e023bc(2u, exif_addr);

    for (uint32_t off = 0u; off < 80u; off += 16u) {
        const uint8_t *ent = ro_01e38040 + off;
        const char *key = *(const char *const *)(const void *)(ent + 0u);
        void *buf = *(void *const *)(const void *)(ent + 4u);
        uint32_t max_len = *(const uint16_t *)(const void *)(ent + 8u);
        uint16_t *out_len_p = *(uint16_t *const *)(const void *)(ent + 12u);

        (void)fn_01e02fe8(key, buf, max_len, out_len_p);
        uint32_t got_len = *out_len_p;

        if (rom_strcmp(key, ro_01e35fef) == 0) {
            fn_01e0309a(6u, buf, got_len);
        } else if (rom_strcmp(key, ro_01e35ff8) == 0) {
            fn_01e0309a(11u, buf, got_len);
        } else if (rom_strcmp(key, ro_01e36001) == 0) {
            fn_01e0309a(12u, buf, got_len);
        } else if (rom_strcmp(key, ro_01e3600f) == 0) {
            fn_01e0309a(13u, buf, got_len);
        } else if (rom_strcmp(key, ro_01e36018) == 0) {
            fn_01e0309a(14u, buf, got_len);
        }
    }

    const char *dev_name = (const char *)g_ram_0c1c;
    fn_01e0309a(4u, dev_name, (uint32_t)(uint16_t)rom_strlen(dev_name));
    fn_01e0309a(8u, g_ram_0c1c + 32u, 6u);

    uint32_t zero_word = 0u;
    fn_01e0309a(5u, &zero_word, 4u);
    fn_01e0309a(2u, dev_name, (uint32_t)(uint16_t)rom_strlen(dev_name));

    uint8_t bt_addr[6];
    fn_01e41a8a(bt_addr);

    uint16_t tmp_len = 0u;
    (void)fn_01e03126(&tmp_len);

    if (g_ram_3ea0[475] != 0u) {
        uint8_t adv_buf[31];
        rom_memset(adv_buf, 0, sizeof(adv_buf));
        uint32_t n0 = fn_01e06d28(adv_buf, 0u);
        bt_addr[0] = (uint8_t)(bt_addr[0] + 1u);
        fn_01e0309a(0u, adv_buf, n0 & 0xFFu);

        rom_memset(adv_buf, 0, sizeof(adv_buf));
        uint32_t n1 = fn_01e06d28(adv_buf, 1u);
        fn_01e0309a(1u, adv_buf, n1 & 0xFFu);
    } else {
        const void *p_adv = (const void *)(uintptr_t)fn_01e03148(&tmp_len);
        fn_01e0309a(0u, p_adv, (uint32_t)tmp_len);
        fn_01e0309a(1u, p_adv, (uint32_t)tmp_len);
    }

    fn_01e0309a(9u, bt_addr, 6u);

    if (*(const void *const *)(const void *)(g_ram_3ea0 + 44u) != NULL) {
        tmp_len = *(const uint16_t *)(const void *)(g_ram_3ea0 + 52u);
        const void *p10 = *(const void *const *)(const void *)(g_ram_3ea0 + 48u);
        fn_01e0309a(10u, p10, (uint32_t)tmp_len);
    } else {
        tmp_len = 0u;
        fn_01e0309a(10u, NULL, 0u);
    }

    fn_01e2c738(&tmp_len);
    fn_01e0309a(15u, g_ram_2340, (uint32_t)tmp_len);

    uint16_t ver_pair[2];
    ver_pair[0] = (uint16_t)fn_01e0316a(0u);
    ver_pair[1] = (uint16_t)fn_01e0316a(1u);
    fn_01e0309a(17u, ver_pair, 4u);

    uint8_t md5_buf[32];
    rom_memset(md5_buf, 0, sizeof(md5_buf));
    void *fp = fn_01e34288(ro_01e36021, ro_01e377df);
    if (fp != NULL) {
        (void)fn_01e343c0(fp, md5_buf, 32u);
        (void)fn_01e3444a(fp);
    }
    fn_01e0309a(18u, md5_buf, 32u);

    uint8_t ver_tag = 2u;
    fn_01e0309a(19u, &ver_tag, 1u);

    exif_addr = *(const uint32_t *)(const void *)(g_ram_3ab0 + 348u);
    (void)fn_01e031b0(ctx, &exif_addr, 4u);
}

/* 19. sub_01e033b2 (10_text1_tu00.S:6278) — soft reset thunk */
void fn_01e033b2(void)
{
    fn_01e0199c();
}

/* 20. sub_01e033b6 (10_text1_tu00.S:6286) — dispatch OTA reboot magic by mode */
void fn_01e033b6(void)
{
    uint8_t mode = g_ram_3ea0[440];
    uint32_t magic;
    if (mode == 0u) {
        magic = 23046u; /* 0x5A06 */
    } else if (mode == 1u) {
        magic = 23047u; /* 0x5A07 */
    } else {
        magic = 23052u; /* 0x5A0C */
    }
    fn_01e0270c(magic, fn_01e031b6, fn_01e033b2);
}

/* 21. tk5_pwr_opcode_copy16_then (10_text1_tu00.S:6308) — start OTA mode by msg */
void fn_01e033e6(uint32_t msg_type)
{
    uint32_t cfg[4];
    const void *src;
    if (msg_type == 0x40000Bu) {
        src = ro_01e381a0;
    } else if (msg_type == 0x400009u) {
        src = ro_01e38190;
    } else {
        return;
    }
    rom_memcpy(cfg, src, 16u);
    fn_01e43f36(cfg);
}
void tk5_pwr_opcode_copy16_then(uint32_t msg_type)
    __attribute__((alias("fn_01e033e6")));

/* 22 & 23. Cluster C13: sub_01e0341e + absorbed fragment sub_01e0343c
 * (10_text1_tu00.S:6338..6371) — toggle BLE adv/connection state for OTA */
void fn_01e0341e(uint32_t enable)
{
    if (enable != 0u) {
        g_ram_3ea0[55] = (uint8_t)((g_ram_3ea0[55] & 0xF0u) | 1u);
        fn_01e00df2();
        return;
    }
    fn_01e00d3c(0u);
    uint16_t handle = *(const uint16_t *)(const void *)(g_ram_38b0 + 58u);
    g_ram_3ea0[55] = (uint8_t)(g_ram_3ea0[55] & 0xF0u);
    if (handle != 0u) {
        fn_01e014e4((uint32_t)handle);
        rom_os_time_dly(1u);
    }
    fn_01e00ce0(0u, 2u, 0u);
}

/* Inert gate stub for absorbed Cluster C13 fragment fn_01e0343c */
void fn_01e0343c(void) {}

/* 24. sub_01e0346e (10_text1_tu00.S:6378) — tail-call thunk to fn_01e0341e */
void fn_01e0346e(uint32_t enable)
{
    fn_01e0341e(enable);
}

/* 25. sub_01e03470 (10_text1_tu00.S:6386) — CPU reset thunk */
void fn_01e03470(void)
{
    fn_0200587e();
}

/* 27. sub_01e034e0 (10_text1_tu00.S:6444) — copy 6-byte BT MAC into ctx+40 */
void fn_01e034e0(void *ctx)
{
    uint8_t addr[6];
    fn_01e41a8a(addr);
    (void)fn_01e031b0(ctx, addr, 6u);
}

/* 36. sub_01e035f4 (10_text1_tu00.S:6642) — stop BT controller & soft reset */
void fn_01e035f4(void)
{
    fn_01e41a96();
    fn_01e03470();
}

/* 26. sub_01e03474 (10_text1_tu00.S:6394) — OTA mode 0x5A09 state callback */
void fn_01e03474(uint32_t unused, uint32_t ev, const uint8_t *info)
{
    (void)unused;
    if (ev != 3u) {
        return;
    }
    uint32_t st = *(const uint32_t *)(const void *)(info + 0u);
    if (st == 1u) {
        fn_01e0346e(0u);
        uint8_t cnt = 255u;
        do {
            if (fn_01e2c73e() != 0u) {
                break;
            }
            rom_os_time_dly(2u);
            cnt++;
        } while (cnt < 6u);
        fn_01e03470();
    } else if (st == 0u && info[4] == 0u) {
        g_ram_38b0[148] = 1u;
        fn_01e0346e(0u);
        uint8_t cnt = 255u;
        do {
            if (fn_01e2c73e() != 0u) {
                break;
            }
            rom_os_time_dly(2u);
            cnt++;
        } while (cnt < 6u);
        fn_01e0270c(23049u, fn_01e034e0, fn_01e035f4);
    }
}

/* 28. sub_01e034fa (10_text1_tu00.S:6463) — free pool block & coalesce free list */
void fn_01e034fa(void *ptr)
{
    if (ptr == NULL) {
        return;
    }
    fn_02005860();

    uint8_t *blk = (uint8_t *)ptr - 16u;
    uint8_t *next = *(uint8_t **)(void *)(blk + 0u);
    uint8_t *prev = *(uint8_t **)(void *)(blk + 4u);
    uint8_t *pool = *(uint8_t **)(void *)(blk + 8u);

    *(uint8_t **)(void *)(next + 4u) = prev;
    *(uint8_t **)(void *)(prev + 0u) = next;

    *(uint16_t *)(void *)(blk + 8u) = *(uint16_t *)(void *)(blk + 12u);

    uint8_t *head = pool + 8u;
    uint8_t *cur = *(uint8_t **)(void *)(head + 0u);
    uint8_t *ins_before = head;

    while (cur != head) {
        if ((uintptr_t)cur > (uintptr_t)blk) {
            ins_before = cur;
            break;
        }
        uint32_t cur_sz = *(uint16_t *)(void *)(cur + 8u);
        if ((uintptr_t)cur + cur_sz > (uintptr_t)blk) {
            fn_02005864();
            return;
        }
        cur = *(uint8_t **)(void *)(cur + 0u);
    }

    uint8_t *ins_prev = *(uint8_t **)(void *)(ins_before + 4u);
    *(uint8_t **)(void *)(ins_before + 4u) = blk;
    *(uint8_t **)(void *)(blk + 0u) = ins_before;
    *(uint8_t **)(void *)(blk + 4u) = ins_prev;
    *(uint8_t **)(void *)(ins_prev + 0u) = blk;

    uint8_t *p = *(uint8_t **)(void *)(head + 0u);
    uint8_t *prev_c = NULL;
    while (p != head) {
        uint8_t *p_next = *(uint8_t **)(void *)(p + 0u);
        if (prev_c != NULL) {
            uint32_t prev_sz = *(uint16_t *)(void *)(prev_c + 8u);
            if ((uintptr_t)prev_c + prev_sz == (uintptr_t)p) {
                uint32_t p_sz = *(uint16_t *)(void *)(p + 8u);
                *(uint16_t *)(void *)(prev_c + 8u) = (uint16_t)(prev_sz + p_sz);
                uint8_t *p_prev = *(uint8_t **)(void *)(p + 4u);
                *(uint8_t **)(void *)(p_next + 4u) = p_prev;
                *(uint8_t **)(void *)(p_prev + 0u) = p_next;
                p = p_next;
                continue;
            }
        }
        prev_c = p;
        p = p_next;
    }

    fn_02005864();
}

/* 29. sub_01e03574 (10_text1_tu00.S:6529) — packet free thunk */
void fn_01e03574(void *pkt)
{
    fn_01e034fa(pkt);
}

/* 30. sub_01e03576 (10_text1_tu00.S:6537) — drain circular list & free nodes */
void fn_01e03576(void *q_v)
{
    uint8_t *q = (uint8_t *)q_v;
    uint8_t *cur = *(uint8_t **)(void *)(q + 0u);
    while (cur != q) {
        uint8_t *prev = *(uint8_t **)(void *)(cur + 4u);
        uint8_t *next = *(uint8_t **)(void *)(cur + 0u);
        *(uint8_t **)(void *)(next + 4u) = prev;
        *(uint8_t **)(void *)(prev + 0u) = next;
        *(uint8_t **)(void *)(cur + 0u) = cur;
        *(uint8_t **)(void *)(cur + 4u) = cur;
        fn_01e034fa(cur);
        cur = next;
    }
}

/* 31. sub_01e03596 (10_text1_tu00.S:6560) — NULL-guarded heap free */
void fn_01e03596(void *p)
{
    if (p != NULL) {
        fn_01e32b90(p);
    }
}

/* 32. tk5_algo_call_035a6 (10_text1_tu00.S:6572) — u16 timer delete thunk */
void fn_01e035a0(uint32_t id)
{
    fn_01e325a0(id & 0xFFFFu);
}
void tk5_algo_call_035a6(uint32_t id)
    __attribute__((alias("fn_01e035a0")));

/* 33. tk5_algo_obj_mode8_arm (10_text1_tu00.S:6583) — NULL-guarded heap free */
void fn_01e035a6(void *p)
{
    if (p != NULL) {
        fn_01e32b90(p);
    }
}
void tk5_algo_obj_mode8_arm(void *p)
    __attribute__((alias("fn_01e035a6")));

/* 34. sub_01e035b0 (10_text1_tu00.S:6597) — unlink node & fire empty owner cb */
uint32_t fn_01e035b0(void *node_v)
{
    uint8_t *node = (uint8_t *)node_v;
    uint8_t *next = *(uint8_t **)(void *)(node + 0u);
    uint8_t *prev = *(uint8_t **)(void *)(node + 4u);
    uint8_t *owner = *(uint8_t **)(void *)(node + 8u);

    *(uint8_t **)(void *)(next + 4u) = prev;
    *(uint8_t **)(void *)(prev + 0u) = next;
    *(uint8_t **)(void *)(node + 0u) = node;
    *(uint8_t **)(void *)(node + 4u) = node;

    if (*(uint8_t **)(void *)(owner + 0u) == owner) {
        uint32_t (*cb)(uint32_t) =
            *(uint32_t (**)(uint32_t))(void *)(owner + 12u);
        return cb((uint32_t)node[20]);
    }
    return 0u;
}

/* 35. sub_01e035d4 (10_text1_tu00.S:6622) — free all active blocks in pool */
void fn_01e035d4(void *pool_v)
{
    uint8_t *pool = (uint8_t *)pool_v;
    fn_02005860();
    uint8_t *cur = *(uint8_t **)(void *)(pool + 0u);
    while (cur != pool) {
        uint8_t *next = *(uint8_t **)(void *)(cur + 0u);
        fn_01e034fa(cur + 16u);
        cur = next;
    }
    fn_02005864();
}

/* 38. sub_01e0362c (10_text1_tu00.S:6684) — wipe IRQ/core banks & kick 0x1BE200 */
void fn_01e0362c(void)
{
    volatile uint32_t *sys = AC632N_MMIO_PTR(uint32_t, 0x001BE200u);
    volatile uint32_t *lock = AC632N_MMIO_PTR(uint32_t, 0x001B03FCu);

    sys[7] = 0u;
    sys[6] = 0x01FFFFFFu;
    sys[9] = 0u;
    sys[8] = 0x01FFFFFFu;

    while ((*lock & 1u) == 0u) {
        *lock = 231u;
    }

    for (uint32_t i = 0u; i < 3u; i++) {
        AC632N_MMIO_PTR(uint32_t, 0x001B0300u)[i] = 0u;
        AC632N_MMIO_PTR(uint32_t, 0x001B0340u)[i] = 0u;
        AC632N_MMIO_PTR(uint32_t, 0x001B0380u)[i] = 0u;
        AC632N_MMIO_PTR(uint32_t, 0x001B03C0u)[i] = 0u;
    }

    while ((*lock & 1u) != 0u) {
        *lock = 231u;
    }

    sys[0] = 3u;
}

/* 39. sub_01e0368c (10_text1_tu00.S:6726) — run non-bredr shutdown hooks & jump */
void fn_01e0368c(void)
{
    fn_01e41a96();

    uintptr_t cur = (uintptr_t)ro_01e35f88;
    const uintptr_t end = (uintptr_t)ro_01e35f90;
    while (cur < end) {
        const char *name = *(const char *const *)cur;
        size_t n = rom_strlen(ro_01e36038);
        if (rom_memcmp(ro_01e36038, name, n) != 0) {
            void (*cb)(void) = *(void (*const *)(void))(cur + 4u);
            cb();
        }
        cur += 8u;
    }

    if (fn_01e42638() == 0) {
        fn_01e0362c();
        fn_01e005a8(2u);
        fn_01e42c94();
    }
}

/* 37. sub_01e035fe (10_text1_tu00.S:6653) — OTA mode 0x5A05 state callback */
void fn_01e035fe(uint32_t unused, uint32_t ev, const uint8_t *info)
{
    (void)unused;
    if (ev != 3u) {
        return;
    }
    uint32_t st = *(const uint32_t *)(const void *)(info + 0u);
    if (st == 1u) {
        fn_01e03470();
    } else if (st == 0u && info[4] == 0u) {
        fn_01e0270c(23045u, (void (*)(void *))(void *)fn_01e0362a, fn_01e0368c);
    }
}

/* 40. sub_01e036e8 (10_text1_tu00.S:6776) — initcall: init OTA runtime & bind */
uint32_t fn_01e036e8(void)
{
    fn_01e43f80();
    fn_01e3ca18();
    return 0u;
}

/* 41. tk5_algo_slot_3ab0_bind (10_text1_tu00.S:6788) — OTA state cb wrapper */
void fn_01e036f6(void *ctx_v, uint32_t ev, void *arg)
{
    uint8_t *ctx = (uint8_t *)ctx_v;
    void *inner = *(void **)(void *)(ctx + 0u);

    if (ev == 1u) {
        rom_memset(g_ram_3cc8, 0, 12u);
        g_ram_38b0[7] = 1u;
    } else if (ev == 2u) {
        rom_memcpy(g_ram_3cc8, arg, 12u);
    }

    void (*cb)(void *, uint32_t, void *) =
        *(void (**)(void *, uint32_t, void *))(void *)(ctx + 4u);
    if (cb != NULL) {
        cb(inner, ev, arg);
    }

    if (ev == 3u) {
        g_ram_38b0[7] = 0u;
    }
}
void tk5_algo_slot_3ab0_bind(void *ctx_v, uint32_t ev, void *arg)
    __attribute__((alias("fn_01e036f6")));

/* 42. sub_01e03744 (10_text1_tu00.S:6829) — validate & consume SRAM OTA handoff */
uint32_t fn_01e03744(void)
{
    uint32_t crc = fn_01e01e62(g_ram_fb60 + 10u, 78u);
    uint32_t mode = 23040u; /* 0x5A00 */
    if (crc != 0u && crc == *(const uint16_t *)(const void *)(g_ram_fb60 + 8u)) {
        mode = *(const uint16_t *)(const void *)(g_ram_fb60 + 12u);
    }
    uint32_t hi = *(const uint16_t *)(const void *)(g_ram_fb60 + 14u);
    *(uint32_t *)(void *)(g_ram_38b0 + 152u) = (mode & 0xFFFFu) | (hi << 16);
    rom_memset(g_ram_fb60 + 8u, 0, 80u);
    return mode;
}

/* 43. sub_01e0379a (10_text1_tu00.S:6873) — CCCD lookup thunk */
uint32_t fn_01e0379a(uint32_t conn_handle, uint32_t att_handle)
{
    return fn_01e2c03c(conn_handle, att_handle);
}

/* 44. sub_01e0379e (10_text1_tu00.S:6881) — periodic 5-byte BLE test notify */
void fn_01e0379e(void)
{
    uint8_t *buf = (uint8_t *)fn_01e32b3a(9u);
    if (buf != NULL) {
        rom_memset(buf, 0, 9u);
        buf[0] = g_ram_0841[0];
        buf[1] = 0u;

        uint8_t *pkt = *(uint8_t **)(void *)g_ram_3c78;
        pkt[0] = 0u;
        pkt[1] = buf[0];
        pkt[2] = 0u;
        pkt[3] = 0u;
        pkt[4] = 255u;

        uint32_t avail = 0u;
        uint32_t conn = *(const uint16_t *)(const void *)(g_ram_38b0 + 62u);
        (void)fn_01e2c338(28u, 2u, conn, &avail);
        if (avail >= 5u) {
            conn = *(const uint16_t *)(const void *)(g_ram_38b0 + 62u);
            if (fn_01e0379a(conn, 65534u) != 0u) {
                /* Stock r1=65534 survives fn_01e2c03c, then r1 += -3 => 65531 */
                (void)fn_01e01526(conn, 65531u, pkt, 5u, 0u);
            }
        }
    }
    fn_01e32b90(buf);
    g_ram_0841[0] = (uint8_t)(g_ram_0841[0] + 1u);
}

/* 45. sub_01e0382c (10_text1_tu00.S:6944) — stop timer id in g_ram_38b0+156 */
void fn_01e0382c(void)
{
    fn_01e32590((uint32_t)*(const uint16_t *)(const void *)(g_ram_38b0 + 156u));
}

/* 46. sub_01e03842 (10_text1_tu00.S:6963) — build BLE device name + MAC tail */
void fn_01e03842(void)
{
    uint8_t addr[6];
    char name_tmp[29];
    fn_01e41a8a(addr);
    rom_strcpy(name_tmp, (const char *)g_ram_0c1c);
    (void)fn_01e352c6((char *)g_ram_42ea, ro_01e3647e, name_tmp,
                      (uint32_t)addr[1], (uint32_t)addr[0]);
}

/* 47. tk5_pack_u24 (10_text1_tu00.S:6997) — BLE debug printf with 10us retry */
void fn_01e03886(const char *fmt, ...)
{
    char buf[256];
    va_list ap;

    va_start(ap, fmt);
    int n = fn_01e352e4(buf, 256, fmt, (void *)ap);
    va_end(ap);

    if (*(const uint32_t *)(const void *)(g_ram_4240 + 96u) != 2u) {
        return;
    }
    if (fn_01e0387a() != 0u) {
        return;
    }

    uint32_t len = (uint32_t)n & 0xFFFFu;
    if (len == 0u || len > 255u) {
        return;
    }

    volatile uint32_t *tmr0 = AC632N_MMIO_PTR(uint32_t, AC632N_MMIO_TIMER0_BASE);
    uint32_t attempts = 10u;

    for (;;) {
        if (g_ram_38b0[22] != 0u) {
            if (fn_01e2c338(10u, 4u, 23u, buf, len, 1u) == 0) {
                return;
            }
        }
        attempts--;
        if (attempts == 0u) {
            return;
        }

        tmr0[0] = AC632N_TMR_CON_CLR_PND;
        tmr0[1] = 0u;
        int32_t sysclk = *(const volatile int32_t *)(const void *)g_ram_5610;
        tmr0[2] = (uint32_t)((sysclk / 1000000) * 10);
        tmr0[0] = AC632N_TMR_CON_EN;
        while ((int16_t)(tmr0[0] & 0xFFFFu) >= 0) {
        }
        tmr0[0] = AC632N_TMR_CON_CLR_PND;
    }
}
void tk5_pack_u24(const char *fmt, ...)
    __attribute__((alias("fn_01e03886")));

#else
typedef int tk5_board_sys_host_stub_t;
#endif /* TK5_HOST_TEST */
