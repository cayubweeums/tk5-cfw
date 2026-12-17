/* Host-safe LIVE measure (0x032F) pure helpers (Slice 3.3).
 *
 * Soft map: src/ycbt/measure_fw.c — cmd>2 fail path, enable bits, soft-timer
 * period floor 100 ms. No MMIO / no tip REPLACE (app at MAX_APP_SIZE).
 */
#include "tk5/sensors.h"

int tk5_meas_cmd_ok(uint32_t start_stop)
{
    return start_stop <= (uint32_t)TK5_MEAS_CMD_CONTINUOUS;
}

int tk5_meas_soft_timer_cb_ok(uint32_t cb)
{
    return cb != 0u;
}

int tk5_meas_soft_timer_period_ok(uint32_t period_ms)
{
    return period_ms >= TK5_MEAS_TIMER_MIN_MS;
}

uint16_t tk5_meas_mask_apply(uint16_t mask, uint8_t mtype, int set_bit)
{
    uint16_t bit = tk5_meas_type_to_mask(mtype);

    if (bit == 0u)
        return mask;
    if (set_bit)
        return (uint16_t)(mask | bit);
    return (uint16_t)(mask & (uint16_t)~bit);
}
