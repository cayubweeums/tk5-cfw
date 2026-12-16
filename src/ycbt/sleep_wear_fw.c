/* NON_MATCHING — readable C draft of FUN_01e05566 (sleep_wear_state, evt_id=10).
 *
 * Gate B note: documentation-grade ONLY. Stock owner remains asm/FUN_01e05566.s
 * (kind=asm, note=INCLUDE_ASM, units.json stock_size=72). Do NOT flip units.json.
 * tk5_-prefixed — no link collision. Poison 0x1e22a78–0x1e23b2e untouched.
 *
 * SLEEP-EVT-HANDLERS: sleep_wear_state OK/FAIL. CFG: wave51-force size=72 +
 * q32s-out/matching/disasm/FUN_01e05566.lst (Gate A nbytes=72).
 */
#include <stdint.h>

#define TK5_WEAR_OK_MASK_EQ  5u /* (wear|1)==5 → OK/FAIL log path */

extern uint32_t tk5_wear_probe(void); /* FUN_01e03e6c */
extern void     tk5_fmt_log_wear(uint32_t lit, uint32_t ok_or_fail_lit); /* FUN_01e03886 */
extern uint32_t tk5_rom_wear_cb(uint32_t a, uint32_t b, uint32_t self); /* pcRam00004b44 */
extern void     tk5_wear_fail_a(void); /* FUN_01e04d88 */
extern uint32_t tk5_wear_fail_b(void); /* FUN_01e04d9a */

/* Cite-only measure-obj neighbors (NAMED-RAM); not invented installers. */
extern volatile uint8_t  tk5_cRam0000454f;
extern volatile uint16_t tk5_sRam0000454a;
extern volatile uint32_t tk5_uRam00004554;

uint32_t tk5_sleep_wear_state(void)
{
    uint32_t wear = tk5_wear_probe(); /* .lst 0x0 */

    if ((wear | 1u) == TK5_WEAR_OK_MASK_EQ) { /* .lst 0x6-0xa */
        uint32_t lit = (wear == 4u) ? 0x1e364e4u : 0x1e364e7u; /* OK vs FAIL str */
        tk5_fmt_log_wear(0x1e364ecu, lit);
        return tk5_rom_wear_cb(1u, (uint32_t)(wear != 4u), 0u /* ROM self */);
    }

    /* Fail / not-ready path — wave51: if cRam0000454f==0 then arm + helpers */
    if (tk5_cRam0000454f == 0) {
        tk5_uRam00004554 = 1u;
        tk5_wear_fail_a();
        return tk5_wear_fail_b();
    }
    tk5_sRam0000454a = (uint16_t)(tk5_sRam0000454a + 1u);
    return 0x4400u; /* measure-obj base cite */
}
