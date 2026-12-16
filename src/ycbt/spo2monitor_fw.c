/* NON_MATCHING — SpO2 monitor host helpers. Residual leaf MATCHING 38 B.
 *
 * Cite-only deepening (2026-12-14):
 * - 0x0126 ACK-only on 1.20; LIVE SpO2 via soft-timer (spo2monitor_fw.h).
 * - Flash vehicle = packer-valid CDN UFW (BOOT-PATH.md), not smoke ELF.
 */
#include "spo2monitor_fw.h"

void tk5_spo2mon_payload(uint8_t enable, uint8_t minutes, uint8_t out[2])
{
    out[0] = enable ? 1u : 0u;
    out[1] = minutes;
}

int tk5_spo2mon_period_stored(void)
{
    return 0; /* WAVE57: ACK-only on stock 1.20 */
}
