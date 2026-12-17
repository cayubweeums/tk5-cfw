/* TK5 BLE Link Layer Init, HCI Event Formatters, and LL Control-PDU State Machine
 * (Slice 5 of asm/reloc/30_text2_tu01.S, lines 5210-7327).
 *
 * Dissolves all 38 gates in 0x01e3fa00..0x01e40b48 (excluding fn_01e3fd54,
 * fn_01e3fd84, fn_01e40b34 which are already implemented in src/power/fuel_lut.c):
 *   fn_01e3fa00, fn_01e3fa3c, fn_01e3fa52, fn_01e3fa68, fn_01e3fb4e, fn_01e3fba4,
 *   fn_01e3fbec, fn_01e3fc2e, fn_01e3fca6, fn_01e3fd92, fn_01e3fde4, fn_01e3fe10,
 *   fn_01e3fe5e, fn_01e3fef8, fn_01e3ff48, fn_01e3ff80, fn_01e3ffb8, fn_01e3ffee,
 *   fn_01e40056, fn_01e4009e, fn_01e400da, fn_01e40240, fn_01e402d8, fn_01e404dc,
 *   fn_01e40502, fn_01e40536, fn_01e40778, fn_01e40794, fn_01e407ba, fn_01e407fe,
 *   fn_01e40842, fn_01e408a2, fn_01e408c8, fn_01e408e4, fn_01e40a28,
 *   fn_01e40a3e (Cluster 9 absorbed into fn_01e40a28), fn_01e40a70, fn_01e40b48.
 */

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

#include "ac632n/mmio.h"
#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

/* Embedded LL procedure tables and adv callbacks (30_text2_tu01.S) */
extern const uint8_t emb_01e3f998[];
extern const uint8_t emb_01e3f99e[];
extern const uint8_t emb_01e3f9a4[];
extern const uint8_t emb_01e3f9aa[];
extern const uint8_t emb_01e3f9b0[];
extern const uint8_t emb_01e3f9c4[];
extern const uint8_t emb_01e3f9d0[];
extern const uint8_t emb_01e3f9d8[];
extern const uint8_t emb_01e3f9e0[];
extern const uint8_t emb_01e3f9e8[];

/* External rodata format strings & task name (20_rodata.S) */
extern const char ro_01e378cb[]; /* "link_layer" */
extern const char ro_01e378d6[]; /* "1H222"      */
extern const char ro_01e378dc[]; /* "1Hc08"      */
extern const char ro_01e378f4[]; /* "1H1"        */
extern const char ro_01e378f8[]; /* "1H"         */
extern const char ro_01e378ff[]; /* "1H122"      */
extern const char ro_01e37901[]; /* "122"        */
extern const char ro_01e3790e[]; /* "111"        */
extern const char ro_01e37919[]; /* "112"        */
extern const char ro_01e37923[]; /* "c08"        */
extern const char ro_01e37ff3[]; /* "1"          */

/* External C / asm callees */
extern void     fn_02005860(void);
extern void     fn_02005864(void);
extern void     fn_0200587e(void);
extern void     fn_01e035a0(void *timer);
extern void     fn_01e035a6(void *ptr);
extern void     fn_01e035b0(void *node);
extern void     fn_01e035d4(void *pool);
extern void     fn_01e145ac(const void *key, const void *plain, void *out);
extern void    *fn_01e15360(void *buf, uint32_t size);
extern void     fn_01e153f8(void *node, const char *name, void (*cb)(void), void *list);
extern int32_t  fn_01e15452(const char *fmt, va_list ap);
extern int32_t  fn_01e15546(uint8_t *buf, const char *fmt, va_list ap);
extern uint8_t *fn_01e156d8(void *pool, uint32_t size);
extern uint32_t fn_01e157ac(const uint8_t *base, uint32_t off);
extern void     fn_01e157ba(void *buf);
extern void     fn_01e157e4(void *node);
extern void    *fn_01e1582e(uint32_t size);
extern void    *fn_01e1583e(uint32_t ms, void (*cb)(void));
extern void     fn_01e15846(void *timer, void *arg);
extern void     fn_01e3cbc6(uint32_t event_code, const char *format, ...);
extern void     fn_01e3d0ce(void *hw);
extern void     fn_01e3d1b2(void);
extern void     fn_01e3d31c(void);
extern void     fn_01e3d87a(void *hw, void (*tx_cb)(void), void (*ack_cb)(void),
                            uint32_t llid, const void *data, uint32_t len);
extern int      fn_01e3daea(void *ctx, int cmd, ...);
extern void    *fn_01e3e1b8(void);
extern void     fn_01e3e2ea(void *hw_inner, void *ctx, const void *ops);
extern uint32_t fn_01e3e472(void *hw, const void *cfg);
extern void     fn_01e3e680(void *hw, uint32_t llid, const void *data,
                            uint32_t len, uint32_t max_len);
extern uint32_t fn_01e3fd54(uint32_t key);
extern uint32_t fn_01e3fd84(uint32_t *obj);
extern void     fn_01e40b80(void);
extern void     fn_01e40bb4(void);
extern void     fn_01e40bbc(void);
extern void     fn_01e40be6(void);
extern void     fn_01e40c0a(void);
extern void     fn_01e40df8(void);
extern void     fn_01e40e16(void);
extern void     fn_01e410b0(void);
extern uint32_t fn_01e410ba(void);
extern void     fn_01e417fa(void);

/* Intrusive circular doubly-linked list node */
typedef struct ll_list {
    struct ll_list *next;
    struct ll_list *prev;
} ll_list_t;

typedef struct ll_cb16_node {
    ll_list_t  link;
    void     (*cb)(void);
    uint32_t   param;
} ll_cb16_node_t;

typedef struct ll_cb12_node {
    ll_list_t  link;
    void     (*cb)(void);
} ll_cb12_node_t;

typedef struct ll_adv_cfg {
    uint16_t interval;
    uint16_t event_type;
    uint8_t  ch_count;
    uint8_t  ch_map;
    uint8_t  filter_pol;
    uint8_t  pdu_type;
} ll_adv_cfg_t;

static inline void ll_list_drain_free(ll_list_t *head)
{
    ll_list_t *cur = head->next;
    while (cur != head) {
        ll_list_t *next = cur->next;
        ll_list_t *prev = cur->prev;
        next->prev = prev;
        prev->next = next;
        cur->next = cur;
        cur->prev = cur;
        fn_01e035a6(cur);
        cur = next;
    }
}

static inline void ll_list_append(ll_list_t *head, ll_list_t *node)
{
    ll_list_t *prev = head->prev;
    head->prev = node;
    node->next = head;
    node->prev = prev;
    prev->next = node;
}

/* Forward declarations for mutual calls within Slice 5 */
void fn_01e3fa3c(uint8_t *conn);
void fn_01e3fa52(uint8_t *conn);
void fn_01e3fa68(uint8_t *conn);
void fn_01e3fb4e(uint8_t *conn);
void fn_01e3fd92(uint8_t *conn, uint32_t opcode, const char *fmt, ...);
void fn_01e3fde4(uint8_t *conn);
void fn_01e3fe10(uint8_t *conn, void (*cb)(void), uint32_t opcode,
                 const char *fmt, ...);
uint32_t fn_01e3fe5e(uint32_t subevent, const char *fmt, ...);
void fn_01e3fef8(uint8_t *conn, uint8_t *pdu, uint32_t reason);
void fn_01e3ff48(uint8_t *conn, void (*cb)(void), uint32_t param);
void fn_01e3ff80(uint8_t *conn, void (*cb)(void), uint32_t param);
void fn_01e3ffb8(uint8_t *conn, uint8_t *pdu, uint32_t reason);
void fn_01e3ffee(uint8_t *conn, uint8_t *pdu, uint32_t reason);
void fn_01e40056(uint8_t *conn, uint8_t *pdu, uint32_t reason);
void fn_01e4009e(uint8_t *conn, uint32_t reason);
void fn_01e400da(uint8_t *conn, uint8_t *pdu, uint32_t reason);
void fn_01e40240(uint32_t event_code, uint8_t *conn, uint8_t *pdu);
void fn_01e402d8(uint8_t *conn, uint8_t *pdu);
void fn_01e404dc(uint8_t *conn, const uint16_t *proc_tbl);
void fn_01e40502(uint8_t *conn);
void fn_01e40778(void);
void fn_01e40842(uint8_t *adv);
void fn_01e408a2(uint8_t *dst, uint32_t addr_type);
void fn_01e408c8(void *hw, uint8_t *addr_buf, uint32_t addr_type);
uint32_t fn_01e408e4(uint8_t *adv);

/* =========================================================================
 * Advertising teardown, LL connection timers/free, RPA crypto, LL init
 * ========================================================================= */

/* sub_01e3fa00 (30_text2_tu01.S:5215) — stop and free BLE advertising context */
void fn_01e3fa00(void)
{
    uint8_t **mgr_slot = (uint8_t **)(void *)g_ram_160c;
    uint8_t *mgr = *mgr_slot;
    if (mgr == NULL) {
        return;
    }
    uint8_t *adv = *(uint8_t **)(void *)(mgr + 4);
    if (adv == NULL) {
        return;
    }
    void *hw = *(void **)(void *)adv;
    if (hw != NULL) {
        fn_01e3d0ce(hw);
    }
    void *tmr = *(void **)(void *)(adv + 20);
    if (tmr != NULL) {
        fn_01e035a0(tmr);
        *(void **)(void *)(adv + 20) = NULL;
    }
    fn_01e035a6(adv);

    mgr = *mgr_slot;
    *(void **)(void *)(mgr + 4) = NULL;
    mgr[0] = 0u;
    if (mgr != NULL) {
        fn_01e035a6(mgr);
        *mgr_slot = NULL;
    }
}

/* sub_01e3fa3c (30_text2_tu01.S:5248) — cancel LL procedure response timer */
void fn_01e3fa3c(uint8_t *conn)
{
    void *tmr = *(void **)(void *)(conn + 252);
    if (tmr != NULL) {
        fn_01e035a0(tmr);
        *(void **)(void *)(conn + 252) = NULL;
    }
}

/* sub_01e3fa52 (30_text2_tu01.S:5264) — cancel LL supervision timer */
void fn_01e3fa52(uint8_t *conn)
{
    void *tmr = *(void **)(void *)(conn + 256);
    if (tmr != NULL) {
        fn_01e035a0(tmr);
        *(void **)(void *)(conn + 256) = NULL;
    }
}

/* sub_01e3fa68 (30_text2_tu01.S:5280) — drain queues, unlink & free LL conn */
void fn_01e3fa68(uint8_t *conn)
{
    uint8_t *base = conn + 168;

    fn_02005860();
    ll_list_drain_free((ll_list_t *)(void *)(base + 60));
    fn_02005864();

    fn_02005860();
    ll_list_drain_free((ll_list_t *)(void *)(base + 68));
    fn_02005864();

    fn_02005860();
    ll_list_drain_free((ll_list_t *)(void *)(base + 76));
    fn_02005864();

    ll_list_drain_free((ll_list_t *)(void *)(base + 12));

    void *hw = *(void **)(void *)conn;
    if (hw != NULL) {
        fn_01e3d0ce(hw);
    }

    ll_list_t *entry = (ll_list_t *)(void *)(conn + 52);
    ll_list_t *next = entry->next;
    ll_list_t *prev = entry->prev;
    next->prev = prev;
    prev->next = next;
    entry->next = entry;
    entry->prev = entry;

    uint32_t handle = *(uint16_t *)(void *)base;
    uint16_t *mask = (uint16_t *)(void *)g_ram_4f98;
    *mask = (uint16_t)(*mask & ~(1u << (handle & 15u)));
    g_ram_4f98[2] = (uint8_t)(g_ram_4f98[2] - 1u);

    fn_01e035a6(conn);
}

/* sub_01e3fb4e (30_text2_tu01.S:5381) — locked teardown of one LL connection */
void fn_01e3fb4e(uint8_t *conn)
{
    uint32_t handle = *(uint16_t *)(void *)(conn + 168);
    if (handle == fn_01e410ba()) {
        *(uint16_t *)(void *)g_ram_1608 = 0u;
        *(uint32_t *)(void *)(conn + 328) = 0u;
        void (*cb)(uint32_t) = *(void (**)(uint32_t))(void *)(conn + 332);
        if (cb != NULL) {
            cb(0u);
        }
    }

    (void)rom_os_mutex_pend(g_ram_4f48, 0);
    fn_01e3fa3c(conn);
    fn_01e3fa52(conn);
    *(uint16_t *)(void *)(conn + 112) = 0u;
    conn[76] = 0u;
    *(uint32_t *)(void *)(conn + 72) = 0u;
    fn_01e3fa68(conn);
    (void)rom_os_mutex_post(g_ram_4f48);
}

/* sub_01e3fba4 (30_text2_tu01.S:5420) — full Link Layer teardown */
void fn_01e3fba4(void)
{
    fn_01e3fa00();

    uint8_t *ll = g_ram_4f28;
    if (ll[114] != 0u) {
        ll_list_t *head = (ll_list_t *)(void *)(ll + 116);
        ll_list_t *cur = head->next;
        while (cur != head) {
            ll_list_t *next = cur->next;
            fn_01e3fb4e((uint8_t *)cur - 52);
            cur = next;
        }
    }

    if (*(void **)(void *)(ll + 24) != NULL) {
        fn_01e035b0(ll + 8);
    }

    fn_01e3d1b2();

    void *pool = *(void **)(void *)(ll + 4);
    if (pool != NULL) {
        fn_01e035d4(pool);
    }

    (void)rom_os_mutex_del(ll + 32, 0);
}

/* sub_01e3fbec (30_text2_tu01.S:5455) — BLE RPA hash ah(key, prand) -> out[3] */
void fn_01e3fbec(const void *key, const uint8_t *prand, uint8_t *out)
{
    uint8_t enc[16];
    uint8_t plain[16];

    rom_memset(plain + 3, 0, 13u);
    plain[2] = prand[2];
    plain[0] = prand[0];
    plain[1] = prand[1];

    fn_01e145ac(key, plain, enc);
    rom_memcpy(out, enc, 3u);
}

/* sub_01e3fc2e (30_text2_tu01.S:5489) — generate 6-byte BLE RPA using TRNG + AES */
void fn_01e3fc2e(uint8_t *out, const void *irk)
{
    uint8_t prand[6];
    uint8_t enc[16];
    uint8_t plain[16];

    for (uint32_t i = 0u; i < 6u; i += 2u) {
        prand[i] = (uint8_t)AC632N_RAND->r64l;
        prand[i + 1u] = (uint8_t)AC632N_RAND->r64h;
    }
    prand[2] = (uint8_t)((prand[2] & 0x3Fu) | 0x40u);

    rom_memset(plain + 3, 0, 13u);
    plain[2] = prand[2];
    plain[0] = prand[0];
    plain[1] = prand[1];

    fn_01e145ac(irk, plain, enc);
    rom_memcpy(out, enc, 3u);
    rom_memcpy(out + 3, prand, 3u);
}

/* sub_01e3fca6 (30_text2_tu01.S:5541) — Link Layer subsystem initialization */
void fn_01e3fca6(void)
{
    uint8_t *ll = g_ram_4f28;
    *(void **)(void *)ll = g_ram_4fb0;
    rom_memcpy(ll + 128, emb_01e3f9e0, 5u);
    (void)rom_os_mutex_create(ll + 32);

    ll_list_t *conn_list = (ll_list_t *)(void *)(ll + 116);
    conn_list->next = conn_list;
    conn_list->prev = conn_list;

    uint8_t *cfg = g_ram_163e;
    ll_list_t *l0 = (ll_list_t *)(void *)(cfg + 118);
    l0->next = l0;
    l0->prev = l0;
    ll_list_t *l1 = (ll_list_t *)(void *)(cfg + 130);
    l1->next = l1;
    l1->prev = l1;

    g_ram_1610[0] = 1u;
    g_ram_1614[0] = 1u;
    g_ram_1618[0] = 1u;

    void *pool = fn_01e15360(*(void **)(void *)ll, 512u);
    *(void **)(void *)(ll + 4) = pool;
    if (pool == NULL) {
        fn_0200587e();
    }

    fn_01e3d31c();
    fn_01e153f8(ll + 8, ro_01e378cb, fn_01e40e16, g_ram_154c);

    *(uint16_t *)(void *)(cfg + 6) = 0u;
    *(uint16_t *)(void *)(cfg + 4) = 0u;
    *(uint16_t *)(void *)(cfg + 2) = 0u;
    *(uint16_t *)(void *)(cfg + 0) = 1u;
    *(uint16_t *)(void *)(cfg + 18) = *(const uint16_t *)(const void *)(g_ram_1564 + 16);
    cfg[16] = g_ram_1564[8];
    cfg[30] = 7u;
    *(uint16_t *)(void *)(cfg + 32) = 27u;
}

/* =========================================================================
 * LL Control PDU builders & HCI LE Meta Event / Event formatters
 * ========================================================================= */

/* sub_01e3fd92 (30_text2_tu01.S:5646) — variadic LL control PDU send */
void fn_01e3fd92(uint8_t *conn, uint32_t opcode, const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    uint32_t len = (uint32_t)fn_01e15452(fmt, ap);
    va_end(ap);

    if (len >= 48u) {
        fn_0200587e();
    }

    conn[120] = (uint8_t)opcode;
    uint32_t total;
    if (fmt != NULL) {
        va_start(ap, fmt);
        total = (uint32_t)fn_01e15546(conn + 121, fmt, ap) + 1u;
        va_end(ap);
    } else {
        total = 1u;
    }

    fn_01e3d87a(*(void **)(void *)conn, NULL, NULL, 3u, conn + 120, total);
}

/* sub_01e3fde4 (30_text2_tu01.S:5689) — send LL_START_ENC_REQ (opcode 5) */
void fn_01e3fde4(uint8_t *conn)
{
    conn[120] = 5u;
    fn_01e3d87a(*(void **)(void *)conn, NULL, fn_01e40c0a, 3u, conn + 120, 1u);
}

/* sub_01e3fe10 (30_text2_tu01.S:5713) — variadic LL control PDU send with tx_cb */
void fn_01e3fe10(uint8_t *conn, void (*cb)(void), uint32_t opcode,
                 const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    uint32_t len = (uint32_t)fn_01e15452(fmt, ap);
    va_end(ap);

    if (len >= 48u) {
        fn_0200587e();
    }

    conn[120] = (uint8_t)opcode;
    uint32_t total;
    if (fmt != NULL) {
        va_start(ap, fmt);
        total = (uint32_t)fn_01e15546(conn + 121, fmt, ap) + 1u;
        va_end(ap);
    } else {
        total = 1u;
    }

    fn_01e3d87a(*(void **)(void *)conn, cb, NULL, 3u, conn + 120, total);
}

/* sub_01e3fe5e (30_text2_tu01.S:5754) — variadic HCI LE Meta Event builder */
uint32_t fn_01e3fe5e(uint32_t subevent, const char *fmt, ...)
{
    if (subevent <= 239u) {
        if ((g_ram_1564[7] & 32u) == 0u) {
            return 0u;
        }
        int32_t idx = (int32_t)(subevent - 1u);
        uint8_t mask_byte = g_ram_161c[idx / 8];
        if ((mask_byte & (1u << (idx & 7))) == 0u) {
            return 0u;
        }
    }

    va_list ap;
    va_start(ap, fmt);
    uint32_t len = (uint32_t)fn_01e15452(fmt, ap);
    va_end(ap);

    uint8_t *ll = g_ram_4f28;
    uint8_t *pkt = fn_01e156d8(*(void **)(void *)(ll + 4), len + 3u);
    if (pkt != NULL) {
        pkt[1] = (uint8_t)(len + 1u);
    } else {
        fn_0200587e();
        fn_0200587e();
        pkt = NULL;
    }

    pkt[0] = 62u;
    pkt[2] = (uint8_t)subevent;

    va_start(ap, fmt);
    (void)fn_01e15546(pkt + 3, fmt, ap);
    va_end(ap);

    fn_01e157ba(pkt);
    fn_01e157e4(ll + 8);
    return 1u;
}

/* sub_01e3fef8 (30_text2_tu01.S:5819) — HCI LE Connection Update Complete (subevent 3) */
void fn_01e3fef8(uint8_t *conn, uint8_t *pdu, uint32_t reason)
{
    uint32_t status = 0u;

    switch (reason) {
    case 0u:
        break;
    case 1u:
        if (pdu == NULL) {
            fn_0200587e();
        }
        status = pdu[21];
        break;
    case 2u:
        if (pdu == NULL) {
            fn_0200587e();
        }
        status = pdu[22];
        break;
    case 3u:
        status = 26u;
        break;
    default:
        fn_0200587e();
        break;
    }

    (void)fn_01e3fe5e(3u, ro_01e378d6,
                      status,
                      (uint32_t)*(uint16_t *)(void *)(conn + 168),
                      (uint32_t)*(uint16_t *)(void *)(conn + 30),
                      (uint32_t)*(uint16_t *)(void *)(conn + 32),
                      (uint32_t)*(uint16_t *)(void *)(conn + 34));
}

/* sub_01e3ff48 (30_text2_tu01.S:5869) — enqueue instant callback onto conn+236 */
void fn_01e3ff48(uint8_t *conn, void (*cb)(void), uint32_t param)
{
    ll_cb16_node_t *node = (ll_cb16_node_t *)fn_01e1582e(16u);
    if (node != NULL) {
        fn_02005860();
        node->cb = cb;
        node->param = param;
        ll_list_append((ll_list_t *)(void *)(conn + 236), &node->link);
    } else {
        fn_0200587e();
        fn_02005860();
    }
    fn_02005864();
}

/* sub_01e3ff80 (30_text2_tu01.S:5900) — enqueue instant callback onto conn+244 */
void fn_01e3ff80(uint8_t *conn, void (*cb)(void), uint32_t param)
{
    ll_cb16_node_t *node = (ll_cb16_node_t *)fn_01e1582e(16u);
    if (node != NULL) {
        fn_02005860();
        node->cb = cb;
        node->param = param;
        ll_list_append((ll_list_t *)(void *)(conn + 244), &node->link);
    } else {
        fn_0200587e();
        fn_02005860();
    }
    fn_02005864();
}

/* sub_01e3ffb8 (30_text2_tu01.S:5931) — HCI LE Read Remote Used Features Complete */
void fn_01e3ffb8(uint8_t *conn, uint8_t *pdu, uint32_t reason)
{
    uint32_t status = 0u;

    if (reason == 0u) {
        status = 0u;
    } else if (reason == 3u) {
        status = 26u;
    } else {
        fn_0200587e();
    }

    (void)fn_01e3fe5e(4u, ro_01e378dc,
                      status,
                      (uint32_t)*(uint16_t *)(void *)(conn + 168),
                      (pdu != NULL) ? (void *)(pdu + 21) : NULL);
}

/* sub_01e3ffee (30_text2_tu01.S:5965) — HCI Encryption Change event (event 8) */
void fn_01e3ffee(uint8_t *conn, uint8_t *pdu, uint32_t reason)
{
    if (g_ram_1564[145] != 0u) {
        return;
    }

    uint32_t status = 0u;
    switch (reason) {
    case 0u:
        break;
    case 1u:
        (void)fn_01e3daea(*(void **)(void *)conn, 17, 0u);
        status = pdu[21];
        break;
    case 2u:
        (void)fn_01e3daea(*(void **)(void *)conn, 17, 0u);
        status = pdu[22];
        break;
    case 3u:
        status = 26u;
        break;
    case 4u:
        status = 34u;
        break;
    default:
        fn_0200587e();
        break;
    }

    uint32_t enc_enabled = (conn[67] != 0u) ? 1u : 0u;
    fn_01e3cbc6(8u, ro_01e378f4,
                status,
                (uint32_t)*(uint16_t *)(void *)(conn + 168),
                enc_enabled);
}

/* sub_01e40056 (30_text2_tu01.S:6024) — HCI Encryption Key Refresh Complete (event 48) */
void fn_01e40056(uint8_t *conn, uint8_t *pdu, uint32_t reason)
{
    uint32_t status = 0u;

    switch (reason) {
    case 0u:
        break;
    case 1u:
        if (pdu == NULL) {
            fn_0200587e();
        }
        status = pdu[21];
        break;
    case 2u:
        if (pdu == NULL) {
            fn_0200587e();
        }
        status = pdu[22];
        break;
    case 3u:
        status = 26u;
        break;
    case 4u:
        status = 34u;
        break;
    default:
        fn_0200587e();
        break;
    }

    fn_01e3cbc6(48u, ro_01e378f8,
                status,
                (uint32_t)*(uint16_t *)(void *)(conn + 168));
}

/* sub_01e4009e (30_text2_tu01.S:6071) — mark LL conn disconnected & emit HCI event 5 */
void fn_01e4009e(uint8_t *conn, uint32_t reason)
{
    if (conn[60] == 8u) {
        return;
    }
    uint32_t handle_lo = conn[168];
    conn[60] = 8u;
    conn[313] = (uint8_t)reason;
    fn_01e157e4(g_ram_4f30);
    fn_01e3cbc6(5u, ro_01e378f4, 0u, handle_lo, reason);
}

/* =========================================================================
 * LL Control-PDU Procedure State Machine & HCI Command Dispatch
 * ========================================================================= */

/* sub_01e400da (30_text2_tu01.S:6098) — complete active LL procedure */
void fn_01e400da(uint8_t *conn, uint8_t *pdu, uint32_t reason)
{
    uint32_t idx = conn[112];
    uint8_t *slot = conn + (idx << 3);
    uint32_t step = slot[76];
    const uint16_t *tbl = *(const uint16_t **)(void *)(slot + 72);
    uint16_t entry = tbl[step];

    if ((entry & 0xFFu) != 255u) {
        uint32_t i = step + 1u;
        do {
            entry = tbl[i & 0xFFu];
            i++;
        } while ((entry & 0xFFu) != 255u);
        (void)fn_01e3daea(*(void **)(void *)conn, 17, 0u);
        (void)fn_01e3daea(*(void **)(void *)conn, 18, 0u);
    }

    uint32_t proc_id = (uint32_t)entry >> 8;
    switch (proc_id) {
    case 0u:
    case 1u:
        fn_01e3fef8(conn, pdu, reason);
        break;
    case 2u: {
        uint32_t instant = *(uint16_t *)(void *)(conn + 170);
        (void)fn_01e3daea(*(void **)(void *)conn, 4, instant, 0u);
        fn_01e3ff48(conn, fn_01e40b80, instant - 1u);
        fn_01e3ff80(conn, fn_01e40bb4, instant);
        break;
    }
    case 5u: {
        uint32_t instant = *(uint16_t *)(void *)(conn + 170);
        (void)fn_01e3daea(*(void **)(void *)conn, 4, instant, 1u);
        fn_01e3ff48(conn, fn_01e40bbc, instant - 1u);
        break;
    }
    case 6u:
    case 7u:
        fn_01e3ffb8(conn, pdu, reason);
        break;
    case 8u: {
        uint32_t status = reason;
        if (reason == 0u) {
            status = 0u;
        } else if (reason == 4u) {
            status = 34u;
        } else {
            fn_0200587e();
        }
        uint32_t handle = *(uint16_t *)(void *)(conn + 168);
        const uint8_t *payload = pdu + 21;
        uint32_t vers = payload[0];
        uint32_t comp = fn_01e157ac(payload, 1u);
        uint32_t subvers = fn_01e157ac(payload, 3u);
        fn_01e3cbc6(12u, ro_01e378ff, status, handle, vers, comp, subvers);
        break;
    }
    case 9u:
    case 11u:
        (void)fn_01e3daea(*(void **)(void *)conn, 17, 0u);
        fn_01e3ffee(conn, pdu, reason & 0xFFu);
        break;
    case 10u:
    case 12u:
        (void)fn_01e3daea(*(void **)(void *)conn, 17, 0u);
        fn_01e40056(conn, pdu, reason & 0xFFu);
        break;
    case 14u: {
        uint32_t status = reason;
        if (reason == 0u) {
            status = 22u;
        } else if (reason == 4u) {
            status = 34u;
        } else {
            fn_0200587e();
        }
        fn_01e4009e(conn, status & 0xFFu);
        break;
    }
    default:
        break;
    }

    *(const uint16_t **)(void *)(slot + 72) = NULL;
    uint8_t cur_idx = conn[112];
    conn[112] = (cur_idx == 4u) ? 0u : (uint8_t)(cur_idx + 1u);
}

/* sub_01e40240 (30_text2_tu01.S:6269) — advance LL procedure step on TX/RX event */
void fn_01e40240(uint32_t event_code, uint8_t *conn, uint8_t *pdu)
{
    uint32_t idx = conn[112];
    uint8_t *slot = conn + (idx << 3);
    const uint16_t *tbl = *(const uint16_t **)(void *)(slot + 72);
    if (tbl == NULL) {
        return;
    }

    uint32_t step;
    uint16_t expected;

    if (event_code == 16397u) {
        fn_01e3fa3c(conn);
        fn_01e400da(conn, pdu, 1u);
        return;
    }

    if (event_code == 16391u || event_code == 16401u) {
        uint8_t prev_step = (uint8_t)(slot[76] - 1u);
        uint8_t rejected_op = pdu[21];
        slot[76] = prev_step;
        step = prev_step;
        expected = tbl[prev_step];
        if (rejected_op == (uint8_t)expected) {
            fn_01e3fa3c(conn);
            uint32_t reason = (event_code == 16401u) ? 2u : 3u;
            fn_01e400da(conn, pdu, reason);
            return;
        }
    } else {
        step = slot[76];
        expected = tbl[step];
    }

    if ((uint32_t)expected != event_code) {
        return;
    }

    uint8_t next_step = (uint8_t)(step + 1u);
    slot[76] = next_step;
    if ((uint8_t)tbl[next_step] == 255u) {
        fn_01e3fa3c(conn);
        fn_01e400da(conn, pdu, 0u);
    }
}

/* sub_01e402d8 (30_text2_tu01.S:6338) — execute current TX step of LL procedure */
void fn_01e402d8(uint8_t *conn, uint8_t *pdu)
{
    uint32_t idx = conn[112];
    uint8_t *slot = conn + (idx << 3);
    const uint16_t *tbl = *(const uint16_t **)(void *)(slot + 72);
    if (tbl == NULL) {
        return;
    }

    uint32_t step = slot[76];
    uint16_t entry = tbl[step];
    if ((entry >> 14) != 0u) {
        return;
    }

    uint32_t op = entry & 0xFFu;
    switch (op) {
    case 2u: {
        uint8_t *target = (uint8_t *)(uintptr_t)fn_01e3fd54(
            *(const uint16_t *)(const void *)(g_ram_1564 + 158));
        if (target != NULL) {
            fn_01e3fd92(target, 2u, ro_01e37ff3, (uint32_t)g_ram_1564[160]);
        }
        break;
    }
    case 5u: {
        uint8_t *target = (uint8_t *)(uintptr_t)fn_01e3fd54(
            *(const uint16_t *)(const void *)(g_ram_161c + 122));
        if (target != NULL) {
            uint8_t iv[8];
            uint8_t skd[16];
            uint8_t enc_sk[16];

            for (uint32_t i = 0u; i < 8u; i++) {
                iv[i] = target[220u + i];
            }
            (void)fn_01e3daea(*(void **)(void *)target, 0, iv);

            for (uint32_t i = 0u; i < 16u; i++) {
                skd[i] = target[204u + i];
            }
            rom_memcpy(target + 188, g_ram_161c + 124, 16u);
            fn_01e145ac(target + 188, skd, enc_sk);

            for (uint32_t i = 0u; i < 16u; i++) {
                skd[15u - i] = enc_sk[i];
            }
            (void)fn_01e3daea(*(void **)(void *)target, 1, skd);
            fn_01e3fde4(target);
        }
        break;
    }
    case 8u: {
        uint8_t *target = (uint8_t *)(uintptr_t)fn_01e3fd54(
            *(const uint16_t *)(const void *)(g_ram_161c + 92));
        if (target != NULL) {
            uint32_t tx_op = (target[61] == 1u) ? 14u : 8u;
            fn_01e3fd92(target, tx_op, ro_01e37923, g_ram_161c + 34);
        }
        break;
    }
    case 12u: {
        uint8_t *target = (uint8_t *)(uintptr_t)fn_01e3fd54(
            *(const uint16_t *)(const void *)(g_ram_1564 + 156));
        if (target != NULL) {
            fn_01e3fd92(target, 12u, ro_01e37901,
                        (uint32_t)g_ram_161c[50],
                        (uint32_t)*(const uint16_t *)(const void *)(g_ram_161c + 52),
                        (uint32_t)*(const uint16_t *)(const void *)(g_ram_161c + 54));
        }
        break;
    }
    case 24u: {
        uint32_t lat = *(uint16_t *)(void *)(conn + 32);
        uint32_t evt_cnt = *(uint16_t *)(void *)(conn + 64);
        uint32_t offset = (lat != 0u) ? (lat * 6u) : (AC632N_RAND->r64l & 3u);
        uint32_t m_to_s = conn[310];
        uint32_t s_to_m = conn[311];
        uint32_t any_change = m_to_s | s_to_m;
        uint16_t instant = (any_change != 0u) ? (uint16_t)(evt_cnt + offset + 6u) : 0u;
        *(uint16_t *)(void *)(conn + 170) = instant;
        fn_01e3fe10(conn,
                    (any_change != 0u) ? fn_01e410b0 : NULL,
                    24u,
                    ro_01e37919,
                    m_to_s,
                    (any_change != 0u) ? s_to_m : 0u,
                    (uint32_t)instant);
        break;
    }
    case 72u: {
        uint8_t *target = (uint8_t *)(uintptr_t)fn_01e3fd54(1u);
        if (target != NULL) {
            fn_01e3fd92(target, 72u, ro_01e3790e, 15u, 1u, 0u);
        }
        break;
    }
    default:
        break;
    }

    fn_01e40240(op, conn, pdu);
}

/* sub_01e404dc (30_text2_tu01.S:6541) — enqueue LL procedure table & kick TX */
void fn_01e404dc(uint8_t *conn, const uint16_t *proc_tbl)
{
    uint32_t wr = conn[113];
    uint8_t *slot = conn + (wr << 3);
    *(const uint16_t **)(void *)(slot + 72) = proc_tbl;
    slot[76] = 0u;

    uint8_t cur_wr = conn[113];
    conn[113] = (cur_wr == 4u) ? 0u : (uint8_t)(cur_wr + 1u);
    fn_01e402d8(conn, NULL);
}

/* sub_01e40502 (30_text2_tu01.S:6565) — arm 40s (0x9c40 ms) LL response timer */
void fn_01e40502(uint8_t *conn)
{
    if (*(void **)(void *)(conn + 252) != NULL) {
        fn_01e3fa3c(conn);
    }
    void *tmr = fn_01e1583e(0x9c40u, fn_01e40df8);
    *(void **)(void *)(conn + 252) = tmr;
    if (tmr == NULL) {
        fn_0200587e();
        tmr = *(void **)(void *)(conn + 252);
    }
    fn_01e15846(tmr, conn);
}

/* sub_01e40536 (30_text2_tu01.S:6591) — HCI command dispatcher for LL procedures */
uint32_t fn_01e40536(uint32_t opcode, uint8_t *params)
{
    uint32_t ogf = opcode & 0xFC00u;
    uint32_t cmd = (ogf == 0x2000u || ogf == 0xF800u)
                       ? (opcode & 0xFFFF03FFu)
                       : opcode;

    switch (cmd) {
    case 19u: {
        uint32_t handle = (uint32_t)params[0] | ((uint32_t)params[1] << 8);
        uint8_t *conn = (uint8_t *)(uintptr_t)fn_01e3fd54(handle);
        if (conn == NULL) {
            return 2u;
        }
        if ((conn[60] & 0xFEu) != 6u) {
            return 12u;
        }
        rom_memcpy(g_ram_161c + 73, params, 14u);
        if (conn[61] == 1u) {
            fn_0200587e();
            return 0u;
        }
        if ((*(uint16_t *)(void *)(conn + 116) & 32771u) != 0u) {
            return 0u;
        }
        if (fn_01e3fd84((uint32_t *)(void *)conn) == 0u) {
            return 0u;
        }
        fn_01e404dc(conn, (const uint16_t *)(const void *)emb_01e3f9a4);
        return 0u;
    }
    case 22u: {
        uint16_t handle = (uint16_t)((uint32_t)params[0] | ((uint32_t)params[1] << 8));
        uint8_t *conn = (uint8_t *)(uintptr_t)fn_01e3fd54(handle);
        if (conn == NULL) {
            return 2u;
        }
        *(uint16_t *)(void *)(g_ram_161c + 92) = handle;
        if (conn[61] == 1u) {
            fn_0200587e();
            return 0u;
        }
        fn_01e404dc(conn, (const uint16_t *)(const void *)emb_01e3f998);
        return 0u;
    }
    case 25u: {
        uint32_t handle = (uint32_t)params[0] | ((uint32_t)params[1] << 8);
        uint8_t *conn = (uint8_t *)(uintptr_t)fn_01e3fd54(handle);
        if (conn == NULL) {
            return 2u;
        }
        if (conn[61] == 1u) {
            fn_0200587e();
        }
        rom_memcpy(g_ram_161c + 94, params, 28u);
        fn_01e40502(conn);
        const uint8_t *tbl = (conn[67] != 0u) ? emb_01e3f9b0 : emb_01e3f9c4;
        fn_01e404dc(conn, (const uint16_t *)(const void *)tbl);
        return 0u;
    }
    case 26u: {
        uint32_t handle = (uint32_t)params[0] | ((uint32_t)params[1] << 8);
        uint8_t *conn = (uint8_t *)(uintptr_t)fn_01e3fd54(handle);
        if (conn == NULL) {
            return 2u;
        }
        if (conn[61] != 1u) {
            fn_0200587e();
        }
        rom_memcpy(g_ram_161c + 122, params, 18u);
        const uint8_t *tbl = (conn[67] != 0u) ? emb_01e3f9d0 : emb_01e3f9d8;
        fn_01e404dc(conn, (const uint16_t *)(const void *)tbl);
        return 0u;
    }
    case 27u: {
        uint32_t handle = (uint32_t)params[0] | ((uint32_t)params[1] << 8);
        uint8_t *conn = (uint8_t *)(uintptr_t)fn_01e3fd54(handle);
        if (conn == NULL) {
            return 2u;
        }
        if (conn[61] != 1u) {
            fn_0200587e();
        }
        (void)fn_01e3daea(*(void **)(void *)conn, 17, 0u);
        fn_01e3fd92(conn, 13u, ro_01e37ff3, 6u);
        return 0u;
    }
    case 131u: {
        if (params == NULL) {
            fn_0200587e();
        }
        uint32_t handle = (uint32_t)params[0] | ((uint32_t)params[1] << 8);
        uint8_t *conn = (uint8_t *)(uintptr_t)fn_01e3fd54(handle);
        if (conn == NULL) {
            return 2u;
        }
        fn_01e3fd92(conn, 68u, ro_01e37ff3, (uint32_t)params[2]);
        return 0u;
    }
    case 132u: {
        uint32_t handle = *(const uint16_t *)(const void *)params;
        uint8_t *conn = (uint8_t *)(uintptr_t)fn_01e3fd54(handle);
        if (conn == NULL) {
            return 2u;
        }
        uint32_t arg = *(const uint16_t *)(const void *)(params + 2);
        (void)fn_01e3daea(*(void **)(void *)conn, 23, arg);
        return 0u;
    }
    case 1030u: {
        uint32_t handle = (uint32_t)params[0] | ((uint32_t)params[1] << 8);
        uint8_t *conn = (uint8_t *)(uintptr_t)fn_01e3fd54(handle);
        if (conn == NULL) {
            return 2u;
        }
        if ((conn[60] & 0xFEu) != 6u) {
            return 0u;
        }
        fn_01e40502(conn);
        rom_memcpy(g_ram_1564 + 158, params, 3u);
        fn_01e404dc(conn, (const uint16_t *)(const void *)emb_01e3f99e);
        return 0u;
    }
    case 1053u: {
        uint32_t handle = (uint32_t)params[0] | ((uint32_t)params[1] << 8);
        uint8_t *conn = (uint8_t *)(uintptr_t)fn_01e3fd54(handle);
        if (conn == NULL) {
            return 2u;
        }
        fn_01e40502(conn);
        *(uint16_t *)(void *)(g_ram_1564 + 156) =
            (uint16_t)((uint32_t)params[0] | ((uint32_t)params[1] << 8));
        fn_01e404dc(conn, (const uint16_t *)(const void *)emb_01e3f9aa);
        return 0u;
    }
    default:
        return 1u;
    }
}

/* =========================================================================
 * BLE Advertising Control & ACL TX Fragmentation
 * ========================================================================= */

/* sub_01e40778 (30_text2_tu01.S:6815) — lazy-alloc advertising manager */
void fn_01e40778(void)
{
    void **slot = (void **)(void *)g_ram_160c;
    if (*slot == NULL) {
        void *p = fn_01e1582e(40u);
        *slot = p;
        if (p == NULL) {
            fn_0200587e();
        }
    }
}

/* sub_01e40794 (30_text2_tu01.S:6833) — store LE advertising parameters */
void fn_01e40794(const void *params)
{
    uint8_t *mgr = *(uint8_t **)(void *)g_ram_160c;
    if (mgr == NULL) {
        fn_01e40778();
        mgr = *(uint8_t **)(void *)g_ram_160c;
    }
    if (mgr[0] == 0u) {
        rom_memcpy(g_ram_51b4, params, 15u);
    }
}

/* sub_01e407ba (30_text2_tu01.S:6856) — store & push LE advertising data */
void fn_01e407ba(const uint8_t *data)
{
    uint8_t *mgr = *(uint8_t **)(void *)g_ram_160c;
    if (mgr == NULL) {
        fn_01e40778();
        mgr = *(uint8_t **)(void *)g_ram_160c;
    }
    uint8_t *adv = *(uint8_t **)(void *)(mgr + 4);

    rom_memset(g_ram_51c3, 0, 32u);
    g_ram_51c3[0] = data[0];
    rom_memcpy(g_ram_51c3 + 1, data + 1, (size_t)data[0]);

    if (adv != NULL) {
        void *hw = *(void **)(void *)adv;
        if (hw != NULL) {
            (void)fn_01e3daea(hw, 21, data);
        }
    }
}

/* sub_01e407fe (30_text2_tu01.S:6891) — store & push LE scan response data */
void fn_01e407fe(const uint8_t *data)
{
    uint8_t *mgr = *(uint8_t **)(void *)g_ram_160c;
    if (mgr == NULL) {
        fn_01e40778();
        mgr = *(uint8_t **)(void *)g_ram_160c;
    }
    uint8_t *adv = *(uint8_t **)(void *)(mgr + 4);

    rom_memset(g_ram_51e3, 0, 32u);
    g_ram_51e3[0] = data[0];
    rom_memcpy(g_ram_51e3 + 1, data + 1, (size_t)data[0]);

    if (adv != NULL) {
        void *hw = *(void **)(void *)adv;
        if (hw != NULL) {
            (void)fn_01e3daea(hw, 22, data);
        }
    }
}

/* sub_01e40842 (30_text2_tu01.S:6926) — configure directed adv peer address */
void fn_01e40842(uint8_t *adv)
{
    void *mgr = *(void **)(void *)g_ram_160c;
    if (mgr == NULL) {
        fn_0200587e();
    }

    uint8_t adv_type = g_ram_51b4[4];
    if (adv_type != 4u && adv_type != 1u) {
        return;
    }

    adv[11] = g_ram_51b4[6];
    rom_memcpy(adv + 12, g_ram_51b4 + 7, 6u);
    if (mgr == NULL) {
        fn_0200587e();
    }

    uint32_t own_addr_type = g_ram_51b4[5];
    uint32_t peer_type;
    if ((own_addr_type & 0xFEu) == 2u) {
        adv[11] = (uint8_t)own_addr_type;
        peer_type = own_addr_type;
    } else {
        peer_type = adv[11];
    }

    (void)fn_01e3daea(*(void **)(void *)adv, 3, peer_type, adv + 12);
    (void)fn_01e3daea(*(void **)(void *)adv, 9, (uint32_t)adv[11], adv + 12);
}

/* sub_01e408a2 (30_text2_tu01.S:6974) — fill local address (type + 6 B) */
void fn_01e408a2(uint8_t *dst, uint32_t addr_type)
{
    dst[0] = (uint8_t)addr_type;
    if (addr_type > 3u) {
        return;
    }
    const uint8_t *src = ((addr_type & 1u) != 0u) ? (g_ram_1624 + 6) : g_ram_1624;
    rom_memcpy(dst + 1, src, 6u);
}

/* sub_01e408c8 (30_text2_tu01.S:7003) — populate & apply local address to LL HW */
void fn_01e408c8(void *hw, uint8_t *addr_buf, uint32_t addr_type)
{
    fn_01e408a2(addr_buf, addr_type);
    (void)fn_01e3daea(hw, 2, (uint32_t)addr_buf[0], addr_buf + 1);
}

/* sub_01e408e4 (30_text2_tu01.S:7022) — build adv config & program baseband */
uint32_t fn_01e408e4(uint8_t *adv)
{
    ll_adv_cfg_t cfg;
    cfg.interval = 0u;
    cfg.event_type = 0u;
    cfg.pdu_type = 0u;

    uint8_t ch_map = g_ram_51b4[13];
    cfg.ch_map = ch_map;

    uint8_t ch_cnt = 0u;
    for (uint32_t bit = 0u; bit < 3u; bit++) {
        if ((ch_map & (1u << bit)) != 0u) {
            ch_cnt++;
        }
    }
    cfg.ch_count = ch_cnt;
    cfg.filter_pol = g_ram_51b4[14];

    uint16_t min_int = (uint16_t)((uint32_t)g_ram_51b4[0] | ((uint32_t)g_ram_51b4[1] << 8));
    uint16_t max_int = (uint16_t)((uint32_t)g_ram_51b4[2] | ((uint32_t)g_ram_51b4[3] << 8));
    uint32_t adv_type = g_ram_51b4[4];

    switch (adv_type) {
    case 0u:
        cfg.interval = max_int;
        cfg.event_type = 2u;
        cfg.pdu_type = 0u;
        break;
    case 1u: {
        cfg.interval = 6u;
        cfg.event_type = 2u;
        cfg.pdu_type = 1u;
        cfg.filter_pol = 0u;
        void *tmr = fn_01e1583e(1280u, fn_01e417fa);
        *(void **)(void *)(adv + 20) = tmr;
        if (tmr == NULL) {
            fn_0200587e();
            tmr = *(void **)(void *)(adv + 20);
        }
        fn_01e15846(tmr, adv);
        fn_01e40842(adv);
        break;
    }
    case 2u:
        cfg.interval = max_int;
        cfg.event_type = 2u;
        cfg.pdu_type = 6u;
        break;
    case 3u:
        cfg.interval = max_int;
        cfg.event_type = 1u;
        cfg.pdu_type = 2u;
        break;
    case 4u:
        cfg.interval = min_int;
        cfg.event_type = 3u;
        cfg.pdu_type = 1u;
        cfg.filter_pol = 0u;
        fn_01e40842(adv);
        break;
    default:
        break;
    }

    if (*(void **)(void *)g_ram_160c == NULL) {
        fn_0200587e();
    }

    fn_01e408c8(*(void **)(void *)adv, adv + 4, (uint32_t)g_ram_51b4[5]);

    if (g_ram_51c3[0] != 0u) {
        (void)fn_01e3daea(*(void **)(void *)adv, 21, g_ram_51c3);
    }
    if (g_ram_51e3[0] != 0u) {
        (void)fn_01e3daea(*(void **)(void *)adv, 22, g_ram_51e3);
    }

    return (fn_01e3e472(*(void **)(void *)adv, &cfg) != 0u) ? 3u : 0u;
}

/* sub_01e40a28 + absorbed Cluster 9 sub_01e40a3e (30_text2_tu01.S:7156-7195) */
void fn_01e40a28(void)
{
    uint8_t **mgr_slot = (uint8_t **)(void *)g_ram_160c;
    uint8_t *mgr = *mgr_slot;
    if (mgr == NULL) {
        fn_01e40778();
        mgr = *mgr_slot;
    }
    if (*(void **)(void *)(mgr + 4) != NULL) {
        return;
    }

    uint8_t *adv = (uint8_t *)fn_01e1582e(24u);
    if (adv == NULL) {
        return;
    }

    mgr = *mgr_slot;
    *(void **)(void *)(mgr + 4) = adv;

    void *hw = fn_01e3e1b8();
    *(void **)(void *)adv = hw;
    if (hw == NULL) {
        return;
    }

    fn_01e3e2ea(*(void **)hw, adv, emb_01e3f9e8);
    if (fn_01e408e4(adv) != 0u) {
        return;
    }

    mgr = *mgr_slot;
    mgr[0] = 1u;
}
void fn_01e40a3e(void) __attribute__((alias("fn_01e40a28")));

/* sub_01e40a70 (30_text2_tu01.S:7202) — fragment & queue ACL TX packet */
void fn_01e40a70(uint32_t handle, uint8_t *acl_pkt, int32_t len)
{
    (void)rom_os_mutex_pend(g_ram_4f48, 0);

    uint8_t *conn = (uint8_t *)(uintptr_t)fn_01e3fd54(handle);
    if (conn != NULL) {
        uint32_t hdr_hi = acl_pkt[1];
        uint8_t *tx_node = (uint8_t *)fn_01e1582e(12u);
        if (tx_node == NULL) {
            fn_0200587e();
        }
        tx_node[8] = 0u;

        uint32_t target_mtu = *(uint16_t *)(void *)(conn + 292);
        uint32_t active_mtu = *(uint16_t *)(void *)(conn + 308);
        ll_list_t *tx_list = (ll_list_t *)(void *)(conn + 180);

        if (target_mtu != active_mtu) {
            while (tx_list->next != tx_list) {
                rom_os_time_dly(1u);
            }
            *(uint16_t *)(void *)(conn + 308) = (uint16_t)target_mtu;
        }

        uint8_t *payload = acl_pkt + 4;
        do {
            uint32_t frag = (len > (int32_t)target_mtu) ? target_mtu : (uint32_t)len;
            uint32_t frag_u8 = frag & 0xFFu;
            uint32_t llid = ((hdr_hi & 16u) == 0u && tx_node[8] == 0u) ? 2u : 1u;

            fn_01e3e680(*(void **)(void *)conn, llid, payload, frag_u8, target_mtu);
            tx_node[8] = (uint8_t)(tx_node[8] + 1u);
            len -= (int32_t)frag_u8;
            payload += frag_u8;
        } while (len != 0);

        fn_02005860();
        ll_list_append(tx_list, (ll_list_t *)(void *)tx_node);
        fn_02005864();
    }

    (void)rom_os_mutex_post(g_ram_4f48);
}

/* sub_01e40b48 (30_text2_tu01.S:7304) — enqueue fn_01e40be6 callback onto conn+228 */
void fn_01e40b48(uint8_t *conn)
{
    ll_cb12_node_t *node = (ll_cb12_node_t *)fn_01e1582e(12u);
    if (node != NULL) {
        fn_02005860();
        node->cb = fn_01e40be6;
        ll_list_append((ll_list_t *)(void *)(conn + 228), &node->link);
    } else {
        fn_0200587e();
        fn_02005860();
    }
    fn_02005864();
}

#else
typedef int tk5_ble_ll_pdu_host_stub_t;
#endif /* !TK5_HOST_TEST */
