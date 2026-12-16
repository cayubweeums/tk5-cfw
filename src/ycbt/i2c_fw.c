/* NON_MATCHING — I2C probe helper FUN_01e07f64 + host addr packing.
 *
 * Gate B: documentation-grade for device leaf. Stock owner remains
 * asm/FUN_01e07f64.s (kind=asm, INCLUDE_ASM, stock_size=124).
 * Do NOT flip units.json. Probe class 9 → algo; not ADV/OTA.
 *
 * ABI (.lst): r0=addr7, r1=wbuf, r2=wlen, r3=rbuf; [sp+32]=rlen.
 * Gate: b[0x38B0+224] enable; return −1 if off, −2 on xfer fail, 0 OK.
 */
#include "i2c_fw.h"

extern uint32_t tk5_i2c_bus_lock(uint32_t *ctx);   /* .lst ROM @+0x22 */
extern uint32_t tk5_i2c_bus_unlock(uint32_t *ctx); /* .lst ROM @+0x74 */
extern uint32_t tk5_i2c_start(uint32_t bus);       /* .lst rel calls */
extern uint32_t tk5_i2c_addr_byte(uint32_t bus, uint32_t addr_byte);
extern uint32_t tk5_i2c_write_bytes(uint32_t bus, const uint8_t *p, uint32_t n);
extern uint32_t tk5_i2c_read_bytes(uint32_t bus, uint8_t *p, uint32_t n);
extern uint32_t tk5_i2c_stop(uint32_t bus);

extern volatile uint8_t tk5_i2c_enable; /* b[0x38B0+224] */

uint32_t tk5_i2c_write_addr(uint8_t addr7)
{
    return (uint32_t)(addr7 & 0x7fu) << 1;
}

uint32_t tk5_i2c_read_addr(uint8_t addr7)
{
    return ((uint32_t)addr7 << 1) | 1u;
}

uint32_t tk5_algo_probe_class(int xfer_ok)
{
    return xfer_ok ? TK5_ALGO_PROBE_CLASS : 0u;
}

/* Device-side draft of FUN_01e07f64 — NON_MATCHING; INCLUDE_ASM owns flash. */
int32_t tk5_i2c_probe_xfer(uint8_t addr7, const uint8_t *wbuf, uint32_t wlen,
                           uint8_t *rbuf, uint32_t rlen)
{
    uint32_t ctx = 0x4150u; /* .lst r8 cite */
    int32_t  rc = -1;

    if (!tk5_i2c_enable)                /* .lst 0x16 */
        return -1;

    tk5_i2c_bus_lock(&ctx);

    if (wbuf && wlen) {
        tk5_i2c_start(0);
        if (!tk5_i2c_addr_byte(0, tk5_i2c_write_addr(addr7)))
            goto fail;
        if (!tk5_i2c_write_bytes(0, wbuf, wlen))
            goto fail;
    }

    if (rbuf && rlen) {
        tk5_i2c_start(0);
        if (!tk5_i2c_addr_byte(0, tk5_i2c_read_addr(addr7)))
            goto fail;
        if (!tk5_i2c_read_bytes(0, rbuf, rlen))
            goto fail;
    }

    tk5_i2c_stop(0);
    rc = 0;
    goto out;

fail:
    tk5_i2c_stop(0);
    rc = -2;                            /* .lst 0x70 */
out:
    tk5_i2c_bus_unlock(&ctx);
    return rc;
}

/* Declare-only: .lst +0x1a/+0x2a short-call next-insn → VA 0x1E07E98 (no units row). */
uint32_t tk5_i2c_byte_via_helper(uint32_t ctx, uint32_t last_flag);

/* Device-side draft of FUN_01e07f30 (Gate A stock_size=52 AUTHORITATIVE) — fill buf
 * via helper for count-1 bytes with last_flag=1, then last byte with last_flag=0.
 * INCLUDE_ASM keep. Sibling of tk5_i2c_probe_xfer. */
uint32_t tk5_i2c_fill_via_helper(uint32_t ctx_r6, uint8_t *buf_r5, uint32_t count_r2,
                                 uint32_t ret_r8)
{
    uint32_t i;
    uint32_t last;

    if (buf_r5 == 0 || count_r2 == 0u) {              /* .lst +0xa/+0xc */
        return (uint32_t)-1;                         /* .lst +0x8 r0=-1 kept into epilogue */
    }

    last = count_r2 - 1u;                            /* .lst +0xe r7 = r2-1 */
    for (i = 0u; i < last; i++) {                    /* .lst +0x12..+0x22 */
        buf_r5[i] = (uint8_t)tk5_i2c_byte_via_helper(ctx_r6, 1u); /* +0x14 r1=1; +0x1a call → VA 0x1E07E98 */
    }
    buf_r5[last] = (uint8_t)tk5_i2c_byte_via_helper(ctx_r6, 0u); /* .lst +0x26 r1=0; +0x2a call → same VA */
    return ret_r8;                                   /* .lst +0x30 */
}

/* Declare-only: .lst +0x14 `81 f3` next-insn → VA 0x1E32B3A (FUN_01e32b3a size 10).
 * Same alloc helper as algo slot_a48_bind — local extern, do NOT #include algo_fw.h. */
uint32_t tk5_i2c_alloc_n(uint32_t nbytes);
/* Declare-only: .lst +0x1e `97 f3` ROM tag 0x2FEF10 → VA 0x20FEF10 (0x1E00000+tag). */
void tk5_i2c_rom_memset(void *dst, uint32_t fill, uint32_t n);

/* Device-side draft of FUN_01e07fe0 (Gate A stock_size=58 AUTHORITATIVE) — alloc 20 B,
 * ROM zero-fill, then write fields; out_slot==0 → return 0. INCLUDE_ASM keep. */
uint32_t tk5_i2c_slot20_alloc_fill(uint32_t *out_slot, uint32_t field12, uint32_t a2_unused,
                                   uint32_t field0, uint32_t field16_b, uint32_t field4)
{
    uint32_t slot;

    (void)a2_unused;                                 /* .lst: r2 live-in, unused in Gate A window */
    if (out_slot == 0)                               /* .lst +0x8: if (r4 == 0) → +0x36 */
        return 0u;                                   /* .lst +0x36: r0 = 0; epilogue */

    slot = tk5_i2c_alloc_n(20u);                     /* .lst +0x12 r0=20; +0x14 call → VA 0x1E32B3A */
    /* .lst +0x18: r7 = r0 (slot); r0 still slot into ROM call */
    tk5_i2c_rom_memset((void *)(uintptr_t)slot, 0u, 20u); /* .lst +0x1a r1=0; +0x1c r2=20; +0x1e ROM @0x20FEF10 */

    *(uint32_t *)(uintptr_t)slot = field0;           /* .lst +0x22: [r7+0] = r6 */
    *(uint32_t *)((uintptr_t)slot + 4u) = field4;    /* .lst +0x24: [r7+4] = r8 */
    *(uint32_t *)((uintptr_t)slot + 12u) = field12;  /* .lst +0x28: [r7+12] = r5 */
    *(uint8_t *)((uintptr_t)slot + 16u) = (uint8_t)field16_b; /* .lst +0x2a: b[r7+16] = r9 */
    *(uint8_t *)((uintptr_t)slot + 17u) = 1u;        /* .lst +0x2e/+0x30: r0=1; b[r7+17]=r0 */
    *out_slot = slot;                                /* .lst +0x32: [r4+0] = r7 */
    return 1u;                                       /* .lst +0x34: epilogue with r0=1 */
}

/* Declare-only: .lst +0x48 `81 f3` tag 0x2AE12 → next-insn
 * printf $((0x1E01526+0x48+4+0x2AE12)) = 0x1E2C384 (mid +0x4C of FUN_01e2c338;
 * ≠ naive base+rel 0x1E2C338). Local extern; do NOT #include other homes. */
uint32_t tk5_i2c_call_2c384(uint32_t lit26, uint32_t lit5, uint32_t a0, uint32_t a1,
                            void *p_or_a2, uint32_t two_or_a3, uint32_t mode);

/* Device-side draft of FUN_01e01526 (Gate A stock_size=80 AUTHORITATIVE) — mode pack
 * then helper @0x1E2C384. INCLUDE_ASM keep. */
uint32_t tk5_i2c_mode_pack_01526(uint32_t a0, uint32_t a1, void *a2, uint32_t a3,
                                 uint32_t mode)
{
    uint16_t half;

    if (a0 == 0u)                                    /* .lst +0x8: if (r4 == 0) → +0x20 */
        return 0xFFFFFFA1u;                          /* .lst +0x20: r0 = -95; +0x24 → +0x4c */

    if (mode == 4u) {                                /* .lst +0xc: if (r0 == 4) → +0x26 */
        half = 0x55A2u;                              /* .lst +0x26/+0x2a: enc a2 55; h[sp+14] */
        /* .lst +0x2e: r0 = 4; fall +0x30 */
        return tk5_i2c_call_2c384(26u, 5u, a0, a1, &half, 2u, 4u);
        /* .lst +0x30 [sp+8]=4; +0x32..+0x34 [sp+4]=2; +0x36 r2=sp+14; +0x38 → +0x3e;
         * +0x3e r0=26; +0x40 r1=5; +0x42 [sp]=r2; +0x44 r2=r4; +0x46 r3=r5; +0x48 call */
    }

    if (mode != 3u) {                                /* .lst +0x10: if (r0 != 3) → +0x3a */
        /* .lst +0x3a [sp+8]=mode; +0x3c [sp+4]=r3; join +0x3e (r2 still orig a2) */
        return tk5_i2c_call_2c384(26u, 5u, a0, a1, a2, a3, mode);
    }

    half = 0x55A1u;                                  /* .lst +0x14/+0x18: enc a1 55 (:55a0 artifact) */
    /* .lst +0x1c r0=3; +0x1e → +0x30 */
    return tk5_i2c_call_2c384(26u, 5u, a0, a1, &half, 2u, 3u);
}

/* Declare-only: .lst +0x8 `bf f3` next-insn → VA 0x1E07F64 (FUN_01e07f64 Gate A 124).
 * Call-site packs 1-arg obj on [sp]; do NOT wire same-file 5-arg tk5_i2c_probe_xfer. */
uint32_t tk5_i2c_call_07f64(uint32_t obj);

/* Device-side draft of FUN_01e092c4 (Gate A stock_size=24 AUTHORITATIVE) — desc +0x28
 * status→class. INCLUDE_ASM keep. */
uint32_t tk5_i2c_call_status_92c4(uint32_t obj)
{
    uint32_t st;

    /* .lst +0x4/+0x6: r4 = arg; [sp] = r4 */
    st = tk5_i2c_call_07f64(obj);                    /* .lst +0x8 call → VA 0x1E07F64 */
    /* .lst +0xc: r1 = r0; +0xe: r0 = 0 */
    if (st == 0u)                                    /* .lst +0x10: if (r1 == 0) → +0x14 */
        return 0u;
    return TK5_ALGO_PROBE_CLASS;                     /* .lst +0x12: r0 = 9 */
}
