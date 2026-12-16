/* NON_MATCHING — flash Res directory census from decrypted CDN 1.20.
 * Entries are 32 B; name at +16. E5 UFW@9216 covers flash@8192..8704.
 * Cite-only deepening (2026-12-14): LIVE flash vehicle is the packer-valid CDN
 * UFW — plaintext mutate via isd_download + reseal, dual-passed E6=0 on
 * upgrade29/30 (BOOT-PATH.md; flash_dir_fw.h Cite-only). UFW@9216 ↔ flash@8192
 * is the app_area_head Res-dir entry, NOT app.bin. Never treat smoke ELF as a
 * flash candidate. Soft docs only — no flash/OTA/AE00 edits here.
 */
#include "flash_dir_fw.h"

const tk5_flash_dir_ent_t TK5_FLASH_DIR_ENTS[] = {
    /* Pre-app (inside abort E5 @9216 / flash@8192 window) */
    { 8192u, "app_area_head", 1 },
    { 8224u, "app.bin", 1 },
    { 8256u, "cfg_tool.bin", 1 },
    { 8288u, "VM", 1 },
    { 8320u, "PRCT", 1 },
    { 8352u, "BTIF", 1 },
    { 8384u, "EXIF", 1 },
    { 8416u, "USERIF", 1 },
    { 8448u, "USERSLEEP", 1 },
    /* Past app — late E5 32 B probes land on these entry heads */
    { 300830u, "EXT_RESERVED", 1 },
    { 301086u, "p11_code.bin", 1 },
};

const size_t TK5_FLASH_DIR_ENT_COUNT =
    sizeof(TK5_FLASH_DIR_ENTS) / sizeof(TK5_FLASH_DIR_ENTS[0]);
