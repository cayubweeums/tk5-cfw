/* TK5 JieLi BLE Crypto, SAFER+ E1 Authentication & HW TRNG
 * (Slice 8 of asm/reloc/30_text2_tu01.S, lines 10107-10790).
 *
 * Dissolves 11 gates:
 *   fn_01e425f4, fn_01e42634, fn_01e42638, fn_01e42668, fn_01e426dc,
 *   fn_01e42720, fn_01e42736, fn_01e4274c, fn_01e42848, fn_01e42a56,
 *   fn_01e42b9a.
 */

#include <stddef.h>
#include <stdint.h>

#include "ac632n/mmio.h"
#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

/* External C / asm callees */
extern void  fn_02005860(void);
extern void  fn_02005864(void);
extern void  fn_0200587e(void);
extern void  fn_020058a2(uint32_t count);
extern void *fn_02006fb4(const void *addr);
extern void *fn_01e32b3a(uint32_t size);
extern void  fn_01e32b90(void *ptr);
extern void  fn_01e3cb0a(int type, int argc, ...);
extern void  fn_01e427f0(void *block);
extern void  fn_01e42baa(void *link, void *buf);

/* Embedded SAFER+ lookup tables in 30_text2_tu01.S (0x01e422e4..0x01e425f4) */
extern const uint8_t emb_01e422e4[]; /* 256-byte exp S-box (45^x mod 257) */
extern const uint8_t emb_01e423e4[]; /* 256-byte log S-box */
extern const uint8_t emb_01e42503[]; /* Bias table row 1 tail (walked backwards per row) */

/* SAFER+ XOR-vs-ADD byte-lane bitmask (bits {0,3,4,7,8,11,12,15}) */
#define SAFER_XOR_LANE_MASK 0x9999u

/* sub_01e425f4 (30_text2_tu01.S:10112) — fill buffer from HW TRNG (0x1E3B00) */
void fn_01e425f4(void *buf, uint32_t len)
{
    uint8_t *dst = (uint8_t *)buf;
    if (len == 0u) {
        return;
    }

    do {
        uint32_t rnd = ac632n_mmio_read32(AC632N_MMIO_RAND_BASE);
        uint32_t rem = len & 0xFFu;
        uint32_t step = (rem < 4u) ? len : 4u;
        uint32_t chunk = step & 0xFFu;
        rom_memcpy(dst, &rnd, chunk);
        fn_020058a2(10u);
        len -= step;
        dst += chunk;
    } while ((len & 0xFFu) != 0u);
}

/* sub_01e42634 (30_text2_tu01.S:10146) — fill 16-byte random block */
void fn_01e42634(void *buf)
{
    fn_01e425f4(buf, 16u);
}

/* sub_01e42638 (30_text2_tu01.S:10155) — snapshot active link state via fn_01e42baa */
int32_t fn_01e42638(void)
{
    uint8_t *ctx = *(uint8_t *const *)(const void *)g_ram_16d8;
    if (ctx == NULL) {
        return -1;
    }

    uint32_t buf_w[5];
    uint8_t *buf = (uint8_t *)(void *)buf_w;

    fn_02005860();
    buf[2] = 3u;
    fn_01e42baa(*(void *const *)(const void *)(ctx + 220u), buf);
    fn_02005864();
    return 0;
}

/* sub_01e42668 (30_text2_tu01.S:10181) — post packed BD_ADDR + mask/opt to btctrler */
void fn_01e42668(const void *addr, uint32_t mask, uint32_t opt)
{
    const uint8_t *p = (const uint8_t *)addr;
    uint32_t lo32 = (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
                    ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
    uint32_t hi16 = (uint32_t)p[4] | ((uint32_t)p[5] << 8);
    fn_01e3cb0a(0x00400002, 7, 1029u, lo32, hi16, mask, 0u, 0u, opt);
}

/* sub_01e426dc (30_text2_tu01.S:10238) — update link+20 halfword under IRQ lock */
void fn_01e426dc(void *ch, uint32_t param)
{
    fn_02005860();
    uint8_t *link = (uint8_t *)fn_02006fb4(ch);
    if (link != NULL) {
        *(uint16_t *)(void *)(link + 20u) = (uint16_t)param;
    }
    fn_02005864();
}

/* sub_01e42720 (30_text2_tu01.S:10297) — set crypto flag g_ram_16e4[0] = 1 */
void fn_01e42720(void)
{
    if (*(const uint32_t *)(const void *)g_ram_16d8 != 0u) {
        g_ram_16e4[0] = 1u;
    }
}

/* sub_01e42736 (30_text2_tu01.S:10312) — clear crypto flag g_ram_16e4[0] = 0 */
void fn_01e42736(void)
{
    if (*(const uint32_t *)(const void *)g_ram_16d8 != 0u) {
        g_ram_16e4[0] = 0u;
    }
}

/* sub_01e4274c (30_text2_tu01.S:10327) — SAFER+ 17-round key schedule (272 bytes) */
void fn_01e4274c(const void *key, void *round_keys)
{
    const uint8_t *key_p = (const uint8_t *)key;
    uint8_t *out = (uint8_t *)round_keys;
    uint32_t tmp_w[4];
    uint8_t *tmp = (uint8_t *)(void *)tmp_w;
    uint32_t kbuf_w[5];
    uint8_t *kbuf = (uint8_t *)(void *)kbuf_w;

    rom_memset(out, 0, 272u);
    rom_memcpy(tmp, key_p, 16u);

    uint8_t parity = 0u;
    for (uint32_t i = 0u; i < 16u; i++) {
        parity ^= key_p[i];
    }

    rom_memcpy(out, tmp, 16u);
    rom_memcpy(kbuf, tmp, 16u);
    kbuf[16] = parity;

    const uint8_t *bias_row = emb_01e42503;
    uint8_t *dst = out + 16u;

    for (uint32_t round = 0u; round < 16u; round++) {
        for (uint32_t j = 0u; j < 17u; j++) {
            uint8_t v = kbuf[j];
            kbuf[j] = (uint8_t)((uint32_t)(v << 3) | (uint32_t)(v >> 5));
        }

        uint32_t idx = round + 1u;
        const uint8_t *bp = bias_row;
        for (uint32_t j = 0u; j < 16u; j++) {
            uint8_t kb = kbuf[idx];
            uint8_t bb = *bp--;
            *dst++ = (uint8_t)(bb + kb);
            idx++;
            if (idx >= 17u) {
                idx = 0u;
            }
        }

        bias_row += 16;
    }
}

static inline void safer_pht_layer(uint8_t *block)
{
    for (uint32_t i = 0u; i < 16u; i += 2u) {
        uint8_t a = block[i];
        uint8_t b = block[i + 1u];
        block[i + 1u] = (uint8_t)(b + a);
        block[i] = (uint8_t)((uint32_t)(a << 1) + b);
    }
}

/* sub_01e42848 (30_text2_tu01.S:10441) — SAFER+ (Ar / Ar') 8-round block cipher */
void fn_01e42848(void *block, const void *round_keys, uint32_t modified)
{
    uint8_t *blk = (uint8_t *)block;
    const uint8_t *ks = (const uint8_t *)round_keys;
    uint32_t orig_w[4];
    uint8_t *orig = (uint8_t *)(void *)orig_w;

    rom_memcpy(orig, blk, 16u);

    const uint8_t *rk = ks;
    for (uint32_t round = 0u; round < 8u; round++) {
        if (modified != 0u && round == 2u) {
            for (uint32_t i = 0u; i < 16u; i++) {
                if (((1u << i) & SAFER_XOR_LANE_MASK) != 0u) {
                    blk[i] = (uint8_t)(orig[i] ^ blk[i]);
                } else {
                    blk[i] = (uint8_t)(orig[i] + blk[i]);
                }
            }
        }

        for (uint32_t i = 0u; i < 16u; i++) {
            if (((1u << i) & SAFER_XOR_LANE_MASK) != 0u) {
                blk[i] = (uint8_t)(blk[i] ^ rk[i]);
            } else {
                blk[i] = (uint8_t)(blk[i] + rk[i]);
            }
        }

        blk[0]  = emb_01e422e4[blk[0]];
        blk[3]  = emb_01e422e4[blk[3]];
        blk[4]  = emb_01e422e4[blk[4]];
        blk[7]  = emb_01e422e4[blk[7]];
        blk[8]  = emb_01e422e4[blk[8]];
        blk[11] = emb_01e422e4[blk[11]];
        blk[12] = emb_01e422e4[blk[12]];
        blk[15] = emb_01e422e4[blk[15]];

        blk[1]  = emb_01e423e4[blk[1]];
        blk[2]  = emb_01e423e4[blk[2]];
        blk[5]  = emb_01e423e4[blk[5]];
        blk[6]  = emb_01e423e4[blk[6]];
        blk[9]  = emb_01e423e4[blk[9]];
        blk[10] = emb_01e423e4[blk[10]];
        blk[13] = emb_01e423e4[blk[13]];
        blk[14] = emb_01e423e4[blk[14]];

        for (uint32_t i = 0u; i < 16u; i++) {
            if (((1u << i) & SAFER_XOR_LANE_MASK) != 0u) {
                blk[i] = (uint8_t)(blk[i] + rk[16u + i]);
            } else {
                blk[i] = (uint8_t)(blk[i] ^ rk[16u + i]);
            }
        }

        safer_pht_layer(blk);
        fn_01e427f0(blk);
        safer_pht_layer(blk);
        fn_01e427f0(blk);
        safer_pht_layer(blk);
        fn_01e427f0(blk);
        safer_pht_layer(blk);

        rk += 32u;
    }

    const uint8_t *rk17 = ks + 256u;
    for (uint32_t i = 0u; i < 16u; i++) {
        if (((1u << i) & SAFER_XOR_LANE_MASK) != 0u) {
            blk[i] = (uint8_t)(rk17[i] ^ blk[i]);
        } else {
            blk[i] = (uint8_t)(rk17[i] + blk[i]);
        }
    }
}

/* sub_01e42a56 (30_text2_tu01.S:10664) — Bluetooth E1 authentication (Ar + Ar') */
void fn_01e42a56(const void *addr, const void *rand_in, const void *key,
                 uint32_t addr_len, void *out)
{
    const uint8_t *addr_p = (const uint8_t *)addr;
    const uint8_t *rand_p = (const uint8_t *)rand_in;
    const uint8_t *key_p = (const uint8_t *)key;
    uint8_t *out_p = (uint8_t *)out;
    uint32_t addr_exp_w[4];
    uint8_t *addr_exp = (uint8_t *)(void *)addr_exp_w;
    uint32_t k2_w[4];
    uint8_t *k2 = (uint8_t *)(void *)k2_w;

    void *ks = fn_01e32b3a(272u);
    if (ks == NULL) {
        fn_0200587e();
    }

    uint32_t idx = 0u;
    for (uint32_t i = 0u; i < 16u; i++) {
        addr_exp[i] = addr_p[idx++];
        if (idx >= addr_len) {
            idx = 0u;
        }
    }

    for (uint32_t i = 0u; i < 16u; i++) {
        out_p[i] = rand_p[i];
    }

    fn_01e4274c(key_p, ks);
    fn_01e42848(out_p, ks, 0u);

    for (uint32_t i = 0u; i < 16u; i++) {
        out_p[i] = (uint8_t)((rand_p[i] ^ out_p[i]) + addr_exp[i]);
    }

    k2[0]  = (uint8_t)(key_p[0]  + 233u);
    k2[1]  = (uint8_t)(key_p[1]  ^ 229u);
    k2[2]  = (uint8_t)(key_p[2]  + 223u);
    k2[3]  = (uint8_t)(key_p[3]  ^ 193u);
    k2[4]  = (uint8_t)(key_p[4]  + 179u);
    k2[5]  = (uint8_t)(key_p[5]  ^ 167u);
    k2[6]  = (uint8_t)(key_p[6]  + 149u);
    k2[7]  = (uint8_t)(key_p[7]  ^ 131u);
    k2[8]  = (uint8_t)(key_p[8]  ^ 233u);
    k2[9]  = (uint8_t)(key_p[9]  + 229u);
    k2[10] = (uint8_t)(key_p[10] ^ 223u);
    k2[11] = (uint8_t)(key_p[11] + 193u);
    k2[12] = (uint8_t)(key_p[12] ^ 179u);
    k2[13] = (uint8_t)(key_p[13] + 167u);
    k2[14] = (uint8_t)(key_p[14] ^ 149u);
    k2[15] = (uint8_t)(key_p[15] + 131u);

    fn_01e4274c(k2, ks);
    fn_01e42848(out_p, ks, 1u);

    fn_01e32b90(ks);
}

/* sub_01e42b9a (30_text2_tu01.S:10781) — E1 wrapper with 6-byte BD_ADDR */
void fn_01e42b9a(const void *addr, const void *rand_in, const void *key,
                 void *out)
{
    fn_01e42a56(addr, rand_in, key, 6u, out);
}

#else
typedef int tk5_ble_crypto_host_stub_t;
#endif /* !TK5_HOST_TEST */
