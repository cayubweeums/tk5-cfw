/* NON_MATCHING — stream id meta. Gate B: parity/ycbt_stream_pump.c
 *
 * Cite-only deepening (2026-12-14):
 * - Records TX via FUN_01e0f07c (rom_sdk.h); stream_pump_fw.h Cite-only.
 * - Flash vehicle = packer-valid CDN UFW (BOOT-PATH.md), not smoke ELF.
 */
#include "stream_pump_fw.h"

uint16_t tk5_stream_record_bytes(uint8_t stream_id)
{
    switch (stream_id) {
    case TK5_STREAM_SPORT:
        return 14;
    case TK5_STREAM_SLEEP:
        return 0; /* variable */
    case TK5_STREAM_HEART:
        return 6;
    case TK5_STREAM_BLOOD:
        return 8;
    case TK5_STREAM_ALL:
        return 20;
    case TK5_STREAM_BODY:
        return 28;
    default:
        return 0;
    }
}

const char *tk5_stream_name(uint8_t stream_id)
{
    switch (stream_id) {
    case TK5_STREAM_SPORT:
        return "SPORT";
    case TK5_STREAM_SLEEP:
        return "SLEEP";
    case TK5_STREAM_HEART:
        return "HEART";
    case TK5_STREAM_BLOOD:
        return "BLOOD";
    case TK5_STREAM_ALL:
        return "ALL";
    case TK5_STREAM_BODY:
        return "BODY";
    default:
        return 0;
    }
}
