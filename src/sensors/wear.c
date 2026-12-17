/* Host-safe wear helpers (Slice 3.3).
 *
 * Soft: src/ycbt/wear_fw.c. Axis band already inline as tk5_wear_axis_in_band;
 * this TU owns abandon + charge-wear fail code checks. No tip REPLACE.
 */
#include "tk5/sensors.h"

int tk5_sleep_wear_abandoned(uint8_t abandon_flag)
{
    return abandon_flag == 1u;
}

int tk5_charge_wear_failed(uint32_t query_rc)
{
    return query_rc == TK5_CHARGE_WEAR_FAIL_CODE;
}
