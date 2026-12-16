/* Sleep evt jump table — FUN_01e04fb2 / table @ 0x1e04fc8 (NON_MATCHING).
 * Host Gate B: parity/ycbt_sleep_evt.*
 * Poison FSM handlers stay MATCHING InsnWindow bytes — do not ForceDecomp.
 *
 * Cite-only deepening (2026-12-14):
 * - TK5_STAGE_END=6 matches sleep_fsm_poison_fw.h / Local soft cross-cite.
 * - Form tags F1–F4 (sleep_form_fw.h) vs Nap wire 0xF5 8B seg — evt JT stages
 *   LIGHT/DEEP/REM/WAKE/END; wear-abandon +0xed gates sleep (wear_fw.h).
 * - GDL 0x0208 streams ASCII FSM lines from USERLOG (getdevicelog_fw.h);
 *   overnight freshness still OPTIONAL/UNVERIFIED. Poison 0x1e22a78–0x1e23b2e:
 *   InsnWindow only — do not ForceDecomp.
 */
#ifndef TK5_YCBT_SLEEP_EVT_FW_H
#define TK5_YCBT_SLEEP_EVT_FW_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define TK5_SLEEP_EVT_COUNT 12

#define TK5_STAGE_LIGHT 2u
#define TK5_STAGE_DEEP  3u
#define TK5_STAGE_REM   4u
#define TK5_STAGE_WAKE  5u
#define TK5_STAGE_END   6u

typedef struct {
    uint8_t evt_id;
    uint8_t stage; /* 0 if N/A */
    uint32_t handler_va;
    const char *name;
} tk5_sleep_evt_t;

extern const tk5_sleep_evt_t TK5_SLEEP_EVT_TABLE[TK5_SLEEP_EVT_COUNT];

const tk5_sleep_evt_t *tk5_sleep_evt_lookup(uint8_t evt_id);
uint8_t tk5_sleep_evt_to_stage(uint8_t evt_id);
uint32_t tk5_sleep_evt_dispatch(void *ctx); /* NON_MATCHING stand-in for FUN_01e04fb2 */

#ifdef __cplusplus
}
#endif

#endif
