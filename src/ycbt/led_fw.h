/* Charge / indicator LEDs — NON_MATCHING documentation (waves 64–79).
 * Stock API: FUN_01e068dc(id, on) logs "app_led_set %d %d %x".
 * Charge PM: FUN_01e068dc(3|4, …) from battery %; charg_full = event id 5.
 * Low-level: FUN_01e05d8e(id, on) → PWM FUN_01e057ee / stop 0591a.
 * Hardware opcodes end at ROM cb pcRam00004af8 — not in app.bin.
 * No proven YCBT BLE opcode yet to drive these from the host.
 *
 * Cite-only deepening (2026-12-14):
 * - PWM start copies desc → RAM @0x4504 (LED desc, NOT measure +0x104 CLOSED).
 * - Terminal ROM cb @0x4af8 → FUN_01e02e62 passthrough (WAVE79; ROM-outside).
 * - Evt ids 3/4/5 shared with power_events; no BLE opcode for host LED drive.
 */
#ifndef TK5_YCBT_LED_FW_H
#define TK5_YCBT_LED_FW_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Event ids shared with power_events_fw (table @ 0x1e38818).
 * POWER-FINDINGS: PM loop calls FUN_01e068dc(3|4, …) from battery %;
 * charg_full string is evt id 5. Color (red/green) not proven from names alone. */
#define TK5_LED_EVT_CHARGE_A   3u /* ble_con / charge-path visual A */
#define TK5_LED_EVT_CHARGE_B   4u /* charge */
#define TK5_LED_EVT_CHARG_FULL 5u /* charg_full */

uint32_t FUN_01e068dc(uint32_t id, uint32_t on); /* app_led_set */
void FUN_01e05d8e(uint32_t id, uint32_t on);     /* LED drive */
uint32_t FUN_01e05d82(void);                     /* LED ready ← RAM 0x454f */
void FUN_01e057ee(void *desc); /* PWM start: copy 0x10 → @0x4504; opcodes via 02e62 */
void FUN_01e0591a(void);       /* PWM stop; state @0x4570 = 6 */

/* ROM PWM cb — cite-only deepening (WAVE79 CLOSED, q32s-out/WAVE79-FINDINGS.md;
 * evidence wave79-force.txt functions_created=10, all decomp_ok):
 *   FUN_01e02e62 Ghidra size=18 — body is just
 *     if (pcRam00004af8) (*pcRam00004af8)(opcode);
 *   No opcode table in app.bin: every ON/OFF "map opcode to hw" path is this passthrough.
 *   Opcode → path map (wave78 callers): WAVE79-FINDINGS.md §Opcode map
 *     (0xa/b mode1, 0xc mode2 also called directly from FUN_01e057ee, 0xd 04da0 OFF special,
 *      0xe/f mode3, 0x10/0x11 mode4, 0x14/0x15 mode0xd, 0x18 mode7, 0x19 05908 OFF special,
 *      0x47/0x48 mode8, 0x4c/0x9 mode0xe).
 *   ROM-outside (PROMOTE.md row 11): no mov #0x4af8 installer in app.bin — slot is filled by
 *     ROM/init outside this image; declare-only via TK5_RAM_LED_PWM_CB (rom_sdk.h), do not
 *     invent body or installer.
 * Charge/LED cross-links already in-tree (cite, do not duplicate):
 *   sensors_power_fw.h — charge cbs @0x4b4c/0x4b50 via FUN_01e03e6c trampoline
 *     (WAVE79 §Wear probe: cb0 nonzero → cb1(), else 0; result==5 = tp_wear fail);
 *     LED desc copy @0x4504 is the LED path, NOT measure +0x104 (CLOSED stock NULL).
 *   power_events_fw.h — evt table @0x1e38818 stride 0x1c; TK5_LED_EVT_* == ids 3/4/5 there. */
void FUN_01e02e62(uint32_t opcode);              /* → pcRam00004af8 (WAVE79) */

#define TK5_RAM_LED_DESC     0x4504u
#define TK5_RAM_LED_FLAGS    0x4508u
#define TK5_RAM_LED_ACTIVE   0x450au /* bit0..1 PWM active (WAVE66) */
#define TK5_RAM_LED_READY    0x454fu
#define TK5_RAM_LED_STOP_CB  0x4574u
#define TK5_RAM_LED_PWM_ST   0x4570u

const char *tk5_led_evt_name(uint8_t id);
/* Device-side NON_MATCHING draft of FUN_01e02eb6 (Gate A 40). */
uint32_t tk5_led_rom_op230(uint32_t opcode, uint32_t mode_b, uint32_t flag1,
                           uint8_t *arg_byte);
uint32_t tk5_led_gated_op230(uint8_t arg_byte);
/* Device-side NON_MATCHING draft of FUN_01e0591a (Gate A 46) — PWM stop / state@0x4570=6.
 * Gate A stock_size=46 AUTHORITATIVE; tbb case arms + helper outside Gate A = declare-only.
 * INCLUDE_ASM keep. */
void tk5_led_pwm_stop(void);
/* Device-side NON_MATCHING draft of FUN_01e04d88 (Gate A stock_size=18 AUTHORITATIVE) —
 * clear two bytes at base 0x4A70: b[+33]=0, b[+113]=0; fully inline rts (zero-call).
 * INCLUDE_ASM keep; do not flip units.json kind. */
void tk5_led_clear_bytes_04d88(void);
/* Device-side NON_MATCHING draft of FUN_01e05d82 (Gate A stock_size=12 AUTHORITATIVE) —
 * return zero-ext byte at absolute 0x4400+335 (= TK5_RAM_LED_READY / 0x454F).
 * Fully inline zero-call; INCLUDE_ASM keep; do not flip units.json kind. */
uint32_t tk5_led_ready_05d82(void);
/* Device-side NON_MATCHING draft of FUN_01e158ce (Gate A stock_size=20 AUTHORITATIVE) —
 * absolute base 0x7020; if b[+50]!=0 then b[+48]=1; rts. Fully inline zero-call.
 * INCLUDE_ASM keep; do not flip units.json kind. */
void tk5_led_slot7020_arm_158ce(void);

#ifdef __cplusplus
}
#endif

#endif
