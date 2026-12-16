/* NON_MATCHING — readable C draft of FUN_01e0eb22 (LIVE HR 0x0601 builder, 226B).
 *
 * Gate B: documentation-grade ONLY. Stock owner remains asm/FUN_01e0eb22.s
 * (kind=asm, INCLUDE_ASM, stock_size=226). Soft-timer entry remains FUN_01e0eb1c
 * (6B trampoline). Do NOT flip units.json. +0x104 CLOSED — do not reopen.
 *
 * Wire (live_tx_fw.h / LIVE): len 7; [0]=6 [1]=1 [2]=7 [3]=0 [4]=HR + CRC.
 * State cite (.lst r5=0x38B0): HR@+416 tick@+418 stage@+417.
 */
#include <stdint.h>
#include "live_tx_fw.h"

extern uint8_t *tk5_live_alloc(uint32_t len);
extern void     tk5_memset0(uint8_t *p, uint32_t n);
extern void     tk5_crc16_append(uint8_t *frame, uint32_t len); /* FUN_01e09324 */
extern void     tk5_ble_live_tx(uint8_t *frame, uint32_t len);  /* FUN_01e0e9a2 */
extern uint32_t tk5_live_stage_query(void); /* .lst relative calls — cite only */

/* Cite-only HR state (NAMED-RAM-ish); not an invented installer. */
extern volatile uint8_t tk5_hr_state_val;   /* b[0x38B0+416] */
extern volatile uint8_t tk5_hr_state_stage; /* b[0x38B0+417] */
extern volatile uint8_t tk5_hr_state_tick;  /* b[0x38B0+418] */

void tk5_live_tx_hr_build(uint8_t sample)
{
    uint8_t *f;

    /* .lst 0xe–0x34: refresh stored HR when stage>=2 and sample differs */
    if (tk5_hr_state_stage >= 2u) {
        if (sample != tk5_hr_state_val) {
            if (tk5_live_stage_query() != 5u) {
                tk5_hr_state_val = sample;
                tk5_hr_state_tick = 0u;
            }
        }
    }

    /* .lst 0x38–0x46: require HR>=31 and tick<=2 before TX */
    if (tk5_hr_state_val < 31u)
        return;
    if (tk5_hr_state_tick > 2u)
        return;
    tk5_hr_state_tick++;

    f = tk5_live_alloc(TK5_LIVE_HR_LEN); /* .lst 0x4a: len=7 */
    if (!f)
        return;
    tk5_memset0(f, TK5_LIVE_HR_LEN);

    f[0] = 6u;                          /* .lst 0x60–0x70 hdr */
    f[1] = 1u;                          /* HR lo */
    f[2] = (uint8_t)TK5_LIVE_HR_LEN;
    f[3] = 0u;
    f[TK5_LIVE_VAL_OFF] = tk5_hr_state_val;

    tk5_crc16_append(f, TK5_LIVE_HR_LEN);
    tk5_ble_live_tx(f, TK5_LIVE_HR_LEN);

    /* .lst 0x80–0xde: stage 4/5 teardown (countdown stage@+417) — INCLUDE_ASM
     * owns exact call graph; draft stops at TX path. */
}
