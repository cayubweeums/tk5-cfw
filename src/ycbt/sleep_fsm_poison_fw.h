/* NON_MATCHING — poison gs_sleep_fsm cluster index (stock 1.20).
 * Do NOT ForceDecomp these VAs (Bad instruction / overlap). Gate A keeps
 * MATCHING asm / InsnWindow bytes for stitch. Readable behavior is owned by
 * sleep_form_fw / sleep_evt_fw / algo_fw / getdevicelog_fw.
 * Evidence: SLEEP-FSM-OWNERSHIP.md, local-wave61-fsm, SLEEP-DEBUG-PLAN.md.
 *
 * Cite-only deepening (2026-12-14):
 * - Cluster 0x1e22a78–0x1e23b2e stays InsnWindow/MATCHING — never ForceDecomp.
 * - Form F1–F4 + Nap F5 8B ≠ SLEEP history opener (sleep_form / history_fw).
 * - STAGE_END=6 matches sleep_evt_fw; GDL ASCII stages optional overnight.
 * Follow-on (2026-12-14, frame-c6-absorb / local-c6): all 31 .c companions under src/ycbt
 * now Cite-only; smoke ELF ≠ flash; packer-valid upgrade29/30 LIVE; custom_flash 100%
 * (q32s-out/frame-c6-absorb-20261214.md).
 */
#ifndef TK5_SLEEP_FSM_POISON_FW_H
#define TK5_SLEEP_FSM_POISON_FW_H

#include <stdint.h>

/* Cross-cites (soft docs — cite, do not redefine/reimplement):
 * - On-disk form tags: sleep_form_fw.h owns TK5_FORM_TAG_DEEP 0xF1 / LIGHT
 *   0xF2 / REM 0xF3 / AWAKE 0xF4 (12B records). Nap is NOT a form tag:
 *   TK5_WIRE_STAGE_NAP 0xF5 is an 8B wire segment appended at obj+0x314
 *   (TK5_SLEEP_SEG_BASE_OFF, FUN_01e054f2; evt 7 = FUN_01e054c6 per
 *   SLEEP-EVT-HANDLERS.md).
 * - GetDeviceLog ASCII stage strings ("LIGHT->DEEP" etc.): getdevicelog_fw.h
 *   (thunk FUN_01e113f0 → body FUN_01e102f4); "LIGHT->REM" string VA
 *   0x1e37c8f per WAVE61-FINDINGS.md. Mid-sleep GDL freshness: open item,
 *   SLEEP-ALGO-FINDINGS.md.
 * - Evt→stage JT (slots 4/8 = null handlers, not missing decomp):
 *   sleep_evt_fw.h/.c, table @0x1e04fc8. */

#define TK5_SLEEP_FSM_CLUSTER_LO 0x01e22a78u
#define TK5_SLEEP_FSM_CLUSTER_HI 0x01e23b2eu

#define TK5_SLEEP_VA_ASLEEP_ENTRY 0x01e22ad2u /* Active goto ASLEEP */
#define TK5_SLEEP_VA_START_LIGHT  0x01e23b2eu
#define TK5_SLEEP_VA_LIGHT_DEEP   0x01e23a4eu
#define TK5_SLEEP_VA_LIGHT_REM    0x01e23aa4u
#define TK5_SLEEP_VA_FSM_CORE     0x01e22a78u /* ~3076 B poison body */
#define TK5_SLEEP_VA_FSM_ALT      0x01e22bf0u

/* Live stage byte: b[*(base+0xec)+0xeb] — same value domain as sleep_form_fw.h
 * TK5_STAGE_* and wear_fw.h TK5_SLEEP_STAGE_OFF (+0xeb); see src/stubs/NAMED-RAM.md.
 * WAVE61-FINDINGS.md extends the observed map with END=6 (AWAKE->END @0x1e2325c). */
#define TK5_SLEEP_STAGE_LIGHT 2u
#define TK5_SLEEP_STAGE_DEEP  3u
#define TK5_SLEEP_STAGE_REM   4u
#define TK5_SLEEP_STAGE_WAKE  5u
#define TK5_SLEEP_STAGE_END   6u /* WAVE61-FINDINGS.md; cf. sleep_evt_fw.h TK5_STAGE_END */

#endif
