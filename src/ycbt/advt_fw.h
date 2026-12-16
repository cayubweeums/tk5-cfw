/* Soft-timer ADV restart — ADVT + CUS_ADVT (NON_MATCHING docs).
 * Arm: FUN_01e06f40 → 60s timers @ RAM 0x4290 / 0x398c.
 * Cbs: FUN_01e07c80 (ADVT, MATCHING 86) / FUN_01e07cd6 (CUS_ADVT, MATCHING 82).
 * Both post ROM btctrler via FUN_01e2c338 + FUN_01e06ea0 / FUN_01e00e9a.
 * No proven YCBT "always ADV" opcode — see q32s-out/CUS-ADVT-FINDINGS.md.
 *
 * Cite-only deepening (2026-12-14 LIVE RF / Gate C):
 * - ADV-DARK-FINDINGS.md: post-GATT quiet is JL stack + these 60s cbs + ROM,
 *   NOT GetDeviceLog 0x0208, NOT soft-poweroff (POWER_LOW-only), NOT a brick.
 * - Operator budget (GATE-C-PREP / ble-device-integration): wait/rescan ≥30–60s
 *   after disconnect; case near Frame only for low batt or ≥3 ADV misses after
 *   proper waits — charge/RF geometry, not USB rescue; no shake-to-wake.
 * - btctrler_fw.h: CUS posts op 1 toggle pair (1,1,0)/(1,1,1) + op 2 interval
 *   (2,3,0x640,…) — ROM bodies remain MATCHING (BTCTRLER-SWITCH-NOTE.md).
 * - CUS vs ADVT: one FUN_01e00e9a site (ADVT has two); both once-flag ~0x4240.
 * - Dual-pass OTA quiet + MAC+1 after E6 status 128 is intentional loader reboot
 *   (rcsp_ota_fw.h / FLASH-STATUS), not this soft-timer path failing.
 */
#ifndef TK5_YCBT_ADVT_FW_H
#define TK5_YCBT_ADVT_FW_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define TK5_ADVT_PERIOD_MS     60000u
#define TK5_ADVT_HANDLE_RAM    0x4290u
#define TK5_CUS_ADVT_HANDLE_RAM 0x398cu
/* FUN_01e2c338(2,3,interval,…) arg at CUS_ADVT 0x1e07d0c — units ROM. */
#define TK5_ADV_INTERVAL_RAW   0x640u
/* Host wait floor after GATT disconnect before assuming brick (ADV-DARK). */
#define TK5_ADV_RESCAN_FLOOR_S 30u
#define TK5_ADV_RESCAN_CEIL_S  60u
/* Case-prompt threshold: consecutive Frame ADV misses after proper waits. */
#define TK5_ADV_CASE_PROMPT_MISS 3u

uint32_t FUN_01e06f40(void);           /* arm ADVT + CUS_ADVT */
uint32_t FUN_01e07c80(void);           /* ADVT @60s cb */
uint32_t FUN_01e07cd6(void);           /* CUS_ADVT @60s cb */
/* Device-side NON_MATCHING draft of FUN_01e07cd6 (82 B MATCHING asm companion). */
uint32_t tk5_cus_advt_cb(void);
/* Device-side NON_MATCHING readable draft of FUN_01e06f40 (162 B MATCHING asm owner;
 * Gate A stock_size=162 AUTHORITATIVE, INCLUDE_ASM keep — do not flip units.json). */
void tk5_advt_arm(void);
/* Device-side NON_MATCHING draft of FUN_01e06ea0 (48B). */
void tk5_adv_post_pair(void);
/* Device-side NON_MATCHING draft of FUN_01e00e9a (80B). */
uint32_t tk5_adv_mode_set(uint32_t mode);
/* Device-side NON_MATCHING draft of FUN_01e0387a (Gate A stock_size=12 AUTHORITATIVE) —
 * deepen of prior declare-only cited by tk5_adv_call_03886. Zero-call: return b[0x3AB0+477].
 * INCLUDE_ASM keep; do not flip units.json kind. */
uint32_t tk5_adv_call_0387a(void);
/* Device-side NON_MATCHING draft of FUN_01e03886 (Gate A stock_size=158 AUTHORITATIVE) —
 * deepen of prior declare-only; fmt lit + varargs (saved {r3-r1} at entry). Soft models
 * Gate-A-visible format/mode/len/retry; helpers declare-only except 0387a deepened.
 * INCLUDE_ASM keep. */
void tk5_adv_call_03886(uint32_t lit, ...);
/* Device-side NON_MATCHING draft of FUN_01e05870 (Gate A stock_size=18 AUTHORITATIVE) —
 * r0=lit 0x1E364A0 → bf f3 call tk5_adv_call_03886; [obj+368]=5; restore.
 * r4 live obj at entry. INCLUDE_ASM keep; do not flip units.json kind. */
void tk5_adv_slot368_set5_05870(uint32_t *obj);
/* Device-side NON_MATCHING draft of FUN_01e05e86 (Gate A stock_size=24 AUTHORITATIVE) —
 * null-check obj; fill [0..3] with ±0x80000000 / 0x7FFFFFFF pairs; [4]=10. Zero-call.
 * INCLUDE_ASM keep; do not flip units.json kind. */
void tk5_adv_fill_bounds10_05e86(uint32_t *obj);
uint32_t FUN_01e2c338(uint32_t a, uint32_t b, uint32_t c, ...); /* ROM btctrler */
void FUN_01e06ea0(void);
uint32_t FUN_01e00e9a(uint32_t v);

#ifdef __cplusplus
}
#endif

#endif
