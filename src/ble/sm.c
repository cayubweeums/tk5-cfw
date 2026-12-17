/* TK5 JieLi BTstack BLE Security Manager (SM) state machine, key distribution,
 * and SMP packet/HCI event handlers (Group A of asm/reloc/10_text1_tu12.S).
 *
 * Dissolves all 27 remaining SM gates of 10_text1_tu12.S:
 *   fn_01e2fbce (+ alias tk5_fatfs_pkt14_build_call),
 *   fn_01e2fdb0,
 *   fn_01e2fe70 (+ absorbed fn_01e2ff64),
 *   fn_01e2ff6a, fn_01e2ff84, fn_01e2ffae,
 *   fn_01e30130 (+ absorbed fn_01e3025e),
 *   fn_01e30266,
 *   fn_01e30344 (+ absorbed fn_01e3058a, fn_01e30e86),
 *   fn_01e30ea4,
 *   fn_01e30f28 (+ absorbed fn_01e30f8c),
 *   fn_01e30fc4, fn_01e3104a,
 *   fn_01e31062 (+ alias tk5_fatfs_slot_arm_tail),
 *   fn_01e31084 (+ absorbed fn_01e3179c, fn_01e317a6, fn_01e317c0),
 *   fn_01e317c6 (+ absorbed fn_01e31ae8),
 *   fn_01e31aec, fn_01e31b28.
 */

#include <stddef.h>
#include <stdint.h>

#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

/* Embedded rodata tables in asm/reloc/10_text1_tu11.S */
extern const uint32_t emb_01e2f888[]; /* 5x5 pairing method LUT (IO caps) */
extern const uint8_t  emb_01e2f8ec[]; /* 15-byte SMP PDU expected lengths */

/* External C / asm callees */
extern uint32_t fn_01e2bfc4(const void *buf, uint32_t off);
extern uint32_t fn_01e2bfd2(void *it);
extern void    *fn_01e2bfee(void *it);
extern void    *fn_01e2c00e(uint32_t handle);
extern void     fn_01e2c2ec(void *head, void *node);
extern int      fn_01e2c338(uint32_t msg, uint32_t argc, ...);
extern void     fn_01e2c5b6(void *dst, uint32_t val);
extern void     fn_01e2c5c6(void *buf, uint32_t off, uint32_t val);
extern void     fn_01e2ca72(uint32_t cid);
extern uint32_t fn_01e2ca9c(const void *buf, uint32_t off);
extern void     fn_01e2d414(void *it, void *list_head);
extern void     fn_01e2d420(void *it);
extern void     fn_01e2e50c(void *timer);
extern void     fn_01e2e9aa(const void *src, void *dst);
extern void     fn_01e2e9bc(const void *src, void *dst);
extern uint32_t fn_01e2e9ce(const void *list);
extern uint32_t fn_01e2e9d8(uint32_t handle);
extern void     fn_01e2ea2a(uint32_t handle, const void *buf, uint32_t len);
extern void     fn_01e2ea66(uint32_t handle, void *type_out, void *addr_out);
extern void     fn_01e2eab4(void *timer, uint32_t ms);
extern uint32_t fn_01e2eaf0(const void *buf, uint32_t off);
extern uint32_t fn_01e2eb6c(const void *local_addr, uint32_t local_type,
                            const void *peer_addr, uint32_t peer_type,
                            const void *ltk);
extern void     fn_01e2ec28(const void *src, void *dst);
extern uint32_t fn_01e2ec3a(uint32_t handle);
extern void     fn_01e2ec64(uint32_t handle, void *type_out, void *addr_out);
extern uint32_t fn_01e2ed04(uint32_t role, const void *addr, uint32_t addr_type,
                            const void *irk, const void *ltk, const void *meta);
extern uint32_t fn_01e2efc0(const void *addr, uint32_t addr_type, uint32_t role,
                            void *out_rec);
extern void     fn_01e2f0e4(void *node);
extern void     fn_01e2f446(const void *addr, uint32_t addr_type);
extern void     fn_01e2f4be(const void *src, void *dst);
extern uint32_t fn_01e2f4d0(const void *buf, uint32_t off);
extern uint32_t fn_01e2f4dc(const void *addr, uint32_t addr_type);
extern int32_t  fn_01e2f6cc(void);
extern void     fn_01e2f6e2(int32_t idx, void *type_out, void *addr_out,
                            void *irk_out);
extern void     fn_01e2f742(int32_t idx, void *ediv_out, void *rand_out,
                            void *ltk_out, void *ksz_out, void *sec_out,
                            void *auth_out);
extern int32_t  fn_01e2f7c2(uint32_t addr_type, const void *addr,
                            const void *irk);
extern void     fn_01e2f7f2(int32_t idx, uint32_t ediv, const void *rand8,
                            const void *ltk16, uint32_t key_sz, uint32_t sec,
                            uint32_t auth);
extern void     fn_01e2f85e(void);
extern void     fn_01e2f874(int32_t idx);
extern void     fn_01e2fb76(uint32_t d, uint32_t r, void *out16);
extern void     fn_01e2fb9c(const void *key16, const void *pt16, void *ctx);
extern void     fn_01e2fc0a(uint32_t ev, uint32_t handle, uint32_t addr_type,
                            const void *addr);
extern void     fn_01e2fc3c(uint32_t ev, uint32_t handle, uint32_t addr_type,
                            const void *addr, uint32_t idx);
extern void     fn_01e2fc96(uint32_t status);
extern void     fn_01e2fd74(uint32_t handle, uint32_t addr_type,
                            const void *addr, uint32_t param);
extern void     fn_01e3000a(void *conn);
extern void     fn_01e300aa(const void *r16, const void *preq7,
                            const void *pres7, uint32_t iat, uint32_t rat,
                            void *out16);
extern uint32_t fn_01e300ec(uint32_t role);
extern uint32_t fn_01e31bfa(uint32_t handle);
extern void     fn_01e32590(uint32_t timer_id);
extern uint32_t fn_01e32592(uint32_t arg, void (*cb)(uint32_t), uint32_t ms);
extern void     fn_01e32b90(void *ptr);
extern void     fn_01e3fc2e(void *rpa_out6, const void *irk16);
extern void     fn_01e41d70(uint32_t handle, uint32_t reason);
extern void     fn_01e41fe8(void);
extern void     fn_01e41ff8(const void *addr6);
extern void     fn_01e42006(uint32_t handle);
extern void     fn_01e42018(uint32_t handle, uint32_t rand_hi, uint32_t rand_lo,
                            uint32_t ediv, const void *ltk16);
extern void     fn_01e4204e(uint32_t handle, const void *ltk16);
extern void     fn_01e420d2(const void *addr6);

/* Forward declarations within this TU */
void fn_01e30344(void);
void fn_01e31062(void *timer);
void fn_01e31aec(uint32_t handle);
void fn_01e31b28(uint32_t handle);

typedef void (*sm_pkt_cb_t)(uint32_t type, uint32_t ch, const void *pkt,
                            uint32_t len);
typedef uint32_t (*sm_oob_cb_t)(uint32_t addr_type, const void *addr,
                                void *tk_out);
typedef void (*sm_passkey_cb_t)(uint32_t *passkey, uint32_t handle);

static uint8_t *sm_get(void)
{
    return *(uint8_t **)(void *)g_ram_1104;
}

static uint8_t *sm_conn_for_handle(uint32_t handle)
{
    uint8_t *hci = (uint8_t *)fn_01e2c00e(handle);
    return (hci != NULL) ? (hci + 60u) : NULL;
}

/* sub_01e2fbce (10_text1_tu12.S:8) — dispatch SM event packet to listeners */
void fn_01e2fbce(const void *pkt, uint32_t len)
{
    uint32_t it[3];
    uint8_t *sm = sm_get();
    fn_01e2d414(it, sm + 396u);
    while (fn_01e2bfd2(it) != 0u) {
        uint8_t *node = (uint8_t *)fn_01e2bfee(it);
        sm_pkt_cb_t cb = *(sm_pkt_cb_t *)(void *)(node + 4u);
        cb(4u, 0u, pkt, len);
    }
}
extern void tk5_fatfs_pkt14_build_call(const void *pkt, uint32_t len)
    __attribute__((alias("fn_01e2fbce")));

/* sub_01e2fdb0 (10_text1_tu12.S:250) — prepare pairing req/rsp parameters */
void fn_01e2fdb0(uint8_t *conn)
{
    uint8_t *sm = sm_get();
    uint8_t *peer_info = sm + 296u;
    peer_info[2] = conn[5];
    rom_memcpy(peer_info + 3u, conn + 6u, 6u);

    sm_oob_cb_t oob_cb = *(sm_oob_cb_t *)(void *)(peer_info + 108u);
    uint32_t oob_flag = 0u;
    if (oob_cb != NULL) {
        oob_flag = oob_cb(conn[5], conn + 6u, sm + 32u);
        sm = sm_get();
    }

    uint8_t *p64 = sm + 64u;
    uint8_t *p310 = sm + 310u;
    uint8_t *auth_ptr;
    uint8_t *out;

    if (conn[2] != 0u) {
        fn_01e2ea66(*(uint16_t *)(void *)conn, p64 + 80u, p64 + 87u);
        sm[143] = conn[5];
        rom_memcpy(p64 + 81u, conn + 6u, 6u);
        auth_ptr = p310 + 2u;
        out = p64 + 8u;
    } else {
        fn_01e2ea66(*(uint16_t *)(void *)conn, p64 + 79u, p64 + 81u);
        sm[144] = conn[5];
        rom_memcpy(p64 + 87u, conn + 6u, 6u);
        uint8_t *ksrc = (conn[2] != 0u) ? (p310 + 2u) : (p310 + 3u);
        uint8_t kd = (uint8_t)((ksrc[0] & 1u) | 6u);
        p64[6] = kd;
        p64[7] = kd;
        auth_ptr = p310 + 3u;
        out = p64 + 1u;
    }

    uint32_t io_caps = *(uint16_t *)(void *)(p310 + 4u);
    uint32_t io_sel = (conn[2] != 0u) ? io_caps : (io_caps >> 4);
    out[1] = (uint8_t)(io_sel & 15u);
    out[2] = (uint8_t)oob_flag;
    out[3] = auth_ptr[0];
    out[4] = p310[0];
}

/* sub_01e2fe70 (10_text1_tu12.S:336, absorbing fn_01e2ff64) — select pairing method */
uint32_t fn_01e2fe70(uint8_t *conn)
{
    uint8_t *sm = sm_get();
    uint8_t *kdist_ptr;
    uint8_t *peer_req;
    if (conn[2] != 0u) {
        kdist_ptr = sm + 71u;
        peer_req = sm + 65u;
    } else {
        kdist_ptr = sm + 77u;
        peer_req = sm + 72u;
    }

    uint32_t peer_max = peer_req[4];
    uint8_t *p308 = sm + 308u;
    if (p308[3] > peer_max) {
        conn[21] = 0u;
        return 6u;
    }

    uint32_t my_max = p308[2];
    uint32_t kdist = kdist_ptr[0];
    uint32_t key_sz = (my_max <= peer_max) ? my_max : peer_max;
    conn[21] = (uint8_t)key_sz;
    if (key_sz == 0u) {
        return 6u;
    }

    *(uint32_t *)(void *)(sm + 28u) = 0u;
    uint8_t *p48 = sm + 48u;
    p48[0] = 0u;

    uint32_t mode_bit;
    if (p48[19] != 0u && p48[26] != 0u) {
        *(uint32_t *)(void *)(sm + 28u) = 5u;
        mode_bit = (uint32_t)p308[1] >> 1;
    } else if (((p48[20] & 4u) == 0u) && ((p48[27] & 4u) == 0u)) {
        mode_bit = p308[1];
    } else {
        rom_memset(sm + 32u, 0, 16u);
        uint32_t io_i = p48[18];
        uint32_t io_r = p48[25];
        if (io_i > 4u || io_r > 4u) {
            mode_bit = p308[1];
        } else {
            uint32_t method = emb_01e2f888[io_r * 5u + io_i];
            *(uint32_t *)(void *)(sm + 28u) = method;
            switch (method) {
            case 0u:
                mode_bit = p308[1];
                break;
            case 1u:
            case 2u:
            case 3u:
                mode_bit = (uint32_t)p308[1] >> 2;
                break;
            case 4u:
                mode_bit = (uint32_t)p308[1] >> 3;
                break;
            case 5u:
                mode_bit = (uint32_t)p308[1] >> 1;
                break;
            default:
                return 3u;
            }
        }
    }

    if ((mode_bit & 1u) == 0u) {
        return 3u;
    }

    uint32_t mask = (0u - (kdist & 1u)) & 3u;
    if ((kdist & 2u) != 0u) {
        mask |= 12u;
    }
    mask |= (kdist << 2) & 16u;
    sm[25] = 0u;
    sm[23] = (uint8_t)mask;
    sm[24] = (uint8_t)mask;
    conn[20] = (uint8_t)((conn[20] & 15u) | 16u);
    return 0u;
}

/* sub_01e2ff6a (10_text1_tu12.S:464) — stop active SM timeout timer */
void fn_01e2ff6a(void)
{
    uint8_t *sm = sm_get();
    void *t = *(void **)(void *)(sm + 4u);
    if (t != NULL) {
        fn_01e2e50c(t);
        sm = sm_get();
        *(uint32_t *)(void *)(sm + 4u) = 0u;
    }
}

/* sub_01e2ff84 (10_text1_tu12.S:481) — restart 30s SM procedure timeout timer */
void fn_01e2ff84(void *conn)
{
    fn_01e2ff6a();
    uint8_t *sm = sm_get();
    *(uint32_t *)(void *)(sm + 4u) = 0u;
    *(uint32_t *)(void *)(sm + 0u) = 0u;
    *(uint32_t *)(void *)(sm + 8u) = 30u;
    *(void (**)(void *))(void *)(sm + 12u) = fn_01e31062;
    *(void **)(void *)(sm + 16u) = conn;
    fn_01e2eab4(sm, 131u);
}

/* sub_01e2ffae (10_text1_tu12.S:503) — release SM lock if owned by handle */
void fn_01e2ffae(uint32_t handle)
{
    uint8_t *sm = sm_get();
    if (*(uint16_t *)(void *)(sm + 400u) == (uint16_t)handle) {
        fn_01e2ff6a();
        sm = sm_get();
        *(uint16_t *)(void *)(sm + 400u) = 0xFFFFu;
    }
}

/* sub_01e30130 (10_text1_tu12.S:706, absorbing fn_01e3025e) — store bonded keys */
void fn_01e30130(uint8_t *conn)
{
    uint8_t *sm = sm_get();
    int32_t idx = -1;

    if ((sm[25] & 4u) != 0u) {
        int32_t cnt = fn_01e2f6cc();
        for (int32_t i = 0; i < cnt; i++) {
            uint32_t at = 0u;
            uint8_t addr[6];
            uint8_t irk[16];
            fn_01e2f6e2(i, &at, addr, irk);
            sm = sm_get();
            if (rom_memcmp(irk, sm + 266u, 16u) == 0) {
                idx = i;
                break;
            }
            cnt = fn_01e2f6cc();
        }
    }

    if (idx < 0) {
        if (sm[298] != 0u) {
            idx = fn_01e2f7c2(sm[298], sm + 299u, sm + 266u);
            if (idx < 0) {
                *(int32_t *)(void *)(conn + 48u) = idx;
                return;
            }
        } else {
            int32_t cnt = fn_01e2f6cc();
            for (int32_t j = 0; j < cnt; j++) {
                uint32_t at2 = 0u;
                uint8_t addr2[6];
                fn_01e2f6e2(j, &at2, addr2, NULL);
                if (at2 == 0u) {
                    sm = sm_get();
                    if (rom_memcmp(addr2, sm + 299u, 6u) == 0) {
                        idx = j;
                        break;
                    }
                }
                cnt = fn_01e2f6cc();
            }
            if (idx < 0) {
                sm = sm_get();
                idx = fn_01e2f7c2(sm[298], sm + 299u, sm + 266u);
                if (idx < 0) {
                    *(int32_t *)(void *)(conn + 48u) = idx;
                    return;
                }
            }
        }
    }

    sm = sm_get();
    fn_01e2fc3c(222u, *(uint16_t *)(void *)conn, sm[298], sm + 299u,
                (uint16_t)idx);

    sm = sm_get();
    if (sm[48] != 0u) {
        uint32_t zero_rand[2] = { 0u, 0u };
        uint32_t auth = (*(uint32_t *)(void *)(conn + 32u) == 3u) ? 1u : 0u;
        fn_01e2f7f2(idx, 0u, zero_rand, sm + 157u, conn[21],
                    (uint32_t)conn[20] >> 4, auth);
    } else if ((sm[25] & 3u) == 3u) {
        uint32_t auth = (*(uint32_t *)(void *)(conn + 32u) == 3u) ? 1u : 0u;
        fn_01e2f7f2(idx, *(uint16_t *)(void *)(sm + 240u), sm + 242u, sm + 250u,
                    conn[21], (uint32_t)conn[20] >> 4, auth);
    }
    *(int32_t *)(void *)(conn + 48u) = idx;
}

/* sub_01e30266 (10_text1_tu12.S:851) — persist responder bonding record */
void fn_01e30266(uint8_t *conn)
{
    uint8_t *sm = sm_get();
    if (sm[320] != 0u || (sm[312] & 1u) == 0u) {
        return;
    }

    uint32_t meta_w[6];
    uint8_t *meta = (uint8_t *)(void *)meta_w;
    meta[0] = sm[24];
    meta[1] = sm[25];
    meta[2] = (uint8_t)fn_01e31bfa(*(uint16_t *)(void *)conn);
    meta[3] = conn[21];
    meta[4] = (uint8_t)(conn[20] >> 4);
    meta[5] = (uint8_t)(*(uint32_t *)(void *)(conn + 32u));
    fn_01e2c5c6(meta, 6u, *(uint16_t *)(void *)(sm + 178u));

    sm = sm_get();
    uint8_t *ltk = sm + 157u;
    rom_memcpy(meta + 8u, sm + 180u, 8u);
    fn_01e2ec64(*(uint16_t *)(void *)conn, meta + 16u, meta + 17u);

    uint32_t ok = fn_01e2ed04(conn[2], sm + 299u, sm[298], sm + 266u, ltk, meta);
    fn_01e2fd74(*(uint16_t *)(void *)conn, conn[5], conn + 6u,
                (ok != 0u) ? 16u : 17u);
}

/* sub_01e30344 (10_text1_tu12.S:932, absorbing fn_01e3058a & fn_01e30e86) */
void fn_01e30344(void)
{
    uint8_t *sm = sm_get();

    /* 1. ER / IRK / DHK key generation */
    uint32_t kstate = *(uint32_t *)(void *)(sm + 324u);
    if ((kstate == 1u || kstate == 3u) &&
        *(uint32_t *)(void *)(sm + 368u) == 0u) {
        uint32_t tmp[4];
        fn_01e2fb76(kstate, 0u, tmp);
        sm = sm_get();
        *(uint32_t *)(void *)(sm + 324u) += 1u;
        fn_01e2fb9c(sm + 432u, tmp, NULL);
        return;
    }

    /* 2. Resolvable private address generation */
    uint32_t rstate = *(uint32_t *)(void *)(sm + 328u);
    if (rstate == 6u) {
        *(uint32_t *)(void *)(sm + 328u) = 1u;
        fn_01e41ff8(sm + 332u);
        return;
    }
    if (rstate == 2u) {
        *(uint32_t *)(void *)(sm + 328u) = 3u;
        *(uint32_t *)(void *)(sm + 376u) = 0u;
        fn_01e41fe8();
        return;
    }
    if (rstate == 4u && *(uint32_t *)(void *)(sm + 368u) == 0u) {
        uint32_t pt_w[4] = { 0u, 0u, 0u, 0u };
        uint8_t *pt = (uint8_t *)(void *)pt_w;
        rom_memcpy(pt + 13u, sm + 332u, 3u);
        *(uint32_t *)(void *)(sm + 328u) = 5u;
        fn_01e2fb9c(sm + 464u, pt, NULL);
        return;
    }

    /* 3. Peer address resolution state machine */
    uint32_t it[3];
    if (*(uint32_t *)(void *)(sm + 360u) == 0u) {
        fn_01e2d420(it);
        while (fn_01e2bfd2(it) != 0u) {
            uint8_t *hci = (uint8_t *)fn_01e2bfee(it);
            if (*(uint32_t *)(void *)(hci + 76u) == 1u) {
                uint32_t handle = *(uint16_t *)(void *)(hci + 60u);
                uint32_t atype = hci[65];
                rom_memcpy(sm + 349u, hci + 66u, 6u);
                sm[348] = (uint8_t)atype;
                *(uint32_t *)(void *)(sm + 340u) = 0u;
                *(uint32_t *)(void *)(sm + 360u) = 2u;
                *(void **)(void *)(sm + 356u) = hci + 60u;
                fn_01e2fc0a(216u, handle, atype, hci + 66u);
                *(uint32_t *)(void *)(hci + 76u) = 2u;
                sm = sm_get();
                break;
            }
        }
    }

    if (*(uint32_t *)(void *)(sm + 360u) == 0u) {
        uint8_t *node = *(uint8_t **)(void *)(sm + 364u);
        if (fn_01e2e9ce(node) == 0u) {
            fn_01e2c2ec(sm + 364u, node);
            uint32_t atype = node[12];
            rom_memcpy(sm + 349u, node + 4u, 6u);
            sm[348] = (uint8_t)atype;
            *(uint32_t *)(void *)(sm + 340u) = 0u;
            *(uint32_t *)(void *)(sm + 360u) = 1u;
            *(uint32_t *)(void *)(sm + 356u) = 0u;
            fn_01e2fc0a(216u, 0u, atype, node + 4u);
            sm = sm_get();
        }
    }

    if (*(uint32_t *)(void *)(sm + 360u) != 0u) {
        int32_t db_i = *(int32_t *)(void *)(sm + 340u);
        while (db_i < fn_01e2f6cc()) {
            uint32_t db_type = 0u;
            uint8_t db_addr[6];
            uint8_t db_irk[16];
            fn_01e2f6e2(db_i, &db_type, db_addr, db_irk);
            sm = sm_get();
            uint32_t want_type = sm[348];
            if (want_type == db_type && rom_memcmp(db_addr, sm + 349u, 6u) == 0) {
                fn_01e2fc96(0u);
                sm = sm_get();
                db_i = *(int32_t *)(void *)(sm + 340u);
                break;
            }
            if (want_type != 0u) {
                if (*(uint32_t *)(void *)(sm + 368u) == 1u) {
                    db_i = *(int32_t *)(void *)(sm + 340u);
                    break;
                }
                uint32_t pt_w[4] = { 0u, 0u, 0u, 0u };
                uint8_t *pt = (uint8_t *)(void *)pt_w;
                rom_memcpy(pt + 13u, sm + 349u, 3u);
                *(uint32_t *)(void *)(sm + 344u) = 1u;
                fn_01e2fb9c(db_irk, pt, *(void **)(void *)(sm + 356u));
                return;
            }
            db_i = *(int32_t *)(void *)(sm + 340u) + 1;
            *(int32_t *)(void *)(sm + 340u) = db_i;
        }
        if (db_i >= fn_01e2f6cc()) {
            fn_01e2fc96(1u);
            sm = sm_get();
        }
    }

    /* 4. Pending LTK negative reply (state 39) */
    fn_01e2d420(it);
    while (*(uint16_t *)(void *)(sm + 400u) == 0xFFFFu &&
           fn_01e2bfd2(it) != 0u) {
        uint8_t *hci = (uint8_t *)fn_01e2bfee(it);
        if (*(uint32_t *)(void *)(hci + 72u) == 39u) {
            *(uint32_t *)(void *)(hci + 72u) = 35u;
            uint32_t h = *(uint16_t *)(void *)(hci + 60u);
            fn_01e42006(h);
            fn_01e2fd74(h, hci[65], hci + 66u, 2u);
            return;
        }
    }

    /* 5. Main SM active connection loop (absorbed fn_01e3058a + fn_01e30e86) */
    for (;;) {
        fn_01e2d420(it);
        while (*(uint16_t *)(void *)(sm + 400u) == 0xFFFFu) {
            if (fn_01e2bfd2(it) == 0u) {
                return;
            }
            uint8_t *hci = (uint8_t *)fn_01e2bfee(it);
            uint8_t *conn = hci + 60u;
            uint32_t st = *(uint32_t *)(void *)(conn + 12u);

            if (st == 1u) {
                *(uint16_t *)(void *)(sm + 400u) = *(uint16_t *)(void *)conn;
            } else if (st == 36u) {
                uint32_t h = *(uint16_t *)(void *)conn;
                if (fn_01e2e9d8(h) != 0u) {
                    uint8_t sreq[2];
                    sreq[0] = 11u;
                    sreq[1] = sm[312];
                    *(uint32_t *)(void *)(conn + 12u) = 40u;
                    fn_01e2ea2a(h, sreq, 2u);
                } else {
                    fn_01e2ca72(6u);
                }
            } else if (st == 37u) {
                sm[173] = 0u;
                sm[22] = 255u;
                rom_memset(sm + 32u, 0, 16u);
                *(uint16_t *)(void *)(sm + 178u) = *(uint16_t *)(void *)(conn + 36u);
                *(uint16_t *)(void *)(sm + 180u) = *(uint16_t *)(void *)(conn + 38u);
                *(uint16_t *)(void *)(sm + 182u) = *(uint16_t *)(void *)(conn + 40u);
                *(uint16_t *)(void *)(sm + 184u) = *(uint16_t *)(void *)(conn + 42u);
                *(uint16_t *)(void *)(sm + 186u) = *(uint16_t *)(void *)(conn + 44u);
                conn[21] = (uint8_t)((sm[187] & 15u) + 1u);
                conn[20] = (uint8_t)((conn[20] & 15u) | (sm[187] & 16u));
                *(uint32_t *)(void *)(conn + 12u) = 47u;
                *(uint16_t *)(void *)(sm + 400u) = *(uint16_t *)(void *)conn;
            } else if (st == 41u) {
                if (hci[116] != 0u) {
                    return;
                }
                sm[173] = 0u;
                sm[22] = 255u;
                rom_memset(sm + 32u, 0, 16u);
                fn_01e2fdb0(conn);
                sm = sm_get();
                rom_memcpy(sm + 65u, conn + 22u, 7u);
                uint32_t err = fn_01e2fe70(conn);
                if (err != 0u) {
                    sm[20] = (uint8_t)err;
                    *(uint32_t *)(void *)(conn + 12u) = 1u;
                } else {
                    fn_01e2ff84(conn);
                    sm = sm_get();
                    *(uint32_t *)(void *)(conn + 12u) =
                        (*(uint32_t *)(void *)(sm + 28u) == 2u) ? 4u : 42u;
                }
                *(uint16_t *)(void *)(sm + 400u) = *(uint16_t *)(void *)conn;
            } else if (st == 53u) {
                sm[173] = 0u;
                sm[22] = 255u;
                rom_memset(sm + 32u, 0, 16u);
                int32_t bidx = *(int32_t *)(void *)(conn + 48u);
                if (bidx >= 0) {
                    uint32_t auth_out = 0u;
                    uint32_t sec_out = 0u;
                    uint32_t ksz_out = 0u;
                    fn_01e2f742(bidx, sm + 240u, sm + 242u, sm + 250u, &ksz_out,
                                &sec_out, &auth_out);
                    conn[21] = (uint8_t)ksz_out;
                    conn[20] = (uint8_t)((conn[20] & 15u) | ((sec_out & 15u) << 4));
                    *(uint32_t *)(void *)(conn + 32u) = (auth_out != 0u) ? 3u : 0u;
                }
                *(uint32_t *)(void *)(conn + 12u) = 54u;
                *(uint16_t *)(void *)(sm + 400u) = *(uint16_t *)(void *)conn;
            } else if (st == 56u) {
                sm[173] = 0u;
                sm[22] = 255u;
                rom_memset(sm + 32u, 0, 16u);
                fn_01e2fdb0(conn);
                fn_01e2ff84(conn);
                sm = sm_get();
                *(uint32_t *)(void *)(conn + 12u) = 57u;
                *(uint16_t *)(void *)(sm + 400u) = *(uint16_t *)(void *)conn;
            }
            sm = sm_get();
        }

        uint8_t *conn = sm_conn_for_handle(*(uint16_t *)(void *)(sm + 400u));
        if (conn == NULL) {
            return;
        }
        sm = sm_get();
        if (fn_01e2e9d8(*(uint16_t *)(void *)(sm + 400u)) == 0u) {
            fn_01e2ca72(6u);
            return;
        }
        if (sm[22] != 255u) {
            uint8_t pdu[2];
            pdu[0] = 14u;
            pdu[1] = sm[22];
            sm[22] = 255u;
            fn_01e2ea2a(*(uint16_t *)(void *)conn, pdu, 2u);
            return;
        }

        uint32_t st = *(uint32_t *)(void *)(conn + 12u);
        uint32_t h = *(uint16_t *)(void *)conn;
        switch (st) {
        case 1u: {
            uint8_t pdu[2];
            pdu[0] = 5u;
            pdu[1] = sm[20];
            *(uint32_t *)(void *)(conn + 12u) = (conn[2] != 0u) ? 35u : 52u;
            fn_01e2ea2a(h, pdu, 2u);
            fn_01e2ffae(h);
            sm = sm_get();
            fn_01e2fd74(h, conn[5], conn + 6u, 3u | ((uint32_t)sm[20] << 8));
            break;
        }
        case 4u:
        case 6u:
        case 8u:
        case 23u:
        case 25u:
            *(uint32_t *)(void *)(conn + 12u) = st + 1u;
            *(void **)(void *)(sm + 376u) = conn;
            fn_01e41fe8();
            return;
        case 10u:
        case 14u:
            if (*(uint32_t *)(void *)(sm + 368u) != 1u) {
                uint32_t tmp_w[4];
                const uint8_t *rnd = (st == 10u) ? (sm + 79u) : (sm + 111u);
                fn_01e300aa(rnd, sm + 65u, sm + 72u, sm[143], sm[144], tmp_w);
                *(uint32_t *)(void *)(conn + 12u) += 1u;
                fn_01e2fb9c(sm + 32u, tmp_w, conn);
            }
            break;
        case 12u:
        case 16u:
            if (*(uint32_t *)(void *)(sm + 368u) != 1u) {
                *(uint32_t *)(void *)(conn + 12u) = st + 1u;
                fn_01e2fb9c(sm + 32u, sm + 49u, conn);
                return;
            }
            break;
        case 18u: {
            uint8_t pdu[17];
            pdu[0] = 3u;
            fn_01e2e9aa(sm + 95u, pdu + 1u);
            *(uint32_t *)(void *)(conn + 12u) = (conn[2] != 0u) ? 44u : 59u;
            fn_01e2ea2a(h, pdu, 17u);
            fn_01e2ff84(conn);
            return;
        }
        case 19u: {
            uint8_t pdu[17];
            pdu[0] = 4u;
            fn_01e2e9aa(sm + 79u, pdu + 1u);
            *(uint32_t *)(void *)(conn + 12u) = (conn[2] != 0u) ? 45u : 60u;
            fn_01e2ea2a(h, pdu, 17u);
            fn_01e2ff84(conn);
            break;
        }
        case 20u:
            if (*(uint32_t *)(void *)(sm + 368u) != 1u) {
                uint32_t pt_w[4];
                uint8_t *pt = (uint8_t *)(void *)pt_w;
                const uint8_t *a = (conn[2] != 0u) ? (sm + 79u) : (sm + 111u);
                const uint8_t *b = (conn[2] != 0u) ? (sm + 111u) : (sm + 79u);
                rom_memcpy(pt, a + 8u, 8u);
                rom_memcpy(pt + 8u, b + 8u, 8u);
                *(uint32_t *)(void *)(conn + 12u) = 21u;
                fn_01e2fb9c(sm + 32u, pt, conn);
            }
            break;
        case 27u:
        case 47u:
            if (*(uint32_t *)(void *)(sm + 368u) != 1u) {
                uint32_t pt_w[4] = { 0u, 0u, 0u, 0u };
                uint8_t *pt = (uint8_t *)(void *)pt_w;
                rom_memcpy(pt + 8u, sm + 180u, 8u);
                *(uint32_t *)(void *)(conn + 12u) = (st == 27u) ? 28u : 48u;
                fn_01e2fb9c(sm + 448u, pt, conn);
                return;
            }
            break;
        case 29u:
        case 31u:
        case 49u:
            if (*(uint32_t *)(void *)(sm + 368u) == 0u) {
                uint32_t pt_w[4];
                uint32_t r_val = (st == 31u) ? 1u : 0u;
                fn_01e2fb76(*(uint16_t *)(void *)(sm + 176u), r_val, pt_w);
                *(uint32_t *)(void *)(conn + 12u) += 1u;
                sm = sm_get();
                fn_01e2fb9c(sm + 416u, pt_w, conn);
                return;
            }
            break;
        case 33u: {
            uint8_t kbits = sm[23];
            if ((kbits & 1u) != 0u) {
                sm[23] = (uint8_t)(kbits & ~1u);
                uint8_t pdu[17];
                pdu[0] = 6u;
                fn_01e2e9aa(sm + 157u, pdu + 1u);
                fn_01e2ea2a(h, pdu, 17u);
                fn_01e2ff84(conn);
                return;
            }
            if ((kbits & 2u) != 0u) {
                sm[23] = (uint8_t)(kbits & ~2u);
                uint8_t pdu[11];
                pdu[0] = 7u;
                fn_01e2c5c6(pdu, 1u, *(uint16_t *)(void *)(sm + 178u));
                sm = sm_get();
                fn_01e2ec28(sm + 180u, pdu + 3u);
                fn_01e2ea2a(h, pdu, 11u);
                fn_01e2ff84(conn);
                sm = sm_get();
                *(uint16_t *)(void *)(conn + 36u) = *(uint16_t *)(void *)(sm + 178u);
                *(uint16_t *)(void *)(conn + 38u) = *(uint16_t *)(void *)(sm + 180u);
                *(uint16_t *)(void *)(conn + 40u) = *(uint16_t *)(void *)(sm + 182u);
                *(uint16_t *)(void *)(conn + 42u) = *(uint16_t *)(void *)(sm + 184u);
                *(uint16_t *)(void *)(conn + 44u) = *(uint16_t *)(void *)(sm + 186u);
                return;
            }
            if ((kbits & 4u) != 0u) {
                sm[23] = (uint8_t)(kbits & ~4u);
                uint8_t pdu[17];
                pdu[0] = 8u;
                fn_01e2e9aa(sm + 464u, pdu + 1u);
                fn_01e2ea2a(h, pdu, 17u);
                fn_01e2ff84(conn);
                return;
            }
            if ((kbits & 8u) != 0u) {
                sm[23] = (uint8_t)(kbits & ~8u);
                uint8_t pdu[8];
                uint8_t tmp6[6];
                pdu[0] = 9u;
                uint32_t at = fn_01e2ec3a(h);
                if (at == 1u || at == 2u) {
                    fn_01e2ea66(h, pdu + 1u, tmp6);
                } else if (at == 0u || at == 3u) {
                    fn_01e2ec64(h, pdu + 1u, tmp6);
                }
                fn_01e2e9bc(tmp6, pdu + 2u);
                fn_01e2ea2a(h, pdu, 8u);
                fn_01e2ff84(conn);
                return;
            }
            if ((kbits & 16u) != 0u) {
                sm[23] = (uint8_t)(kbits & ~16u);
                if (sm[308] != 0u) {
                    uint32_t *csrk = (uint32_t *)(void *)(sm + 204u);
                    csrk[0] = 0xCCCCCCCCu;
                    csrk[1] = 0xCCCCCCCCu;
                    csrk[2] = 0xCCCCCCCCu;
                    csrk[3] = 0xCCCCCCCCu;
                }
                uint8_t pdu[17];
                pdu[0] = 10u;
                fn_01e2e9aa(sm + 204u, pdu + 1u);
                fn_01e2ea2a(h, pdu, 17u);
                fn_01e2ff84(conn);
                return;
            }
            if (conn[2] != 0u) {
                if (fn_01e300ec(conn[2]) != 0u) {
                    fn_01e30130(conn);
                    fn_01e30266(conn);
                    *(uint32_t *)(void *)(conn + 12u) = 35u;
                    fn_01e2ffae(h);
                } else {
                    *(uint32_t *)(void *)(conn + 12u) = 34u;
                }
            } else {
                if (sm[320] == 0u && (sm[313] & 1u) != 0u) {
                    uint32_t meta_w[6];
                    uint8_t *meta = (uint8_t *)(void *)meta_w;
                    meta[0] = sm[24];
                    meta[1] = sm[25];
                    meta[2] = 0u;
                    meta[3] = conn[21];
                    meta[4] = (uint8_t)(conn[20] >> 4);
                    meta[5] = (uint8_t)(*(uint32_t *)(void *)(conn + 32u));
                    fn_01e2c5c6(meta, 6u, *(uint16_t *)(void *)(sm + 240u));
                    sm = sm_get();
                    rom_memcpy(meta + 8u, sm + 242u, 8u);
                    fn_01e2ea66(h, meta + 16u, meta + 17u);
                    sm = sm_get();
                    uint32_t ok = fn_01e2ed04(conn[2], sm + 299u, sm[298],
                                              sm + 266u, sm + 250u, meta);
                    fn_01e2fd74(h, conn[5], conn + 6u, (ok != 0u) ? 16u : 17u);
                }
                *(uint32_t *)(void *)(conn + 12u) = 52u;
                fn_01e2ffae(h);
            }
            break;
        }
        case 42u: {
            sm[72] = 2u;
            uint8_t auth_b = (conn[2] != 0u) ? sm[312] : sm[313];
            uint8_t sc = sm[48];
            *(uint32_t *)(void *)(conn + 12u) = (sc != 0u) ? 64u : 43u;
            uint8_t kmask = (sc != 0u) ? 6u : (uint8_t)((auth_b & 1u) | 6u);
            uint8_t kd1 = (uint8_t)(sm[70] & kmask);
            uint8_t kd2 = (uint8_t)(sm[71] & kmask);
            sm[77] = kd1;
            sm[78] = kd2;
            uint32_t m = (0u - (kd2 & 1u)) & 3u;
            if ((kd1 & 2u) != 0u) {
                m |= 12u;
            }
            m |= ((uint32_t)kd1 << 2) & 16u;
            sm[25] = 0u;
            sm[23] = (uint8_t)m;
            sm[24] = (uint8_t)m;
            fn_01e2ea2a(h, sm + 72u, 7u);
            fn_01e2ff84(conn);
            sm = sm_get();
            if (sm[48] == 0u || *(uint32_t *)(void *)(sm + 28u) == 0u) {
                fn_01e3000a(conn);
            }
            return;
        }
        case 46u: {
            uint8_t ltk_le[16];
            fn_01e2e9aa(sm + 157u, ltk_le);
            *(uint32_t *)(void *)(conn + 12u) = 22u;
            fn_01e4204e(h, ltk_le);
            return;
        }
        case 51u: {
            uint8_t ltype = 0u;
            uint8_t laddr[6];
            fn_01e2ea66(h, &ltype, laddr);
            if (conn[2] != 0u) {
                sm = sm_get();
                if (sm[320] == 0u &&
                    fn_01e2eb6c(laddr, ltype, conn + 6u, conn[5], sm + 157u) == 0u) {
                    /* Absorbed fn_01e30e86 */
                    *(uint32_t *)(void *)(conn + 12u) = 35u;
                    fn_01e42006(h);
                    fn_01e2fd74(h, conn[5], conn + 6u, 2u);
                    return;
                }
            }
            sm = sm_get();
            uint8_t ltk_le[16];
            fn_01e2e9aa(sm + 157u, ltk_le);
            *(uint32_t *)(void *)(conn + 12u) = 35u;
            fn_01e4204e(h, ltk_le);
            return;
        }
        case 54u: {
            uint8_t ltk_le[16];
            fn_01e2e9aa(sm + 250u, ltk_le);
            *(uint32_t *)(void *)(conn + 12u) = 55u;
            uint32_t lo = fn_01e2eaf0(sm + 242u, 0u);
            uint32_t hi = fn_01e2eaf0(sm + 242u, 4u);
            fn_01e42018(h, hi, lo, *(uint16_t *)(void *)(sm + 240u), ltk_le);
            fn_01e2fd74(h, conn[5], conn + 6u, 1u);
            return;
        }
        case 57u:
            sm[65] = 1u;
            *(uint32_t *)(void *)(conn + 12u) = 58u;
            fn_01e2ea2a(h, sm + 65u, 7u);
            fn_01e2ff84(conn);
            break;
        case 61u: {
            uint8_t ltk_le[16];
            fn_01e2e9aa(sm + 157u, ltk_le);
            *(uint32_t *)(void *)(conn + 12u) = 22u;
            fn_01e42018(h, 0u, 0u, 0u, ltk_le);
            return;
        }
        default:
            break;
        }

        sm = sm_get();
        if (*(uint16_t *)(void *)(sm + 400u) != 0xFFFFu) {
            return;
        }
    }
}

/* sub_01e30ea4 (10_text1_tu12.S:2037) — load cached initiator LTK record */
uint32_t fn_01e30ea4(uint8_t *conn)
{
    uint8_t *sm = sm_get();
    if (sm[320] != 0u) {
        return 0u;
    }

    uint32_t rec_w[15];
    uint8_t *rec = (uint8_t *)(void *)rec_w;
    if (fn_01e2efc0(conn + 6u, conn[5], conn[2], rec) == 0u) {
        return 0u;
    }

    uint32_t ediv = fn_01e2bfc4(rec + 48u, 0u);
    sm = sm_get();
    uint8_t *dst = sm + 240u;
    *(uint16_t *)(void *)dst = (uint16_t)ediv;
    uint32_t rlo = rec_w[10];
    uint32_t rhi = rec_w[11];
    dst[2] = (uint8_t)rlo;
    dst[3] = (uint8_t)(rlo >> 8);
    dst[4] = (uint8_t)(rlo >> 16);
    dst[5] = (uint8_t)(rlo >> 24);
    dst[6] = (uint8_t)rhi;
    dst[7] = (uint8_t)(rhi >> 8);
    dst[8] = (uint8_t)(rhi >> 16);
    dst[9] = (uint8_t)(rhi >> 24);
    rom_memcpy(dst + 10u, rec + 16u, 16u);

    conn[21] = rec[50];
    uint8_t flags = rec[51];
    conn[20] = (uint8_t)((conn[20] & 15u) | (flags << 4));
    *(uint32_t *)(void *)(conn + 32u) = (uint32_t)(flags >> 4);
    return 1u;
}

/* sub_01e30f28 (10_text1_tu12.S:2099, absorbing fn_01e30f8c) — SM cmd handler */
void fn_01e30f28(const uint32_t *msg)
{
    uint32_t cmd = msg[0];
    if (cmd == 2u) {
        fn_01e30344();
        return;
    }
    if (cmd != 1u) {
        return;
    }

    uint8_t *conn = sm_conn_for_handle(*(const uint16_t *)(const void *)(msg + 1u));
    if (conn == NULL) {
        return;
    }

    uint32_t st = *(uint32_t *)(void *)(conn + 12u);
    if (conn[2] != 0u) {
        if (st == 35u || st == 0u) {
            *(uint32_t *)(void *)(conn + 12u) = 36u;
            fn_01e30344();
        }
        fn_01e30344();
        return;
    }

    if (st == 0u) {
        conn[4] = 1u;
        fn_01e30344();
        return;
    }
    if (st == 52u) {
        if (fn_01e30ea4(conn) != 0u) {
            *(uint32_t *)(void *)(conn + 12u) = 53u;
        } else {
            uint32_t res_st = *(uint32_t *)(void *)(conn + 16u);
            if (res_st == 3u) {
                /* Absorbed fn_01e30f8c */
                uint16_t ediv = 0u;
                uint8_t ltk[16];
                fn_01e2f742(*(int32_t *)(void *)(conn + 48u), &ediv, NULL, ltk,
                            NULL, NULL, NULL);
                int all_zero = 1;
                for (uint32_t i = 0u; i < 16u; i++) {
                    if (ltk[i] != 0u) {
                        all_zero = 0;
                        break;
                    }
                }
                *(uint32_t *)(void *)(conn + 12u) =
                    (all_zero && ediv == 0u) ? 56u : 53u;
            } else if (res_st == 4u) {
                *(uint32_t *)(void *)(conn + 12u) = 56u;
            } else {
                conn[4] = 1u;
            }
        }
    }
    fn_01e30344();
}

/* sub_01e30fc4 (10_text1_tu12.S:2187) — deinit SM context and key DB */
void fn_01e30fc4(void)
{
    fn_01e2f85e();
    uint8_t *sm = sm_get();
    if (sm != NULL) {
        fn_01e2f0e4(sm + 380u);
        fn_01e32b90(sm);
        *(uint8_t **)(void *)g_ram_1104 = NULL;
    }
}

/* sub_01e3104a (10_text1_tu12.S:2268) — request pairing via btstack msg 29 */
void fn_01e3104a(uint32_t handle)
{
    if (fn_01e2c00e(handle) != NULL) {
        (void)fn_01e2c338(29u, 2u, 1u, handle);
    }
}

/* sub_01e31062 (10_text1_tu12.S:2286) — SM 30s timeout callback */
void fn_01e31062(void *timer)
{
    uint8_t *conn = *(uint8_t **)(void *)((uint8_t *)timer + 16u);
    *(uint32_t *)(void *)(conn + 12u) = 2u;
    uint32_t h = *(uint16_t *)(void *)conn;
    fn_01e2ffae(h);
    fn_01e30344();
    fn_01e2fd74(h, conn[5], conn + 6u, 4u);
}
extern void tk5_fatfs_slot_arm_tail(void *timer)
    __attribute__((alias("fn_01e31062")));

/* sub_01e31084 (10_text1_tu12.S:2307, absorbing 3179c/317a6/317c0) — HCI evts */
void fn_01e31084(uint32_t pkt_type, uint32_t ch, const uint8_t *evt,
                 uint32_t size)
{
    (void)ch;
    (void)size;
    uint8_t *sm = sm_get();
    if (sm == NULL) {
        return;
    }
    if (pkt_type != 4u) {
        fn_01e30344();
        return;
    }

    uint8_t ev = evt[0];
    if (ev == 5u) {
        /* HCI_EVENT_DISCONNECTION_COMPLETE */
        uint32_t h = fn_01e2bfc4(evt, 3u);
        fn_01e2ffae(h);
        uint8_t *conn = sm_conn_for_handle(h);
        if (conn != NULL) {
            uint32_t tid = *(uint32_t *)(void *)(conn + 52u);
            if (tid != 0u) {
                fn_01e32590((uint16_t)tid);
                *(uint32_t *)(void *)(conn + 52u) = 0u;
            }
            if (conn[2] != 0u) {
                int32_t bidx = *(int32_t *)(void *)(conn + 48u);
                if (bidx != -1) {
                    fn_01e2f874(bidx);
                }
            } else if (*(uint32_t *)(void *)(conn + 12u) == 55u && evt[2] == 5u) {
                fn_01e2f874(*(int32_t *)(void *)(conn + 48u));
            }
            *(uint32_t *)(void *)(conn + 12u) = 0u;
            *(uint16_t *)(void *)conn = 0u;
        }
    } else if (ev == 8u) {
        /* HCI_EVENT_ENCRYPTION_CHANGE */
        uint32_t h = fn_01e2bfc4(evt, 3u);
        uint8_t *conn = sm_conn_for_handle(h);
        if (conn != NULL) {
            uint8_t enc = evt[5] & 15u;
            conn[20] = (uint8_t)((conn[20] & 0xF0u) | enc);
            if (enc != 0u) {
                uint32_t st = *(uint32_t *)(void *)(conn + 12u);
                if (st == 22u) {
                    if (conn[2] != 0u) {
                        *(uint32_t *)(void *)(conn + 12u) =
                            (sm[48] != 0u) ? 33u : 23u;
                    } else if (fn_01e300ec(0u) != 0u) {
                        fn_01e30130(conn);
                        *(uint32_t *)(void *)(conn + 12u) = 23u;
                    } else {
                        *(uint32_t *)(void *)(conn + 12u) = 34u;
                    }
                } else if (st == 55u) {
                    *(uint32_t *)(void *)(conn + 12u) = 52u;
                    fn_01e2ffae(*(uint16_t *)(void *)conn);
                }
            } else {
                uint8_t status = evt[2];
                if (status == 5u || status == 6u) {
                    if (sm[320] == 0u) {
                        fn_01e2f446(conn + 6u, conn[5]);
                    }
                    fn_01e2fd74(*(uint16_t *)(void *)conn, conn[5], conn + 6u,
                                5u | ((uint32_t)evt[2] << 8));
                    if (conn[2] == 0u) {
                        sm = sm_get();
                        if ((sm[315] & 48u) != 0u) {
                            int32_t bidx = *(int32_t *)(void *)(conn + 48u);
                            if (bidx != -1) {
                                fn_01e2f874(bidx);
                                *(int32_t *)(void *)(conn + 48u) = -1;
                            }
                            *(uint32_t *)(void *)(conn + 52u) = 0u;
                            conn[20] = 0u;
                            *(uint32_t *)(void *)(conn + 32u) = 0u;
                            *(uint32_t *)(void *)(conn + 16u) = 1u;
                            *(uint32_t *)(void *)(conn + 12u) = 52u;
                            fn_01e2ffae(*(uint16_t *)(void *)conn);
                            fn_01e3104a(*(uint16_t *)(void *)conn);
                        } else {
                            fn_01e2fd74(*(uint16_t *)(void *)conn, conn[5],
                                        conn + 6u, 2u);
                        }
                    }
                } else if (status == 26u &&
                           *(uint32_t *)(void *)(conn + 12u) == 55u) {
                    *(uint32_t *)(void *)(conn + 12u) = 52u;
                    uint32_t ch_h = *(uint16_t *)(void *)conn;
                    fn_01e2ffae(ch_h);
                    fn_01e2fd74(ch_h, conn[5], conn + 6u,
                                5u | ((uint32_t)evt[2] << 8));
                }
            }
        }
    } else if (ev == 14u) {
        /* HCI_EVENT_COMMAND_COMPLETE (LE_ENCRYPT 0x2017 / LE_RAND 0x2018) */
        uint32_t opcode = fn_01e2bfc4(evt, 3u);
        const uint8_t *payload = evt + 6u;
        if (opcode == 0x2018u) {
            if (*(uint32_t *)(void *)(sm + 328u) == 3u) {
                rom_memcpy(sm + 332u, payload, 6u);
                sm[332] &= 63u;
                *(uint32_t *)(void *)(sm + 328u) = 6u;
            } else {
                uint8_t *conn = *(uint8_t **)(void *)(sm + 376u);
                if (conn != NULL) {
                    uint32_t st = *(uint32_t *)(void *)(conn + 12u);
                    if (st == 5u) {
                        rom_memset(sm + 32u, 0, 16u);
                        uint32_t tk;
                        int32_t fixed = *(int32_t *)(void *)(sm + 316u);
                        if (fixed != -1) {
                            tk = (uint32_t)fixed;
                        } else {
                            uint32_t r = fn_01e2ca9c(payload, 0u) & 0xFFFFFu;
                            tk = (r > 999998u) ? (r - 999999u) : r;
                            sm_passkey_cb_t cb =
                                *(sm_passkey_cb_t *)(void *)(sm + 408u);
                            if (cb != NULL) {
                                cb(&tk, *(uint16_t *)(void *)conn);
                                sm = sm_get();
                            }
                        }
                        fn_01e2c5b6(sm + 32u, tk);
                        if (conn[2] != 0u) {
                            *(uint32_t *)(void *)(conn + 12u) = 42u;
                        } else {
                            sm = sm_get();
                            if (sm[48] != 0u) {
                                *(uint32_t *)(void *)(conn + 12u) = 63u;
                            } else {
                                *(uint32_t *)(void *)(conn + 12u) = 3u;
                                fn_01e3000a(conn);
                                sm = sm_get();
                                if (sm[21] == 0u) {
                                    *(uint32_t *)(void *)(conn + 12u) = 6u;
                                }
                            }
                        }
                    } else if (st == 7u) {
                        rom_memcpy(sm + 79u, payload, 8u);
                        *(uint32_t *)(void *)(conn + 12u) = 8u;
                    } else if (st == 9u) {
                        rom_memcpy(sm + 87u, payload, 8u);
                        *(uint32_t *)(void *)(conn + 12u) = 10u;
                    } else if (st == 24u) {
                        fn_01e2ec28(payload, sm + 180u);
                        uint8_t b = (uint8_t)((sm[187] & 0xF0u) + conn[21] - 1u);
                        sm[187] = b;
                        b = (uint8_t)((b & 0xEFu) + (conn[20] & 0xF0u));
                        sm[187] = b;
                        *(uint32_t *)(void *)(conn + 12u) = 25u;
                    } else if (st == 26u) {
                        *(uint16_t *)(void *)(sm + 176u) =
                            (uint16_t)fn_01e2f4d0(payload, 0u);
                        *(uint32_t *)(void *)(conn + 12u) = 27u;
                    }
                }
            }
        } else if (opcode == 0x2017u) {
            *(uint32_t *)(void *)(sm + 368u) = 0u;
            if (*(uint32_t *)(void *)(sm + 344u) != 0u) {
                *(uint32_t *)(void *)(sm + 344u) = 0u;
                uint8_t hash3[3];
                fn_01e2f4be(payload, hash3);
                if (rom_memcmp(sm + 352u, hash3, 3u) == 0) {
                    fn_01e2fc96(0u);
                } else {
                    *(uint32_t *)(void *)(sm + 340u) += 1u;
                }
            } else {
                uint32_t kst = *(uint32_t *)(void *)(sm + 324u);
                if (kst == 4u) {
                    fn_01e2e9aa(payload, sm + 448u);
                    *(uint32_t *)(void *)(sm + 324u) += 1u;
                } else if (kst == 2u) {
                    fn_01e2e9aa(payload, sm + 464u);
                    uint8_t b = sm[321];
                    sm[321] = (uint8_t)((b & 0xF0u) | 1u);
                    if (b >= 16u) {
                        uint8_t irk_rev[16];
                        uint8_t rpa[6];
                        fn_01e2e9aa(sm + 464u, irk_rev);
                        fn_01e3fc2e(rpa, irk_rev);
                        (void)fn_01e2c338(21u, 2u, 0u, 3u);
                        fn_01e420d2(rpa);
                        sm = sm_get();
                    }
                    *(uint32_t *)(void *)(sm + 324u) += 1u;
                } else if (*(uint32_t *)(void *)(sm + 328u) == 5u) {
                    fn_01e2f4be(payload, sm + 335u);
                    *(uint32_t *)(void *)(sm + 328u) += 1u;
                } else {
                    uint8_t *conn = *(uint8_t **)(void *)(sm + 372u);
                    if (conn != NULL) {
                        uint32_t st = *(uint32_t *)(void *)(conn + 12u);
                        switch (st) {
                        case 11u:
                        case 15u: {
                            uint8_t rev16[16];
                            uint32_t p2_w[4];
                            uint8_t *p2 = (uint8_t *)(void *)p2_w;
                            fn_01e2e9aa(payload, rev16);
                            p2_w[0] = 0u;
                            rom_memcpy(p2 + 4u, sm + 145u, 6u);
                            rom_memcpy(p2 + 10u, sm + 151u, 6u);
                            sm[49] = rev16[0];
                            for (uint32_t i = 0u; i < 15u; i++) {
                                sm[50u + i] = (uint8_t)(p2[1u + i] ^ rev16[1u + i]);
                            }
                            *(uint32_t *)(void *)(conn + 12u) = st + 1u;
                            break;
                        }
                        case 13u:
                            fn_01e2e9aa(payload, sm + 95u);
                            *(uint32_t *)(void *)(conn + 12u) = 18u;
                            break;
                        case 17u: {
                            uint8_t tmp16[16];
                            fn_01e2e9aa(payload, tmp16);
                            if (rom_memcmp(sm + 127u, tmp16, 16u) == 0) {
                                *(uint32_t *)(void *)(conn + 12u) =
                                    (conn[2] != 0u) ? 19u : 20u;
                            } else {
                                sm[20] = 4u;
                                *(uint32_t *)(void *)(conn + 12u) = 1u;
                            }
                            break;
                        }
                        case 21u:
                            fn_01e2e9aa(payload, sm + 157u);
                            if (conn[21] <= 15u) {
                                rom_memset(sm + 157u, 0, 16u - conn[21]);
                            }
                            *(uint32_t *)(void *)(conn + 12u) =
                                (conn[2] != 0u) ? 46u : 61u;
                            break;
                        case 28u: {
                            uint8_t tmp16[16];
                            fn_01e2e9aa(payload, tmp16);
                            uint16_t dm = (uint16_t)fn_01e2f4d0(tmp16, 14u);
                            *(uint16_t *)(void *)(sm + 174u) = dm;
                            *(uint16_t *)(void *)(sm + 178u) =
                                (uint16_t)(dm ^ *(uint16_t *)(void *)(sm + 176u));
                            *(uint32_t *)(void *)(conn + 12u) = 29u;
                            break;
                        }
                        case 30u:
                            fn_01e2e9aa(payload, sm + 157u);
                            *(uint32_t *)(void *)(conn + 12u) = 31u;
                            break;
                        case 32u:
                            fn_01e2e9aa(payload, sm + 204u);
                            if (sm[23] != 0u) {
                                *(uint32_t *)(void *)(conn + 12u) = 33u;
                            } else if (conn[2] != 0u) {
                                /* Absorbed fn_01e3179c */
                                *(uint32_t *)(void *)(conn + 12u) = 34u;
                            } else if (sm[48] != 0u && (sm[25] & 8u) != 0u) {
                                /* Absorbed fn_01e317a6 + fn_01e317c0 */
                                *(uint32_t *)(void *)(conn + 12u) = 94u;
                            } else {
                                *(uint32_t *)(void *)(conn + 12u) = 52u;
                                fn_01e2ffae(*(uint16_t *)(void *)conn);
                            }
                            break;
                        case 48u: {
                            uint8_t tmp16[16];
                            fn_01e2e9aa(payload, tmp16);
                            uint16_t dm = (uint16_t)fn_01e2f4d0(tmp16, 14u);
                            *(uint16_t *)(void *)(sm + 174u) = dm;
                            *(uint16_t *)(void *)(sm + 176u) =
                                (uint16_t)(dm ^ *(uint16_t *)(void *)(sm + 178u));
                            *(uint32_t *)(void *)(conn + 12u) = 49u;
                            break;
                        }
                        case 50u:
                            fn_01e2e9aa(payload, sm + 157u);
                            if (conn[21] <= 15u) {
                                rom_memset(sm + 157u, 0, 16u - conn[21]);
                            }
                            *(uint32_t *)(void *)(conn + 12u) = 51u;
                            break;
                        default:
                            break;
                        }
                    }
                }
            }
        }
    } else if (ev == 48u) {
        /* HCI_EVENT_ENCRYPTION_KEY_REFRESH_COMPLETE */
        uint32_t h = fn_01e2bfc4(evt, 3u);
        uint8_t *conn = sm_conn_for_handle(h);
        if (conn != NULL) {
            uint32_t st = *(uint32_t *)(void *)(conn + 12u);
            if (st == 22u) {
                *(uint32_t *)(void *)(conn + 12u) = (conn[2] != 0u) ? 23u : 34u;
            } else if (st == 55u) {
                *(uint32_t *)(void *)(conn + 12u) = 52u;
                fn_01e2ffae(*(uint16_t *)(void *)conn);
            }
        }
    } else if (ev == 62u) {
        /* HCI_EVENT_LE_META */
        uint8_t sub = evt[2];
        if (sub == 1u) {
            if (evt[3] != 0u) {
                return;
            }
            uint32_t h = fn_01e2bfc4(evt, 4u);
            uint8_t *conn = sm_conn_for_handle(h);
            if (conn != NULL) {
                *(uint16_t *)(void *)conn = (uint16_t)h;
                conn[2] = evt[6];
                conn[5] = evt[7];
                fn_01e2e9bc(evt + 8u, conn + 6u);
                *(uint32_t *)(void *)(conn + 52u) = 0u;
                conn[20] = 0u;
                *(uint32_t *)(void *)(conn + 32u) = 0u;
                *(int32_t *)(void *)(conn + 48u) = -1;
                *(uint32_t *)(void *)(conn + 16u) = 1u;
                if (conn[2] != 0u) {
                    if (*(uint32_t *)(void *)(conn + 12u) == 0u) {
                        sm = sm_get();
                        uint16_t cfg = *(uint16_t *)(void *)(sm + 314u);
                        *(uint32_t *)(void *)(conn + 12u) =
                            ((cfg & 0x0F00u) != 0u) ? 36u : 35u;
                    }
                } else {
                    uint32_t has_key = fn_01e30ea4(conn);
                    sm = sm_get();
                    int16_t cfg = *(int16_t *)(void *)(sm + 314u);
                    if (has_key != 0u) {
                        if (cfg < 0) {
                            uint16_t dly = *(uint16_t *)(void *)(sm + 412u);
                            if (dly != 0u) {
                                *(uint32_t *)(void *)(conn + 12u) = 52u;
                                *(uint32_t *)(void *)(conn + 52u) =
                                    fn_01e32592(*(uint16_t *)(void *)conn,
                                                fn_01e31b28, dly);
                            } else {
                                *(uint32_t *)(void *)(conn + 12u) = 53u;
                            }
                        } else {
                            *(uint32_t *)(void *)(conn + 12u) = 52u;
                        }
                    } else {
                        *(uint32_t *)(void *)(conn + 12u) =
                            52u + (((uint32_t)(uint16_t)cfg & 16384u) >> 12);
                    }
                }
            }
        } else if (sub == 5u) {
            uint32_t h = fn_01e2bfc4(evt, 3u);
            uint8_t *conn = sm_conn_for_handle(h);
            if (conn != NULL) {
                uint32_t st = *(uint32_t *)(void *)(conn + 12u);
                if (st == 93u) {
                    *(uint32_t *)(void *)(conn + 12u) = 46u;
                } else if (st == 45u) {
                    *(uint32_t *)(void *)(conn + 12u) = 20u;
                } else {
                    fn_01e2ec28(evt + 5u, conn + 38u);
                    uint16_t ediv = (uint16_t)fn_01e2bfc4(evt, 13u);
                    *(uint16_t *)(void *)(conn + 36u) = ediv;
                    int all_zero = (ediv == 0u);
                    if (all_zero) {
                        for (uint32_t i = 0u; i < 8u; i++) {
                            if (conn[38u + i] != 0u) {
                                all_zero = 0;
                                break;
                            }
                        }
                    }
                    if (all_zero) {
                        *(uint32_t *)(void *)(conn + 12u) = 39u;
                    } else {
                        fn_01e2fd74(*(uint16_t *)(void *)conn, conn[5],
                                    conn + 6u, 1u);
                        *(uint32_t *)(void *)(conn + 12u) = 37u;
                    }
                }
            }
        }
    }

    fn_01e30344();
}

/* sub_01e317c6 (10_text1_tu12.S:3029, absorbing fn_01e31ae8) — SMP PDU handler */
void fn_01e317c6(uint32_t pkt_type, uint32_t handle, const uint8_t *pkt,
                 uint32_t size)
{
    if (pkt_type == 4u) {
        if (pkt[0] == 120u) {
            fn_01e30344();
        }
        return;
    }
    if (pkt_type != 9u || size == 0u) {
        return;
    }

    uint8_t cmd = pkt[0];
    if (cmd > 14u || emb_01e2f8ec[cmd] != size) {
        return;
    }

    uint8_t *conn = sm_conn_for_handle(handle);
    if (conn == NULL) {
        return;
    }

    if (cmd == 14u) {
        uint8_t ev[5];
        ev[0] = 221u;
        ev[1] = 3u;
        fn_01e2c5c6(ev, 2u, handle);
        ev[4] = pkt[1];
        fn_01e2fbce(ev, 5u);
        return;
    }

    if (cmd == 5u) {
        *(uint32_t *)(void *)(conn + 12u) = (conn[2] != 0u) ? 35u : 52u;
        uint32_t h = *(uint16_t *)(void *)conn;
        fn_01e2ffae(h);
        fn_01e2fd74(h, conn[5], conn + 6u,
                    0x10003u | ((uint32_t)pkt[1] << 8));
        return;
    }

    uint8_t *sm = sm_get();
    uint32_t st = *(uint32_t *)(void *)(conn + 12u);

    if (st == 2u) {
        return;
    }

    switch (st) {
    case 34u:
        switch (cmd) {
        case 6u:
            sm[25] |= 1u;
            fn_01e2e9aa(pkt + 1u, sm + 250u);
            break;
        case 7u:
            sm[25] |= 2u;
            *(uint16_t *)(void *)(sm + 240u) = (uint16_t)fn_01e2bfc4(pkt, 1u);
            fn_01e2ec28(pkt + 3u, sm + 242u);
            break;
        case 8u:
            sm[25] |= 4u;
            fn_01e2e9aa(pkt + 1u, sm + 266u);
            break;
        case 9u:
            sm[25] |= 8u;
            sm[298] = pkt[1];
            fn_01e2e9bc(pkt + 2u, sm + 299u);
            break;
        case 10u:
            sm[25] |= 16u;
            fn_01e2e9aa(pkt + 1u, sm + 282u);
            break;
        default:
            break;
        }
        if (fn_01e300ec(conn[2]) != 0u) {
            fn_01e30130(conn);
            sm = sm_get();
            if (conn[2] != 0u) {
                if (sm[48] != 0u && (sm[25] & 8u) != 0u) {
                    *(uint32_t *)(void *)(conn + 12u) = 94u;
                } else {
                    fn_01e30266(conn);
                    *(uint32_t *)(void *)(conn + 12u) = 35u;
                    fn_01e2ffae(*(uint16_t *)(void *)conn);
                }
            } else {
                *(uint32_t *)(void *)(conn + 12u) = (sm[48] != 0u) ? 33u : 23u;
            }
        }
        break;
    case 35u:
    case 36u:
    case 40u:
        if (cmd != 1u) {
            sm[20] = 8u;
            *(uint32_t *)(void *)(conn + 12u) = 1u;
        } else if (conn[2] != 0u && sm[320] == 0u &&
                   fn_01e2f4dc(conn + 6u, conn[5]) == 0u) {
            sm = sm_get();
            sm[20] = 8u;
            *(uint32_t *)(void *)(conn + 12u) = 1u;
            uint32_t ch_h = *(uint16_t *)(void *)conn;
            uint8_t *c2 = sm_conn_for_handle(ch_h);
            if (c2 != NULL) {
                uint32_t tid = *(uint32_t *)(void *)(c2 + 52u);
                if (tid != 0u) {
                    fn_01e32590((uint16_t)tid);
                    *(uint32_t *)(void *)(c2 + 52u) = 0u;
                }
                c2[46] = 3u;
                *(uint32_t *)(void *)(c2 + 52u) =
                    fn_01e32592(ch_h, fn_01e31aec, 300u);
            }
        } else {
            rom_memcpy(conn + 22u, pkt, 7u);
            *(uint32_t *)(void *)(conn + 12u) = 41u;
        }
        break;
    case 43u:
        if (cmd != 3u) {
            sm[20] = 8u;
            *(uint32_t *)(void *)(conn + 12u) = 1u;
        } else {
            fn_01e2e9aa(pkt + 1u, sm + 127u);
            if (*(uint32_t *)(void *)(sm + 28u) == 2u) {
                fn_01e2fc0a(211u, *(uint16_t *)(void *)conn, conn[5],
                            conn + 6u);
                sm = sm_get();
            }
            if (sm[21] == 1u) {
                *(uint32_t *)(void *)(conn + 12u) = 3u;
            } else if (sm[21] == 4u) {
                sm[20] = 1u;
                *(uint32_t *)(void *)(conn + 12u) = 1u;
            } else {
                *(uint32_t *)(void *)(conn + 12u) = 6u;
            }
        }
        break;
    case 44u:
    case 60u:
        if (cmd != 4u) {
            sm[20] = 8u;
            *(uint32_t *)(void *)(conn + 12u) = 1u;
        } else {
            fn_01e2e9aa(pkt + 1u, sm + 111u);
            *(uint32_t *)(void *)(conn + 12u) = 14u;
        }
        break;
    case 52u:
        if (cmd != 11u || conn[2] != 0u) {
            sm[20] = 8u;
            *(uint32_t *)(void *)(conn + 12u) = 1u;
        } else {
            if (sm[320] == 0u) {
                uint32_t tmp_rec[15];
                if (fn_01e2efc0(conn + 6u, conn[5], 0u, tmp_rec) != 0u) {
                    break;
                }
            }
            uint32_t res_st = *(uint32_t *)(void *)(conn + 16u);
            if (res_st == 3u) {
                uint8_t ltk[16];
                fn_01e2f742(*(int32_t *)(void *)(conn + 48u), NULL, NULL, ltk,
                            NULL, NULL, NULL);
                uint32_t next_st = 56u;
                for (uint32_t i = 0u; i < 16u; i++) {
                    if (ltk[i] != 0u) {
                        /* Absorbed fn_01e31ae8 */
                        next_st = 53u;
                        break;
                    }
                }
                *(uint32_t *)(void *)(conn + 12u) = next_st;
            } else if (res_st == 4u) {
                *(uint32_t *)(void *)(conn + 12u) = 56u;
            } else {
                conn[3] = 1u;
            }
        }
        break;
    case 58u:
        if (cmd == 11u) {
            break;
        }
        if (cmd != 2u) {
            sm[20] = 8u;
            *(uint32_t *)(void *)(conn + 12u) = 1u;
        } else {
            rom_memcpy(sm + 72u, pkt, 7u);
            uint32_t err = fn_01e2fe70(conn);
            sm = sm_get();
            if (err != 0u) {
                sm[20] = (uint8_t)err;
                *(uint32_t *)(void *)(conn + 12u) = 1u;
            } else if (*(uint32_t *)(void *)(sm + 28u) == 1u) {
                *(uint32_t *)(void *)(conn + 12u) = 4u;
            } else {
                *(uint32_t *)(void *)(conn + 12u) = 3u;
                fn_01e3000a(conn);
                sm = sm_get();
                if (sm[21] == 0u) {
                    *(uint32_t *)(void *)(conn + 12u) = 6u;
                }
            }
        }
        break;
    case 59u:
        if (cmd != 3u) {
            sm[20] = 8u;
            *(uint32_t *)(void *)(conn + 12u) = 1u;
        } else {
            fn_01e2e9aa(pkt + 1u, sm + 127u);
            *(uint32_t *)(void *)(conn + 12u) = 19u;
        }
        break;
    default:
        break;
    }

    fn_01e30344();
}

/* sub_01e31aec (10_text1_tu12.S:3405) — SM pairing reject disconnect timer */
void fn_01e31aec(uint32_t handle)
{
    uint32_t h = (uint16_t)handle;
    fn_01e2ffae(h);
    uint8_t *conn = sm_conn_for_handle(h);
    if (conn != NULL) {
        fn_01e41d70(h, 19u);
        fn_01e2fd74(h, conn[5], conn + 6u, 15u | ((uint32_t)conn[46] << 8));
    }
}

/* sub_01e31b28 (10_text1_tu12.S:3436) — delayed initiator security request */
void fn_01e31b28(uint32_t handle)
{
    fn_01e3104a((uint16_t)handle);
}

/* Inert mid-entry stubs suppressing absorbed shared-frame gates in 10_text1_tu12.S
 * (verified 0 external callers across asm/src/include/linker). */
void fn_01e2ff64(void) {}
void fn_01e3025e(void) {}
void fn_01e3058a(void) {}
void fn_01e30e86(void) {}
void fn_01e30f8c(void) {}
void fn_01e3179c(void) {}
void fn_01e317a6(void) {}
void fn_01e317c0(void) {}
void fn_01e31ae8(void) {}

#else
typedef int tk5_ble_sm_host_stub_t;
#endif /* !TK5_HOST_TEST */
