/* ROM / RTOS / SDK entrypoints — DECLARE ONLY.
 * Bodies live in JieLi ROM or closed vendor libs. Do not invent implementations.
 * Link will fail until real SDK objects or deliberate weak stubs are supplied.
 *
 * Named from stock ForceDecomp as func_0x… / FUN_… — VAs are stock 1.20 hints.
 *
 * Cite-only deepening (2026-12-14):
 * - TK5_RAM_* ↔ NAMED-RAM.md (0x4504 dual-use CLOSED; 0x4af8 LED ROM; charge 0x4b4c/50).
 * - OTA arena 0x3ed8/3edc/3ede ↔ rcsp_ota FUN_01e01056 / btctrler op 0xb.
 * - FUN_01e2c338 → btctrler_fw.h (BTCTRLER-CITE-DEEPENING.md); FUN_01e0f07c ↔ history/stream_pump.
 * - Day steps 0x2764 Orbit max-bucket; no invented ROM bodies (local-romsdk-cite-deepen-20261214.md).
 */
#ifndef TK5_ROM_SDK_H
#define TK5_ROM_SDK_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* --- libc-ish ROM (decomp often shows func_0x02106ef0 = memset) --- */
void *func_0x02106ef0(void *dst, int c, size_t n); /* memset-class */
void *func_0x02106ee4(void *dst, const void *src, size_t n); /* memcpy-class */

/* --- heap --- */
void *FUN_01e32b3a(uint32_t size); /* alloc */
uint32_t FUN_01e32b90(void *p);    /* free-ish */

/* --- YCBT reply TX (MATCHING leaf may exist; often called from product code) --- */
/* Shared TX header path: history_fw.h pump after FUN_01e044b0(slot)→count,
 * stream_pump_fw.h records, deviceinfo_fw.c fail status 0xFE, settime ACK 1B.
 * size=86 (q32s-out/all-fns.txt:379). */
uint32_t FUN_01e0f07c(void *hdr, void *payload, uint32_t len);

/* --- FatFS / USERLOG seek (GetDeviceLog reader) --- */
int FUN_01e343fe(uint32_t handle, uint32_t off, int whence);
int FUN_01e343c0(uint32_t handle, void *buf, uint32_t len);


/* --- LED PWM terminal (ROM callback; not in app.bin) --- */
/* Stock FUN_01e02e62 ends at (*pcRam00004af8)(opcode). Do not invent body.
 * Cites: NAMED-RAM.md (`0x4af8` row), PROMOTE.md row 11, led_fw.h WAVE66/67/79. */
typedef void (*tk5_led_pwm_cb_t)(uint32_t opcode);
/* Installer for pcRam00004af8 is outside app.bin — declare only.
 * 0x4504 dual-use CLOSED (NAMED-RAM.md): PWM start copies 0x10 LED desc there;
 * measure-obj +0x104 ntf hook is the SAME word, stock NULL — never reopen as an
 * installer/measure slot (led_fw.h TK5_RAM_LED_DESC; sensors_power_fw.h header). */

/* --- Low-RAM slots product code loads (ROM/uboot fills; see BOOT-PATH.md / NAMED-RAM.md) --- */
/* Every slot below has a matching row in src/stubs/NAMED-RAM.md — cite that
 * catalog for roles/owners; do not add bodies or reopen CLOSED slots. */
#define TK5_RAM_LED_PWM_CB     0x4af8u /* ROM cb; installer outside app.bin (NAMED-RAM.md) */
#define TK5_RAM_SLEEP_WEAR_CB  0x4b44u /* (*cb)(1, status!=4) from sleep_wear_state */
#define TK5_RAM_CHARGE_CB0     0x4b4cu /* FUN_01e03e6c charge query — ROM-outside cbs (NAMED-RAM.md) */
#define TK5_RAM_CHARGE_CB1     0x4b50u
#define TK5_RAM_ADVT_FLAG      0x4240u
#define TK5_RAM_ADVT_TIMER     0x4290u
#define TK5_RAM_CUS_ADVT_TMR   0x398cu
#define TK5_RAM_SOFT_TMR_HD    0xa78u
#define TK5_RAM_BPHR_CB        0x3cb0u
#define TK5_RAM_FUEL_PCT       0xb11u
#define TK5_RAM_DAY_STEPS      0x2764u /* Orbit day total = max(SPORT sum, ALL STEPS@4) (NAMED-RAM.md; history_fw.h) */
#define TK5_RAM_SLEEP_BASE_PTR 0x3ab0u /* +0xec → sleep obj */
#define TK5_RAM_OTA_CTX1       0x3b04u /* RCSP OTA arena — see rcsp_ota_fw.h */
#define TK5_RAM_OTA_CTX0       0x3b08u
#define TK5_RAM_OTA_TXBASE      0x3ed8u /* RCSP OTA TX arena — FUN_01e01056 posts (op,2,BASE+nib*8); see rcsp_ota_fw.h */
#define TK5_RAM_OTA_TXNIB       0x3edcu /* nibble counter; full → FUN_01e01056 early-out (wave4-decomp.txt) */
#define TK5_RAM_OTA_TXACT       0x3edeu /* active flag — shared code with btctrler op 0xb, not a second error class */

/* --- btctrler post (in app.bin MATCHING; ROM helpers at 0x02005860/864) --- */
/* Op map: src/ycbt/btctrler_fw.h (BTCTRLER-CITE-DEEPENING.md — ops 1/2→advt,
 * op 0xb→rcsp_ota FUN_01e01056); body text q32s-out/wave5-decomp.txt, size=162. */
uint32_t FUN_01e2c338(uint32_t op, int argc, ...); /* BTCTRLER-POST.md */

/* --- OS / tasks (names from maps; bodies ROM) --- */
void os_task_create_stub_missing(void);
void jl_ble_tx_stub_missing(void);
int f_open_stub_missing(void);

/*
 * Product symbols we own as MATCHING asm (see asm/ + src/ycbt readable maps):
 *   FUN_01e10ab8 RX, FUN_01e092f0 CRC, FUN_01e0e7c2 measure,
 *   FUN_01e10cea deviceInfo, FUN_01e113f0→01e102f4 GetDeviceLog,
 *   FUN_01e1179c SLEEP opener, …
 * Link against q32s-out/matching/libstock_matching.a until C matches.
 */

#ifdef __cplusplus
}
#endif

#endif /* TK5_ROM_SDK_H */
