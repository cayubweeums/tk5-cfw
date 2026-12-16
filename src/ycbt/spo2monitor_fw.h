/* SpO2 monitor — ftype 0x0126 via residual FUN_01e10e26 (WAVE57).
 * Host may send [1, minutes]; stock 1.20 is ACK-only (no proven period store).
 * Contrast HR monitor 0x010C which stores [enable, minutes].
 * setTimeZone 0x0144 also hits this residual → 0xFC on TK5 1.20.
 *
 * Cite-only deepening (2026-12-14):
 * - Live SpO2 samples use 0x032F mtype=2 → soft-timer LIVE (measure/live_tx),
 *   not this residual. tk5_spo2mon_period_stored() → 0 on 1.20/1.21.
 * - 0x0144 TZ → same residual → 0xFC (unsupported). Do not invent period RAM.
 * - Cross-cite hrmonitor_fw.h for the working interval path (0x010C).
 */
#ifndef TK5_YCBT_SPO2MONITOR_FW_H
#define TK5_YCBT_SPO2MONITOR_FW_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define TK5_SPO2MON_FTYPE   0x0126u
#define TK5_TZ_FTYPE        0x0144u /* unsupported → 0xFC */
#define TK5_RESIDUAL_FN_VA  0x01e10e26u

uint32_t FUN_01e10e26(void); /* hi=0/1 lo>0xe residual */

/* Host-side: Orbit-style enable + minutes (ACK-only on ring). */
void tk5_spo2mon_payload(uint8_t enable, uint8_t minutes, uint8_t out[2]);

int tk5_spo2mon_period_stored(void); /* 0 — not stored on 1.20 */

#ifdef __cplusplus
}
#endif

#endif
