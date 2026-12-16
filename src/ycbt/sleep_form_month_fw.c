/* NON_MATCHING — readable C draft of FUN_01e03c38 (month length helper).
 *
 * Gate B: documentation-grade ONLY. Stock owner remains asm/FUN_01e03c38.s
 * (kind=asm, INCLUDE_ASM, stock_size=30). Do NOT flip units.json.
 *
 * ABI (.lst): r0=leap (0/1), r1=mon_idx (0-based; 1=Feb in caller mon-13 path).
 * Feb (r1==1): return 28+leap. Else: 30/31 via (idx parity) ^ 31.
 */
#include <stdint.h>

uint32_t tk5_month_days(uint32_t leap, uint32_t mon_idx)
{
    if (mon_idx == 1u)                 /* .lst 0x0: if (r1 != 1) */
        return 28u + (leap & 1u);      /* .lst 0x4: r0 += 28 */

    /* .lst 0xa–0x18: base=(mon_idx>6)?1:0; return (base+mon_idx)&1 ^ 31 */
    {
        uint32_t base = (mon_idx > 6u) ? 1u : 0u;
        return ((base + mon_idx) & 1u) ^ 31u;
    }
}
