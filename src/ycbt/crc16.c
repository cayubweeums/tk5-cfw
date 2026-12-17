/* YCBT Orbit swap/nibble CRC16 — stock fn_01e092f0 / fn_01e09324 parity.
 *
 * Freestanding C11 (zero libc dependencies). Verified instruction-for-instruction
 * against asm/reloc/10_text1_tu00.S (fn_01e092f0, fn_01e09324).
 */
#include "tk5/ycbt.h"

uint16_t tk5_ycbt_crc16(const uint8_t *data, size_t len, const uint16_t *seed_opt)
{
    uint16_t s = (seed_opt != NULL) ? *seed_opt : (uint16_t)TK5_YCBT_CRC_INIT;
    size_t i;

    if (data == NULL || len == 0u) {
        return s;
    }

    for (i = 0u; i < len; ++i) {
        s = (uint16_t)(((uint32_t)(s & 0x00FFu) << 8) | ((uint32_t)s >> 8));
        s = (uint16_t)(s ^ data[i]);
        s = (uint16_t)(s ^ ((s & 0x00FFu) >> 4));
        s = (uint16_t)(s ^ (uint16_t)((uint32_t)s << 12));
        s = (uint16_t)(s ^ (uint16_t)(((uint32_t)s << 5) & 0x1FE0u));
    }
    return s;
}

void tk5_ycbt_crc16_append(uint8_t *buf, size_t len)
{
    uint16_t crc;

    if (buf == NULL || len < TK5_YCBT_CRC_SIZE) {
        return;
    }
    crc = tk5_ycbt_crc16(buf, len - TK5_YCBT_CRC_SIZE, NULL);
    buf[len - 2u] = (uint8_t)(crc & 0xFFu);
    buf[len - 1u] = (uint8_t)((crc >> 8) & 0xFFu);
}
