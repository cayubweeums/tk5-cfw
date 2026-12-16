/* NON_MATCHING — readable C draft of FUN_01e05540 (sleep JT evt_id=9 helper).
 *
 * Gate B note: documentation-grade ONLY. Stock-identical owner remains
 * asm/FUN_01e05540.s (kind=asm, note=INCLUDE_ASM; units.json stock_size=38 @0x1E05540;
 * report.json matched_bytes=38/38, identical=true, sha e639eee3...b0da).
 * Do NOT flip units.json. tk5_-prefixed symbols so this draft can never collide with
 * the MATCHING FUN symbol at link time. Poison 0x1e22a78-0x1e23b2e untouched.
 * Full ABI/CFG notes: q32s-out/phase1-fun01e05540-promote-20261214.md.
 */
#include <stdint.h>

/* Opaque stock helpers referenced by the asm unit (declare-only, no invented bodies). */
extern uint32_t tk5_free_ish(uint32_t *p);   /* FUN_01e32b90 free-ish; src/stubs/rom_sdk.h l.29 */
extern uint32_t tk5_fatfs_magic_write(void); /* FUN_01e04336 — write 0x55aa1234 record → uRam00003a10 */

/* Session-object fields cited from wave51-force.txt l.502-509 (+0x314/+0x318/+0x31C/
 * +0x32C/+0x344) and .lst offsets. The real base arrives via implicit unaff r9 in stock;
 * C must pass it explicitly — that ABI change is why this draft is NON_MATCHING. */
typedef struct {
    uint8_t  pad[0x314];       /* up to +0x314 */
    uint32_t seg_bank_off;     /* +0x314 — bank-ptr field, guard + clear (.lst 0x0/0xc) */
    uint32_t f318;             /* +0x318 zeroed (.lst 0x16) */
    uint32_t f31c;             /* +0x31C zeroed (.lst 0x18) */
    uint8_t  pad2[0x32C - 0x320];
    uint32_t f32c;             /* +0x32C zeroed (.lst 0x1a: [r1+0x14] where r1=r9+0x318) */
    uint8_t  pad3[0x344 - 0x330];
    uint8_t  flag344;          /* +0x344 byte store 0 (.lst 0x1c) */
} tk5_sleep_evt_ctx_cite;

/* Readable skeleton of the evt_id=9 helper. Semantics per .lst offsets and wave51-force
 * l.496-512 ONLY; deliberately minimal — no invented accumulator names or tail bytes. */
uint32_t tk5_sleep_evt_helper(tk5_sleep_evt_ctx_cite *ctx)
{
    if (ctx->seg_bank_off != 0u) {          /* .lst 0x0-0x4: guard [r9+0x314] */
        tk5_free_ish((uint32_t *)(uintptr_t)ctx->seg_bank_off); /* call@6 → FUN_01e32b90 */
        ctx->seg_bank_off = 0u;             /* .lst 0xa-0xc */
    }

    ctx->f318 = 0u;                         /* .lst 0x16 [r1+0] */
    ctx->f31c = 0u;                         /* .lst 0x18 [r1+4] */
    ctx->f32c = 0u;                         /* .lst 0x1a [r1+0x14] */
    ctx->flag344 = 0u;                      /* .lst 0x1c b[r9+0x344] */

    return tk5_fatfs_magic_write();         /* call@20 → FUN_01e04336 (tail shape) */
}
