/* Host-safe auto-HR monitor 0x010C helpers (Slice 3.3).
 *
 * Soft: src/ycbt/hrmonitor_fw.c. Not LIVE TX (0x032F). No tip REPLACE.
 */
#include <stddef.h>

#include "tk5/sensors.h"

void tk5_hrmon_payload(uint8_t enable, uint8_t minutes, uint8_t out[2])
{
    if (out == NULL)
        return;
    out[0] = enable ? 1u : 0u;
    out[1] = minutes;
}

uint32_t tk5_hrmon_apply_flags(uint32_t flags38, uint8_t enable)
{
    uint32_t u;

    if (enable)
        u = flags38 | TK5_SENSOR_HRMON_FLAG_BIT;
    else
        u = flags38 & ~((uint32_t)TK5_SENSOR_HRMON_FLAG_BIT);
    return (u & 0xffffdfffu) | (((u & 0xffffffu) >> 5) & 1u) << 13;
}

int tk5_spo2mon_unsupported_status(uint8_t status)
{
    /* SpO2 monitor 0x0126 / timezone 0x0144 → 0xFC on stock 1.20. */
    return status == TK5_SENSOR_STATUS_UNSUPPORTED;
}
