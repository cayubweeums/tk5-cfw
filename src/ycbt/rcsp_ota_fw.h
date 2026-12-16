/* NON_MATCHING — in-FW RCSP OTA data plane (stock 1.20, WAVE4).
 * Registered under rcsp_task param==0x3e / sub==1. Gate A keeps MATCHING asm.
 * Do not stream AE00 OTA unless exact MAC+file opt-in.
 *
 * Cite-only deepening (2026-12-14):
 * - E6 status 9≠128 (reconnect vs staged); TX FUN_01e01056 → btctrler op 0xb.
 * - AUTH stays rcsp_auth_fw; packer-valid upgrade29/30 LIVE; XOR pads dead.
 * - E6 macros are single source of truth here — companions cross-cite only.
 */
#ifndef TK5_YCBT_RCSP_OTA_FW_H
#define TK5_YCBT_RCSP_OTA_FW_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Host RCSP OTA opcodes (Aes-App / JL) — wire order; do not stream without opt-in. */
#define TK5_RCSP_OTA_E1 0xE1u /* GetUpdateFileInfo — TK5: flag (0,0) */
#define TK5_RCSP_OTA_E2 0xE2u /* InquireUpdate — priority 0x00 when no flag */
#define TK5_RCSP_OTA_E3 0xE3u /* EnterUpdateMode */
#define TK5_RCSP_OTA_E5 0xE5u /* device-pull data */
#define TK5_RCSP_OTA_E6 0xE6u /* result */
#define TK5_RCSP_OTA_E7 0xE7u /* reboot */
#define TK5_RCSP_OTA_E8 0xE8u /* content_size after real stage */

/* E6 / Aes-App result codes (TK5 observed).
 * Live Gate C distinction (q32s-out/gate-c-flash-20261214/FLASH-STATUS.md lessons 11/13/15):
 * status 9 = JL_OTAResultReconnect — soft same-MAC reconnect, no E8; never hunt MAC+1.
 * status 128 = real E8 staging done → loader on MAC+1 (content_size >= ~16 KiB).
 * Do not reopen measure +0x104/0x4504 as a measure slot (NEXT-HARD.md soft status).
 * XOR-pad E6 codes 3/4 = key/abort from pads (dead — FLASH-STATUS.md lessons 18/21);
 * packer-valid consistency verify is the vehicle: upgrade29 p11 dual-pass E6=0 and
 * upgrade30 intentional app.bin 1.21 E6=0 + live deviceInfo 1.21 (NEXT-HARD.md LIVE PROVEN). */
#define TK5_OTA_E6_OK            0u
#define TK5_OTA_E6_CHECK_FAIL    1u
#define TK5_OTA_E6_UPDATE_FAIL   2u
#define TK5_OTA_E6_KEY_MISMATCH  3u
#define TK5_OTA_E6_ABORT         4u /* short/bad E5 */
#define TK5_OTA_E6_RECONNECT     9u /* JL_OTAResultReconnect — soft same-MAC, no E8 (FLASH-STATUS.md lessons 13/15) */
#define TK5_OTA_E6_STAGED      128u /* pass1 OK → loader MAC+1 after real E8 content_size >= ~16 KiB (FLASH-STATUS.md lesson 14) */

/* AUTH stays in rcsp_auth_fw.h — do not inline auth/config here.
 * Cross-cite: FUN_01e01056 TX chunk calls btctrler op 0xb = FUN_01e2c338
 * (WAVE4-FINDINGS.md line 28; switch arms in q32s-out/BTCTRLER-SWITCH-NOTE.md,
 * PROMOTE row 25 / wave5-decomp.txt). Body stays MATCHING asm — cite only. */

/* Arena / ring (FUN_01e00f0c lays these out inside buf+0x200…) */
#define TK5_RAM_OTA_CTX0   0x3b08u
#define TK5_RAM_OTA_CTX1   0x3b04u
#define TK5_RAM_OTA_CTX2   0x3b0cu
#define TK5_RAM_OTA_CTX3   0x3b14u
#define TK5_RAM_OTA_TXBASE 0x3ed8u
#define TK5_RAM_OTA_TXNIB  0x3edcu /* lo nibble index, hi nibble limit */
#define TK5_RAM_OTA_TXACT  0x3edeu
#define TK5_RAM_OTA_ST     0x403cu
#define TK5_RAM_OTA_ST_CB  0x4040u
#define TK5_RAM_OTA_FLAG   0x3938u

/* Literal seen in RX path (also sleep-base class — do not conflate roles). */
#define TK5_OTA_RX_LIT_3AB0 0x3ab0u

uint32_t FUN_01e00f0c(void *buf); /* arena init */
uint32_t FUN_01e00fb6(void);      /* reset transfer + ring */
uint32_t FUN_01e00ffc(void);      /* install auth/config */
uint32_t FUN_01e0170a(void);      /* flush helper */
uint32_t FUN_01e01756(uint32_t len); /* RX append */
void FUN_01e01802(int st, uint32_t a1); /* status 2/4/5 */
uint32_t FUN_01e01056(void);      /* TX chunk → btctrler op 0xb */

/* FUN_01e01802(st,…) — WAVE4 */
#define TK5_OTA_ST_CB_FIRE 5 /* if flag@0x3938 && cb@0x4040 → (*cb)(0,0) */
#define TK5_OTA_ST_RESET   4 /* → FUN_01e017d2(0,0) */
#define TK5_OTA_ST_EVENT2  2 /* → FUN_01e0176a(7,0,0x3ea0,a1) when flag set */

/* Host-readable: TX nibble still has room? */
static inline int tk5_ota_tx_nibble_ok(uint8_t nib)
{
    return (nib & 0xfu) < (uint8_t)(nib >> 4);
}

/* Device-side NON_MATCHING draft of FUN_01e01756 (RX append). */
uint32_t tk5_rcsp_ota_rx_append(uint32_t ctx, uint32_t len, uint32_t src);
/* Device-side NON_MATCHING draft of FUN_01e01056 (TX chunk → op 0xb). */
int32_t tk5_rcsp_ota_tx_chunk(volatile uint8_t *arena);
/* Device-side NON_MATCHING draft of FUN_01e00bbc (42B seed ctx). */
uint32_t tk5_rcsp_seed_ctx(uint32_t *out, uint16_t arg);
/* Device-side NON_MATCHING draft of FUN_01e017d2 (Gate A 48) — arm/disarm half
 * @0x3EA0+472. Helpers @0x1E3253C / @0x1E32590 declare-only; INCLUDE_ASM keep. */
void tk5_rcsp_ota_half_arm(uint32_t arm, uint32_t unused_r1);

#ifdef __cplusplus
}
#endif

#endif
