/* NON_MATCHING — CDN flash.bin Res directory layout (stock 1.20).
 * Plaintext offsets into fwunpack decrypted.bin / type-0 flash.
 * E5 OTA samples UFW-absolute; flash payload starts at UFW@1024 so
 * UFW@9216 ↔ flash@8192 (this table's app_area_head), not app code:
 * the @9216 E5 window lands on the Res-dir entry head, before APP_OFF.
 * Companion: ota_e5_fw.h (UFW-absolute sample constants; E6 macros stay
 * in rcsp_ota_fw.h — do not duplicate here).
 */
#ifndef TK5_YCBT_FLASH_DIR_FW_H
#define TK5_YCBT_FLASH_DIR_FW_H

#include <stddef.h>
#include <stdint.h>

/* Cite-only deepening (2026-12-14) — Gate C LIVE (soft docs; no flash/OTA/AE00 here):
 * - UFW@9216 ↔ flash@8192 is the app_area_head Res-dir entry, NOT app.bin —
 *   a sealed change inside that 32 B window fails E6 code 3 key/mismatch
 *   (no E8); a lone apphead byte in the len=512 window does not unlock
 *   (FLASH-STATUS.md lessons 18/24/26; upgrade24).
 * - Late table entries EXT_RESERVED@flash 300830 / p11_code.bin@301086 =
 *   UFW@301854/@302110 (ota_e5_fw.h TK5_E5_UFW_LATE0/LATE1); keystream XOR
 *   pads there are dead in pass2 (E6 code 4) — lessons 19/21.
 * - LIVE vehicle is packer-valid: plaintext mutate via isd_download +
 *   CDN-shaped reseal dual-passed E6=0 on upgrade29, and upgrade30 applied
 *   intentional app.bin 1.21 (E6=0, live deviceInfo 1.21)
 *   (NEXT-HARD.md LIVE PROVEN; PACKER-VALID-PLAN.md). */

#ifdef __cplusplus
extern "C" {
#endif

#define TK5_FLASH_APP_OFF        8480u
#define TK5_FLASH_APP_SIZE       291632u
#define TK5_FLASH_SIZE           307200u
#define TK5_UFW_FLASH_DATA_OFF   1024u

/* 32-byte-ish Res dir slots observed in decrypted flash (name @ +16). */
typedef struct {
    uint32_t flash_off; /* start of dir entry */
    const char *name;   /* NUL-terminated name at flash_off+16 */
    int in_e5_sample;   /* 1 if an abort-path E5 window covers this entry */
} tk5_flash_dir_ent_t;

extern const tk5_flash_dir_ent_t TK5_FLASH_DIR_ENTS[];
extern const size_t TK5_FLASH_DIR_ENT_COUNT;

/* Map UFW-absolute E5 offset → flash_off (or -1 if before flash payload). */
static inline int tk5_ufw_to_flash_off(uint32_t ufw_off)
{
    if (ufw_off < TK5_UFW_FLASH_DATA_OFF)
        return -1;
    return (int)(ufw_off - TK5_UFW_FLASH_DATA_OFF);
}

#ifdef __cplusplus
}
#endif

#endif
