/* History stream bank ids — FUN_01e1095e (NON_MATCHING).
 * Host: parity/ycbt_stream_pump.*; openers in history_fw.*
 *
 * Cite-only deepening (2026-12-14):
 * - Shared pump after FUN_01e044b0(slot)→count→FUN_01e0f07c header (history_fw).
 * - BODY stream 0x18 ↔ body_history_fw 28B; SPO2 0x051A has NO pump case (EMPTY/FC).
 * - Never send history-delete 0x054x unless user opts in (frame_fw.h).
 */
#ifndef TK5_YCBT_STREAM_PUMP_FW_H
#define TK5_YCBT_STREAM_PUMP_FW_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define TK5_STREAM_SPORT 0x00u
#define TK5_STREAM_SLEEP 0x01u
#define TK5_STREAM_HEART 0x02u
#define TK5_STREAM_BLOOD 0x03u
#define TK5_STREAM_ALL   0x15u
#define TK5_STREAM_BODY  0x18u

uint16_t tk5_stream_record_bytes(uint8_t stream_id); /* 0 = variable/unknown */
const char *tk5_stream_name(uint8_t stream_id);

#ifdef __cplusplus
}
#endif

#endif
