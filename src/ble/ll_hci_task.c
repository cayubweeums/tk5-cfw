/* TK5 BLE Link Layer Upper HCI/ACL Glue & Task Command Dispatcher
 * (Slice 7 of asm/reloc/30_text2_tu01.S, lines 8594..10050).
 *
 * Dissolves 36 gates (excluding fn_01e41a22, fn_01e41a3e, fn_01e41a9a,
 * fn_01e41ab2, fn_01e41abe already in src/power/fuel_lut.c):
 *   fn_01e41670, fn_01e416ce, fn_01e417fa, fn_01e4180a, fn_01e4184a,
 *   fn_01e418ac, fn_01e418b6, fn_01e419ce,
 *   fn_01e419e8 (alias tk5_algo_call_3fd92),
 *   fn_01e41a7c, fn_01e41a8a, fn_01e41a96, fn_01e41aca, fn_01e41af6,
 *   fn_01e41b26, fn_01e41b2c, fn_01e41b3e, fn_01e41bae, fn_01e41c04,
 *   fn_01e41d50, fn_01e41d70, fn_01e41d90, fn_01e41e4c, fn_01e41e72,
 *   fn_01e41e82, fn_01e41ea2, fn_01e41ec2, fn_01e41fe8, fn_01e41ff8,
 *   fn_01e42006, fn_01e42018, fn_01e4204e, fn_01e420d2,
 *   fn_01e420e0 (+ absorbed Cluster 12 fragment fn_01e422ba),
 *   fn_01e422c0.
 */

#include <stddef.h>
#include <stdint.h>

#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

/* External rodata format strings (20_rodata.S) */
extern const char ro_01e378ea[]; /* "1H11A2221" */
extern const char ro_01e37909[]; /* "1214"      */
extern const char ro_01e37919[]; /* "112"       */
extern const char ro_01e3791a[]; /* "12"        */
extern const char ro_01e3791d[]; /* "1c16"      */
extern const char ro_01e37922[]; /* "1..."      */

/* External embedded callback / config tables (30_text2_tu01.S) */
extern const uint8_t emb_01e3f980[];
extern const uint8_t emb_01e3f9e8[];
extern const uint8_t emb_01e41a67[];

/* External C / asm callees */
extern void     fn_0200587e(void);
extern void     fn_01e03574(void *ptr);
extern void     fn_01e145ac(const void *key, const void *pt, void *ct);
extern uint32_t fn_01e157ac(const void *buf, uint32_t off);
extern void     fn_01e157e4(void *q);
extern void    *fn_01e1582e(uint32_t size);
extern uint32_t fn_01e1583e(uint32_t timeout_ms, void (*cb)(void *));
extern void     fn_01e15846(uint32_t timer_id, void *arg);
extern void     fn_01e1584c(void *buf, uint32_t len);
extern void     fn_01e3cb0a(int type, int argc, ...);
extern void     fn_01e3cbc6(uint32_t evt_code, const char *fmt, ...);
extern void     fn_01e3cc14(uint32_t opcode, const char *fmt, ...);
extern void     fn_01e3daea(void *ll_obj, uint32_t cmd, ...);
extern void    *fn_01e3e1b8(void);
extern void     fn_01e3e2ea(void *ll_inner, void *ctx, const void *ops);
extern void     fn_01e3fa00(void);
extern void     fn_01e3fa68(void *conn);
extern void     fn_01e3fba4(void);
extern void    *fn_01e3fd54(uint32_t handle);
extern void     fn_01e3fd92(void *conn, uint32_t opcode, const char *fmt, ...);
extern uint32_t fn_01e3fe5e(uint32_t subevt, const char *fmt, ...);
extern void     fn_01e3ff80(void *conn, void (*cb)(void *), uint32_t arg);
extern uint32_t fn_01e40536(uint32_t opcode, void *params);
extern void     fn_01e40794(const void *params);
extern void     fn_01e407ba(const void *data);
extern void     fn_01e407fe(const void *data);
extern uint32_t fn_01e408e4(void *adv_sub);
extern void     fn_01e40a28(void);
extern void     fn_01e40a70(uint32_t handle, const void *pkt, uint32_t len);
extern void     fn_01e40c14(void *arg);
extern void     fn_01e40dd6(void *arg);
extern void     fn_01e410c4(void *conn, void *pdu);
extern void     fn_01e41108(void *conn_ind);

static inline uint32_t ll_rd_le32(const uint8_t *p)
{
    return (uint32_t)p[0] |
           ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) |
           ((uint32_t)p[3] << 24);
}

/* =========================================================================
 * BLE Link Layer connection/advertising event & white-list callbacks
 * ========================================================================= */

/* sub_01e41670 (30_text2_tu01.S:8599) — emit HCI LE Connection Complete event */
void fn_01e41670(const uint8_t *conn, uint32_t status)
{
    if (conn != NULL) {
        uint32_t handle  = *(const uint16_t *)(const void *)(conn + 168u);
        uint32_t role    = conn[61];
        uint32_t atype   = conn[11];
        uint32_t itv     = *(const uint16_t *)(const void *)(conn + 30u);
        uint32_t lat     = *(const uint16_t *)(const void *)(conn + 32u);
        uint32_t timeout = *(const uint16_t *)(const void *)(conn + 34u);
        uint32_t mca     = conn[62];
        (void)fn_01e3fe5e(1u, ro_01e378ea, status, handle, role, atype,
                          conn + 12u, itv, lat, timeout, mca);
    } else {
        uint8_t zero6[6];
        zero6[0] = 0u;
        zero6[1] = 0u;
        zero6[2] = 0u;
        zero6[3] = 0u;
        zero6[4] = 0u;
        zero6[5] = 0u;
        (void)fn_01e3fe5e(1u, ro_01e378ea, status, 0u, 0u, 0u,
                          zero6, 0u, 0u, 0u, 0u);
    }
}

/* sub_01e416ce (30_text2_tu01.S:8647) — finalize slave connection from CONNECT_IND */
void fn_01e416ce(uint8_t *conn, const uint8_t *pdu)
{
    if ((*(const uint16_t *)(const void *)(pdu + 8u) & 15u) != 5u) {
        return;
    }

    uint8_t *adv_mgr = *(uint8_t **)(void *)g_ram_160c;
    uint32_t *adv_sub = *(uint32_t **)(void *)(adv_mgr + 4u);
    *adv_sub = 0u;
    fn_01e3fa00();

    uint16_t mask = *(uint16_t *)(void *)(g_ram_4f28 + 112u);
    uint32_t slot = 0u;
    for (; slot < 16u; slot++) {
        uint32_t bit = 1u << slot;
        if ((mask & bit) == 0u) {
            *(uint16_t *)(void *)(g_ram_4f28 + 112u) = (uint16_t)(mask | bit);
            break;
        }
    }
    if (slot == 16u) {
        fn_0200587e();
    }

    *(uint16_t *)(void *)(conn + 168u) = (uint16_t)(slot | 80u);

    uint16_t *dl = (uint16_t *)(void *)(conn + 284u);
    uint16_t tx_oct = (g_ram_1614[0] != 0u) ? 27u : 0u;
    uint16_t rx_oct = (g_ram_1610[0] != 0u) ? 27u : 251u;
    uint16_t tx_time = (g_ram_1618[0] != 0u) ? 2120u : 0u;

    dl[0] = tx_oct;
    dl[1] = rx_oct;
    dl[6] = tx_time;
    dl[7] = 2120u;
    dl[2] = 27u;
    dl[3] = 27u;
    dl[8] = 328u;
    dl[9] = 328u;
    dl[4] = tx_oct;

    fn_01e3daea(*(void **)(void *)conn, 15u, (uint32_t)tx_oct);

    uint16_t eff_rx = (dl[1] < dl[2]) ? dl[1] : dl[2];
    dl[5] = eff_rx;

    fn_01e3daea(*(void **)(void *)conn, 16u, (uint32_t)eff_rx);

    dl[10] = (dl[6] < dl[9]) ? dl[6] : dl[9];
    dl[11] = (dl[7] < dl[8]) ? dl[7] : dl[8];

    g_ram_4f28[114] = (uint8_t)(g_ram_4f28[114] + 1u);

    uint32_t *head = (uint32_t *)(void *)(g_ram_4f28 + 116u);
    uint32_t *node = (uint32_t *)(void *)(conn + 52u);
    uint32_t *prev = (uint32_t *)(uintptr_t)head[1];
    head[1] = (uint32_t)(uintptr_t)node;
    node[0] = (uint32_t)(uintptr_t)head;
    node[1] = (uint32_t)(uintptr_t)prev;
    prev[0] = (uint32_t)(uintptr_t)node;

    if ((*(const uint16_t *)(const void *)(pdu + 8u) & 15u) != 3u) {
        uint32_t sup_ms = (uint32_t)(*(const uint16_t *)(const void *)(conn + 34u)) * 10u;
        uint32_t tmr = fn_01e1583e(sup_ms, fn_01e40dd6);
        *(uint32_t *)(void *)(conn + 256u) = tmr;
        if (tmr == 0u) {
            fn_0200587e();
            tmr = *(uint32_t *)(void *)(conn + 256u);
        }
        fn_01e15846(tmr, conn);
        fn_01e41670(conn, 0u);
    }

    conn[312] = pdu[12];
}

/* sub_01e417fa (30_text2_tu01.S:8770) — directed advertising timeout callback */
void fn_01e417fa(uint32_t timed_out)
{
    if (timed_out != 0u) {
        fn_01e3fa00();
        fn_01e41670(NULL, 60u);
    }
}

/* sub_01e4180a (30_text2_tu01.S:8785) — search BLE white list for (addr_type, addr) */
void *fn_01e4180a(uint32_t addr_type, const void *addr)
{
    uint8_t *head = g_ram_161c + 152u;
    uint8_t *cur = *(uint8_t **)(void *)head;
    while (cur != head) {
        if (rom_memcmp(addr, cur - 7u, 6u) == 0 && (uint32_t)cur[-8] == addr_type) {
            return cur - 8u;
        }
        cur = *(uint8_t **)(void *)cur;
    }
    return NULL;
}

/* sub_01e4184a (30_text2_tu01.S:8818) — apply advertising white-list filter policy */
void fn_01e4184a(const uint8_t *pdu)
{
    uint32_t pdu_type = *(const uint16_t *)(const void *)(pdu + 8u) & 15u;
    if (pdu_type != 3u && pdu_type != 5u) {
        fn_0200587e();
    }

    uint32_t policy = g_ram_51b4[14];
    g_ram_51b0[0] = 0u;

    if ((policy & 1u) != 0u) {
        uint32_t hdr = *(const uint16_t *)(const void *)(pdu + 8u);
        if ((hdr & 15u) == 3u && fn_01e4180a((hdr >> 7) & 1u, pdu + 20u) == NULL) {
            g_ram_51b0[0] = 1u;
        }
    }
    if ((policy & 2u) != 0u) {
        uint32_t hdr = *(const uint16_t *)(const void *)(pdu + 8u);
        if ((hdr & 15u) == 5u && fn_01e4180a((hdr >> 7) & 1u, pdu + 20u) == NULL) {
            g_ram_51b0[0] = 1u;
        }
    }
}

/* sub_01e418ac (30_text2_tu01.S:8861) — kick LL connection scheduler queue */
void fn_01e418ac(void)
{
    fn_01e157e4(g_ram_4f30);
}

/* sub_01e418b6 (30_text2_tu01.S:8870) — advertising RX callback (SCAN_REQ / CONNECT_IND) */
void fn_01e418b6(uint8_t *adv_ctx, const uint8_t *pdu)
{
    uint32_t hdr = *(const uint16_t *)(const void *)(pdu + 8u);
    uint32_t pdu_type = hdr & 15u;

    if (pdu_type == 5u) {
        void *ll_handle = *(void **)(void *)adv_ctx;
        uint8_t *conn = (uint8_t *)fn_01e1582e(336u);
        *(void **)(void *)conn = ll_handle;
        rom_memcpy(conn + 4u, adv_ctx + 4u, 7u);
        conn[11] = (uint8_t)((hdr >> 7) & 1u);
        rom_memcpy(conn + 12u, pdu + 20u, 6u);
        conn[61] = 1u;
        rom_memcpy(conn + 20u, pdu + 32u, 22u);
        fn_01e41108(conn + 20u);
        fn_01e3daea(*(void **)(void *)conn, 6u, conn + 20u);

        uint32_t *q0 = (uint32_t *)(void *)(conn + 228u);
        q0[0] = (uint32_t)(uintptr_t)q0;
        q0[1] = (uint32_t)(uintptr_t)q0;
        uint32_t *q1 = (uint32_t *)(void *)(conn + 236u);
        q1[0] = (uint32_t)(uintptr_t)q1;
        q1[1] = (uint32_t)(uintptr_t)q1;
        uint32_t *q2 = (uint32_t *)(void *)(conn + 180u);
        q2[0] = (uint32_t)(uintptr_t)q2;
        q2[1] = (uint32_t)(uintptr_t)q2;
        uint32_t *q3 = (uint32_t *)(void *)(conn + 244u);
        q3[0] = (uint32_t)(uintptr_t)q3;
        q3[1] = (uint32_t)(uintptr_t)q3;

        conn[60] = 6u;
        fn_01e3e2ea(*(void **)(*(void **)(void *)conn), conn, emb_01e3f980);
        fn_01e3ff80(conn, fn_01e40c14, 6u);
        fn_01e4184a(pdu);

        if (g_ram_51b0[0] == 0u) {
            fn_01e3daea(*(void **)(void *)adv_ctx, 14u, pdu, 0u);
        } else {
            fn_01e3fa68(conn);
            uint8_t *adv_mgr = *(uint8_t **)(void *)g_ram_160c;
            uint8_t *adv_sub = *(uint8_t **)(void *)(adv_mgr + 4u);
            void *new_ll = fn_01e3e1b8();
            *(void **)(void *)adv_sub = new_ll;
            if (new_ll != NULL) {
                fn_01e3e2ea(*(void **)new_ll, adv_sub, emb_01e3f9e8);
                if (fn_01e408e4(adv_sub) == 0u) {
                    (*(uint8_t **)(void *)g_ram_160c)[0] = 1u;
                }
            }
        }
    } else if (pdu_type == 3u) {
        fn_01e4184a(pdu);
        if (g_ram_51b0[0] == 0u) {
            fn_01e3daea(*(void **)(void *)adv_ctx, 14u, pdu, 0u);
        }
    }

    if ((*(const uint16_t *)(const void *)(pdu + 8u) & 48u) != 16u || pdu[10] != 0u) {
        fn_01e418ac();
    }
}

/* sub_01e419ce (30_text2_tu01.S:8982) — forward LLID 1/2 data PDU to host */
void fn_01e419ce(void *conn, uint8_t *pdu)
{
    uint32_t llid = (*(const uint16_t *)(const void *)(pdu + 8u) >> 4) & 3u;
    if (llid == 1u || llid == 2u) {
        fn_01e410c4(conn, pdu);
    }
}

/* tk5_algo_call_3fd92 / sub_01e419e8 (30_text2_tu01.S:8999) — send LL ctrl op 70 */
int32_t fn_01e419e8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t handle = *(const uint16_t *)(const void *)g_ram_1608;
    void *conn = fn_01e3fd54(handle);
    if (conn == NULL) {
        return -1;
    }
    fn_01e3fd92(conn, 70u, ro_01e37909, a0, a1, a2, a3);
    return 0;
}
int32_t tk5_algo_call_3fd92(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
    __attribute__((alias("fn_01e419e8")));

/* =========================================================================
 * BLE Link Layer address accessors & upper HCI command posting wrappers
 * ========================================================================= */

/* sub_01e41a7c (30_text2_tu01.S:9075) — set local public BD_ADDR */
void fn_01e41a7c(const void *addr)
{
    (void)rom_memcpy(g_ram_1624, addr, 6u);
}

/* sub_01e41a8a (30_text2_tu01.S:9086) — get local public BD_ADDR */
void fn_01e41a8a(void *addr_out)
{
    (void)rom_memcpy(addr_out, g_ram_1624, 6u);
}

/* sub_01e41a96 (30_text2_tu01.S:9096) — reset LL state */
void fn_01e41a96(void)
{
    fn_01e3fba4();
}

/* sub_01e41aca (30_text2_tu01.S:9137) — get active own addr type + 6-byte address */
void fn_01e41aca(uint8_t *type_out, void *addr_out)
{
    uint8_t addr_type = g_ram_16c8[0] & 3u;
    const uint8_t *src = (addr_type == 0u) ? g_ram_1624 : (g_ram_1624 + 6u);
    (void)rom_memcpy(addr_out, src, 6u);
    *type_out = addr_type;
}

/* sub_01e41af6 (30_text2_tu01.S:9159) — post HCI_LE_Connection_Update (0x2013) */
void fn_01e41af6(uint32_t handle, uint32_t min_i, uint32_t max_i,
                 uint32_t lat, uint32_t sup, uint32_t ce_min, uint32_t ce_max)
{
    fn_01e3cb0a(4194310, 8, 8211u, handle, min_i, max_i, lat, sup, ce_min, ce_max);
}

/* sub_01e41b26 (30_text2_tu01.S:9186) — free received ACL buffer (header at -16) */
void fn_01e41b26(void *acl_buf)
{
    fn_01e03574((uint8_t *)acl_buf - 16u);
}

/* sub_01e41b2c (30_text2_tu01.S:9195) — post HCI_LE_Set_Advertising_Enable (0x200A) */
void fn_01e41b2c(uint32_t en)
{
    fn_01e3cb0a(4194310, 2, 8202u, en);
}

/* sub_01e41b3e (30_text2_tu01.S:9207) — post HCI_LE_Set_Advertising_Parameters (0x2006) */
void fn_01e41b3e(uint32_t min_i, uint32_t max_i, uint32_t adv_type,
                 uint32_t dir_type, const void *dir_addr, uint32_t ch_map)
{
    const uint8_t *addr = (const uint8_t *)dir_addr;
    uint32_t cfg = g_ram_16c8[0];

    uint32_t w0 = (min_i & 0xFFFFu) | (max_i << 16);
    uint32_t w1 = (adv_type & 0x0000FCFFu) |
                  ((cfg & 3u) << 8) |
                  ((dir_type & 0xFFu) << 16) |
                  ((uint32_t)addr[0] << 24);
    uint32_t w2 = (uint32_t)addr[1] |
                  ((uint32_t)addr[2] << 8) |
                  ((uint32_t)addr[3] << 16) |
                  ((uint32_t)addr[4] << 24);
    uint32_t w3 = (uint32_t)addr[5] |
                  ((ch_map & 0xFFu) << 8) |
                  (((cfg >> 2) & 3u) << 16);

    fn_01e3cb0a(4194310, 6, 8198u, w0, w1, w2, w3);
}

/* sub_01e41bae (30_text2_tu01.S:9249) — post HCI_LE_Set_Advertising_Data (0x2008) */
void fn_01e41bae(uint32_t len, const void *data)
{
    uint32_t w[8];
    uint8_t *buf = (uint8_t *)(void *)w;
    (void)rom_memset(buf, 0, 32u);
    buf[0] = (uint8_t)len;
    (void)rom_memcpy(buf + 1u, data, len);
    fn_01e3cb0a(4194310, 10, 8200u,
                w[0], w[1], w[2], w[3], w[4], w[5], w[6], w[7], 0u);
}

/* sub_01e41c04 (30_text2_tu01.S:9291) — post HCI_LE_Set_Scan_Response_Data (0x2009) */
void fn_01e41c04(uint32_t len, const void *data)
{
    uint32_t w[8];
    uint8_t *buf = (uint8_t *)(void *)w;
    (void)rom_memset(buf, 0, 32u);
    buf[0] = (uint8_t)len;
    (void)rom_memcpy(buf + 1u, data, len);
    fn_01e3cb0a(4194310, 10, 8201u,
                w[0], w[1], w[2], w[3], w[4], w[5], w[6], w[7], 0u);
}

/* sub_01e41d50 (30_text2_tu01.S:9403) — post HCI_LE_Set_Scan_Enable (0x200C) */
void fn_01e41d50(uint32_t arg0, uint32_t arg1)
{
    fn_01e3cb0a(4194310, 3, 8204u, arg0, arg1);
}

/* sub_01e41d70 (30_text2_tu01.S:9422) — post HCI_Disconnect (0x0406) */
void fn_01e41d70(uint32_t handle, uint32_t reason)
{
    fn_01e3cb0a(4194310, 3, 1030u, handle, reason);
}

/* sub_01e41d90 (30_text2_tu01.S:9441) — build & post HCI_LE_Create_Connection (0x200D) */
void fn_01e41d90(const void *conn_params, const void *peer_info)
{
    const uint8_t *p = (const uint8_t *)conn_params;
    uint8_t tmp[7];
    (void)rom_memcpy(tmp, emb_01e41a67, 7u);

    uint8_t p0 = p[0];
    uint8_t p1 = p[1];
    uint8_t p2 = p[2];
    uint8_t p3 = p[3];
    uint8_t p4 = p[4];
    uint8_t p5 = p[5];
    uint8_t cfg = g_ram_16c8[0];

    (void)rom_memcpy(tmp, peer_info, 7u);

    uint8_t *dst = g_ram_4ea8;
    *(uint16_t *)(void *)(dst + 0u) = 24u;
    *(uint16_t *)(void *)(dst + 2u) = 8u;
    dst[4] = (uint8_t)(cfg >> 6);
    (void)rom_memcpy(dst + 5u, tmp, 7u);
    dst[12] = (uint8_t)(cfg & 3u);
    dst[13] = 6u;
    dst[14] = 0u;
    dst[15] = p0;
    dst[16] = p1;
    dst[17] = p2;
    dst[18] = p3;
    dst[19] = p4;
    dst[20] = p5;
    dst[21] = 1u;
    dst[22] = 0u;
    dst[23] = 1u;
    dst[24] = 0u;

    fn_01e3cb0a(4194310, 2, 8205u, dst);
}

/* sub_01e41e4c (30_text2_tu01.S:9516) — copy raw 25 B Create_Connection & post */
void fn_01e41e4c(const void *params)
{
    (void)rom_memcpy(g_ram_4ea8, params, 25u);
    fn_01e3cb0a(4194310, 2, 8205u, g_ram_4ea8);
}

/* sub_01e41e72 (30_text2_tu01.S:9535) — post HCI_LE_Create_Connection_Cancel (0x200E) */
void fn_01e41e72(void)
{
    fn_01e3cb0a(4194310, 1, 8206u);
}

/* sub_01e41e82 (30_text2_tu01.S:9546) — post vendor HCI opcode 0xF883 */
void fn_01e41e82(uint32_t handle, uint32_t arg1)
{
    fn_01e3cb0a(4194310, 3, 0xF883u, handle, arg1);
}

/* sub_01e41ea2 (30_text2_tu01.S:9564) — post vendor HCI opcode 0xF884 */
void fn_01e41ea2(uint32_t handle, uint32_t arg1)
{
    fn_01e3cb0a(4194310, 3, 0xF884u, handle, arg1);
}

/* sub_01e41ec2 (30_text2_tu01.S:9582) — post HCI_LE_Encrypt (0x2017) */
void fn_01e41ec2(const void *key_le, const void *pt_le)
{
    const uint8_t *k = (const uint8_t *)key_le;
    const uint8_t *p = (const uint8_t *)pt_le;
    fn_01e3cb0a(4194310, 9, 8215u,
                ll_rd_le32(k + 0u),  ll_rd_le32(k + 4u),
                ll_rd_le32(k + 8u),  ll_rd_le32(k + 12u),
                ll_rd_le32(p + 0u),  ll_rd_le32(p + 4u),
                ll_rd_le32(p + 8u),  ll_rd_le32(p + 12u));
}

/* sub_01e41fe8 (30_text2_tu01.S:9697) — post HCI_LE_Rand (0x2018) */
void fn_01e41fe8(void)
{
    fn_01e3cb0a(4194310, 1, 8216u);
}

/* sub_01e41ff8 (30_text2_tu01.S:9708) — set local random address */
void fn_01e41ff8(const void *addr6)
{
    (void)rom_memcpy(g_ram_162a, addr6, 6u);
}

/* sub_01e42006 (30_text2_tu01.S:9719) — post HCI_LE_LTK_Request_Negative_Reply (0x201B) */
void fn_01e42006(uint32_t handle)
{
    fn_01e3cb0a(4194310, 2, 8219u, handle);
}

/* sub_01e42018 (30_text2_tu01.S:9731) — post HCI_LE_Start_Encryption (0x2019) */
void fn_01e42018(uint32_t handle, uint32_t rand_w0, uint32_t rand_w1,
                 uint32_t ediv, const void *ltk16)
{
    uint8_t *dst = g_ram_4ea8;
    *(uint16_t *)(void *)(dst + 0u)  = (uint16_t)handle;
    *(uint16_t *)(void *)(dst + 2u)  = (uint16_t)rand_w0;
    *(uint16_t *)(void *)(dst + 4u)  = (uint16_t)(rand_w0 >> 16);
    *(uint16_t *)(void *)(dst + 6u)  = (uint16_t)rand_w1;
    *(uint16_t *)(void *)(dst + 8u)  = (uint16_t)(rand_w1 >> 16);
    *(uint16_t *)(void *)(dst + 10u) = (uint16_t)ediv;
    (void)rom_memcpy(dst + 12u, ltk16, 16u);
    fn_01e3cb0a(4194310, 2, 8217u, dst);
}

/* sub_01e4204e (30_text2_tu01.S:9758) — post HCI_LE_LTK_Request_Reply (0x201A) */
void fn_01e4204e(uint32_t handle, const void *ltk16)
{
    const uint8_t *k = (const uint8_t *)ltk16;
    fn_01e3cb0a(4194310, 6, 8218u, handle,
                ll_rd_le32(k + 0u),  ll_rd_le32(k + 4u),
                ll_rd_le32(k + 8u),  ll_rd_le32(k + 12u));
}

/* sub_01e420d2 (30_text2_tu01.S:9807) — set local random address (RPA alias) */
void fn_01e420d2(const void *addr6)
{
    (void)rom_memcpy(g_ram_162a, addr6, 6u);
}

/* =========================================================================
 * btctrler task HCI command dispatcher & ACL TX wrapper
 * ========================================================================= */

/* sub_01e420e0 (30_text2_tu01.S:9818, absorbing fn_01e422ba) — HCI cmd dispatcher */
void fn_01e420e0(const uint32_t *msg)
{
    uint32_t op = *(const uint16_t *)(const void *)msg;

    if (op == 1030u) {
        uint8_t buf[4];
        *(uint16_t *)(void *)buf = (uint16_t)msg[1];
        buf[2] = (uint8_t)msg[2];
        uint32_t st = fn_01e40536(1030u, buf);
        fn_01e3cbc6(15u, ro_01e37919, st, 1u, 1030u);
        return;
    }

    uint32_t ocf = op & 0x03FFu;

    if (ocf <= 36u) {
        switch (ocf) {
        case 6u: {
            uint8_t buf[15];
            (void)rom_memcpy(buf, &msg[1], 15u);
            fn_01e40794(buf);
            break;
        }
        case 8u: {
            uint8_t buf[32];
            (void)rom_memcpy(buf, &msg[1], 32u);
            fn_01e407ba(buf);
            break;
        }
        case 9u: {
            uint8_t buf[32];
            (void)rom_memcpy(buf, &msg[1], 32u);
            fn_01e407fe(buf);
            break;
        }
        case 10u:
            /* Cluster 12 absorbed fragment fn_01e422ba: msg[1] == 0 -> stop adv */
            if (msg[1] == 0u) {
                fn_01e3fa00();
            } else {
                fn_01e40a28();
            }
            break;
        case 19u: {
            uint16_t p[7];
            p[0] = (uint16_t)msg[1];
            p[1] = (uint16_t)msg[2];
            p[2] = (uint16_t)msg[3];
            p[3] = (uint16_t)msg[4];
            p[4] = (uint16_t)msg[5];
            p[5] = (uint16_t)msg[6];
            p[6] = (uint16_t)msg[7];
            uint32_t st = fn_01e40536(op, p);
            fn_01e3cbc6(15u, ro_01e37919, st, 1u, op);
            break;
        }
        case 20u:
        case 25u: {
            uint32_t st = fn_01e40536(op, (void *)(uintptr_t)msg[1]);
            fn_01e3cbc6(15u, ro_01e37919, st, 1u, op);
            break;
        }
        case 23u: {
            uint8_t key[16];
            uint8_t pt[16];
            uint8_t ct[16];
            (void)rom_memcpy(key, &msg[1], 16u);
            (void)rom_memcpy(pt, &msg[5], 16u);
            fn_01e145ac(key, pt, ct);
            fn_01e3cc14(8215u, ro_01e3791d, 0u, ct);
            break;
        }
        case 24u: {
            uint8_t rnd[8];
            fn_01e1584c(rnd, 8u);
            fn_01e3cc14(op, ro_01e37922, 0u, rnd);
            break;
        }
        case 26u: {
            uint8_t buf[20];
            *(uint16_t *)(void *)buf = (uint16_t)msg[1];
            (void)rom_memcpy(buf + 2u, &msg[2], 16u);
            uint32_t st = fn_01e40536(op, buf);
            uint32_t handle = fn_01e157ac(buf, 0u) & 0x0FFFu;
            fn_01e3cc14(op, ro_01e3791a, st, handle);
            break;
        }
        case 27u: {
            uint16_t hbuf = (uint16_t)msg[1];
            uint32_t st = fn_01e40536(op, &hbuf);
            uint32_t handle = fn_01e157ac(&hbuf, 0u) & 0x0FFFu;
            fn_01e3cc14(op, ro_01e3791a, st, handle);
            break;
        }
        default:
            break;
        }
    } else if (ocf <= 130u) {
        if (ocf == 37u || ocf == 38u) {
            fn_01e3cbc6(15u, ro_01e37919, 0u, 1u, op);
        }
    } else if (ocf == 131u) {
        uint8_t buf[4];
        *(uint16_t *)(void *)buf = (uint16_t)msg[1];
        buf[2] = (uint8_t)msg[2];
        uint32_t st = fn_01e40536(op, buf);
        fn_01e3cbc6(15u, ro_01e37919, st, 1u, op);
    } else if (ocf == 132u) {
        uint16_t p[2];
        p[0] = (uint16_t)msg[1];
        p[1] = (uint16_t)msg[2];
        uint32_t st = fn_01e40536(op, p);
        fn_01e3cbc6(15u, ro_01e37919, st, 1u, op);
    }
}

/* Inert mid-entry stub suppressing absorbed Cluster 12 fragment fn_01e422ba */
void fn_01e422ba(void) {}

/* sub_01e422c0 (30_text2_tu01.S:10034) — parse ACL header & queue TX packet */
void fn_01e422c0(const void *acl_pkt)
{
    uint32_t handle = fn_01e157ac(acl_pkt, 0u) & 0x0FFFu;
    uint32_t len = fn_01e157ac(acl_pkt, 2u);
    fn_01e40a70(handle, acl_pkt, len);
}

#else
typedef int tk5_ll_hci_task_host_stub_t;
#endif /* !TK5_HOST_TEST */
