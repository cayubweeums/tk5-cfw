/* TK5 JieLi BTstack L2CAP Channel/Signaling State Machine & PDU Router
 * (Slice 6 of asm/reloc/10_text1_tu11.S).
 *
 * Dissolves the final 16 gates (~1,221 insns) of 10_text1_tu11.S:
 *   fn_01e2d24e,
 *   fn_01e2d264 (+ absorbed fn_01e2d2fe),
 *   fn_01e2d302, fn_01e2d32c, fn_01e2d3a4, fn_01e2d3d0,
 *   fn_01e2d428, fn_01e2d85e,
 *   fn_01e2d89a (+ absorbed fn_01e2d8a6),
 *   fn_01e2d8aa (+ absorbed fn_01e2d8d4),
 *   fn_01e2dacc,
 *   fn_01e2dafa (+ absorbed fn_01e2df6e).
 */

#include <stddef.h>
#include <stdint.h>

#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

/* External C / asm callees */
extern void     fn_02005860(void);
extern void     fn_02005864(void);
extern void     fn_01e0109c(uint32_t pkt_type, uint32_t ch, const void *pkt,
                            uint32_t len);
extern uint32_t fn_01e14580(const void *params);
extern uint32_t fn_01e2bfc4(const void *buf, uint32_t pos);
extern uint32_t fn_01e2bfd2(void *iter);
extern void    *fn_01e2bfee(void *iter);
extern uint8_t *fn_01e2c00e(uint32_t handle);
extern void     fn_01e2c2ec(void *list_head, void *node);
extern void     fn_01e2cf44(void *list_head, void *node);
extern void     fn_01e2d07e(uint32_t handle, uint32_t code, uint32_t id, ...);
extern uint32_t fn_01e2d0e8(uint32_t handle);
extern void     fn_01e2d21a(uint32_t handle, uint32_t code, uint32_t id, ...);
extern void     fn_01e2d420(void *iter);
extern void     fn_01e42668(const void *addr, uint32_t mask, uint32_t opt);
extern void    *fn_01e426aa(uint32_t handle);

static inline uint32_t rfcomm_load_le32(const uint8_t *p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

/* sub_01e2d24e (10_text1_tu11.S:2856) — push channel back to pool at (void**)4 */
void fn_01e2d24e(void *node)
{
    void **head = (void **)(uintptr_t)4u;
    void *cur = *head;
    for (void *p = cur; p != NULL; p = *(void **)p) {
        if (p == node) {
            return;
        }
    }
    *(void **)node = cur;
    *head = node;
}

/* sub_01e2d264 (10_text1_tu11.S:2876, absorbing fn_01e2d2fe) — peer state op */
uint32_t fn_01e2d264(const void *addr, uint32_t op, uint32_t val)
{
    uint8_t *l2 = *(uint8_t **)(void *)g_ram_21f8;
    uint8_t *slot = l2 + 44u;

    if (rom_memcmp(addr, slot, 6u) == 0 && (slot[6] & 15u) == 10u) {
        uint8_t b6 = slot[6];
        switch (op) {
        case 36u:
            slot[7] = (uint8_t)val;
            return slot[7];
        case 37u:
            slot[6] = 0u;
            *(uint16_t *)(void *)(slot + 4u) = 0u;
            *(uint32_t *)(void *)slot = 0u;
            slot[7] = 32u;
            return slot[7];
        case 38u:
            slot[6] = (uint8_t)(10u | (val << 4));
            return slot[7];
        case 39u:
            return (uint32_t)b6 >> 4;
        default:
            return slot[7];
        }
    }

    if ((op | 2u) != 38u || (slot[6] & 15u) == 10u) {
        return 32u;
    }
    uint8_t prev = slot[6];
    rom_memcpy(slot, addr, 6u);
    slot[6] = (uint8_t)((prev & 240u) | 10u);
    if (op == 36u) {
        slot[7] = (uint8_t)val;
        slot[6] = 10u;
    } else {
        slot[7] = 32u;
        slot[6] = (uint8_t)(10u | (val << 4));
    }
    return val;
}

/* sub_01e2d302 (10_text1_tu11.S:2960) — dispatch L2CAP channel packet/event */
void fn_01e2d302(uint8_t *ch, uint32_t pkt_type, const void *pkt, uint32_t len)
{
    typedef void (*ch_cb_t)(uint32_t, uint32_t, const void *, uint32_t);
    typedef void (*fallback_cb_t)(void *, uint32_t, uint32_t, const void *,
                                  uint32_t);

    uintptr_t cb_raw = *(const uintptr_t *)(const void *)(ch + 12u);
    uint32_t local_cid = *(const uint16_t *)(const void *)(ch + 30u);
    if (cb_raw != 0u) {
        ch_cb_t cb = (ch_cb_t)cb_raw;
        cb(pkt_type, local_cid, pkt, len);
    } else {
        uint8_t *l2 = *(uint8_t **)(void *)g_ram_21f8;
        fallback_cb_t fb =
            (fallback_cb_t)(*(const uintptr_t *)(const void *)l2);
        fb(*(void **)(void *)(ch + 8u), pkt_type, local_cid, pkt, len);
    }
}

/* sub_01e2d32c (10_text1_tu11.S:2988) — emit L2CAP_EVENT_CHANNEL_OPENED */
void fn_01e2d32c(uint8_t *ch, uint32_t status)
{
    uint8_t evt[21];
    evt[0] = 112u;
    evt[1] = 19u;
    evt[2] = (uint8_t)status;
    rom_memcpy(evt + 3u, ch + 22u, 6u);

    uint16_t h4 = *(const uint16_t *)(const void *)(ch + 4u);
    uint16_t h28 = *(const uint16_t *)(const void *)(ch + 28u);
    uint16_t h30 = *(const uint16_t *)(const void *)(ch + 30u);
    uint16_t h32 = *(const uint16_t *)(const void *)(ch + 32u);
    uint16_t h34 = *(const uint16_t *)(const void *)(ch + 34u);
    uint16_t h36 = *(const uint16_t *)(const void *)(ch + 36u);

    evt[9] = (uint8_t)h4;
    evt[10] = (uint8_t)(h4 >> 8);
    evt[11] = (uint8_t)h28;
    evt[12] = (uint8_t)(h28 >> 8);
    evt[13] = (uint8_t)h30;
    evt[14] = (uint8_t)(h30 >> 8);
    evt[15] = (uint8_t)h32;
    evt[16] = (uint8_t)(h32 >> 8);
    evt[17] = (uint8_t)h34;
    evt[18] = (uint8_t)(h34 >> 8);
    evt[19] = (uint8_t)h36;
    evt[20] = (uint8_t)(h36 >> 8);
    fn_01e2d302(ch, 4u, evt, 21u);
}

/* sub_01e2d3a4 (10_text1_tu11.S:3039) — emit L2CAP_EVENT_CREDITS */
void fn_01e2d3a4(uint8_t *ch, uint32_t credits)
{
    uint8_t evt[5];
    uint16_t lcid = *(const uint16_t *)(const void *)(ch + 30u);
    evt[0] = 116u;
    evt[1] = 3u;
    evt[2] = (uint8_t)lcid;
    evt[3] = (uint8_t)(lcid >> 8);
    evt[4] = (uint8_t)credits;
    fn_01e2d302(ch, 4u, evt, 5u);
}

/* sub_01e2d3d0 (10_text1_tu11.S:3063) — emit CHANNEL_CLOSED & free channel */
void fn_01e2d3d0(uint8_t *ch)
{
    ch[18] = 1u;
    uint8_t evt[4];
    uint16_t lcid = *(const uint16_t *)(const void *)(ch + 30u);
    evt[0] = 113u;
    evt[1] = 2u;
    evt[2] = (uint8_t)lcid;
    evt[3] = (uint8_t)(lcid >> 8);
    fn_01e2d302(ch, 4u, evt, 4u);

    uint8_t *l2 = *(uint8_t **)(void *)g_ram_21f8;
    fn_01e2c2ec(l2 + 8u, ch);
    fn_01e2d24e(ch);
}

static inline uint8_t l2cap_next_sig_id(uint8_t *l2)
{
    uint8_t cur = l2[52];
    uint8_t nxt = (cur == 255u) ? 1u : (uint8_t)(cur + 1u);
    l2[52] = nxt;
    return nxt;
}

/* sub_01e2d428 (10_text1_tu11.S:3120) — L2CAP signaling & channel runner */
void fn_01e2d428(void)
{
    uint8_t *l2 = *(uint8_t **)(void *)g_ram_21f8;
    uint32_t shift = 1u;

    while (*(int32_t *)(void *)(l2 + 36u) != 0) {
        uint32_t code = l2[15];
        uint32_t p0 = *(const uint16_t *)(const void *)(l2 + 18u);
        uint32_t id = l2[14];
        uint32_t handle = *(const uint16_t *)(const void *)(l2 + 12u);

        if (code == 1u) {
            fn_01e2d07e(handle, 1u, id, p0);
        } else if (code == 2u) {
            fn_01e2d07e(handle, 3u, id, 0u, 0u, p0, 1u);
        } else if (code == 10u) {
            if (p0 == 2u) {
                uint32_t feat = *(const uint32_t *)(const void *)(l2 + 40u);
                fn_01e2d07e(handle, 11u, id, 2u, 0u, 4u, &feat);
            } else {
                fn_01e2d07e(handle, 11u, id, p0, 1u, 0u, 0u);
            }
        } else if (code == 20u) {
            if (fn_01e2d0e8(handle) == 0u) {
                l2 = *(uint8_t **)(void *)g_ram_21f8;
                shift = 0u;
                continue;
            }
            fn_01e2d21a(handle, 21u, id, 0u, 0u, 0u, 0u, p0);
        } else if (code == 31u) {
            if (fn_01e2d0e8(handle) == 0u) {
                l2 = *(uint8_t **)(void *)g_ram_21f8;
                shift = 0u;
                continue;
            }
            fn_01e2d21a(handle, 1u, id, p0, 0u, 0u);
        }

        l2 = *(uint8_t **)(void *)g_ram_21f8;
        int32_t cnt = *(int32_t *)(void *)(l2 + 36u);
        if ((shift & 1u) != 0u) {
            cnt--;
            *(int32_t *)(void *)(l2 + 36u) = cnt;
            if (cnt >= 1) {
                uint8_t *q = l2 + 20u;
                for (int32_t i = 0; i < cnt; i++, q += 8u) {
                    *(uint32_t *)(void *)(q - 4u) =
                        *(const uint32_t *)(const void *)(q + 4u);
                    *(uint32_t *)(void *)(q - 8u) =
                        *(const uint32_t *)(const void *)(q + 0u);
                }
            }
        }
    }

    uint8_t *ch = *(uint8_t **)(void *)(l2 + 8u);
    while (ch != NULL) {
        uint8_t *next = *(uint8_t **)(void *)ch;
        uint8_t st = ch[18];

        switch (st) {
        case 2u: {
            ch[18] = 3u;
            uint8_t bd[6];
            rom_memcpy(bd, ch + 22u, 6u);
            uint16_t mask = 0u;
            for (uint32_t bit = 0u; bit < 16u; bit++) {
                if (bit != 13u && ((225u >> bit) & 1u) == 0u) {
                    mask |= (uint16_t)(1u << bit);
                }
            }
            uint32_t f = rfcomm_load_le32(g_ram_10d0 + 17u);
            uint32_t opt = (((f & (1u << 20)) != 0u) ? 0xFFFFFFFFu : 0u) & 170u;
            fn_01e42668(bd, (uint32_t)(mask ^ 13062u), opt);
            break;
        }

        case 7u: {
            uint16_t sf = *(const uint16_t *)(const void *)(ch + 16u);
            if ((sf & 8u) != 0u) {
                uint16_t nsf =
                    (uint16_t)((sf & 0xFFF7u) | (((sf & 256u) >> 3) ^ 32u));
                *(uint16_t *)(void *)(ch + 16u) = nsf;
                uint32_t cont = (uint32_t)(sf & 256u) >> 8;

                if ((nsf & 512u) != 0u) {
                    uint8_t opt[4];
                    uint16_t v = *(const uint16_t *)(const void *)(ch + 52u);
                    opt[0] = ch[47];
                    opt[1] = 2u;
                    opt[2] = (uint8_t)v;
                    opt[3] = (uint8_t)(v >> 8);
                    fn_01e2d07e(*(const uint16_t *)(const void *)(ch + 4u), 5u,
                                ch[19],
                                *(const uint16_t *)(const void *)(ch + 32u),
                                cont, 3u, 4u, opt);
                    nsf = *(const uint16_t *)(const void *)(ch + 16u) & 0xFFDFu;
                    *(uint16_t *)(void *)(ch + 16u) = nsf;
                } else if ((nsf & 64u) != 0u) {
                    uint8_t opt[4];
                    uint16_t v = *(const uint16_t *)(const void *)(ch + 36u);
                    opt[0] = 1u;
                    opt[1] = 2u;
                    opt[2] = (uint8_t)v;
                    opt[3] = (uint8_t)(v >> 8);
                    fn_01e2d07e(*(const uint16_t *)(const void *)(ch + 4u), 5u,
                                ch[19],
                                *(const uint16_t *)(const void *)(ch + 32u),
                                cont, 0u, 4u, opt);
                    nsf = *(const uint16_t *)(const void *)(ch + 16u) & 0xFFBFu;
                    *(uint16_t *)(void *)(ch + 16u) = nsf;
                } else if ((int8_t)(sf & 0xFFu) >= 0) {
                    fn_01e2d07e(*(const uint16_t *)(const void *)(ch + 4u), 5u,
                                ch[19],
                                *(const uint16_t *)(const void *)(ch + 32u),
                                cont, 0u, 0u, 0u);
                    nsf = *(const uint16_t *)(const void *)(ch + 16u);
                }
                sf = nsf & 65279u;
                *(uint16_t *)(void *)(ch + 16u) = sf;
            } else if ((sf & 4u) != 0u) {
                sf = (uint16_t)((sf & 0xFFEBu) | 16u);
                *(uint16_t *)(void *)(ch + 16u) = sf;
                uint8_t *l2c = *(uint8_t **)(void *)g_ram_21f8;
                uint8_t sig_id = l2cap_next_sig_id(l2c);
                ch[20] = sig_id;
                if ((l2c[40] & 16u) == 0u) {
                    uint8_t opt[4];
                    uint16_t mtu = *(const uint16_t *)(const void *)(ch + 34u);
                    opt[0] = 1u;
                    opt[1] = 2u;
                    opt[2] = (uint8_t)mtu;
                    opt[3] = (uint8_t)(mtu >> 8);
                    fn_01e2d07e(*(const uint16_t *)(const void *)(ch + 4u), 4u,
                                sig_id,
                                *(const uint16_t *)(const void *)(ch + 32u), 0u,
                                4u, opt);
                    sf = *(const uint16_t *)(const void *)(ch + 16u);
                }
            }
            if ((sf & 34u) == 34u) {
                ch[18] = 8u;
                fn_01e2d32c(ch, 0u);
                fn_01e2d3a4(ch, 1u);
            }
            break;
        }

        case 10u:
            if (fn_01e2d264(ch + 22u, 35u, 0u) == 33u &&
                *(const uint16_t *)(const void *)(g_ram_10d0 + 8u) == 0u) {
                break;
            }
            if (ch[18] == 5u) {
                return;
            }
            {
                uint8_t *l2c = *(uint8_t **)(void *)g_ram_21f8;
                uint8_t sig_id = l2cap_next_sig_id(l2c);
                ch[20] = sig_id;
                ch[18] = 5u;
                fn_01e2d07e(*(const uint16_t *)(const void *)(ch + 4u), 10u,
                            sig_id, 2u);
            }
            break;

        case 11u:
            fn_01e2d07e(*(const uint16_t *)(const void *)(ch + 4u), 3u, ch[19],
                        0u, 0u, ch[21], 0u);
            if (ch[21] == 1u) {
                ch[18] = 15u;
            } else {
                uint8_t *l2c = *(uint8_t **)(void *)g_ram_21f8;
                fn_01e2c2ec(l2c + 8u, ch);
                fn_01e2d24e(ch);
            }
            break;

        case 12u:
            ch[18] = 7u;
            *(uint16_t *)(void *)(ch + 16u) |= 4u;
            fn_01e2d07e(*(const uint16_t *)(const void *)(ch + 4u), 3u, ch[19],
                        *(const uint16_t *)(const void *)(ch + 30u),
                        *(const uint16_t *)(const void *)(ch + 32u), 0u, 0u);
            break;

        case 13u: {
            uint8_t *l2c = *(uint8_t **)(void *)g_ram_21f8;
            uint8_t sig_id = l2cap_next_sig_id(l2c);
            ch[20] = sig_id;
            ch[18] = 9u;
            fn_01e2d07e(*(const uint16_t *)(const void *)(ch + 4u), 6u, sig_id,
                        *(const uint16_t *)(const void *)(ch + 32u),
                        *(const uint16_t *)(const void *)(ch + 30u));
            break;
        }

        case 14u:
            fn_01e2d07e(*(const uint16_t *)(const void *)(ch + 4u), 7u, ch[19],
                        *(const uint16_t *)(const void *)(ch + 30u),
                        *(const uint16_t *)(const void *)(ch + 32u));
            fn_01e2d3d0(ch);
            break;

        default:
            break;
        }
        ch = next;
    }

    void *iter[3];
    fn_01e2d420(iter);
    while (fn_01e2bfd2(iter) != 0u) {
        uint8_t *c = (uint8_t *)fn_01e2bfee(iter);
        if (*(const uint32_t *)(const void *)(c + 12u) > 1u) {
            continue;
        }
        uint16_t handle = *(const uint16_t *)(const void *)(c + 4u);
        if (fn_01e2d0e8(handle) == 0u) {
            continue;
        }
        uint32_t ustate = *(const uint32_t *)(const void *)(c + 44u);
        if (ustate == 1u) {
            *(uint32_t *)(void *)(c + 44u) = 0u;
            fn_01e2d21a(handle, 18u, c[48],
                        *(const uint16_t *)(const void *)(c + 50u),
                        *(const uint16_t *)(const void *)(c + 52u),
                        *(const uint16_t *)(const void *)(c + 54u),
                        *(const uint16_t *)(const void *)(c + 56u));
        } else if (ustate == 2u) {
            *(uint32_t *)(void *)(c + 44u) = 3u;
            fn_01e2d21a(handle, 19u, c[48], 0u);
        } else if (ustate == 4u) {
            *(uint32_t *)(void *)(c + 44u) = 0u;
            fn_01e2d21a(handle, 19u, c[48], 1u);
        }
    }
}

/* sub_01e2d85e (10_text1_tu11.S:3580) — enqueue L2CAP signaling response */
void fn_01e2d85e(uint32_t handle, uint32_t code, uint32_t id, uint32_t p0,
                 uint32_t p1)
{
    uint8_t *l2 = *(uint8_t **)(void *)g_ram_21f8;
    int32_t cnt = *(int32_t *)(void *)(l2 + 36u);
    if (cnt > 2) {
        return;
    }
    uint8_t *slot = l2 + 12u + ((uint32_t)cnt << 3);
    *(uint16_t *)(void *)(slot + 0u) = (uint16_t)handle;
    slot[3] = (uint8_t)code;
    slot[2] = (uint8_t)id;
    *(uint16_t *)(void *)(slot + 4u) = (uint16_t)p0;
    *(uint16_t *)(void *)(slot + 6u) = (uint16_t)p1;
    *(int32_t *)(void *)(l2 + 36u) = cnt + 1;
    fn_01e2d428();
}

/* sub_01e2d89a (10_text1_tu11.S:3614, absorbing fn_01e2d8a6) — pop channel */
void *fn_01e2d89a(void)
{
    void **head = (void **)(uintptr_t)4u;
    void *node = *head;
    if (node == NULL) {
        return NULL;
    }
    *head = *(void **)node;
    return node;
}

/* sub_01e2d8aa (10_text1_tu11.S:3636, absorbing fn_01e2d8d4) — sig handler */
void fn_01e2d8aa(uint8_t *ch, const uint8_t *sig)
{
    uint8_t code = sig[0];
    uint8_t st = ch[18];

    if (code == 6u) {
        if (st <= 13u && (((1u << st) & 9088u) != 0u)) {
            ch[19] = sig[1];
            ch[18] = 14u;
            fn_01e2d428();
        }
        return;
    }

    switch (st) {
    case 5u:
        if (code != 11u) {
            return;
        }
        ch[18] = 6u;
        {
            uint32_t end =
                (((uint32_t)sig[2] | ((uint32_t)sig[3] << 8)) + 4u) & 0xFFFFu;
            for (uint32_t pos = 4u; pos < end; pos = (pos + 4u) & 0xFFFFu) {
                uint32_t p2 = (pos + 2u) & 0xFFFFu;
                uint16_t status =
                    (uint16_t)sig[p2] | ((uint16_t)sig[p2 + 1u] << 8);
                uint16_t itype =
                    (uint16_t)sig[pos] | ((uint16_t)sig[pos + 1u] << 8);
                if (status == 0u && itype == 2u) {
                    const uint8_t *fp = sig + ((pos + 4u) & 0xFFFFu);
                    uint32_t mask = rfcomm_load_le32(fp);
                    *(uint32_t *)(void *)(ch + 40u) = mask;
                    if ((fp[0] & 16u) == 0u) {
                        ch[38] = 0u;
                    }
                    break;
                }
            }
            fn_01e2d07e(*(const uint16_t *)(const void *)(ch + 4u), 2u, ch[20],
                        *(const uint16_t *)(const void *)(ch + 28u),
                        *(const uint16_t *)(const void *)(ch + 30u));
        }
        return;

    case 6u:
        if (code != 3u) {
            return;
        }
        {
            uint16_t res = (uint16_t)sig[8] | ((uint16_t)sig[9] << 8);
            if (res == 1u) {
                return;
            }
            if (res != 0u) {
                ch[18] = 1u;
                fn_01e2d32c(ch, (sig[8] + 99u) & 0xFFu);
                uint8_t *l2 = *(uint8_t **)(void *)g_ram_21f8;
                fn_01e2c2ec(l2 + 8u, ch);
                fn_01e2d24e(ch);
                return;
            }
            *(uint16_t *)(void *)(ch + 32u) =
                (uint16_t)sig[4] | ((uint16_t)sig[5] << 8);
            ch[18] = 7u;
            *(uint16_t *)(void *)(ch + 16u) |= 4u;
        }
        return;

    case 7u:
        if (code == 5u) {
            uint16_t res = (uint16_t)sig[8] | ((uint16_t)sig[9] << 8);
            if (res == 1u) {
                uint8_t *l2 = *(uint8_t **)(void *)g_ram_21f8;
                if ((l2[40] & 16u) != 0u) {
                    ch[38] = 0u;
                    ch[18] = 7u;
                    uint16_t sf = *(const uint16_t *)(const void *)(ch + 16u);
                    *(uint16_t *)(void *)(ch + 16u) =
                        (uint16_t)((sf & 0xFFEBu) | 4u);
                } else {
                    ch[18] = 13u;
                }
            } else if (res == 0u) {
                *(uint16_t *)(void *)(ch + 16u) |= 2u;
            } else {
                ch[18] = 13u;
            }
        } else if (code == 4u) {
            uint16_t sf = *(const uint16_t *)(const void *)(ch + 16u);
            uint16_t nsf = sf | 8u;
            *(uint16_t *)(void *)(ch + 16u) = nsf;
            ch[19] = sig[1];
            if ((sig[6] & 1u) != 0u) {
                nsf = sf | 264u;
                *(uint16_t *)(void *)(ch + 16u) = nsf;
            }
            uint32_t end =
                (((uint32_t)sig[2] | ((uint32_t)sig[3] << 8)) + 4u) & 0xFFFFu;
            uint32_t pos = 8u;
            while (pos < end) {
                uint8_t raw_t = sig[pos];
                uint8_t olen = sig[(pos + 1u) & 0xFFFFu];
                uint8_t otype = raw_t & 0x7Fu;
                pos += 2u;
                if (otype == 1u && olen == 2u) {
                    const uint8_t *p = sig + (pos & 0xFFFFu);
                    *(uint16_t *)(void *)(ch + 36u) =
                        (uint16_t)p[0] | ((uint16_t)p[1] << 8);
                    nsf |= 64u;
                    *(uint16_t *)(void *)(ch + 16u) = nsf;
                }
                if (((uint8_t)(otype - 1u)) >= 6u) {
                    if ((int8_t)raw_t >= 0) {
                        ch[47] = otype;
                        const uint8_t *p = sig + (pos & 0xFFFFu);
                        *(uint16_t *)(void *)(ch + 52u) =
                            (uint16_t)p[0] | ((uint16_t)p[1] << 8);
                        nsf |= 512u;
                    } else {
                        nsf |= 256u;
                    }
                    *(uint16_t *)(void *)(ch + 16u) = nsf;
                }
                pos = (pos + olen) & 0xFFFFu;
            }
            if ((nsf & 256u) == 0u) {
                *(uint16_t *)(void *)(ch + 16u) = nsf | 1u;
            }
        }
        if ((*(const uint16_t *)(const void *)(ch + 16u) & 34u) == 34u) {
            ch[18] = 8u;
            fn_01e2d32c(ch, 0u);
            fn_01e2d3a4(ch, 1u);
        }
        return;

    case 9u:
        if (code == 7u) {
            fn_01e2d3d0(ch);
        }
        return;

    default:
        return;
    }
}

/* sub_01e2dacc (10_text1_tu11.S:3887) — find L2CAP channel by local_cid */
uint8_t *fn_01e2dacc(uint32_t local_cid)
{
    fn_02005860();
    uint8_t *l2 = *(uint8_t **)(void *)g_ram_21f8;
    uint8_t *ch = *(uint8_t **)(void *)(l2 + 8u);
    while (ch != NULL) {
        if (*(const uint16_t *)(const void *)(ch + 30u) == local_cid) {
            fn_02005864();
            return ch;
        }
        ch = *(uint8_t **)(void *)ch;
    }
    fn_02005864();
    return NULL;
}

/* sub_01e2dafa (10_text1_tu11.S:3915, absorbing fn_01e2df6e) — L2CAP RX */
void fn_01e2dafa(uint32_t pkt_type, const uint8_t *pkt, uint32_t len)
{
    if (pkt_type == 4u) {
        uint8_t ev = pkt[0];
        if (ev == 6u || ev == 8u || ev == 14u || ev == 15u) {
            fn_01e2d428();
        } else if (ev == 19u) {
            fn_01e2d428();
            uint8_t *l2 = *(uint8_t **)(void *)g_ram_21f8;
            for (uint8_t *ch = *(uint8_t **)(void *)(l2 + 8u); ch != NULL;
                 ch = *(uint8_t **)(void *)ch) {
                if (ch[18] == 8u) {
                    fn_01e2d3a4(ch, 1u);
                }
            }
        }
        uint8_t *l2 = *(uint8_t **)(void *)g_ram_21f8;
        typedef void (*hci_cb_t)(uint32_t, uint32_t, uint32_t, const uint8_t *,
                                 uint32_t);
        hci_cb_t cb = (hci_cb_t)(*(const uintptr_t *)(const void *)l2);
        cb(0u, 4u, 0u, pkt, len);
        return;
    }

    if (pkt_type != 2u) {
        return;
    }

    uint32_t cid = (uint32_t)pkt[6] | ((uint32_t)pkt[7] << 8);
    uint32_t handle = (uint32_t)pkt[0] | (((uint32_t)pkt[1] << 8) & 3840u);

    if (cid == 1u) { /* Classic L2CAP signaling */
        if (len >= 9u) {
            uint32_t off = 8u;
            do {
                const uint8_t *sig = pkt + off;
                uint8_t code = sig[0];
                uint8_t sig_id = sig[1];

                if (code == 0u || code == 9u || code >= 12u) {
                    fn_01e2d85e(handle & 0xFFFFu, 1u, sig_id, 0u, 0u);
                } else if (code == 10u) {
                    uint32_t itype = (uint32_t)sig[4] | ((uint32_t)sig[5] << 8);
                    fn_01e2d85e(handle & 0xFFFFu, 10u, sig_id, 0u, itype);
                } else if (code == 2u) {
                    uint32_t psm = (uint32_t)sig[4] | ((uint32_t)sig[5] << 8);
                    uint32_t scid = (uint32_t)sig[6] | ((uint32_t)sig[7] << 8);
                    for (uint8_t *p = g_ram_22a8; p < g_ram_22a8 + 24u;
                         p += 24u) {
                        if ((*(const uint32_t *)(const void *)(p + 12u) &
                             0x20000000u) != 0u) {
                            p[17] = 0u;
                        }
                    }
                    uint8_t *l2 = *(uint8_t **)(void *)g_ram_21f8;
                    uint8_t *svc = *(uint8_t **)(void *)(l2 + 4u);
                    while (svc != NULL &&
                           *(const uint16_t *)(const void *)(svc + 4u) != psm) {
                        svc = *(uint8_t **)(void *)svc;
                    }
                    if (svc == NULL) {
                        fn_01e2d85e(handle & 0xFFFFu, 2u, sig_id, scid, 2u);
                    } else {
                        void *bd = fn_01e426aa(handle & 0xFFFFu);
                        if (bd != NULL) {
                            uint8_t *ch = (uint8_t *)fn_01e2d89a();
                            if (ch == NULL) {
                                fn_01e2d85e(handle & 0xFFFFu, 2u, sig_id, scid,
                                            4u);
                            } else {
                                rom_memcpy(ch + 22u, bd, 6u);
                                *(uint16_t *)(void *)(ch + 28u) = (uint16_t)psm;
                                *(uint16_t *)(void *)(ch + 4u) =
                                    (uint16_t)handle;
                                *(void **)(void *)(ch + 8u) =
                                    *(void **)(void *)(svc + 8u);
                                *(void **)(void *)(ch + 12u) =
                                    *(void **)(void *)(svc + 12u);
                                uint16_t lcid =
                                    *(const uint16_t *)(const void *)(l2 + 54u);
                                *(uint16_t *)(void *)(l2 + 54u) =
                                    (uint16_t)(lcid + 1u);
                                *(uint16_t *)(void *)(ch + 30u) = lcid;
                                *(uint16_t *)(void *)(ch + 32u) =
                                    (uint16_t)scid;
                                uint16_t smtu =
                                    *(const uint16_t *)(const void *)(svc + 6u);
                                *(uint16_t *)(void *)(ch + 34u) = smtu;
                                uint16_t max_mtu =
                                    ((g_ram_10d0[21] & 1u) != 0u) ? 1006u : 672u;
                                *(uint16_t *)(void *)(ch + 36u) = max_mtu;
                                ch[19] = sig_id;
                                ch[38] = (l2[40] >> 2) & 4u;
                                uint16_t cap_mtu =
                                    ((g_ram_10d0[21] & 1u) != 0u) ? 1006u : 672u;
                                if (smtu > cap_mtu) {
                                    *(uint16_t *)(void *)(ch + 34u) = cap_mtu;
                                }
                                ch[18] = 4u;
                                *(uint16_t *)(void *)(ch + 16u) = 0u;
                                fn_01e2cf44(l2 + 8u, ch);

                                uint8_t evt[16];
                                evt[0] = 114u;
                                evt[1] = 14u;
                                rom_memcpy(evt + 2u, ch + 22u, 6u);
                                evt[8] = (uint8_t)handle;
                                evt[9] = (uint8_t)(handle >> 8);
                                evt[10] = (uint8_t)psm;
                                evt[11] = (uint8_t)(psm >> 8);
                                evt[12] = (uint8_t)lcid;
                                evt[13] = (uint8_t)(lcid >> 8);
                                evt[14] = (uint8_t)scid;
                                evt[15] = (uint8_t)(scid >> 8);
                                fn_01e2d302(ch, 4u, evt, 16u);
                            }
                        }
                    }
                } else {
                    uint8_t *l2 = *(uint8_t **)(void *)g_ram_21f8;
                    uint16_t dcid =
                        (uint16_t)sig[4] | ((uint16_t)sig[5] << 8);
                    for (uint8_t *ch = *(uint8_t **)(void *)(l2 + 8u);
                         ch != NULL; ch = *(uint8_t **)(void *)ch) {
                        if (*(const uint16_t *)(const void *)(ch + 4u) !=
                            (handle & 0xFFFFu)) {
                            continue;
                        }
                        if ((code & 1u) != 0u) {
                            if (ch[20] == sig_id) {
                                fn_01e2d8aa(ch, sig);
                                break;
                            }
                        } else {
                            if (*(const uint16_t *)(const void *)(ch + 30u) ==
                                dcid) {
                                fn_01e2d8aa(ch, sig);
                                break;
                            }
                        }
                    }
                }

                uint32_t slen = (uint32_t)sig[2] | ((uint32_t)sig[3] << 8);
                off = (off + slen + 4u) & 0xFFFFu;
            } while (off < len);
        }
    } else if (cid == 4u) { /* ATT fixed channel */
        typedef void (*fixed_cb_t)(uint32_t, uint32_t, const uint8_t *,
                                   uint32_t);
        fixed_cb_t cb =
            (fixed_cb_t)(*(const uintptr_t *)(const void *)g_ram_2208);
        if (cb != NULL) {
            cb(8u, handle & 0xFFFFu, pkt + 8u, (len - 8u) & 0xFFFFu);
        }
    } else if (cid == 5u) { /* LE L2CAP signaling */
        uint32_t slen = (uint32_t)pkt[10] | ((uint32_t)pkt[11] << 8);
        if ((slen + 12u) <= len) {
            const uint8_t *sig = pkt + 8u;
            uint8_t code = sig[0];
            uint8_t sig_id = sig[1];
            uint32_t plen = fn_01e2bfc4(sig, 2u);
            if (code == 7u) {
                /* ignore */
            } else if (code == 19u) {
                if (plen >= 2u) {
                    uint32_t res = fn_01e2bfc4(sig, 4u);
                    if (*(void **)(void *)g_ram_21fc != NULL) {
                        uint8_t evt[6];
                        evt[0] = 119u;
                        evt[1] = 4u;
                        evt[2] = (uint8_t)handle;
                        evt[3] = (uint8_t)(handle >> 8);
                        evt[4] = (uint8_t)res;
                        evt[5] = (uint8_t)(res >> 8);
                        fn_01e0109c(4u, 0u, evt, 6u);
                    }
                } else {
                    fn_01e2d85e(handle & 0xFFFFu, 31u, sig_id, 0u, 0u);
                }
            } else if (code == 18u && plen >= 8u) {
                uint8_t *c = fn_01e2c00e(handle & 0xFFFFu);
                if (c != NULL) {
                    if (c[40] != 0u) {
                        fn_01e2d85e(handle & 0xFFFFu, 31u, pkt[17], 0u, 0u);
                        fn_01e2d428();
                        return;
                    }
                    const uint16_t *lim = (const uint16_t *)(const void *)g_ram_21de;
                    uint32_t imin = fn_01e2bfc4(sig, 4u);
                    uint32_t imax = fn_01e2bfc4(sig, 6u);
                    uint32_t lat = fn_01e2bfc4(sig, 8u);
                    uint32_t sup = fn_01e2bfc4(sig, 10u);
                    if (imin >= lim[0] && imax <= lim[1] && lat >= lim[2] &&
                        lat <= lim[3] && sup >= lim[4] && sup <= lim[5] &&
                        fn_01e14580(pkt + 12u) == 0u) {
                        *(uint32_t *)(void *)(c + 44u) = 2u;
                        *(uint16_t *)(void *)(c + 50u) = (uint16_t)imin;
                        *(uint16_t *)(void *)(c + 52u) = (uint16_t)imax;
                        *(uint16_t *)(void *)(c + 54u) = (uint16_t)lat;
                        *(uint16_t *)(void *)(c + 56u) = (uint16_t)sup;
                    } else {
                        *(uint32_t *)(void *)(c + 44u) = 4u;
                    }
                    c[48] = sig_id;
                }
                if (*(void **)(void *)g_ram_21fc != NULL) {
                    uint8_t evt[10];
                    evt[0] = 118u;
                    evt[1] = 8u;
                    rom_memcpy(evt + 2u, pkt + 12u, 8u);
                    fn_01e0109c(4u, 0u, evt, 10u);
                }
            } else {
                fn_01e2d85e(handle & 0xFFFFu, 31u, sig_id, 0u, 0u);
            }
        }
    } else if (cid == 6u) { /* SMP fixed channel */
        typedef void (*fixed_cb_t)(uint32_t, uint32_t, const uint8_t *,
                                   uint32_t);
        fixed_cb_t cb =
            (fixed_cb_t)(*(const uintptr_t *)(const void *)(g_ram_2208 + 8u));
        if (cb != NULL) {
            cb(9u, handle & 0xFFFFu, pkt + 8u, (len - 8u) & 0xFFFFu);
        }
    } else {
        uint8_t *ch = fn_01e2dacc(cid);
        if (ch != NULL) {
            fn_01e2d302(ch, 6u, pkt + 8u, (len - 8u) & 0xFFFFu);
        }
    }

    fn_01e2d428();
}

/* Inert mid-entry stubs suppressing absorbed shared-frame fragments */
void fn_01e2d2fe(void) {}
void fn_01e2d8a6(void) {}
void fn_01e2d8d4(void) {}
void fn_01e2df6e(void) {}

#else
typedef int tk5_ble_btstack_rfcomm_host_stub_t;
#endif /* !TK5_HOST_TEST */
