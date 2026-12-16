/* NON_MATCHING — readable C draft of FUN_01e04396 (pack 3 bytes → u24).
 *
 * Gate B note: documentation-grade ONLY. Stock owner remains asm/FUN_01e04396.s
 * (kind=asm, note=INCLUDE_ASM, units.json stock_size=16). Do NOT flip units.json.
 * tk5_-prefixed — no link collision with form-writer externs.
 *
 * CFG: q32s-out/matching/disasm/FUN_01e04396.lst — zero-extend b0/b1/b2 then
 * insert at bit positions 0/8/16. sleep_form_fw.h's (uint8_t*) prototype is
 * stale vs .lst three-reg ABI; this draft matches the .lst.
 */
#include <stdint.h>

uint32_t tk5_pack_u24(uint8_t b0, uint8_t b1, uint8_t b2)
{
    uint32_t v = (uint32_t)b0;           /* .lst 0x2: r0 = r0.b0 */
    v |= ((uint32_t)b1 << 8);            /* .lst 0x0/0x4: insert r1 @8 */
    v |= ((uint32_t)b2 << 16);           /* .lst 0x8/0xa: insert r2 @16 */
    return v;                            /* .lst 0xe: rts */
}
