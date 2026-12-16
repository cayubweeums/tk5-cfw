/* YCBT deviceInfo 0x0200 — stock FUN_01e10cea (NON_MATCHING readable).
 * MATCHING: asm/FUN_01e10cea.s size=112 (AllFns/ForceDecomp listed 22 — truncated;
 *           insn-hi2 / stock ends at 0x1E10D5A). Host pack/parse: parity/ycbt_deviceinfo.c
 * Findings: q32s-out/DEVICEINFO-FINDINGS.md
 *
 * Cite-only deepening (2026-12-14 Gate C LIVE):
 * - FW version immediates in stock body: minor @VA 0x1E10D2A (q32s `41 71` = 0x14),
 *   major @VA 0x1E10D34 (`11 70` = 0x01) → display "1.20". INTENT-APP121 / upgrade30:
 *   plaintext app.bin off 0x10C0A `41`→`51` via isd_download → live deviceInfo **1.21**.
 * - Dress/hdr-CRC-only bump-1.21 (display-imm alone) did NOT stage (upgrade17 status 9);
 *   packer-valid vehicle required (upgrade29/30). See OTA-VERSION-COMPARE.md.
 * - Post-flash: trust GATT deviceInfo over ADV UUIDs; ADV can lie vs AE00-only loader.
 * - Battery % from FUN_01e075ea ← uRam00000b11 (fuel_fw / sensors_power index).
 */
#ifndef TK5_YCBT_DEVICEINFO_FW_H
#define TK5_YCBT_DEVICEINFO_FW_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define TK5_DEVICEINFO_MAGIC0 0x47u /* 'G' */
#define TK5_DEVICEINFO_MAGIC1 0x43u /* 'C' */
#define TK5_DEVICEINFO_MAGIC_G TK5_DEVICEINFO_MAGIC0
#define TK5_DEVICEINFO_MAGIC_C TK5_DEVICEINFO_MAGIC1
#define TK5_DEVICEINFO_REPLY_LEN 0x18u /* 24 */
#define TK5_DEVICEINFO_STOCK_SIZE 112u
/* Stock 1.20 immediates (VA) / intentional CFW bump site (app.bin file off). */
#define TK5_DI_FW_MINOR_VA     0x01e10d2au
#define TK5_DI_FW_MAJOR_VA     0x01e10d34u
#define TK5_DI_FW_MINOR_APP_OFF 0x10c0au /* APP_OFF-relative; upgrade30 0x14→0x15 */

/* Stock leaf (frame payload at r9+4). Returns via FUN_01e0f07c. */
uint32_t FUN_01e10cea(void);

/* Callees used by stock body (MATCHING or ROM). */
uint8_t FUN_01e075ea(void);           /* battery % ← uRam00000b11 */
int FUN_01e09590(int arg);            /* charge: (bRam001a1819>>3)&1 */
uint32_t FUN_01e0f07c(void *hdr, void *payload, uint32_t len);

/* Host-readable helpers (NON_MATCHING) — layout from insn-hi2 / wave35. */
int tk5_deviceinfo_magic_ok(const uint8_t *payload, unsigned len);
int tk5_deviceinfo_build_reply(uint8_t out[24], uint8_t battery_pct,
                               uint8_t charge_flag, uint8_t flag_xor1);
/* Device-side NON_MATCHING draft of FUN_01e03e8e (Gate A 44). */
void tk5_yclib_rev_clear(void *buf, uint32_t fill, uint32_t nbytes);
void tk5_yclib_rev_format(void *buf, const char *a, const char *b, const char *c);
void tk5_yclib_rev_fill(void);

#ifdef __cplusplus
}
#endif

#endif
