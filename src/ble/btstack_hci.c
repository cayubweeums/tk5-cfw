/* TK5 JieLi BTstack HCI Command Ring, Varargs API & Packet/Event Pump
 * (Slice 4 of asm/reloc/10_text1_tu11.S).
 *
 * Dissolves 13 gates (~922 insns):
 *   fn_01e2c03c (alias tk5_fatfs_slot_nibble_half_match),
 *   fn_01e2c070, fn_01e2c0fe, fn_01e2c22a,
 *   fn_01e2c2dc (alias tk5_fatfs_rom_yield1),
 *   fn_01e2c308 (alias tk5_fatfs_flag_prep_c2dc),
 *   fn_01e2c338 (+ absorbed fn_01e2c388),
 *   fn_01e2efd0 (+ absorbed fn_01e2f020, fn_01e2f06c),
 *   fn_01e2f076, fn_01e2f0f0.
 */

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

extern const char ro_01e37895[];

/* External C / asm callees */
extern void     fn_02005860(void);
extern void     fn_02005864(void);
extern void     fn_0200587e(void);
extern uint8_t *fn_01e2c00e(uint32_t handle);
extern uint32_t fn_01e2c208(void);
extern void     fn_01e2c2fe(void *ptr);
extern void     fn_01e2d428(void);
extern void     fn_01e2e94c(uint32_t handle, uint32_t mtu);
extern void     fn_01e30f28(const void *args);
extern void     fn_01e30fc4(void);
extern void     fn_01e31bf8(void);
extern int32_t  fn_01e31c1a(uint32_t handle, uint32_t att_h, const void *buf,
                            uint32_t len);
extern int32_t  fn_01e31c74(uint32_t handle, uint32_t att_h, const void *buf,
                            uint32_t len);
extern void     fn_01e31cf6(void);
extern void     fn_01e32b90(void *ptr);
extern void     fn_01e33b00(void *cbuf, void *mem, uint32_t size);
extern uint32_t fn_01e33b18(void *cbuf, const void *src, uint32_t len);
extern uint32_t fn_01e33b7e(void *cbuf_len_field);
extern void     fn_01e33b80(void *cbuf);
extern uint32_t fn_01e33c2c(void *cbuf, void *dst, uint32_t len);
extern void     fn_01e41a96(void);
extern void     fn_01e41af6(uint32_t handle, uint32_t min_i, uint32_t max_i,
                            uint32_t lat, uint32_t sup, uint32_t ce_min,
                            uint32_t ce_max);
extern void     fn_01e41b2c(uint32_t en);
extern void     fn_01e41b3e(uint32_t min_i, uint32_t max_i, uint32_t adv_type,
                            uint32_t dir_type, const void *dir_addr,
                            uint32_t ch_map);
extern void     fn_01e41bae(uint32_t len, const void *data);
extern void     fn_01e41c04(uint32_t len, const void *data);
extern void     fn_01e41d50(uint32_t arg0, uint32_t arg1);
extern void     fn_01e41d70(uint32_t handle, uint32_t reason);
extern void     fn_01e41d90(const void *a0, const void *a1);
extern void     fn_01e41e4c(uint32_t arg0);
extern void     fn_01e41e72(void);
extern void     fn_01e41e82(uint32_t handle, uint32_t arg1);
extern void     fn_01e41ea2(uint32_t handle, uint32_t arg1);

/* sub_01e2c03c (10_text1_tu11.S:419) — lookup ATT CCCD config nibble */
uint32_t fn_01e2c03c(uint32_t conn_handle, uint32_t att_handle)
{
    uint8_t *base = *(uint8_t **)(void *)g_ram_2350;
    if (base == NULL) {
        return 0u;
    }
    const uint8_t *p = base + 2u;
    for (uint32_t i = 0u; i < 24u; i++, p += 4u) {
        uint16_t h1 = *(const uint16_t *)(const void *)p;
        if ((uint32_t)(h1 >> 4) == conn_handle &&
            *(const uint16_t *)(const void *)(p - 2u) == att_handle) {
            return (uint32_t)(h1 & 15u);
        }
    }
    return 0u;
}
uint32_t tk5_fatfs_slot_nibble_half_match(uint32_t conn_handle,
                                          uint32_t att_handle)
    __attribute__((alias("fn_01e2c03c")));

/* sub_01e2c070 (10_text1_tu11.S:452) — compute available ATT TX buffer bytes */
uint32_t fn_01e2c070(uint32_t conn_handle, uint32_t min_len, uint32_t use_aux)
{
    uint8_t *base = *(uint8_t **)(void *)g_ram_2350;
    if (base == NULL) {
        return 0u;
    }
    uint8_t *cbuf = (use_aux != 0u) ? *(uint8_t **)(void *)g_ram_2354
                                    : (base + 128u);

    uint32_t mtu = 20u;
    const uint8_t *slot = base + 98u;
    for (uint32_t i = 0u; i < 8u; i++, slot += 4u) {
        if (((uint32_t)*(const uint16_t *)(const void *)(slot - 2u) >> 6) ==
            conn_handle) {
            mtu = *(const uint16_t *)(const void *)slot;
            break;
        }
    }

    fn_02005860();
    uint32_t avail = *(const uint32_t *)(const void *)(cbuf + 28u) -
                     fn_01e33b7e(*(void **)(void *)(cbuf + 24u));
    uint32_t usable = 0u;
    if (avail >= 7u) {
        uint32_t chunk = (mtu + 6u) & 0xFFFFu;
        if (avail < chunk) {
            usable = avail - 6u;
        } else {
            uint32_t rem = avail % chunk;
            usable = (avail / chunk) * mtu;
            if (rem >= 7u) {
                usable += rem - 6u;
            }
        }
    }
    uint32_t ret = (usable >= min_len) ? usable : 0u;
    fn_02005864();
    return ret;
}

/* sub_01e2c0fe (10_text1_tu11.S:519) — enqueue ATT notify/indicate payload */
int32_t fn_01e2c0fe(uint32_t conn_handle, uint32_t att_handle,
                    const uint8_t *data, uint32_t len, uint32_t op_type,
                    uint32_t use_aux)
{
    uint8_t *base = *(uint8_t **)(void *)g_ram_2350;
    if (base == NULL) {
        return -98;
    }
    if (len == 0u) {
        return -95;
    }
    uint8_t *cbuf = (use_aux != 0u) ? *(uint8_t **)(void *)g_ram_2354
                                    : (base + 128u);

    uint16_t hdr[3];
    hdr[0] = (uint16_t)conn_handle;
    hdr[1] = (uint16_t)att_handle;
    uint32_t op_bits;
    if (op_type != 0u) {
        op_bits = op_type << 12;
        hdr[2] = (uint16_t)op_bits;
    } else {
        uint32_t cfg = fn_01e2c03c(conn_handle, (att_handle + 1u) & 0xFFFFu);
        op_bits = cfg << 12;
        hdr[2] = (uint16_t)op_bits;
        if ((cfg & 15u) == 0u) {
            return -93;
        }
    }

    uint32_t mtu = 20u;
    const uint8_t *slot = base + 98u;
    for (uint32_t i = 0u; i < 8u; i++, slot += 4u) {
        if (((uint32_t)*(const uint16_t *)(const void *)(slot - 2u) >> 6) ==
            conn_handle) {
            mtu = *(const uint16_t *)(const void *)slot;
            break;
        }
    }

    fn_02005860();
    if (fn_01e2c070(conn_handle, len, use_aux) == 0u) {
        fn_02005864();
        return -97;
    }

    uint32_t rem = len;
    const uint8_t *src = data;
    for (;;) {
        uint32_t chunk = ((rem & 0xFFFFu) > mtu) ? mtu : rem;
        uint32_t tag = (op_bits & 0xFFFFF000u) | (chunk & 0x0FFFu);
        op_bits = tag;
        hdr[2] = (uint16_t)tag;

        uint32_t n1 = fn_01e33b18(cbuf, hdr, 6u);
        uint32_t pay = chunk & 4095u;
        uint32_t n2 = fn_01e33b18(cbuf, src, pay);
        if (((n1 + n2) & 0xFFFFu) != (pay + 6u)) {
            fn_02005864();
            return -97;
        }
        src += (chunk & 0xFFFFu);
        rem -= chunk;
        if ((rem & 0xFFFFu) == 0u) {
            break;
        }
    }
    fn_02005864();
    return 0;
}

/* sub_01e2c22a (10_text1_tu11.S:659) — init ATT TX cbuf & slot table */
void fn_01e2c22a(uint32_t conn_handle, uint8_t *mem, uint32_t total_len,
                 uint32_t max_mtu)
{
    *(void **)(void *)g_ram_2350 = NULL;
    if (conn_handle == 0u || mem == NULL) {
        return;
    }
    if (total_len < (max_mtu + 195u) || max_mtu <= 19u) {
        fn_0200587e();
        return;
    }
    fn_02005860();
    *(uint8_t **)(void *)g_ram_2350 = mem;
    rom_memset(mem, 0, 188u);

    uint8_t *cbuf = mem + 128u;
    uint8_t *pkt_buf = cbuf + 60u;
    *(uint8_t **)(void *)(cbuf + 44u) = pkt_buf;
    *(uint16_t *)(void *)(cbuf + 48u) = (uint16_t)max_mtu;

    for (uint32_t off = 0u; off < 32u; off += 4u) {
        uint8_t *slot = mem + 96u + off;
        *(uint16_t *)(void *)(slot + 2u) = 20u;
        *(uint16_t *)(void *)slot |= 60u;
    }
    rom_memset(mem, 0, 96u);
    mem[178] = 0u;
    fn_01e33b00(cbuf, pkt_buf + max_mtu, (total_len - 188u - max_mtu) & 0xFFFFu);

    /* Literal constant 0xEFFE (mis-symbolized as g_ram_effe in 60_bss_syms.S) */
    if (((conn_handle - 1u) & 0xFFFFu) <= 0xEFFEu) {
        uint8_t *cur = *(uint8_t **)(void *)g_ram_2350;
        if (cur != NULL) {
            uint16_t v = *(const uint16_t *)(const void *)(cur + 96u);
            *(uint16_t *)(void *)(cur + 96u) =
                (uint16_t)((v & 63u) | ((conn_handle & 0x03FFu) << 6));
        }
    }
    fn_02005864();
}

/* sub_01e2c2dc (10_text1_tu11.S:729) — wake btstack task */
int fn_01e2c2dc(void)
{
    return rom_os_taskq_post_type(ro_01e37895, 255, 0, NULL);
}
int tk5_fatfs_rom_yield1(void) __attribute__((alias("fn_01e2c2dc")));

/* sub_01e2c308 (10_text1_tu11.S:775) — request btstack BLE teardown & wait */
void fn_01e2c308(uint32_t flags)
{
    uint8_t *st = g_ram_23b4;
    if (st[180] == 0u) {
        return;
    }
    st[180] = (uint8_t)((flags & 15u) | 160u);
    (void)fn_01e2c2dc();
    while (st[180] != 0u) {
        rom_os_time_dly(1u);
    }
    fn_01e2c2fe(st);
}
void tk5_fatfs_flag_prep_c2dc(uint32_t flags)
    __attribute__((alias("fn_01e2c308")));

/* sub_01e2c338 (10_text1_tu11.S:800, absorbing fn_01e2c388) — BLE API post */
int32_t fn_01e2c338(uint32_t op, uint32_t argc, ...)
{
    uint8_t *st = g_ram_23b4;
    if (st[180] == 0u) {
        return -94;
    }
    if ((int32_t)argc > 5) {
        return -99;
    }

    uint32_t words[6];
    words[0] = (argc << 16) | op;

    fn_02005860();
    uint32_t free_w = (*(const uint32_t *)(const void *)(st + 40u) -
                       fn_01e33b7e(*(void **)(void *)(st + 36u))) >> 2;
    if ((argc + 1u) > free_w) {
        fn_02005864();
        return -100;
    }

    va_list ap;
    va_start(ap, argc);
    if ((int32_t)(argc + 1u) >= 2) {
        for (uint32_t i = 0u; i < argc; i++) {
            words[1u + i] = va_arg(ap, uint32_t);
        }
    }
    va_end(ap);

    int32_t ret = 0;
    switch (op) {
    case 3u:
    case 4u:
        if ((int32_t)words[1] > 31) {
            ret = -95;
            fn_02005864();
            break;
        }
        (void)fn_01e33b18(st + 12u, words, (argc + 1u) << 2);
        fn_02005864();
        ret = 0;
        break;

    case 7u:
        fn_01e2c22a(words[1] & 0xFFFFu, (uint8_t *)(uintptr_t)words[2],
                    words[3] & 0xFFFFu, words[4] & 0xFFFFu);
        fn_02005864();
        break;

    case 9u:
        *(uint32_t *)(uintptr_t)words[1] = fn_01e2c070(fn_01e2c208(), 0u, 0u);
        fn_02005864();
        break;

    case 10u:
        ret = fn_01e2c0fe(fn_01e2c208(), words[1] & 0xFFFFu,
                          (const uint8_t *)(uintptr_t)words[2],
                          words[3] & 0xFFFFu, words[4] & 0xFFu, 0u);
        fn_02005864();
        break;

    case 14u:
        fn_02005864();
        break;

    case 24u:
        fn_01e2c22a(65520u, (uint8_t *)(uintptr_t)words[1],
                    words[2] & 0xFFFFu, words[3] & 0xFFFFu);
        fn_02005864();
        break;

    case 25u: {
        uint8_t *base = *(uint8_t **)(void *)g_ram_2350;
        if (base != NULL) {
            uint32_t handle = words[1];
            uint32_t slot_id = words[2];
            uint32_t role = words[3];
            fn_02005860();
            base = *(uint8_t **)(void *)g_ram_2350;
            uint32_t found = 0u;
            for (uint32_t i = 0u; i < 8u; i++) {
                uint16_t *sp = (uint16_t *)(void *)(base + 96u + i * 4u);
                uint16_t v = *sp;
                if ((uint32_t)(v & 3u) == role &&
                    (uint32_t)((v >> 2) & 15u) == slot_id) {
                    *sp = (uint16_t)((v & 63u) | ((handle & 0x03FFu) << 6));
                    *(uint16_t *)(void *)(base + 98u + (slot_id << 2)) = 20u;
                    if ((handle & 0xFFFFu) == 0u) {
                        *sp = (uint16_t)((handle << 6) | 60u);
                    }
                    found = 1u;
                    break;
                }
            }
            if (found == 0u && (handle & 0xFFFFu) != 0u) {
                for (uint32_t i = 0u; i < 8u; i++) {
                    uint16_t *sp = (uint16_t *)(void *)(base + 96u + i * 4u);
                    if ((*sp & 60u) == 60u) {
                        *(uint16_t *)(void *)(base + 98u + (slot_id << 2)) = 20u;
                        *sp = (uint16_t)(((slot_id << 2) & 60u) |
                                         ((handle & 0x03FFu) << 6) |
                                         (role & 3u));
                        break;
                    }
                }
            }
            fn_02005864();
            ret = 0;
        }
        fn_02005864();
        break;
    }

    case 26u:
        ret = fn_01e2c0fe(words[1] & 0xFFFFu, words[2] & 0xFFFFu,
                          (const uint8_t *)(uintptr_t)words[3],
                          words[4] & 0xFFFFu, words[5] & 0xFFu, 0u);
        fn_02005864();
        break;

    case 28u:
        *(uint32_t *)(uintptr_t)words[2] =
            fn_01e2c070(words[1] & 0xFFFFu, 0u, 0u);
        fn_02005864();
        break;

    case 32u: {
        uint8_t *base = *(uint8_t **)(void *)g_ram_2350;
        if (base != NULL) {
            uint32_t sel = words[0];
            fn_02005860();
            if (sel == 2u) {
                void *aux = *(void **)(void *)g_ram_2354;
                if (aux != NULL) {
                    fn_01e33b80(aux);
                }
            } else {
                base = *(uint8_t **)(void *)g_ram_2350;
                base[178] = 0u;
                fn_01e33b80(base + 128u);
            }
            fn_02005864();
        }
        fn_02005864();
        break;
    }

    case 33u: {
        uint8_t *mem = (uint8_t *)(uintptr_t)words[1];
        uint32_t sz = words[2] & 0xFFFFu;
        if (mem == NULL || sz == 0u) {
            *(void **)(void *)g_ram_2354 = NULL;
        } else if (*(void **)(void *)g_ram_2350 == NULL) {
            ret = -98;
        } else if (sz < 37u) {
            *(void **)(void *)g_ram_2354 = NULL;
            ret = -98;
        } else {
            *(uint8_t **)(void *)g_ram_2354 = mem;
            fn_01e33b00(mem, mem + 36u, sz - 36u);
        }
        fn_02005864();
        break;
    }

    case 34u:
        ret = fn_01e2c0fe(words[1] & 0xFFFFu, words[2] & 0xFFFFu,
                          (const uint8_t *)(uintptr_t)words[3],
                          words[4] & 0xFFFFu, words[5] & 0xFFu, 1u);
        fn_02005864();
        break;

    case 35u:
        *(uint32_t *)(uintptr_t)words[2] =
            fn_01e2c070(words[1] & 0xFFFFu, 0u, 1u);
        fn_02005864();
        break;

    default:
        (void)fn_01e33b18(st + 12u, words, (argc + 1u) << 2);
        fn_02005864();
        ret = 0;
        break;
    }

    (void)fn_01e2c2dc();
    if (op == 14u) {
        fn_01e2c308(words[1]);
    }
    return ret;
}

/* sub_01e2efd0 (10_text1_tu11.S:6308, absorbing f020, f06c) — send ATT TX */
uint32_t fn_01e2efd0(uint32_t conn_handle, uint32_t op_type,
                     uint32_t att_handle, const void *buf, uint32_t len)
{
    uint8_t *base = *(uint8_t **)(void *)g_ram_2350;
    uint32_t found = 0u;
    for (uint32_t i = 0u; i < 8u; i++) {
        if (((uint32_t)*(const uint16_t *)(const void *)(base + 96u + i * 4u) >>
             6) == conn_handle) {
            found = 1u;
            break;
        }
    }
    if (found == 0u) {
        base[178] = 0u;
        return 0u;
    }
    if ((op_type - 3u) < 4u) {
        base = *(uint8_t **)(void *)g_ram_2350;
        base[178] = 0u;
        return 0u;
    }

    int32_t st;
    if (op_type == 1u) {
        st = fn_01e31c1a(conn_handle, att_handle, buf, len);
    } else if (op_type == 2u) {
        st = fn_01e31c74(conn_handle, att_handle, buf, len);
    } else {
        base[178] = 0u;
        return 0u;
    }

    uint32_t ret = 0u;
    uint8_t retry = 1u;
    if (st == 87 || st == 144 || st == 148 || st == 149) {
        ret = 87u;
        retry = 1u;
    } else if (st == 0 || st == 84 || st == 86 || st == 151) {
        ret = 0u;
        retry = 0u;
    } else {
        ret = 0u;
        retry = 1u;
    }
    base = *(uint8_t **)(void *)g_ram_2350;
    base[178] = retry;
    return ret;
}

/* sub_01e2f076 (10_text1_tu11.S:6400) — drain queued ATT TX packets */
void fn_01e2f076(uint8_t *cbuf)
{
    for (;;) {
        uint8_t *base = *(uint8_t **)(void *)g_ram_2350;
        if (base[178] != 0u) {
            return;
        }
        if (fn_01e33b7e(*(void **)(void *)(cbuf + 24u)) == 0u) {
            return;
        }
        uint16_t hdr[3];
        (void)fn_01e33c2c(cbuf, hdr, 6u);
        uint32_t pay = hdr[2] & 4095u;
        if (pay != 0u) {
            base = *(uint8_t **)(void *)g_ram_2350;
            (void)fn_01e33c2c(cbuf, *(void **)(void *)(base + 172u), pay);
        }
        base = *(uint8_t **)(void *)g_ram_2350;
        if (fn_01e2efd0(hdr[0], (uint32_t)hdr[2] >> 12, hdr[1],
                        *(const void **)(const void *)(base + 172u),
                        pay) == 87u) {
            base = *(uint8_t **)(void *)g_ram_2350;
            rom_memcpy(base + 164u, hdr, 6u);
            return;
        }
    }
}

/* sub_01e2f0f0 (10_text1_tu11.S:6458) — btstack BLE run-loop pump */
void fn_01e2f0f0(void)
{
    uint8_t *st = g_ram_23b4;

    while (fn_01e33b7e(*(void **)(void *)(st + 36u)) != 0u) {
        uint8_t *cbuf = st + 12u;
        uint16_t hdr[2];
        uint32_t args[5];
        (void)fn_01e33c2c(cbuf, hdr, 4u);
        if (hdr[1] != 0u) {
            (void)fn_01e33c2c(cbuf, args, (uint32_t)hdr[1] << 2);
        }

        switch (hdr[0]) {
        case 1u:
            fn_01e41b2c(args[0] & 0xFFu);
            break;

        case 2u: {
            uint8_t zero6[6] = {0, 0, 0, 0, 0, 0};
            uint32_t itv = args[0] & 0xFFFFu;
            fn_01e41b3e(itv, itv, args[1] & 0xFFu, 0u, zero6, args[2] & 0xFFu);
            break;
        }

        case 3u:
            fn_01e41bae(args[0] & 0xFFu, (const void *)(uintptr_t)args[1]);
            break;

        case 4u:
            fn_01e41c04(args[0] & 0xFFu, (const void *)(uintptr_t)args[1]);
            break;

        case 5u:
            args[1] = 19u;
            /* fall through */
        case 31u:
            if (args[0] != 0u) {
                fn_01e41d70(args[0] & 0xFFFFu, args[1] & 0xFFu);
            }
            break;

        case 6u:
            *(uint32_t *)(void *)(st + 176u) = args[0];
            break;

        case 8u:
            fn_01e2e94c(fn_01e2c208(), args[0] & 0xFFFFu);
            break;

        case 11u: {
            const uint16_t *p = (const uint16_t *)(uintptr_t)args[1];
            uint16_t p0 = p[0], p1 = p[1], p2 = p[2], p3 = p[3];
            uint8_t *hci = fn_01e2c00e(args[0] & 0xFFFFu);
            if (hci != NULL) {
                *(uint16_t *)(void *)(hci + 50u) = p0;
                *(uint16_t *)(void *)(hci + 52u) = p1;
                *(uint16_t *)(void *)(hci + 54u) = p2;
                *(uint16_t *)(void *)(hci + 56u) = p3;
                *(uint32_t *)(void *)(hci + 44u) = 1u;
                hci[48] = g_ram_10ce[0];
                fn_01e2d428();
                g_ram_10ce[0]++;
            }
            break;
        }

        case 12u:
            fn_01e41d50(args[0] & 0xFFu, 1u);
            break;

        case 15u:
            fn_01e41d90((const void *)(uintptr_t)args[0],
                        (const void *)(uintptr_t)(args[0] + 6u));
            break;

        case 16u:
            fn_01e41e72();
            break;

        case 17u: {
            const uint8_t *ptr = (const uint8_t *)(uintptr_t)args[3];
            uint32_t dir_type = ptr[0];
            uint32_t itv = args[0] & 0xFFFFu;
            fn_01e41b3e(itv, itv, args[1] & 0xFFu, dir_type, ptr + 1u,
                        args[2] & 0xFFu);
            break;
        }

        case 18u:
            fn_01e41e82(args[0] & 0xFFFFu, args[1] & 0xFFu);
            break;

        case 19u:
            fn_01e41ea2(args[0] & 0xFFFFu, args[1] & 0xFFFFu);
            break;

        case 21u: {
            uint32_t field = args[0];
            uint32_t val = args[1];
            if (field == 0u) {
                g_ram_16c8[0] = (uint8_t)((g_ram_16c8[0] & 0xFCu) | (val & 3u));
            } else if (field == 1u) {
                g_ram_16c8[0] =
                    (uint8_t)((g_ram_16c8[0] & 0xF3u) | ((val << 2) & 12u));
            } else if (field == 2u) {
                g_ram_16c8[0] =
                    (uint8_t)((g_ram_16c8[0] & 0xCFu) | ((val << 4) & 48u));
            } else if (field == 3u) {
                g_ram_16c8[0] =
                    (uint8_t)((g_ram_16c8[0] & 0x3Fu) | ((val << 6) & 0xC0u));
            }
            break;
        }

        case 22u:
            fn_01e41d50(args[0] & 0xFFu, args[1] & 0xFFu);
            break;

        case 23u:
            fn_01e31bf8();
            break;

        case 27u:
            fn_01e2e94c(args[0] & 0xFFFFu, args[1] & 0xFFFFu);
            break;

        case 29u:
            fn_01e30f28(args);
            break;

        case 30u:
            fn_01e41e4c(args[0]);
            break;

        case 130u: {
            const uint16_t *p = (const uint16_t *)(uintptr_t)args[1];
            fn_01e41af6(args[0] & 0xFFFFu, p[0], p[1], p[2], p[3], 1u, 1u);
            break;
        }

        default:
            break;
        }
    }

    uint8_t *base = *(uint8_t **)(void *)g_ram_2350;
    if (base != NULL) {
        uint32_t did_tx = 0u;
        uint8_t *pend = base + 164u;
        if (pend[14] != 0u) {
            uint16_t tag = *(const uint16_t *)(const void *)(pend + 4u);
            (void)fn_01e2efd0(*(const uint16_t *)(const void *)pend,
                              (uint32_t)tag >> 12,
                              *(const uint16_t *)(const void *)(pend + 2u),
                              *(const void **)(const void *)(pend + 8u),
                              tag & 4095u);
            did_tx = 1u;
        }
        uint8_t *aux = *(uint8_t **)(void *)g_ram_2354;
        if (aux != NULL && fn_01e33b7e(*(void **)(void *)(aux + 24u)) != 0u) {
            fn_01e2f076(aux);
            did_tx = 1u;
        }
        base = *(uint8_t **)(void *)g_ram_2350;
        if (fn_01e33b7e(*(void **)(void *)(base + 152u)) != 0u) {
            fn_01e2f076(base + 128u);
            base = *(uint8_t **)(void *)g_ram_2350;
            did_tx = 1u;
        }
        if (did_tx != 0u && base != NULL) {
            for (uint32_t i = 0u; i < 8u; i++) {
                if (*(const uint16_t *)(const void *)(base + 96u + i * 4u) >=
                    64u) {
                    uint8_t mode = st[181] & 7u;
                    if (mode == 0u || mode == 2u) {
                        fn_01e31cf6();
                    }
                    break;
                }
            }
        }
    }

    typedef void (*hook_fn_t)(void);
    hook_fn_t hook = (hook_fn_t)(*(const uintptr_t *)(const void *)(st + 176u));
    if (hook != NULL) {
        hook();
    }

    if ((st[180] & 240u) == 160u &&
        *(void **)(void *)g_ram_1fc0 == NULL) {
        uint8_t *pool = *(uint8_t **)(void *)(g_ram_2390 + 4u);
        *(uint8_t **)(void *)g_ram_21f4 = pool;
        fn_01e30fc4();
        pool = *(uint8_t **)(void *)g_ram_21f4;
        if (*(void **)(void *)(pool + 8u) != NULL) {
            fn_01e32b90(*(void **)(void *)(pool + 8u));
            pool = *(uint8_t **)(void *)g_ram_21f4;
            *(void **)(void *)(pool + 8u) = NULL;
        }
        if (*(void **)(void *)(pool + 12u) != NULL) {
            fn_01e32b90(*(void **)(void *)(pool + 12u));
            pool = *(uint8_t **)(void *)g_ram_21f4;
            *(void **)(void *)(pool + 12u) = NULL;
        }
        if ((st[180] & 15u) != 0u) {
            fn_01e41a96();
        }
        st[180] = 0u;
    }
}

/* Inert mid-entry stubs suppressing absorbed shared-frame fragments */
void fn_01e2c388(void) {}
void fn_01e2f020(void) {}
void fn_01e2f06c(void) {}

#else
typedef int tk5_ble_btstack_hci_host_stub_t;
#endif /* !TK5_HOST_TEST */
