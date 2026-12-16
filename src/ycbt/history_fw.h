/* YCBT history hi=5 openers — NON_MATCHING documentation.
 * MATCHING bodies remain asm/FUN_01e117*.s / FUN_01e10f80.s.
 * Host: parity/ycbt_history_dispatch.c + maps table in tk5-app-bin-maps.
 *
 * Cite-only deepening (2026-12-14):
 * - Orbit day total = max(SPORT bucket sum, ALL STEPS_DAY_TOTAL); RAM 0x2764
 *   (local-history-cite-deepen-20261214.md) — not last ALL sample alone.
 * - SLEEP opener ≠ Nap F5 8B (sleep_form); BODY layout → body_history_fw.
 * - Never send history-delete 0x054x unless user opts in.
 */
#ifndef TK5_YCBT_HISTORY_FW_H
#define TK5_YCBT_HISTORY_FW_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void FUN_01e11732(void); /* SPORT 0x0502 — FatFS slot 4, 14B buckets; writer FUN_01e08efa (SPORT-FINDINGS.md) */
void FUN_01e1179c(void); /* SLEEP 0x0504 — stream id 1; Nap records are sleep_form_fw's 8B 0xF5 segs, NOT this opener's stream (sleep_form_fw.h) */
void FUN_01e1182a(void); /* HEART 0x0506 — slot 1, *6 */
void FUN_01e11884(void); /* BLOOD 0x0508 — slot 2, *8 */
void FUN_01e118d6(void); /* ALL   0x0509 — slot 3, *0x14 day rows; STEPS_DAY_TOTAL u16@4 (HISTORY-HANDLERS-MAP.md) */
void FUN_01e10f80(void); /* BODY  0x0533 — slot 8, *0x1c (not even-lo TBH); full layout in body_history_fw.h; Suite A live 1904 B OK (~68×28) */

/* Shared: FUN_01e044b0(slot) → count → FUN_01e0f07c header → FUN_01e1095e(id).
 * Orbit max-bucket lesson (SPORT-FINDINGS.md): day total = max(SPORT bucket sum,
 * ALL STEPS_DAY_TOTAL); live day-total RAM is 0x2764, not "last ALL sample" alone. */

/* Record sizes / field offs (host ycbt_protocol + HISTORY-HANDLERS-MAP). */
#define TK5_HIST_SPORT_REC  14u /* 0xe buckets; STEPS u16@8 */
#define TK5_HIST_SPORT_STEPS 8u
#define TK5_HIST_HEART_REC  6u
#define TK5_HIST_BLOOD_REC  8u
#define TK5_HIST_BLOOD_SYS  5u
#define TK5_HIST_BLOOD_DIA  6u
#define TK5_HIST_BLOOD_HR   7u
#define TK5_HIST_ALL_REC    0x14u /* ts@0 steps@4 hr@6 sys@7 dia@8 spo2@9 */
#define TK5_HIST_ALL_STEPS  4u /* STEPS_DAY_TOTAL u16 — Orbit: max(SPORT sum, this) */
#define TK5_HIST_ALL_HR     6u
#define TK5_HIST_ALL_SYS    7u
#define TK5_HIST_ALL_DIA    8u
#define TK5_HIST_ALL_SPO2   9u
#define TK5_HIST_BODY_REC   0x1cu

const char *tk5_history_name(uint16_t ftype);
int tk5_history_stream_id(uint16_t ftype); /* -1 if unknown */

/* FUN_01e1155e (hi=5 lo=0x1f, 5-byte config; Gate A stock_size=42 @0x1E1155E).
 * NON_MATCHING readable draft in history_fw.c — cite-only, not wired into any gate;
 * tail-goto target outside Gate A = declare-only. units.json kind stays asm. */
void tk5_history_hi5_config_apply(const uint8_t *payload);

/* FUN_01e11588 (history bit13 flag + epilogue; Gate A stock_size=48 @0x1E11588).
 * NON_MATCHING readable draft in history_fw.c — cite-only, not wired into any gate.
 * Both call helpers (VA 0x1E0F07C, VA 0x1E0E27E) and the tail-goto target
 * (VA 0x1E10B3A) lie outside Gate A = declare-only, no units rows.
 * Next-insn PC-relative AUTHORITATIVE: next = call_site+4 (NOT naive base+rel).
 * units.json kind stays asm; INCLUDE_ASM keep. */
void tk5_history_flag13_then_epilogue(volatile uint8_t *src_r9, volatile uint8_t *dst_r10);

/* FUN_01e1146e (history stage-nibble mirror; Gate A stock_size=50 @0x1E1146E).
 * NON_MATCHING readable draft in history_fw.c — cite-only, not wired into any gate.
 * Call helper VA 0x1E0F07C REUSED from the 11588 sibling (tk5_hist_flag13_call_a);
 * the +0x142 success-branch target and tail-goto VA 0x1E10B38 lie outside Gate A
 * = declare-only (≠ 11588's tail-goto @0x1E10B3A). Next-insn PC-relative AUTHORITATIVE:
 * next = call_site+4 (NOT naive base+rel or call_site+2). units.json kind stays asm;
 * INCLUDE_ASM keep. */
uint32_t tk5_history_stage_nibble_mirror(volatile uint8_t *src_r9, volatile uint8_t *dst_r10);

/* Device-side NON_MATCHING draft of FUN_01e101b8 (Gate A 42). */
uint32_t tk5_hist_epilogue_prep(void);
void     tk5_hist_epilogue_pair_a(uint32_t a, uint32_t b);
void     tk5_hist_epilogue_pair_b(uint32_t a, uint32_t b);
void     tk5_hist_stream_epilogue(volatile uint16_t *half_r4,
                                  uint32_t arg_r5, uint32_t arg_r6,
                                  volatile uint32_t *base_r9,
                                  uint32_t add_r10);

/* FUN_01e01ef2 (halfword vs byte-feed cmp; Gate A stock_size=30 @0x1E01EF2).
 * NON_MATCHING readable draft in history_fw.c — cite-only, not wired into any gate.
 * Helper VA 0x1E01E62 (bare call +0xa next-insn AUTHORITATIVE: 0x1E01EF2+0xa+2−156)
 * lies outside Gate A = declare-only local extern (power home owns deepened body).
 * units.json kind stays asm; INCLUDE_ASM keep. */
int32_t tk5_hist_half_cmp_01ef2(uint16_t *obj);

/* FUN_01e113b6 (GP magic 'G'/'P' + 32B stack-buf ROM prep; Gate A stock_size=58 @0x1E113B6).
 * NON_MATCHING readable draft in history_fw.c — cite-only, not wired into any gate.
 * Three ROM `97 f3` tags 2f5b3a/2f5b42/2f5b46 → VAs 0x20F5B3A/0x20F5B42/0x20F5B46
 * (0x1E00000+tag; separate declare-only). Ok/fail bare gotos → 0x1E11936 / 0x1E11462
 * outside Gate A. units.json kind stays asm; INCLUDE_ASM keep. */
uint32_t tk5_history_gp_magic_buf(volatile uint8_t *src_r9);

/* FUN_01e1024c (4-byte LE pack from obj; Gate A stock_size=24 @0x1E1024C).
 * NON_MATCHING readable draft in history_fw.c — cite-only, not wired into any gate.
 * Zero-call fully-inline; rts @+0x16. Byte order: b0 | b1<<8 | b2<<16 | b3<<24.
 * units.json kind stays asm; INCLUDE_ASM keep. */
uint32_t tk5_history_be_pack_1024c(const uint8_t *obj);

/* FUN_01e153a0 (reverse-index byte copy; Gate A stock_size=22 @0x1E153A0).
 * NON_MATCHING readable draft in history_fw.c — cite-only, not wired into any gate.
 * Zero-call fully-inline; rts @+0x14. if (r2<1) early rts; else descend dst[n-1..0]
 * from sequential *src++. units.json kind stays asm; INCLUDE_ASM keep. */
void tk5_history_rev_copy_153a0(uint8_t *src, uint8_t *dst, uint32_t n);

#ifdef __cplusplus
}
#endif

#endif
