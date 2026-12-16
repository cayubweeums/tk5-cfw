/* NON_MATCHING — host helpers + device OTA RX-append draft (FUN_01e01756).
 *
 * Gate B: documentation-grade. Stock owner remains asm/FUN_01e01756.s
 * (kind=asm, INCLUDE_ASM, stock_size=78). Do NOT flip units.json.
 * AUTH ≠ OTA. Never stream .ufw / AE00 without exact MAC+file opt-in.
 *
 * .lst: short gate then copy dword path into local buf; len-guard ifs(r4>5).
 * TX chunk path remains FUN_01e01056 → btctrler op 0xb (rcsp_ota_fw.h).
 */
#include "rcsp_ota_fw.h"
#include <stdint.h>

extern void     tk5_memset0(void *p, uint32_t n);
extern uint32_t tk5_ota_buf_ready(void);
extern uint32_t tk5_ota_append_words(uint32_t *dst, const uint32_t *src, uint32_t nwords);

/* Device-side draft of FUN_01e01756 — NON_MATCHING; INCLUDE_ASM owns flash. */
uint32_t tk5_rcsp_ota_rx_append(uint32_t ctx, uint32_t len, uint32_t src)
{
    uint32_t local[8];

    (void)ctx;
    if (!tk5_ota_buf_ready())
        return len;                     /* .lst 0x4–0xc alternate tail */

    /* .lst 0x1e–0x2e: clear 32B scratch; reject len>5 for this path */
    tk5_memset0(local, 32);
    if (len > 5u)
        return 0;

    /* Abbreviated dword copy loop — INCLUDE_ASM owns exact table walk. */
    (void)src;
    (void)tk5_ota_append_words;
    return 0;
}

/* Device-side draft of FUN_01e01056 (70B) — TX chunk → btctrler op 0xb.
 * Arena @0x3ea0: h[+62] active; b[+60] lo=idx hi=limit; [+56]=txbase.
 * Returns 0 OK, −98 when ring empty/done. INCLUDE_ASM keep. */
extern uint32_t tk5_btctrler_op(uint32_t op, uint32_t a1, uint32_t a2); /* op 0xb */

int32_t tk5_rcsp_ota_tx_chunk(volatile uint8_t *arena)
{
    uint16_t active;
    uint8_t  nib, idx, lim;
    uint32_t base, slot;

    if (!arena)
        arena = (volatile uint8_t *)(uintptr_t)0x3ea0u; /* .lst r0 cite */

    active = *(volatile uint16_t *)(arena + 62);
    if (active == 0)
        return 0; /* .lst early out r4=0 */

    nib = arena[60];
    idx = (uint8_t)(nib & 0x0fu);
    lim = (uint8_t)(nib >> 4);
    if (idx >= lim) {
        *(volatile uint16_t *)(arena + 62) = 0;
        return -98; /* .lst r4 += -98 */
    }

    base = *(volatile uint32_t *)(arena + 56);
    slot = base + ((uint32_t)idx << 3);
    arena[60] = (uint8_t)(((idx + 1u) & 0x0fu) | (nib & 0xf0u));

    (void)tk5_btctrler_op(0x0bu, 2u, slot); /* .lst r0=11 r1=2 */
    return 0;
}

/* Device-side draft of FUN_01e00bbc (42B) — seed ctx slot with lit 0x1E240.
 * .lst: *out=0x1E240; pack r1 halfword; helper(ptr,2); then call(144,ptr,6,0).
 * Helpers declare-only. INCLUDE_ASM keep. */
extern uint32_t tk5_rcsp_pack_half(uint16_t *dst, uint32_t n); /* .lst @+0x18 */
extern uint32_t tk5_rcsp_post_seed(uint32_t code, uint16_t *p, uint32_t n, uint32_t z); /* @+0x24 */

uint32_t tk5_rcsp_seed_ctx(uint32_t *out, uint16_t arg)
{
    uint16_t tmp;

    *out = 0x1e240u;                             /* .lst 0x6–0xc */
    tmp = arg;                                   /* .lst 0xe */
    (void)tk5_rcsp_pack_half(&tmp, 2u);          /* .lst 0x14–0x18 */
    return tk5_rcsp_post_seed(144u, &tmp, 6u, 0); /* .lst 0x1c–0x24 */
}

/* Declare-only helpers for FUN_01e017d2 (next-insn; bodies outside this Gate A). */
extern void tk5_rcsp_ota_half_install(uint32_t z, uint32_t lit); /* VA 0x1E3253C size 8 */
extern void tk5_rcsp_ota_half_disarm(uint32_t half);             /* VA 0x1E32590 size 2 */

/* Device-side draft of FUN_01e017d2 (Gate A 48) — arm/disarm OTA half @0x3EA0+472.
 * .lst: r4=0x3EA0; r3=h[+472]; if arm!=0 && half==0 → install(0,lit@0x1E01D96) then clear;
 *       if arm==0 && half!=0 → disarm(half) then clear; else no-op.
 * INCLUDE_ASM keep; units.json not flipped. */
void tk5_rcsp_ota_half_arm(uint32_t arm, uint32_t unused_r1)
{
    volatile uint8_t *base = (volatile uint8_t *)(uintptr_t)0x3EA0u; /* .lst +0x2 */
    uint32_t half = *(volatile uint16_t *)(base + 472u);            /* .lst +0x8 */

    (void)unused_r1;                                                /* .lst +0xc r2=r1 */
    if (arm != 0u) {                                                /* .lst +0xe */
        if (half != 0u)                                             /* .lst +0x10 */
            return;                                                 /* .lst +0x2e */
        tk5_rcsp_ota_half_install(0u, 0x1E01D96u);                  /* .lst +0x12..+0x1a */
        *(volatile uint16_t *)(base + 472u) = 0u;                   /* .lst +0x2a */
        return;
    }
    if (half == 0u)                                                 /* .lst +0x20 */
        return;                                                     /* .lst +0x2e */
    tk5_rcsp_ota_half_disarm(half);                                 /* .lst +0x22..+0x24 */
    *(volatile uint16_t *)(base + 472u) = 0u;                       /* .lst +0x28..+0x2a */
}
