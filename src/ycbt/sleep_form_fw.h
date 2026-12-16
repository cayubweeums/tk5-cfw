/* On-disk SLEEP form tags — stock FUN_01e04db2 / FUN_01e06280 (NON_MATCHING).
 * Host Gate B: parity/ycbt_sleep_form.*
 * MATCHING bodies stay in asm/ when present; poison FSM cluster is InsnWindow.
 *
 * Cite-only deepening (2026-12-14):
 * - Form tags F1–F4 only on 12B records; Nap `0xF5` is an 8B session segment
 *   (FUN_01e054f2 @ +0x314/+0x31c) — `tk5_form_tag_to_stage(0xF5)=0`.
 * - Wear-abandon +0xed gates sleep FSM (wear_fw.h); GDL 0x0208 streams ASCII
 *   FSM lines (getdevicelog_fw.h) — overnight freshness still UNVERIFIED.
 * - Poison cluster 0x1e22a78–0x1e23b2e: InsnWindow only (sleep_fsm_poison_fw.h);
 *   do not ForceDecomp.
 */
#ifndef TK5_YCBT_SLEEP_FORM_FW_H
#define TK5_YCBT_SLEEP_FORM_FW_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define TK5_SLEEP_FORM_MAGIC 0x55AA1234u
#define TK5_SLEEP_FORM_SIZE  12u
#define TK5_SLEEP_FORM_MAX   0x155u

/* Low nibble / tag byte on 12B form records (ASCII FSM labels). */
#define TK5_FORM_TAG_DEEP  0xF1u
#define TK5_FORM_TAG_LIGHT 0xF2u
#define TK5_FORM_TAG_REM   0xF3u
#define TK5_FORM_TAG_AWAKE 0xF4u
/* Nap is NOT a 12B form tag — FUN_01e054f2 writes wire stage into 8B segments. */
#define TK5_WIRE_STAGE_NAP 0xF5u

/* Live stage enums used with GetDeviceLog / wear path (host maps). */
#define TK5_STAGE_LIGHT 2u
#define TK5_STAGE_DEEP  3u
#define TK5_STAGE_REM   4u
#define TK5_STAGE_WAKE  5u

/* Sleep session object (r9/base): Nap segment bank (WAVE1 / SLEEP-SESSION). */
#define TK5_SLEEP_SEG_BASE_OFF  0x314u /* ptr to 8B records */
#define TK5_SLEEP_SEG_COUNT_OFF 0x31cu
#define TK5_SLEEP_SEG_REC       8u

uint8_t tk5_form_tag_to_stage(uint8_t tag); /* 0 if unknown; F5 → 0 (not form) */

/* Form helpers (wave52) — MATCHING leaves stay in asm/ */
uint32_t FUN_01e04396(uint8_t *p3); /* pack 3 B → u24 dure */
uint32_t FUN_01e0437e(uint32_t *p); /* load u32 */
void FUN_01e043a6(uint8_t *dst, uint32_t v24); /* store u24 LE */
void FUN_01e043b2(uint32_t *dst, uint32_t v); /* store u32 LE */
void FUN_01e04336(void); /* write magic 0x55aa1234 → uRam00003a10 */
uint32_t FUN_01e04db2(uint32_t now); /* scan SLEEP forms → FUN_01e04fb2; body=INCLUDE_ASM; readable NON_MATCHING: sleep_form_scan_fw.c */
uint32_t FUN_01e054c6(void); /* Nap sleep time log */
uint32_t FUN_01e054f2(void); /* Nap segment append — writes 0xF5 */

#ifdef __cplusplus
}
#endif

#endif
