/* YCBT BLE GATT wire framing: encode, decode, CRC validate, and history-delete guard.
 *
 * Wire format (verified against fn_01e10ab8 and fn_01e0f07c):
 *   [type_hi, type_lo, total_lo, total_hi, payload..., crc_lo, crc_hi]
 *   total = payload_len + 6; CRC16 covers bytes [0 .. total - 3].
 */
#include "tk5/ycbt.h"

#if defined(TK5_HOST_TEST)
/* Host-only wire helpers — tip-dead; tip uses fn_01e0f07c path. */
uint16_t tk5_ycbt_frame_total_len(uint16_t payload_len)
{
    return (uint16_t)(payload_len + TK5_YCBT_FRAME_OVERHEAD);
}

int tk5_ycbt_frame_encode(uint8_t *out, size_t out_cap,
                          uint16_t ftype,
                          const uint8_t *payload, uint16_t payload_len)
{
    uint32_t total;
    uint16_t i;

    if (out == NULL || (payload_len > 0u && payload == NULL)) {
        return TK5_YCBT_ERR_NULL;
    }
    if (payload_len > (uint16_t)(0xFFFFu - TK5_YCBT_FRAME_OVERHEAD)) {
        return TK5_YCBT_ERR_OVERFLOW;
    }
    total = (uint32_t)payload_len + TK5_YCBT_FRAME_OVERHEAD;
    if (out_cap < (size_t)total) {
        return TK5_YCBT_ERR_BUF_TOO_SMALL;
    }

    out[0] = (uint8_t)(ftype >> 8);
    out[1] = (uint8_t)(ftype & 0xFFu);
    out[2] = (uint8_t)(total & 0xFFu);
    out[3] = (uint8_t)(total >> 8);
    for (i = 0u; i < payload_len; ++i) {
        out[TK5_YCBT_HEADER_SIZE + i] = payload[i];
    }
    tk5_ycbt_crc16_append(out, (size_t)total);
    return (int)total;
}

int tk5_ycbt_frame_decode(const uint8_t *buf, size_t len, tk5_ycbt_frame_t *out)
{
    uint16_t declared;
    uint16_t wire_crc;
    uint8_t  type_hi;

    if (buf == NULL || out == NULL) {
        return TK5_YCBT_ERR_NULL;
    }
    if (len < TK5_YCBT_FRAME_OVERHEAD) {
        return TK5_YCBT_ERR_TOO_SHORT;
    }
    if (len > 0xFFFFu) {
        return TK5_YCBT_ERR_LEN_MISMATCH;
    }

    declared = (uint16_t)((uint16_t)buf[2] | ((uint16_t)buf[3] << 8));
    if ((size_t)declared != len) {
        return TK5_YCBT_ERR_LEN_MISMATCH;
    }

    wire_crc = (uint16_t)((uint16_t)buf[len - 2u] | ((uint16_t)buf[len - 1u] << 8));
    type_hi = buf[0];
    if ((type_hi & 0x80u) != 0u) {
        /* Stock fn_01e10ab8: bit 7 set on type_hi strips bit 7 and skips CRC check. */
        type_hi = (uint8_t)(type_hi & 0x7Fu);
    } else if (tk5_ycbt_crc16(buf, len - TK5_YCBT_CRC_SIZE, NULL) != wire_crc) {
        return TK5_YCBT_ERR_BAD_CRC;
    }

    out->ftype       = (uint16_t)(((uint16_t)type_hi << 8) | (uint16_t)buf[1]);
    out->total_len   = declared;
    out->payload_len = (uint16_t)(declared - TK5_YCBT_FRAME_OVERHEAD);
    out->payload     = (out->payload_len > 0u) ? (buf + TK5_YCBT_HEADER_SIZE) : NULL;
    out->crc         = wire_crc;
    return TK5_YCBT_OK;
}

int tk5_ycbt_frame_validate_crc(const uint8_t *buf, size_t len)
{
    tk5_ycbt_frame_t f;

    if (buf == NULL || len < TK5_YCBT_FRAME_OVERHEAD || (buf[0] & 0x80u) != 0u) {
        return 0;
    }
    return (tk5_ycbt_frame_decode(buf, len, &f) == TK5_YCBT_OK) ? 1 : 0;
}

int tk5_ycbt_is_history_delete(uint16_t ftype)
{
    return (ftype >= TK5_YCBT_HIST_DEL_MIN && ftype <= TK5_YCBT_HIST_DEL_MAX) ? 1 : 0;
}
#endif /* TK5_HOST_TEST */

#if !defined(TK5_HOST_TEST)
#include "ac632n/rom_api.h"

/* Stock callees kept in asm until their own REPLACE slices. */
void *fn_01e32b3a(uint32_t size);
void fn_01e09bd0(void);
void fn_01e09324(uint8_t *buf, int len);
void fn_01e093d4(uint8_t *buf, uint16_t total_len);

/* Stock ABI: r0=type[2], r1=payload, r2=payload_len; alloc+CRC+queue.
 * Asm also aliases this as tk5_frame_alloc (.set drops under REPLACE). */
void fn_01e0f07c(const uint8_t *type2, const uint8_t *payload, uint32_t payload_len)
{
    uint8_t *buf;
    uint32_t total;
    uint16_t total16;

    if (payload == NULL || payload_len == 0u) {
        return;
    }
    total = payload_len + (uint32_t)TK5_YCBT_FRAME_OVERHEAD;
    buf = (uint8_t *)fn_01e32b3a(total);
    if (buf == NULL) {
        fn_01e09bd0();
        return;
    }
    buf[0] = type2[0];
    buf[1] = type2[1];
    buf[2] = (uint8_t)(total & 0xFFu);
    buf[3] = (uint8_t)((total >> 8) & 0xFFu);
    (void)rom_memcpy(buf + TK5_YCBT_HEADER_SIZE, payload, (size_t)payload_len);
    total16 = (uint16_t)total;
    fn_01e09324(buf, (int)total16);
    fn_01e093d4(buf, total16);
}
void tk5_frame_alloc(const uint8_t *type2, const uint8_t *payload, uint32_t payload_len) __attribute__((alias("fn_01e0f07c")));
#endif /* !TK5_HOST_TEST */
