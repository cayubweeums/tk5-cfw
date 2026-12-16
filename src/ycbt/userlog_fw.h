/* USERLOG journal — writer FUN_01e041a0 / reader FUN_01e102f4 (NON_MATCHING).
 * Gate B: parity/ycbt_userlog.*; GetDeviceLog 0x0208 uses reader VA.
 *
 * Cite-only deepening (2026-12-14, soft): docs/macros only. No flash, no OTA,
 * no AE00, no COVERAGE.json edits. Measure +0x104/+0x4504 closed and untouched;
 * ForceDecomp sleep poison 0x1e22a78-0x1e23b2e not reopened here.
 * - Reader chain (cite getdevicelog_fw.h, not edited in this turn): opcode
 *   0x0208 entry thunk FUN_01e113f0 @ 0x1E113F0 size=8 -> body FUN_01e102f4
 *   @ 0x1E102F4 size=398 (MATCHING asm). Writer side is FUN_01e041a0; the two
 *   are distinct VAs (TK5_USERLOG_WRITER_VA / TK5_USERLOG_READER_VA) — do not
 *   conflate them when citing.
 * - 0x0208 is USERLOG-only: FatFS reader of 64 B records
 *   (TK5_USERLOG_RECORD_BYTES; seek off = index << 6, FUN_01e343fe/c0). NOT an
 *   ADV go-dark opcode — no soft-poweroff, no ADV stop, no btctrler poke
 *   (q32s-out/ADV-DARK-FINDINGS.md ruled-out table;
 *   q32s-out/local-getdevicelog-cite-deepen-20261214.md).
 * - ADV quiet after a heavy 0x0208 dump is owned by JL stack + CUS_ADVT/ADVT
 *   60 s soft-timers (src/ycbt/advt_fw.h; q32s-out/CUS-ADVT-FINDINGS.md);
 *   host budget wait/rescan 30-60 s, case prompt only on >=3 ADV misses after
 *   proper waits (GATE-C-PREP.md).
 * - Journal geometry cites: parity/ycbt_userlog.h/.c (host Gate B),
 *   local-wave60-userlog.txt; PROMOTE row 15 unchanged.
 */
#ifndef TK5_YCBT_USERLOG_FW_H
#define TK5_YCBT_USERLOG_FW_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define TK5_USERLOG_RECORD_BYTES 64u
#define TK5_USERLOG_ROTATE_AT    0x80u
#define TK5_USERLOG_ROTATE_TO    0x40u
#define TK5_USERLOG_PAYLOAD_MAX  0x3fu
#define TK5_USERLOG_MAGIC        0x12345678u
#define TK5_USERLOG_WRITER_VA    0x01e041a0u /* journal append side */
#define TK5_USERLOG_READER_VA    0x01e102f4u /* GetDeviceLog 0x0208 reader body; thunk FUN_01e113f0 */

uint32_t tk5_userlog_seek_off(uint32_t index);
int tk5_userlog_needs_rotate(uint32_t count);
uint32_t tk5_userlog_after_rotate(void);
int tk5_userlog_payload_ok(uint32_t formatted_len);
int tk5_userlog_magic_ok(uint32_t magic);
/* Device-side NON_MATCHING draft of FUN_01e040ae (Gate A 12) — return b[0x3CB0+144]. Fully inline. */
int tk5_userlog_magic_gate(void);
/* Device-side NON_MATCHING draft of FUN_01e0a3a6 (Gate A 48) — magic/count probe leaf.
 * call1 deepened tk5_userlog_magic_gate @VA 0x1E040AE; call2 absorbed tk5_fatfs_locked_xfer @VA 0x1E04446;
 * call3 absorbed tk5_userlog_recovery @VA 0x1E046CA (sibling below). Handle slot 0x2B24
 * per WAVE62. INCLUDE_ASM keep; units.json kind not flipped. */
void tk5_userlog_magic_probe(void);

/* Device-side NON_MATCHING draft of FUN_01e046ca (Gate A 44). */
int tk5_userlog_recovery_probe(void);
void tk5_userlog_recovery_use_handle(uint32_t handle);
void tk5_userlog_recovery_commit(void);
void tk5_userlog_recovery(void);

/* Device-side NON_MATCHING draft of FUN_01e343ac (Gate A 20 AUTHORITATIVE @0x1E343AC) —
 * return v - [0x3CB0+264] + [0x3CB0+260]. Fully inline. INCLUDE_ASM keep. */
uint32_t tk5_userlog_call_343ac(uint32_t v);

/* Device-side NON_MATCHING draft of FUN_01e04106 (Gate A 84 AUTHORITATIVE @0x1E04106) —
 * USERLOG journal init when count==0. Deepened from declare-only tk5_userlog_call_04106;
 * seek helper REUSE tk5_userlog_fatfs_seek_343fe @0x1E343FE. INCLUDE_ASM keep. */
int tk5_userlog_call_04106(uint32_t handle);

/* Device-side NON_MATCHING draft of FUN_01e041a0 (Gate A 282 AUTHORITATIVE @0x1E041A0) —
 * USERLOG journal append. Deepened from declare-only; helpers outside Gate A declare-only.
 * INCLUDE_ASM keep; units.json kind not flipped. */
uint32_t tk5_userlog_call_041a0(const char *msg);

/* Device-side NON_MATCHING draft of FUN_01e047fc (Gate A 18) — log lit then *flag_obj=1.
 * Helper → VA 0x1E041A0 deepened as tk5_userlog_call_041a0. INCLUDE_ASM keep. */
void tk5_userlog_flag_set_047fc(uint8_t *flag_obj);

/* Device-side NON_MATCHING draft of FUN_01e0464a (Gate A 32) — magic-gate then
 * memset buf @0x2EE8 (20) + locked_op(33, buf, 20). INCLUDE_ASM keep. */
void tk5_userlog_buf_fill_0464a(void);

/* Device-side NON_MATCHING draft of FUN_01e34f22 (Gate A 30 AUTHORITATIVE @0x1E34F22) —
 * byte-put into *cursor at [obj]; lim==0 always stores, else store iff cursor < lim.
 * Zero-call fully inline; {pc,r4} epilogue. INCLUDE_ASM keep. */
uint32_t tk5_userlog_buf_put_34f22(void *obj, uint32_t lim, uint32_t byte);

/* Device-side NON_MATCHING draft of FUN_01e3402e (Gate A 82 AUTHORITATIVE @0x1E3402E) —
 * align obj / obj+36 to 4B, wire circular list heads, store len @+24. Zero-call.
 * INCLUDE_ASM keep. */
void tk5_userlog_obj_arena_init_402e(void *obj, uint32_t len);

#ifdef __cplusplus
}
#endif

#endif
