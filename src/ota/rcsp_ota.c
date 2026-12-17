/* TK5 RCSP OTA Transport, Mutual Auth, Flash Erase/Write & Task Loop
 * (Slice S02 of asm/reloc/10_text1_tu00.S, lines 2393..5391).
 *
 * Dissolves all 52 unreplaced gates in 0x01e01526..0x01e02ce2 (2,134 insns):
 *   fn_01e01526 (+ alias tk5_i2c_call_2c384), fn_01e01576, fn_01e015da,
 *   fn_01e015ec (+ absorbed C08 fn_01e01602),
 *   fn_01e01606 (+ alias tk5_rcsp_auth_device),
 *   fn_01e01700, fn_01e0170a,
 *   fn_01e0171c (+ absorbed C09 fn_01e01750),
 *   fn_01e01756 (+ absorbed C10 fn_01e01764, alias tk5_rcsp_ota_rx_append),
 *   fn_01e0176a (varargs),
 *   fn_01e017d2 (+ alias tk5_rcsp_ota_half_install),
 *   fn_01e01802, fn_01e0184a, fn_01e01872, fn_01e0193c, fn_01e0199c,
 *   fn_01e019a0, fn_01e01d68,
 *   fn_01e01d96 (+ alias tk5_rcsp_ota_half_arm),
 *   fn_01e01dac (+ alias tk5_pwr_e5_send6),
 *   fn_01e01e14,
 *   fn_01e01e62 (+ alias tk5_algo_call_35320),
 *   fn_01e01e9a,
 *   fn_01e01ef2 (+ absorbed C11 fn_01e01f0c),
 *   fn_01e01f10 (+ alias tk5_fatfs_flash_mark_apply),
 *   fn_01e02040 (+ alias tk5_fuel_call_01f10),
 *   fn_01e020d0 (+ alias tk5_fuel_rom_memset_04da2),
 *   fn_01e0214e, fn_01e0219c, fn_01e021ea, fn_01e02314, fn_01e02374,
 *   fn_01e023bc (+ alias tk5_fatfs_flash_mark_bank),
 *   fn_01e023e4,
 *   fn_01e024f2 (+ alias tk5_fatfs_mode_mask_apply),
 *   fn_01e0251a, fn_01e02528, fn_01e02536, fn_01e0259a, fn_01e026d6,
 *   fn_01e026fc, fn_01e0270c, fn_01e027dc, fn_01e0290a, fn_01e02938,
 *   fn_01e02a06 (+ absorbed C12 fn_01e02cce), fn_01e02ce2.
 *
 * (Already replaced in src/power/fuel_lut.c: fn_01e015a2, fn_01e015ae,
 *  fn_01e015ba, fn_01e015be, fn_01e015ca, fn_01e015ce, fn_01e01994,
 *  fn_01e01d62, fn_01e01d64, fn_01e01d66, fn_01e01d90, fn_01e01d92,
 *  fn_01e01e18, fn_01e0209e, fn_01e028f6;
 *  in src/storage/userlog_geom.c: fn_01e023ae.)
 */

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

#include "ac632n/mmio.h"
#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

#define RCSP_CSYNC() __asm__ volatile("csync" ::: "memory")

/* Rodata strings & tables (asm/reloc/20_rodata.S) */
extern const char     ro_01e378a8[]; /* "app_core" */
extern const char     ro_01e37933[]; /* "LOADER.BIN" */
extern const uint8_t  ro_01e38174[]; /* OTA update ops table */
extern const uint32_t ro_01e39094[]; /* Flash erase address masks (64K/4K/256B) */
extern const uint32_t ro_01e390a0[]; /* Flash erase ioctl cmds (201/200/204) */

/* External C / asm callees */
extern uint32_t fn_01e015ce(void);
extern uint32_t fn_01e01994(uint32_t v);
extern void     fn_01e01e18(uint32_t seed, void *buf, uint32_t len, uint32_t off);
extern uint32_t fn_01e0209e(void);
extern void     fn_01e023ae(void);
extern uint32_t fn_01e02d0a(uint32_t unused, uint32_t offset, uint32_t len);
extern void     fn_01e02da8(uint32_t mode, const void *src, uint32_t len);
extern void     fn_01e02e9c(uint32_t unused, uint32_t mode, void *obj);
extern void     fn_01e02eb6(uint32_t a0, uint32_t a1);
extern uint32_t fn_01e02f8e(void);
extern void     fn_01e031b6(void *ctx);
extern void     fn_01e033b2(void);
extern void     fn_01e033b6(void);
extern uint32_t fn_01e03782(void);

extern int32_t  fn_01e2c338(uint32_t cmd, uint32_t argc, uint32_t conn_handle,
                            uint32_t att_handle, const void *data, uint32_t len,
                            uint32_t op_type);
extern uint32_t fn_01e2c676(void);
extern void     fn_01e2c6be(void *out_mac);
extern uint32_t fn_01e2c6f6(void);
extern uint32_t fn_01e2c72a(void);

extern uint32_t fn_01e3253c(void *priv, void (*cb)(void), uint32_t period);
extern void     fn_01e32590(uint32_t id);
extern uint32_t fn_01e32592(void *priv, void (*cb)(void), uint32_t period);
extern void    *fn_01e32b3a(uint32_t size);
extern void    *fn_01e32b44(uint32_t size);
extern void     fn_01e32b90(void *ptr);
extern void     fn_01e32cce(void);

extern uint32_t fn_01e33b18(void *cbuf, const void *buf, uint32_t len);
extern uint32_t fn_01e33b9c(void *cbuf, uint32_t lim);
extern uint32_t fn_01e33bb2(void *cbuf, void *dst, uint32_t len);
extern void     fn_01e33c00(void *cbuf, uint32_t len);
extern void     fn_01e34080(void *ptr);
extern void    *fn_01e34166(void *arena, uint32_t size);
extern int32_t  fn_01e3426e(uint32_t addr, uint32_t len);
extern uint32_t fn_01e34272(void);

extern void     fn_01e42634(void *buf);
extern void     fn_01e42b9a(const void *addr, const void *rand_in,
                            const void *key, void *out);
extern void     fn_01e43f36(const void *cfg);

extern void     fn_02005860(void);
extern void     fn_02005864(void);
extern void     fn_0200587e(void);
extern uint32_t fn_02005cb6(void *dst, uint32_t addr, uint32_t len);
extern uint32_t fn_02005cfc(uint32_t addr);
extern void     fn_02005d7c(void);
extern int32_t  fn_02005ec8(uint32_t cmd, uint32_t arg);
extern void     fn_02005fa4(uint32_t addr, uint32_t len);
extern void     fn_02005ff4(const void *src, uint32_t addr, uint32_t len);

/* Forward declarations within this TU */
int32_t  fn_01e01526(uint32_t conn_handle, uint32_t att_handle,
                     const void *data, uint32_t len, uint32_t op_type);
void     fn_01e015da(const void *rand_in, void *out);
uint32_t fn_01e015ec(uint32_t unused, const void *buf, uint32_t len);
void     fn_01e01606(const uint8_t *pkt);
int      fn_01e01700(void);
void     fn_01e0170a(void);
void     fn_01e0171c(const uint8_t *buf, uint32_t len);
void     fn_01e01756(uint32_t unused, const uint8_t *buf, uint32_t len);
int32_t  fn_01e0176a(uint32_t cmd, int32_t argc, ...);
void     fn_01e017d2(uint32_t enable, uint32_t period);
uint32_t fn_01e0184a(uint8_t *dst, uint32_t off, uint32_t tag,
                     const void *val, uint32_t len);
uint32_t fn_01e01872(uint8_t *queue, uint32_t opcode, uint32_t is_cmd,
                     uint32_t need_rsp, const void *hdr, uint32_t hdr_len,
                     const void *payload, uint32_t payload_len);
uint32_t fn_01e0193c(uint32_t opcode, uint32_t seq, const void *buf,
                     uint32_t len);
void     fn_01e0199c(void);
void     fn_01e01d96(void);
uint32_t fn_01e01dac(uint32_t opcode, const void *buf, uint32_t len,
                     uint32_t need_rsp);
uint32_t fn_01e01e62(const void *buf, uint32_t len);
uint32_t fn_01e01e9a(void *dst, uint32_t len, uint32_t addr);
int32_t  fn_01e01f10(uint32_t cmd, void *arg);
void     fn_01e02040(uint8_t *slot);
int32_t  fn_01e020d0(const void *src, uint32_t len, uint32_t addr);
void     fn_01e0214e(void);
void     fn_01e0219c(uint32_t dst_addr, uint32_t src_addr, uint32_t len);
void     fn_01e021ea(void);
uint32_t fn_01e023bc(uint32_t kind, uint32_t addr);
void     fn_01e023e4(uint32_t addr, uint32_t len);
uint32_t fn_01e02536(const uint8_t *hdr, uint32_t *out_offset);
void     fn_01e026d6(uint32_t magic);
uint32_t fn_01e026fc(void);
void     fn_01e0270c(uint32_t magic, void (*prep_cb)(void *),
                     void (*reset_cb)(uint32_t));
int32_t  fn_01e027dc(uint32_t cmd, int32_t argc, const uint32_t *argv);
uint32_t fn_01e02938(uint8_t *dst, uint8_t **out_rx);
void     fn_01e02a06(void);

/* 1. tk5_i2c_call_2c384 / sub_01e01526 (10_text1_tu00.S:2398) — ATT notify/send */
int32_t fn_01e01526(uint32_t conn_handle, uint32_t att_handle,
                    const void *data, uint32_t len, uint32_t op_type)
{
    uint32_t val_w[1];
    const void *send_ptr = data;
    uint32_t send_len = len;
    uint32_t send_op = op_type;

    if (conn_handle == 0u) {
        return -95;
    }
    if (op_type == 4u) {
        *(uint16_t *)(void *)val_w = 21922u;
        send_ptr = val_w;
        send_len = 2u;
        send_op = 4u;
    } else if (op_type == 3u) {
        *(uint16_t *)(void *)val_w = 21921u;
        send_ptr = val_w;
        send_len = 2u;
        send_op = 3u;
    }
    return fn_01e2c338(26u, 5u, conn_handle, att_handle, send_ptr, send_len,
                       send_op);
}
extern int32_t tk5_i2c_call_2c384(uint32_t conn_handle, uint32_t att_handle,
                                  const void *data, uint32_t len,
                                  uint32_t op_type)
    __attribute__((alias("fn_01e01526")));

/* 2. sub_01e01576 (10_text1_tu00.S:2445) — RCSP BLE notify wrapper */
int32_t fn_01e01576(uint32_t unused, const void *data, uint32_t len)
{
    (void)unused;
    uint32_t conn = *(const uint16_t *)(const void *)(g_ram_3ea0 + 64u);
    if (conn == 0u) {
        return -98;
    }
    uint32_t att = *(const uint16_t *)(const void *)(g_ram_3ea0 + 66u);
    if (att == 0u) {
        return -98;
    }
    uint32_t op = (uint32_t)g_ram_3ea0[68];
    return fn_01e01526(conn, att, data, len, op);
}

/* 3. sub_01e015da (10_text1_tu00.S:2530) — RCSP auth E1 crypto transform */
void fn_01e015da(const void *rand_in, void *out)
{
    fn_01e42b9a(g_ram_0b4e, rand_in, g_ram_0b4e + 66u, out);
}

/* 4. sub_01e015ec (10_text1_tu00.S:2542, absorbing C08 fn_01e01602) — auth TX */
uint32_t fn_01e015ec(uint32_t unused, const void *buf, uint32_t len)
{
    (void)unused;
    uint8_t *ops = *(uint8_t **)(void *)(g_ram_3ea0 + 416u);
    if (ops == NULL) {
        /* Absorbed C08 fn_01e01602 */
        return 0u;
    }
    uint32_t (*send_fn)(uint32_t, const void *, uint32_t) =
        *(uint32_t (**)(uint32_t, const void *, uint32_t))(void *)(ops + 12u);
    return send_fn(0u, buf, len);
}

/* 6. tk5_rcsp_auth_device / sub_01e01606 (10_text1_tu00.S:2566) — RCSP auth SM */
void fn_01e01606(const uint8_t *pkt)
{
    uint32_t enc_w[4];
    uint32_t chal_w[4];
    uint32_t out_w[5];
    uint32_t pass_w[2];
    uint8_t *enc = (uint8_t *)enc_w;
    uint8_t *chal = (uint8_t *)chal_w;
    uint8_t *out = (uint8_t *)out_w;
    uint8_t *pass = (uint8_t *)pass_w;
    uint8_t type = pkt[0];
    const uint8_t *p = pkt + 1u;

    if (type == 2u) {
        uint32_t tag = (uint32_t)p[0] |
                       ((uint32_t)p[1] << 8) |
                       ((uint32_t)p[2] << 16) |
                       ((uint32_t)p[3] << 24);
        if (tag != 1936941424u) {
            return;
        }
        g_ram_38b0[36] |= 1u;
        fn_01e42634(chal);
        out[0] = 0u;
        rom_memcpy(out + 1u, chal, 16u);
        if (*(void **)(void *)(g_ram_3ab0 + 76u) != NULL) {
            (void)fn_01e015ec(0u, out, 17u);
        }
        fn_01e015da(chal, g_ram_3d64);
    } else if (type == 1u) {
        if (rom_memcmp(p, g_ram_3d64, 16u) != 0) {
            g_ram_3ab0[80] = 0u;
            return;
        }
        g_ram_38b0[36] |= 2u;
        pass[0] = 2u;
        pass[1] = 112u; /* 'p' */
        pass[2] = 97u;  /* 'a' */
        pass[3] = 115u; /* 's' */
        pass[4] = 115u; /* 's' */
        if (*(void **)(void *)(g_ram_3ab0 + 76u) != NULL) {
            (void)fn_01e015ec(0u, pass, 5u);
        }
        g_ram_3ab0[80] = 1u;
    } else if (type == 0u) {
        rom_memcpy(chal, p, 16u);
        fn_01e015da(chal, enc);
        out[0] = 1u;
        rom_memcpy(out + 1u, enc, 16u);
        if (*(void **)(void *)(g_ram_3ab0 + 76u) != NULL) {
            (void)fn_01e015ec(0u, out, 17u);
        }
    }
}
extern void tk5_rcsp_auth_device(const uint8_t *pkt)
    __attribute__((alias("fn_01e01606")));

/* 7. sub_01e01700 (10_text1_tu00.S:2675) — post RCSP worker semaphore */
int fn_01e01700(void)
{
    return rom_os_sem_post(g_ram_4100);
}

/* 8. sub_01e0170a (10_text1_tu00.S:2684) — wake RCSP task if active */
void fn_01e0170a(void)
{
    uint8_t *ctx = *(uint8_t **)(void *)(g_ram_3ab0 + 88u);
    if (ctx[24] != 0u) {
        (void)fn_01e01700();
    }
}

/* 9. sub_01e0171c (10_text1_tu00.S:2699, absorbing C09 fn_01e01750) — RX cbuf */
void fn_01e0171c(const uint8_t *buf, uint32_t len)
{
    if (fn_01e015ce() == 0u) {
        /* Absorbed C09 fn_01e01750 */
        fn_01e01606(buf);
        return;
    }
    uint8_t *ctx = *(uint8_t **)(void *)(g_ram_3ab0 + 88u);
    if (ctx[24] == 0u) {
        return;
    }
    uint8_t *rx = *(uint8_t **)(void *)(g_ram_3ab0 + 84u);
    uint8_t *cbuf = rx + 8u;
    if (fn_01e33b9c(cbuf, len) >= len) {
        (void)fn_01e33b18(cbuf, buf, len);
    }
    fn_01e0170a();
}

/* 11. tk5_rcsp_ota_rx_append / sub_01e01756 (10_text1_tu00.S:2739, C10) */
void fn_01e01756(uint32_t unused, const uint8_t *buf, uint32_t len)
{
    (void)unused;
    if (fn_01e015ce() == 0u) {
        /* Absorbed C10 fn_01e01764 */
        fn_01e01606(buf);
        return;
    }
    fn_01e0171c(buf, len);
}
extern void tk5_rcsp_ota_rx_append(uint32_t unused, const uint8_t *buf,
                                   uint32_t len)
    __attribute__((alias("fn_01e01756")));

/* 13. sub_01e0176a (10_text1_tu00.S:2765) — varargs app_core OTA msg poster */
int32_t fn_01e0176a(uint32_t cmd, int32_t argc, ...)
{
    int32_t msg[8];
    va_list ap;

    rom_memset(msg, 0, sizeof(msg));
    va_start(ap, argc);
    if (argc > 5) {
        va_end(ap);
        return 0;
    }

    msg[0] = (int32_t)(uintptr_t)fn_01e027dc;
    msg[2] = (int32_t)cmd;
    for (int32_t i = 0; i < argc; i++) {
        msg[3 + i] = va_arg(ap, int32_t);
    }
    va_end(ap);

    int32_t post_argc;
    if (argc <= 1) {
        msg[1] = 3;
        post_argc = 6;
    } else {
        msg[1] = argc + 1;
        post_argc = argc + 3;
    }
    return rom_os_taskq_post_type(ro_01e378a8, 3145728, post_argc, msg);
}

/* 14. tk5_rcsp_ota_half_install / sub_01e017d2 (10_text1_tu00.S:2818) */
void fn_01e017d2(uint32_t enable, uint32_t period)
{
    uint16_t *slot = (uint16_t *)(void *)(g_ram_3ea0 + 472u);
    uint32_t cur = *slot;
    if (enable != 0u) {
        if (cur == 0u) {
            *slot = (uint16_t)fn_01e3253c(NULL, fn_01e01d96, period);
        }
    } else if (cur != 0u) {
        fn_01e32590(cur);
        *slot = 0u;
    }
}
extern void tk5_rcsp_ota_half_install(uint32_t enable, uint32_t period)
    __attribute__((alias("fn_01e017d2")));

/* 15. sub_01e01802 (10_text1_tu00.S:2846) — RCSP transport status callback */
void fn_01e01802(uint32_t unused, uint32_t status)
{
    (void)unused;
    *(uint32_t *)(void *)(g_ram_3ea0 + 412u) = status;
    if (status == 5u) {
        if (g_ram_38b0[136] != 0u) {
            uint8_t *ops = *(uint8_t **)(void *)(g_ram_3ea0 + 416u);
            void (*cb)(uint32_t, uint32_t) =
                *(void (**)(uint32_t, uint32_t))(void *)(ops + 0u);
            if (cb != NULL) {
                cb(0u, 0u);
            }
        }
        fn_01e017d2(0u, 0u);
    } else if (status == 4u) {
        fn_01e017d2(0u, 0u);
    } else if (status == 2u) {
        if (g_ram_38b0[136] != 0u) {
            (void)fn_01e0176a(7u, 0);
        }
    }
}

/* 16. sub_01e0184a (10_text1_tu00.S:2881) — append L-T-V entry to 256B buf */
uint32_t fn_01e0184a(uint8_t *dst, uint32_t off, uint32_t tag,
                     const void *val, uint32_t len)
{
    uint32_t next = off + 2u;
    if (next + len > 256u) {
        return 0u;
    }
    dst[off] = (uint8_t)(len + 1u);
    dst[off + 1u] = (uint8_t)tag;
    rom_memcpy(dst + next, val, len);
    return (len + 2u) & 0xFFu;
}

/* 17. sub_01e01872 (10_text1_tu00.S:2906) — frame & enqueue RCSP packet */
uint32_t fn_01e01872(uint8_t *queue, uint32_t opcode, uint32_t is_cmd,
                     uint32_t need_rsp, const void *hdr, uint32_t hdr_len,
                     const void *payload, uint32_t payload_len)
{
    uint8_t *ctx = *(uint8_t **)(void *)(g_ram_3ab0 + 88u);
    if (ctx[24] == 0u) {
        return 4u;
    }
    uint32_t total = hdr_len + payload_len;
    if (total > 120u) {
        return 1u;
    }
    uint8_t *node = (uint8_t *)fn_01e34166(*(void **)(void *)queue, total + 28u);
    if (node == NULL) {
        return 2u;
    }

    uint8_t *pkt = node + 20u;
    *(uint8_t **)(void *)(node + 8u) = pkt;
    node[16] = 0u;
    pkt[0] = 254u;
    pkt[1] = 220u;
    pkt[2] = 186u;

    uint32_t flags = opcode;
    if (is_cmd != 0u) {
        flags |= 0x8000u;
    }
    if (need_rsp != 0u) {
        flags |= 0x4000u;
    }
    pkt[3] = (uint8_t)(flags >> 8);
    pkt[4] = (uint8_t)flags;

    uint32_t total16 = total & 0xFFFFu;
    pkt[5] = (uint8_t)(total16 >> 8);
    pkt[6] = (uint8_t)total;

    rom_memcpy(pkt + 7u, hdr, hdr_len);
    rom_memcpy(pkt + 7u + hdr_len, payload, payload_len);
    pkt[7u + total16] = 239u;

    ctx = *(uint8_t **)(void *)(g_ram_3ab0 + 88u);
    rom_os_mutex_pend(ctx + 120u, 0);

    uint8_t *head = queue + 4u;
    uint8_t *tail = *(uint8_t **)(void *)(queue + 8u);
    *(uint8_t **)(void *)(queue + 8u) = node;
    *(uint8_t **)(void *)(node + 0u) = head;
    *(uint8_t **)(void *)(node + 4u) = tail;
    *(uint8_t **)(void *)(tail + 0u) = node;

    ctx = *(uint8_t **)(void *)(g_ram_3ab0 + 88u);
    rom_os_mutex_post(ctx + 120u);
    fn_01e0170a();
    return 0u;
}

/* 18. sub_01e0193c (10_text1_tu00.S:2994) — send RCSP response frame */
uint32_t fn_01e0193c(uint32_t opcode, uint32_t seq, const void *buf,
                     uint32_t len)
{
    uint32_t hdr_w[1];
    uint8_t *hdr = (uint8_t *)hdr_w;
    uint8_t *ctx = *(uint8_t **)(void *)(g_ram_3ab0 + 88u);

    if (ctx[24] == 0u) {
        return 4u;
    }
    uint8_t *ops = *(uint8_t **)(void *)(ctx + 36u);
    uint32_t (*can_send)(void *) =
        *(uint32_t (**)(void *))(void *)(ops + 4u);
    if (can_send != NULL) {
        if (can_send(*(void **)(void *)ops) == 0u) {
            return 3u;
        }
        ctx = *(uint8_t **)(void *)(g_ram_3ab0 + 88u);
    }

    hdr[0] = 0u;
    hdr[1] = (uint8_t)seq;
    return fn_01e01872(ctx + 12u, opcode, 0u, 0u, hdr, 2u, buf, len);
}

/* 19. sub_01e0199c (10_text1_tu00.S:3052) — CPU reset thunk */
void fn_01e0199c(void)
{
    fn_0200587e();
}

/* 20. sub_01e019a0 (10_text1_tu00.S:3060) — RCSP command-with-response handler */
void fn_01e019a0(uint32_t unused, uint32_t opcode, uint32_t seq,
                 const uint8_t *data, uint32_t len)
{
    (void)unused;
    uint32_t resp_w[64];
    uint32_t tmp_w[4];
    uint8_t *resp = (uint8_t *)resp_w;
    uint8_t *tmp = (uint8_t *)tmp_w;
    uint8_t *s3ea0 = g_ram_3ea0;

    if (*(uint32_t *)(void *)(s3ea0 + 412u) != 33u) {
        uint8_t *ops = *(uint8_t **)(void *)(s3ea0 + 416u);
        void (*cb)(uint32_t, uint32_t) =
            *(void (**)(uint32_t, uint32_t))(void *)(ops + 0u);
        if (cb != NULL) {
            cb(0u, 0u);
        }
        *(uint32_t *)(void *)(s3ea0 + 412u) = 33u;
    }

    if (opcode == 3u) {
        s3ea0[441] = data[4];
        uint32_t b3 = data[3];
        uint32_t b2 = data[2];
        uint32_t b1 = data[1];
        uint32_t off = 0u;

        if ((b3 & 1u) != 0u) {
            tmp[0] = 32u;
            off = fn_01e0184a(resp, 0u, 0u, tmp, 1u);
        }
        if ((b3 & 2u) != 0u) {
            tmp[0] = 0u;
            tmp[1] = 0u;
            tmp[2] = 0u;
            tmp[3] = 0u;
            off += fn_01e0184a(resp, off, 1u, tmp, 4u);
        }
        if ((b3 & 4u) != 0u) {
            uint32_t mac_w[2];
            uint8_t *mac = (uint8_t *)mac_w;
            rom_memcpy(mac, g_ram_0c3c, 6u);
            tmp[0] = mac[5];
            tmp[1] = mac[4];
            tmp[2] = mac[3];
            tmp[3] = mac[2];
            tmp[4] = mac[1];
            tmp[5] = mac[0];
            tmp[6] = 14u;
            tmp[7] = (fn_01e2c676() != 43u) ? 1u : 0u;
            off += fn_01e0184a(resp, off & 0xFFu, 2u, tmp, 8u);
        }
        if ((b3 & 16u) != 0u) {
            uint32_t cap_w = 1308622848u;
            uint8_t z = 0u;
            rom_memcpy(tmp, &cap_w, 4u);
            rom_memcpy(tmp + 4u, &z, 1u);
            off += fn_01e0184a(resp, off & 0xFFu, 4u, tmp, 5u);
        }
        uint32_t m2 = b2 << 8;
        if ((b3 & 32u) != 0u) {
            tmp[0] = 0u;
            off += fn_01e0184a(resp, off & 0xFFu, 5u, tmp, 1u);
        }
        if ((m2 & 256u) != 0u) {
            tmp[0] = 0u;
            tmp[1] = 1u;
            off += fn_01e0184a(resp, off & 0xFFu, 8u, tmp, 2u);
        }
        if ((m2 & 512u) != 0u) {
            tmp[0] = 0u;
            off += fn_01e0184a(resp, off & 0xFFu, 9u, tmp, 1u);
        }
        if ((m2 & 1024u) != 0u) {
            tmp[0] = 0u;
            off += fn_01e0184a(resp, off & 0xFFu, 10u, tmp, 1u);
        }
        if ((b3 & 64u) != 0u) {
            tmp[0] = 1u;
            off += fn_01e0184a(resp, off & 0xFFu, 6u, tmp, 1u);
        }
        uint32_t m1 = b1 << 16;
        if ((m2 & 8192u) != 0u) {
            tmp[0] = 0u;
            tmp[1] = 128u;
            tmp[2] = 2u;
            tmp[3] = 28u;
            off += fn_01e0184a(resp, off & 0xFFu, 13u, tmp, 4u);
        }
        if ((m1 & 131072u) != 0u) {
            tmp[0] = 0u;
            fn_01e2c6be(tmp + 1u);
            for (uint32_t lo = 1u, hi = 6u; hi != 3u; lo++, hi--) {
                uint8_t sw = tmp[lo];
                tmp[lo] = tmp[hi];
                tmp[hi] = sw;
            }
            off += fn_01e0184a(resp, off & 0xFFu, 17u, tmp, 7u);
        }
        if ((m1 & 524288u) != 0u) {
            tmp[0] = 0u;
            off += fn_01e0184a(resp, off & 0xFFu, 19u, tmp, 1u);
        }
        (void)fn_01e0193c(3u, seq, resp, off & 0xFFu);
        return;
    }

    if (opcode == 7u) {
        tmp[0] = data[0];
        (void)fn_01e0193c(7u, seq, tmp, 1u);
        return;
    }

    if (opcode == 8u) {
        if (data[0] == 255u) {
            const uint8_t *p = data + 1u;
            uint32_t rem = (len - 1u) & 0xFFFFu;
            uint32_t idx = 0u;
            while (idx < rem) {
                uint32_t item_len = p[idx];
                uint32_t item_tag = p[idx + 1u];
                if (item_tag == 8u) {
                    uint32_t half_w[1];
                    rom_memcpy(half_w, p + idx + 2u, 2u);
                    uint32_t swapped =
                        fn_01e01994(*(uint16_t *)(void *)half_w);
                    (void)fn_01e0176a(1u, 1, swapped);
                }
                idx = (idx + item_len + 1u) & 0xFFu;
            }
        }
        (void)fn_01e0193c(8u, seq, NULL, 0u);
        return;
    }

    if (opcode == 11u) {
        s3ea0[440] = data[0];
        if (len >= 2u) {
            s3ea0[475] = data[1];
            (void)fn_01e0193c(11u, seq, s3ea0 + 475u, 1u);
        } else {
            (void)fn_01e0193c(11u, seq, NULL, 0u);
        }
        rom_os_time_dly(10u);
        if (g_ram_38b0[136] == 0u) {
            return;
        }
        uint8_t st5 = g_ram_38b0[5];
        if (st5 == 0u) {
            (void)fn_01e0176a(9u, 0);
            return;
        }
        if (st5 == 1u) {
            return;
        }
        s3ea0[440] = 2u;
        (void)fn_01e32592(NULL, fn_01e033b6, 200u);
        return;
    }

    if (opcode == 18u) {
        tmp[0] = 1u;
        (void)fn_01e0193c(18u, seq, tmp, 1u);
        return;
    }

    if (opcode == 20u) {
        tmp[0] = 1u;
        (void)fn_01e0193c(20u, seq, tmp, 1u);
        return;
    }

    if (((opcode + 31u) & 0xFFu) > 6u) {
        (void)fn_01e0193c(opcode, seq, data, len);
        return;
    }

    switch (opcode) {
    case 225u:
        if (len == 0u) {
            (void)fn_01e0176a(4u, 2, opcode, seq);
        }
        break;
    case 226u:
        if (len != 0u) {
            s3ea0[440] = data[0];
            (void)fn_01e0176a(5u, 3, opcode, seq, 0u);
        }
        break;
    case 227u:
        (void)fn_01e0176a(8u, 2, opcode, seq);
        break;
    case 230u:
        g_ram_38b0[140] = 1u;
        g_ram_38b0[6] = (uint8_t)seq;
        if (*(void **)(void *)(g_ram_38b0 + 144u) != NULL) {
            fn_01e02da8(2u, NULL, 0u);
        }
        break;
    case 231u:
        fn_01e0199c();
        break;
    default:
        break;
    }
    fn_01e017d2(1u, 500u);
}

/* 21. sub_01e01d68 (10_text1_tu00.S:3506) — RCSP OTA block-read RSP handler */
void fn_01e01d68(uint32_t unused0, uint32_t opcode, uint32_t unused2,
                 const void *data, uint32_t len)
{
    (void)unused0;
    (void)unused2;
    if (((opcode + 31u) & 0xFFu) <= 6u && opcode == 229u) {
        if (*(void **)(void *)(g_ram_38b0 + 144u) != NULL) {
            fn_01e02da8(1u, data, len);
        }
    }
}

/* 22. tk5_rcsp_ota_half_arm / sub_01e01d96 (10_text1_tu00.S:3544) — OTA tick */
void fn_01e01d96(void)
{
    *(uint32_t *)(void *)(g_ram_38b0 + 96u) += 1u;
    (void)rom_os_sem_post(g_ram_4100);
}
extern void tk5_rcsp_ota_half_arm(void)
    __attribute__((alias("fn_01e01d96")));

/* 23. tk5_pwr_e5_send6 / sub_01e01dac (10_text1_tu00.S:3559) — send RCSP CMD */
uint32_t fn_01e01dac(uint32_t opcode, const void *buf, uint32_t len,
                     uint32_t need_rsp)
{
    uint32_t seq_w[1];
    uint8_t *seq_p = (uint8_t *)seq_w;
    uint8_t *ctx = *(uint8_t **)(void *)(g_ram_3ab0 + 88u);

    if (ctx[24] == 0u) {
        return 4u;
    }
    uint8_t *ops = *(uint8_t **)(void *)(ctx + 36u);
    uint32_t (*can_send)(void *) =
        *(uint32_t (**)(void *))(void *)(ops + 4u);
    if (can_send != NULL) {
        if (can_send(*(void **)(void *)ops) == 0u) {
            return 3u;
        }
        ctx = *(uint8_t **)(void *)(g_ram_3ab0 + 88u);
    }

    fn_02005860();
    uint8_t *ctx2 = *(uint8_t **)(void *)(g_ram_3ab0 + 88u);
    ctx2[28] = (uint8_t)(ctx2[28] + 1u);
    seq_p[0] = ctx2[28];
    fn_02005864();

    uint8_t *queue = (need_rsp != 0u) ? ctx : (ctx + 12u);
    return fn_01e01872(queue, opcode, 1u, need_rsp, seq_p, 1u, buf, len);
}
extern uint32_t tk5_pwr_e5_send6(uint32_t opcode, const void *buf,
                                 uint32_t len, uint32_t need_rsp)
    __attribute__((alias("fn_01e01dac")));

/* 24. sub_01e01e14 (10_text1_tu00.S:3618) — raw SFC flash read thunk */
uint32_t fn_01e01e14(void *dst, uint32_t addr, uint32_t len)
{
    return fn_02005cb6(dst, addr, len);
}

/* 25. tk5_algo_call_35320 / sub_01e01e62 (10_text1_tu00.S:3669) — HW CRC16 */
uint32_t fn_01e01e62(const void *buf, uint32_t len)
{
    const uint8_t *p = (const uint8_t *)buf;
    volatile uint32_t *crc = AC632N_MMIO_PTR(uint32_t, AC632N_MMIO_CRC_BASE);

    rom_os_mutex_pend(g_ram_32f4, 0);
    crc[1] = 0u;
    while (len != 0u) {
        crc[0] = (uint32_t)*p++;
        len--;
    }
    RCSP_CSYNC();
    uint32_t res = crc[1] & 0xFFFFu;
    rom_os_mutex_post(g_ram_32f4);
    return res;
}
extern uint32_t tk5_algo_call_35320(const void *buf, uint32_t len)
    __attribute__((alias("fn_01e01e62")));

/* 26. sub_01e01e9a (10_text1_tu00.S:3701) — flash read (raw+descramble or XIP) */
uint32_t fn_01e01e9a(void *dst, uint32_t len, uint32_t addr)
{
    if (*(const uint32_t *)(const void *)(g_ram_3ea0 + 404u) > addr) {
        rom_os_mutex_pend(g_ram_41a0, -1);
        (void)fn_02005cb6(dst, addr, len);
        fn_01e01e18(65535u, dst, len, 0u);
        rom_os_mutex_post(g_ram_41a0);
    } else {
        const void *src = (const void *)(uintptr_t)fn_02005cfc(addr);
        rom_memcpy(dst, src, len);
    }
    return len;
}

/* 27. sub_01e01ef2 (10_text1_tu00.S:3741, absorbing C11 fn_01e01f0c) — CRC chk */
int32_t fn_01e01ef2(const uint8_t *hdr)
{
    if (hdr == NULL) {
        /* Absorbed C11 fn_01e01f0c */
        return -2;
    }
    uint32_t crc = fn_01e01e62(hdr + 2u, 30u);
    uint32_t expect = *(const uint16_t *)(const void *)hdr;
    return (expect == crc) ? 0 : -1;
}

/* Helper for flash capacity calculation in fn_01e01f10 */
static uint32_t rcsp_flash_size_from_id_byte(uint8_t id_byte)
{
    int32_t n = (int32_t)id_byte - 16;
    if (n < 1) {
        return 65536u;
    }
    uint32_t cur = 1u;
    uint32_t prev = 1u;
    do {
        prev = cur;
        cur <<= 1;
    } while (--n != 0);
    return prev << 17;
}

/* 29. tk5_fatfs_flash_mark_apply / sub_01e01f10 (10_text1_tu00.S:3770) — ioctl */
int32_t fn_01e01f10(uint32_t cmd, void *arg)
{
    uint8_t *s = g_ram_3ea0;
    int32_t ret = 0;
    int32_t scmd = (int32_t)cmd;

    rom_os_mutex_pend(g_ram_41a0, -1);

    if (scmd <= 202) {
        switch (cmd) {
        case 100u: {
            uint32_t id = *(uint32_t *)(void *)(s + 384u);
            if (id == 0u) {
                fn_02005d7c();
                id = *(uint32_t *)(void *)(s + 384u);
                *(uint32_t *)(void *)(s + 380u) =
                    rcsp_flash_size_from_id_byte((uint8_t)id);
            }
            *(uint32_t *)arg = id;
            break;
        }
        case 101u:
            *(uint32_t *)arg = 256u;
            break;
        case 102u:
            *(uint32_t *)arg = 65536u;
            break;
        case 103u: {
            uint32_t cap = *(uint32_t *)(void *)(s + 380u);
            if (cap == 0u) {
                fn_02005d7c();
                cap = rcsp_flash_size_from_id_byte(s[384]);
                *(uint32_t *)(void *)(s + 380u) = cap;
            }
            *(uint32_t *)arg = cap;
            break;
        }
        case 200u:
        case 201u:
            ret = fn_02005ec8(cmd, (uint32_t)(uintptr_t)arg);
            break;
        default:
            ret = -25;
            break;
        }
    } else if (scmd <= 1074025984) {
        if (cmd == 203u) {
            ret = 0;
        } else if (cmd == 204u) {
            ret = fn_02005ec8(cmd, (uint32_t)(uintptr_t)arg);
        } else {
            ret = -25;
        }
    } else if (cmd == 1074025985u) {
        if (arg == NULL) {
            fn_0200587e();
        }
        uint8_t *dst = s + 376u;
        const uint8_t *src = (const uint8_t *)arg;
        rom_memcpy(dst + 12u, src, 16u);
        *(uint32_t *)(void *)(dst + 32u) =
            *(const uint32_t *)(const void *)(src + 20u);
        *(uint32_t *)(void *)(dst + 28u) =
            *(const uint32_t *)(const void *)(src + 16u);
        *(uint32_t *)(void *)(dst + 0u) =
            *(const uint32_t *)(const void *)(src + 24u);
        uint32_t addr3 = *(uint32_t *)(void *)(dst + 16u);
        uint32_t mapped = fn_02005cfc(addr3);
        volatile uint32_t *sfc_enc =
            AC632N_MMIO_PTR(uint32_t, AC632N_MMIO_SFC_ENC_CON);
        sfc_enc[3] = mapped;
        sfc_enc[2] = 33554431u;
        sfc_enc[0] |= 2u;
        fn_02005fa4(addr3, 32u);
    } else if (cmd == 1074025986u) {
        rom_memcpy(arg, s + 388u, 16u);
    } else {
        ret = -25;
    }

    rom_os_mutex_post(g_ram_41a0);
    return ret;
}
extern int32_t tk5_fatfs_flash_mark_apply(uint32_t cmd, void *arg)
    __attribute__((alias("fn_01e01f10")));

/* 30. tk5_fuel_call_01f10 / sub_01e02040 (10_text1_tu00.S:3903) — erase VM bank */
void fn_01e02040(uint8_t *slot)
{
    uint32_t size = *(uint32_t *)(void *)(slot + 4u);
    uint32_t addr = *(uint32_t *)(void *)(slot + 0u);

    if ((g_ram_4b70[365] & 4u) == 0u) {
        uint32_t cnt = (size >> 12) & 0xFFFFu;
        if (cnt != 0u) {
            uint32_t i = 0u;
            do {
                (void)fn_01e01f10(200u, (void *)(uintptr_t)(addr & ~4095u));
                i++;
                addr += 4096u;
            } while ((i & 0xFFFFu) < cnt);
        }
    } else {
        uint32_t cnt = (size >> 8) & 0xFFFFu;
        if (cnt != 0u) {
            uint32_t i = 0u;
            do {
                (void)fn_01e01f10(204u, (void *)(uintptr_t)(addr & ~255u));
                i++;
                addr += 256u;
            } while ((i & 0xFFFFu) < cnt);
        }
    }
    *(uint16_t *)(void *)(slot + 8u) = 0u;
}
extern void tk5_fuel_call_01f10(uint8_t *slot)
    __attribute__((alias("fn_01e02040")));

/* 31. tk5_fuel_rom_memset_04da2 / sub_01e020d0 (10_text1_tu00.S:3978) — flash wr */
int32_t fn_01e020d0(const void *src, uint32_t len, uint32_t addr)
{
    const uint8_t *p = (const uint8_t *)src;
    uint32_t max_sz = *(const uint32_t *)(const void *)(g_ram_3ea0 + 380u);

    if (len + addr > max_sz) {
        return 0;
    }
    if (fn_01e3426e(addr, len) != 0) {
        return -1;
    }

    rom_os_mutex_pend(g_ram_41a0, -1);
    uint32_t first = 256u - (addr & 0xFFu);
    if (first >= len) {
        first = len;
    }
    fn_02005ff4(p, addr, first);

    uint32_t rem = len - first;
    if (rem != 0u) {
        p += first;
        addr += first;
        while (rem != 0u) {
            uint32_t chunk = ((int32_t)rem < 256) ? rem : 256u;
            fn_02005ff4(p, addr, chunk);
            p += chunk;
            rem -= chunk;
            addr += chunk;
        }
    }
    rom_os_mutex_post(g_ram_41a0);
    return (int32_t)len;
}
extern int32_t tk5_fuel_rom_memset_04da2(const void *src, uint32_t len,
                                         uint32_t addr)
    __attribute__((alias("fn_01e020d0")));

/* 32. sub_01e0214e (10_text1_tu00.S:4038) — format VM dual-bank flash */
void fn_01e0214e(void)
{
    uint32_t magic = 1437248085u;
    uint8_t *vm = g_ram_4b70;

    fn_01e02040(vm);
    fn_01e02040(vm + 12u);
    vm[365] &= (uint8_t)~2u;
    (void)fn_01e020d0(&magic, 4u, *(uint32_t *)(void *)(vm + 0u));
    uint32_t bank = ((uint32_t)vm[365] >> 1) & 1u;
    *(uint32_t *)(void *)(vm + 360u) =
        *(uint32_t *)(void *)(vm + bank * 12u) + 4u;
    rom_memset(vm + 24u, 0, 256u);
}

/* 33. sub_01e0219c (10_text1_tu00.S:4074) — copy flash range in 256B chunks */
void fn_01e0219c(uint32_t dst_addr, uint32_t src_addr, uint32_t len)
{
    uint8_t *tmp = (uint8_t *)fn_01e32b3a(256u);
    if (tmp == NULL) {
        return;
    }
    uint32_t chunk = (len < 256u) ? len : 256u;
    while (chunk != 0u) {
        (void)fn_01e01e9a(tmp, chunk, src_addr);
        (void)fn_01e020d0(tmp, chunk, dst_addr);
        src_addr += chunk;
        dst_addr += chunk;
        len -= chunk;
        chunk = (len < 256u) ? len : 256u;
    }
    fn_01e32b90(tmp);
}

/* 34. sub_01e021ea (10_text1_tu00.S:4116) — VM bank defragment & flip */
void fn_01e021ea(void)
{
    uint32_t magic;
    uint32_t hdr_w;
    uint8_t *vm = g_ram_4b70;
    uint32_t alt = (((uint32_t)vm[365] >> 1) ^ 1u) & 1u;

    if (*(uint16_t *)(void *)(vm + alt * 12u + 8u) != 0u) {
        return;
    }
    uint32_t alt_base = *(uint32_t *)(void *)(vm + alt * 12u);
    *(uint32_t *)(void *)(vm + 360u) = alt_base + 4u;
    magic = 3723410295u;
    (void)fn_01e020d0(&magic, 4u, alt_base);

    uint16_t *entries = (uint16_t *)(void *)(vm + 24u);
    for (uint32_t i = 0u; i < 128u; i++) {
        uint32_t off = entries[i];
        if (off == 0u) {
            continue;
        }
        uint32_t cur_bank = ((uint32_t)vm[365] >> 1) & 1u;
        uint32_t cur_base = *(uint32_t *)(void *)(vm + cur_bank * 12u);
        (void)fn_01e01e9a(&hdr_w, 4u, cur_base + off);

        cur_bank = ((uint32_t)vm[365] >> 1) & 1u;
        uint32_t dst_bank = cur_bank ^ 1u;
        uint32_t dst_base = *(uint32_t *)(void *)(vm + dst_bank * 12u);
        uint32_t dst_end = dst_base + *(uint32_t *)(void *)(vm + dst_bank * 12u + 4u);

        const uint8_t *hb = (const uint8_t *)(const void *)&hdr_w;
        uint32_t dlen = (((uint32_t)hb[3] << 8) | (uint32_t)hb[2]) >> 4;
        uint32_t wp = *(uint32_t *)(void *)(vm + 360u);
        if (wp + dlen + 4u > dst_end) {
            fn_01e0214e();
            return;
        }

        uint32_t src_addr =
            *(uint32_t *)(void *)(vm + cur_bank * 12u) + entries[i];
        fn_01e0219c(wp, src_addr, dlen + 4u);

        uint32_t new_alt = (((uint32_t)vm[365] >> 1) ^ 1u) & 1u;
        uint32_t new_alt_base = *(uint32_t *)(void *)(vm + new_alt * 12u);
        entries[i] = (uint16_t)(*(uint32_t *)(void *)(vm + 360u) - new_alt_base);
        *(uint32_t *)(void *)(vm + 360u) += dlen + 4u;
    }

    uint32_t alt2 = (((uint32_t)vm[365] >> 1) ^ 1u) & 1u;
    magic = 3723405909u;
    (void)fn_01e020d0(&magic, 4u, *(uint32_t *)(void *)(vm + alt2 * 12u));

    uint32_t old_bank = ((uint32_t)vm[365] >> 1) & 1u;
    fn_01e02040(vm + old_bank * 12u);

    vm[365] ^= 2u;
    uint32_t new_bank = ((uint32_t)vm[365] >> 1) & 1u;
    magic = 1437248085u;
    (void)fn_01e020d0(&magic, 4u, *(uint32_t *)(void *)(vm + new_bank * 12u));
}

/* 35. sub_01e02314 (10_text1_tu00.S:4233) — VM pre-OTA maintenance pass */
void fn_01e02314(void)
{
    uint8_t *vm = g_ram_4b70;
    if ((vm[365] & 1u) != 0u) {
        rom_os_mutex_pend(vm + 280u, -1);
        uint32_t alt = (((uint32_t)vm[365] >> 1) ^ 1u) & 1u;
        uint8_t *slot = vm + alt * 12u;
        if (*(uint16_t *)(void *)(slot + 8u) != 0u) {
            fn_01e02040(slot);
        }
        rom_os_mutex_post(vm + 280u);
    }
    if ((vm[365] & 1u) != 0u) {
        rom_os_mutex_pend(vm + 280u, -1);
        if (fn_01e0209e() == 1u) {
            fn_01e021ea();
        }
        rom_os_mutex_post(vm + 280u);
    }
}

/* 36. sub_01e02374 (10_text1_tu00.S:4276) — align flash addr to erase unit */
uint32_t fn_01e02374(uint32_t addr)
{
    uint8_t unit = g_ram_38b0[40];
    if (unit == 0u) {
        fn_0200587e();
    }
    uint32_t align = (unit == 1u) ? 256u : ((unit == 16u) ? 4096u : 0u);
    if (align != 0u) {
        addr = (addr + align - 1u) & (0u - align);
    }
    return addr;
}

/* 37. tk5_fatfs_flash_mark_bank / sub_01e023bc (10_text1_tu00.S:4319) — erase */
uint32_t fn_01e023bc(uint32_t kind, uint32_t addr)
{
    uint32_t idx = kind - 1u;
    if (idx > 2u) {
        return 0u;
    }
    uint32_t mask = ro_01e39094[idx];
    uint32_t cmd = ro_01e390a0[idx];
    (void)fn_01e01f10(cmd, (void *)(uintptr_t)(addr & mask));
    return 1u;
}
extern uint32_t tk5_fatfs_flash_mark_bank(uint32_t kind, uint32_t addr)
    __attribute__((alias("fn_01e023bc")));

/* 38. sub_01e023e4 (10_text1_tu00.S:4341) — adaptive 256B/4K/64K flash erase */
void fn_01e023e4(uint32_t addr, uint32_t len)
{
    uint32_t s4k = (addr >> 12) & 0xFu;

    if (len >= 256u) {
        uint32_t p256 = (addr >> 8) & 0xFu;
        if (p256 != 0u) {
            uint32_t n = 16u - p256;
            for (uint32_t i = 0u; i < n; ) {
                uint32_t prev_len = len;
                fn_01e023ae();
                (void)fn_01e023bc(3u, addr);
                uint32_t next_len = (prev_len > 255u) ? (prev_len - 256u) : 0u;
                addr += 256u;
                len = next_len;
                if (next_len <= 255u) {
                    break;
                }
                i++;
            }
            s4k += 1u;
        }
    }

    if (s4k != 0u && len >= 4096u) {
        uint32_t n = 16u - s4k;
        if (n != 0u) {
            uint32_t i = 0u;
            for (;;) {
                len -= 4096u;
                fn_01e023ae();
                (void)fn_01e023bc(2u, addr);
                addr += 4096u;
                if (len < 4096u) {
                    break;
                }
                rom_os_time_dly(1u);
                i++;
                if (i >= n) {
                    break;
                }
            }
        }
    }

    uint32_t extra_page = ((len & 255u) != 0u) ? 1u : 0u;
    uint32_t tail_pages = (len >> 8) & 0xFu;
    uint32_t n64k = len >> 16;
    uint32_t n4k = (len >> 12) & 0xFu;

    if (n64k != 0u) {
        uint32_t p = addr;
        for (uint32_t i = 0u; i < n64k; ) {
            fn_01e023ae();
            (void)fn_01e023bc(1u, p);
            i++;
            if (i < n64k) {
                rom_os_time_dly(1u);
            }
            p += 65536u;
        }
        addr += n64k << 16;
    }

    uint32_t rem_pages = extra_page + tail_pages;
    if (n4k != 0u) {
        uint32_t p = addr;
        for (uint32_t i = 0u; i < n4k; ) {
            fn_01e023ae();
            (void)fn_01e023bc(2u, p);
            i++;
            if (i < n4k) {
                rom_os_time_dly(1u);
            }
            p += 4096u;
        }
        addr += n4k << 12;
    }

    while (rem_pages != 0u) {
        fn_01e023ae();
        (void)fn_01e023bc(3u, addr);
        addr += 256u;
        rem_pages--;
    }
}

/* 39. tk5_fatfs_mode_mask_apply / sub_01e024f2 (10_text1_tu00.S:4458) */
uint32_t fn_01e024f2(uint32_t addr)
{
    uint8_t unit = g_ram_38b0[40];
    uint32_t sz = (unit == 1u) ? 256u : ((unit == 16u) ? 4096u : 0u);
    fn_01e023e4(addr, sz);
    return sz;
}
extern uint32_t tk5_fatfs_mode_mask_apply(uint32_t addr)
    __attribute__((alias("fn_01e024f2")));

/* 40. sub_01e0251a (10_text1_tu00.S:4483) — flash write wrapper */
uint32_t fn_01e0251a(const void *src, uint32_t addr, uint32_t len)
{
    (void)fn_01e020d0(src, len, addr);
    return len;
}

/* 41. sub_01e02528 (10_text1_tu00.S:4497) — flash read wrapper */
uint32_t fn_01e02528(void *dst, uint32_t addr, uint32_t len)
{
    (void)fn_01e01e9a(dst, len, addr);
    return len;
}

/* 42. sub_01e02536 (10_text1_tu00.S:4511) — validate OTA backup header */
uint32_t fn_01e02536(const uint8_t *hdr, uint32_t *out_offset)
{
    uint32_t buf_w[8];
    uint8_t *buf = (uint8_t *)buf_w;

    uint32_t tag = ((uint32_t)*(const uint16_t *)(const void *)(hdr + 2u) -
                    23040u) & 0xFFFFu;
    if (tag > 12u) {
        return 0u;
    }
    if (*(const uint16_t *)(const void *)(hdr + 6u) != 21569u) {
        return 0u;
    }
    uint32_t cap = fn_01e34272();
    uint32_t base = *(const uint32_t *)(const void *)(hdr + 72u);
    if (base - 1u >= cap) {
        return 0u;
    }
    (void)fn_01e01e9a(buf, 32u, base);
    if (fn_01e01e62(buf + 2u, 30u) != *(const uint16_t *)(const void *)buf) {
        return 0u;
    }
    if (rom_strncmp((const char *)(buf + 16u), ro_01e37933, 11u) != 0) {
        return 0u;
    }
    *out_offset = *(const uint32_t *)(const void *)(buf + 8u);
    return 1u;
}

/* 43. sub_01e0259a (10_text1_tu00.S:4556) — restore VM backup after OTA */
void fn_01e0259a(uint32_t force)
{
    uint32_t hdr_w[20];
    uint8_t *hdr = (uint8_t *)hdr_w;
    uint32_t loader_off = 0u;
    uint32_t magic = 0u;

    if (force == 0u && fn_01e03782() == 0u) {
        return;
    }

    rom_os_mutex_pend(g_ram_41a0, -1);
    uint32_t unit = g_ram_4024[0];
    uint32_t off12 = *(const uint32_t *)(const void *)(g_ram_4024 + 12u);
    uint32_t off4 = *(const uint32_t *)(const void *)(g_ram_4024 + 4u);
    rom_os_mutex_post(g_ram_41a0);

    uint32_t end_addr = off12 + off4;
    uint32_t hdr_addr = end_addr - 256u;
    (void)fn_01e01e9a(hdr, 80u, hdr_addr);

    if (fn_01e02536(hdr, &loader_off) == 0u) {
        uint32_t step = (((unit - 1u) & 0xFFu) > 15u) ? 4096u : (unit << 8);
        uint32_t cur = fn_01e34272() - step;
        for (;;) {
            if (cur < 4097u) {
                return;
            }
            (void)fn_02005cb6(hdr, cur - 256u, 80u);
            uint32_t ok = fn_01e02536(hdr, &loader_off);
            cur -= step;
            if (ok != 0u) {
                break;
            }
        }
    }

    uint32_t base = *(uint32_t *)(void *)(hdr + 72u);
    uint32_t vm_src = loader_off + base;
    (void)fn_01e01e9a(&magic, 4u, vm_src);
    if (magic != 1437248085u) {
        return;
    }

    uint32_t dst_sz = *(const uint32_t *)(const void *)(g_ram_4b70 + 4u);
    uint32_t avail = end_addr - vm_src;
    if (avail <= dst_sz) {
        dst_sz = avail;
    }

    if (dst_sz != 0u) {
        uint32_t dst = *(const uint32_t *)(const void *)(g_ram_4b70 + 0u);
        uint32_t copied = 0u;
        while (copied < dst_sz) {
            uint32_t blk;
            if (unit == 1u) {
                (void)fn_01e01f10(204u, (void *)(uintptr_t)(dst & ~255u));
                blk = 256u;
            } else {
                (void)fn_01e01f10(200u, (void *)(uintptr_t)(dst & ~4095u));
                blk = 4096u;
            }
            uint32_t chunk = (blk + copied <= dst_sz) ? blk : (dst_sz - copied);
            fn_01e0219c(dst, vm_src, chunk);
            dst += chunk;
            copied += chunk;
            vm_src += chunk;
        }
    }

    uint8_t *tmp = (uint8_t *)fn_01e32b3a(512u);
    if (tmp != NULL) {
        (void)fn_01e01e9a(tmp, 512u,
                          *(const uint32_t *)(const void *)(g_ram_4b70 + 0u));
        fn_01e32b90(tmp);
    }

    (void)fn_01e01f10(200u, (void *)(uintptr_t)(base & ~4095u));
    *(uint32_t *)(void *)(hdr + 72u) = 0u;
    (void)fn_01e020d0(hdr, 80u, hdr_addr);
}

/* 44. sub_01e026d6 (10_text1_tu00.S:4686) — launch dual-bank/BLE OTA task */
void fn_01e026d6(uint32_t magic)
{
    uint32_t cfg_w[4];
    cfg_w[0] = magic;
    cfg_w[1] = (uint32_t)(uintptr_t)fn_01e02e9c;
    cfg_w[2] = (uint32_t)(uintptr_t)ro_01e38174;
    ((uint8_t *)(void *)&cfg_w[3])[0] = 1u;
    fn_01e43f36(cfg_w);
}

/* 45. sub_01e026fc (10_text1_tu00.S:4706) — check active BLE link count */
uint32_t fn_01e026fc(void)
{
    return (fn_01e2c72a() != 0u) ? 1u : 0u;
}

/* 46. sub_01e0270c (10_text1_tu00.S:4721) — stage 0xFB68 OTA handoff & reboot */
void fn_01e0270c(uint32_t magic, void (*prep_cb)(void *),
                 void (*reset_cb)(uint32_t))
{
    uint8_t *buf = (uint8_t *)fn_01e32b3a(112u);
    if (buf == NULL) {
        fn_0200587e();
        return;
    }

    rom_memset(buf, 0, 80u);
    *(uint16_t *)(void *)(buf + 2u) = (uint16_t)magic;
    *(uint16_t *)(void *)(buf + 4u) = 23041u;
    *(uint16_t *)(void *)(buf + 6u) = 21569u;

    uint32_t base = *(const uint32_t *)(const void *)(g_ram_3cb0 + 24u);
    *(uint32_t *)(void *)(buf + 72u) = base;
    if (base != 0u) {
        if (prep_cb != NULL) {
            prep_cb(buf);
        }
        uint32_t tlv_hdr_w[1];
        uint32_t tlv_val_w[1];
        uint8_t *tlv_hdr = (uint8_t *)tlv_hdr_w;
        uint8_t *tlv_val = (uint8_t *)tlv_val_w;
        tlv_hdr[0] = 1u;
        tlv_hdr[1] = 1u;
        tlv_val[0] = 0u;

        uint16_t *tlv_len = (uint16_t *)(void *)(buf + 76u);
        uint8_t *tlv = buf + 80u;
        rom_memcpy(tlv + *tlv_len, tlv_hdr, 2u);
        rom_memcpy(tlv + *tlv_len + 2u, tlv_val, 1u);
        *tlv_len = (uint16_t)(*tlv_len + 3u);
        *(uint16_t *)(void *)(buf + 78u) =
            (uint16_t)fn_01e01e62(tlv, *tlv_len);
        *(uint16_t *)(void *)(buf + 0u) =
            (uint16_t)fn_01e01e62(buf + 2u, 78u);
    }

    void (*hook)(void *, void *, uint32_t) =
        *(void (**)(void *, void *, uint32_t))(void *)(g_ram_3cb0 + 32u);
    if (hook != NULL) {
        hook(*(void **)(void *)(g_ram_3cb0 + 28u), buf, 112u);
    }

    rom_memcpy(g_ram_fb68, buf, 112u);
    fn_02005860();
    fn_01e32cce();
    if (reset_cb != NULL) {
        reset_cb(magic);
    }
    fn_01e32b90(buf);
}

/* 47. sub_01e027dc (10_text1_tu00.S:4811) — app_core OTA message dispatcher */
int32_t fn_01e027dc(uint32_t cmd, int32_t argc, const uint32_t *argv)
{
    uint32_t buf_w[2];
    uint8_t *buf = (uint8_t *)buf_w;

    switch (cmd) {
    case 0u:
        buf[0] = 255u;
        (void)fn_01e01dac(9u, buf, 1u, 0u);
        break;
    case 3u:
        if (argc != 5) {
            return -1;
        }
        break;
    case 4u:
        if (argc >= 2) {
            const uint8_t *ab = (const uint8_t *)argv;
            buf_w[0] = 0u;
            *(uint16_t *)(void *)(buf + 4u) = 0u;
            (void)fn_01e0193c(ab[0], ab[4], buf, 6u);
        }
        break;
    case 5u:
        if (argc >= 2) {
            const uint8_t *ab = (const uint8_t *)argv;
            buf[0] = 0u;
            (void)fn_01e0193c(ab[0], ab[4], buf, 1u);
            (void)fn_01e0176a(6u, 0);
        }
        break;
    case 6u: {
        *(uint32_t *)(void *)(g_ram_38b0 + 120u) = (uint32_t)(uintptr_t)fn_01e02d0a;
        *(uint32_t *)(void *)(g_ram_38b0 + 132u) = (uint32_t)(uintptr_t)fn_01e02eb6;
        *(uint32_t *)(void *)(g_ram_38b0 + 144u) = (uint32_t)(uintptr_t)fn_01e02da8;
        uint8_t m = g_ram_3ea0[440];
        uint32_t magic = (m == 0u) ? 23046u : ((m == 1u) ? 23047u : 23052u);
        fn_01e026d6(magic);
        break;
    }
    case 7u:
        if (fn_01e026fc() != 0u) {
            (void)fn_01e0176a(7u, 0);
        } else {
            uint8_t m = g_ram_3ea0[440];
            uint32_t magic = (m == 0u) ? 23046u : ((m == 1u) ? 23047u : 23052u);
            fn_01e0270c(magic, fn_01e031b6,
                        (void (*)(uint32_t))(uintptr_t)fn_01e033b2);
        }
        break;
    case 9u:
        if (fn_01e2c6f6() != 0u) {
            uint8_t *ops = *(uint8_t **)(void *)(g_ram_3ea0 + 416u);
            void (*cb)(uint32_t) =
                *(void (**)(uint32_t))(void *)(ops + 4u);
            cb(0u);
            (void)fn_01e32592(NULL, (void (*)(void))(uintptr_t)fn_01e02f8e,
                              1000u);
        } else {
            (void)fn_01e0176a(9u, 0);
        }
        break;
    default:
        break;
    }
    return 0;
}

/* 48. sub_01e0290a (10_text1_tu00.S:4948) — RCSP protocol send gate */
int32_t fn_01e0290a(uint32_t unused, const void *buf, uint32_t len)
{
    (void)unused;
    uint8_t *ops = *(uint8_t **)(void *)(g_ram_3ea0 + 416u);
    if (ops == NULL) {
        return -1;
    }
    if (*(const uint32_t *)(const void *)(g_ram_3ea0 + 412u) != 33u) {
        return -1;
    }
    uint32_t (*send_fn)(uint32_t, const void *, uint32_t) =
        *(uint32_t (**)(uint32_t, const void *, uint32_t))(void *)(ops + 12u);
    uint32_t r = send_fn(0u, buf, len);
    if (r == 0u) {
        return 0;
    }
    if (r == 1u) {
        return 1;
    }
    return -1;
}

/* 49. sub_01e02938 (10_text1_tu00.S:4974) — RCSP FE DC BA ... EF frame parser */
uint32_t fn_01e02938(uint8_t *dst, uint8_t **out_rx)
{
    uint8_t *rx = *(uint8_t **)(void *)(g_ram_3ab0 + 84u);
    *out_rx = rx;

    uint32_t plen;
    if (rx[44] != 0u) {
        plen = (uint32_t)rx[5] | ((uint32_t)rx[6] << 8);
    } else {
        if (fn_01e33bb2(rx + 8u, dst, 7u) == 0u) {
            return 0u;
        }
        for (;;) {
            if (dst[0] == 254u && dst[1] == 220u && dst[2] == 186u) {
                rx = *(uint8_t **)(void *)(g_ram_3ab0 + 84u);
                fn_01e33c00(rx + 8u, 3u);
                rx = *(uint8_t **)(void *)(g_ram_3ab0 + 84u);
                rx[3] = dst[4];
                rx[4] = dst[3];
                rx[5] = dst[6];
                rx[6] = dst[5];
                plen = ((uint32_t)dst[5] << 8) | (uint32_t)dst[6];
                if (plen <= 532u) {
                    break;
                }
            } else {
                rx = *(uint8_t **)(void *)(g_ram_3ab0 + 84u);
                fn_01e33c00(rx + 8u, 1u);
                rx = *(uint8_t **)(void *)(g_ram_3ab0 + 84u);
            }
            if (fn_01e33bb2(rx + 8u, dst, 7u) == 0u) {
                return 0u;
            }
        }
    }

    if (fn_01e33bb2(rx + 8u, dst, (plen & 0xFFFFu) + 5u) == 0u) {
        rx = *(uint8_t **)(void *)(g_ram_3ab0 + 84u);
        rx[44] = 1u;
        return 0u;
    }

    rx = *(uint8_t **)(void *)(g_ram_3ab0 + 84u);
    rx[44] = 0u;
    uint32_t plen2 = (uint32_t)rx[5] | ((uint32_t)rx[6] << 8);
    if (dst[plen2 + 4u] != 239u) {
        return 0u;
    }
    fn_01e33c00(rx + 8u, plen2 + 5u);
    return 1u;
}

/* 50. sub_01e02a06 (10_text1_tu00.S:5066, absorbing C12 fn_01e02cce) — RCSP pump */
void fn_01e02a06(void)
{
    uint8_t *buf = (uint8_t *)fn_01e32b44(540u);
    uint8_t *rx = NULL;

    while (fn_01e02938(buf, &rx) == 1u) {
        uint32_t plen = (uint32_t)rx[5] | ((uint32_t)rx[6] << 8);
        uint16_t raw_flags = (uint16_t)((uint32_t)rx[3] | ((uint32_t)rx[4] << 8));
        int32_t sflags = (int16_t)raw_flags;
        uint32_t need_rsp = ((uint32_t)raw_flags >> 14) & 1u;
        uint32_t opcode = (uint32_t)raw_flags & 0xFFu;

        if (sflags < 0) {
            if (opcode == 1u) {
                if (plen < 2u) {
                    continue;
                }
                uint8_t *ctx = *(uint8_t **)(void *)(g_ram_3ab0 + 88u);
                if (need_rsp != 0u) {
                    if (*(uint16_t *)(void *)(ctx + 30u) == (uint16_t)buf[4]) {
                        continue;
                    }
                    uint8_t *ops = *(uint8_t **)(void *)(ctx + 36u);
                    void (*cb)(void *, uint32_t, uint32_t, uint8_t *, uint32_t) =
                        *(void (**)(void *, uint32_t, uint32_t, uint8_t *,
                                    uint32_t))(void *)(ops + 16u);
                    if (cb != NULL) {
                        cb(*(void **)(void *)ops, buf[4], buf[5], buf + 6u,
                           (plen - 2u) & 0xFFFFu);
                    }
                } else {
                    uint8_t *ops = *(uint8_t **)(void *)(ctx + 36u);
                    void (*cb)(void *, uint32_t, uint8_t *, uint32_t) =
                        *(void (**)(void *, uint32_t, uint8_t *,
                                    uint32_t))(void *)(ops + 24u);
                    if (cb != NULL) {
                        cb(*(void **)(void *)ops, buf[5], buf + 6u,
                           (plen - 2u) & 0xFFFFu);
                    }
                }
                ctx = *(uint8_t **)(void *)(g_ram_3ab0 + 88u);
                *(uint16_t *)(void *)(ctx + 30u) = buf[4];
            } else {
                if (plen == 0u) {
                    continue;
                }
                uint8_t *ctx = *(uint8_t **)(void *)(g_ram_3ab0 + 88u);
                if (need_rsp != 0u) {
                    if (*(uint16_t *)(void *)(ctx + 30u) == (uint16_t)buf[4]) {
                        continue;
                    }
                    uint8_t *ops = *(uint8_t **)(void *)(ctx + 36u);
                    void (*cb)(void *, uint32_t, uint32_t, uint8_t *, uint32_t) =
                        *(void (**)(void *, uint32_t, uint32_t, uint8_t *,
                                    uint32_t))(void *)(ops + 12u);
                    if (cb != NULL) {
                        cb(*(void **)(void *)ops, opcode, buf[4], buf + 5u,
                           (plen - 1u) & 0xFFFFu);
                    }
                } else {
                    uint8_t *ops = *(uint8_t **)(void *)(ctx + 36u);
                    void (*cb)(void *, uint32_t, uint8_t *, uint32_t) =
                        *(void (**)(void *, uint32_t, uint8_t *,
                                    uint32_t))(void *)(ops + 20u);
                    if (cb != NULL) {
                        cb(*(void **)(void *)ops, opcode, buf + 5u,
                           (plen - 1u) & 0xFFFFu);
                    }
                }
                ctx = *(uint8_t **)(void *)(g_ram_3ab0 + 88u);
                *(uint16_t *)(void *)(ctx + 30u) = buf[4];
            }
        } else {
            if (need_rsp != 0u) {
                continue;
            }
            uint8_t *ctx = *(uint8_t **)(void *)(g_ram_3ab0 + 88u);
            rom_os_mutex_pend(ctx + 120u, 0);
            ctx = *(uint8_t **)(void *)(g_ram_3ab0 + 88u);
            uint8_t *head = ctx + 4u;
            uint8_t *match = NULL;
            for (uint8_t *node = *(uint8_t **)(void *)head; node != head;
                 node = *(uint8_t **)(void *)node) {
                const uint8_t *pkt = *(const uint8_t **)(void *)(node + 8u);
                if (pkt[4] == (uint8_t)opcode && buf[5] == pkt[7]) {
                    match = node;
                    break;
                }
            }
            rom_os_mutex_post(ctx + 120u);
            if (match == NULL) {
                continue;
            }
            if (opcode == 1u) {
                if (plen >= 3u) {
                    uint8_t *c2 = *(uint8_t **)(void *)(g_ram_3ab0 + 88u);
                    uint8_t *ops = *(uint8_t **)(void *)(c2 + 36u);
                    void (*cb)(void *, uint32_t, uint32_t, uint8_t *, uint32_t) =
                        *(void (**)(void *, uint32_t, uint32_t, uint8_t *,
                                    uint32_t))(void *)(ops + 32u);
                    if (cb != NULL) {
                        cb(*(void **)(void *)ops, buf[4], buf[6], buf + 7u,
                           (plen - 3u) & 0xFFFFu);
                    }
                }
            } else {
                if (plen >= 2u) {
                    uint8_t *c2 = *(uint8_t **)(void *)(g_ram_3ab0 + 88u);
                    uint8_t *ops = *(uint8_t **)(void *)(c2 + 36u);
                    void (*cb)(void *, uint32_t, uint32_t, uint8_t *, uint32_t) =
                        *(void (**)(void *, uint32_t, uint32_t, uint8_t *,
                                    uint32_t))(void *)(ops + 28u);
                    if (cb != NULL) {
                        cb(*(void **)(void *)ops, opcode, buf[4], buf + 6u,
                           (plen - 2u) & 0xFFFFu);
                    }
                }
            }
            ctx = *(uint8_t **)(void *)(g_ram_3ab0 + 88u);
            rom_os_mutex_pend(ctx + 120u, 0);
            ctx = *(uint8_t **)(void *)(g_ram_3ab0 + 88u);
            uint8_t *head2 = ctx + 4u;
            for (uint8_t *n = *(uint8_t **)(void *)head2; n != head2;
                 n = *(uint8_t **)(void *)n) {
                if (n == match) {
                    uint8_t *nxt = *(uint8_t **)(void *)(match + 0u);
                    uint8_t *prv = *(uint8_t **)(void *)(match + 4u);
                    *(uint8_t **)(void *)(nxt + 4u) = prv;
                    *(uint8_t **)(void *)(prv + 0u) = nxt;
                    *(uint8_t **)(void *)(match + 0u) = match;
                    *(uint8_t **)(void *)(match + 4u) = match;
                    fn_01e34080(match);
                    ctx = *(uint8_t **)(void *)(g_ram_3ab0 + 88u);
                    break;
                }
            }
            rom_os_mutex_post(ctx + 120u);
        }
    }

    fn_01e32b90(buf);

    uint8_t *ctx = *(uint8_t **)(void *)(g_ram_3ab0 + 88u);
    uint8_t *ops = *(uint8_t **)(void *)(ctx + 36u);
    if (*(void **)(void *)(ops + 8u) == NULL) {
        return;
    }

    rom_os_mutex_pend(ctx + 120u, 0);
    ctx = *(uint8_t **)(void *)(g_ram_3ab0 + 88u);

    uint8_t *q1_head = ctx + 16u;
    uint8_t *node = *(uint8_t **)(void *)q1_head;
    while (node != q1_head) {
        uint8_t *next = *(uint8_t **)(void *)node;
        const uint8_t *pkt = *(const uint8_t **)(void *)(node + 8u);
        ops = *(uint8_t **)(void *)(ctx + 36u);
        uint32_t (*send_fn)(void *, const void *, uint32_t) =
            *(uint32_t (**)(void *, const void *, uint32_t))(void *)(ops + 8u);
        uint32_t plen_wire = ((uint32_t)pkt[5] << 8) | (uint32_t)pkt[6];
        if (send_fn(*(void **)(void *)ops, pkt, (plen_wire + 8u) & 0xFFFFu) == 1u) {
            ctx = *(uint8_t **)(void *)(g_ram_3ab0 + 88u);
            break;
        }
        uint8_t *nxt = *(uint8_t **)(void *)(node + 0u);
        uint8_t *prv = *(uint8_t **)(void *)(node + 4u);
        *(uint8_t **)(void *)(nxt + 4u) = prv;
        *(uint8_t **)(void *)(prv + 0u) = nxt;
        *(uint8_t **)(void *)(node + 0u) = node;
        *(uint8_t **)(void *)(node + 4u) = node;
        fn_01e34080(node);
        ctx = *(uint8_t **)(void *)(g_ram_3ab0 + 88u);
        q1_head = ctx + 16u;
        node = next;
    }

    uint8_t *q2_head = ctx + 4u;
    node = *(uint8_t **)(void *)q2_head;
    while (node != q2_head) {
        uint8_t *next = *(uint8_t **)(void *)node;
        if (node[16] != 0u) {
            uint32_t now_ms = (*(const uint32_t *)(const void *)g_ram_0a74) * 10u;
            uint32_t delta = now_ms - *(const uint32_t *)(const void *)(node + 12u);
            if (delta >= 2000u) {
                ops = *(uint8_t **)(void *)(ctx + 36u);
                uint32_t (*retry_cb)(void *, uint32_t) =
                    *(uint32_t (**)(void *, uint32_t))(void *)(ops + 36u);
                if (retry_cb != NULL) {
                    const uint8_t *pkt = *(const uint8_t **)(void *)(node + 8u);
                    if (retry_cb(*(void **)(void *)ops, pkt[4]) == 0u) {
                        /* Absorbed C12 fn_01e02cce */
                        uint8_t *nxt = *(uint8_t **)(void *)(node + 0u);
                        uint8_t *prv = *(uint8_t **)(void *)(node + 4u);
                        *(uint8_t **)(void *)(nxt + 4u) = prv;
                        *(uint8_t **)(void *)(prv + 0u) = nxt;
                        *(uint8_t **)(void *)(node + 0u) = node;
                        *(uint8_t **)(void *)(node + 4u) = node;
                        fn_01e34080(node);
                        break;
                    }
                    ctx = *(uint8_t **)(void *)(g_ram_3ab0 + 88u);
                    ops = *(uint8_t **)(void *)(ctx + 36u);
                }
                const uint8_t *pkt = *(const uint8_t **)(void *)(node + 8u);
                uint32_t (*send_fn)(void *, const void *, uint32_t) =
                    *(uint32_t (**)(void *, const void *, uint32_t))(void *)(ops + 8u);
                uint32_t plen_wire = ((uint32_t)pkt[5] << 8) | (uint32_t)pkt[6];
                if (send_fn(*(void **)(void *)ops, pkt,
                            (plen_wire + 8u) & 0xFFFFu) == 1u) {
                    break;
                }
                node[16] = (uint8_t)(node[16] + 1u);
                *(uint32_t *)(void *)(node + 12u) = delta;
                if (node[16] >= 3u) {
                    uint8_t *nxt = *(uint8_t **)(void *)(node + 0u);
                    uint8_t *prv = *(uint8_t **)(void *)(node + 4u);
                    *(uint8_t **)(void *)(nxt + 4u) = prv;
                    *(uint8_t **)(void *)(prv + 0u) = nxt;
                    *(uint8_t **)(void *)(node + 0u) = node;
                    *(uint8_t **)(void *)(node + 4u) = node;
                    fn_01e34080(node);
                }
            }
        } else {
            const uint8_t *pkt = *(const uint8_t **)(void *)(node + 8u);
            ops = *(uint8_t **)(void *)(ctx + 36u);
            uint32_t (*send_fn)(void *, const void *, uint32_t) =
                *(uint32_t (**)(void *, const void *, uint32_t))(void *)(ops + 8u);
            uint32_t plen_wire = ((uint32_t)pkt[5] << 8) | (uint32_t)pkt[6];
            if (send_fn(*(void **)(void *)ops, pkt,
                        (plen_wire + 8u) & 0xFFFFu) == 1u) {
                break;
            }
            *(uint32_t *)(void *)(node + 12u) =
                (*(const uint32_t *)(const void *)g_ram_0a74) * 10u;
            node[16] = (uint8_t)(node[16] + 1u);
        }
        ctx = *(uint8_t **)(void *)(g_ram_3ab0 + 88u);
        q2_head = ctx + 4u;
        node = next;
    }

    ctx = *(uint8_t **)(void *)(g_ram_3ab0 + 88u);
    rom_os_mutex_post(ctx + 120u);
}

/* 52. sub_01e02ce2 (10_text1_tu00.S:5383) — RCSP task main loop */
void fn_01e02ce2(void)
{
    for (;;) {
        (void)rom_os_sem_pend(g_ram_4100, 0);
        fn_01e02a06();
    }
}

/* Inert stubs for absorbed shared-frame cluster fragments (C08..C12) */
void fn_01e01602(void) {}
void fn_01e01750(void) {}
void fn_01e01764(void) {}
void fn_01e01f0c(void) {}
void fn_01e02cce(void) {}

#else
typedef int tk5_rcsp_ota_host_stub_t;
#endif /* TK5_HOST_TEST */
