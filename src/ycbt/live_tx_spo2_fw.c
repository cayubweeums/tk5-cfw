/* NON_MATCHING — readable C draft of FUN_01e0f414 (LIVE SpO2 0x0602 builder, 236B).
 *
 * Gate B: documentation-grade ONLY. Stock owner remains asm/FUN_01e0f414.s
 * (kind=asm, INCLUDE_ASM, stock_size=236). Soft-timer entry remains FUN_01e0f402
 * (18B census prologue). Do NOT flip units.json. +0x104 CLOSED — do not reopen.
 *
 * Wire (live_tx_fw.h / LIVE): len 7; [0]=6 [1]=2 [2]=7 [3]=0 [4]=SpO2 + CRC.
 * State via obj ptr (.lst [r5+420]): val@+4 tick@+5; stage teardown @+6/+8.
 */
#include <stdint.h>
#include "live_tx_fw.h"

extern uint8_t *tk5_live_alloc(uint32_t len);
extern void     tk5_memset0(uint8_t *p, uint32_t n);
extern void     tk5_crc16_append(uint8_t *frame, uint32_t len); /* FUN_01e09324 */
extern void     tk5_ble_live_tx(uint8_t *frame, uint32_t len);  /* FUN_01e0e9a2 */

/* Cite-only SpO2 measure-obj fields; not an invented installer. */
extern volatile uint8_t *tk5_spo2_obj; /* [r5+420] */

void tk5_live_tx_spo2_build(void)
{
    uint8_t *obj = (uint8_t *)tk5_spo2_obj;
    uint8_t *f;
    uint8_t  val;
    uint8_t  tick;

    if (!obj)
        return;

    /* .lst 0xb0–0xc2: require SpO2>=40 and tick<=2 before TX */
    val = obj[4];
    if (val < 40u)
        return;
    tick = obj[5];
    if (tick > 2u)
        return;
    obj[5] = (uint8_t)(tick + 1u);

    f = tk5_live_alloc(TK5_LIVE_SPO2_LEN); /* .lst 0xc4: len=7 */
    if (!f)
        return;
    tk5_memset0(f, TK5_LIVE_SPO2_LEN);

    f[0] = 6u;                          /* .lst 0xda–0xe4 hdr */
    f[1] = 2u;                          /* SpO2 lo */
    f[2] = (uint8_t)TK5_LIVE_SPO2_LEN;
    f[3] = 0u;
    f[TK5_LIVE_VAL_OFF] = val;

    tk5_crc16_append(f, TK5_LIVE_SPO2_LEN);
    tk5_ble_live_tx(f, TK5_LIVE_SPO2_LEN);

    /* .lst 0x0–0xae: stage 4/5 teardown — INCLUDE_ASM owns call graph. */
}
