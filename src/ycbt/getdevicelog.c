/* YCBT 0x0208 GetDeviceLog — host-safe framing / phase / status helpers.
 *
 * Request payload is 1 byte 0x00 (CRC vector 0208070000dc55).
 * Reply stream (tools/hw_smoke_suite.py):
 *   - short (<=2 B) status ACK on first reply
 *   - mid chunks often prefixed with 0x02
 *   - final chunk prefixed with 0xFF, then session cleared
 *
 * Phase classifier mirrors getdevicelog_fw.c (NON_MATCHING documentation):
 *   FIRST: chunk_idx==0 && total_chunks==0
 *   MID:   total_chunks!=0 && chunk_idx < total_chunks-1
 *   LAST:  otherwise (including 0xFF tail)
 *
 * No FatFS / MMIO — pure host-testable logic only.
 */
#include "tk5/ycbt.h"

int tk5_getdevicelog_phase(unsigned chunk_idx, unsigned total_chunks)
{
    if (chunk_idx == 0u && total_chunks == 0u) {
        return TK5_GDL_PHASE_FIRST;
    }
    if (total_chunks != 0u && chunk_idx < (total_chunks - 1u)) {
        return TK5_GDL_PHASE_MID;
    }
    return TK5_GDL_PHASE_LAST;
}

int tk5_getdevicelog_build_request(uint8_t out[TK5_GDL_REQ_PAYLOAD_LEN])
{
    if (out == NULL) {
        return -1;
    }
    out[0] = 0x00u;
    return (int)TK5_GDL_REQ_PAYLOAD_LEN;
}

int tk5_getdevicelog_is_final_payload(const uint8_t *payload, size_t len)
{
    if (payload == NULL || len == 0u) {
        return 0;
    }
    return (payload[0] == TK5_GDL_FINAL_MARKER) ? 1 : 0;
}

int tk5_getdevicelog_is_status_ack(const uint8_t *payload, size_t len)
{
    if (payload == NULL) {
        return 0;
    }
    /* Smoke suite: short (<=2 B) replies are status ACKs, not log text. */
    return (len > 0u && len <= 2u) ? 1 : 0;
}

size_t tk5_getdevicelog_text_offset(const uint8_t *payload, size_t len)
{
    if (payload == NULL || len == 0u) {
        return 0u;
    }
    if (payload[0] == TK5_GDL_CHUNK_PREFIX || payload[0] == TK5_GDL_FINAL_MARKER) {
        return 1u;
    }
    return 0u;
}
