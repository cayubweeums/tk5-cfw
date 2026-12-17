/* TK5 JieLi BTstack SM Bond Device DB & TRNG/AES Glue
 * (Slice 1 of asm/reloc/10_text1_tu11.S).
 *
 * Dissolves 11 gates (328 insns):
 *   fn_01e2f6ae,
 *   fn_01e2f6e2 (+ absorbed fn_01e2f740),
 *   fn_01e2f742, fn_01e2f7c2, fn_01e2f7f2, fn_01e2f85e,
 *   fn_01e2f8fc, fn_01e2f938, fn_01e2f9b4, fn_01e2fb76, fn_01e2fb9c.
 */

#include <stddef.h>
#include <stdint.h>

#include "ac632n/mmio.h"
#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

/* External C / asm callees */
extern void     fn_02005860(void);
extern void     fn_02005864(void);
extern void     fn_0200587e(void);
extern void    *fn_01e2c00e(uint32_t handle);
extern int      fn_01e2c338(uint32_t msg, uint32_t argc, ...);
extern void     fn_01e2c5b6(void *dst, uint32_t val);
extern void     fn_01e2cad8(void *node);
extern void     fn_01e2cb30(void);
extern void     fn_01e2cce4(void *cb, uint32_t cid);
extern void     fn_01e2e99a(void *buf, uint32_t off, uint32_t val);
extern void     fn_01e2e9aa(const void *src, void *dst);
extern void     fn_01e2f992(uint32_t io_cap);
extern void     fn_01e31084(uint32_t pkt_type, uint32_t ch, const uint8_t *evt,
                            uint32_t size);
extern void     fn_01e317c6(uint32_t pkt_type, uint32_t handle,
                            const uint8_t *pkt, uint32_t size);
extern void    *fn_01e32b3a(uint32_t size);
extern void     fn_01e32b90(void *ptr);
extern uint32_t fn_01e35320(uint32_t id, const void *buf, uint32_t len);
extern uint32_t fn_01e353b8(uint32_t id, void *buf, uint32_t len);
extern void     fn_01e41ec2(const void *key_le, const void *pt_le);

/* sub_01e2f6ae (10_text1_tu11.S:7336) — init 1-slot LE device DB */
void fn_01e2f6ae(void)
{
    uint32_t *slot = (uint32_t *)fn_01e32b3a(56u);
    if (slot == NULL) {
        fn_0200587e();
    }
    *(uint32_t **)(void *)g_ram_246c = slot;
    slot[0] = 255u;
}

/* sub_01e2f6e2 (10_text1_tu11.S:7369, absorbing fn_01e2f740) — read DB entry */
void fn_01e2f6e2(int32_t idx, uint32_t *type_out, void *addr_out, void *irk_out)
{
    if (idx < 0) {
        if (type_out != NULL) {
            *type_out = 255u;
        }
        if (addr_out != NULL) {
            rom_memset(addr_out, 0, 6u);
        }
        if (irk_out != NULL) {
            rom_memset(irk_out, 0, 16u);
        }
        return;
    }

    uint8_t *const *db = (uint8_t *const *)(const void *)g_ram_246c;
    if (type_out != NULL) {
        *type_out = *(const uint32_t *)(const void *)db[idx];
    }
    if (addr_out != NULL) {
        rom_memcpy(addr_out, db[idx] + 4u, 6u);
    }
    if (irk_out != NULL) {
        rom_memcpy(irk_out, db[idx] + 10u, 16u);
    }
}

/* sub_01e2f742 (10_text1_tu11.S:7425) — read encryption keys from LE device DB */
void fn_01e2f742(int32_t idx, uint16_t *ediv_out, void *rand_out, void *ltk_out,
                 uint32_t *ksz_out, uint32_t *sec_out, uint32_t *auth_out)
{
    if (idx < 0) {
        return;
    }
    uint8_t *const *db = (uint8_t *const *)(const void *)g_ram_246c;
    const uint8_t *p = db[idx] + 26u;

    if (ediv_out != NULL) {
        *ediv_out = *(const uint16_t *)(const void *)(p + 16u);
    }
    if (rand_out != NULL) {
        rom_memcpy(rand_out, p + 18u, 8u);
    }
    if (ltk_out != NULL) {
        rom_memcpy(ltk_out, p, 16u);
    }
    if (ksz_out != NULL) {
        *ksz_out = p[26];
    }
    if (sec_out != NULL) {
        *sec_out = p[27];
    }
    if (auth_out != NULL) {
        *auth_out = p[28];
    }
}

/* sub_01e2f7c2 (10_text1_tu11.S:7487) — add identity entry to LE device DB */
int32_t fn_01e2f7c2(uint32_t addr_type, const void *addr, const void *irk)
{
    uint8_t *rec = *(uint8_t **)(void *)g_ram_246c;
    if (*(uint32_t *)(void *)rec != 255u) {
        return -1;
    }
    *(uint32_t *)(void *)rec = addr_type;
    rom_memcpy(rec + 4u, addr, 6u);
    rom_memcpy(rec + 10u, irk, 16u);
    return 0;
}

/* sub_01e2f7f2 (10_text1_tu11.S:7513) — write encryption keys to LE device DB */
void fn_01e2f7f2(int32_t idx, uint32_t ediv, const void *rand8,
                 const void *ltk16, uint32_t ksz, uint32_t sec, uint32_t auth)
{
    if (idx < 0) {
        return;
    }
    uint8_t *const *db = (uint8_t *const *)(const void *)g_ram_246c;
    uint8_t *p = db[idx] + 26u;

    *(uint16_t *)(void *)(p + 16u) = (uint16_t)ediv;
    if (rand8 != NULL) {
        rom_memcpy(p + 18u, rand8, 8u);
    }
    if (ltk16 != NULL) {
        rom_memcpy(p, ltk16, 16u);
    }
    p[26] = (uint8_t)ksz;
    p[27] = (uint8_t)sec;
    p[28] = (uint8_t)auth;
}

/* sub_01e2f85e (10_text1_tu11.S:7564) — free LE device DB */
void fn_01e2f85e(void)
{
    void *p = *(void **)(void *)g_ram_246c;
    if (p != NULL) {
        fn_01e32b90(p);
        *(void **)(void *)g_ram_246c = NULL;
    }
}

/* sub_01e2f8fc (10_text1_tu11.S:7605) — sm_just_works_confirm */
void fn_01e2f8fc(uint32_t handle)
{
    uint8_t *hci = (uint8_t *)fn_01e2c00e(handle);
    if (hci == NULL) {
        return;
    }
    fn_02005860();
    uint8_t *sm = *(uint8_t **)(void *)g_ram_1104;
    sm[21] = 2u;
    if (*(uint32_t *)(void *)(hci + 72u) == 3u) {
        *(uint32_t *)(void *)(hci + 72u) = (sm[48] != 0u) ? 63u : 6u;
    }
    fn_02005864();
    (void)fn_01e2c338(29u, 1u, 2u);
}

/* sub_01e2f938 (10_text1_tu11.S:7637) — sm_passkey_input */
void fn_01e2f938(uint32_t handle, uint32_t passkey)
{
    uint8_t *hci = (uint8_t *)fn_01e2c00e(handle);
    if (hci == NULL) {
        return;
    }
    fn_02005860();
    uint8_t *sm = *(uint8_t **)(void *)g_ram_1104;
    rom_memset(sm + 32u, 0, 16u);
    fn_01e2c5b6(sm + 32u, passkey);
    sm[21] = 3u;
    if (*(uint32_t *)(void *)(hci + 72u) == 3u) {
        *(uint32_t *)(void *)(hci + 72u) = 6u;
    }
    fn_02005864();
    (void)fn_01e2c338(29u, 1u, 2u);
}

/* sub_01e2f9b4 (10_text1_tu11.S:7702) — sm_init (ER/IR TRNG + VM key 109) */
void fn_01e2f9b4(void)
{
    if (*(void **)(void *)g_ram_1104 != NULL) {
        fn_0200587e();
    }
    uint8_t *sm = (uint8_t *)fn_01e32b3a(480u);
    if (sm == NULL) {
        fn_0200587e();
        sm = NULL;
    }
    *(uint8_t **)(void *)g_ram_1104 = sm;
    fn_01e2cb30();

    sm = *(uint8_t **)(void *)g_ram_1104;
    rom_memset(sm, 0, 480u);
    *(uint16_t *)(void *)(sm + 400u) = 0xFFFFu;
    fn_01e2f992(3u);

    uint32_t vm_w[9];
    uint8_t *vm = (uint8_t *)(void *)vm_w;
    if (fn_01e353b8(109u, vm, 34u) != 34u || *(uint16_t *)(void *)vm != 21921u) {
        *(uint16_t *)(void *)vm = 21921u;
        volatile uint32_t *trng = AC632N_MMIO_PTR(uint32_t, 0x001E3B00u);
        for (uint32_t i = 0u; i < 16u; i++) {
            uint32_t r = *trng;
            vm[2u + i] = (uint8_t)r;
            vm[18u + i] = (uint8_t)(r >> 8);
        }
        (void)fn_01e35320(109u, vm, 34u);
    }

    sm = *(uint8_t **)(void *)g_ram_1104;
    uint8_t *p308 = sm + 308u;
    rom_memcpy(p308 + 108u, vm + 2u, 16u);
    rom_memcpy(p308 + 124u, vm + 18u, 16u);

    *(uint16_t *)(void *)(p308 + 6u) |= 0x8000u;
    p308[1] = 15u;
    p308[2] = 16u;
    p308[3] = 7u;
    *(int32_t *)(void *)(p308 + 8u) = -1;
    p308[12] = 0u;
    *(uint32_t *)(void *)(p308 + 16u) = 0u;
    *(uint32_t *)(void *)(p308 + 20u) = 0u;
    *(uint32_t *)(void *)(p308 + 60u) = 0u;
    *(int32_t *)(void *)(p308 + 32u) = -1;
    *(uint32_t *)(void *)(p308 + 36u) = 0u;
    *(uint32_t *)(void *)(p308 + 52u) = 0u;
    *(uint32_t *)(void *)(p308 + 56u) = 0u;
    *(uint16_t *)(void *)(sm + 400u) = 0xFFFFu;
    p308[0] = 0u;

    *(void **)(void *)(p308 + 76u) = (void *)(uintptr_t)fn_01e31084;
    fn_01e2cad8(p308 + 72u);
    fn_01e2cce4((void *)(uintptr_t)fn_01e317c6, 6u);

    sm = *(uint8_t **)(void *)g_ram_1104;
    *(uint16_t *)(void *)(sm + 412u) = 100u;
    *(uint32_t *)(void *)(sm + 324u) = ((sm[321] & 15u) != 0u) ? 3u : 1u;
    *(uint32_t *)(void *)(sm + 328u) = 1u;
}

/* sub_01e2fb76 (10_text1_tu11.S:7916) — build d1() 16-byte plaintext */
void fn_01e2fb76(uint32_t d, uint32_t r, void *out16)
{
    rom_memset(out16, 0, 16u);
    fn_01e2e99a(out16, 12u, r);
    fn_01e2e99a(out16, 14u, d);
}

/* sub_01e2fb9c (10_text1_tu11.S:7939) — start LE_Encrypt AES-128 request */
void fn_01e2fb9c(const void *key16, const void *pt16, void *ctx)
{
    uint8_t *sm = *(uint8_t **)(void *)g_ram_1104;
    *(uint32_t *)(void *)(sm + 368u) = 1u;
    *(void **)(void *)(sm + 372u) = ctx;

    uint8_t key_le[16];
    uint8_t pt_le[16];
    fn_01e2e9aa(key16, key_le);
    fn_01e2e9aa(pt16, pt_le);
    fn_01e41ec2(key_le, pt_le);
}

/* Inert mid-entry stub suppressing absorbed shared-frame fn_01e2f740 */
void fn_01e2f740(void) {}

#else
typedef int tk5_ble_btstack_pool_sm_host_stub_t;
#endif /* !TK5_HOST_TEST */
