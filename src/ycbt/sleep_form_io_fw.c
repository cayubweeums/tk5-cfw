/* NON_MATCHING — readable C drafts of form I/O helpers:
 *   FUN_01e0437e load u32 LE (24B), FUN_01e043a6 store u24 LE (12B),
 *   FUN_01e043b2 store u32 LE (16B).
 *
 * Gate B: documentation-grade ONLY. Stock owners remain asm/FUN_01e043{7e,a6,b2}.s
 * (kind=asm, INCLUDE_ASM). Do NOT flip units.json. tk5_-prefixed.
 *
 * .lst ABI: load(r0=ptr); store_u24(r0=val,r1=dst); store_u32(r0=val,r1=dst).
 * sleep_form_fw.h prototypes may disagree — trust .lst.
 */
#include <stdint.h>

uint32_t tk5_load_u32(const uint8_t *p)
{
    /* FUN_01e0437e — .lst: b[0]|b[1]<<8|b[2]<<16|b[3]<<24 */
    return (uint32_t)p[0]
         | ((uint32_t)p[1] << 8)
         | ((uint32_t)p[2] << 16)
         | ((uint32_t)p[3] << 24);
}

void tk5_store_u24(uint32_t v, uint8_t *dst)
{
    /* FUN_01e043a6 — .lst r0=v, r1=dst */
    dst[0] = (uint8_t)v;
    dst[1] = (uint8_t)(v >> 8);
    dst[2] = (uint8_t)(v >> 16);
}

void tk5_store_u32(uint32_t v, uint8_t *dst)
{
    /* FUN_01e043b2 — .lst r0=v, r1=dst */
    dst[0] = (uint8_t)v;
    dst[1] = (uint8_t)(v >> 8);
    dst[2] = (uint8_t)(v >> 16);
    dst[3] = (uint8_t)(v >> 24);
}
