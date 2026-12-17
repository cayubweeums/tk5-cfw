/* TK5 JieLi BLE Baseband Control Dispatcher, Slot Allocator, Adv/ACL Setup & RX Decrypt
 * (Slice 3 of asm/reloc/30_text2_tu01.S).
 *
 * Dissolves all 15 remaining gates in 0x01e3daea..0x01e3e88c (1,268 insns):
 *   fn_01e3daea (+ alias tk5_algo_obj_method_call),
 *   fn_01e3e150, fn_01e3e17c, fn_01e3e1ac, fn_01e3e1b8, fn_01e3e2f4,
 *   fn_01e3e384, fn_01e3e39e,
 *   fn_01e3e43a (+ absorbed fn_01e3e464),
 *   fn_01e3e472, fn_01e3e680, fn_01e3e712, fn_01e3e85e, fn_01e3e88c.
 * (fn_01e3e2ea and fn_01e3e840 already live in src/power/fuel_lut.c.)
 */

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

#include "ac632n/mmio.h"
#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

#define BB_CSYNC() __asm__ volatile("csync" ::: "memory")

/* Embedded PHY vtable remaining in asm/reloc/30_text2_tu01.S */
extern const uint8_t emb_01e3cd9c[];

/* External C / asm callees */
extern void     fn_02005860(void);
extern void     fn_02005864(void);
extern void     fn_0200587e(void);
extern void     fn_01e03574(void *pkt);
extern void    *fn_01e15744(uint32_t pool_id, uint32_t size);
extern void     fn_01e1576e(void *q, void *node);
extern void    *fn_01e15788(void *q);
extern uint32_t fn_01e157ac(const void *buf, uint32_t pos);
extern void    *fn_01e1580c(uint32_t size);
extern void     fn_01e158e2(void *key, const void *nonce, const void *aad,
                            uint32_t aad_len, void *plain, uint32_t len,
                            void *cipher, void *mic, uint32_t mic_len,
                            uint32_t dir);
extern void    *fn_01e32b3a(uint32_t size);
extern void     fn_01e3ce4c(void *slot);
extern void     fn_01e3cea2(void *slot);
extern void     fn_01e3cef8(void *slot, int32_t us, uint32_t flag);
extern void     fn_01e3cf9e(void *slot, uint32_t cnt);
extern void     fn_01e3d090(void *slot, uint32_t cnt);
extern void     fn_01e3d2c0(void *ctx, uint32_t val);
extern void    *fn_01e3d420(uint32_t payload_len);
extern uint32_t fn_01e3d43c(const void *ptr);
extern void     fn_01e3d45a(void *slot, void *pkt, uint32_t buf_idx);
extern void     fn_01e3d71e(void *slot);
extern void     fn_01e3d85e(void *slot);
extern void     fn_01e3d90a(uint8_t *ctx, uint32_t addr_type, const uint8_t *addr);
extern void     fn_01e3d950(uint8_t *ctx, uint32_t addr_type, const uint8_t *addr);
extern void     fn_01e3d990(uint8_t *ctx, const uint8_t *ch_map);
extern void     fn_01e3da46(void *slot, uint32_t role, uint32_t flag, uint32_t mode);
extern void     fn_01e3da9a(void *slot, uint32_t instant);

static inline uint32_t bb_ctrl_slot_idx(const void *slot)
{
    uint8_t *root = *(uint8_t **)(void *)g_ram_5204;
    uint8_t *slots = *(uint8_t **)(void *)(root + 16u);
    return (uint32_t)((int32_t)((const uint8_t *)slot - slots) / 28);
}

static void bb_write_reg(const void *slot, uint32_t data, uint32_t idx_mask,
                         uint32_t reg_cmd)
{
    volatile uint32_t *ble1c = AC632N_MMIO_PTR(uint32_t, 0x001C801Cu);
    fn_02005860();
    BB_CSYNC();
    ble1c[1] = data;
    BB_CSYNC();
    ble1c[0] = ((bb_ctrl_slot_idx(slot) << 4) & idx_mask) | reg_cmd;
    fn_02005864();
}

/* tk5_algo_obj_method_call / sub_01e3daea (30_text2_tu01.S:1852) — BB ioctl */
void fn_01e3daea(void *slot_v, uint32_t cmd, ...)
{
    va_list ap;
    va_start(ap, cmd);

    if (cmd > 23u) {
        va_end(ap);
        return;
    }

    uint8_t *slot = (uint8_t *)slot_v;
    uint8_t *ctx = *(uint8_t **)(void *)slot;
    volatile uint32_t *ble = AC632N_MMIO_PTR(uint32_t, 0x001C8000u);

    switch (cmd) {
    case 0u: {
        const uint8_t *iv8 = va_arg(ap, const uint8_t *);
        rom_memcpy(ctx + 436u, iv8, 8u);
        break;
    }
    case 1u: {
        const void *key16 = va_arg(ap, const void *);
        rom_memcpy(ctx + 444u, key16, 16u);
        break;
    }
    case 2u: {
        uint32_t at = va_arg(ap, uint32_t) & 0xFFu;
        const uint8_t *addr = va_arg(ap, const uint8_t *);
        fn_01e3d90a(ctx, at, addr);
        break;
    }
    case 3u: {
        uint32_t at = va_arg(ap, uint32_t) & 0xFFu;
        const uint8_t *addr = va_arg(ap, const uint8_t *);
        fn_01e3d950(ctx, at, addr);
        break;
    }
    case 4u: {
        uint32_t val = va_arg(ap, uint32_t);
        uint32_t flag = va_arg(ap, uint32_t);
        bb_write_reg(slot, val, 3056u, 5125u);
        *(uint16_t *)(void *)(ctx + 356u) = (uint16_t)val;
        ctx[355] = (uint8_t)(flag + 1u);
        uint16_t h = *(uint16_t *)(void *)(ctx + 326u);
        *(uint16_t *)(void *)(ctx + 326u) = (uint16_t)((h & 0xE0FFu) | 7680u);
        if ((h & 8192u) == 0u) {
            *(uint16_t *)(void *)(ctx + 96u) = 30u;
            *(uint16_t *)(void *)(ctx + 94u) = 30u;
        }
        break;
    }
    case 5u: {
        uint32_t a0 = va_arg(ap, uint32_t);
        uint32_t a1 = va_arg(ap, uint32_t);
        *(uint16_t *)(void *)(ctx + 34u) = (uint16_t)a1;
        *(uint16_t *)(void *)(ctx + 36u) = (uint16_t)(a1 >> 16);
        *(uint16_t *)(void *)(ctx + 274u) = (uint16_t)a0;
        *(uint32_t *)(void *)(ctx + 336u) = a1;
        break;
    }
    case 6u: {
        const uint8_t *cfg = va_arg(ap, const uint8_t *);
        *(void **)(void *)g_ram_16cc = ctx;

        uint16_t h326 = *(uint16_t *)(void *)(ctx + 326u);
        *(uint16_t *)(void *)(ctx + 326u) = (uint16_t)((h326 & 0xE0FFu) | 7168u);
        if ((h326 & 8192u) == 0u) {
            *(uint16_t *)(void *)(ctx + 96u) = 28u;
            *(uint16_t *)(void *)(ctx + 94u) = 28u;
        }

        *(uint16_t *)(void *)(ctx + 0u) = 32768u;
        *(uint16_t *)(void *)(ctx + 14u) &= (uint16_t)~2u;
        *(uint16_t *)(void *)(ctx + 16u) = 0u;
        *(uint16_t *)(void *)(ctx + 10u) = (uint16_t)fn_01e157ac(cfg, 0u);
        *(uint16_t *)(void *)(ctx + 12u) = (uint16_t)fn_01e157ac(cfg, 2u);
        *(uint16_t *)(void *)(ctx + 68u) = (uint16_t)fn_01e157ac(cfg + 4u, 0u);
        *(uint16_t *)(void *)(ctx + 70u) = cfg[6];

        uint16_t h8 = *(uint16_t *)(void *)(ctx + 8u);
        *(uint16_t *)(void *)(ctx + 8u) = (uint16_t)((h8 & ~512u) | 7172u);

        uint16_t h98 = *(uint16_t *)(void *)(ctx + 98u);
        *(uint16_t *)(void *)(ctx + 98u) = (uint16_t)((h98 & ~48u) | 16u);
        ctx[100] |= 1u;
        ctx[101] |= 1u;

        uint8_t *cur = *(uint8_t **)(void *)slot;
        if (slot[14] == 0u) {
            *(uint16_t *)(void *)cur =
                (uint16_t)((*(uint16_t *)(void *)cur & 32768u) | 4u);
        }

        bb_write_reg(slot, 0u, 3056u, 5125u);
        *(uint16_t *)(void *)(cur + 356u) = 0u;
        cur[355] = 1u;
        ctx[355] = 0u;

        if (ctx[343] == 3u) {
            bb_write_reg(slot, 0u, 4080u, 4101u);
            fn_01e3cf9e(slot, ((uint32_t)*(const uint16_t *)(const void *)(cfg + 8u) << 1) + 4u);
            fn_01e3da46(slot, 6u, 0u, *(const uint16_t *)(const void *)(cfg + 12u));
        } else {
            uint32_t w8 = *(const uint16_t *)(const void *)(cfg + 8u);
            fn_01e3da9a(slot, (w8 != 0u) ? ((w8 << 1) - 1u) : 0u);
            uint32_t mode = ((*(uint8_t **)(void *)g_ram_5204)[32] <= 1u)
                                ? *(const uint16_t *)(const void *)(cfg + 12u)
                                : 0u;
            fn_01e3da46(slot, 7u, (mode != 0u) ? 1u : 0u, mode);
            uint32_t w22 = *(const uint16_t *)(const void *)(cfg + 22u);
            *(uint16_t *)(void *)(ctx + 72u) = (uint16_t)(w22 / 625u);
            *(uint16_t *)(void *)(ctx + 74u) = (uint16_t)((w22 % 625u) | 20480u);
            if (ctx[340] == 0u) {
                *(uint32_t *)(void *)(ctx + 328u) = w22;
            }
            *(uint16_t *)(void *)(slot + 12u) = (uint16_t)w22;
            *(uint16_t *)(void *)(ctx + 352u) = 6u;
        }

        bb_write_reg(slot, 0u, 4080u, 8197u);
        cur = *(uint8_t **)(void *)slot;
        bb_write_reg(slot, 0u, 1008u, 3077u);
        *(uint16_t *)(void *)(cur + 88u) = 0u;

        uint32_t win = (uint32_t)cfg[7] * 1250u + 1250u;
        *(uint16_t *)(void *)(ctx + 34u) = (uint16_t)win;
        *(uint16_t *)(void *)(ctx + 36u) = (uint16_t)(win >> 16);
        *(uint16_t *)(void *)(ctx + 274u) = 50u;
        *(uint32_t *)(void *)(ctx + 336u) = win;

        fn_01e3cef8(slot,
                    (int32_t)((uint32_t)*(const uint16_t *)(const void *)(cfg + 10u) * 1250u),
                    1u);
        fn_01e3d990(ctx, cfg + 16u);

        uint32_t hop = cfg[21] & 31u;
        bb_write_reg(slot, hop | (hop << 8) | 32768u, 2032u, 6149u);

        fn_01e03574(*(void **)(void *)(ctx + 392u));
        fn_01e03574(*(void **)(void *)(ctx + 396u));
        *(void **)(void *)(ctx + 392u) = NULL;
        *(void **)(void *)(ctx + 396u) = NULL;
        ctx[341] = 0u;

        uint32_t bit = ((uint32_t)*(uint16_t *)(void *)(ctx + 14u) << 2) & 4u;
        *(uint16_t *)(void *)(ctx + 22u) = 0u;
        *(uint16_t *)(void *)(ctx + 26u) = (uint16_t)(bit | 1u);
        *(uint16_t *)(void *)(ctx + 24u) = 0u;
        *(uint16_t *)(void *)(ctx + 28u) = (uint16_t)(bit ^ 5u);
        break;
    }
    case 7u: {
        const uint8_t *cfg = va_arg(ap, const uint8_t *);
        uint32_t w8 = *(const uint16_t *)(const void *)(cfg + 8u);
        uint32_t win = (uint32_t)cfg[7] * 1250u + 625u;
        uint32_t inst;

        if (ctx[343] == 6u) {
            *(uint16_t *)(void *)(ctx + 34u) = (uint16_t)win;
            *(uint16_t *)(void *)(ctx + 36u) = (uint16_t)(win >> 16);
            *(uint16_t *)(void *)(ctx + 274u) = 50u;
            *(uint32_t *)(void *)(ctx + 336u) = win;
            fn_01e3da46(slot, 6u, 0u, *(const uint16_t *)(const void *)(cfg + 12u));
            inst = w8 << 1;
        } else {
            win += *(const uint16_t *)(const void *)(cfg + 24u);
            *(uint16_t *)(void *)(ctx + 34u) = (uint16_t)win;
            *(uint16_t *)(void *)(ctx + 36u) = (uint16_t)(win >> 16);
            *(uint16_t *)(void *)(ctx + 274u) = 50u;
            *(uint32_t *)(void *)(ctx + 336u) = win;

            uint32_t mode = ((*(uint8_t **)(void *)g_ram_5204)[32] <= 1u)
                                ? *(const uint16_t *)(const void *)(cfg + 12u)
                                : 0u;
            fn_01e3da46(slot, 7u, (mode != 0u) ? 1u : 0u, mode);
            uint32_t w22 = *(const uint16_t *)(const void *)(cfg + 22u);
            *(uint16_t *)(void *)(ctx + 72u) = (uint16_t)(w22 / 625u);
            *(uint16_t *)(void *)(ctx + 74u) = (uint16_t)((w22 % 625u) | 20480u);
            inst = (w8 != 0u) ? ((w8 << 1) - 1u) : 0u;
            if (ctx[340] == 0u) {
                *(uint32_t *)(void *)(ctx + 328u) = w22;
            }
        }
        fn_01e3da9a(slot, inst);
        fn_01e3cef8(slot,
                    (int32_t)((uint32_t)*(const uint16_t *)(const void *)(cfg + 10u) * 1250u),
                    1u);
        break;
    }
    case 8u:
        fn_01e3d990(ctx, va_arg(ap, const uint8_t *));
        break;
    case 9u: {
        uint32_t at = va_arg(ap, uint32_t) & 0xFFu;
        const uint8_t *addr = va_arg(ap, const uint8_t *);
        uint16_t h60 = *(uint16_t *)(void *)(ctx + 60u);
        h60 = (uint16_t)((h60 & 126u) | ((at != 0u) ? 256u : 0u) | 17u);
        *(uint16_t *)(void *)(ctx + 60u) = h60;
        *(uint16_t *)(void *)(ctx + 62u) = (uint16_t)addr[0] | ((uint16_t)addr[1] << 8);
        *(uint16_t *)(void *)(ctx + 64u) = (uint16_t)addr[2] | ((uint16_t)addr[3] << 8);
        *(uint16_t *)(void *)(ctx + 66u) = (uint16_t)addr[4] | ((uint16_t)addr[5] << 8);
        *(uint16_t *)(void *)(ctx + 8u) &= (uint16_t)~8u;
        break;
    }
    case 10u: {
        uint8_t en = (uint8_t)va_arg(ap, uint32_t);
        ctx[425] = en;
        if (en == 0u) {
            *(uint32_t *)(void *)(ctx + 428u) = 0u;
            ctx[426] = 0u;
        }
        break;
    }
    case 11u: {
        uint8_t en = (uint8_t)va_arg(ap, uint32_t);
        ctx[424] = en;
        if (en == 0u) {
            *(uint32_t *)(void *)(ctx + 432u) = 0u;
            ctx[427] = 0u;
        }
        break;
    }
    case 13u: {
        uint32_t at = va_arg(ap, uint32_t) & 0xFFu;
        const void *addr = va_arg(ap, const void *);
        *(uint16_t *)(void *)(ctx + 6u) &= (uint16_t)~8u;
        ctx[368] = (at != 0u) ? 1u : 0u;
        rom_memcpy(ctx + 369u, addr, 6u);
        uint8_t *arena = *(uint8_t **)(void *)g_ram_5204;
        rom_memcpy(arena + *(uint16_t *)(void *)(ctx + 18u), addr, 6u);
        rom_memcpy(arena + *(uint16_t *)(void *)(ctx + 20u), addr, 6u);
        break;
    }
    case 15u:
        *(uint16_t *)(void *)(ctx + 498u) = (uint16_t)va_arg(ap, uint32_t);
        break;
    case 17u:
        ctx[508] = (uint8_t)va_arg(ap, uint32_t);
        break;
    case 18u:
        ctx[509] = (uint8_t)va_arg(ap, uint32_t);
        break;
    case 19u: {
        uint32_t *out = va_arg(ap, uint32_t *);
        void *q = ctx + 400u;
        *out = (*(void **)q == q) ? 1u : 0u;
        break;
    }
    case 20u: {
        uint32_t v = va_arg(ap, uint32_t);
        if (ble[0] != 0u) {
            ble[13] = 1u | ((v & 0xFFFFu) << 8);
        }
        break;
    }
    case 21u: {
        const uint8_t *p = va_arg(ap, const uint8_t *);
        uint8_t n = *p++;
        rom_memcpy(ctx + 535u, p, n);
        ctx[534] = n;
        ctx[598] |= 1u;
        break;
    }
    case 22u: {
        const uint8_t *p = va_arg(ap, const uint8_t *);
        uint8_t n = *p++;
        rom_memcpy(ctx + 567u, p, n);
        ctx[566] = n;
        ctx[598] |= 2u;
        break;
    }
    case 23u:
        *(uint16_t *)(void *)(ctx + 352u) = (uint16_t)va_arg(ap, uint32_t);
        fn_01e3d85e(slot);
        break;
    default:
        break;
    }

    va_end(ap);
}
extern void tk5_algo_obj_method_call(void *slot_v, uint32_t cmd, ...)
    __attribute__((alias("fn_01e3daea")));

/* sub_01e3e150 (30_text2_tu01.S:2517) — allocate BB slot 0 descriptor */
void *fn_01e3e150(void)
{
    uint8_t *root = *(uint8_t **)(void *)g_ram_5204;
    void *slot = NULL;
    if (*(uint16_t *)(void *)root == 0u) {
        slot = *(void **)(void *)(root + 16u);
        rom_memset(slot, 0, 28u);
    }
    if (slot == NULL) {
        fn_0200587e();
    }
    fn_01e3cea2(slot);
    return slot;
}

/* sub_01e3e17c (30_text2_tu01.S:2543) — allocate BB context block (624 B) */
void *fn_01e3e17c(void)
{
    uint8_t *root = *(uint8_t **)(void *)g_ram_5204;
    uint8_t *ctx = *(uint8_t **)(void *)(root + 20u);
    if (ctx[620] != 0u) {
        fn_0200587e();
        return NULL;
    }
    rom_memset(ctx, 0, 624u);
    ctx[620] = 1u;
    return ctx;
}

/* sub_01e3e1ac (30_text2_tu01.S:2569) — clear slot role and stop slot */
void fn_01e3e1ac(void *slot_v)
{
    uint8_t *ctx = *(uint8_t **)(void *)slot_v;
    ctx[343] = 0u;
    fn_01e3ce4c(slot_v);
}

/* sub_01e3e1b8 (30_text2_tu01.S:2580) — open & initialize a BB slot + ctx */
void *fn_01e3e1b8(void)
{
    uint8_t *slot = (uint8_t *)fn_01e3e150();
    uint8_t *ctx = (uint8_t *)fn_01e3e17c();
    *(uint8_t **)(void *)slot = ctx;

    uint8_t *root = *(uint8_t **)(void *)g_ram_5204;
    uint32_t idx = bb_ctrl_slot_idx(slot) & 0xFFu;
    *(uint16_t *)(void *)(root + (idx << 1)) =
        (uint16_t)(fn_01e3d43c(ctx) | 32768u);

    ctx = *(uint8_t **)(void *)slot;
    *(uint16_t *)(void *)(ctx + 0u) = 0u;
    *(uint16_t *)(void *)(ctx + 2u) = 0u;
    /* Literal 0xD388 (mis-symbolized as g_ram_d388) */
    *(uint16_t *)(void *)(ctx + 4u) = 0xD388u;
    *(uint16_t *)(void *)(ctx + 72u) = 0u;
    *(uint16_t *)(void *)(ctx + 74u) = 20967u;
    *(uint16_t *)(void *)(ctx + 10u) = 0xBED6u; /* 20967 + 27887 */
    *(uint16_t *)(void *)(ctx + 12u) = 0x8E89u; /* 48854 - 12365 */
    *(uint16_t *)(void *)(ctx + 68u) = 21845u;
    *(uint16_t *)(void *)(ctx + 70u) = 85u;
    *(uint16_t *)(void *)(ctx + 8u) = 40u;
    *(uint16_t *)(void *)(ctx + 18u) = 1u;
    *(uint16_t *)(void *)(ctx + 20u) = 1u;
    *(uint16_t *)(void *)(ctx + 8u) |= 512u;
    *(uint16_t *)(void *)(ctx + 98u) |= 6u;
    ctx[102] &= (uint8_t)~1u;
    ctx[103] &= (uint8_t)~1u;

    fn_01e3d2c0(ctx, 10u);

    int32_t drift = 0;
    if (g_ram_1148[12] != 0u) {
        int32_t neg = -(int32_t)*(uint16_t *)(void *)(g_ram_1148 + 10u);
        drift = (neg << 20) / 24000;
    }
    *(int32_t *)(void *)(ctx + 292u) = drift;

    *(uint16_t *)(void *)(ctx + 96u) = 257u;
    *(uint16_t *)(void *)(ctx + 94u) = 1u;
    *(uint16_t *)(void *)(ctx + 14u) = 0u;
    *(uint16_t *)(void *)(ctx + 16u) = 0u;
    *(uint16_t *)(void *)(ctx + 22u) = 0u;
    *(uint16_t *)(void *)(ctx + 26u) = 1u;
    *(uint16_t *)(void *)(ctx + 24u) = 0u;
    *(uint16_t *)(void *)(ctx + 28u) = 1u;
    *(uint16_t *)(void *)(ctx + 54u) = 255u;
    /* Literal 0x8295 (mis-symbolized as g_ram_8295) */
    *(uint16_t *)(void *)(ctx + 92u) = 0x8295u;
    *(uint16_t *)(void *)(ctx + 60u) = 0u;
    *(uint16_t *)(void *)(ctx + 76u) = 0u;
    *(uint16_t *)(void *)(ctx + 78u) = 0u;
    *(uint16_t *)(void *)(ctx + 80u) = 0u;

    uint32_t all_ch_w[2];
    all_ch_w[0] = 0xFFFFFFFFu;
    ((uint8_t *)(void *)all_ch_w)[4] = 0xFFu;
    fn_01e3d990(ctx, (const uint8_t *)(const void *)all_ch_w);

    if (*(void **)(void *)slot != NULL) {
        void *aux = fn_01e1580c(40u);
        ctx = *(uint8_t **)(void *)slot;
        *(void **)(void *)(ctx + 492u) = aux;
        root = *(uint8_t **)(void *)g_ram_5204;
        root[32] = (uint8_t)(root[32] + 1u);
    }

    void **p = (void **)(void *)(ctx + 384u);
    p[4] = &p[4];
    p[5] = &p[4];
    p[8] = &p[8];
    p[9] = &p[8];
    p[6] = &p[6];
    p[7] = &p[6];
    p[3] = NULL;
    p[2] = NULL;
    p[1] = NULL;
    p[0] = NULL;

    fn_01e3e1ac(slot);
    return slot;
}

/* sub_01e3e2f4 (30_text2_tu01.S:2719) — program advertising channel map */
void fn_01e3e2f4(void *slot, uint32_t ch_mask)
{
    uint32_t first_ch = 0u;
    uint32_t hi = 0u;
    uint32_t ch_val = 9472u; /* 37 << 8 */

    for (uint32_t i = 0u; i < 3u; i++, ch_val += 256u) {
        if (((1u << i) & ch_mask) != 0u) {
            if ((first_ch & 0xFFu) == 0u) {
                first_ch = 37u + i;
            } else {
                hi = (ch_val - (first_ch << 8)) & 0xFF00u;
                break;
            }
        }
    }

    uint32_t lo = ((((ch_mask << 6) & 64u) | ((ch_mask << 5) & 128u)) ^ 64u) |
                  first_ch;
    uint32_t reg_val = hi | (lo & 0xFFu) | 16384u;
    bb_write_reg(slot, reg_val, 2032u, 6149u);
}

/* sub_01e3e384 (30_text2_tu01.S:2783) — allocate zeroed adv/ACL PDU (pool 1) */
void *fn_01e3e384(uint32_t payload_len)
{
    void *p = fn_01e15744(1u, payload_len + 24u);
    if (p != NULL) {
        rom_memset(p, 0, 20u);
    }
    return p;
}

/* sub_01e3e39e (30_text2_tu01.S:2802) — build ADV_IND / ADV_DIRECT / SCAN_IND PDU */
void fn_01e3e39e(uint8_t *ctx, uint8_t *pkt, uint32_t adv_type,
                 uint32_t data_len, const void *data)
{
    if (adv_type == 0u || adv_type == 2u || adv_type == 6u) {
        uint16_t h16 = *(uint16_t *)(void *)(pkt + 16u);
        h16 = (uint16_t)((h16 & ~63u) | (adv_type & 15u));
        pkt[18] = (uint8_t)(data_len + 6u);
        h16 = (uint16_t)((h16 & 65423u) | (((uint32_t)ctx[368] << 6) & 64u));
        *(uint16_t *)(void *)(pkt + 16u) = h16;
        rom_memcpy(pkt + 20u, ctx + 369u, 6u);
        rom_memcpy(pkt + 26u, data, data_len);
    } else if (adv_type == 1u) {
        uint16_t h16 = *(uint16_t *)(void *)(pkt + 16u);
        h16 = (uint16_t)((h16 & ~63u) | 1u);
        pkt[18] = 12u;
        h16 = (uint16_t)((h16 & ~126u) | (((uint32_t)ctx[368] << 6) & 64u));
        *(uint16_t *)(void *)(pkt + 16u) = h16;
        rom_memcpy(pkt + 20u, ctx + 369u, 6u);
        h16 = (uint16_t)((h16 & 65345u) | (((uint32_t)ctx[375] << 7) & 0xFFu));
        *(uint16_t *)(void *)(pkt + 16u) = h16;
        rom_memcpy(pkt + 26u, ctx + 376u, 6u);
    }
}

/* sub_01e3e43a (30_text2_tu01.S:2879, absorbing fn_01e3e464) — register LP node */
void fn_01e3e43a(void *slot_v)
{
    uint8_t *slot = (uint8_t *)slot_v;
    void **node = (void **)fn_01e32b3a(16u);
    if (node == NULL) {
        fn_0200587e();
        *(void **)(void *)(slot + 20u) = NULL;
        fn_0200587e();
        return;
    }
    node[3] = (void *)(uintptr_t)emb_01e3cd9c;
    node[2] = slot;
    void **head = (void **)(void *)g_ram_7020;
    void **tail = (void **)head[1];
    head[1] = node;
    node[0] = head;
    node[1] = tail;
    tail[0] = node;
    *(void **)(void *)(slot + 20u) = node;
}

/* sub_01e3e472 (30_text2_tu01.S:2913) — start BLE advertising on BB slot */
int32_t fn_01e3e472(void *slot_v, const uint8_t *cfg)
{
    uint8_t *slot = (uint8_t *)slot_v;
    uint8_t *ctx = *(uint8_t **)(void *)slot;

    uint16_t h326 = *(uint16_t *)(void *)(ctx + 326u);
    *(uint16_t *)(void *)(ctx + 326u) = (uint16_t)((h326 & 0xE0FFu) | 6656u);
    if ((h326 & 8192u) == 0u) {
        *(uint16_t *)(void *)(ctx + 96u) = 26u;
        *(uint16_t *)(void *)(ctx + 94u) = 26u;
    }

    *(uint16_t *)(void *)(ctx + 68u) = 21845u;
    *(uint16_t *)(void *)(ctx + 70u) = 85u;
    *(uint16_t *)(void *)(ctx + 34u) = 50u;
    *(uint16_t *)(void *)(ctx + 36u) = 0u;
    *(uint16_t *)(void *)(ctx + 274u) = 50u;
    *(uint32_t *)(void *)(ctx + 336u) = 50u;

    fn_01e3cef8(slot,
                (int32_t)((uint32_t)*(const uint16_t *)(const void *)cfg * 625u),
                1u);

    uint8_t *cur = *(uint8_t **)(void *)slot;
    uint8_t fpol = cfg[6];
    uint16_t bit8 = (fpol == 1u || fpol == 3u) ? 8u : 0u;
    uint16_t bit16 = (fpol == 2u || fpol == 3u) ? 16u : 0u;
    uint16_t h60 = *(uint16_t *)(void *)(cur + 60u);
    h60 = (uint16_t)((h60 & 247u) | bit8);
    h60 = (uint16_t)((h60 & 239u) | bit16);
    *(uint16_t *)(void *)(cur + 60u) = h60;

    *(uint16_t *)(void *)(ctx + 4u) =
        (uint16_t)((*(const uint16_t *)(const void *)(cfg + 2u) * 625u) |
                   ((uint32_t)cfg[4] << 14));

    if (cfg[7] != 2u && *(const uint16_t *)(const void *)cfg >= 11u) {
        bb_write_reg(slot, 49152u, 4080u, 8197u);
    }

    fn_01e3e2f4(slot, cfg[5]);

    uint8_t *rx0 = (uint8_t *)fn_01e3d420(255u);
    uint8_t *rx1 = (uint8_t *)fn_01e3d420(255u);
    *(uint8_t **)(void *)(ctx + 384u) = rx0;
    *(uint8_t **)(void *)(ctx + 388u) = rx1;
    if (rx1 == NULL || rx0 == NULL) {
        return -2;
    }

    *(uint16_t *)(void *)(*(uint8_t **)(void *)slot + 30u) =
        (uint16_t)fn_01e3d43c(rx0 + 20u);
    *(uint16_t *)(void *)(*(uint8_t **)(void *)slot + 32u) =
        (uint16_t)fn_01e3d43c(rx1 + 20u);

    uint8_t *tx0 = (uint8_t *)fn_01e3e384(37u);
    uint8_t *tx1 = (uint8_t *)fn_01e3e384(37u);
    *(uint8_t **)(void *)(ctx + 392u) = tx0;
    *(uint8_t **)(void *)(ctx + 396u) = tx1;
    if (tx1 == NULL || tx0 == NULL) {
        return -2;
    }

    fn_01e3e39e(ctx, tx0, cfg[7], ctx[534], ctx + 535u);
    if (cfg[7] == 1u) {
        fn_01e3e39e(ctx, tx1, 1u, ctx[534], ctx + 535u);
    } else {
        uint8_t sr_len = ctx[566];
        uint16_t h16 = *(uint16_t *)(void *)(tx1 + 16u);
        h16 = (uint16_t)((h16 & ~63u) | 4u);
        tx1[18] = (uint8_t)(sr_len + 6u);
        h16 = (uint16_t)((h16 & 65412u) | (((uint32_t)ctx[368] << 6) & 64u));
        *(uint16_t *)(void *)(tx1 + 16u) = h16;
        rom_memcpy(tx1 + 20u, ctx + 369u, 6u);
        rom_memcpy(tx1 + 26u, ctx + 567u, sr_len);
    }

    fn_01e3d45a(slot, tx0, 0u);
    fn_01e3d45a(slot, tx1, 1u);

    ctx[598] = 0u;
    *(uint16_t *)(void *)(ctx + 8u) &= (uint16_t)~16u;
    fn_01e3e43a(slot);

    cur = *(uint8_t **)(void *)slot;
    cur[343] = 2u;
    *(uint16_t *)(void *)(cur + 350u) = 0u;
    cur[347] = 0u;
    cur[348] = 0u;

    bb_write_reg(slot, 8192u, 2032u, 2053u);
    fn_01e3d090(slot, 1u);
    *(uint16_t *)(void *)(ctx + 6u) |= 4u;
    return 0;
}

/* sub_01e3e680 (30_text2_tu01.S:3125) — enqueue ACL data PDU into BB TX queue */
void fn_01e3e680(void *slot_v, uint32_t llid, const void *data, uint32_t len,
                 uint32_t alloc_len)
{
    uint8_t *slot = (uint8_t *)slot_v;
    uint8_t *ctx = *(uint8_t **)(void *)slot;
    if ((int32_t)*(uint16_t *)(void *)(ctx + 498u) < (int32_t)len) {
        fn_0200587e();
    }
    uint8_t *pkt = (uint8_t *)fn_01e3e384(alloc_len);
    if (pkt == NULL) {
        fn_0200587e();
        pkt = NULL;
    }
    rom_memset(pkt, 0, 20u);
    *(uint16_t *)(void *)(pkt + 16u) = (uint16_t)((llid << 4) & 48u);
    pkt[18] = (uint8_t)len;
    if ((int32_t)len >= 256) {
        fn_0200587e();
    }
    rom_memcpy(pkt + 20u, data, len);

    fn_01e1576e(ctx + 416u, pkt);

    uint16_t h326 = *(uint16_t *)(void *)(ctx + 326u);
    *(uint16_t *)(void *)(ctx + 326u) = (uint16_t)((h326 & 0xE0FFu) | 7168u);
    if ((h326 & 8192u) == 0u) {
        *(uint16_t *)(void *)(ctx + 96u) = 28u;
        *(uint16_t *)(void *)(ctx + 94u) = 28u;
    }
    fn_01e3d71e(slot);
    if (*(uint16_t *)(void *)(ctx + 352u) <= 2u) {
        *(uint16_t *)(void *)(ctx + 352u) = 3u;
    }
    fn_01e3d85e(slot);
}

/* sub_01e3e712 (30_text2_tu01.S:3188) — pop & CCM-decrypt BB RX PDU */
void fn_01e3e712(uint8_t *ctx, void (*cb)(void *owner, void *pkt))
{
    uint8_t *pkt = (uint8_t *)fn_01e15788(ctx + 400u);
    if (pkt == NULL) {
        return;
    }

    if (ctx[424] != 0u && pkt[10] != 0u) {
        uint32_t mic_w[4] = { 0u, 0u, 0u, 0u };
        uint8_t plain[275];
        rom_memset(plain, 0, 275u);

        uint8_t aad = (uint8_t)((*(uint16_t *)(void *)(pkt + 8u) >> 4) & 3u);
        uint8_t nonce[13];
        uint32_t cnt = *(uint32_t *)(void *)(ctx + 432u);
        nonce[0] = (uint8_t)cnt;
        nonce[1] = (uint8_t)(cnt >> 8);
        nonce[2] = (uint8_t)(cnt >> 16);
        nonce[3] = (uint8_t)(cnt >> 24);
        uint8_t dir_b = ctx[427];
        if (ctx[343] == 7u) {
            dir_b |= 128u;
        }
        nonce[4] = dir_b;
        rom_memcpy(nonce + 5u, ctx + 436u, 8u);

        cnt += 1u;
        *(uint32_t *)(void *)(ctx + 432u) = cnt;
        if (cnt == 0xFFFFFFFFu) {
            fn_0200587e();
        }

        uint8_t plen = (uint8_t)(pkt[10] - 4u);
        pkt[10] = plen;
        fn_01e158e2(ctx + 444u, nonce, &aad, 1u, plain, plen, pkt + 20u,
                    mic_w, 4u, 1u);
        rom_memcpy(pkt + 20u, plain, pkt[10]);
    }

    uint32_t llid = (*(uint16_t *)(void *)(pkt + 8u) >> 4) & 3u;
    void *owner = *(void **)(void *)(ctx + 480u);
    cb(owner, pkt);
    if (llid != 1u && llid != 2u) {
        fn_01e03574(pkt);
    }
}

/* sub_01e3e85e (30_text2_tu01.S:3323) — check if any BB slot IRQ is pending */
uint32_t fn_01e3e85e(void)
{
    volatile uint32_t *reg = AC632N_MMIO_PTR(uint32_t, 0x001C8028u);
    for (uint32_t i = 0u; i < 8u; i++) {
        uint32_t bit = 1u << i;
        if ((reg[0] & reg[2] & bit) != 0u) {
            return 1u;
        }
        if ((reg[9] & reg[10] & bit) != 0u) {
            return 1u;
        }
    }
    return 0u;
}

/* sub_01e3e88c (30_text2_tu01.S:3349) — pause BB slot (state -> 1) */
void fn_01e3e88c(void *slot_v)
{
    uint8_t *ctx = *(uint8_t **)(void *)slot_v;
    if ((ctx[344] | 2u) != 3u) {
        ctx[344] = 1u;
        fn_01e3ce4c(slot_v);
    }
}

/* Inert mid-entry stub suppressing absorbed shared-frame gate in 30_text2_tu01.S */
void fn_01e3e464(void) {}

#else
typedef int tk5_ble_bb_ctrl_host_stub_t;
#endif /* !TK5_HOST_TEST */
