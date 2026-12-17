/* Host-safe LIVE TX 0x06xx framing helpers (Slice 3.3).
 *
 * Soft: src/ycbt/live_tx_fw.c / live_tx_hr_fw.c. Header layout
 * [0]=6 [1]=lo [2]=len [3]=0; value @4. No BLE alloc/TX — no tip REPLACE.
 */
#include <stddef.h>

#include "tk5/sensors.h"

const char *tk5_live_ftype_name(uint16_t ftype)
{
    switch (ftype) {
    case TK5_LIVE_FTYPE_HR:
        return "HR";
    case TK5_LIVE_FTYPE_SPO2:
        return "SpO2";
    case TK5_LIVE_FTYPE_BP_HRV:
        return "BP_or_HRV";
    case TK5_LIVE_FTYPE_STRESS:
        return "STRESS";
    default:
        return 0;
    }
}

int tk5_live_hdr_fill(uint8_t *buf, uint32_t buflen, uint8_t lo, uint8_t len)
{
    if (buf == NULL || buflen < 4u || len < 4u)
        return -1;
    buf[0] = 6u;
    buf[1] = lo;
    buf[2] = len;
    buf[3] = 0u;
    return 0;
}

int tk5_live_hr_ready_to_tx(uint8_t hr_bpm, uint8_t tick)
{
    /* Soft HR builder: require HR>=31 and tick<=2 before TX. */
    return (hr_bpm >= 31u) && (tick <= 2u);
}
