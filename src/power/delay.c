/* Freestanding delay coarse/fine helpers — stock FUN_01e095d6 math only.
 *
 * Device MMIO spin / OS delay stay in asm (fn_01e095d6) until a later REPLACE.
 */
#include "tk5/power.h"

uint32_t tk5_power_delay_deadline(uint32_t ticks, uint32_t param)
{
    return (ticks / TK5_POWER_DELAY_TICKS_PER_SEC) * param;
}

uint32_t tk5_power_delay_coarse_units(uint32_t param_ms)
{
    return ((param_ms / 1000u) + 9u) / 10u;
}

int tk5_power_delay_use_os(uint32_t param_ms)
{
    return (param_ms > TK5_POWER_DELAY_FINE_MAX) ? 1 : 0;
}

/* Host-safe core of FUN_01e07954 min/max track (no MMIO / no arm helper). */
uint8_t tk5_power_minmax_track_step(uint8_t sample, uint8_t stored,
                                    uint32_t mode_ge)
{
    if (mode_ge == 0u) {
        if (sample < stored) {
            return sample;
        }
    } else if (sample > stored) {
        return sample;
    }
    return stored;
}
