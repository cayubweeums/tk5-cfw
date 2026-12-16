/* YCBT GetDeviceLog 0x0208 — stock path (NON_MATCHING documentation).
 *
 * Entry thunk: FUN_01e113f0 @ 0x1E113F0 size=8  →  call FUN_01e102f4
 * Body:        FUN_01e102f4 @ 0x1E102F4 size=398 (MATCHING asm)
 * Host constants / rotate math: parity/ycbt_userlog.h
 *
 * AllFns size=8 for the thunk is correct (not truncated). Real work is the body.
 *
 * Cite-only deepening (2026-12-14, soft):
 * - 0x0208 is USERLOG-only: FatFS reader of 64 B journal records
 *   (userlog_fw.h TK5_USERLOG_RECORD_BYTES). No ADV stop, no soft-poweroff,
 *   no btctrler poke — see q32s-out/ADV-DARK-FINDINGS.md ruled-out table.
 * - ADV quiet after a heavy 0x0208 dump is NOT this opcode: re-ADV ownership
 *   is the JL stack + CUS_ADVT/ADVT 60 s soft-timers (src/ycbt/advt_fw.h;
 *   q32s-out/CUS-ADVT-FINDINGS.md). Host budget: wait/rescan 30–60 s after
 *   disconnect; case prompt only on ≥3 ADV misses after proper waits
 *   (GATE-C-PREP.md; ble-device-integration RF notes).
 * - Overnight long-haul capture remains OPTIONAL and freshness-unverified:
 *   journal contents were last read live in Suite A (2026-12-14); do not cite
 *   overnight data as fresh without a re-read. No flash/OTA/AE00 implied here.
 */
#ifndef TK5_YCBT_GETDEVICELOG_FW_H
#define TK5_YCBT_GETDEVICELOG_FW_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Opcode family: type_hi=2, lo=8 → FUN_01e113f0. */
uint32_t FUN_01e113f0(void); /* 8B thunk → FUN_01e102f4 */
uint32_t FUN_01e102f4(void); /* USERLOG multi-chunk reader */

/* Session RAM offsets (wave41 ForceDecomp; cite-only — soft docs, no codegen). */
#define TK5_GDL_CHUNK_IDX_RAM 0x437au /* uRam0000437a: chunk index */
#define TK5_GDL_TOTAL_CH_RAM  0x4378u /* uRam00004378: total chunks (from uRam00002b28 on first call) */
#define TK5_GDL_ACTIVE_RAM    0x4376u /* uRam00004376: active flag */
/* first call: opcode hdr {2,8} + 2B status via FUN_01e0f07c
 * mid: pack records via FUN_01e10298 + FatFS seek FUN_01e343fe/c0
 * last: 0xFF-prefixed tail, then clear counters */

/* Host-readable phase classifier (NON_MATCHING). */
int tk5_getdevicelog_phase(unsigned chunk_idx, unsigned total_chunks);

#ifdef __cplusplus
}
#endif

#endif
