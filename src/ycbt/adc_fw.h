/* ADC ratio — FUN_01e0049e / FUN_01e07638 (NON_MATCHING).
 * Gate B: parity/ycbt_adc.*; feeds fuel_fw battery path.
 *
 * Cite-only deepening (2026-12-14):
 * - VBAT ratio VA TK5_ADC_VBAT_VA (0x01e07638) feeds fuel_fw FUN_01e075ea
 *   → LIVE batt % at uRam00000b11 (frame-fuel-cite-deepen-20261214.md).
 * - Charge-gate ≠ soft-poweroff (power_events_fw.h POWER_LOW-only).
 * - No BLE opcode on this leaf; host Gate B only.
 */
#ifndef TK5_YCBT_ADC_FW_H
#define TK5_YCBT_ADC_FW_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define TK5_ADC_FN_VA   0x01e0049eu
#define TK5_ADC_VBAT_VA 0x01e07638u

uint16_t tk5_adc_vbat_from_raw(uint32_t raw_ratio);
uint32_t tk5_adc_ratio(uint32_t sample, uint32_t ref, int cal_nibble, int cal_neg);
/* Device-side draft (NON_MATCHING) for FUN_01e0049e @0x1E0049E; see adc_fw.c. */
uint32_t tk5_adc_read_sample(uint32_t sample);
/* Device-side draft (NON_MATCHING) for FUN_01e00438 @0x1E00438 Gate A 42. */
uint32_t tk5_adc_mean16(const uint16_t *samples);
/* Device-side draft (NON_MATCHING) for FUN_01e002da @0x1E002DA Gate A 42. */
uint16_t tk5_adc_cal_h_at_0x81e(void);
uint32_t tk5_adc_ratio_leaf(uint32_t ref, uint32_t sample);
/* Device-side draft (NON_MATCHING) for FUN_01e00462 @0x1E00462 Gate A 60. */
uint32_t tk5_adc_opcode_table_scan_00462(uint32_t code);

#ifdef __cplusplus
}
#endif

#endif
