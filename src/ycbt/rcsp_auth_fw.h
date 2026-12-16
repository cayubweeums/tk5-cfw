/* Device-side RCSP AUTH_OK — stock FUN_01e01606 (NON_MATCHING).
 * Host Gate B: parity/ycbt_rcsp_auth.*
 * Live AE00 smoke stops at mutual auth 02||pass — never OTA unless opted in.
 * Scope guard (PROMOTE row 13): this file is AUTH-only; the OTA data plane
 * stays in rcsp_ota_fw.h — FUN_01e01756/01056 below are decls cross-citing
 * there; do not move OTA bodies here.
 *
 * Cite-only deepening (2026-12-14):
 * - E1 MATCH native sha TK5_RCSP_E1_NATIVE_SHA (local-rcspauth-cite-deepen);
 *   prefer native oracle for live OTA; Python is regression-only.
 * - TX chunk FUN_01e01056 → btctrler op 0xb lives in rcsp_ota_fw (AUTH≠OTA).
 * - Never stream .ufw / AE00 OTA opcodes without exact MAC+file opt-in.
 */
#ifndef TK5_YCBT_RCSP_AUTH_FW_H
#define TK5_YCBT_RCSP_AUTH_FW_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* AUTH_OK wire shape: type 02 + payload "pass" (LE u32). AE00 mutual-auth only. */
#define TK5_RCSP_AUTH_OK_TYPE 2u
#define TK5_RCSP_PASS_U32     0x73736170u /* "pass" LE */

/* Pure-Python E1 oracle: jl_auth.py MATCH native e5807e887bde07630b4d0e715b3e8991
 * (2026-12-14, sub_11b8 ↔ FUN_00101a6c; OPEN-ITEMS-OWNER.md §Pure-Python E1).
 * Python vector is regression-only — prefer native oracle for live OTA. */
#define TK5_RCSP_E1_NATIVE_SHA "e5807e887bde07630b4d0e715b3e8991" /* doc cite; not a wire value */

uint32_t FUN_01e01606(void); /* device AUTH path */

/* In-FW OTA data plane under rcsp_task (WAVE4) — MATCHING asm; decls only.
 * Cross-cite: authoritative defs in rcsp_ota_fw.h (OTA-HDR-CITE-DEEPENING.md AUTH guard).
 * Never stream UFW unless exact MAC+file opt-in (rcsp_ota_fw.h header rule). */
uint32_t FUN_01e01756(uint32_t len); /* RX append — see rcsp_ota_fw.h */
uint32_t FUN_01e01056(void);         /* TX chunk → FUN_01e2c338(0xb,…) — see rcsp_ota_fw.h */

/* Host-readable: write 02||"pass" into out; return 5 or -1. */
int tk5_rcsp_auth_ok_reply(uint8_t *out, size_t n);

/* Device-side NON_MATCHING draft of FUN_01e01606 (type 0/1/2 demux). */
uint32_t tk5_rcsp_auth_device(const uint8_t *pkt);

#ifdef __cplusplus
}
#endif

#endif
