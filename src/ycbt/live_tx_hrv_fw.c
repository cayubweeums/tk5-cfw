/* NON_MATCHING — readable C draft of FUN_01e0ec0a (LIVE HRV builder, 118B).
 *
 * Gate B: documentation-grade ONLY. Stock owner remains asm/FUN_01e0ec0a.s
 * (kind=asm, INCLUDE_ASM, stock_size=118). Soft-timer entry FUN_01e0ec04.
 * Shares ftype lo=3 / len=20 with BP path (live_tx_fw.h TK5_LIVE_BP_HRV).
 * Do NOT flip units.json. +0x104 CLOSED.
 *
 * Wire (.lst): [0]=6 [1]=3 [2]=20 [3]=0 [7]=HRV + CRC + BLE TX.
 * State cite r6=0x32C4: val@+1 tick@+3 stage@+2.
 */
#include <stdint.h>
#include "live_tx_fw.h"

extern uint8_t *tk5_live_alloc(uint32_t len);
extern void     tk5_memset0(uint8_t *p, uint32_t n);
extern void     tk5_crc16_append(uint8_t *frame, uint32_t len);
extern void     tk5_ble_live_tx(uint8_t *frame, uint32_t len);
extern uint32_t tk5_live_stage_query(void);

extern volatile uint8_t tk5_hrv_state_val;   /* b[0x32C4+1] */
extern volatile uint8_t tk5_hrv_state_stage; /* b[0x32C4+2] */
extern volatile uint8_t tk5_hrv_state_tick;  /* b[0x32C4+3] */

#define TK5_LIVE_HRV_LEN 20u
#define TK5_LIVE_HRV_VAL_OFF 7u

void tk5_live_tx_hrv_build(uint8_t sample)
{
    uint8_t *f;

    /* .lst 0xa–0x2a: refresh val when stage>=2 and sample differs */
    if (tk5_hrv_state_stage >= 2u) {
        if (sample != tk5_hrv_state_val) {
            if (tk5_live_stage_query() != 5u) {
                tk5_hrv_state_val = sample;
                tk5_hrv_state_tick = 0u;
            }
        }
    }

    /* .lst 0x2c–0x3a: require HRV>=6 and tick<=2 */
    if (tk5_hrv_state_val < 6u)
        return;
    if (tk5_hrv_state_tick > 2u)
        return;
    tk5_hrv_state_tick++;

    f = tk5_live_alloc(TK5_LIVE_HRV_LEN);
    if (!f)
        return;
    tk5_memset0(f, TK5_LIVE_HRV_LEN);

    f[0] = 6u;
    f[1] = 3u;                          /* same lo as BP; layout differs */
    f[2] = (uint8_t)TK5_LIVE_HRV_LEN;
    f[3] = 0u;
    f[TK5_LIVE_HRV_VAL_OFF] = tk5_hrv_state_val;

    tk5_crc16_append(f, TK5_LIVE_HRV_LEN);
    tk5_ble_live_tx(f, TK5_LIVE_HRV_LEN);
}
