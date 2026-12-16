/* BODY history 0x0533 — NON_MATCHING documentation.
 * MATCHING opener: asm/FUN_01e10f80.s (ForceDecomp size 110; AllFns 18 is truncation).
 * Shared table: history_fw.h / parity/ycbt_history_dispatch.c
 * Live Gate C Suite A 2026-12-14: 1904 B OK (~68×28); SPO2 0x051A EMPTY/FC.
 *
 * Cite-only deepening (2026-12-14):
 * - Opener decl lives in history_fw.h (`void FUN_01e10f80(void);` BODY row,
 *   slot 8, count*0x1c, stream id 0x18, cursor pair +0x684/+0x688 —
 *   q32s-out/HISTORY-HANDLERS-MAP.md "Pull opcodes" + "Stream pump" tables).
 * - Orbit layout source: ha-ycbt-ring ycbt_protocol.py decode_history("BODY")
 *   (Decoders.kt BODY, 28-byte stride, ts u32 LE@0, hrv u8@6, stress u8@8;
 *   valid_hrv = 1..250). Offsets below mirror it 1:1.
 * - SPO2 history 0x051A: stock stream pump has no SPO2 case; TK5 1.20 answers
 *   EMPTY/`0xFC` (HISTORY-HANDLERS-MAP.md "SPO2 history" provisional section).
 *   SpO2 still reachable via live 0x0602 and ALL @9 — do not add an SPO2 case
 *   to this leaf or invent a 0x051A stream.
 * - Soft-only: read-only pulls, deletes are 0x054x (never send unless user
 *   opts in); no flash/OTA/AE00 surface here (frame_fw.h / gatt_fw.h).
 */
#ifndef TK5_YCBT_BODY_HISTORY_FW_H
#define TK5_YCBT_BODY_HISTORY_FW_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define TK5_BODY_FTYPE        0x0533u
#define TK5_BODY_STREAM_ID    0x18u
#define TK5_BODY_FATFS_SLOT   8u
#define TK5_BODY_RECORD_BYTES 28u

/* Orbit / ha-ycbt-ring Decoders.kt BODY layout (28B): */
#define TK5_BODY_OFF_TS       0  /* u32 LE ring epoch */
#define TK5_BODY_OFF_HRV      6  /* u8 */
#define TK5_BODY_OFF_STRESS   8  /* u8 */

void FUN_01e10f80(void); /* opener; residual lo==0x33 (not even-lo TBH) */

int tk5_body_record_count(unsigned bytes); /* bytes / 28; -1 if not multiple */

#ifdef __cplusplus
}
#endif

#endif
