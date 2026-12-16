/* NON_MATCHING — readable C draft of FUN_01e05580 (sleep evt_id=11 status).
 *
 * Gate B note: documentation-grade ONLY. Stock owner remains asm/FUN_01e05580.s
 * (kind=asm, note=INCLUDE_ASM, units.json stock_size=14). Do NOT flip units.json.
 * tk5_-prefixed — no link collision. Poison 0x1e22a78–0x1e23b2e untouched.
 *
 * CFG: q32s-out/matching/disasm/FUN_01e05580.lst (Gate A nbytes=14).
 * Shape: call helper → (r0|1)==5? branch : call helper2. Likely wear/status probe
 * cousin of wear 05566 mask path — relative bl targets unresolved in 14B leaf.
 */
#include <stdint.h>

#define TK5_STATUS_MASK_EQ 5u

extern uint32_t tk5_status_probe(void); /* .lst 0x0 relative call */
extern uint32_t tk5_status_alt(void);   /* .lst 0xa relative call */

uint32_t tk5_sleep_evt_status(void)
{
    uint32_t v = tk5_status_probe();

    v |= 1u; /* .lst 0x4 */
    if (v == TK5_STATUS_MASK_EQ) /* .lst 0x6 */
        return v;
    return tk5_status_alt();
}
