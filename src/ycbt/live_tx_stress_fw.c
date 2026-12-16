/* NON_MATCHING — readable C draft of FUN_01e0ef50 (LIVE STRESS 0x0610 TX body).
 *
 * Gate B: documentation-grade ONLY. Stock owner remains asm/FUN_01e0ef50.s
 * (kind=asm, INCLUDE_ASM, stock_size=94). Soft-timer entry FUN_01e0ef18 (6B);
 * census-split mid FUN_01e0ef1e (18B). ForceDecomp size=116 spans neighbors —
 * Gate A 94 AUTHORITATIVE. Do NOT flip units.json. +0x104 CLOSED.
 *
 * Wire (live_tx_fw.h / wave22): len 0x1c; [0]=6 [1]=0x10 [2]=0x1c [3]=0
 * [8]=v0 [9]=v1 + CRC via FUN_01e09324; TX via FUN_01e0e9a2.
 */
#include <stdint.h>
#include "live_tx_fw.h"

extern uint8_t *tk5_live_alloc(uint32_t len);
extern void     tk5_memset0(uint8_t *p, uint32_t n);
extern void     tk5_crc16_append(uint8_t *frame, uint32_t len);
extern void     tk5_ble_live_tx(uint8_t *frame, uint32_t len);

void tk5_live_tx_stress_build(uint8_t v0, uint8_t v1)
{
    uint8_t *f;

    f = tk5_live_alloc(TK5_LIVE_STRESS_LEN); /* .lst 0x4a: len=28 */
    if (!f)
        return;
    tk5_memset0(f, TK5_LIVE_STRESS_LEN);

    f[0] = 6u;
    f[1] = 0x10u;                       /* STRESS lo */
    f[2] = (uint8_t)TK5_LIVE_STRESS_LEN;
    f[3] = 0u;
    f[TK5_LIVE_STRESS_V0] = v0;
    f[TK5_LIVE_STRESS_V1] = v1;

    tk5_crc16_append(f, TK5_LIVE_STRESS_LEN);
    tk5_ble_live_tx(f, TK5_LIVE_STRESS_LEN);
}
