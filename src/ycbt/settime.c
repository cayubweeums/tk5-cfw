/* YCBT 0x0100 setTime — host-safe payload pack/unpack & day-jump gate.
 *
 * Wire payload (8 B), verified against tools/hw_smoke_suite.py and CRC vector
 * 01000e00ea070c101631000229a7:
 *   [0..1] year u16 LE (2000..2099)
 *   [2]    month 1..12
 *   [3]    day   1..31
 *   [4]    hour  0..23
 *   [5]    minute 0..59
 *   [6]    second 0..59
 *   [7]    weekday 0=Mon .. 6=Sun (Python weekday)
 *
 * Day-jump gate: |Δt| > 3600 s (0xe10) → stock clears day-steps bank
 * (FUN_01e09220). Host predicate only — no MMIO / RTC.
 *
 * Named tk5_settime_is_day_jump (not tk5_settime_day_jump) to avoid clashing
 * with reloc .set alias of stock fn_01e03c56 (civil→epoch).
 */
#include "tk5/ycbt.h"

int tk5_settime_fields_ok(const tk5_settime_t *dt)
{
    if (dt == NULL) {
        return 0;
    }
    if (dt->year < TK5_SETTIME_YEAR_MIN || dt->year > TK5_SETTIME_YEAR_MAX) {
        return 0;
    }
    if (dt->month < 1u || dt->month > 12u) {
        return 0;
    }
    if (dt->day < 1u || dt->day > 31u) {
        return 0;
    }
    if (dt->hour > 23u || dt->minute > 59u || dt->second > 59u) {
        return 0;
    }
    if (dt->weekday > 6u) {
        return 0;
    }
    return 1;
}

int tk5_settime_pack(uint8_t out[TK5_SETTIME_PAYLOAD_LEN], const tk5_settime_t *dt)
{
    if (out == NULL || dt == NULL || !tk5_settime_fields_ok(dt)) {
        return -1;
    }
    out[0] = (uint8_t)(dt->year & 0xFFu);
    out[1] = (uint8_t)((dt->year >> 8) & 0xFFu);
    out[2] = dt->month;
    out[3] = dt->day;
    out[4] = dt->hour;
    out[5] = dt->minute;
    out[6] = dt->second;
    out[7] = dt->weekday;
    return (int)TK5_SETTIME_PAYLOAD_LEN;
}

int tk5_settime_unpack(const uint8_t in[TK5_SETTIME_PAYLOAD_LEN], tk5_settime_t *out)
{
    if (in == NULL || out == NULL) {
        return -1;
    }
    out->year    = (uint16_t)((uint16_t)in[0] | ((uint16_t)in[1] << 8));
    out->month   = in[2];
    out->day     = in[3];
    out->hour    = in[4];
    out->minute  = in[5];
    out->second  = in[6];
    out->weekday = in[7];
    return 0;
}

int tk5_settime_payload_ok(const uint8_t *payload, size_t len)
{
    tk5_settime_t dt;

    if (payload == NULL || len < TK5_SETTIME_PAYLOAD_LEN) {
        return 0;
    }
    if (tk5_settime_unpack(payload, &dt) != 0) {
        return 0;
    }
    return tk5_settime_fields_ok(&dt);
}

int tk5_settime_is_day_jump(uint32_t abs_delta_secs)
{
    return (abs_delta_secs > TK5_SETTIME_DAY_JUMP_SECS) ? 1 : 0;
}

int tk5_settime_ack_ok(uint8_t status)
{
    return (status == 0u) ? 1 : 0;
}
