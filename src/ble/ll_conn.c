/* TK5 JieLi BLE Link Layer Connection / Control-PDU Handlers & Scheduler
 * (Slice 6 of asm/reloc/30_text2_tu01.S).
 *
 * Dissolves all 22 remaining gates in 0x01e40b80..0x01e41666 (927 insns):
 *   fn_01e40b80, fn_01e40bb4, fn_01e40bbc, fn_01e40be6,
 *   fn_01e40c0a (+ alias tk5_algo_tag5_dispatch_helper),
 *   fn_01e40c14, fn_01e40c1a, fn_01e40cda,
 *   fn_01e40d1c (+ absorbed fn_01e40d92, fn_01e40dce),
 *   fn_01e40dd6, fn_01e40df8, fn_01e40e16, fn_01e410b0, fn_01e410c4,
 *   fn_01e41108,
 *   fn_01e41140 (+ absorbed fn_01e4164e),
 *   fn_01e41656, fn_01e4165e, fn_01e41666.
 * (fn_01e40dd4 and fn_01e410ba already live in src/power/fuel_lut.c.)
 */

#include <stddef.h>
#include <stdint.h>

#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

#define LL_CSYNC() __asm__ volatile("csync" ::: "memory")

/* Embedded rodata tables remaining in asm/reloc/30_text2_tu01.S */
extern const uint16_t emb_01e3f970[]; /* 8x u16 SCA ppm table */
extern const uint8_t  emb_01e3f9a4[]; /* LL_CONNECTION_UPDATE_REQ descriptor */

/* Rodata format strings (asm/reloc/20_rodata.S) */
extern const char ro_01e378e2[]; /* "Hc08c02" */
extern const char ro_01e378fb[]; /* "1H2" */
extern const char ro_01e37901[]; /* version ind fmt */
extern const char ro_01e37905[]; /* "1HH" */
extern const char ro_01e3790e[]; /* vendor resp fmt */
extern const char ro_01e3790f[]; /* "11" */
extern const char ro_01e37912[]; /* "c08c04" */
extern const char ro_01e37923[]; /* "c08" */
extern const char ro_01e37959[]; /* vendor evt fmt */
extern const char ro_01e37ff3[]; /* unknown/reject fmt */

/* External C / asm callees */
extern void     fn_02005860(void);
extern void     fn_02005864(void);
extern void     fn_0200587e(void);
extern void     fn_01e034fa(void *buf);
extern void     fn_01e03574(void *pkt);
extern void     fn_01e035a6(void *node);
extern uint32_t fn_01e157ac(const void *buf, uint32_t off);
extern void     fn_01e157e4(void *q);
extern void     fn_01e1584c(void *dst, uint32_t len);
extern void     fn_01e158ac(void *arg, uint32_t flag);
extern void     fn_01e32622(uint32_t tid, uint32_t ms);
extern void     fn_01e32948(uint32_t tid);
extern void     fn_01e3ab52(void);
extern uint32_t fn_01e3c8ec(void);
extern void     fn_01e3c904(uint32_t val);
extern void     fn_01e3c916(void);
extern uint32_t fn_01e3c94e(void);
extern void     fn_01e3cb0a(uint32_t type, uint32_t argc, ...);
extern void     fn_01e3cbc6(uint32_t ev, const char *fmt, ...);
extern void     fn_01e3daea(void *bb, uint32_t cmd, ...);
extern void     fn_01e3e712(void *bb, void (*cb)(void *, void *));
extern void     fn_01e3e840(void *bb);
extern void     fn_01e3fa3c(void *conn);
extern void     fn_01e3fa52(void *conn);
extern void     fn_01e3fb4e(void *conn);
extern uint32_t fn_01e3fd84(void *conn);
extern void     fn_01e3fd92(void *conn, uint32_t opcode, const char *fmt, ...);
extern void     fn_01e3fe10(void *conn, void (*cb)(void *), uint32_t opcode,
                            const char *fmt, ...);
extern uint32_t fn_01e3fe5e(uint32_t code, const char *fmt, ...);
extern void     fn_01e3fef8(void *conn, uint32_t a1, uint32_t a2);
extern void     fn_01e3ff48(void *conn, void (*cb)(void *), uint32_t instant);
extern void     fn_01e3ff80(void *conn, void (*cb)(void *), uint32_t instant);
extern void     fn_01e4009e(void *conn, uint32_t reason);
extern void     fn_01e400da(void *conn, uint32_t a1, uint32_t a2);
extern void     fn_01e40240(uint32_t ev, void *conn, void *pkt);
extern void     fn_01e402d8(void *conn, void *pkt);
extern void     fn_01e404dc(void *conn, const void *desc);
extern void     fn_01e40b34(void *conn, uint32_t mode);
extern void     fn_01e40b48(void *conn);
extern void     fn_01e416ce(void *ctx, void *pkt);
extern void     fn_01e419ce(void *conn, void *pkt);

typedef struct ll_dlist {
    struct ll_dlist *next; /* +0 */
    struct ll_dlist *prev; /* +4 */
    void (*cb)(void *);    /* +8 */
    uint32_t arg;          /* +12 */
} ll_dlist_t;

static inline void ll_unlink_self(ll_dlist_t *n)
{
    n->next->prev = n->prev;
    n->prev->next = n->next;
    n->next = n;
    n->prev = n;
}

/* Forward declarations within this TU */
void fn_01e40c14(void *conn);
void fn_01e41108(uint8_t *params);
void fn_01e41140(void *conn_v, void *pkt_v);
void fn_01e41656(void *conn);
void fn_01e4165e(void *conn);
void fn_01e41666(void *conn);

/* sub_01e40b80 (30_text2_tu01.S:7333) — apply LL connection parameter update */
void fn_01e40b80(void *conn_v)
{
    uint8_t *conn = (uint8_t *)conn_v;
    fn_01e3daea(*(void **)(void *)conn, 7u, conn + 20u);
    fn_01e3daea(*(void **)(void *)conn, 18u, 0u);
    fn_01e40b34(conn, 0u);
    fn_01e40b48(conn);
    uint32_t tid = *(uint32_t *)(void *)(conn + 256u);
    if (tid != 0u) {
        uint32_t sup = *(uint16_t *)(void *)(conn + 34u);
        fn_01e32622(tid & 0xFFFFu, sup * 10u);
    }
}

/* sub_01e40bb4 (30_text2_tu01.S:7362) — LL conn update complete wrapper */
void fn_01e40bb4(void *conn)
{
    fn_01e3fef8(conn, 0u, 0u);
}

/* sub_01e40bbc (30_text2_tu01.S:7372) — apply LL channel map update */
void fn_01e40bbc(void *conn_v)
{
    uint8_t *conn = (uint8_t *)conn_v;
    fn_01e3daea(*(void **)(void *)conn, 8u, conn + 36u);
    if (conn[61] != 1u) {
        fn_01e40b34(conn, 1u);
        fn_01e3daea(*(void **)(void *)conn, 18u, 0u);
    }
}

/* sub_01e40be6 (30_text2_tu01.S:7396) — update BB RX window for role */
void fn_01e40be6(void *conn_v)
{
    uint8_t *conn = (uint8_t *)conn_v;
    if (conn[61] == 1u) {
        uint32_t win = ((uint32_t)*(uint16_t *)(void *)(conn + 42u) << 1) + 50u;
        fn_01e3daea(*(void **)(void *)conn, 5u, 50u, win);
    } else {
        fn_01e3daea(*(void **)(void *)conn, 5u, 30u, 0u);
    }
}

/* tk5_algo_tag5_dispatch_helper / sub_01e40c0a (30_text2_tu01.S:7419) */
void fn_01e40c0a(void *conn_v)
{
    uint8_t *conn = (uint8_t *)conn_v;
    fn_01e3daea(*(void **)(void *)conn, 11u, 1u);
}
extern void tk5_algo_tag5_dispatch_helper(void *conn_v)
    __attribute__((alias("fn_01e40c0a")));

/* sub_01e40c14 (30_text2_tu01.S:7432) — disconnect with reason 0x3E */
void fn_01e40c14(void *conn)
{
    fn_01e4009e(conn, 62u);
}

/* sub_01e40c1a (30_text2_tu01.S:7441) — BB RX event callback (emb_01e3f980[0]) */
void fn_01e40c1a(void *conn_v, void *pkt_v)
{
    uint8_t *conn = (uint8_t *)conn_v;
    uint8_t *pkt = (uint8_t *)pkt_v;

    if (conn[60] == 6u) {
        conn[60] = 7u;
        fn_02005860();
        ll_dlist_t *head = (ll_dlist_t *)(void *)(conn + 244u);
        ll_dlist_t *cur = head->next;
        while (cur != head) {
            ll_dlist_t *nxt = cur->next;
            if (cur->cb == fn_01e40c14 && cur->arg == 6u) {
                ll_unlink_self(cur);
                fn_01e035a6(cur);
            }
            cur = nxt;
        }
        fn_02005864();
        fn_01e40b48(conn);
    }

    uint32_t tid = *(uint32_t *)(void *)(conn + 256u);
    if (tid != 0u) {
        fn_01e32948(tid & 0xFFFFu);
    }

    fn_02005860();
    ll_dlist_t *cb_head = (ll_dlist_t *)(void *)(conn + 228u);
    ll_dlist_t *cur = cb_head->next;
    while (cur != cb_head) {
        ll_dlist_t *nxt = cur->next;
        ll_unlink_self(cur);
        cur->cb(conn);
        fn_01e035a6(cur);
        cur = nxt;
    }
    fn_02005864();

    uint16_t hdr8 = *(uint16_t *)(void *)(pkt + 8u);
    if ((hdr8 & 2048u) == 0u) {
        conn[312] = pkt[12];
        hdr8 = *(uint16_t *)(void *)(pkt + 8u);
    }
    if ((hdr8 & 48u) != 16u || pkt[10] != 0u) {
        fn_01e157e4(g_ram_4f30);
    }
}

/* sub_01e40cda (30_text2_tu01.S:7524) — BB TX ack callback (emb_01e3f980[2]) */
void fn_01e40cda(void *conn_v, void *pkt_v)
{
    uint8_t *conn = (uint8_t *)conn_v;
    uint8_t *pkt = (uint8_t *)pkt_v;
    uint32_t llid = ((uint32_t)*(uint16_t *)(void *)(pkt + 16u) >> 4) & 3u;
    uint32_t *cnts = (uint32_t *)(void *)(conn + 172u);

    if (llid == 1u || llid == 2u) {
        fn_02005860();
        LL_CSYNC();
        cnts[0] += 1u;
        fn_02005864();
    } else if (llid == 3u) {
        fn_02005860();
        LL_CSYNC();
        cnts[1] += 1u;
        fn_02005864();
    }
    fn_01e157e4(g_ram_4f30);
}

/* sub_01e40d1c (30_text2_tu01.S:7556, absorbing fn_01e40d92 & fn_01e40dce) */
void fn_01e40d1c(void *conn_v, uint32_t ev_type, uint32_t event_cnt)
{
    uint8_t *conn = (uint8_t *)conn_v;
    if (ev_type != 0u) {
        return;
    }
    if (conn == NULL) {
        fn_0200587e();
    }

    fn_02005860();
    *(uint16_t *)(void *)(conn + 64u) = (uint16_t)event_cnt;
    ll_dlist_t *head = (ll_dlist_t *)(void *)(conn + 236u);
    ll_dlist_t *cur = head->next;
    while (cur != head) {
        ll_dlist_t *nxt = cur->next;
        uint32_t diff = ((cur->arg - event_cnt) & 0xFFFFu) - 1u;
        if (diff > 32765u) {
            ll_unlink_self(cur);
            cur->cb(conn);
            fn_01e035a6(cur);
        }
        cur = nxt;
    }
    fn_02005864();

    uint8_t *flags = conn + 316u;
    if ((flags[0] & 15u) != 0u) {
        flags[0] = (uint8_t)((flags[0] & 15u) | 16u);
        fn_01e157e4(g_ram_4f30);
        return;
    }

    /* Absorbed fn_01e40d92 + fn_01e40dce */
    fn_02005860();
    ll_dlist_t *head2 = (ll_dlist_t *)(void *)(conn + 244u);
    for (ll_dlist_t *p = head2->next; p != head2; p = p->next) {
        uint32_t diff = ((p->arg - event_cnt) & 0xFFFFu) - 1u;
        if (diff > 32765u) {
            fn_02005864();
            fn_01e157e4(g_ram_4f30);
            return;
        }
    }
    fn_02005864();

    if (flags[1] == 1u &&
        ((*(uint16_t *)(void *)(conn + 116u) & 0x8003u) == 0u)) {
        fn_01e157e4(g_ram_4f30);
    }
}

/* sub_01e40dd6 (30_text2_tu01.S:7659) — supervision timeout callback */
void fn_01e40dd6(void *conn_v)
{
    uint8_t *conn = (uint8_t *)conn_v;
    if (conn == NULL) {
        return;
    }
    fn_01e3fa52(conn);
    uint32_t reason = (((conn[60] | 1u) & 0xFFu) == 7u) ? 8u : 62u;
    fn_01e4009e(conn, reason);
}

/* sub_01e40df8 (30_text2_tu01.S:7681) — LL response timeout callback */
void fn_01e40df8(void *conn_v)
{
    uint8_t *conn = (uint8_t *)conn_v;
    if (conn == NULL) {
        return;
    }
    fn_01e3fa3c(conn);
    fn_01e400da(conn, 0u, 4u);
    fn_01e4009e(conn, 34u);
}

/* sub_01e40e16 (30_text2_tu01.S:7701) — LL event & connection scheduler pump */
void fn_01e40e16(void *arg)
{
    uint8_t *ll = g_ram_4f28;
    ll_dlist_t *ev_head = *(ll_dlist_t **)(void *)(ll + 4u);

    fn_02005860();
    uint8_t *ev_node = NULL;
    for (ll_dlist_t *p = ev_head->next; p != ev_head; p = p->next) {
        if (((uint8_t *)(void *)p)[14] == 0u) {
            ev_node = (uint8_t *)(void *)p;
            ev_node[14] = 1u;
            break;
        }
    }
    fn_02005864();

    if (ev_node != NULL) {
        typedef void (*h4_tx_fn_t)(uint32_t, void *, uint32_t);
        uint8_t *h4 = *(uint8_t **)(void *)g_ram_4e70;
        h4_tx_fn_t tx = *(h4_tx_fn_t *)(void *)(h4 + 24u);
        uint32_t plen = (uint32_t)ev_node[17] + 2u;
        tx(4u, ev_node + 16u, plen);
        fn_01e034fa(ev_node + 16u);
    }

    uint32_t all_idle = 1u;
    uint8_t *adv_wrap = *(uint8_t **)(void *)g_ram_160c;
    if (adv_wrap != NULL) {
        uint8_t *adv_slot = *(uint8_t **)(void *)(adv_wrap + 4u);
        if (adv_slot != NULL) {
            uint8_t *adv_bb = *(uint8_t **)(void *)adv_slot;
            if (adv_bb != NULL) {
                fn_01e3e712(*(void **)(void *)adv_bb, fn_01e416ce);
                uint32_t adv_idle = 0u;
                fn_01e3daea(adv_bb, 19u, &adv_idle);
                all_idle = adv_idle;
            }
        }
    }
    all_idle &= 1u;

    ll_dlist_t *conn_head = (ll_dlist_t *)(void *)(ll + 116u);
    ll_dlist_t *node = conn_head->next;
    while (node != conn_head) {
        ll_dlist_t *next_node = node->next;
        uint8_t *n8 = (uint8_t *)(void *)node;
        uint8_t *conn = n8 - 52u;

        LL_CSYNC();
        uint32_t *tx_acl_cnt = (uint32_t *)(void *)(n8 + 120u);
        if (*tx_acl_cnt != 0u) {
            ll_dlist_t *acl_head = (ll_dlist_t *)(void *)(n8 + 128u);
            uint32_t completed = 0u;
            int broke_empty = 0;
            while (*tx_acl_cnt != 0u) {
                if (acl_head->next == acl_head) {
                    broke_empty = 1;
                    break;
                }
                fn_02005860();
                LL_CSYNC();
                *tx_acl_cnt -= 1u;
                fn_02005864();

                ll_dlist_t *acl = acl_head->next;
                uint32_t done = 0u;
                if (acl != acl_head) {
                    uint8_t *a8 = (uint8_t *)(void *)acl;
                    a8[8] = (uint8_t)(a8[8] - 1u);
                    if (a8[8] == 0u) {
                        ll_unlink_self(acl);
                        fn_01e035a6(acl);
                        done = 1u;
                    }
                }
                LL_CSYNC();
                completed += done;
            }
            if (!broke_empty && (completed & 0xFFu) != 0u) {
                uint32_t handle = *(uint16_t *)(void *)(conn + 168u);
                fn_01e3cbc6(19u, ro_01e378fb, 1u, handle, completed & 0xFFu);
            }
            if (broke_empty) {
                goto drain_rx;
            }
        }

        LL_CSYNC();
        uint32_t *tx_ctrl_cnt = (uint32_t *)(void *)(n8 + 124u);
        while (*tx_ctrl_cnt != 0u) {
            fn_02005860();
            LL_CSYNC();
            *tx_ctrl_cnt -= 1u;
            fn_02005864();
            fn_01e40240(32768u, conn, NULL);
            fn_01e402d8(conn, NULL);
            LL_CSYNC();
        }

    drain_rx:
        {
            void *bb = *(void **)(void *)conn;
            void (*rx_cb)(void *, void *) =
                (conn[61] == 1u) ? fn_01e41140 : fn_01e419ce;
            fn_01e3e712(*(void **)(void *)bb, rx_cb);
        }

        uint32_t ev_cnt = *(uint16_t *)(void *)(conn + 64u);
        fn_02005860();
        ll_dlist_t *inst_head = (ll_dlist_t *)(void *)(conn + 244u);
        ll_dlist_t *cur = inst_head->next;
        while (cur != inst_head) {
            ll_dlist_t *nxt = cur->next;
            uint32_t diff = ((cur->arg - ev_cnt) & 0xFFFFu) - 1u;
            if (diff > 32765u) {
                ll_unlink_self(cur);
                cur->cb(conn);
                fn_01e035a6(cur);
            }
            cur = nxt;
        }
        fn_02005864();

        if (conn[60] == 8u) {
            fn_01e3fb4e(conn);
            fn_01e3cbc6(254u, ro_01e3790f, 0u, 0u);
            node = next_node;
            continue;
        }

        if (conn[317] == 1u &&
            ((*(uint16_t *)(void *)(conn + 116u) & 0x8003u) == 0u) &&
            fn_01e3fd84(conn) != 0u) {
            uint16_t h168 = *(uint16_t *)(void *)(conn + 168u);
            uint16_t itv  = *(uint16_t *)(void *)(conn + 30u);
            uint16_t lat  = *(uint16_t *)(void *)(conn + 32u);
            uint16_t sup  = *(uint16_t *)(void *)(conn + 34u);
            g_ram_1665[0] = (uint8_t)h168;
            g_ram_1665[1] = (uint8_t)(h168 >> 8);
            g_ram_1665[2] = (uint8_t)itv;
            g_ram_1665[3] = (uint8_t)(itv >> 8);
            g_ram_1665[4] = (uint8_t)itv;
            g_ram_1665[5] = (uint8_t)(itv >> 8);
            g_ram_1665[6] = (uint8_t)lat;
            g_ram_1665[7] = (uint8_t)(lat >> 8);
            g_ram_1665[8] = (uint8_t)sup;
            g_ram_1665[9] = (uint8_t)(sup >> 8);
            conn[317] = 2u;
            fn_01e404dc(conn, emb_01e3f9a4);
        }

        uint32_t conn_idle = 0u;
        fn_01e3daea(*(void **)(void *)conn, 19u, &conn_idle);
        if (conn[316] >= 16u && (conn[316] & 15u) != 0u) {
            conn[316] &= 15u;
            (void)fn_01e3fe5e(240u, ro_01e37905, 0u,
                              *(uint16_t *)(void *)(conn + 168u),
                              *(uint16_t *)(void *)(conn + 64u));
        }

        all_idle &= conn_idle;
        node = next_node;
    }

    if (all_idle != 0u) {
        ll_dlist_t *q = *(ll_dlist_t **)(void *)(g_ram_4f28 + 4u);
        fn_02005860();
        int empty = (q->next == q);
        fn_02005864();
        if (empty) {
            fn_01e158ac(arg, 0u);
        }
    }
}

/* sub_01e410b0 (30_text2_tu01.S:7958) — enable BB ioctl 18 */
void fn_01e410b0(void *conn_v)
{
    uint8_t *conn = (uint8_t *)conn_v;
    fn_01e3daea(*(void **)(void *)conn, 18u, 1u);
}

/* sub_01e410c4 (30_text2_tu01.S:7979) — forward RX ACL packet to H4 host */
void fn_01e410c4(void *conn_v, void *pkt_v)
{
    uint8_t *conn = (uint8_t *)conn_v;
    uint8_t *pkt = (uint8_t *)pkt_v;
    uint32_t len = pkt[10];
    if (len == 0u) {
        return;
    }

    pkt[16] = conn[168];
    uint32_t llid = ((uint32_t)*(uint16_t *)(void *)(pkt + 8u) >> 4) & 3u;
    if (llid == 1u) {
        pkt[17] = (uint8_t)(conn[169] | 16u);
    } else if (llid == 2u) {
        pkt[17] = (uint8_t)(conn[169] | 32u);
    }
    pkt[18] = (uint8_t)len;
    pkt[19] = 0u;

    typedef void (*h4_tx_fn_t)(uint32_t, void *, uint32_t);
    uint8_t *h4 = *(uint8_t **)(void *)g_ram_4e70;
    h4_tx_fn_t tx = *(h4_tx_fn_t *)(void *)(h4 + 24u);
    tx(2u, pkt + 16u, len + 4u);
}

/* sub_01e41108 (30_text2_tu01.S:8017) — compute slave window widening */
void fn_01e41108(uint8_t *params)
{
    uint32_t sca_idx = (params[21] >> 5) & 7u;
    uint32_t ppm = (uint32_t)emb_01e3f970[sca_idx] + 500u;
    uint32_t itv = *(uint16_t *)(void *)(params + 10u);
    uint32_t lat = *(uint16_t *)(void *)(params + 12u);
    uint32_t ww = (((itv * ppm) * (lat + 1u) * 1250u) / 1000000u) * 2u + 2u;
    *(uint16_t *)(void *)(params + 22u) = (uint16_t)ww;
}

/* sub_01e41140 (30_text2_tu01.S:8043, absorbing fn_01e4164e) — slave RX PDU */
void fn_01e41140(void *conn_v, void *pkt_v)
{
    uint8_t *conn = (uint8_t *)conn_v;
    uint8_t *pkt = (uint8_t *)pkt_v;
    uint8_t *hdr = pkt + 8u;

    typedef void (*rx_hook_fn_t)(void *, void *, uint32_t);
    rx_hook_fn_t hook = *(rx_hook_fn_t *)(void *)(conn + 328u);
    uint16_t h0;
    if (hook != NULL) {
        hook(conn, hdr + 12u, hdr[2]);
        h0 = *(uint16_t *)(void *)hdr;
        uint32_t llid_m1 = ((((uint32_t)h0 >> 4) & 3u) - 1u) & 0xFFFFu;
        if (llid_m1 <= 1u) {
            fn_01e03574(pkt);
            return;
        }
    } else {
        h0 = *(uint16_t *)(void *)hdr;
    }

    uint32_t llid = (h0 >> 4) & 3u;
    if (llid == 0u) {
        return;
    }
    if (llid != 3u) {
        fn_01e410c4(conn, pkt);
        return;
    }

    uint8_t op = hdr[12];
    uint8_t *pay = hdr + 13u;

    if (op == 64u) {
        uint32_t st = fn_01e3c8ec();
        fn_01e3ab52();
        fn_01e3e840(*(void **)(void *)conn);
        fn_01e3cbc6(254u, ro_01e3790f, 2u, 1u);
        uint32_t v = (st != 0u) ? 255u : 0u;
        fn_01e3fd92(conn, 65u, ro_01e3790e, v, v, 15u);
    } else if (op == 69u) {
        *(uint16_t *)(void *)g_ram_1608 = *(uint16_t *)(void *)(conn + 168u);
        fn_01e3fd92(conn, 72u, ro_01e3790e, 15u, 1u, 0u);
        fn_01e3cb0a(4194315u, 0u);
    } else if (op == 73u) {
        if (fn_01e3c8ec() == 0u) {
            uint32_t val = (uint32_t)hdr[13] |
                           ((uint32_t)hdr[14] << 8) |
                           ((uint32_t)hdr[15] << 16) |
                           ((uint32_t)hdr[16] << 24);
            fn_01e3c904(val);
            if (hdr[17] != 0u) {
                fn_01e3c916();
                uint32_t r = fn_01e3c94e();
                fn_01e3cbc6(246u, ro_01e37959, r);
            }
            fn_01e3e840(*(void **)(void *)conn);
            fn_01e3fd92(conn, 80u, NULL);
        }
    } else if (op <= 15u) {
        switch (op) {
        case 0u: { /* LL_CONNECTION_UPDATE_REQ */
            uint32_t instant = fn_01e157ac(pay, 9u);
            uint32_t old_itv = *(uint16_t *)(void *)(conn + 30u);
            conn[27] = pay[0];
            uint32_t win_off = fn_01e157ac(pay, 1u);
            *(uint16_t *)(void *)(conn + 28u) = (uint16_t)win_off;
            *(uint16_t *)(void *)(conn + 30u) = (uint16_t)fn_01e157ac(pay, 3u);
            *(uint16_t *)(void *)(conn + 32u) = (uint16_t)fn_01e157ac(pay, 5u);
            *(uint16_t *)(void *)(conn + 34u) = (uint16_t)fn_01e157ac(pay, 7u);

            uint32_t old_ww = *(uint16_t *)(void *)(conn + 42u);
            uint8_t sca_b = conn[41];
            fn_01e41108(conn + 20u);

            uint32_t sca_idx = (sca_b >> 5) & 7u;
            uint32_t ppm_us = (uint32_t)emb_01e3f970[sca_idx] * 1250u + 625000u;
            uint32_t w2 = ((ppm_us * (win_off + old_itv)) / 1000000u) << 1;
            uint32_t w2p = w2 + 2u;
            if (*(uint16_t *)(void *)(conn + 42u) >= 1001u) {
                *(uint16_t *)(void *)(conn + 42u) = 1000u;
            }
            uint32_t extra = 0u;
            if (old_ww > w2p) {
                extra = ((65534u + old_ww) - w2) + (w2p << 1);
            }
            *(uint16_t *)(void *)(conn + 44u) = (uint16_t)extra;

            fn_01e3daea(*(void **)(void *)conn, 4u, instant, 0u);
            fn_01e3ff48(conn, fn_01e40b80, instant - 1u);
            fn_01e3ff80(conn, fn_01e41656, instant);
            break;
        }
        case 1u: { /* LL_CHANNEL_MAP_REQ */
            rom_memcpy(conn + 36u, pay, 5u);
            uint32_t instant = fn_01e157ac(pay, 5u);
            uint32_t cur_ev = *(uint16_t *)(void *)(hdr + 6u);
            if (instant == cur_ev || (((instant - cur_ev) & 0xFFFFu) >= 32767u)) {
                /* Absorbed fn_01e4164e */
                fn_01e40bbc(conn);
            } else {
                fn_01e3daea(*(void **)(void *)conn, 4u, instant, 1u);
                fn_01e3ff48(conn, fn_01e40bbc, instant - 1u);
            }
            break;
        }
        case 2u: /* LL_TERMINATE_IND */
            conn[313] = pay[0];
            fn_01e3ff48(conn, fn_01e4165e, *(uint16_t *)(void *)(conn + 64u));
            break;
        case 3u: { /* LL_ENC_REQ */
            int ok = 1;
            if (conn[61] != 1u) {
                fn_0200587e();
                if (conn[61] != 1u) {
                    ok = 0;
                }
            }
            uint8_t *enc = conn + 204u;
            rom_memcpy(enc, hdr + 23u, 8u);
            rom_memcpy(enc + 16u, hdr + 31u, 4u);
            if (!ok) {
                fn_0200587e();
            }
            uint32_t iv_s = 0u;
            fn_01e1584c(&iv_s, 4u);
            enc[20] = (uint8_t)iv_s;
            enc[21] = (uint8_t)(iv_s >> 8);
            enc[22] = (uint8_t)(iv_s >> 16);
            enc[23] = (uint8_t)(iv_s >> 24);

            uint32_t skd_s[2];
            fn_01e1584c(skd_s, 8u);
            enc[8]  = (uint8_t)skd_s[0];
            enc[9]  = (uint8_t)(skd_s[0] >> 8);
            enc[10] = (uint8_t)(skd_s[0] >> 16);
            enc[11] = (uint8_t)(skd_s[0] >> 24);
            enc[12] = (uint8_t)skd_s[1];
            enc[13] = (uint8_t)(skd_s[1] >> 8);
            enc[14] = (uint8_t)(skd_s[1] >> 16);
            enc[15] = (uint8_t)(skd_s[1] >> 24);

            fn_01e3fe10(conn, fn_01e41666, 4u, ro_01e37912,
                        conn + 212u, conn + 224u);
            if (fn_01e3fe5e(5u, ro_01e378e2, *(uint16_t *)(void *)(conn + 168u),
                            pay, hdr + 21u) == 0u) {
                fn_01e3fd92(conn, 13u, ro_01e37ff3, 6u);
            }
            break;
        }
        case 4u:
        case 5u:
            fn_0200587e();
            break;
        case 6u: /* LL_START_ENC_RSP */
            fn_01e3daea(*(void **)(void *)conn, 10u, 1u);
            conn[67] = 1u;
            fn_01e3fd92(conn, 6u, NULL);
            break;
        case 7u:
        case 13u:
        case 14u:
            break;
        case 8u: /* LL_FEATURE_REQ */
            rom_memcpy(g_ram_161c + 21u, pay, 8u);
            fn_01e3fd92(conn, 9u, ro_01e37923, g_ram_161c + 34u);
            break;
        case 9u: /* LL_FEATURE_RSP */
            rom_memcpy(g_ram_161c + 21u, pay, 8u);
            break;
        case 10u: /* LL_PAUSE_ENC_REQ */
            fn_01e3daea(*(void **)(void *)conn, 11u, 0u);
            fn_01e3fd92(conn, 11u, NULL);
            break;
        case 11u: /* LL_PAUSE_ENC_RSP */
            fn_01e3daea(*(void **)(void *)conn, 10u, 0u);
            conn[67] = 0u;
            break;
        case 12u: { /* LL_VERSION_IND */
            g_ram_161c[29] = pay[0];
            *(uint16_t *)(void *)(g_ram_161c + 30u) = (uint16_t)fn_01e157ac(pay, 1u);
            *(uint16_t *)(void *)(g_ram_161c + 32u) = (uint16_t)fn_01e157ac(pay, 3u);
            uint32_t slot = conn[112];
            if (*(uint32_t *)(void *)(conn + 72u + (slot << 3)) == 0u) {
                fn_01e3fd92(conn, 12u, ro_01e37901, g_ram_161c[50],
                            *(uint16_t *)(void *)(g_ram_161c + 52u),
                            *(uint16_t *)(void *)(g_ram_161c + 54u));
            }
            break;
        }
        case 15u:
            fn_01e3fd92(conn, 7u, ro_01e37ff3, 15u);
            break;
        }
    } else if (op != 16u && op != 17u && op != 19u &&
               op != 24u && op != 31u && op != 33u) {
        fn_01e3fd92(conn, 7u, ro_01e37ff3, op);
    }

    fn_01e40240((uint32_t)hdr[12] | 16384u, conn, pkt);
    fn_01e402d8(conn, pkt);
}

/* sub_01e41656 (30_text2_tu01.S:8569) — LL conn update complete instant cb */
void fn_01e41656(void *conn)
{
    fn_01e3fef8(conn, 0u, 0u);
}

/* sub_01e4165e (30_text2_tu01.S:8579) — terminate with saved peer reason */
void fn_01e4165e(void *conn_v)
{
    uint8_t *conn = (uint8_t *)conn_v;
    fn_01e4009e(conn, conn[313]);
}

/* sub_01e41666 (30_text2_tu01.S:8588) — enable BB ioctl 17 */
void fn_01e41666(void *conn_v)
{
    uint8_t *conn = (uint8_t *)conn_v;
    fn_01e3daea(*(void **)(void *)conn, 17u, 1u);
}

/* Inert mid-entry stubs suppressing absorbed shared-frame gates in 30_text2_tu01.S */
void fn_01e40d92(void) {}
void fn_01e40dce(void) {}
void fn_01e4164e(void) {}

#else
typedef int tk5_ble_ll_conn_host_stub_t;
#endif /* !TK5_HOST_TEST */
