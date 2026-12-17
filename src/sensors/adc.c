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

/* Host form of soft tk5_adc_ratio_leaf — cal_h injected (stock h[0x800+30]). */
uint32_t tk5_adc_ratio_leaf(uint32_t ref, uint32_t sample, uint16_t cal_h)
{
    uint32_t nib = (uint32_t)(cal_h >> 4) & 15u;
    int32_t term3 = (int32_t)(nib * 3u);
    int32_t signed_term;

    if (((cal_h >> 4) & 16u) != 0u)
        signed_term = -term3;
    else
        signed_term = term3;
    signed_term += 0x321;
    if (ref == 0u)
        return 0u;
    return ((uint32_t)signed_term * sample) / ref;
}
