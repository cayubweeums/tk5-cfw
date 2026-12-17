/* YCBT Orbit swap/nibble CRC16 — stock fn_01e092f0 / fn_01e09324 parity.
 *
 * Freestanding C11. Host API: tk5_ycbt_crc16 / tk5_ycbt_crc16_append.
 * Stock ABI exports (Phase 3 REPLACE_*): fn_01e092f0 / fn_01e09324.
 */
#include "tk5/ycbt.h"

static uint16_t tk5_ycbt_crc16_loop(const uint8_t *data, int len, uint16_t s)
{
    while (len != 0) {
        s = (uint16_t)(((uint32_t)(s & 0x00FFu) << 8) | ((uint32_t)s >> 8));
        s = (uint16_t)(s ^ *data++);
        s = (uint16_t)(s ^ ((s & 0x00FFu) >> 4));
        s = (uint16_t)(s ^ (uint16_t)((uint32_t)s << 12));
        s = (uint16_t)(s ^ (uint16_t)(((uint32_t)s << 5) & 0x1FE0u));
        len -= 1;
    }
    return s;
}

uint16_t tk5_ycbt_crc16(const uint8_t *data, size_t len, const uint16_t *seed_opt)
{
    uint16_t s = (seed_opt != NULL) ? *seed_opt : (uint16_t)TK5_YCBT_CRC_INIT;

    if (data == NULL || len == 0u) {
        return s;
    }
    if (len > (size_t)0x7FFFFFFF) {
        return s;
    }
    return tk5_ycbt_crc16_loop(data, (int)len, s);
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

/* Stock ABI: r0=data, r1=len, r2=seed_opt (0 → init 0xFFFF). No NULL data guard. */
uint16_t fn_01e092f0(const uint8_t *data, int len, const uint16_t *seed_opt)
{
    uint16_t s = (seed_opt != 0) ? *seed_opt : (uint16_t)TK5_YCBT_CRC_INIT;

    return tk5_ycbt_crc16_loop(data, len, s);
}

uint16_t tk5_crc16_seeded(const uint8_t *data, int len, const uint16_t *seed_opt)
{
    return fn_01e092f0(data, len, seed_opt);
}

/* Stock ABI: r0=buf, r1=len; always crc(len-2) then store LE — no early len check. */
void fn_01e09324(uint8_t *buf, int len)
{
    int body = len - 2;
    uint16_t crc = fn_01e092f0(buf, body, 0);

    buf[body] = (uint8_t)(crc & 0xFFu);
    buf[len - 1] = (uint8_t)((crc >> 8) & 0xFFu);
}

void tk5_crc16_append(uint8_t *buf, int len)
{
    fn_01e09324(buf, len);
}
