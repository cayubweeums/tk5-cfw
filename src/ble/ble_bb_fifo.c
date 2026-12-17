/* TK5 JieLi BLE Baseband Hardware FIFO, Descriptor Queue & Channel Map
 * (Slice 2 of asm/reloc/30_text2_tu01.S).
 *
 * Dissolves all 29 remaining gates in 0x01e3cdb4..0x01e3da9a (1,180 insns):
 *   fn_01e3cdb4, fn_01e3cdce, fn_01e3ce4c, fn_01e3cea2, fn_01e3cef8,
 *   fn_01e3cf7c, fn_01e3cf9e, fn_01e3d090, fn_01e3d0b6,
 *   fn_01e3d0ce (+ alias tk5_algo_call_3d0ce),
 *   fn_01e3d1b2, fn_01e3d204, fn_01e3d246, fn_01e3d31c, fn_01e3d420,
 *   fn_01e3d43c,
 *   fn_01e3d45a (+ absorbed fn_01e3d4f6),
 *   fn_01e3d508, fn_01e3d71e, fn_01e3d7ee, fn_01e3d85e, fn_01e3d87a,
 *   fn_01e3d90a, fn_01e3d950,
 *   fn_01e3d990 (+ absorbed fn_01e3d9ea),
 *   fn_01e3da46, fn_01e3da9a.
 * (fn_01e3ceee, fn_01e3d2c0, fn_01e3d304 already live in src/power/fuel_lut.c.)
 */

#include <stddef.h>
#include <stdint.h>

#include "ac632n/mmio.h"
#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

#define BB_CSYNC() __asm__ volatile("csync" ::: "memory")

/* Rodata table (asm/reloc/20_rodata.S) */
extern const uint8_t ro_01e39156[]; /* advertising channel RF indices (3 B) */

/* External C / asm callees */
extern void     fn_02005860(void);
extern void     fn_02005864(void);
extern void     fn_0200587e(void);
extern void     fn_01e03574(void *pkt);
extern void     fn_01e03576(void *q);
extern void     fn_01e03596(void *p);
extern void     fn_01e035d4(void *pool);
extern void    *fn_01e15360(void *mem, uint32_t size);
extern void    *fn_01e15744(uint32_t pool_id, uint32_t size);
extern void     fn_01e1576e(void *q, void *node);
extern void    *fn_01e15788(void *q);
extern void     fn_01e158e2(void *key, const void *nonce, const void *aad,
                            uint32_t aad_len, const void *in, uint32_t in_len,
                            void *out, void *mic, uint32_t mic_len,
                            uint32_t dir);
extern void    *fn_01e32b3a(uint32_t size);
extern void     fn_01e32b90(void *ptr);
extern void     fn_01e32d0c(uint32_t irq, uint32_t prio, void (*isr)(void));
extern void     fn_01e3ceee(void *ctx);
extern void     fn_01e3ec7e(void);
extern void     fn_01e3f47a(void);

static inline uint32_t bb_slot_idx(const void *slot)
{
    uint8_t *root = *(uint8_t **)(void *)g_ram_5204;
    uint8_t *slots = *(uint8_t **)(void *)(root + 16u);
    return (uint32_t)((int32_t)((const uint8_t *)slot - slots) / 28);
}

/* sub_01e3cdb4 (30_text2_tu01.S:333) — unlink and free slot node at +20 */
void fn_01e3cdb4(void *slot_v)
{
    uint8_t *slot = (uint8_t *)slot_v;
    void **node = *(void ***)(void *)(slot + 20u);
    if (node != NULL) {
        void **nxt = (void **)node[0];
        void **prv = (void **)node[1];
        nxt[1] = prv;
        prv[0] = nxt;
        fn_01e32b90(node);
        *(void **)(void *)(slot + 20u) = NULL;
    }
}

/* sub_01e3cdce (30_text2_tu01.S:352) — enable/disable BLE BB slot IRQ masks */
void fn_01e3cdce(uint32_t idx, uint32_t en)
{
    fn_02005860();
    BB_CSYNC();
    volatile uint32_t *reg = AC632N_MMIO_PTR(uint32_t, 0x001C8028u);
    uint32_t m0 = 1u << idx;
    uint32_t m8 = 256u << idx;

    if (en != 0u) {
        uint32_t b = en & 1u;
        uint32_t v0 = b << idx;
        uint32_t v8 = b << (idx + 8u);
        reg[1] = (reg[1] & ~m0) | v0;
        reg[1] = (reg[1] & ~m8) | v8;
        reg[9] = (reg[9] & ~m8) | v8;
        reg[0] = (reg[0] & ~m0) | v0;
        reg[0] = (reg[0] & ~m8) | v8;
        reg[9] = (reg[9] & ~m0) | v0;
    } else {
        reg[0] &= ~m0;
        reg[0] &= ~m8;
        reg[9] &= ~m0;
    }
    fn_02005864();
}

/* sub_01e3ce4c (30_text2_tu01.S:413) — stop BLE BB slot & wait idle */
void fn_01e3ce4c(void *slot)
{
    volatile uint32_t *ble1c = AC632N_MMIO_PTR(uint32_t, 0x001C801Cu);
    fn_02005860();
    BB_CSYNC();
    ble1c[1] = 0u;
    BB_CSYNC();
    ble1c[0] = ((bb_slot_idx(slot) << 4) & 2032u) | 14341u;
    fn_02005864();

    while ((ble1c[7] & 2u) != 0u) {
    }
    fn_01e3cdce(bb_slot_idx(slot) & 0xFFu, 0u);
}

/* sub_01e3cea2 (30_text2_tu01.S:452) — zero all 17 HW registers of BB slot */
void fn_01e3cea2(void *slot)
{
    volatile uint32_t *ble1c = AC632N_MMIO_PTR(uint32_t, 0x001C801Cu);
    for (uint32_t reg_hi = 0u; reg_hi != 17408u; reg_hi += 1024u) {
        fn_02005860();
        BB_CSYNC();
        ble1c[1] = 0u;
        BB_CSYNC();
        ble1c[0] = ((bb_slot_idx(slot) << 4) & 4080u) | reg_hi | 5u;
        fn_02005864();
    }
}

/* sub_01e3cef8 (30_text2_tu01.S:496) — program slot interval (us -> 625us ticks) */
void fn_01e3cef8(void *slot_v, int32_t us, uint32_t flag)
{
    uint8_t *slot = (uint8_t *)slot_v;
    uint8_t *ctx = *(uint8_t **)(void *)slot;
    if (ctx != NULL) {
        *(int32_t *)(void *)(ctx + 364u) = us;
    }

    int32_t ticks = us / 625;
    volatile uint32_t *ble1c = AC632N_MMIO_PTR(uint32_t, 0x001C801Cu);

    fn_02005860();
    BB_CSYNC();
    ble1c[1] = (uint32_t)(uint16_t)ticks;
    BB_CSYNC();
    ble1c[0] = ((bb_slot_idx(slot) << 4) & 3056u) | 1029u;
    uint32_t hi = (uint32_t)(ticks >> 16) | (flag << 15);
    fn_02005864();

    fn_02005860();
    BB_CSYNC();
    ble1c[1] = hi;
    BB_CSYNC();
    ble1c[0] = ((bb_slot_idx(slot) << 4) & 1008u) | 15365u;
    fn_02005864();
}

/* sub_01e3cf7c (30_text2_tu01.S:549) — set anchor/interval in 625us units */
void fn_01e3cf7c(void *slot_v, uint32_t a1, uint32_t a2)
{
    uint8_t *slot = (uint8_t *)slot_v;
    uint8_t *ctx = *(uint8_t **)(void *)slot;
    uint32_t us1 = a1 * 625u;
    *(uint16_t *)(void *)(ctx + 34u) = (uint16_t)us1;
    *(uint16_t *)(void *)(ctx + 36u) = (uint16_t)(us1 >> 16);
    *(uint16_t *)(void *)(ctx + 274u) = 50u;
    *(uint32_t *)(void *)(ctx + 336u) = us1;
    fn_01e3cef8(slot, (int32_t)(a2 * 625u), 0u);
}

/* sub_01e3cf9e (30_text2_tu01.S:570) — arm BB slot event countdown */
void fn_01e3cf9e(void *slot, uint32_t cnt)
{
    volatile uint32_t *ble1c = AC632N_MMIO_PTR(uint32_t, 0x001C801Cu);

    fn_02005860();
    BB_CSYNC();
    ble1c[1] = 0u;
    BB_CSYNC();
    ble1c[0] = ((bb_slot_idx(slot) << 4) & 1008u) | 7173u;
    fn_02005864();

    fn_02005860();
    BB_CSYNC();
    ble1c[1] = 0u;
    BB_CSYNC();
    ble1c[0] = ((bb_slot_idx(slot) << 4) & 4080u) | 5u;
    fn_02005864();

    fn_02005860();
    BB_CSYNC();
    ble1c[1] = 0u;
    BB_CSYNC();
    ble1c[0] = ((bb_slot_idx(slot) << 4) & 2032u) | 14341u;
    uint32_t val = (cnt != 0u) ? (cnt - 1u) : 0u;
    fn_02005864();

    fn_02005860();
    BB_CSYNC();
    ble1c[1] = val & 0xFFFFu;
    BB_CSYNC();
    ble1c[0] = ((bb_slot_idx(slot) << 4) & 4080u) | 5u;
    fn_02005864();

    fn_02005860();
    BB_CSYNC();
    ble1c[1] = (val >> 16) | 32768u;
    BB_CSYNC();
    ble1c[0] = ((bb_slot_idx(slot) << 4) & 2032u) | 14341u;
    fn_02005864();
}

/* sub_01e3d090 (30_text2_tu01.S:661) — enable slot IRQ + start countdown */
void fn_01e3d090(void *slot, uint32_t cnt)
{
    fn_01e3cdce(bb_slot_idx(slot) & 0xFFu, 1u);
    fn_01e3cf9e(slot, cnt);
}

/* sub_01e3d0b6 (30_text2_tu01.S:684) — transition slot state to running (2) */
void fn_01e3d0b6(void *slot_v, uint32_t cnt)
{
    uint8_t *ctx = *(uint8_t **)(void *)slot_v;
    if ((ctx[344] & 0xFEu) != 2u) {
        ctx[344] = 2u;
        fn_01e3d090(slot_v, cnt);
    }
}

/* tk5_algo_call_3d0ce / sub_01e3d0ce (30_text2_tu01.S:701) — close BB slot */
void fn_01e3d0ce(void *slot_v)
{
    uint8_t *slot = (uint8_t *)slot_v;
    uint8_t *ctx = *(uint8_t **)(void *)slot;
    if (ctx == NULL) {
        return;
    }

    fn_01e3cdb4(slot);
    fn_01e3ce4c(slot);

    void **p = (void **)(void *)(ctx + 384u);
    fn_01e03574(p[3]);
    fn_01e03574(p[2]);
    p[2] = NULL;
    p[3] = NULL;
    fn_01e03574(p[1]);
    fn_01e03574(p[0]);
    p[0] = NULL;
    p[1] = NULL;

    fn_01e03576(ctx + 416u);
    fn_01e03576(ctx + 408u);
    fn_01e03576(ctx + 400u);

    if (*(void **)(void *)slot != NULL) {
        fn_01e3cea2(slot);
        ctx = *(uint8_t **)(void *)slot;
        fn_01e03596(*(void **)(void *)(ctx + 492u));

        uint8_t *root = *(uint8_t **)(void *)g_ram_5204;
        uint32_t idx = bb_slot_idx(slot) & 0xFFu;
        *(uint16_t *)(void *)(root + (idx << 1)) = 0u;
        root[32] = (uint8_t)(root[32] - 1u);
        fn_01e3ceee(*(void **)(void *)slot);
        *(void **)(void *)slot = NULL;
    }

    fn_02005860();
    BB_CSYNC();
    uint8_t *root = *(uint8_t **)(void *)g_ram_5204;
    uint8_t *slots = *(uint8_t **)(void *)(root + 16u);
    for (uint32_t i = 0u; i < 8u; i++) {
        if (*(uint16_t *)(void *)(root + (i << 1)) == 0u) {
            continue;
        }
        uint8_t *s = slots + i * 28u;
        uint8_t *sc = *(uint8_t **)(void *)s;
        if (sc == NULL) {
            continue;
        }
        if ((sc[343] == 3u || sc[343] == 1u) && sc[344] == 1u) {
            uint32_t dly = *(uint16_t *)(void *)(sc + 608u);
            if (sc[617] != 0u) {
                dly += 48u;
            }
            fn_01e3cf7c(s, *(uint16_t *)(void *)(sc + 606u), dly & 0xFFFFu);
            sc = *(uint8_t **)(void *)s;
            fn_01e3d0b6(s, *(uint16_t *)(void *)(sc + 610u));
            break;
        }
    }
    fn_02005864();
}
extern void tk5_algo_call_3d0ce(void *slot_v)
    __attribute__((alias("fn_01e3d0ce")));

/* sub_01e3d1b2 (30_text2_tu01.S:803) — shut down BLE baseband & free arena */
void fn_01e3d1b2(void)
{
    uint8_t **root_p = (uint8_t **)(void *)g_ram_5204;
    if (*root_p == NULL) {
        return;
    }
    for (uint32_t i = 0u; i < 8u; i++) {
        uint8_t *root = *root_p;
        if (*(uint16_t *)(void *)(root + (i << 1)) != 0u) {
            uint8_t *slots = *(uint8_t **)(void *)(root + 16u);
            fn_01e3d0ce(slots + i * 28u);
        }
    }
    void **p72 = (void **)(void *)(g_ram_3ab0 + 72u);
    void **p68 = (void **)(void *)(g_ram_3ab0 + 68u);
    if (*p72 != NULL && *p68 != NULL) {
        fn_01e035d4(*p72);
        fn_01e035d4(*p68);
    }
    fn_01e32b90(*root_p);
    *root_p = NULL;
    *AC632N_MMIO_PTR(uint32_t, 0x001C8000u) = 0u;
}

/* sub_01e3d204 (30_text2_tu01.S:846) — save BLE baseband regs before sleep */
void fn_01e3d204(uint8_t *dst)
{
    rom_memcpy(dst, (const void *)0x001C8000u, 92u);
    volatile uint32_t *ble1c = AC632N_MMIO_PTR(uint32_t, 0x001C801Cu);
    uint16_t *out16 = (uint16_t *)(void *)(dst + 92u);
    for (uint32_t cmd = 2u; cmd != 16386u; cmd += 1024u) {
        ble1c[0] = cmd;
        BB_CSYNC();
        *out16++ = (uint16_t)ble1c[2];
    }
    *(uint32_t *)(void *)(dst + 348u) = ble1c[11];
    *(uint32_t *)(void *)g_ram_16d4 = 0u;
}

/* sub_01e3d246 (30_text2_tu01.S:874) — restore BLE baseband regs after sleep */
void fn_01e3d246(const uint8_t *src)
{
    rom_memcpy((void *)0x001C8000u, src, 92u);
    volatile uint32_t *ble1c = AC632N_MMIO_PTR(uint32_t, 0x001C801Cu);
    ble1c[7] |= 1u;
    ble1c[7] |= 4u;

    const uint16_t *saved16 = (const uint16_t *)(const void *)(src + 92u);
    uint32_t cmd = 5u;
    for (uint32_t i = 0u; i < 16u; i++, cmd += 1024u) {
        if (i != 2u && i != 9u) {
            ble1c[1] = saved16[i];
            BB_CSYNC();
            ble1c[0] = cmd;
        }
    }
    uint32_t s9 = saved16[9];
    ble1c[1] = (saved16[2] & 65024u) | (s9 >> 7);
    BB_CSYNC();
    ble1c[0] = 2053u;
    ble1c[1] = s9 | 64u;
    BB_CSYNC();
    ble1c[0] = 9221u;
    *(uint32_t *)(void *)g_ram_16d4 = *(const uint32_t *)(const void *)(src + 348u);
}

/* sub_01e3d31c (30_text2_tu01.S:980) — initialize BLE baseband HW + pools */
void fn_01e3d31c(void)
{
    volatile uint32_t *rf = AC632N_MMIO_PTR(uint32_t, 0x001CFC80u);
    volatile uint32_t *ble = AC632N_MMIO_PTR(uint32_t, 0x001C8000u);

    rf[0] |= 1u;
    ble[0] = 1u;
    ble[13] = 4865u;

    uint8_t *arena = (uint8_t *)fn_01e32b3a(4866u);
    *(uint8_t **)(void *)g_ram_5204 = arena;
    if (arena == NULL) {
        fn_0200587e();
    }
    rom_memset(arena, 0, 4866u);

    *(uint8_t **)(void *)(arena + 16u) = arena + 36u;
    *(uint8_t **)(void *)(arena + 20u) = arena + 64u;
    *(uint8_t **)(void *)(arena + 24u) = arena + 688u;
    *(uint8_t **)(void *)(arena + 28u) = arena + 2777u;

    rf[1] = (uint32_t)(uintptr_t)arena;
    rf[16] = (uint32_t)(uintptr_t)(arena + 4866u);

    *(void **)(void *)(g_ram_3ab0 + 68u) = fn_01e15360(arena + 688u, 2089u);
    *(void **)(void *)(g_ram_3ab0 + 72u) = fn_01e15360(arena + 2777u, 2089u);

    fn_01e32d0c(39u, 2u, fn_01e3ec7e);
    fn_01e32d0c(38u, 2u, fn_01e3f47a);

    ble[0] |= 8192u;
    ble[0] |= 16384u;
    ble[0] &= ~16u;
    ble[2] = (ble[2] & ~1023u) | 70u;
    ble[2] = (ble[2] & 0xFFFF03FFu) | 30720u;
    ble[3] = (ble[3] & ~1023u) | 70u;
    ble[4] = (ble[4] & 0xFFFFFF00u) | 62u;
    ble[4] = (ble[4] & 0xFFFF00FFu) | 15872u;
    ble[5] = (ble[5] & 0xFFFFFF00u) | 30u;
    ble[6] = (ble[6] & 0xFFFFFF00u) | 20u;
    ble[6] = (ble[6] & 0xFFFF00FFu) | 5120u;
}

/* sub_01e3d420 (30_text2_tu01.S:1072) — allocate 4-byte aligned TX PDU buf */
void *fn_01e3d420(uint32_t payload_len)
{
    void *p = fn_01e15744(0u, payload_len + 20u);
    if (p != NULL && (((uintptr_t)p & 3u) != 0u)) {
        fn_0200587e();
    }
    return p;
}

/* sub_01e3d43c (30_text2_tu01.S:1090) — convert arena pointer to 16-bit offset */
uint32_t fn_01e3d43c(const void *ptr)
{
    const uint8_t *base = *(const uint8_t *const *)(const void *)g_ram_5204;
    uint32_t off = (uint32_t)((const uint8_t *)ptr - base);
    if (off >= 65535u) {
        fn_0200587e();
    }
    return off;
}

/* sub_01e3d45a (30_text2_tu01.S:1107, absorbing fn_01e3d4f6) — bind TX buf */
void fn_01e3d45a(void *slot_v, void *pkt_v, uint32_t buf_idx)
{
    uint8_t *slot = (uint8_t *)slot_v;
    uint8_t *pkt = (uint8_t *)pkt_v;
    uint8_t *ctx = *(uint8_t **)(void *)slot;

    uint32_t len_hi = 0u;
    if (pkt[18] != 0u) {
        uint32_t off = fn_01e3d43c(pkt + 20u);
        *(uint16_t *)(void *)(ctx + (buf_idx != 0u ? 20u : 18u)) = (uint16_t)off;
        len_hi = (uint32_t)pkt[18] << 8;
    }

    uint16_t ph = *(uint16_t *)(void *)(pkt + 16u);
    uint16_t desc_a = (uint16_t)((ph & 15u) | ((ph >> 2) & 48u));
    uint32_t off_a = (buf_idx != 0u) ? 24u : 22u;
    uint32_t off_b = (buf_idx != 0u) ? 28u : 26u;
    *(uint16_t *)(void *)(ctx + off_a) = desc_a;

    uint16_t old_b = *(uint16_t *)(void *)(ctx + off_b);
    uint16_t new_b = (uint16_t)(len_hi | (old_b & 4u) |
                                ((ph >> 6) & 8u) | ((ph >> 4) & 3u));
    *(uint16_t *)(void *)(ctx + off_b) = new_b;

    if (slot[24] != 0u) {
        uint16_t cur_b = *(uint16_t *)(void *)(ctx + off_b);
        *(uint16_t *)(void *)(ctx + off_b) =
            (uint16_t)((cur_b & ~16u) | (((uint32_t)slot[16] << 4) & 16u));
    }
}

/* sub_01e3d508 (30_text2_tu01.S:1203) — refill/encrypt BB TX buffer slot */
void fn_01e3d508(void *slot_v, uint32_t buf_idx, uint32_t refill)
{
    uint8_t *slot = (uint8_t *)slot_v;
    uint8_t *ctx = *(uint8_t **)(void *)slot;
    uint8_t **active_p = (uint8_t **)(void *)(ctx + 392u + (buf_idx << 2));
    uint8_t *active = *active_p;

    if (refill == 0u) {
        if (active != NULL) {
            uint16_t h16 = *(uint16_t *)(void *)(active + 16u);
            if ((h16 & 512u) == 0u) {
                void **q = (void **)(void *)(ctx + 416u);
                uint32_t md = (q[0] != (void *)q) ? 1u : 0u;
                *(uint16_t *)(void *)(active + 16u) =
                    (uint16_t)((h16 & ~512u) | (md << 9));
                fn_01e3d45a(slot, active, buf_idx);
            }
        }
        return;
    }

    typedef void (*tx_done_cb_t)(void *, void *);
    typedef void (*pkt_cb_t)(void *);

    if (active != NULL) {
        uint8_t *ops = *(uint8_t **)(void *)(ctx + 484u);
        if (ops != NULL) {
            tx_done_cb_t done_cb = *(tx_done_cb_t *)(void *)(ops + 8u);
            if (done_cb != NULL) {
                done_cb(*(void **)(void *)(ctx + 480u), active);
                active = *active_p;
            }
        }
        pkt_cb_t p_cb = *(pkt_cb_t *)(void *)(active + 12u);
        if (p_cb != NULL) {
            p_cb(*(void **)(void *)(ctx + 480u));
            active = *active_p;
        }
        fn_01e03574(active);
    }

    uint8_t *pkt = NULL;
    if (*(uint16_t *)(void *)(ctx + 88u) != 0u) {
        if (ctx[509] == 0u) {
            pkt = (uint8_t *)fn_01e15788(ctx + 408u);
        }
        if (pkt == NULL && ctx[508] == 0u) {
            pkt = (uint8_t *)fn_01e15788(ctx + 416u);
        }
    }

    if (pkt == NULL) {
        *(uint16_t *)(void *)(ctx + 98u) &= (uint16_t)~64u;
        *active_p = NULL;
        return;
    }

    void **acl_q = (void **)(void *)(ctx + 416u);
    uint32_t md = (acl_q[0] != (void *)acl_q) ? 1u : 0u;
    uint16_t ph = *(uint16_t *)(void *)(pkt + 16u);
    ph = (uint16_t)((ph & ~512u) | (md << 9));
    *(uint16_t *)(void *)(pkt + 16u) = ph;

    uint32_t mic_w[4] = { 0u, 0u, 0u, 0u };
    uint8_t out_buf[275];
    rom_memset(out_buf, 0, 275u);
    uint8_t aad = (uint8_t)((ph >> 4) & 3u);

    if (ctx[425] != 0u) {
        uint8_t nonce[13];
        uint32_t cnt = *(uint32_t *)(void *)(ctx + 428u);
        nonce[0] = (uint8_t)cnt;
        nonce[1] = (uint8_t)(cnt >> 8);
        nonce[2] = (uint8_t)(cnt >> 16);
        nonce[3] = (uint8_t)(cnt >> 24);
        uint8_t dir_b = ctx[426];
        if (ctx[343] == 6u) {
            dir_b |= 128u;
        }
        nonce[4] = dir_b;
        rom_memcpy(nonce + 5u, ctx + 436u, 8u);

        uint32_t plen = pkt[18];
        fn_01e158e2(ctx + 444u, nonce, &aad, 1u, pkt + 20u, plen, out_buf,
                    mic_w, 4u, 0u);

        cnt = *(uint32_t *)(void *)(ctx + 428u) + 1u;
        *(uint32_t *)(void *)(ctx + 428u) = cnt;
        if (cnt == 0xFFFFFFFFu) {
            fn_0200587e();
        }

        plen = pkt[18];
        rom_memcpy(pkt + 20u, out_buf, plen);
        uint32_t mic0 = mic_w[0];
        pkt[20u + plen] = (uint8_t)mic0;
        pkt[21u + plen] = (uint8_t)(mic0 >> 8);
        pkt[22u + plen] = (uint8_t)(mic0 >> 16);
        pkt[23u + plen] = (uint8_t)(mic0 >> 24);
        pkt[18] = (uint8_t)(plen + 4u);
    }

    *active_p = pkt;
    fn_01e3d45a(slot, pkt, buf_idx);

    uint16_t h98 = *(uint16_t *)(void *)(ctx + 98u);
    uint16_t h16 = *(uint16_t *)(void *)(pkt + 16u);
    *(uint16_t *)(void *)(ctx + 98u) =
        (uint16_t)((h98 & ~64u) | ((h16 >> 3) & 64u));
    ctx[buf_idx != 0u ? 101u : 100u] &= (uint8_t)~1u;

    pkt_cb_t tx_cb = *(pkt_cb_t *)(void *)(pkt + 8u);
    if (tx_cb != NULL) {
        tx_cb(*(void **)(void *)(ctx + 480u));
    }
}

/* sub_01e3d71e (30_text2_tu01.S:1409) — synchronize BB double-buffered TX */
void fn_01e3d71e(void *slot_v)
{
    uint8_t *slot = (uint8_t *)slot_v;
    uint8_t *ctx = *(uint8_t **)(void *)slot;
    if (ctx == NULL || (ctx[343] & 0xFEu) != 6u) {
        return;
    }

    fn_02005860();
    BB_CSYNC();
    BB_CSYNC();
    volatile uint32_t *busy = (volatile uint32_t *)(void *)(ctx + 500u);
    if (*busy == 1u) {
        fn_02005864();
        return;
    }

    fn_02005860();
    BB_CSYNC();
    *busy = 1u;
    fn_02005864();
    fn_02005864();

    volatile uint16_t *hw14 = (volatile uint16_t *)(void *)(ctx + 14u);
    volatile uint8_t *st100 = (volatile uint8_t *)(void *)(ctx + 100u);

    uint8_t v0 = (uint8_t)((*hw14 & 1u) | ((st100[0] << 1) & 2u) |
                           ((st100[1] << 2) & 4u));
    uint8_t v1 = (uint8_t)((*hw14 & 1u) | ((st100[0] << 1) & 2u) |
                           ((st100[1] << 2) & 4u));
    uint32_t x = v0 ^ v1;
    uint8_t v = (x <= 7u && (((1u << x) & 138u) != 0u)) ? v1 : v0;

    uint32_t first = v & 1u;
    fn_01e3d508(slot, first, (v >> (first + 1u)) & 1u);
    fn_01e3d508(slot, first ^ 1u, (v >> (first != 0u ? 1u : 2u)) & 1u);

    fn_02005860();
    BB_CSYNC();
    *busy = 0u;
    fn_02005864();
}

/* sub_01e3d7ee (30_text2_tu01.S:1494) — clear HW bit 11 in slot reg 2 */
void fn_01e3d7ee(void *slot_v)
{
    uint8_t *ctx = *(uint8_t **)(void *)slot_v;
    ctx[348] = 1u;

    volatile uint32_t *ble1c = AC632N_MMIO_PTR(uint32_t, 0x001C801Cu);
    fn_02005860();
    BB_CSYNC();
    ble1c[0] = ((bb_slot_idx(slot_v) << 4) & 2032u) | 2050u;
    BB_CSYNC();
    uint32_t val = ble1c[2] & 0xF7FFu;
    fn_02005864();

    fn_02005860();
    BB_CSYNC();
    ble1c[1] = val;
    BB_CSYNC();
    ble1c[0] = ((bb_slot_idx(slot_v) << 4) & 2032u) | 2053u;
    fn_02005864();
}

/* sub_01e3d85e (30_text2_tu01.S:1541) — wake sleeping BB slot if parked */
void fn_01e3d85e(void *slot_v)
{
    uint8_t *ctx = *(uint8_t **)(void *)slot_v;
    fn_02005860();
    BB_CSYNC();
    if (ctx[347] != 0u) {
        fn_01e3d7ee(slot_v);
    }
    fn_02005864();
}

/* sub_01e3d87a (30_text2_tu01.S:1560) — allocate & enqueue LL control TX PDU */
void fn_01e3d87a(void *slot_v, void *cb_tx, void *cb_done, uint32_t llid,
                 const void *data, uint32_t len)
{
    uint8_t *slot = (uint8_t *)slot_v;
    uint8_t *ctx = *(uint8_t **)(void *)slot;
    if ((int32_t)*(uint16_t *)(void *)(ctx + 498u) < (int32_t)len) {
        fn_0200587e();
    }

    uint8_t *pkt = (uint8_t *)fn_01e3d420(27u);
    if (pkt == NULL) {
        fn_0200587e();
        pkt = NULL;
    }
    rom_memset(pkt, 0, 20u);
    *(void **)(void *)(pkt + 8u) = cb_tx;
    *(void **)(void *)(pkt + 12u) = cb_done;
    *(uint16_t *)(void *)(pkt + 16u) = (uint16_t)((llid << 4) & 48u);
    pkt[18] = (uint8_t)len;
    rom_memcpy(pkt + 20u, data, len);

    fn_01e1576e(ctx + 408u, pkt);

    uint16_t h326 = *(uint16_t *)(void *)(ctx + 326u);
    *(uint16_t *)(void *)(ctx + 326u) = (uint16_t)((h326 & 0xE0FFu) | 7680u);
    if ((h326 & 8192u) == 0u) {
        *(uint16_t *)(void *)(ctx + 96u) = 30u;
        *(uint16_t *)(void *)(ctx + 94u) = 30u;
    }
    fn_01e3d71e(slot);
    if (*(uint16_t *)(void *)(ctx + 352u) <= 1u) {
        *(uint16_t *)(void *)(ctx + 352u) = 2u;
    }
    fn_01e3d85e(slot);
}

/* sub_01e3d90a (30_text2_tu01.S:1623) — set peer BD_ADDR in BB context */
void fn_01e3d90a(uint8_t *ctx, uint32_t addr_type, const uint8_t *addr)
{
    *(uint16_t *)(void *)(ctx + 6u) |= 8u;
    ctx[368] = (addr_type != 0u) ? 1u : 0u;
    rom_memcpy(ctx + 369u, addr, 6u);
    *(uint16_t *)(void *)(ctx + 82u) = (uint16_t)addr[0] | ((uint16_t)addr[1] << 8);
    *(uint16_t *)(void *)(ctx + 84u) = (uint16_t)addr[2] | ((uint16_t)addr[3] << 8);
    *(uint16_t *)(void *)(ctx + 86u) = (uint16_t)addr[4] | ((uint16_t)addr[5] << 8);
}

/* sub_01e3d950 (30_text2_tu01.S:1659) — set local BD_ADDR in BB context */
void fn_01e3d950(uint8_t *ctx, uint32_t addr_type, const uint8_t *addr)
{
    ctx[375] = (addr_type != 0u) ? 1u : 0u;
    rom_memcpy(ctx + 376u, addr, 6u);
    *(uint16_t *)(void *)(ctx + 76u) = (uint16_t)addr[0] | ((uint16_t)addr[1] << 8);
    *(uint16_t *)(void *)(ctx + 78u) = (uint16_t)addr[2] | ((uint16_t)addr[3] << 8);
    *(uint16_t *)(void *)(ctx + 80u) = (uint16_t)addr[4] | ((uint16_t)addr[5] << 8);
}

/* sub_01e3d990 (30_text2_tu01.S:1692, absorbing fn_01e3d9ea) — channel map LUT */
void fn_01e3d990(uint8_t *ctx, const uint8_t *ch_map)
{
    uint32_t used_cnt = 0u;
    uint32_t gap = 0u;

    for (uint32_t ch = 0u; ch < 37u; ch++) {
        if (ch == 0u) {
            gap = 0u;
        } else if (ch == 11u) {
            gap = 2u;
        }
        uint8_t rf_ch = (uint8_t)(gap + (ch << 1) + 2u);
        ctx[104u + ch] = (uint8_t)ch;
        ctx[184u + ch] = rf_ch;
        if (((ch_map[ch >> 3] >> (ch & 7u)) & 1u) != 0u) {
            ctx[144u + used_cnt] = (uint8_t)ch;
            ctx[224u + used_cnt] = rf_ch;
            used_cnt++;
        }
    }

    /* Absorbed fn_01e3d9ea */
    for (uint32_t i = 0u; i < 3u; i++) {
        uint8_t rf = ro_01e39156[i];
        uint8_t ch = (uint8_t)(37u + i);
        ctx[141u + i] = ch;
        ctx[221u + i] = rf;
        ctx[181u + i] = ch;
        ctx[261u + i] = rf;
    }

    uint16_t m0 = (uint16_t)ch_map[0] | ((uint16_t)ch_map[1] << 8);
    uint16_t m1 = (uint16_t)ch_map[2] | ((uint16_t)ch_map[3] << 8);
    uint16_t m2 = (uint16_t)((ch_map[4] & 31u) | (used_cnt << 5));
    *(uint16_t *)(void *)(ctx + 46u) = m0;
    *(uint16_t *)(void *)(ctx + 48u) = m1;
    *(uint16_t *)(void *)(ctx + 50u) = m2;
    *(uint16_t *)(void *)(ctx + 600u) = m0;
    *(uint16_t *)(void *)(ctx + 602u) = m1;
    *(uint16_t *)(void *)(ctx + 604u) = m2;
}

/* sub_01e3da46 (30_text2_tu01.S:1776) — configure BB slot role/flags/mode */
void fn_01e3da46(void *slot_v, uint32_t role, uint32_t flag, uint32_t mode)
{
    uint8_t *ctx = *(uint8_t **)(void *)slot_v;
    ctx[343] = (uint8_t)role;
    *(uint16_t *)(void *)(ctx + 350u) = (uint16_t)mode;
    ctx[347] = (uint8_t)flag;
    ctx[348] = 0u;

    uint32_t reg_val = (role << 12) | (flag << 11) | mode;
    volatile uint32_t *ble1c = AC632N_MMIO_PTR(uint32_t, 0x001C801Cu);
    fn_02005860();
    BB_CSYNC();
    ble1c[1] = reg_val;
    BB_CSYNC();
    ble1c[0] = ((bb_slot_idx(slot_v) << 4) & 2032u) | 2053u;
    fn_02005864();
}

/* sub_01e3da9a (30_text2_tu01.S:1815) — program BB slot instant / disable */
void fn_01e3da9a(void *slot_v, uint32_t instant)
{
    volatile uint32_t *ble1c = AC632N_MMIO_PTR(uint32_t, 0x001C801Cu);
    fn_02005860();
    BB_CSYNC();
    ble1c[1] = (instant != 0u) ? (instant | 32768u) : 0u;
    BB_CSYNC();
    ble1c[0] = ((bb_slot_idx(slot_v) << 4) & 4080u) | 4101u;
    fn_02005864();
}

/* Inert mid-entry stubs suppressing absorbed shared-frame gates in 30_text2_tu01.S */
void fn_01e3d4f6(void) {}
void fn_01e3d9ea(void) {}

#else
typedef int tk5_ble_bb_fifo_host_stub_t;
#endif /* !TK5_HOST_TEST */
