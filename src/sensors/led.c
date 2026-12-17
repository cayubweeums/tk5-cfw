/* Host-safe LED event naming (Slice 3.2).
 *
 * Soft draft: src/ycbt/led_fw.c. No MMIO / no tip REPLACE — flash full.
 */
#include "tk5/sensors.h"

const char *tk5_led_evt_name(uint8_t id)
{
    switch (id) {
    case TK5_LED_EVT_CHARGE_A:
        return "charge_A";
    case TK5_LED_EVT_CHARGE_B:
        return "charge_B";
    case TK5_LED_EVT_CHARG_FULL:
        return "charg_full";
    default:
        return 0;
    }
}
