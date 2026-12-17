/* TK5 JieLi BTstack L2CAP Signaling, HCI Connection Pool & Main Task Loop
 * (Slice 5 of asm/reloc/10_text1_tu11.S).
 *
 * Dissolves 26 gates (~1,150 insns):
 *   fn_01e2c9a6 (alias tk5_fatfs_slot_walk_c9a6, + absorbed fn_01e2c9e8),
 *   fn_01e2c9f0,
 *   fn_01e2ca0e (alias tk5_fatfs_u64_shr),
 *   fn_01e2ca72 (alias tk5_fatfs_mode_tail),
 *   fn_01e2caf6 (alias tk5_fatfs_nibble_mode_probe),
 *   fn_01e2cb30, fn_01e2cd2e, fn_01e2cd44, fn_01e2ce6e, fn_01e2cece,
 *   fn_01e2cf58, fn_01e2cfc2,
 *   fn_01e2d07e (+ absorbed fn_01e2d0b6),
 *   fn_01e2d0d6 (+ absorbed fn_01e2d0e4),
 *   fn_01e2d0e8, fn_01e2d10a,
 *   fn_01e2d120 (+ absorbed fn_01e2d1ba),
 *   fn_01e2d1c8, fn_01e2d21a, fn_01e2df84, fn_01e2e008, fn_01e2e4c4.
 */

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

/* Embedded rodata tables in asm/reloc/10_text1_tu11.S */
extern const uint8_t     emb_01e2bf44[];
extern const char *const emb_01e2bf4c[];

/* Weak optional btstack idle hook (stock __weak_undef_0 / 02000000) */
extern void __weak_undef_0(void) __attribute__((weak));

/* External C / asm callees */
extern void     fn_0200587e(void);
extern void     fn_01e144a2(void);
extern uint32_t fn_01e2bfc4(const void *buf, uint32_t pos);
extern uint32_t fn_01e2bfd2(void *iter);
extern void    *fn_01e2bfee(void *iter);
extern uint8_t *fn_01e2c00e(uint32_t handle);
extern void     fn_01e2c2ec(void *list_head, void *node);
extern void     fn_01e2c7da(const void *addr, uint32_t status,
                            uint32_t substate);
extern void     fn_01e2cac4(void *list_head, void *node);
extern void     fn_01e2cad8(void *node);
extern void     fn_01e2ceac(void *conn);
extern void     fn_01e2cf44(void *list_head, void *node);
extern void     fn_01e2cfb2(void *buf, uint32_t pos, uint32_t val);
extern void     fn_01e2d3a4(void *ch, uint32_t arg);
extern void     fn_01e2d428(void);
extern void     fn_01e2dafa(uint32_t pkt_type, const void *pkt, uint32_t len);
extern void     fn_01e2e6aa(uint32_t unused0, uint32_t pkt_type,
                            uint32_t unused2, const uint8_t *pkt,
                            uint32_t pkt_len);
extern void     fn_01e2f0f0(void);
extern void     fn_01e2f984(uint32_t flag);
extern void     fn_01e31b92(void);
extern void    *fn_01e32b3a(uint32_t size);
extern void     fn_01e33b00(void *cbuf, void *mem, uint32_t size);
extern int32_t  fn_01e35320(uint32_t id, const void *buf, uint32_t len);
extern int32_t  fn_01e353b8(uint32_t id, void *buf, uint32_t len);
extern void     fn_01e3cae6(const void *pkt, uint32_t len);
extern void     fn_01e41a8a(void *addr_out);
extern void     fn_01e41a9a(void);
extern uint32_t fn_01e41ab2(void);
extern uint32_t fn_01e41abe(void);
extern void     fn_01e41aca(void *type_out, void *addr_out);
extern void     fn_01e41af6(uint32_t handle, uint32_t min_i, uint32_t max_i,
                            uint32_t lat, uint32_t sup, uint32_t ce_min,
                            uint32_t ce_max);
extern void     fn_01e41b26(void *acl_buf);

void fn_01e2e4c4(uint32_t a0, uint32_t a1, const uint8_t *pkt, uint32_t len);

/* sub_01e2c9a6 (10_text1_tu11.S:1699, absorbing fn_01e2c9e8) — ACL credits */
int32_t fn_01e2c9a6(uint32_t addr_type)
{
    uint8_t *hci = g_ram_1fc0;
    uint32_t used = 0u;
    for (uint8_t *c = *(uint8_t **)(void *)hci; c != NULL;
         c = *(uint8_t **)(void *)c) {
        if (*(const uint32_t *)(const void *)(c + 12u) != 255u) {
            used += c[1238];
        }
    }
    uint32_t limit = hci[538];
    int32_t avail = 0;
    if (limit != 0u) {
        avail = (int32_t)limit - (int32_t)used;
        if (avail < 0) {
            return 0;
        }
    }
    if (addr_type == 254u) {
        return 0;
    }
    if (addr_type == 255u) {
        return 1;
    }
    return (limit == 0u) ? 1 : avail;
}
int32_t tk5_fatfs_slot_walk_c9a6(uint32_t addr_type)
    __attribute__((alias("fn_01e2c9a6")));

/* sub_01e2c9f0 (10_text1_tu11.S:1747) — can send any LE ACL packet */
uint32_t fn_01e2c9f0(void)
{
    if (g_ram_1fc0[533] != 0u) {
        return 0u;
    }
    return (fn_01e2c9a6(0u) > 0) ? 1u : 0u;
}

/* sub_01e2ca0e (10_text1_tu11.S:1766) — notify fixed-channel can-send-now */
void fn_01e2ca0e(void)
{
    uint8_t *slot = g_ram_220c;
    for (uint32_t i = 0u; i < 3u; i++, slot += 8u) {
        typedef void (*cb_t)(uint32_t, uint32_t, const uint8_t *, uint32_t);
        cb_t cb = (cb_t)(*(const uintptr_t *)(const void *)(slot - 4u));
        if (cb == NULL || slot[0] == 0u) {
            continue;
        }
        if (i == 2u) {
            return;
        }
        if (fn_01e2c9f0() == 0u) {
            continue;
        }
        slot[0] = 0u;
        uint32_t cid = (i == 0u) ? 4u : 6u;
        uint8_t evt[4];
        evt[0] = 120u;
        evt[1] = 2u;
        evt[2] = (uint8_t)cid;
        evt[3] = 0u;
        cb(4u, cid & 0xFFFFu, evt, 4u);
    }
}
void tk5_fatfs_u64_shr(void) __attribute__((alias("fn_01e2ca0e")));

/* sub_01e2ca72 (10_text1_tu11.S:1821) — request can-send-now on fixed CID */
void fn_01e2ca72(uint32_t cid)
{
    uint32_t idx;
    if (cid == 4u) {
        idx = 0u;
    } else if (cid == 6u) {
        idx = 1u;
    } else if (cid == 2u) {
        idx = 2u;
    } else {
        return;
    }
    g_ram_2208[(idx << 3) + 4u] = 1u;
    fn_01e2ca0e();
}
void tk5_fatfs_mode_tail(uint32_t cid) __attribute__((alias("fn_01e2ca72")));

/* sub_01e2caf6 (10_text1_tu11.S:1924) — read VM BLE bond record slot */
uint32_t fn_01e2caf6(uint8_t *rec, uint32_t idx)
{
    if ((uint32_t)(g_ram_10f6[1] & 15u) <= idx) {
        return 0u;
    }
    if (fn_01e353b8(idx + 118u, rec, 59u) != 59) {
        return 0u;
    }
    return ((rec[38] & 240u) == 160u) ? 1u : 0u;
}
uint32_t tk5_fatfs_nibble_mode_probe(uint8_t *rec, uint32_t idx)
    __attribute__((alias("fn_01e2caf6")));

/* sub_01e2cb30 (10_text1_tu11.S:1953) — init/validate VM BLE bond table */
void fn_01e2cb30(void)
{
    uint8_t *vm = g_ram_10f6;
    uint8_t tmp[60];
    uint8_t erase_buf[60];

    if (fn_01e353b8(117u, vm, 14u) == 14 && vm[0] == 8u && vm[2] <= 10u) {
        uint8_t valid_cnt = 0u;
        uint8_t dirty = 0u;
        if ((vm[1] & 15u) != 0u) {
            uint32_t i = 0u;
            do {
                uint32_t idx = i & 0xFFu;
                uint32_t ok = fn_01e2caf6(tmp, idx);
                uint8_t ord = vm[4u + idx];
                if (ok == 1u) {
                    if (ord >= (vm[1] & 15u)) {
                        vm[4u + idx] = 255u;
                        rom_memset(tmp, 0xFF, 59u);
                        (void)fn_01e35320((idx + 118u) & 0xFFFFu, tmp, 59u);
                        dirty |= 1u;
                    } else {
                        valid_cnt++;
                    }
                } else if (ord != 255u) {
                    vm[4u + idx] = 255u;
                    dirty |= 2u;
                    break;
                }
                i++;
            } while ((i & 0xFFu) < (uint32_t)(vm[1] & 15u));
        }

        if (valid_cnt != vm[2]) {
            dirty |= 128u;
        }
        if (dirty != 0u) {
            vm[2] = valid_cnt;
            uint32_t cap = vm[1] & 15u;
            if (valid_cnt != 0u) {
                for (uint8_t want = 0u; want != valid_cnt; want++) {
                    if (cap == 0u) {
                        continue;
                    }
                    uint32_t found = 0u;
                    for (uint32_t j = 0u; j < cap; j++) {
                        if (vm[4u + j] == want) {
                            found = 1u;
                            break;
                        }
                    }
                    if (found == 0u) {
                        for (uint32_t j = 0u; j < cap; j++) {
                            uint8_t v = vm[4u + j];
                            if (v != 255u && v > want) {
                                vm[4u + j] = (uint8_t)(v - 1u);
                            }
                        }
                    }
                }
            }
            uint8_t newest = 0u;
            for (uint32_t j = 0u; j < cap; j++) {
                uint8_t v = vm[4u + j];
                if (v != 255u && v > newest) {
                    newest = (uint8_t)j;
                }
            }
            vm[2] = valid_cnt;
            vm[3] = newest;
            (void)fn_01e35320(117u, vm, 14u);
        }
    } else {
        vm[3] = 0u;
        vm[2] = 0u;
        vm[1] = 26u;
        vm[0] = 8u;
        rom_memset(vm + 4u, 0xFF, 10u);
        (void)fn_01e35320(117u, vm, 14u);
        if ((vm[1] & 15u) != 0u) {
            uint32_t i = 0u;
            do {
                uint32_t idx = i & 0xFFu;
                if (fn_01e2caf6(erase_buf, idx) != 0u) {
                    rom_memset(erase_buf, 0xFF, 59u);
                    (void)fn_01e35320((idx + 118u) & 0xFFFFu, erase_buf, 59u);
                }
                i++;
            } while ((i & 0xFFu) < (uint32_t)(vm[1] & 15u));
        }
        vm[2] = 0u;
        vm[3] = 0u;
        rom_memset(vm + 4u, 0xFF, 10u);
        (void)fn_01e35320(117u, vm, 14u);
    }

    fn_01e2f984(((vm[1] & 15u) == 0u) ? 1u : 0u);
}

/* sub_01e2cd2e (10_text1_tu11.S:2198) — clear ATT CCCD handle table */
void fn_01e2cd2e(void)
{
    void *base = *(void **)(void *)g_ram_2350;
    if (base != NULL) {
        rom_memset(base, 0, 96u);
    }
}

/* sub_01e2cd44 (10_text1_tu11.S:2214) — init HCI, L2CAP, ATT & BTstack */
void fn_01e2cd44(void)
{
    uint8_t *hci = g_ram_1fc0;
    rom_memset(hci, 0, 556u);
    fn_01e41a9a();

    uint16_t *p1564 = (uint16_t *)(void *)g_ram_1564;
    p1564[3] = 16383u;
    p1564[2] = 65535u;
    p1564[1] = 65535u;
    p1564[0] = 65535u;

    uint8_t *cfg = hci + 538u;
    *(uint16_t *)(void *)(cfg + 2u) = (uint16_t)fn_01e41ab2();
    cfg[0] = (uint8_t)fn_01e41abe();
    *(uint16_t *)(void *)(cfg + 4u) = 6u;
    *(uint16_t *)(void *)(cfg + 6u) = 3200u;
    *(uint16_t *)(void *)(cfg + 8u) = 0u;
    *(uint16_t *)(void *)(cfg + 10u) = 500u;
    *(uint16_t *)(void *)(cfg + 12u) = 10u;
    *(uint16_t *)(void *)(cfg + 14u) = 3200u;

    *(uint8_t **)(void *)(g_ram_2390 + 8u) = g_ram_2358;
    *(uint8_t **)(void *)(g_ram_2390 + 4u) = g_ram_23a4;
    *(uint32_t *)(void *)(g_ram_23a4 + 12u) = 0u;
    *(uint32_t *)(void *)(g_ram_23a4 + 8u) = 0u;
    *(uint32_t *)(void *)(g_ram_23a4 + 4u) = 0u;
    *(uint32_t *)(void *)(g_ram_23a4 + 0u) = 0u;
    *(uint8_t **)(void *)g_ram_21f4 = g_ram_23a4;

    void *conn_mem = fn_01e32b3a(1240u);
    if (conn_mem == NULL) {
        fn_0200587e();
    }
    uint8_t *pool = *(uint8_t **)(void *)g_ram_21f4;
    *(void **)(void *)(pool + 8u) = conn_mem;
    rom_memset(conn_mem, 0, 1240u);
    void *c0 = *(void **)(void *)(pool + 8u);
    *(void **)c0 = NULL;
    *(void **)(void *)pool = c0;

    uint8_t *l2 = *(uint8_t **)(void *)(g_ram_2390 + 8u);
    rom_memset(l2 + 12u, 0, 44u);
    *(uint8_t **)(void *)g_ram_21f8 = l2;
    l2[52] = 255u;
    *(uint16_t *)(void *)(l2 + 54u) = 64u;
    *(uint32_t *)(void *)(l2 + 36u) = 0u;
    *(uint32_t *)(void *)(l2 + 8u) = 0u;
    *(uint32_t *)(void *)(l2 + 4u) = 0u;
    *(void **)(void *)(l2 + 0u) = (void *)(uintptr_t)fn_01e2e6aa;
    *(uint32_t *)(void *)(l2 + 40u) = 0u;

    *(void **)(void *)g_ram_21fc = NULL;
    *(void **)(void *)(g_ram_2200 + 4u) = (void *)(uintptr_t)fn_01e2e4c4;
    fn_01e2cad8(g_ram_2200);

    uint8_t *st = g_ram_23b4;
    rom_memset(st, 0, 184u);
    fn_01e33b00(st + 12u, st + 48u, 128u);
    *(void **)(void *)(st + 4u) = (void *)(uintptr_t)fn_01e2f0f0;
    *(void **)(void *)(st + 8u) = NULL;
    fn_01e2cac4(g_ram_10c8, st);
    st[180] = 1u;

    fn_01e31b92();
    fn_01e144a2();
}

/* sub_01e2ce6e (10_text1_tu11.S:2320) — dispatch HCI event to registered cbs */
void fn_01e2ce6e(const void *pkt, uint32_t len)
{
    void *iter[3];
    iter[0] = NULL;
    iter[1] = g_ram_1fc0 + 4u;
    iter[2] = *(void **)(void *)(g_ram_1fc0 + 4u);
    while (fn_01e2bfd2(iter) != 0u) {
        uint8_t *node = (uint8_t *)fn_01e2bfee(iter);
        typedef void (*evt_cb_t)(uint32_t, uint32_t, const void *, uint32_t);
        evt_cb_t cb = (evt_cb_t)(*(const uintptr_t *)(const void *)(node + 4u));
        cb(4u, 0u, pkt, len);
    }
}

/* sub_01e2cece (10_text1_tu11.S:2380) — find hci_connection by addr & type */
uint8_t *fn_01e2cece(const void *peer_addr, uint32_t addr_type)
{
    void *iter[3];
    iter[0] = NULL;
    iter[1] = g_ram_1fc0;
    iter[2] = *(void **)(void *)g_ram_1fc0;

    uint8_t local_addr[6];
    fn_01e41a8a(local_addr);

    while (fn_01e2bfd2(iter) != 0u) {
        uint8_t *c = (uint8_t *)fn_01e2bfee(iter);
        if (*(const uint32_t *)(const void *)(c + 12u) == addr_type &&
            rom_memcmp(peer_addr, c + 16u, 6u) == 0 &&
            (rom_memcmp(emb_01e2bf44, c + 34u, 6u) == 0 ||
             rom_memcmp(local_addr, c + 34u, 6u) == 0)) {
            return c;
        }
    }
    return NULL;
}

/* sub_01e2cf58 (10_text1_tu11.S:2455) — allocate hci_connection from pool */
uint8_t *fn_01e2cf58(const void *peer_addr, uint32_t addr_type)
{
    uint8_t *pool = *(uint8_t **)(void *)g_ram_21f4;
    if (pool == NULL || *(void **)(void *)(pool + 8u) == NULL) {
        return NULL;
    }
    uint8_t *c = *(uint8_t **)(void *)pool;
    if (c == NULL) {
        return NULL;
    }
    *(void **)(void *)pool = *(void **)(void *)c;

    rom_memset(c, 0, 1240u);
    rom_memcpy(c + 16u, peer_addr, 6u);
    *(uint32_t *)(void *)(c + 12u) = addr_type;
    *(uint16_t *)(void *)(c + 4u) = 0xFFFFu;
    *(uint32_t *)(void *)(c + 44u) = 0u;
    c[1238] = 0u;
    *(uint16_t *)(void *)(c + 1236u) = 0u;
    *(uint16_t *)(void *)(c + 1234u) = 0u;

    fn_01e2cf44(g_ram_1fc0, c);
    return c;
}

/* sub_01e2cfc2 (10_text1_tu11.S:2511) — build L2CAP signaling packet */
uint32_t fn_01e2cfc2(uint8_t *buf, uint32_t handle, uint32_t cid,
                     uint32_t code, uint32_t id, va_list ap)
{
    fn_01e2cfb2(buf, 0u, handle | 8192u);
    fn_01e2cfb2(buf, 6u, cid);

    const char *fmt = emb_01e2bf4c[code - 1u];
    buf[8] = (uint8_t)code;
    buf[9] = (uint8_t)id;

    uint32_t pos = 12u;
    for (;;) {
        uint8_t ch = (uint8_t)*fmt++;
        if (ch == 0u) {
            break;
        }
        int8_t sch = (int8_t)ch;
        if ((uint32_t)(sch - 49) < 2u) { /* '1' or '2' */
            uint32_t v = va_arg(ap, uint32_t);
            buf[pos & 0xFFFFu] = (uint8_t)v;
            if (ch == 50u) { /* '2' */
                buf[(pos + 1u) & 0xFFFFu] = (uint8_t)(v >> 8);
                pos += 2u;
            } else {
                pos += 1u;
            }
        } else if (sch == 68) { /* 'D' */
            uint32_t n = va_arg(ap, uint32_t);
            const void *src = va_arg(ap, const void *);
            uint32_t off = pos & 0xFFFFu;
            rom_memcpy(buf + off, src, n);
            pos = off + n;
        }
    }

    fn_01e2cfb2(buf, 2u, (pos - 4u) & 0xFFFFu);
    fn_01e2cfb2(buf, 4u, (pos - 8u) & 0xFFFFu);
    fn_01e2cfb2(buf, 10u, (pos - 12u) & 0xFFFFu);
    return pos & 0xFFFFu;
}

/* sub_01e2d07e (10_text1_tu11.S:2601, absorbing fn_01e2d0b6) — signaling */
void fn_01e2d07e(uint32_t handle, uint32_t code, uint32_t id, ...)
{
    va_list ap;
    va_start(ap, id);
    fn_0200587e();
    (void)fn_01e2cfc2(NULL, handle, 1u, code, id & 0xFFu, ap);
    va_end(ap);
}

/* sub_01e2d0d6 (10_text1_tu11.S:2654, absorbing fn_01e2d0e4) — ACL credits */
int32_t fn_01e2d0d6(uint32_t handle)
{
    uint8_t *c = fn_01e2c00e(handle);
    if (c == NULL) {
        return 0;
    }
    return fn_01e2c9a6(*(const uint32_t *)(const void *)(c + 12u));
}

/* sub_01e2d0e8 (10_text1_tu11.S:2676) — hci_can_send_acl_packet_now */
uint32_t fn_01e2d0e8(uint32_t handle)
{
    if (g_ram_1fc0[533] != 0u) {
        return 0u;
    }
    return (fn_01e2d0d6(handle) > 0) ? 1u : 0u;
}

/* sub_01e2d10a (10_text1_tu11.S:2697) — hci_reserve_packet_buffer */
uint32_t fn_01e2d10a(void)
{
    if (g_ram_1fc0[533] != 0u) {
        return 0u;
    }
    g_ram_1fc0[533] = 1u;
    return 1u;
}

/* sub_01e2d120 (10_text1_tu11.S:2712, absorbing fn_01e2d1ba) — fragment ACL */
void fn_01e2d120(uint8_t *conn)
{
    uint8_t *hci = g_ram_1fc0;
    uint32_t max_frag = *(const uint16_t *)(const void *)(hci + 540u);

    for (;;) {
        uint32_t pos = *(const uint16_t *)(const void *)(hci + 534u);
        uint32_t total = *(const uint16_t *)(const void *)(hci + 536u);
        int32_t rem = (int32_t)(total - pos);
        uint32_t chunk = (rem > (int32_t)max_frag) ? max_frag : (uint32_t)rem;

        uint32_t hdr_off = (pos - 4u) & 0xFFFFu;
        if (hdr_off != 0u) {
            uint32_t h0 = (uint32_t)hci[8] | ((uint32_t)hci[9] << 8);
            /* Literal 0xDFFF (mis-symbolized as g_ram_dfff in 60_bss_syms.S) */
            fn_01e2cfb2(hci + 8u, hdr_off, (h0 | 4096u) & 0xDFFFu);
        }
        fn_01e2cfb2(hci + 8u, (pos - 2u) & 0xFFFFu, chunk & 0xFFFFu);
        conn[1238]++;

        if (rem > (int32_t)max_frag) {
            *(uint16_t *)(void *)(hci + 534u) = (uint16_t)(pos + chunk);
        } else {
            *(uint16_t *)(void *)(hci + 534u) = 0u;
            *(uint16_t *)(void *)(hci + 536u) = 0u;
        }
        fn_01e3cae6(hci + 8u + hdr_off, (chunk + 4u) & 0xFFFFu);

        if (rem <= (int32_t)max_frag) {
            rom_memset(hci + 533u, 0, 5u);
            return;
        }
        if (fn_01e2d0d6(*(const uint16_t *)(const void *)(conn + 4u)) <= 0) {
            return;
        }
    }
}

/* sub_01e2d1c8 (10_text1_tu11.S:2784) — hci_send_acl_packet_buffer */
uint32_t fn_01e2d1c8(uint32_t len)
{
    uint8_t *hci = g_ram_1fc0;
    if (hci[533] == 0u) {
        return 87u;
    }
    uint32_t handle = (uint32_t)hci[8] | (((uint32_t)hci[9] << 8) & 3840u);
    if (fn_01e2d0d6(handle) <= 0) {
        hci[533] = 0u;
        return 87u;
    }
    uint8_t *conn = fn_01e2c00e(handle & 0xFFFFu);
    if (conn == NULL) {
        hci[533] = 0u;
        return 0u;
    }
    *(uint16_t *)(void *)(hci + 536u) = (uint16_t)len;
    *(uint16_t *)(void *)(hci + 534u) = 4u;
    fn_01e2d120(conn);
    return 0u;
}

/* sub_01e2d21a (10_text1_tu11.S:2824) — send LE L2CAP signaling (CID=5) */
void fn_01e2d21a(uint32_t handle, uint32_t code, uint32_t id, ...)
{
    if (fn_01e2d0e8(handle) == 0u) {
        return;
    }
    fn_01e2d10a();
    va_list ap;
    va_start(ap, id);
    uint32_t len = fn_01e2cfc2(g_ram_1fc8, handle, 5u, code, id & 0xFFu, ap);
    va_end(ap);
    (void)fn_01e2d1c8(len);
}

/* sub_01e2df84 (10_text1_tu11.S:4388) — flush pending ACL fragments & params */
void fn_01e2df84(void)
{
    uint8_t *hci = g_ram_1fc0;
    if (*(const uint16_t *)(const void *)(hci + 536u) != 0u) {
        uint32_t handle = (uint32_t)hci[8] | (((uint32_t)hci[9] << 8) & 3840u);
        if (fn_01e2d0d6(handle) >= 1) {
            uint8_t *conn = fn_01e2c00e(handle & 0xFFFFu);
            if (conn != NULL) {
                if (fn_01e2d0d6(handle & 0xFFFFu) > 0) {
                    fn_01e2d120(conn);
                    return;
                }
            } else {
                rom_memset(hci + 533u, 0, 5u);
            }
        }
    }

    for (uint8_t *c = *(uint8_t **)(void *)hci; c != NULL;
         c = *(uint8_t **)(void *)c) {
        if (*(const uint32_t *)(const void *)(c + 44u) == 3u) {
            *(uint32_t *)(void *)(c + 44u) = 0u;
            *(uint16_t *)(void *)(c + 50u) = 0u;
            uint32_t p52 = *(const uint16_t *)(const void *)(c + 52u);
            fn_01e41af6(*(const uint16_t *)(const void *)(c + 4u), p52, p52,
                        *(const uint16_t *)(const void *)(c + 54u),
                        *(const uint16_t *)(const void *)(c + 56u), 0u,
                        65535u);
        }
    }
}

/* sub_01e2e008 (10_text1_tu11.S:4449) — main "btstack" OS task loop */
void fn_01e2e008(void *arg)
{
    (void)arg;
    fn_01e2cd44();
    fn_01e2c7da(NULL, 3u, 43u);
    g_ram_10c0[0] = 0u;

    int msg[32];
    uint8_t adv_evt[44];
    uint8_t *hci = g_ram_1fc0;

    for (;;) {
        if (rom_os_taskq_pend(NULL, msg, 32) != 13) {
            continue;
        }
        uint32_t mtype = (uint32_t)msg[0];
        uint8_t *pkt = (uint8_t *)&msg[1];

        if (mtype == 4194305u) { /* HCI event */
            uint8_t ev = pkt[0];
            uint32_t handle = 0u;
            if (ev == 5u) { /* DISCONNECTION_COMPLETE */
                handle = (uint32_t)pkt[3] | ((uint32_t)pkt[4] << 8);
                if (handle >= 80u) {
                    if (pkt[2] != 0u) {
                        fn_01e2ce6e(pkt, (uint32_t)pkt[1] + 1u);
                        fn_01e2df84();
                    } else {
                        if (*(const uint16_t *)(const void *)(hci + 536u) != 0u) {
                            uint32_t hcur = (uint32_t)hci[8] |
                                            (((uint32_t)hci[9] << 8) & 3840u);
                            if (handle == hcur) {
                                rom_memset(hci + 533u, 0, 5u);
                            }
                        }
                        fn_01e2ce6e(pkt, (uint32_t)pkt[1] + 1u);
                        void *iter[3];
                        iter[0] = NULL;
                        iter[1] = hci;
                        iter[2] = *(void **)(void *)hci;
                        while (fn_01e2bfd2(iter) != 0u) {
                            uint8_t *c = (uint8_t *)fn_01e2bfee(iter);
                            if (*(const uint16_t *)(const void *)(c + 4u) ==
                                handle) {
                                fn_01e2c2ec(hci, c);
                                fn_01e2ceac(c);
                            }
                        }
                    }
                    goto run_sources;
                }
                fn_01e2dafa(4u, pkt, (uint32_t)pkt[1] + 1u);
            } else if (ev == 8u || ev == 20u) {
                handle = (uint32_t)pkt[3] | ((uint32_t)pkt[4] << 8);
                if ((handle & 0xFFFFu) > 79u) {
                    fn_01e2ce6e(pkt, (uint32_t)pkt[1] + 1u);
                    fn_01e2df84();
                } else {
                    fn_01e2dafa(4u, pkt, (uint32_t)pkt[1] + 1u);
                }
            } else if (ev == 14u) {
                fn_01e2ce6e(pkt, (uint32_t)pkt[1] + 1u);
            } else if (ev == 19u) { /* NUMBER_OF_COMPLETED_PACKETS */
                uint32_t num = pkt[2];
                if (num == 0u) {
                    fn_01e2dafa(4u, pkt, (uint32_t)pkt[1] + 1u);
                } else {
                    uint32_t off = 3u;
                    for (uint32_t i = 0u; i < num; i++) {
                        handle = fn_01e2bfc4(pkt, off);
                        if (handle >= 80u) {
                            uint32_t done = fn_01e2bfc4(pkt, off + 2u);
                            off += 4u;
                            uint8_t *c = fn_01e2c00e(handle);
                            if (c != NULL) {
                                uint32_t prev = c[1238];
                                c[1238] = (prev < done)
                                              ? 0u
                                              : (uint8_t)(prev - done);
                            }
                        }
                    }
                    if ((handle & 0xFFFFu) > 79u) {
                        fn_01e2ce6e(pkt, (uint32_t)pkt[1] + 1u);
                        fn_01e2df84();
                    } else {
                        fn_01e2dafa(4u, pkt, (uint32_t)pkt[1] + 1u);
                    }
                }
            } else if (ev == 62u) { /* LE_META_EVENT */
                uint8_t sub = pkt[2];
                if (sub == 1u || sub == 10u) {
                    uint32_t atype = pkt[7];
                    uint8_t *c = fn_01e2cece(pkt + 8u, atype);
                    if (pkt[3] != 0u) {
                        if (c != NULL) {
                            fn_01e2ceac(c);
                        }
                        fn_01e2ce6e(pkt, (uint32_t)pkt[1] + 1u);
                        fn_01e2dafa(4u, pkt, (uint32_t)pkt[1] + 1u);
                    } else {
                        if (c == NULL) {
                            c = fn_01e2cf58(pkt + 8u, atype);
                            if (c == NULL) {
                                fn_01e2dafa(4u, pkt, (uint32_t)pkt[1] + 1u);
                                goto run_sources;
                            }
                        }
                        c[40] = pkt[6];
                        handle = fn_01e2bfc4(pkt, 4u);
                        *(uint16_t *)(void *)(c + 4u) = (uint16_t)handle;
                        if (sub == 1u) {
                            *(uint16_t *)(void *)(c + 6u) =
                                (uint16_t)fn_01e2bfc4(pkt, 14u);
                            *(uint16_t *)(void *)(c + 8u) =
                                (uint16_t)fn_01e2bfc4(pkt, 16u);
                            *(uint16_t *)(void *)(c + 10u) =
                                (uint16_t)fn_01e2bfc4(pkt, 17u);
                        } else {
                            *(uint16_t *)(void *)(c + 6u) =
                                (uint16_t)fn_01e2bfc4(pkt, 26u);
                            *(uint16_t *)(void *)(c + 8u) =
                                (uint16_t)fn_01e2bfc4(pkt, 28u);
                            *(uint16_t *)(void *)(c + 10u) =
                                (uint16_t)fn_01e2bfc4(pkt, 30u);
                        }
                        fn_01e41aca(c + 24u, c + 28u);
                        fn_01e41a8a(c + 34u);
                        if ((handle & 0xFFFFu) > 79u) {
                            fn_01e2ce6e(pkt, (uint32_t)pkt[1] + 1u);
                            fn_01e2df84();
                        } else {
                            fn_01e2dafa(4u, pkt, (uint32_t)pkt[1] + 1u);
                        }
                    }
                } else if (sub == 2u) { /* LE_ADVERTISING_REPORT */
                    uint32_t nrep = pkt[3];
                    uint32_t total_len = (uint32_t)pkt[1] + 2u;
                    if (nrep != 0u && (total_len & 0xFFFFu) >= 5u) {
                        uint32_t off = 4u;
                        for (uint32_t i = 1u;; i++) {
                            const uint8_t *r = pkt + off;
                            uint32_t dlen = r[8];
                            uint32_t clen = (dlen < 31u) ? dlen : 31u;
                            adv_evt[0] = 226u;
                            adv_evt[1] = (uint8_t)(clen + 10u);
                            rom_memcpy(adv_evt + 2u, r, 8u);
                            adv_evt[10] = pkt[off + 9u + clen];
                            adv_evt[11] = (uint8_t)dlen;
                            rom_memcpy(adv_evt + 12u, pkt + off + 9u, clen);
                            fn_01e2ce6e(adv_evt, clen + 12u);
                            off += clen + 10u;
                            if (i >= nrep || off >= total_len) {
                                break;
                            }
                        }
                    }
                    fn_01e2dafa(4u, pkt, (uint32_t)pkt[1] + 1u);
                } else if (sub == 3u) { /* LE_CONNECTION_UPDATE_COMPLETE */
                    handle = fn_01e2bfc4(pkt, 4u);
                    uint8_t *c = fn_01e2c00e(handle);
                    if (c != NULL) {
                        *(uint16_t *)(void *)(c + 6u) =
                            (uint16_t)fn_01e2bfc4(pkt, 6u);
                        *(uint16_t *)(void *)(c + 8u) =
                            (uint16_t)fn_01e2bfc4(pkt, 8u);
                        *(uint16_t *)(void *)(c + 10u) =
                            (uint16_t)fn_01e2bfc4(pkt, 10u);
                    }
                    if ((handle & 0xFFFFu) > 79u) {
                        fn_01e2ce6e(pkt, (uint32_t)pkt[1] + 1u);
                        fn_01e2df84();
                    } else {
                        fn_01e2dafa(4u, pkt, (uint32_t)pkt[1] + 1u);
                    }
                } else {
                    fn_01e2ce6e(pkt, (uint32_t)pkt[1] + 1u);
                }
            } else {
                fn_01e2dafa(4u, pkt, (uint32_t)pkt[1] + 1u);
            }
        } else if (mtype == 4194306u) { /* ACL RX */
            uint8_t *acl = (uint8_t *)(uintptr_t)msg[1];
            uint32_t handle = (uint32_t)acl[0] | (((uint32_t)acl[1] << 8) & 3840u);
            if (handle >= 80u) {
                uint8_t *c = fn_01e2c00e(handle & 0xFFFFu);
                uint32_t dlen = (uint32_t)acl[2] | ((uint32_t)acl[3] << 8);
                if (c == NULL) {
                    fn_01e41b26(acl);
                } else {
                    uint32_t pb = (acl[1] >> 4) & 3u;
                    uint16_t *reasm_pos = (uint16_t *)(void *)(c + 1234u);
                    if (pb == 2u) { /* start fragment */
                        if (reasm_pos[0] != 0u) {
                            reasm_pos[0] = 0u;
                        }
                        uint32_t l2_len =
                            (uint32_t)acl[4] | ((uint32_t)acl[5] << 8);
                        uint32_t full = (l2_len & 0xFFFFu) + 4u;
                        if ((dlen & 0xFFFFu) >= full) {
                            fn_01e2dafa(2u, acl, (dlen + 4u) & 0xFFFFu);
                            fn_01e41b26(acl);
                            fn_01e2df84();
                        } else if ((dlen & 0xFFFFu) < 526u) {
                            uint8_t *rb = c + 704u;
                            uint32_t copy_n = (dlen & 0xFFFFu) + 4u;
                            rom_memcpy(rb, acl, copy_n);
                            reasm_pos[0] = (uint16_t)copy_n;
                            reasm_pos[1] = (uint16_t)l2_len;
                            fn_01e2cfb2(rb, 2u, full & 0xFFFFu);
                            fn_01e41b26(acl);
                            fn_01e2df84();
                        } else {
                            fn_01e41b26(acl);
                        }
                    } else if (pb == 1u) { /* continuation fragment */
                        uint32_t cur = reasm_pos[0];
                        if (cur == 0u || (cur + (dlen & 0xFFFFu)) >= 530u) {
                            reasm_pos[0] = 0u;
                            fn_01e41b26(acl);
                        } else {
                            rom_memcpy(c + 704u + cur, acl + 4u,
                                       dlen & 0xFFFFu);
                            cur = (cur + dlen) & 0xFFFFu;
                            reasm_pos[0] = (uint16_t)cur;
                            if (cur >= ((uint32_t)reasm_pos[1] + 8u)) {
                                fn_01e2dafa(2u, c + 704u, cur);
                                reasm_pos[1] = 0u;
                                reasm_pos[0] = 0u;
                            }
                            fn_01e41b26(acl);
                            fn_01e2df84();
                        }
                    } else {
                        fn_01e41b26(acl);
                    }
                }
            }
        } else if (mtype == 4194308u) { /* shutdown semaphore */
            (void)rom_os_sem_post((void *)(uintptr_t)msg[1]);
            rom_os_time_dly(20u);
        } else if (mtype == 4194310u) { /* kick waiting L2CAP channels */
            uint8_t *l2 = *(uint8_t **)(void *)g_ram_21f8;
            for (uint8_t *ch = *(uint8_t **)(void *)(l2 + 8u); ch != NULL;
                 ch = *(uint8_t **)(void *)ch) {
                if (ch[18] == 8u) {
                    fn_01e2d3a4(ch, 0u);
                }
            }
        }

    run_sources:
        for (uint8_t *src = *(uint8_t **)(void *)g_ram_10c8; src != NULL;
             src = *(uint8_t **)(void *)src) {
            typedef void (*poll_fn_t)(void *);
            poll_fn_t poll =
                (poll_fn_t)(*(const uintptr_t *)(const void *)(src + 4u));
            if (poll != NULL) {
                poll(src);
            }
        }
        void (*volatile hook)(void) = __weak_undef_0;
        if (hook != NULL) {
            hook();
        }
    }
}

/* sub_01e2e4c4 (10_text1_tu11.S:4928) — L2CAP HCI event hook */
void fn_01e2e4c4(uint32_t a0, uint32_t a1, const uint8_t *pkt, uint32_t len)
{
    (void)a0;
    (void)a1;
    (void)len;
    uint8_t ev = pkt[0];
    if (ev == 19u) {
        fn_01e2d428();
        fn_01e2ca0e();
    } else if (ev == 15u) {
        fn_01e2d428();
    }
}

/* Inert mid-entry stubs suppressing absorbed shared-frame fragments */
void fn_01e2c9e8(void) {}
void fn_01e2d0b6(void) {}
void fn_01e2d0e4(void) {}
void fn_01e2d1ba(void) {}

#else
typedef int tk5_ble_btstack_l2cap_host_stub_t;
#endif /* !TK5_HOST_TEST */
