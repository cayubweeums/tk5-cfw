/* Partial link smoke — force several MATCHING leaves into one ELF.
 * Not a bootable firmware. See README.md.
 * Compile with -fno-builtin so clang does not emit memcpy/memset.
 *
 * Cite-only deepening (2026-12-14, deleg frame):
 * - Leaves pulled here (FUN_01e092f0 CRC, FUN_01e09324) are real MATCHING
 *   archive symbols in q32s-out/matching/libstock_matching.a — not fakes.
 *   Verify: `ar t libstock_matching.a | grep FUN_01e092f0`.
 * - rom_weak.c supplies intentional fake bodies only, so this partial link
 *   can report undefs elsewhere (src/stubs/rom_weak.c header).
 * - rom_sdk.h is the declare-only catalog for ROM/vendor symbols; do not
 *   invent bodies there (src/stubs/rom_sdk.h).
 * - Not bootable: flash vehicle LIVE = stitch/packer-valid → CDN UFW
 *   (upgrade29/30), never this ELF — q32s-out/matching/link-smoke/BOOT-PATH.md.
 * - Build pitfalls in src/link/README.md ("Proven smoke"): clang compiles
 *   with -target q32s; link via raw ld -m elf32q32s (clang driver picks the
 *   wrong emulation).
 */
#include <stdint.h>

extern uint16_t FUN_01e092f0(uint8_t *data, int len, uint16_t *seed_opt);
extern void FUN_01e09324(uint8_t *buf, int len);
extern uint32_t FUN_01e10cea(void);
extern uint32_t FUN_01e10bc2(void);
extern uint32_t FUN_01e0e7c2(uint32_t mtype, uint32_t start_stop);
extern uint32_t FUN_01e113f0(void);

uint16_t tk5_link_smoke_crc_empty(void)
{
    return FUN_01e092f0((uint8_t *)0, 0, (uint16_t *)0);
}

/* Address-of only — do not call at runtime (needs RAM/ROM). */
uint32_t tk5_link_smoke_leaf_addrs(uint32_t *out, uint32_t cap)
{
    uint32_t n = 6;

    if (out == 0 || cap == 0)
        return n;
    if (cap < n)
        n = cap;
    /* Assign one-by-one — avoids clang emitting memcpy for a static table. */
    if (n > 0)
        out[0] = (uint32_t)(uintptr_t)&FUN_01e092f0;
    if (n > 1)
        out[1] = (uint32_t)(uintptr_t)&FUN_01e09324;
    if (n > 2)
        out[2] = (uint32_t)(uintptr_t)&FUN_01e10cea;
    if (n > 3)
        out[3] = (uint32_t)(uintptr_t)&FUN_01e10bc2;
    if (n > 4)
        out[4] = (uint32_t)(uintptr_t)&FUN_01e0e7c2;
    if (n > 5)
        out[5] = (uint32_t)(uintptr_t)&FUN_01e113f0;
    return n;
}
