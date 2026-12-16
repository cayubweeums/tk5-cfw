/* NON_MATCHING — host-visible E5 short-stage sample windows (stock 1.20).
 * Offsets are UFW-absolute (streamed update.ufw). Flash payload @1024.
 * Do not treat these as a linear prefix of the image.
 *
 * Cite-only deepening (2026-12-14):
 * Gate C LIVE sample-window lessons (q32s-out/gate-c-flash-20261214/FLASH-STATUS.md):
 * - early @9216 Res-dir 32B sealed change → E6 code 3 key/mismatch, no E8
 *   (lessons 18/26; upgrade24: a lone apphead byte inside the 512-window does not unlock).
 * - late EXT@301854 / p11@302110 XOR pads → pass1 stages (E8 67928, status 128),
 *   then pass2 aborts E6 code 4 (lessons 19/21).
 * - VID@1031 / head@1050 pads → earliest abort class: sent=1536, never reaches @9216/E8
 *   (lessons 23/28); not a staging unlock.
 * - ota.bin diff / hdr-CRC-only reseal / bump alone → status 9 soft reconnect ~3200 (lessons 17/27).
 * - XOR pads are dead; packer-valid (plaintext mutate via isd_download + CDN-shaped
 *   reseal) is the vehicle: upgrade29 dual-pass E6=0, upgrade30 intentional app.bin
 *   1.21 E6=0 + live deviceInfo 1.21 (NEXT-HARD.md LIVE PROVEN).
 * E6 code macros stay in rcsp_ota_fw.h — TK5_OTA_E6_KEY_MISMATCH=3 / TK5_OTA_E6_ABORT=4,
 * RECONNECT=9 ≠ STAGED=128 (cross-cite; do not duplicate here or auth/config there).
 * Follow-on (2026-12-14, frame-c6-absorb / local-c6): all 31 .c companions under src/ycbt
 * now Cite-only; smoke ELF ≠ flash; packer-valid upgrade29/30 LIVE (rcsp_ota_fw.h);
 * custom_flash 100% (q32s-out/frame-c6-absorb-20261214.md).
 */
#ifndef TK5_YCBT_OTA_E5_FW_H
#define TK5_YCBT_OTA_E5_FW_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define TK5_UFW_FLASH_DATA_OFF 1024u

/* Abort-path sample set observed upgrade15–17 (already-1.20). */
#define TK5_E5_UFW_HDR0        0u
#define TK5_E5_UFW_HDR512      512u
#define TK5_E5_UFW_FLASH_HEAD  1024u
#define TK5_E5_UFW_APP_AREA    9216u   /* → flash 8192 = app_area_head dir */
#define TK5_E5_UFW_LATE0       301854u /* → flash 300830 = EXT_RESERVED */
#define TK5_E5_UFW_LATE1       302110u /* → flash 301086 = p11_code.bin */

/* Success fingerprint (1.18→1.20): after samples, +512→3648 then E8. */
#define TK5_E5_SUCCESS_CONTENT_SIZE 67928u

/* Early flash identity (plaintext decrypted head — sampled via UFW@1024).
 * Unchanged by display-imm bump and by either desk sample-marker. */
#define TK5_FLASH_VID_ASCII_OFF   4u   /* "0.01" */
#define TK5_FLASH_CHIP_ASCII_OFF  16u  /* "AC632N" */
#define TK5_FLASH_UBOOT_NAME_OFF  48u  /* "uboot.boot" */

/* Desk late marker pads (no flash). */
#define TK5_E5_DESK_LATE_PAD_FLASH 300859u /* after EXT_RESERVED\0 */
#define TK5_E5_DESK_P11_PAD_FLASH  301115u /* after p11_code.bin\0 */

static inline uint32_t tk5_e5_ufw_to_flash(uint32_t ufw_off)
{
    if (ufw_off < TK5_UFW_FLASH_DATA_OFF)
        return UINT32_MAX;
    return ufw_off - TK5_UFW_FLASH_DATA_OFF;
}

#ifdef __cplusplus
}
#endif

#endif
