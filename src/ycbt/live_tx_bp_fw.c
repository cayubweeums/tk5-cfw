/* NON_MATCHING — readable C draft of FUN_01e0e9c6 (LIVE BP 0x0603 builder, 240B).
 *
 * Gate B: documentation-grade ONLY. Stock owner remains asm/FUN_01e0e9c6.s
 * (kind=asm, INCLUDE_ASM, stock_size=240). Soft-timer entry remains FUN_01e0e9c0
 * (6B trampoline). Do NOT flip units.json. +0x104 CLOSED — do not reopen.
 *
 * Wire (live_tx_fw.h / LIVE): len 0x14; [0]=6 [1]=3 [2]=0x14 [3]=0
 * [4]=sys [5]=dia [6]=param2 + CRC via FUN_01e09324; TX via FUN_01e0e9a2.
 * State cite @0x32c0: sys@0 dia@1 cnt@2 stage@3 tick@4.
 */
#include <stdint.h>
#include "live_tx_fw.h"

extern uint8_t *tk5_live_alloc(uint32_t len);           /* .lst 0xb2 packer */
extern void     tk5_memset0(uint8_t *p, uint32_t n);    /* .lst 0xc0 */
extern void     tk5_crc16_append(uint8_t *frame, uint32_t len); /* FUN_01e09324 */
extern void     tk5_ble_live_tx(uint8_t *frame, uint32_t len);  /* FUN_01e0e9a2 */

/* Cite-only measure/BP state (NAMED-RAM-ish); not an invented installer. */
extern volatile uint8_t tk5_bp_state_sys;   /* b[0x32c0+0] */
extern volatile uint8_t tk5_bp_state_dia;   /* b[0x32c0+1] */
extern volatile uint8_t tk5_bp_state_cnt;   /* b[0x32c0+2] */
extern volatile uint8_t tk5_bp_state_stage; /* b[0x32c0+3] */
extern volatile uint8_t tk5_bp_state_tick;  /* b[0x32c0+4] */

void tk5_live_tx_bp_build(uint8_t param2)
{
    uint8_t *f;

    if (tk5_bp_state_sys < 40u)          /* .lst 0xa0: if (sys < 40) skip TX */
        return;
    if (tk5_bp_state_tick > 2u)          /* .lst 0xa6 */
        return;
    tk5_bp_state_tick++;

    f = tk5_live_alloc(TK5_LIVE_BP_LEN);
    if (!f)
        return;
    tk5_memset0(f, TK5_LIVE_BP_LEN);

    f[0] = 6u;                          /* .lst 0xc4–0xce hdr */
    f[1] = 3u;                          /* BP lo */
    f[2] = (uint8_t)TK5_LIVE_BP_LEN;
    f[3] = 0u;
    f[TK5_LIVE_BP_SYS_OFF] = tk5_bp_state_sys;
    f[TK5_LIVE_BP_DIA_OFF] = tk5_bp_state_dia;
    f[TK5_LIVE_BP_PARAM2_OFF] = param2;

    tk5_crc16_append(f, TK5_LIVE_BP_LEN);
    tk5_ble_live_tx(f, TK5_LIVE_BP_LEN);
}
