/* YCBT HR monitor interval — FUN_01e111b0 (MATCHING 40 B).
 * Ftype 0x010C; payload [enable, minutes] → obj +0x10e/+0x11c; flag bit 0x20.
 * WAVE56 / RX-DISPATCH-MAP. Live measure remains 0x032F start/stop.
 * Gate B: parity/ycbt_hrmonitor.*
 *
 * Cite-only deepening (2026-12-14):
 * - 0x010C is periodic auto-HR interval only — NOT LIVE TX. LIVE HR/BP/SpO2
 *   start/stop is 0x032F → measure_fw.h soft-timer cbs (live_tx_fw.h CLOSED).
 * - SpO2 monitor 0x0126 is ACK-only on 1.20 (spo2monitor_fw.h); no proven
 *   YCBT ADV-interval opcode. Charge gate blocks measure start (fuel_fw.h).
 * - Suite A live 0x032F proved HR/BP/SpO2; auto-monitor Gate B host tests OK.
 */
#ifndef TK5_YCBT_HRMONITOR_FW_H
#define TK5_YCBT_HRMONITOR_FW_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define TK5_HRMON_FTYPE     0x010Cu
#define TK5_HRMON_FN_VA     0x01e111b0u
#define TK5_HRMON_FN_SIZE   40u
#define TK5_HRMON_FLAG_BIT  0x20u

uint32_t FUN_01e111b0(void); /* RX leaf */

void tk5_hrmon_payload(uint8_t enable, uint8_t minutes, uint8_t out[2]);
uint32_t tk5_hrmon_apply_flags(uint32_t flags38, uint8_t enable);

/* NON_MATCHING device-side readable draft of the FUN_01e111b0 leaf body
 * (cite-only deepening 2026-12-14; see hrmonitor_fw.c header comment). */
uint32_t tk5_hrmon_leaf_apply(uint8_t enable, uint8_t minutes);

#ifdef __cplusplus
}
#endif

#endif
