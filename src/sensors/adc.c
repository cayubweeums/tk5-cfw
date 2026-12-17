/* Host-safe SAR ADC / VBAT pure math (Slice 3.2).
 *
 * Lifted from soft drafts in src/ycbt/adc_fw.c (FUN_01e0049e / FUN_01e00438 /
 * FUN_01e002da cal math). No MMIO, no tip REPLACE — flash partition is full
 * (app == MAX_APP_SIZE 293600). Device leaves stay INCLUDE_ASM until headroom.
 */
#include "tk5/sensors.h"

uint16_t tk5_adc_vbat_from_raw(uint32_t raw_ratio)
{
    return (uint16_t)(((raw_ratio << 2) / 10u) & 0xffffu);
}

uint32_t tk5_adc_ratio(uint32_t sample, uint32_t ref, int cal_nibble, int cal_neg)
{
    int cal = cal_nibble * 3;
    uint32_t term;

    if (cal_neg)
        cal = -cal;
    term = (uint32_t)(cal + 0x321) * sample;
    if (ref == 0)
        return 0;
    return term / ref;
}

uint32_t tk5_adc_mean16(const uint16_t *samples)
{
    uint32_t sum = 0;
    uint32_t n = 0;
    uint32_t i;

    if (samples == NULL)
        return 1u;

    for (i = 0; i < 16u; i++) {
        uint16_t v = samples[i];
        if (v != 0u) {
            sum += v;
            n += 1u;
        }
    }
    if (sum == 0u)
        return 1u;
    return (sum / n) & 0xffffu;
}
