/* TK5 JieLi BTstack BLE GAP, Event Handler, L2CAP-LE Send & Bond VM DB
 * (Slice 3 of asm/reloc/10_text1_tu11.S).
 *
 * Dissolves 27 gates (~1,150 insns):
 *   fn_01e2e50c (alias tk5_fatfs_slot_arm_prep),
 *   fn_01e2e512, fn_01e2e564, fn_01e2e57e,
 *   fn_01e2e60c (+ absorbed fn_01e2e67c),
 *   fn_01e2e6aa, fn_01e2e94c,
 *   fn_01e2e99a (alias tk5_fatfs_be_store16_e99a),
 *   fn_01e2e9d8, fn_01e2e9dc, fn_01e2ea2a, fn_01e2ea66, fn_01e2eab4,
 *   fn_01e2eb1a, fn_01e2eb6c,
 *   fn_01e2ec64 (alias tk5_fatfs_half_scratch),
 *   fn_01e2ec92, fn_01e2ed04,
 *   fn_01e2ef44 (+ absorbed fn_01e2efbc),
 *   fn_01e2efc0, fn_01e2efcc, fn_01e2f418, fn_01e2f446, fn_01e2f4dc,
 *   fn_01e2f51c.
 */

#include <stddef.h>
#include <stdint.h>

#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

/* External C / asm callees */
extern void     fn_02005860(void);
extern void     fn_02005864(void);
extern uint8_t *fn_01e2c00e(uint32_t handle);
extern void     fn_01e2c2fe(void *ptr);
extern void     fn_01e2c5c6(void *buf, uint32_t pos, uint32_t val);
extern uint8_t *fn_01e2c5fe(const void *addr);
extern void     fn_01e2c7a8(const void *addr, uint32_t event_id, uint32_t code,
                            uint32_t val);
extern void     fn_01e2c7da(const void *addr, uint32_t status, uint32_t substate);
extern void fn_01e2c8fc(uint32_t v);
extern uint32_t fn_01e2caf6(void *rec, uint32_t idx);
extern int32_t  fn_01e2d0d6(uint32_t handle);
extern uint32_t fn_01e2d0e8(uint32_t handle);
extern void     fn_01e2d10a(void);
extern uint32_t fn_01e2d1c8(uint32_t len);
extern uint32_t fn_01e2e68a(void);
extern void     fn_01e2ea54(const void *src, void *dst);
extern uint32_t fn_01e3253c(void *priv, void *cb, uint32_t ms);
extern void     fn_01e32590(uint32_t id);
extern uint32_t fn_01e32592(void *priv, void (*cb)(void), uint32_t ms);
extern void     fn_01e325a0(uint32_t id);
extern int32_t  fn_01e35320(uint32_t id, const void *buf, uint32_t len);
extern void     fn_01e3fbec(const void *irk_rev, const void *prand,
                            void *hash3);
extern void     fn_01e41a8a(void *addr_out);

void fn_01e2f51c(void);

static inline uint32_t load_le32_unaligned(const uint8_t *p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static inline void store_le32_unaligned(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
    p[2] = (uint8_t)(v >> 16);
    p[3] = (uint8_t)(v >> 24);
}

/* sub_01e2e50c (10_text1_tu11.S:4972) — sys_timer_del wrapper */
void fn_01e2e50c(uint32_t id)
{
    fn_01e32590(id & 0xFFFFu);
}
void tk5_fatfs_slot_arm_prep(uint32_t id)
    __attribute__((alias("fn_01e2e50c")));

/* sub_01e2e512 (10_text1_tu11.S:4983) — check/idle active BT link slot */
uint32_t fn_01e2e512(void)
{
    uint8_t *st = g_ram_2220;
    if ((st[274] & 64u) != 0u) {
        return 0u;
    }
    for (uint8_t *p = st + 136u; p < st + 160u; p += 24u) {
        if ((*(const uint32_t *)(const void *)(p + 12u) & 0x20000000u) != 0u &&
            *(const uint16_t *)(const void *)(p + 6u) != 0u) {
            return 1u;
        }
    }
    fn_01e2c2fe(st + 124u);
    fn_01e2e50c(*(const uint32_t *)(const void *)(st + 184u));
    *(uint16_t *)(void *)(st + 274u) =
        (uint16_t)((*(const uint16_t *)(const void *)(st + 274u) & 65215u) |
                   64u);
    return 0u;
}

/* sub_01e2e564 (10_text1_tu11.S:5020) — copy 6-byte peer addr into g_ram_2334 */
void fn_01e2e564(const void *addr)
{
    uint8_t *dst = g_ram_2334;
    *(uint32_t *)(void *)(dst + 8u) = 0u;
    dst[6] = 6u;
    rom_memcpy(dst, addr, 6u);
}

/* sub_01e2e57e (10_text1_tu11.S:5036) — SCO / link state notify helper */
void fn_01e2e57e(uint32_t a0, uint32_t a1, const void *addr)
{
    uint8_t *st = g_ram_10d0;
    uint32_t flags = load_le32_unaligned(st + 17u);
    if ((int16_t)(flags & 0xFFFFu) < 0) {
        return;
    }
    if ((flags & 16384u) != 0u) {
        *(uint16_t *)(void *)g_ram_10f4 =
            (uint16_t)fn_01e32592(NULL, fn_01e2f51c, 100u);
        return;
    }
    uint32_t updated = load_le32_unaligned(st + 17u) | 32768u;
    st[19] = (uint8_t)(updated >> 16);
    st[18] = (uint8_t)(updated >> 8);
    rom_memcpy(st + 26u, addr, 6u);
    fn_01e2c7a8(NULL, 1129270784u, 25u, (a0 & 0xFFFFu) | (a1 << 16));
}

/* sub_01e2e60c (10_text1_tu11.S:5095, absorbing fn_01e2e67c) — remove device */
void fn_01e2e60c(const void *addr, uint32_t save_flag)
{
    uint8_t *e = fn_01e2c5fe(addr);
    uint8_t *st = g_ram_2220;

    if (save_flag != 0u && e != NULL) {
        uint8_t *dst = ((e[16] & 64u) != 0u) ? (st + 266u) : (st + 161u);
        rom_memcpy(dst, addr, 6u);
    }
    if (e != NULL) {
        *(uint32_t *)(void *)(e + 12u) &= 0xDFFFFFFFu;
        uint16_t h = *(const uint16_t *)(const void *)(st + 274u);
        *(uint16_t *)(void *)(st + 274u) =
            (uint16_t)((h & 0xFFF8u) | ((h + 7u) & 7u));
        rom_memset(e, 0, 24u);
    }
    for (uint8_t *p = st + 136u; p < st + 160u; p += 24u) {
        if ((*(const uint32_t *)(const void *)(p + 12u) & 0x20000000u) != 0u) {
            *(uint16_t *)(void *)(st + 204u) =
                *(const uint16_t *)(const void *)(p + 4u);
            *(uint32_t *)(void *)(st + 200u) =
                *(const uint32_t *)(const void *)p;
            return;
        }
    }
}

/* sub_01e2e6aa (10_text1_tu11.S:5175) — HCI event handler */
void fn_01e2e6aa(uint32_t unused0, uint32_t pkt_type, uint32_t unused2,
                 const uint8_t *pkt, uint32_t pkt_len)
{
    (void)unused0;
    (void)unused2;

    if (pkt_type != 4u) {
        return;
    }
    uint32_t addr_w[2];
    uint8_t *addr = (uint8_t *)(void *)addr_w;
    uint8_t ev = pkt[0];
    uint8_t *st10d0 = g_ram_10d0;

    switch (ev) {
    case 3u: /* HCI_EVENT_CONNECTION_COMPLETE */
        rom_memcpy(addr, pkt + 5u, 6u);
        if (pkt[2] != 0u) {
            if (pkt[11] != 1u) {
                return;
            }
            fn_01e2e60c(addr, 0u);
            fn_01e2c7a8(addr, 1212369152u, pkt[0], pkt[2]);
            return;
        }
        if (pkt[11] == 1u) {
            uint16_t handle = (uint16_t)pkt[3] | ((uint16_t)pkt[4] << 8);
            uint8_t *e = fn_01e2c5fe(addr);
            if (e != NULL) {
                *(uint16_t *)(void *)(e + 6u) = handle;
            } else {
                uint8_t *st2220 = g_ram_2220;
                for (uint8_t *p = st2220 + 136u; p < st2220 + 160u; p += 24u) {
                    if ((*(const uint32_t *)(const void *)(p + 12u) &
                         0x20000000u) == 0u) {
                        *(uint32_t *)(void *)(p + 12u) |= 0x20000000u;
                        uint16_t h =
                            *(const uint16_t *)(const void *)(st2220 + 274u);
                        *(uint16_t *)(void *)(st2220 + 274u) =
                            (uint16_t)((h & 0xFFF8u) | ((h + 1u) & 7u));
                        uint32_t old12 =
                            *(const uint32_t *)(const void *)(p + 12u);
                        uint8_t old16 = p[16];
                        rom_memcpy(p, addr, 6u);
                        p[10] = 0u;
                        *(uint16_t *)(void *)(p + 6u) = handle;
                        p[16] = old16 & 135u;
                        *(uint32_t *)(void *)(p + 12u) =
                            (old12 & 4293922800u) | 5u;
                        st10d0[19] |= 64u;
                        break;
                    }
                }
            }
            fn_01e2e564(addr);
            fn_01e2c7a8(addr, 1212369152u, pkt[0], pkt[2]);
            return;
        }
        if ((pkt[11] | 2u) == 2u) {
            fn_01e2e57e(2u, 30u, addr);
        }
        return;

    case 5u: /* HCI_EVENT_DISCONNECTION_COMPLETE */
        rom_memcpy(addr, pkt + 7u, 6u);
        fn_01e2e564(addr);
        if (pkt_len < 7u) {
            return;
        }
        if (pkt[6] == 0u || pkt[6] == 2u) {
            uint32_t flags = load_le32_unaligned(st10d0 + 17u);
            if ((int16_t)(flags & 0xFFFFu) < 0) {
                fn_01e2c7a8(NULL, 1129270784u, 25u, 255u);
                uint32_t cleared =
                    load_le32_unaligned(st10d0 + 17u) & 0xFFFF7FFFu;
                store_le32_unaligned(st10d0 + 17u, cleared);
                *(uint16_t *)(void *)(st10d0 + 30u) = 0u;
                *(uint16_t *)(void *)(st10d0 + 28u) = 0u;
                *(uint16_t *)(void *)(st10d0 + 26u) = 0u;
            }
            return;
        }
        if (pkt[6] == 1u) {
            fn_01e2e60c(addr, 1u);
            fn_01e2c7a8(addr, 1212369152u, pkt[0], pkt[5]);
        }
        return;

    case 44u: /* HCI_EVENT_SYNCHRONOUS_CONNECTION_COMPLETE */
        rom_memcpy(addr, pkt + 5u, 6u);
        fn_01e2e57e(pkt[18],
                    (uint32_t)pkt[16] | ((uint32_t)pkt[17] << 8), addr);
        return;

    case 109u:
        rom_memcpy(addr, pkt + 4u, 6u);
        if (pkt[3] == 1u) {
            fn_01e2c7a8(addr, 1212369152u, 109u, pkt[2]);
        }
        return;

    case 245u:
        fn_01e2c7a8(pkt + 3u, 1212369152u, 245u, pkt[2]);
        return;

    case 246u:
        fn_01e2c7da(NULL, 51u, 0u);
        return;

    case 247u:
        fn_01e2c7da(NULL, 8u, 0u);
        return;

    case 249u:
        fn_01e2c7da(pkt + 2u, 5u, 0u);
        return;

    case 254u:
        if (pkt[2] != 0u) {
            fn_01e2c8fc(pkt[2]);
            fn_01e2c7a8(addr, 1212369152u, pkt[0], pkt[2]);
        } else if (fn_01e2e68a() != 0u) {
            fn_01e2c7a8(addr, 1212369152u, 254u, 0u);
        }
        return;

    default:
        return;
    }
}

/* sub_01e2e94c (10_text1_tu11.S:5457) — set per-handle ACL MTU */
void fn_01e2e94c(uint32_t handle, uint32_t mtu)
{
    uint8_t *base = *(uint8_t **)(void *)g_ram_2350;
    if (base == NULL) {
        return;
    }
    for (uint32_t i = 0u; i < 8u; i++) {
        uint32_t off = i * 4u;
        if (((uint32_t)*(const uint16_t *)(const void *)(base + 96u + off) >> 6) ==
            handle) {
            fn_02005860();
            base = *(uint8_t **)(void *)g_ram_2350;
            uint32_t cap = *(const uint16_t *)(const void *)(base + 176u);
            if (cap <= mtu) {
                mtu = cap;
            }
            *(uint16_t *)(void *)(base + 98u + off) = (uint16_t)mtu;
            fn_02005864();
            return;
        }
    }
}

/* sub_01e2e99a (10_text1_tu11.S:5496) — big_endian_store_16 */
void fn_01e2e99a(uint8_t *buf, uint32_t pos, uint32_t val)
{
    buf[pos] = (uint8_t)(val >> 8);
    buf[(pos + 1u) & 0xFFFFu] = (uint8_t)val;
}
void tk5_fatfs_be_store16_e99a(uint8_t *buf, uint32_t pos, uint32_t val)
    __attribute__((alias("fn_01e2e99a")));

/* sub_01e2e9d8 (10_text1_tu11.S:5552) — l2cap_can_send_fixed_channel_packet */
uint32_t fn_01e2e9d8(uint32_t handle)
{
    return fn_01e2d0e8(handle);
}

/* sub_01e2e9dc (10_text1_tu11.S:5560) — l2cap_send_prepared_connectionless */
uint32_t fn_01e2e9dc(uint32_t handle, uint32_t cid, uint32_t len)
{
    uint8_t *l2 = g_ram_1fc0;
    if (l2[533] == 0u) {
        return 87u;
    }
    if (fn_01e2d0d6(handle) < 1) {
        return 87u;
    }
    uint8_t *hdr = l2 + 8u;
    fn_01e2c5c6(hdr, 0u, handle);
    fn_01e2c5c6(hdr, 2u, (len + 4u) & 0xFFFFu);
    fn_01e2c5c6(hdr, 4u, len);
    fn_01e2c5c6(hdr, 6u, cid);
    return fn_01e2d1c8(len + 8u);
}

/* sub_01e2ea2a (10_text1_tu11.S:5597) — send SMP (CID=6) fixed-channel PDU */
uint32_t fn_01e2ea2a(uint32_t handle, const void *data, uint32_t len)
{
    if (fn_01e2d0e8(handle) == 0u) {
        return 0u;
    }
    fn_01e2d10a();
    rom_memcpy(g_ram_1fd0, data, len);
    return fn_01e2e9dc(handle, 6u, len);
}

/* sub_01e2ea66 (10_text1_tu11.S:5635) — get reversed peer BD_ADDR for handle */
void fn_01e2ea66(uint32_t handle, uint8_t *type_out, uint8_t *addr_out)
{
    uint8_t *hci = fn_01e2c00e(handle);
    uint8_t tmp[6];
    if (hci != NULL) {
        *type_out = (uint8_t)*(const uint32_t *)(const void *)(hci + 24u);
        rom_memcpy(tmp, hci + 28u, 6u);
    } else {
        *type_out = 0u;
        fn_01e41a8a(tmp);
    }
    fn_01e2ea54(tmp, addr_out);
}

/* sub_01e2eab4 (10_text1_tu11.S:5674) — arm SM timeout timer */
void fn_01e2eab4(uint8_t *timer, uint32_t mode)
{
    uint32_t w = *(const uint32_t *)(const void *)(timer + 8u);
    uint32_t m = mode & 15u;
    *(uint32_t *)(void *)(timer + 8u) = (w & 0xFFF0FFFFu) | (m << 16);
    uint32_t ms = w & 0xFFFFu;
    if (m == 3u) {
        ms *= 1000u;
    } else if (m == 1u) {
        ms = 10u;
    } else if (m != 2u) {
        ms = 0u;
    }
    *(uint32_t *)(void *)(timer + 4u) =
        fn_01e3253c(timer, *(void **)(void *)(timer + 12u), ms);
}

/* sub_01e2eb1a (10_text1_tu11.S:5736) — match peer addr (RPA ah() or identity) */
uint32_t fn_01e2eb1a(const uint8_t *addr, const uint8_t *irk,
                     const uint8_t *id_addr)
{
    if ((addr[0] & 192u) == 64u) {
        uint8_t rpa_rev[6];
        uint8_t irk_rev[16];
        uint8_t hash3[3];
        fn_01e2ea54(addr, rpa_rev);
        for (int i = 15; i >= 0; i--) {
            irk_rev[i] = *irk++;
        }
        fn_01e3fbec(irk_rev, rpa_rev + 3u, hash3);
        return (rom_memcmp(hash3, rpa_rev, 3u) == 0) ? 1u : 0u;
    }
    return (rom_memcmp(addr, id_addr, 6u) == 0) ? 1u : 0u;
}

/* sub_01e2eb6c (10_text1_tu11.S:5781) — check if bond record matches LTK */
uint32_t fn_01e2eb6c(const void *local_addr, uint32_t local_type,
                     const uint8_t *peer_addr, uint32_t peer_type,
                     const void *ltk16)
{
    uint8_t *vm = g_ram_10f6;
    uint8_t found = 0u;

    if (vm[2] == 0u || (vm[1] & 15u) == 0u) {
        return 0u;
    }

    uint8_t rec[60];
    uint32_t idx = 0u;
    do {
        if (fn_01e2caf6(rec, idx & 0xFFu) != 0u && rec[52] == local_type &&
            rom_memcmp(local_addr, rec + 53u, 6u) == 0) {
            if (peer_type != 0u) {
                if (fn_01e2eb1a(peer_addr, rec, rec + 32u) == 1u &&
                    rom_memcmp(rec + 16u, ltk16, 16u) == 0) {
                    return 1u;
                }
                if ((rec[39] & 4u) == 0u &&
                    rom_memcmp(rec + 16u, ltk16, 16u) == 0) {
                    found = 1u;
                }
            } else {
                if (rom_memcmp(rec + 32u, peer_addr, 6u) == 0 &&
                    rom_memcmp(rec + 16u, ltk16, 16u) == 0) {
                    return 1u;
                }
            }
        }
        idx++;
    } while ((idx & 0xFFu) < (uint32_t)(vm[1] & 15u));

    return found;
}

/* sub_01e2ec64 (10_text1_tu11.S:5910) — get reversed local BD_ADDR */
void fn_01e2ec64(uint32_t handle, uint8_t *type_out, uint8_t *addr_out)
{
    uint8_t *hci = fn_01e2c00e(handle);
    *type_out = 0u;
    if (hci != NULL) {
        uint8_t tmp[6];
        fn_01e41a8a(tmp);
        fn_01e2ea54(tmp, addr_out);
    } else {
        rom_memset(addr_out, 0, 6u);
    }
}
void tk5_fatfs_half_scratch(uint32_t handle, uint8_t *type_out,
                            uint8_t *addr_out)
    __attribute__((alias("fn_01e2ec64")));

/* sub_01e2ec92 (10_text1_tu11.S:5938) — erase VM bond slot */
void fn_01e2ec92(uint32_t slot)
{
    if (slot > 9u) {
        return;
    }
    uint8_t blank[59];
    rom_memset(blank, 0xFF, 59u);
    (void)fn_01e35320(slot + 118u, blank, 59u);

    uint8_t *vm = g_ram_10f6;
    fn_02005860();
    uint8_t old_ord = vm[4u + slot];
    vm[4u + slot] = 255u;
    uint32_t cap = vm[1] & 15u;
    for (uint32_t i = 0u; i < cap; i++) {
        uint8_t v = vm[4u + i];
        if (v != 255u && v > old_ord) {
            vm[4u + i] = (uint8_t)(v - 1u);
        }
    }
    if (vm[2] != 0u) {
        vm[2]--;
    }
    fn_02005864();
    (void)fn_01e35320(117u, vm, 14u);
}

/* sub_01e2ed04 (10_text1_tu11.S:5991) — store BLE bond record into VM */
uint32_t fn_01e2ed04(uint32_t role, const uint8_t *peer_addr,
                     uint32_t peer_type, const void *irk, const void *ltk,
                     const uint8_t *info)
{
    uint32_t flags = info[1];
    if (role != 0u) {
        flags = (flags & 12u) | (info[0] & 3u);
    }

    uint32_t rec_w[15];
    uint8_t *rec = (uint8_t *)(void *)rec_w;
    rom_memset(rec, 0xFF, 52u);
    uint8_t local_type = info[16];
    rec[52] = local_type;
    rom_memcpy(rec + 53u, info + 17u, 6u);

    uint8_t *vm = g_ram_10f6;
    if (vm[2] != 0u && (vm[1] & 15u) != 0u) {
        uint8_t tmp[60];
        uint32_t idx = 0u;
        do {
            if (fn_01e2caf6(tmp, idx & 0xFFu) != 0u && tmp[52] == local_type &&
                rom_memcmp(rec + 53u, tmp + 53u, 6u) == 0) {
                if (peer_type != 0u &&
                    ((flags & 4u) != 0u || (tmp[39] & 4u) != 0u)) {
                    if (rom_memcmp(irk, tmp, 16u) == 0 &&
                        fn_01e2eb1a(peer_addr, irk, tmp + 32u) == 1u) {
                        fn_01e2ec92(idx & 0xFFu);
                    }
                } else {
                    if (rom_memcmp(tmp + 32u, peer_addr, 6u) == 0) {
                        fn_01e2ec92(idx & 0xFFu);
                    }
                }
            }
            idx++;
        } while (idx < (uint32_t)(vm[1] & 15u));
    }

    uint32_t pt_bit = peer_type & 1u;
    rec[38] = (uint8_t)((rec[38] & 0xFEu) | pt_bit);

    if ((flags & 8u) != 0u) {
        rom_memcpy(rec + 32u, peer_addr, 6u);
    } else if (peer_type != 0u && (peer_addr[0] & 192u) == 64u) {
        rom_memset(rec + 32u, 0xFF, 6u);
    } else {
        rom_memcpy(rec + 32u, peer_addr, 6u);
        flags |= 8u;
    }

    if ((flags & 4u) != 0u) {
        rom_memcpy(rec, irk, 16u);
    } else {
        rom_memset(rec, 0xFF, 16u);
    }

    if ((flags & 1u) != 0u) {
        rom_memcpy(rec + 16u, ltk, 16u);
    } else {
        rom_memset(rec + 16u, 0xFF, 16u);
    }

    rec[39] = (uint8_t)flags;
    rec[38] = (uint8_t)(160u | ((info[2] << 2) & 12u) | ((role << 1) & 2u) |
                        pt_bit);
    rec[50] = info[3];
    rec[51] = (uint8_t)((info[4] & 15u) | (info[5] << 4));
    rec[48] = info[6];
    rec[49] = info[7];
    rom_memcpy(rec + 40u, info + 8u, 8u);

    uint32_t cap = vm[1] & 15u;
    uint32_t target = 255u;
    if (vm[2] >= cap) {
        if ((vm[1] & 48u) == 0u || cap == 0u) {
            return 0u;
        }
        target = 0u;
    }

    for (uint32_t i = 0u; i < cap; i++) {
        if (vm[4u + i] == target) {
            if (target != 255u) {
                fn_01e2ec92(i & 0xFFu);
            }
            if (fn_01e35320((118u + i) & 0xFFFFu, rec, 59u) < 1) {
                return 0u;
            }
            vm[3] = (uint8_t)i;
            vm[4u + i] = vm[2];
            vm[2]++;
            (void)fn_01e35320(117u, vm, 14u);
            return 1u;
        }
    }
    return 0u;
}

/* sub_01e2ef44 (10_text1_tu11.S:6225, absorbing fn_01e2efbc) — lookup bond */
uint32_t fn_01e2ef44(const uint8_t *peer_addr, uint32_t peer_type,
                     uint8_t *rec_out, uint32_t role_filter)
{
    uint8_t *vm = g_ram_10f6;
    if (vm[2] == 0u || (vm[1] & 15u) == 0u) {
        return 0u;
    }
    uint32_t idx = 0u;
    do {
        if (fn_01e2caf6(rec_out, idx & 0xFFu) != 0u) {
            if (role_filter == 255u ||
                (((uint32_t)rec_out[38] >> 1) & 1u) == role_filter) {
                if (peer_type != 0u) {
                    if (fn_01e2eb1a(peer_addr, rec_out, rec_out + 32u) == 1u) {
                        return 1u;
                    }
                } else {
                    if (rom_memcmp(rec_out + 32u, peer_addr, 6u) == 0) {
                        return 1u;
                    }
                }
            }
        }
        idx++;
    } while (idx < (uint32_t)(vm[1] & 15u));
    return 0u;
}

/* sub_01e2efc0 (10_text1_tu11.S:6287) — arg-swapped wrapper to fn_01e2ef44 */
uint32_t fn_01e2efc0(const uint8_t *peer_addr, uint32_t peer_type,
                     uint32_t role_filter, uint8_t *rec_out)
{
    return fn_01e2ef44(peer_addr, peer_type, rec_out, role_filter);
}

/* sub_01e2efcc (10_text1_tu11.S:6300) — l2cap_reserve_packet_buffer wrapper */
void fn_01e2efcc(void)
{
    fn_01e2d10a();
}

/* sub_01e2f418 (10_text1_tu11.S:6802) — read bond security level */
void fn_01e2f418(const uint8_t *peer_addr, uint32_t peer_type, uint8_t *out)
{
    uint8_t rec[60];
    if (fn_01e2ef44(peer_addr, peer_type, rec, 255u) != 0u) {
        *out = (uint8_t)((rec[38] >> 2) & 3u);
    } else {
        *out = 0u;
    }
}

/* sub_01e2f446 (10_text1_tu11.S:6836) — erase matching bond by peer addr */
void fn_01e2f446(const uint8_t *peer_addr, uint32_t peer_type)
{
    uint8_t *vm = g_ram_10f6;
    if (vm[2] == 0u || (vm[1] & 15u) == 0u) {
        return;
    }
    uint8_t rec[60];
    uint32_t idx = 0u;
    do {
        if (fn_01e2caf6(rec, idx & 0xFFu) != 0u &&
            (rec[38] & 240u) == 160u) {
            if (peer_type != 0u) {
                if (fn_01e2eb1a(peer_addr, rec, rec + 32u) == 1u) {
                    fn_01e2ec92(idx & 0xFFu);
                    return;
                }
            } else {
                if (rom_memcmp(peer_addr, rec + 32u, 6u) == 0) {
                    fn_01e2ec92(idx & 0xFFu);
                    return;
                }
            }
        }
        idx++;
    } while (idx < (uint32_t)(vm[1] & 15u));
}

/* sub_01e2f4dc (10_text1_tu11.S:6917) — can bond peer (capacity/policy check) */
uint32_t fn_01e2f4dc(const uint8_t *peer_addr, uint32_t peer_type)
{
    uint8_t *vm = g_ram_10f6;
    uint32_t cfg = vm[1];
    if ((cfg & 15u) == 0u || (cfg & 64u) != 0u) {
        return 0u;
    }
    if ((cfg & 48u) != 0u || vm[2] < (cfg & 15u)) {
        return 1u;
    }
    uint8_t rec[60];
    return (fn_01e2ef44(peer_addr, peer_type, rec, 255u) != 0u) ? 1u : 0u;
}

/* sub_01e2f51c (10_text1_tu11.S:6948) — stop timeout timer g_ram_10f4 */
void fn_01e2f51c(void)
{
    uint16_t id = *(const uint16_t *)(const void *)g_ram_10f4;
    if (id != 0u) {
        fn_01e325a0(id);
        *(uint16_t *)(void *)g_ram_10f4 = 0u;
    }
}

/* Inert mid-entry stubs suppressing absorbed shared-frame fragments */
void fn_01e2e67c(void) {}
void fn_01e2efbc(void) {}

#else
typedef int tk5_ble_btstack_ble_gap_host_stub_t;
#endif /* !TK5_HOST_TEST */
