/* NON_MATCHING — GATT UUID bytes from app.bin.
 *
 * Cite-only deepening (2026-12-14):
 * - YCBT vs AE00: ADV UUIDs can lie — trust GATT (gatt_fw.h Cite-only).
 * - Flash vehicle = packer-valid CDN UFW (BOOT-PATH.md), not smoke ELF.
 */
#include "gatt_fw.h"

const uint8_t TK5_UUID128_YCBT_BASE[16] = {
    0xd5, 0x2b, 0x72, 0x71, 0x9e, 0x68, 0xae, 0xb7,
    0x46, 0xbe, 0x33, 0x73, 0x00, 0x00, 0x94, 0xbe,
};

const uint8_t TK5_UUID128_NUS_SERVICE[16] = {
    0x9e, 0xca, 0xdc, 0x24, 0x0e, 0xe5, 0xa9, 0xe0,
    0x93, 0xf3, 0xa3, 0xb5, 0x01, 0x00, 0x40, 0x6e,
};

int tk5_uuid16_is_ycbt(uint16_t u)
{
    return u == TK5_UUID16_YCBT;
}

int tk5_uuid16_is_nus_family(uint16_t u)
{
    return (u & 0xFFF0u) == TK5_UUID16_NUS;
}
