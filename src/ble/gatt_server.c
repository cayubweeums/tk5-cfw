/* TK5 AC632N BLE GATT / ATT Server (BTstack att_server + att_dispatch)
 * (Group B of asm/reloc/10_text1_tu12.S).
 *
 * Dissolves all 22 remaining GATT/ATT server gates in 10_text1_tu12.S:
 *   fn_01e31b2e (+ fn_01e31b3a & L_code_01e31b46 — 24 B contiguous descriptor),
 *   fn_01e31b6a, fn_01e31b7c, fn_01e31b92, fn_01e31bb0, fn_01e31bf8,
 *   fn_01e31c16,
 *   fn_01e31c1a (+ absorbed shared-frame fn_01e31c70),
 *   fn_01e31c74 (+ absorbed shared-frame fn_01e31cf2),
 *   fn_01e31cf6,
 *   fn_01e31d08 (+ absorbed shared-frame fn_01e31dac),
 *   fn_01e31dae, fn_01e31dbe, fn_01e31f1e, fn_01e31f5e, fn_01e31fa2,
 *   fn_01e31fcc, fn_01e32226.
 * (fn_01e31b56, fn_01e31ba0, fn_01e31bfa already live in src/power/fuel_lut.c.)
 */

#include <stddef.h>
#include <stdint.h>

#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

/* Rodata tables (asm/reloc/20_rodata.S) */
extern const uint8_t ro_01e3810e[]; /* default ATT DB */
extern const uint8_t ro_01e38268[]; /* custom ATT DB */

/* External C / asm callees */
extern uint32_t fn_01e1497c(void *att_conn, const void *req, uint32_t len, void *resp);
extern uint32_t fn_01e2bfc4(const void *buf, uint32_t off);
extern uint32_t fn_01e2bfd2(void *iter);
extern uint8_t *fn_01e2bfee(void *iter);
extern void     fn_01e2c2ec(void *list_head, void *item);
extern void     fn_01e2c5c6(void *buf, uint32_t off, uint32_t val16);
extern uint32_t fn_01e2c9f0(void);
extern void     fn_01e2ca72(uint32_t cid);
extern void     fn_01e2cad8(void *node);
extern void     fn_01e2cce4(void (*handler)(uint32_t, uint32_t, uint8_t *, uint32_t),
                            uint32_t cid);
extern void     fn_01e2d420(void *iter);
extern void     fn_01e2e50c(uint32_t timer_id);
extern void     fn_01e2e9bc(const void *src, void *dst);
extern uint32_t fn_01e2e9ce(void *head);
extern uint32_t fn_01e2e9d8(uint32_t con_handle);
extern uint32_t fn_01e2e9dc(uint32_t con_handle, uint32_t cid, uint32_t len);
extern void     fn_01e2eab4(void *timer_desc, uint32_t type);
extern uint32_t fn_01e2efcc(void);
extern uint32_t fn_01e2f40e(void);
extern void     fn_01e2f418(void *addr, uint32_t addr_type, uint8_t *out_sec);
extern void     fn_01e2f438(void);
extern void     fn_01e2fb36(void *node);
extern uint32_t fn_01e30fe8(uint32_t con_handle);
extern uint32_t fn_01e3100a(uint32_t con_handle);
extern uint32_t fn_01e31024(uint32_t con_handle);
extern void     fn_01e3104a(uint32_t con_handle);
extern uint8_t *fn_01e31b56(uint32_t con_handle);

typedef void (*att_pkt_handler_t)(uint32_t ptype, uint32_t channel,
                                  uint8_t *pkt, uint32_t len);
typedef void (*att_sec_cb_t)(uint32_t con_handle, uint32_t state);
typedef void (*att_can_send_cb_t)(void *ctx);

/* Contiguous 24-byte GATT descriptor (0x01e31b2e..0x01e31b46, Hazard H2).
 * Absorbs both fn_01e31b2e (bytes 0..11) and fn_01e31b3a (bytes 12..23). */
const uint8_t fn_01e31b2e[24] = {
    0x06, 0x01, 0x00, 0xFF, 0xFF, 0x00, 0x28, 0xD0,
    0x00, 0x2D, 0x12, 0x1E, 0x4B, 0x0F, 0xA4, 0x99,
    0x4E, 0xCE, 0xB5, 0x31, 0xF4, 0x05, 0x79, 0x00
};

/* Externally called from 10_text1_tu00.S:13378 (was inside fn_01e31b3a gate) */
void L_code_01e31b46(void)
{
    *(const void **)(void *)(g_ram_248c + 16u) = ro_01e38268;
}

/* Forward declarations within this TU */
void fn_01e31d08(uint32_t ptype, uint32_t channel, uint8_t *pkt, uint32_t len);
void fn_01e31dbe(uint32_t ptype, uint32_t channel, uint8_t *pkt, uint32_t len);
void fn_01e31fcc(uint32_t ptype, uint32_t channel, uint8_t *pkt, uint32_t len);
void fn_01e32226(uint8_t *timer_desc);

/* sub_01e31b6a (10_text1_tu12.S:3483) — att_dispatch_server_request_can_send */
void fn_01e31b6a(void)
{
    g_ram_248c[8] |= 2u;
    fn_01e2ca72(4u);
}

/* sub_01e31b7c (10_text1_tu12.S:3496) — queue ATT MTU exchange request */
void fn_01e31b7c(uint32_t con_handle)
{
    if (con_handle == 0u) {
        return;
    }
    uint8_t *att = fn_01e31b56(con_handle);
    if (att != NULL) {
        att[579] |= 2u;
        fn_01e31b6a();
    }
}

/* sub_01e31b92 (10_text1_tu12.S:3513) — clear ATT server global state */
void fn_01e31b92(void)
{
    rom_memset(g_ram_248c, 0, 64u);
}

/* sub_01e31bb0 (10_text1_tu12.S:3535) — att_server_init */
void fn_01e31bb0(void *read_cb, void *write_cb)
{
    uint8_t *srv = g_ram_248c;
    *(att_pkt_handler_t *)(void *)(srv + 40u) = fn_01e31dbe;
    fn_01e2cad8(srv + 36u);
    *(att_pkt_handler_t *)(void *)(srv + 48u) = fn_01e31dbe;
    fn_01e2fb36(srv + 44u);
    *(att_pkt_handler_t *)(void *)(srv + 4u) = fn_01e31fcc;
    fn_01e2cce4(fn_01e31d08, 4u);
    *(const void **)(void *)(srv + 16u) = ro_01e3810e;
    *(void **)(void *)(srv + 20u) = read_cb;
    *(void **)(void *)(srv + 24u) = write_cb;
}

/* sub_01e31bf8 (10_text1_tu12.S:3563) — request can-send thunk */
void fn_01e31bf8(void)
{
    fn_01e31b6a();
}

/* sub_01e31c16 (10_text1_tu12.S:3590) — att_server_can_send_packet_now */
uint32_t fn_01e31c16(uint32_t con_handle)
{
    return fn_01e2e9d8(con_handle);
}

/* sub_01e31c1a (10_text1_tu12.S:3598, absorbing fn_01e31c70) — att_server_notify */
uint32_t fn_01e31c1a(uint32_t con_handle, uint32_t attr_handle,
                     const void *value, int32_t value_len)
{
    uint8_t *att = fn_01e31b56(con_handle);
    if (att == NULL) {
        return 2u;
    }
    if (fn_01e31c16(con_handle) == 0u) {
        return 87u;
    }
    (void)fn_01e2efcc();
    uint8_t *buf = g_ram_1fc0;
    buf[16] = 27u; /* ATT_HANDLE_VALUE_NOTIFICATION */
    fn_01e2c5c6(buf + 16u, 1u, attr_handle);

    int32_t max_len = (int32_t)(uint32_t)(*(uint16_t *)(void *)(att + 46u)) - 3;
    int32_t send_len = (value_len > max_len) ? max_len : value_len;
    rom_memcpy(buf + 19u, value, (uint32_t)(uint16_t)send_len);
    return fn_01e2e9dc(*(uint16_t *)(void *)(att + 44u), 4u,
                       (uint32_t)(uint16_t)(send_len + 3));
}

/* sub_01e31c74 (10_text1_tu12.S:3651, absorbing fn_01e31cf2) — att_server_indicate */
uint32_t fn_01e31c74(uint32_t con_handle, uint32_t attr_handle,
                     const void *value, int32_t value_len)
{
    uint8_t *att = fn_01e31b56(con_handle);
    if (att == NULL) {
        return 2u;
    }
    if (*(uint32_t *)(void *)(att + 20u) != 0u) {
        return 144u;
    }
    if (fn_01e31c16(con_handle) == 0u) {
        return 87u;
    }

    *(uint32_t *)(void *)(att + 20u) = attr_handle;
    *(uint32_t *)(void *)(att + 28u) = 0u;
    *(uint32_t *)(void *)(att + 24u) = 0u;
    *(uint32_t *)(void *)(att + 32u) = 30000u;
    *(void (**)(uint8_t *))(void *)(att + 36u) = fn_01e32226;
    *(uint8_t **)(void *)(att + 40u) = att;
    fn_01e2eab4(att + 24u, 130u);

    (void)fn_01e2efcc();
    uint8_t *buf = g_ram_1fc0;
    buf[16] = 29u; /* ATT_HANDLE_VALUE_INDICATION */
    fn_01e2c5c6(buf + 16u, 1u, attr_handle);

    int32_t max_len = (int32_t)(uint32_t)(*(uint16_t *)(void *)(att + 46u)) - 3;
    int32_t send_len = (value_len > max_len) ? max_len : value_len;
    rom_memcpy(buf + 19u, value, (uint32_t)(uint16_t)send_len);
    (void)fn_01e2e9dc(*(uint16_t *)(void *)(att + 44u), 4u,
                      (uint32_t)(uint16_t)(send_len + 3));
    return 0u;
}

/* sub_01e31cf6 (10_text1_tu12.S:3723) — att_server_request_can_send_now_event */
void fn_01e31cf6(void)
{
    g_ram_248c[60] |= 1u;
    fn_01e31b6a();
}

/* sub_01e31d08 (10_text1_tu12.S:3735, absorbing fn_01e31dac) — att_packet_handler */
void fn_01e31d08(uint32_t ptype, uint32_t channel, uint8_t *pkt, uint32_t len)
{
    uint8_t *srv = g_ram_248c;
    if (ptype == 4u) {
        if (pkt[0] != 120u) {
            return;
        }
        uint8_t flags = srv[8];
        if ((flags & 4u) != 0u) {
            return;
        }
        if (fn_01e2c9f0() == 0u) {
            return;
        }
        srv[8] = (uint8_t)(flags | 4u);
        if ((flags & 2u) != 0u) {
            att_pkt_handler_t server_cb = *(att_pkt_handler_t *)(void *)(srv + 4u);
            if (server_cb != NULL) {
                srv[8] &= (uint8_t)~2u;
                server_cb(4u, channel, pkt, len);
                if (fn_01e2c9f0() == 0u) {
                    srv[8] &= (uint8_t)~4u;
                    return;
                }
            }
        }
        att_pkt_handler_t client_cb = *(att_pkt_handler_t *)(void *)srv;
        if (client_cb != NULL && (srv[8] & 1u) != 0u) {
            srv[8] &= (uint8_t)~1u;
            client_cb(4u, channel, pkt, len);
        }
        srv[8] &= (uint8_t)~4u;
        return;
    }

    if (ptype != 8u) {
        return;
    }
    att_pkt_handler_t cb;
    if ((pkt[0] & 1u) != 0u) {
        cb = *(att_pkt_handler_t *)(void *)srv;
        if (cb == NULL) {
            cb = *(att_pkt_handler_t *)(void *)(srv + 4u);
        }
    } else {
        cb = *(att_pkt_handler_t *)(void *)(srv + 4u);
        if (cb == NULL) {
            cb = *(att_pkt_handler_t *)(void *)srv;
        }
    }
    if (cb != NULL) {
        cb(8u, channel, pkt, len);
    }
}

/* sub_01e31dae (10_text1_tu12.S:3811) — advance pending ATT request to ready */
void fn_01e31dae(uint8_t *att)
{
    uint32_t *state = (uint32_t *)(void *)att;
    if (*state == 1u) {
        *state = 3u;
        fn_01e31b6a();
    }
}

/* sub_01e31dbe (10_text1_tu12.S:3825) — att_event_packet_handler (HCI/SM events) */
void fn_01e31dbe(uint32_t ptype, uint32_t channel, uint8_t *pkt, uint32_t len)
{
    (void)channel;
    (void)len;
    if (ptype != 4u) {
        return;
    }

    switch (pkt[0]) {
    case 5u: {
        uint8_t *att = fn_01e31b56(fn_01e2bfc4(pkt, 3u));
        if (att != NULL) {
            if (*(uint32_t *)(void *)(att + 20u) != 0u) {
                fn_01e2e50c(*(uint32_t *)(void *)(att + 28u));
            }
            *(uint16_t *)(void *)(att + 44u) = 0u;
            *(uint32_t *)(void *)(att + 20u) = 0u;
            *(uint32_t *)(void *)att = 0u;
        }
        break;
    }
    case 8u:
    case 48u: {
        uint32_t h = fn_01e2bfc4(pkt, 3u);
        uint8_t *att = fn_01e31b56(h);
        if (att != NULL) {
            att[50] = (uint8_t)fn_01e30fe8(h);
            att[51] = (uint8_t)fn_01e3100a(h);
        }
        break;
    }
    case 62u: {
        if (pkt[2] != 1u) {
            break;
        }
        uint32_t h = fn_01e2bfc4(pkt, 4u);
        uint8_t *att = fn_01e31b56(h);
        if (att != NULL) {
            att[4] = pkt[7];
            fn_01e2e9bc(pkt + 8u, att + 5u);
            *(uint16_t *)(void *)(att + 44u) = (uint16_t)h;
            *(void **)(void *)(att + 56u) = *(void **)(void *)(g_ram_248c + 16u);
            *(uint32_t *)(void *)att = 0u;
            *(uint16_t *)(void *)(att + 46u) = 23u;
            uint32_t max_mtu = fn_01e2f40e();
            if (max_mtu >= 517u) {
                max_mtu = 517u;
            }
            *(uint16_t *)(void *)(att + 48u) = (uint16_t)max_mtu;
            att[50] = 0u;
            att[51] = 0u;
            att[52] = 0u;
            *(uint32_t *)(void *)(att + 12u) = 0xFFFFFFFFu;
            att[579] &= (uint8_t)~1u;

            uint8_t sec = 0u;
            fn_01e2f418(att + 5u, att[4], &sec);
            att[579] = (uint8_t)((att[579] & 227u) | ((sec << 2) & 28u));
        }
        break;
    }
    case 216u: {
        uint8_t *att = fn_01e31b56(fn_01e2bfc4(pkt, 2u));
        if (att != NULL) {
            *(uint32_t *)(void *)(att + 16u) = 1u;
        }
        break;
    }
    case 217u: {
        uint8_t *att = fn_01e31b56(fn_01e2bfc4(pkt, 2u));
        if (att != NULL) {
            *(uint32_t *)(void *)(att + 16u) = 0u;
            *(uint32_t *)(void *)(att + 12u) = 0xFFFFFFFFu;
            fn_01e31dae(att);
        }
        break;
    }
    case 218u: {
        uint8_t *att = fn_01e31b56(fn_01e2bfc4(pkt, 2u));
        if (att != NULL) {
            *(uint32_t *)(void *)(att + 16u) = 0u;
            *(uint32_t *)(void *)(att + 12u) = fn_01e2bfc4(pkt, 18u);
            fn_01e31dae(att);
        }
        break;
    }
    case 220u: {
        uint8_t *att = fn_01e31b56(fn_01e2bfc4(pkt, 2u));
        if (att != NULL) {
            att[52] = pkt[11];
            fn_01e31b6a();
        }
        break;
    }
    default:
        break;
    }
}

/* sub_01e31f1e (10_text1_tu12.S:3981) — emit ATT_EVENT_MTU_EXCHANGE_COMPLETE */
void fn_01e31f1e(uint32_t con_handle, uint32_t mtu)
{
    att_pkt_handler_t cb = *(att_pkt_handler_t *)(void *)(g_ram_248c + 52u);
    if (cb == NULL) {
        return;
    }
    uint8_t ev[6];
    ev[0] = 181u;
    ev[1] = 4u;
    fn_01e2c5c6(ev, 2u, con_handle);
    fn_01e2c5c6(ev, 4u, mtu);
    cb = *(att_pkt_handler_t *)(void *)(g_ram_248c + 52u);
    cb(4u, 0u, ev, 6u);
}

/* sub_01e31f5e (10_text1_tu12.S:4015) — emit ATT_EVENT_HANDLE_VALUE_INDICATION_COMPLETE */
void fn_01e31f5e(uint32_t status, uint32_t con_handle, uint32_t attr_handle)
{
    att_pkt_handler_t cb = *(att_pkt_handler_t *)(void *)(g_ram_248c + 52u);
    if (cb == NULL) {
        return;
    }
    uint8_t ev[7];
    ev[0] = 182u;
    ev[1] = 5u;
    ev[2] = (uint8_t)status;
    fn_01e2c5c6(ev, 3u, con_handle);
    fn_01e2c5c6(ev, 5u, attr_handle);
    cb = *(att_pkt_handler_t *)(void *)(g_ram_248c + 52u);
    cb(4u, 0u, ev, 7u);
}

/* sub_01e31fa2 (10_text1_tu12.S:4050) — update ATT ANCS/profile state & notify cb */
void fn_01e31fa2(uint32_t con_handle, uint32_t state)
{
    if (con_handle == 0u) {
        return;
    }
    uint8_t *att = fn_01e31b56(con_handle);
    if (att == NULL) {
        return;
    }
    att[579] = (uint8_t)((att[579] & 195u) | ((state << 2) & 28u));
    att_sec_cb_t cb = *(att_sec_cb_t *)(void *)(att + 580u);
    if (cb != NULL) {
        cb(*(uint16_t *)(void *)(att + 44u), state);
    }
}

/* sub_01e31fcc (10_text1_tu12.S:4076) — att_server_packet_handler */
void fn_01e31fcc(uint32_t ptype, uint32_t channel, uint8_t *pkt, uint32_t len)
{
    uint8_t *srv = g_ram_248c;

    if (ptype == 8u) {
        uint8_t *att = fn_01e31b56(channel);
        if (att == NULL) {
            return;
        }
        *(void **)(void *)(srv + 12u) = *(void **)(void *)(att + 56u);
        uint8_t op = pkt[0];
        if (op == 82u) {
            (void)fn_01e1497c(att + 44u, pkt, len, NULL);
            return;
        }
        if (op == 30u && *(uint32_t *)(void *)(att + 20u) != 0u) {
            fn_01e2e50c(*(uint32_t *)(void *)(att + 28u));
            uint32_t attr_h = *(uint16_t *)(void *)(att + 20u);
            *(uint32_t *)(void *)(att + 20u) = 0u;
            fn_01e31f5e(0u, *(uint16_t *)(void *)(att + 44u), attr_h);
            return;
        }
        if (len > 517u || *(uint32_t *)(void *)att != 0u) {
            return;
        }
        if ((att[579] & 28u) == 24u) {
            if (op == 1u) {
                fn_01e31fa2(*(uint16_t *)(void *)(att + 44u), 1u);
                return;
            }
            if (op == 7u) {
                fn_01e31fa2(*(uint16_t *)(void *)(att + 44u), 2u);
                return;
            }
        }
        *(uint32_t *)(void *)att = 1u;
        *(uint16_t *)(void *)(att + 60u) = (uint16_t)len;
        rom_memcpy(att + 62u, pkt, len);
        fn_01e31dae(att);
        return;
    }

    if (ptype != 4u || pkt[0] != 120u) {
        return;
    }

    uint32_t iter[3];
    fn_01e2d420(iter);
    while (fn_01e2bfd2(iter) != 0u) {
        uint8_t *conn = fn_01e2bfee(iter);
        uint8_t *att = conn + 120u;
        *(void **)(void *)(srv + 12u) = *(void **)(void *)(att + 56u);

        uint8_t flags = att[579];
        if ((flags & 1u) != 0u) {
            continue;
        }

        if (*(uint32_t *)(void *)att == 3u) {
            (void)fn_01e2efcc();
            uint32_t resp_len = fn_01e1497c(
                att + 44u, att + 62u,
                *(uint16_t *)(void *)(att + 60u), g_ram_1fc0 + 16u);
            if (resp_len >= 4u &&
                g_ram_1fc0[16] == 1u &&
                g_ram_1fc0[20] == 8u &&
                att[51] != 0u) {
                uint32_t st = fn_01e31024(*(uint16_t *)(void *)(att + 44u));
                if (st == 1u) {
                    fn_01e2f438();
                    continue;
                }
                if (st == 0u) {
                    fn_01e2f438();
                    fn_01e3104a(*(uint16_t *)(void *)(att + 44u));
                    continue;
                }
            }
            *(uint32_t *)(void *)att = 0u;
            if (resp_len == 0u) {
                fn_01e2f438();
                if (att[62] == 3u) {
                    att[579] &= (uint8_t)~32u;
                    fn_01e31f1e(*(uint16_t *)(void *)(att + 44u),
                                *(uint16_t *)(void *)(att + 46u));
                }
                continue;
            }
            (void)fn_01e2e9dc(*(uint16_t *)(void *)(att + 44u), 4u, resp_len);
            if (g_ram_1fc0[16] == 3u) {
                fn_01e31f1e(*(uint16_t *)(void *)(att + 44u),
                            *(uint16_t *)(void *)(att + 46u));
            }
            if ((srv[60] & 1u) != 0u ||
                fn_01e2e9ce(*(void **)(void *)(srv + 56u)) == 0u) {
                fn_01e31b6a();
                return;
            }
            continue;
        }

        if ((flags & 32u) != 0u) {
            continue;
        }
        if ((flags & 2u) != 0u) {
            if (fn_01e2efcc() != 0u) {
                g_ram_1fc0[16] = 2u;
                fn_01e2c5c6(g_ram_1fc0 + 16u, 1u,
                            *(uint16_t *)(void *)(att + 48u));
                if (fn_01e2e9dc(*(uint16_t *)(void *)(att + 44u), 4u, 3u) != 0u) {
                    fn_01e2f438();
                } else {
                    att[579] = (uint8_t)((att[579] & 221u) | 32u);
                }
            }
            fn_01e31b6a();
            continue;
        }
        if ((flags & 28u) == 20u) {
            if (fn_01e2efcc() != 0u) {
                rom_memcpy(g_ram_1fc0 + 16u, fn_01e31b2e, 23u);
                if (fn_01e2e9dc(*(uint16_t *)(void *)(att + 44u), 4u, 23u) != 0u) {
                    fn_01e2f438();
                } else {
                    att[579] = (uint8_t)((att[579] & 195u) | 56u);
                }
            }
            fn_01e31b6a();
        }
    }

    for (;;) {
        uint8_t *item = *(uint8_t **)(void *)(srv + 56u);
        if (fn_01e2e9ce(item) != 0u) {
            break;
        }
        uint32_t con_h = *(uint16_t *)(void *)(item + 8u);
        fn_01e2c2ec(srv + 56u, item);
        att_can_send_cb_t cb = *(att_can_send_cb_t *)(void *)(item + 4u);
        cb(*(void **)(void *)(item + 8u));
        if (fn_01e31c16(con_h) == 0u) {
            if (fn_01e2e9ce(*(void **)(void *)(srv + 56u)) == 0u ||
                (srv[60] & 1u) != 0u) {
                fn_01e31b6a();
            }
            return;
        }
    }

    if ((srv[60] & 1u) != 0u) {
        srv[60] &= (uint8_t)~1u;
        att_pkt_handler_t cb = *(att_pkt_handler_t *)(void *)(srv + 52u);
        if (cb != NULL) {
            uint16_t ev16 = 183u;
            cb(4u, 0u, (uint8_t *)(void *)&ev16, 2u);
        }
    }
}

/* sub_01e32226 (10_text1_tu12.S:4315) — ATT indication timeout callback */
void fn_01e32226(uint8_t *timer_desc)
{
    uint8_t *att = *(uint8_t **)(void *)(timer_desc + 16u);
    if (att != NULL) {
        fn_01e31f5e(145u, *(uint16_t *)(void *)(att + 44u),
                    *(uint16_t *)(void *)(att + 20u));
    }
}

/* Inert mid-entry stubs suppressing absorbed shared-frame/data gates in 10_text1_tu12.S */
void fn_01e31b3a(void) {}
void fn_01e31c70(void) {}
void fn_01e31cf2(void) {}
void fn_01e31dac(void) {}

#else
typedef int tk5_ble_gatt_server_host_stub_t;
#endif /* !TK5_HOST_TEST */
