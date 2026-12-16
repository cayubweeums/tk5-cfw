/* YCBT RX demux — stock FUN_01e10ab8 family (NON_MATCHING documentation).
 * MATCHING entry: asm/FUN_01e10ab8.s size=192 — ends at type_hi TBH @ 0x1E10B78.
 * Do NOT ForceDecomp a 266/3912 "whole demux" window: wave88 poisoned into sleep FSM.
 * Callees are separate MATCHING units (deviceInfo, GetDeviceLog, measure, history…).
 *
 * Cite-only deepening (2026-12-14):
 * - CRC gate FUN_01e092f0 before TBH (crc16_fw.h); frame layout frame_fw.h.
 * - hi3/0x032F → measure_fw LIVE start/stop; hi1/0x0100 → settime; hi2/0x0208
 *   → getdevicelog (USERLOG-only ≠ ADV). Do not merge poison 266/3912 window.
 * - BE94 ATT carries these frames; AE00/RCSP is a separate plane (gatt_fw.h).
 */
#ifndef TK5_YCBT_RX_DISPATCH_H
#define TK5_YCBT_RX_DISPATCH_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define TK5_YCBT_RX_ENTRY_VA   0x01e10ab8u
#define TK5_YCBT_RX_ENTRY_SIZE 192u
#define TK5_YCBT_TYPE_HI_TBH   0x01e10b78u
#define TK5_YCBT_HI01_LO_TBH   0x01e10ba4u
#define TK5_YCBT_HI2_LO_TBH    0x01e10ca8u
#define TK5_YCBT_HI5_LO_TBH    0x01e10f64u

/* Stock entry: length check + CRC16 (FUN_01e092f0) + type_hi TBH demux. */
void FUN_01e10ab8(uint8_t *frame, int len);

/* type_hi TBH @ 0x1e10b78:
 *   hi0/1/4 → control/setTime (lo table @ 0x1e10ba4; 0x0100 → FUN_01e10bc2)
 *   hi2     → deviceInfo family (0x0200 → FUN_01e10cea, 0x0208 → FUN_01e113f0)
 *   hi3     → measure (0x032F → FUN_01e0e7c2)
 *   hi5     → history openers (SLEEP 0x0504 → FUN_01e1179c, …)
 *   hi6–11  → unsupported / FC
 */

uint32_t FUN_01e10cea(void); /* deviceInfo 0x0200; payload via r9; needs GC magic */
uint32_t FUN_01e113f0(void); /* GetDeviceLog 0x0208 thunk → FUN_01e102f4 */
uint32_t FUN_01e0e7c2(uint32_t mtype, uint32_t start_stop); /* 0x032F */
uint32_t FUN_01e10bc2(void); /* setTime 0x0100; day-jump ≥0xe10 → FUN_01e09220 */
void FUN_01e1179c(void); /* SLEEP history 0x0504 */
void FUN_01e11732(void); /* SPORT history 0x0502 */

const char *tk5_ycbt_type_hi_role(unsigned hi);

/* Host-readable ftype → role string; NULL if unknown. */
const char *tk5_ycbt_ftype_role(uint16_t ftype);

#ifdef __cplusplus
}
#endif

#endif
