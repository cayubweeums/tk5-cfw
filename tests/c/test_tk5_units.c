/* Host C11 unit & sanitizer (ASan/UBSan) test suite for Phase 2 pure-logic modules.
 *
 * Build & run via tests/test_host_c_units.py (or directly):
 *   gcc -std=c11 -O1 -g -fsanitize=address,undefined -Wall -Wextra -Werror \
 *       -DTK5_HOST_TEST -Iinclude \
 *       tests/c/test_tk5_units.c \
 *       src/ycbt/crc16.c src/ycbt/frame.c src/ycbt/deviceinfo.c \
 *       src/ycbt/settime.c src/ycbt/getdevicelog.c \
 *       src/power/fuel_lut.c src/power/delay.c src/sensors/adc.c \
 *       src/sleep/sleep_form.c src/storage/userlog_geom.c \
 *       src/ota/rcsp_auth_core.c -o test_tk5_units
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tk5/config.h"
#include "tk5/ota.h"
#include "tk5/power.h"
#include "tk5/sensors.h"
#include "tk5/sleep.h"
#include "tk5/storage.h"
#include "tk5/ycbt.h"

static int g_tests_run = 0;
static int g_tests_failed = 0;

#define EXPECT_TRUE(cond)                                                     \
    do {                                                                      \
        if (!(cond)) {                                                        \
            fprintf(stderr, "FAIL %s:%d: expected %s\n", __FILE__, __LINE__,  \
                    #cond);                                                   \
            g_tests_failed++;                                                 \
            return;                                                           \
        }                                                                     \
    } while (0)

#define EXPECT_EQ_U32(actual, expected)                                       \
    do {                                                                      \
        uint32_t _a = (uint32_t)(actual);                                     \
        uint32_t _e = (uint32_t)(expected);                                   \
        if (_a != _e) {                                                       \
            fprintf(stderr, "FAIL %s:%d: %s == 0x%x (%u), expected 0x%x (%u)\n", \
                    __FILE__, __LINE__, #actual, _a, _a, _e, _e);             \
            g_tests_failed++;                                                 \
            return;                                                           \
        }                                                                     \
    } while (0)

#define EXPECT_EQ_INT(actual, expected)                                       \
    do {                                                                      \
        int _a = (int)(actual);                                               \
        int _e = (int)(expected);                                             \
        if (_a != _e) {                                                       \
            fprintf(stderr, "FAIL %s:%d: %s == %d, expected %d\n",            \
                    __FILE__, __LINE__, #actual, _a, _e);                     \
            g_tests_failed++;                                                 \
            return;                                                           \
        }                                                                     \
    } while (0)

#define RUN_TEST(fn)                                                          \
    do {                                                                      \
        int _before = g_tests_failed;                                         \
        g_tests_run++;                                                        \
        fn();                                                                 \
        if (g_tests_failed == _before) {                                      \
            printf("PASS %s\n", #fn);                                         \
        }                                                                     \
    } while (0)

/* =========================================================================
 * 1. CRC16 (src/ycbt/crc16.c)
 * ========================================================================= */
static void test_crc16_vectors_and_streaming(void)
{
    /* Empty / NULL / explicit seed */
    uint16_t custom_seed = 0x1234u;
    EXPECT_EQ_U32(tk5_ycbt_crc16(NULL, 0u, NULL), 0xFFFFu);
    EXPECT_EQ_U32(tk5_ycbt_crc16(NULL, 5u, NULL), 0xFFFFu);
    EXPECT_EQ_U32(tk5_ycbt_crc16(NULL, 0u, &custom_seed), 0x1234u);

    /* Known YCBT frames (verified against stock fn_01e092f0) */
    const uint8_t devinfo_req[] = { 0x02, 0x00, 0x08, 0x00, 0x47, 0x43 };
    EXPECT_EQ_U32(tk5_ycbt_crc16(devinfo_req, sizeof(devinfo_req), NULL), 0xEC6Fu);

    const uint8_t gdl_req[] = { 0x02, 0x08, 0x07, 0x00, 0x00 };
    EXPECT_EQ_U32(tk5_ycbt_crc16(gdl_req, sizeof(gdl_req), NULL), 0x55DCu);

    const uint8_t sleep_req[] = { 0x05, 0x04, 0x06, 0x00 };
    EXPECT_EQ_U32(tk5_ycbt_crc16(sleep_req, sizeof(sleep_req), NULL), 0x4EE3u);

    const uint8_t settime_req[] = {
        0x01, 0x00, 0x0E, 0x00, 0xEA, 0x07, 0x0C, 0x10, 0x16, 0x31, 0x00, 0x02
    };
    EXPECT_EQ_U32(tk5_ycbt_crc16(settime_req, sizeof(settime_req), NULL), 0xA729u);

    /* Seeded incremental CRC must equal single-shot CRC */
    uint16_t partial = tk5_ycbt_crc16(settime_req, 4u, NULL);
    uint16_t streamed = tk5_ycbt_crc16(settime_req + 4u, sizeof(settime_req) - 4u, &partial);
    EXPECT_EQ_U32(streamed, 0xA729u);

    /* tk5_ycbt_crc16_append: exact wire LE placement + short/NULL safety */
    uint8_t wire[8] = { 0x02, 0x00, 0x08, 0x00, 0x47, 0x43, 0x00, 0x00 };
    tk5_ycbt_crc16_append(wire, sizeof(wire));
    EXPECT_EQ_U32(wire[6], 0x6Fu);
    EXPECT_EQ_U32(wire[7], 0xECu);

    /* Minimal 2-byte append (empty payload -> 0xFFFF LE) */
    uint8_t min2[2] = { 0xAA, 0xBB };
    tk5_ycbt_crc16_append(min2, sizeof(min2));
    EXPECT_EQ_U32(min2[0], 0xFFu);
    EXPECT_EQ_U32(min2[1], 0xFFu);

    /* Must not crash or touch memory on invalid args */
    tk5_ycbt_crc16_append(NULL, 8u);
    uint8_t tiny[1] = { 0x5Au };
    tk5_ycbt_crc16_append(tiny, 1u);
    EXPECT_EQ_U32(tiny[0], 0x5Au);
}

/* =========================================================================
 * 2. YCBT Frame (src/ycbt/frame.c)
 * ========================================================================= */
static void test_ycbt_frame_roundtrip_and_errors(void)
{
    uint8_t buf[300];
    tk5_ycbt_frame_t f;

    EXPECT_EQ_U32(tk5_ycbt_frame_total_len(0u), 6u);
    EXPECT_EQ_U32(tk5_ycbt_frame_total_len(2u), 8u);
    EXPECT_EQ_U32(tk5_ycbt_frame_total_len(24u), 30u);

    /* Encode 0x0200 "GC" query */
    const uint8_t gc[2] = { 'G', 'C' };
    int n = tk5_ycbt_frame_encode(buf, sizeof(buf), 0x0200u, gc, 2u);
    EXPECT_EQ_INT(n, 8);
    const uint8_t expected_gc[8] = { 0x02, 0x00, 0x08, 0x00, 0x47, 0x43, 0x6F, 0xEC };
    EXPECT_TRUE(memcmp(buf, expected_gc, 8u) == 0);
    EXPECT_EQ_INT(tk5_ycbt_frame_validate_crc(buf, 8u), 1);

    EXPECT_EQ_INT(tk5_ycbt_frame_decode(buf, 8u, &f), TK5_YCBT_OK);
    EXPECT_EQ_U32(f.ftype, 0x0200u);
    EXPECT_EQ_U32(f.total_len, 8u);
    EXPECT_EQ_U32(f.payload_len, 2u);
    EXPECT_TRUE(f.payload == buf + 4);
    EXPECT_EQ_U32(f.crc, 0xEC6Fu);

    /* Encode empty payload (0x0504 SLEEP query) */
    n = tk5_ycbt_frame_encode(buf, sizeof(buf), 0x0504u, NULL, 0u);
    EXPECT_EQ_INT(n, 6);
    EXPECT_EQ_INT(tk5_ycbt_frame_validate_crc(buf, 6u), 1);
    EXPECT_EQ_INT(tk5_ycbt_frame_decode(buf, 6u, &f), TK5_YCBT_OK);
    EXPECT_EQ_U32(f.ftype, 0x0504u);
    EXPECT_EQ_U32(f.payload_len, 0u);
    EXPECT_TRUE(f.payload == NULL);

    /* Multi-byte total_len (> 255 bytes) */
    uint8_t big_payload[260];
    for (size_t i = 0u; i < sizeof(big_payload); ++i) {
        big_payload[i] = (uint8_t)(i & 0xFFu);
    }
    n = tk5_ycbt_frame_encode(buf, sizeof(buf), 0x0511u, big_payload, 260u);
    EXPECT_EQ_INT(n, 266);
    EXPECT_EQ_U32(buf[2], 266u & 0xFFu);
    EXPECT_EQ_U32(buf[3], (266u >> 8) & 0xFFu);
    EXPECT_EQ_INT(tk5_ycbt_frame_decode(buf, 266u, &f), TK5_YCBT_OK);
    EXPECT_EQ_U32(f.payload_len, 260u);
    EXPECT_TRUE(memcmp(f.payload, big_payload, 260u) == 0);

    /* Bit-flip CRC rejection */
    buf[10] ^= 0x01u;
    EXPECT_EQ_INT(tk5_ycbt_frame_validate_crc(buf, 266u), 0);
    EXPECT_EQ_INT(tk5_ycbt_frame_decode(buf, 266u, &f), TK5_YCBT_ERR_BAD_CRC);

    /* Stock bit-7 skip-CRC convention (fn_01e10ab8) */
    uint8_t skip_crc_wire[8] = { 0x82, 0x00, 0x08, 0x00, 0x47, 0x43, 0x00, 0x00 };
    EXPECT_EQ_INT(tk5_ycbt_frame_decode(skip_crc_wire, 8u, &f), TK5_YCBT_OK);
    EXPECT_EQ_U32(f.ftype, 0x0200u);
    EXPECT_EQ_U32(f.payload_len, 2u);

    /* Error paths */
    EXPECT_EQ_INT(tk5_ycbt_frame_encode(NULL, 16u, 0x0200u, gc, 2u), TK5_YCBT_ERR_NULL);
    EXPECT_EQ_INT(tk5_ycbt_frame_encode(buf, 16u, 0x0200u, NULL, 2u), TK5_YCBT_ERR_NULL);
    EXPECT_EQ_INT(tk5_ycbt_frame_encode(buf, 7u, 0x0200u, gc, 2u), TK5_YCBT_ERR_BUF_TOO_SMALL);
    EXPECT_EQ_INT(tk5_ycbt_frame_encode(buf, sizeof(buf), 0x0200u, gc, 0xFFFAu), TK5_YCBT_ERR_OVERFLOW);

    EXPECT_EQ_INT(tk5_ycbt_frame_decode(NULL, 8u, &f), TK5_YCBT_ERR_NULL);
    EXPECT_EQ_INT(tk5_ycbt_frame_decode(expected_gc, 8u, NULL), TK5_YCBT_ERR_NULL);
    EXPECT_EQ_INT(tk5_ycbt_frame_decode(expected_gc, 5u, &f), TK5_YCBT_ERR_TOO_SHORT);
    EXPECT_EQ_INT(tk5_ycbt_frame_decode(expected_gc, 7u, &f), TK5_YCBT_ERR_LEN_MISMATCH);
    EXPECT_EQ_INT(tk5_ycbt_frame_validate_crc(NULL, 8u), 0);
    EXPECT_EQ_INT(tk5_ycbt_frame_validate_crc(expected_gc, 5u), 0);
    EXPECT_EQ_INT(tk5_ycbt_frame_validate_crc(expected_gc, 7u), 0);
}

static void test_ycbt_history_delete_guard(void)
{
    for (uint32_t op = 0x0540u; op <= 0x054Fu; ++op) {
        EXPECT_EQ_INT(tk5_ycbt_is_history_delete((uint16_t)op), 1);
    }
    EXPECT_EQ_INT(tk5_ycbt_is_history_delete(0x053Fu), 0);
    EXPECT_EQ_INT(tk5_ycbt_is_history_delete(0x0550u), 0);
    EXPECT_EQ_INT(tk5_ycbt_is_history_delete(0x0504u), 0);
    EXPECT_EQ_INT(tk5_ycbt_is_history_delete(0x0200u), 0);
    EXPECT_EQ_INT(tk5_ycbt_is_history_delete(0x0000u), 0);
    EXPECT_EQ_INT(tk5_ycbt_is_history_delete(0xFFFFu), 0);
}

/* =========================================================================
 * 3. deviceInfo 0x0200 (src/ycbt/deviceinfo.c)
 * ========================================================================= */
static void test_deviceinfo_magic_and_reply_parity(void)
{
    const uint8_t ok1[2] = { 'G', 'C' };
    const uint8_t ok2[4] = { 'G', 'C', 0x00, 0x01 };
    const uint8_t bad1[2] = { 'C', 'G' };
    const uint8_t bad2[2] = { 'g', 'c' };
    const uint8_t short1[1] = { 'G' };

    EXPECT_EQ_INT(tk5_deviceinfo_magic_ok(ok1, 2u), 1);
    EXPECT_EQ_INT(tk5_deviceinfo_magic_ok(ok2, 4u), 1);
    EXPECT_EQ_INT(tk5_deviceinfo_magic_ok(bad1, 2u), 0);
    EXPECT_EQ_INT(tk5_deviceinfo_magic_ok(bad2, 2u), 0);
    EXPECT_EQ_INT(tk5_deviceinfo_magic_ok(short1, 1u), 0);
    EXPECT_EQ_INT(tk5_deviceinfo_magic_ok(NULL, 2u), 0);

    /* Battery state logic matching .L_01e10cea lines 30531-30541 */
    EXPECT_EQ_U32(tk5_deviceinfo_batt_state(0u, 1u), TK5_DEVICEINFO_BATT_CHARGING);
    EXPECT_EQ_U32(tk5_deviceinfo_batt_state(100u, 1u), TK5_DEVICEINFO_BATT_CHARGING);
    EXPECT_EQ_U32(tk5_deviceinfo_batt_state(0u, 0u), TK5_DEVICEINFO_BATT_LOW);
    EXPECT_EQ_U32(tk5_deviceinfo_batt_state(9u, 0u), TK5_DEVICEINFO_BATT_LOW);
    EXPECT_EQ_U32(tk5_deviceinfo_batt_state(10u, 0u), TK5_DEVICEINFO_BATT_NORMAL);
    EXPECT_EQ_U32(tk5_deviceinfo_batt_state(85u, 0u), TK5_DEVICEINFO_BATT_NORMAL);

    /* Exact 24-byte reply parity against stock .L_01e10cea (sp+204..sp+227) */
    uint8_t out[TK5_DEVICEINFO_REPLY_LEN];
    memset(out, 0xCC, sizeof(out));
    EXPECT_EQ_INT(tk5_deviceinfo_build_reply(out, 85u, TK5_DEVICEINFO_BATT_NORMAL, 0u), 24);

    const uint8_t expected[24] = {
        0xA3, 0x00,
        (uint8_t)CONFIG_TK5_FW_MINOR,
        (uint8_t)CONFIG_TK5_FW_MAJOR,
        0x00, /* batt_state */
        85u,  /* battery_pct */
        0x00,
        0x01, /* flag_xor1 (0) ^ 1 @ +7 (sp+211) */
        0x00, /* @ +8 (sp+212) */
        0x03, /* @ +9 (sp+213) */
        0x00, 0x00, 0x00, 0x00,
        0x01, 0x00, /* h[sp+218] = 1 @ +14..+15 */
        0x00, 0x00,
        0x01, /* b[sp+222] = 1 @ +18 */
        0x00, 0x00, 0x00, 0x00, 0x00
    };
    EXPECT_TRUE(memcmp(out, expected, 24u) == 0);

    /* flag_xor1 = 1 -> out[7] == 0; charging state == 2 */
    EXPECT_EQ_INT(tk5_deviceinfo_build_reply(out, 100u, TK5_DEVICEINFO_BATT_CHARGING, 1u), 24);
    EXPECT_EQ_U32(out[4], 2u);
    EXPECT_EQ_U32(out[5], 100u);
    EXPECT_EQ_U32(out[7], 0u);

    /* Parse round-trip */
    tk5_deviceinfo_t parsed;
    EXPECT_EQ_INT(tk5_deviceinfo_parse_reply(out, &parsed), 0);
    EXPECT_EQ_U32(parsed.device_id, 0x00A3u);
    EXPECT_EQ_U32(parsed.fw_major, (uint8_t)CONFIG_TK5_FW_MAJOR);
    EXPECT_EQ_U32(parsed.fw_minor, (uint8_t)CONFIG_TK5_FW_MINOR);
    EXPECT_EQ_U32(parsed.batt_state, TK5_DEVICEINFO_BATT_CHARGING);
    EXPECT_EQ_U32(parsed.battery_pct, 100u);
    EXPECT_EQ_U32(parsed.flag_xor1, 1u);

    /* NULL guards */
    EXPECT_EQ_INT(tk5_deviceinfo_build_reply(NULL, 50u, 0u, 0u), -1);
    EXPECT_EQ_INT(tk5_deviceinfo_parse_reply(NULL, &parsed), -1);
    EXPECT_EQ_INT(tk5_deviceinfo_parse_reply(out, NULL), -1);
}

/* =========================================================================
 * 4. setTime 0x0100 (src/ycbt/settime.c)
 * ========================================================================= */
static void test_settime_pack_unpack_and_day_jump(void)
{
    /* Known CRC vector payload: 2026-12-16 22:49:00 weekday=2 */
    const uint8_t known[TK5_SETTIME_PAYLOAD_LEN] = {
        0xEA, 0x07, 0x0C, 0x10, 0x16, 0x31, 0x00, 0x02
    };
    tk5_settime_t dt;
    uint8_t packed[TK5_SETTIME_PAYLOAD_LEN];

    EXPECT_EQ_INT(tk5_settime_unpack(known, &dt), 0);
    EXPECT_EQ_U32(dt.year, 2026u);
    EXPECT_EQ_U32(dt.month, 12u);
    EXPECT_EQ_U32(dt.day, 16u);
    EXPECT_EQ_U32(dt.hour, 22u);
    EXPECT_EQ_U32(dt.minute, 49u);
    EXPECT_EQ_U32(dt.second, 0u);
    EXPECT_EQ_U32(dt.weekday, 2u);
    EXPECT_EQ_INT(tk5_settime_fields_ok(&dt), 1);
    EXPECT_EQ_INT(tk5_settime_payload_ok(known, sizeof(known)), 1);

    EXPECT_EQ_INT(tk5_settime_pack(packed, &dt), 8);
    EXPECT_TRUE(memcmp(packed, known, TK5_SETTIME_PAYLOAD_LEN) == 0);

    /* Bounds: year / month / day / time / weekday */
    dt.year = 1999u;
    EXPECT_EQ_INT(tk5_settime_fields_ok(&dt), 0);
    dt.year = 2100u;
    EXPECT_EQ_INT(tk5_settime_fields_ok(&dt), 0);
    dt.year = 2026u;
    dt.month = 0u;
    EXPECT_EQ_INT(tk5_settime_fields_ok(&dt), 0);
    dt.month = 13u;
    EXPECT_EQ_INT(tk5_settime_fields_ok(&dt), 0);
    dt.month = 12u;
    dt.day = 0u;
    EXPECT_EQ_INT(tk5_settime_fields_ok(&dt), 0);
    dt.day = 32u;
    EXPECT_EQ_INT(tk5_settime_fields_ok(&dt), 0);
    dt.day = 16u;
    dt.hour = 24u;
    EXPECT_EQ_INT(tk5_settime_fields_ok(&dt), 0);
    dt.hour = 22u;
    dt.minute = 60u;
    EXPECT_EQ_INT(tk5_settime_fields_ok(&dt), 0);
    dt.minute = 49u;
    dt.second = 60u;
    EXPECT_EQ_INT(tk5_settime_fields_ok(&dt), 0);
    dt.second = 0u;
    dt.weekday = 7u;
    EXPECT_EQ_INT(tk5_settime_fields_ok(&dt), 0);
    dt.weekday = 2u;
    EXPECT_EQ_INT(tk5_settime_fields_ok(&dt), 1);
    EXPECT_EQ_INT(tk5_settime_pack(packed, &dt), 8);

    /* Day-jump gate: > 3600 s */
    EXPECT_EQ_INT(tk5_settime_is_day_jump(0u), 0);
    EXPECT_EQ_INT(tk5_settime_is_day_jump(3600u), 0);
    EXPECT_EQ_INT(tk5_settime_is_day_jump(3601u), 1);
    EXPECT_EQ_INT(tk5_settime_is_day_jump(86400u), 1);

    /* ACK: 0 = ok */
    EXPECT_EQ_INT(tk5_settime_ack_ok(0u), 1);
    EXPECT_EQ_INT(tk5_settime_ack_ok(1u), 0);
    EXPECT_EQ_INT(tk5_settime_ack_ok(0xFCu), 0);

    /* NULL / short guards */
    EXPECT_EQ_INT(tk5_settime_fields_ok(NULL), 0);
    EXPECT_EQ_INT(tk5_settime_pack(NULL, &dt), -1);
    EXPECT_EQ_INT(tk5_settime_pack(packed, NULL), -1);
    EXPECT_EQ_INT(tk5_settime_unpack(NULL, &dt), -1);
    EXPECT_EQ_INT(tk5_settime_unpack(known, NULL), -1);
    EXPECT_EQ_INT(tk5_settime_payload_ok(NULL, 8u), 0);
    EXPECT_EQ_INT(tk5_settime_payload_ok(known, 7u), 0);
}

/* =========================================================================
 * 5. GetDeviceLog 0x0208 (src/ycbt/getdevicelog.c)
 * ========================================================================= */
static void test_getdevicelog_phase_and_framing(void)
{
    uint8_t req[TK5_GDL_REQ_PAYLOAD_LEN];
    const uint8_t mid[] = { 0x02, 'S', ':', '2' };
    const uint8_t fin[] = { 0xFF, 'S', ':', '6' };
    const uint8_t plain[] = { 'S', ':', '3' };
    const uint8_t ack1[] = { 0x00 };
    const uint8_t ack2[] = { 0x00, 0x00 };

    EXPECT_EQ_INT(tk5_getdevicelog_phase(0u, 0u), TK5_GDL_PHASE_FIRST);
    EXPECT_EQ_INT(tk5_getdevicelog_phase(0u, 3u), TK5_GDL_PHASE_MID);
    EXPECT_EQ_INT(tk5_getdevicelog_phase(1u, 3u), TK5_GDL_PHASE_MID);
    EXPECT_EQ_INT(tk5_getdevicelog_phase(2u, 3u), TK5_GDL_PHASE_LAST);
    EXPECT_EQ_INT(tk5_getdevicelog_phase(0u, 1u), TK5_GDL_PHASE_LAST);

    EXPECT_EQ_INT(tk5_getdevicelog_build_request(req), 1);
    EXPECT_EQ_U32(req[0], 0u);
    EXPECT_EQ_INT(tk5_getdevicelog_build_request(NULL), -1);

    EXPECT_EQ_INT(tk5_getdevicelog_is_final_payload(fin, sizeof(fin)), 1);
    EXPECT_EQ_INT(tk5_getdevicelog_is_final_payload(mid, sizeof(mid)), 0);
    EXPECT_EQ_INT(tk5_getdevicelog_is_final_payload(NULL, 1u), 0);
    EXPECT_EQ_INT(tk5_getdevicelog_is_final_payload(fin, 0u), 0);

    EXPECT_EQ_INT(tk5_getdevicelog_is_status_ack(ack1, sizeof(ack1)), 1);
    EXPECT_EQ_INT(tk5_getdevicelog_is_status_ack(ack2, sizeof(ack2)), 1);
    EXPECT_EQ_INT(tk5_getdevicelog_is_status_ack(mid, sizeof(mid)), 0);
    EXPECT_EQ_INT(tk5_getdevicelog_is_status_ack(NULL, 1u), 0);
    EXPECT_EQ_INT(tk5_getdevicelog_is_status_ack(ack1, 0u), 0);

    EXPECT_EQ_U32(tk5_getdevicelog_text_offset(mid, sizeof(mid)), 1u);
    EXPECT_EQ_U32(tk5_getdevicelog_text_offset(fin, sizeof(fin)), 1u);
    EXPECT_EQ_U32(tk5_getdevicelog_text_offset(plain, sizeof(plain)), 0u);
    EXPECT_EQ_U32(tk5_getdevicelog_text_offset(NULL, 4u), 0u);
    EXPECT_EQ_U32(tk5_getdevicelog_text_offset(mid, 0u), 0u);
}

/* =========================================================================
 * 6. Power / Fuel Gauge LUT, EMA, Hysteresis (src/power/fuel_lut.c)
 * ========================================================================= */
static void test_power_fuel_lut_and_filters(void)
{
    /* Verify all 12 stock LUT points (0x01E38550..0x01E385AF) */
    const int32_t exp_mv[12]  = { 330, 360, 363, 367, 371, 375, 380, 385, 390, 396, 401, 406 };
    const int32_t exp_pct[12] = {   0,   5,  10,  20,  30,  40,  50,  60,  70,  80,  90, 100 };
    for (size_t i = 0u; i < TK5_POWER_LUT_POINTS; ++i) {
        EXPECT_EQ_INT(tk5_power_fuel_lut[i].mv, exp_mv[i]);
        EXPECT_EQ_INT(tk5_power_fuel_lut[i].pct, exp_pct[i]);
        EXPECT_EQ_U32(tk5_power_pct_from_mv((uint32_t)exp_mv[i]), (uint32_t)exp_pct[i]);
    }

    /* Floor / ceiling edge cases matching fn_01e0774a */
    EXPECT_EQ_U32(tk5_power_pct_from_mv(0u), 0u);
    EXPECT_EQ_U32(tk5_power_pct_from_mv(329u), 0u);
    EXPECT_EQ_U32(tk5_power_pct_from_mv(405u), 98u); /* 90 + (405-401)*10/5 */
    EXPECT_EQ_U32(tk5_power_pct_from_mv(406u), 100u);
    EXPECT_EQ_U32(tk5_power_pct_from_mv(420u), 100u);
    EXPECT_EQ_U32(tk5_power_pct_from_mv(1000u), 100u);

    /* Interior integer-division interpolation points */
    EXPECT_EQ_U32(tk5_power_pct_from_mv(345u), 2u);  /* 0 + 15*5/30 */
    EXPECT_EQ_U32(tk5_power_pct_from_mv(361u), 6u);  /* 5 + 1*5/3 */
    EXPECT_EQ_U32(tk5_power_pct_from_mv(362u), 8u);  /* 5 + 2*5/3 */
    EXPECT_EQ_U32(tk5_power_pct_from_mv(369u), 25u); /* 20 + 2*10/4 */
    EXPECT_EQ_U32(tk5_power_pct_from_mv(393u), 75u); /* 70 + 3*10/6 */
    EXPECT_EQ_U32(tk5_power_pct_from_mv(395u), 78u); /* 70 + 5*10/6 */

    /* Monotonicity across 0..500 */
    uint8_t prev = 0u;
    for (uint32_t mv = 0u; mv <= 500u; ++mv) {
        uint8_t cur = tk5_power_pct_from_mv(mv);
        EXPECT_TRUE(cur >= prev);
        EXPECT_TRUE(cur <= 100u);
        prev = cur;
    }

    /* EMA step */
    EXPECT_EQ_U32(tk5_power_ema_step(380u, 400u, 1u, 0u), 380u); /* denom=0 guard */
    EXPECT_EQ_U32(tk5_power_ema_step(380u, 400u, 0u, 4u), 380u); /* num=0 -> hold */
    EXPECT_EQ_U32(tk5_power_ema_step(380u, 400u, 4u, 4u), 400u); /* alpha=1 -> sample */
    EXPECT_EQ_U32(tk5_power_ema_step(380u, 400u, 9u, 4u), 400u); /* alpha>1 -> sample */
    EXPECT_EQ_U32(tk5_power_ema_step(380u, 400u, 1u, 4u), 385u); /* rising */
    EXPECT_EQ_U32(tk5_power_ema_step(400u, 380u, 1u, 4u), 395u); /* falling symmetry */
    EXPECT_EQ_U32(tk5_power_ema_step(390u, 390u, 1u, 1000u), 390u); /* steady state */

    /* Q10 scaled mV with stock alpha = 1/1000 (0.001) */
    uint32_t q_state = 380u << 10;
    uint32_t q_target = 400u << 10;
    uint32_t q_next = tk5_power_ema_step(q_state, q_target, 1u, 1000u);
    EXPECT_EQ_U32(q_next, q_state + ((20u << 10) / 1000u));

    /* VBAT 50/50 avg step (fn_01e077b6) */
    EXPECT_EQ_U32(tk5_power_vbat_avg_step(0u, 390u), 390u);
    EXPECT_EQ_U32(tk5_power_vbat_avg_step(390u, 400u), 395u);

    /* Directional hysteresis (.L_01e07940) */
    EXPECT_EQ_INT(tk5_power_hysteresis_should_write(80u, 79u, 0u), 1);
    EXPECT_EQ_INT(tk5_power_hysteresis_should_write(80u, 80u, 0u), 0);
    EXPECT_EQ_INT(tk5_power_hysteresis_should_write(80u, 81u, 0u), 0);
    EXPECT_EQ_U32(tk5_power_hysteresis_step(80u, 79u, 0u), 79u);
    EXPECT_EQ_U32(tk5_power_hysteresis_step(80u, 82u, 0u), 80u);

    EXPECT_EQ_INT(tk5_power_hysteresis_should_write(80u, 81u, 1u), 1);
    EXPECT_EQ_INT(tk5_power_hysteresis_should_write(80u, 80u, 1u), 0);
    EXPECT_EQ_INT(tk5_power_hysteresis_should_write(80u, 79u, 1u), 0);
    EXPECT_EQ_U32(tk5_power_hysteresis_step(80u, 85u, 1u), 85u);
    EXPECT_EQ_U32(tk5_power_hysteresis_step(80u, 75u, 1u), 80u);

    /* Scaled level (fn_01e0779a) */
    EXPECT_EQ_U32(tk5_power_scaled_level(0u), 0u);
    EXPECT_EQ_U32(tk5_power_scaled_level(4u), 0u);
    EXPECT_EQ_U32(tk5_power_scaled_level(5u), 0u);
    EXPECT_EQ_U32(tk5_power_scaled_level(14u), 0u);
    EXPECT_EQ_U32(tk5_power_scaled_level(15u), 1u);
    EXPECT_EQ_U32(tk5_power_scaled_level(95u), 9u);
    EXPECT_EQ_U32(tk5_power_scaled_level(100u), 9u);
}

/* =========================================================================
 * 6b. Power charge bit, pct floor/ceil gate, delay coarse/fine (Slice 3.2)
 * ========================================================================= */
static void test_power_charge_delay_host(void)
{
    EXPECT_EQ_INT(tk5_power_pct_in_range(0u), 0);
    EXPECT_EQ_INT(tk5_power_pct_in_range(329u), 0);
    EXPECT_EQ_INT(tk5_power_pct_in_range(330u), -1);
    EXPECT_EQ_INT(tk5_power_pct_in_range(405u), -1);
    EXPECT_EQ_INT(tk5_power_pct_in_range(406u), 100);

    EXPECT_EQ_INT(tk5_power_charge_from_status(0x00u), 0);
    EXPECT_EQ_INT(tk5_power_charge_from_status(0x08u), 1);
    EXPECT_EQ_INT(tk5_power_charge_from_status(0xF7u), 0);
    EXPECT_EQ_INT(tk5_power_charge_from_status(0xFFu), 1);

    /* Stock fn_01e0f01c / fn_01e0f068 word ops */
    EXPECT_EQ_U32(tk5_power_mask_or(0x0u, 0x5u), 0x5u);
    EXPECT_EQ_U32(tk5_power_mask_or(0xAu, 0x5u), 0xFu);
    EXPECT_EQ_U32(tk5_power_mask_clear(0xFu, 0x5u), 0xAu);
    EXPECT_EQ_U32(tk5_power_mask_clear(0x0u, 0xFFu), 0x0u);

    EXPECT_EQ_U32(tk5_power_delay_deadline(2000000u, 50u), 100u);
    EXPECT_EQ_U32(tk5_power_delay_coarse_units(0u), 0u);
    EXPECT_EQ_U32(tk5_power_delay_coarse_units(1000u), 1u);
    EXPECT_EQ_U32(tk5_power_delay_coarse_units(9999u), 1u);
    EXPECT_EQ_U32(tk5_power_delay_coarse_units(10000u), 1u);
    EXPECT_EQ_U32(tk5_power_delay_coarse_units(10999u), 1u);
    EXPECT_EQ_U32(tk5_power_delay_coarse_units(11000u), 2u);
    EXPECT_EQ_INT(tk5_power_delay_use_os(999u), 0);
    EXPECT_EQ_INT(tk5_power_delay_use_os(1000u), 1);

    /* FUN_01e44612: dividend=100 thresh=10 → q stops when 100/(q+1)<=10 → q=9 */
    EXPECT_EQ_U32(tk5_power_u8_quot_loop(100u, 10u, 255u), 9u);
    EXPECT_EQ_U32(tk5_power_u8_quot_loop(10u, 10u, 255u), 0u);
    EXPECT_EQ_U32(tk5_power_u8_quot_loop(100u, 10u, 3u), 4u); /* lim hit after bump */

    /* FUN_01e07954 host compare/select (mode 0=min, else=max) */
    EXPECT_EQ_U32(tk5_power_minmax_track_step(5u, 10u, 0u), 5u);
    EXPECT_EQ_U32(tk5_power_minmax_track_step(15u, 10u, 0u), 10u);
    EXPECT_EQ_U32(tk5_power_minmax_track_step(15u, 10u, 1u), 15u);
    EXPECT_EQ_U32(tk5_power_minmax_track_step(5u, 10u, 1u), 10u);
}

/* =========================================================================
 * 6c. SAR ADC / VBAT pure math (src/sensors/adc.c — Slice 3.2 host-only)
 * ========================================================================= */
static void test_sensors_adc_host(void)
{
    uint16_t mean_src[16];
    uint32_t i;

    /* raw_ratio<<2 / 10 → mV-scale halfword */
    EXPECT_EQ_U32(tk5_adc_vbat_from_raw(0u), 0u);
    EXPECT_EQ_U32(tk5_adc_vbat_from_raw(10u), 4u);
    EXPECT_EQ_U32(tk5_adc_vbat_from_raw(1000u), 400u);

    /* cal_nibble*3 ± → +0x321; *sample / ref; ref==0 → 0 */
    EXPECT_EQ_U32(tk5_adc_ratio(10u, 0u, 0, 0), 0u);
    EXPECT_EQ_U32(tk5_adc_ratio(10u, 1u, 0, 0), 8010u); /* (0+0x321)*10 */
    EXPECT_EQ_U32(tk5_adc_ratio(10u, 1u, 1, 0), 8040u); /* (3+0x321)*10 */
    EXPECT_EQ_U32(tk5_adc_ratio(10u, 1u, 1, 1), 7980u); /* (-3+0x321)*10 */

    EXPECT_EQ_U32(tk5_adc_mean16(NULL), 1u);
    for (i = 0; i < 16u; i++)
        mean_src[i] = 0u;
    EXPECT_EQ_U32(tk5_adc_mean16(mean_src), 1u);
    mean_src[0] = 10u;
    mean_src[1] = 20u;
    mean_src[2] = 30u;
    EXPECT_EQ_U32(tk5_adc_mean16(mean_src), 20u); /* (10+20+30)/3 */

    /* ratio_leaf: cal_h=0 → same as ratio(sample,ref,0,0) */
    EXPECT_EQ_U32(tk5_adc_ratio_leaf(0u, 10u, 0u), 0u);
    EXPECT_EQ_U32(tk5_adc_ratio_leaf(1u, 10u, 0u), 8010u);
    EXPECT_EQ_U32(tk5_adc_ratio_leaf(1u, 10u, 0x10u), 8040u); /* nib=1 */
}

/* =========================================================================
 * 6d. I2C addr packers (src/sensors/i2c.c — Slice 3.2 host-only)
 * ========================================================================= */
static void test_sensors_i2c_host(void)
{
    EXPECT_EQ_U32(tk5_i2c_write_addr(0x00u), 0x00u);
    EXPECT_EQ_U32(tk5_i2c_write_addr(0x50u), 0xA0u);
    EXPECT_EQ_U32(tk5_i2c_write_addr(0x7Fu), 0xFEu);
    EXPECT_EQ_U32(tk5_i2c_write_addr(0xFFu), 0xFEu); /* mask 7-bit */

    EXPECT_EQ_U32(tk5_i2c_read_addr(0x00u), 0x01u);
    EXPECT_EQ_U32(tk5_i2c_read_addr(0x50u), 0xA1u);
    EXPECT_EQ_U32(tk5_i2c_read_addr(0x7Fu), 0xFFu);

    EXPECT_EQ_U32(tk5_i2c_write_addr8(0x50u), 0xA0u);
    EXPECT_EQ_U32(tk5_i2c_read_addr8(0x50u), 0xA1u);

    EXPECT_EQ_U32(tk5_algo_probe_class(0), 0u);
    EXPECT_EQ_U32(tk5_algo_probe_class(1), TK5_ALGO_PROBE_CLASS_ID);
}

/* =========================================================================
 * 6e. LED event names + measure/wear inlines (Slice 3.2 host-only)
 * ========================================================================= */
static void test_sensors_led_meas_host(void)
{
    EXPECT_TRUE(tk5_led_evt_name(TK5_LED_EVT_CHARGE_A) != NULL);
    EXPECT_TRUE(tk5_led_evt_name(TK5_LED_EVT_CHARGE_B) != NULL);
    EXPECT_TRUE(tk5_led_evt_name(TK5_LED_EVT_CHARG_FULL) != NULL);
    EXPECT_TRUE(tk5_led_evt_name(0u) == NULL);
    EXPECT_TRUE(tk5_led_evt_name(99u) == NULL);

    EXPECT_EQ_U32(tk5_meas_type_to_mask(TK5_MEAS_TYPE_HR), TK5_MEAS_MASK_HR);
    EXPECT_EQ_U32(tk5_meas_type_to_mask(TK5_MEAS_TYPE_BP), TK5_MEAS_MASK_BP);
    EXPECT_EQ_U32(tk5_meas_type_to_mask(TK5_MEAS_TYPE_SPO2), TK5_MEAS_MASK_SPO2);
    EXPECT_EQ_U32(tk5_meas_type_to_mask(TK5_MEAS_TYPE_HRV), TK5_MEAS_MASK_HRV);
    EXPECT_EQ_U32(tk5_meas_type_to_mask(TK5_MEAS_TYPE_STRESS), TK5_MEAS_MASK_STRESS);
    EXPECT_EQ_U32(tk5_meas_type_to_mask(255u), 0u);

    EXPECT_EQ_INT(tk5_wear_axis_in_band(TK5_WEAR_AXIS_MIN), 1);
    EXPECT_EQ_INT(tk5_wear_axis_in_band(TK5_WEAR_AXIS_MAX), 1);
    EXPECT_EQ_INT(tk5_wear_axis_in_band((uint8_t)(TK5_WEAR_AXIS_MIN - 1u)), 0);
}

/* =========================================================================
 * 6f. Measure 0x032F + wear host helpers (Slice 3.3)
 * ========================================================================= */
static void test_sensors_measure_wear_host(void)
{
    EXPECT_EQ_INT(tk5_meas_cmd_ok(0u), 1);
    EXPECT_EQ_INT(tk5_meas_cmd_ok(1u), 1);
    EXPECT_EQ_INT(tk5_meas_cmd_ok(2u), 1);
    EXPECT_EQ_INT(tk5_meas_cmd_ok(3u), 0);

    EXPECT_EQ_INT(tk5_meas_soft_timer_cb_ok(0u), 0);
    EXPECT_EQ_INT(tk5_meas_soft_timer_cb_ok(1u), 1);
    EXPECT_EQ_INT(tk5_meas_soft_timer_period_ok(99u), 0);
    EXPECT_EQ_INT(tk5_meas_soft_timer_period_ok(100u), 1);

    EXPECT_EQ_U32(tk5_meas_mask_apply(0u, TK5_MEAS_TYPE_HR, 1), TK5_MEAS_MASK_HR);
    EXPECT_EQ_U32(tk5_meas_mask_apply(TK5_MEAS_MASK_HR, TK5_MEAS_TYPE_HR, 0), 0u);
    EXPECT_EQ_U32(tk5_meas_mask_apply(0u, 255u, 1), 0u);

    EXPECT_EQ_INT(tk5_sleep_wear_abandoned(0u), 0);
    EXPECT_EQ_INT(tk5_sleep_wear_abandoned(1u), 1);
    EXPECT_EQ_INT(tk5_charge_wear_failed(0u), 0);
    EXPECT_EQ_INT(tk5_charge_wear_failed(TK5_CHARGE_WEAR_FAIL_CODE), 1);
}

/* =========================================================================
 * 6g. LIVE TX framing + HR monitor (Slice 3.3)
 * ========================================================================= */
static void test_sensors_live_hrmon_host(void)
{
    uint8_t hdr[8];
    uint8_t pay[2];

    EXPECT_TRUE(tk5_live_ftype_name(TK5_LIVE_FTYPE_HR) != NULL);
    EXPECT_TRUE(tk5_live_ftype_name(TK5_LIVE_FTYPE_SPO2) != NULL);
    EXPECT_TRUE(tk5_live_ftype_name(TK5_LIVE_FTYPE_BP_HRV) != NULL);
    EXPECT_TRUE(tk5_live_ftype_name(TK5_LIVE_FTYPE_STRESS) != NULL);
    EXPECT_TRUE(tk5_live_ftype_name(0u) == NULL);

    EXPECT_EQ_INT(tk5_live_hdr_fill(NULL, 8u, 1u, 7u), -1);
    EXPECT_EQ_INT(tk5_live_hdr_fill(hdr, 3u, 1u, 7u), -1);
    memset(hdr, 0xff, sizeof(hdr));
    EXPECT_EQ_INT(tk5_live_hdr_fill(hdr, sizeof(hdr), 1u, (uint8_t)TK5_LIVE_LEN_HR), 0);
    EXPECT_EQ_U32(hdr[0], 6u);
    EXPECT_EQ_U32(hdr[1], 1u);
    EXPECT_EQ_U32(hdr[2], TK5_LIVE_LEN_HR);
    EXPECT_EQ_U32(hdr[3], 0u);

    EXPECT_EQ_INT(tk5_live_hr_ready_to_tx(30u, 0u), 0);
    EXPECT_EQ_INT(tk5_live_hr_ready_to_tx(31u, 0u), 1);
    EXPECT_EQ_INT(tk5_live_hr_ready_to_tx(80u, 2u), 1);
    EXPECT_EQ_INT(tk5_live_hr_ready_to_tx(80u, 3u), 0);

    tk5_hrmon_payload(1u, 15u, pay);
    EXPECT_EQ_U32(pay[0], 1u);
    EXPECT_EQ_U32(pay[1], 15u);
    tk5_hrmon_payload(0u, 5u, pay);
    EXPECT_EQ_U32(pay[0], 0u);
    EXPECT_EQ_U32(pay[1], 5u);

    EXPECT_EQ_U32(tk5_hrmon_apply_flags(0u, 1u) & TK5_SENSOR_HRMON_FLAG_BIT,
                  TK5_SENSOR_HRMON_FLAG_BIT);
    EXPECT_EQ_U32(tk5_hrmon_apply_flags(TK5_SENSOR_HRMON_FLAG_BIT, 0u) &
                      TK5_SENSOR_HRMON_FLAG_BIT,
                  0u);

    EXPECT_EQ_INT(tk5_spo2mon_unsupported_status(0u), 0);
    EXPECT_EQ_INT(tk5_spo2mon_unsupported_status(TK5_SENSOR_STATUS_UNSUPPORTED), 1);
}

/* =========================================================================
 * 7. Sleep Form Records, Nap Segments, Mid-Sleep Log (src/sleep/sleep_form.c)
 * ========================================================================= */
static void test_sleep_tags_records_and_midsleep(void)
{
    /* Stage enum constants */
    EXPECT_EQ_U32(TK5_SLEEP_STAGE_LIGHT, 2u);
    EXPECT_EQ_U32(TK5_SLEEP_STAGE_DEEP, 3u);
    EXPECT_EQ_U32(TK5_SLEEP_STAGE_REM, 4u);
    EXPECT_EQ_U32(TK5_SLEEP_STAGE_WAKE, 5u);
    EXPECT_EQ_U32(TK5_SLEEP_STAGE_END, 6u);

    /* Form tags F1..F4 <-> stage round-trip; Nap F5 is NOT a form tag */
    EXPECT_EQ_INT(tk5_sleep_is_valid_form_tag(0xF0u), 0);
    EXPECT_EQ_INT(tk5_sleep_is_valid_form_tag(0xF1u), 1);
    EXPECT_EQ_INT(tk5_sleep_is_valid_form_tag(0xF2u), 1);
    EXPECT_EQ_INT(tk5_sleep_is_valid_form_tag(0xF3u), 1);
    EXPECT_EQ_INT(tk5_sleep_is_valid_form_tag(0xF4u), 1);
    EXPECT_EQ_INT(tk5_sleep_is_valid_form_tag(0xF5u), 0);

    EXPECT_EQ_U32(tk5_sleep_form_tag_to_stage(TK5_SLEEP_FORM_TAG_DEEP), TK5_SLEEP_STAGE_DEEP);
    EXPECT_EQ_U32(tk5_sleep_form_tag_to_stage(TK5_SLEEP_FORM_TAG_LIGHT), TK5_SLEEP_STAGE_LIGHT);
    EXPECT_EQ_U32(tk5_sleep_form_tag_to_stage(TK5_SLEEP_FORM_TAG_REM), TK5_SLEEP_STAGE_REM);
    EXPECT_EQ_U32(tk5_sleep_form_tag_to_stage(TK5_SLEEP_FORM_TAG_AWAKE), TK5_SLEEP_STAGE_WAKE);
    EXPECT_EQ_U32(tk5_sleep_form_tag_to_stage(TK5_SLEEP_WIRE_STAGE_NAP), TK5_SLEEP_STAGE_NONE);
    EXPECT_EQ_U32(tk5_sleep_form_tag_to_stage(0x00u), TK5_SLEEP_STAGE_NONE);

    EXPECT_EQ_U32(tk5_sleep_stage_to_form_tag(TK5_SLEEP_STAGE_DEEP), TK5_SLEEP_FORM_TAG_DEEP);
    EXPECT_EQ_U32(tk5_sleep_stage_to_form_tag(TK5_SLEEP_STAGE_LIGHT), TK5_SLEEP_FORM_TAG_LIGHT);
    EXPECT_EQ_U32(tk5_sleep_stage_to_form_tag(TK5_SLEEP_STAGE_REM), TK5_SLEEP_FORM_TAG_REM);
    EXPECT_EQ_U32(tk5_sleep_stage_to_form_tag(TK5_SLEEP_STAGE_WAKE), TK5_SLEEP_FORM_TAG_AWAKE);
    EXPECT_EQ_U32(tk5_sleep_stage_to_form_tag(TK5_SLEEP_STAGE_END), 0u);
    EXPECT_EQ_U32(tk5_sleep_stage_to_form_tag(0u), 0u);

    /* 12B form record pack / unpack parity with fn_01e043c2 */
    tk5_sleep_form_record_t rec = {
        .tag = TK5_SLEEP_FORM_TAG_REM,
        .start_ts = 0x675F1234u,
        .duration_s = 0x00010203u
    };
    uint8_t raw12[TK5_SLEEP_FORM_REC_SIZE];
    EXPECT_EQ_INT(tk5_sleep_form_pack(raw12, &rec), 12);

    const uint8_t exp12[12] = {
        0x34, 0x12, 0xAA, 0x55, /* magic 0x55AA1234 LE */
        0xF3,                   /* REM tag */
        0x34, 0x12, 0x5F, 0x67, /* start_ts LE */
        0x03, 0x02, 0x01        /* duration_s u24 LE */
    };
    EXPECT_TRUE(memcmp(raw12, exp12, 12u) == 0);

    tk5_sleep_form_record_t out_rec;
    EXPECT_EQ_INT(tk5_sleep_form_unpack(raw12, &out_rec), 0);
    EXPECT_EQ_U32(out_rec.tag, TK5_SLEEP_FORM_TAG_REM);
    EXPECT_EQ_U32(out_rec.start_ts, 0x675F1234u);
    EXPECT_EQ_U32(out_rec.duration_s, 0x00010203u);

    /* Form pack/unpack rejection paths */
    tk5_sleep_form_record_t bad_nap = { TK5_SLEEP_WIRE_STAGE_NAP, 100u, 60u };
    EXPECT_TRUE(tk5_sleep_form_pack(raw12, &bad_nap) < 0);
    tk5_sleep_form_record_t bad_dur = { TK5_SLEEP_FORM_TAG_DEEP, 100u, 0x01000000u };
    EXPECT_TRUE(tk5_sleep_form_pack(raw12, &bad_dur) < 0);
    EXPECT_TRUE(tk5_sleep_form_pack(NULL, &rec) < 0);
    EXPECT_TRUE(tk5_sleep_form_pack(raw12, NULL) < 0);

    uint8_t bad_magic[12];
    memcpy(bad_magic, exp12, 12u);
    bad_magic[0] ^= 0xFFu;
    EXPECT_TRUE(tk5_sleep_form_unpack(bad_magic, &out_rec) < 0);

    uint8_t bad_tag12[12];
    memcpy(bad_tag12, exp12, 12u);
    bad_tag12[4] = TK5_SLEEP_WIRE_STAGE_NAP;
    EXPECT_TRUE(tk5_sleep_form_unpack(bad_tag12, &out_rec) < 0);
    EXPECT_TRUE(tk5_sleep_form_unpack(NULL, &out_rec) < 0);
    EXPECT_TRUE(tk5_sleep_form_unpack(exp12, NULL) < 0);

    /* 8B Nap F5 wire segment pack / unpack (.L_01e054f2) */
    uint8_t nap8[TK5_SLEEP_SEG_REC_SIZE];
    EXPECT_EQ_INT(tk5_sleep_nap_seg_pack(nap8, 0x11223344u, 0x00ABCDEFu), 8);
    const uint8_t exp_nap8[8] = {
        0xF5,
        0x44, 0x33, 0x22, 0x11,
        0xEF, 0xCD, 0xAB
    };
    EXPECT_TRUE(memcmp(nap8, exp_nap8, 8u) == 0);
    EXPECT_EQ_INT(tk5_sleep_seg_unpack(nap8, &out_rec), 0);
    EXPECT_EQ_U32(out_rec.tag, TK5_SLEEP_WIRE_STAGE_NAP);
    EXPECT_EQ_U32(out_rec.start_ts, 0x11223344u);
    EXPECT_EQ_U32(out_rec.duration_s, 0x00ABCDEFu);

    /* Nap/seg error paths */
    EXPECT_TRUE(tk5_sleep_nap_seg_pack(NULL, 0u, 0u) < 0);
    EXPECT_TRUE(tk5_sleep_nap_seg_pack(nap8, 0u, 0x01000000u) < 0);
    EXPECT_TRUE(tk5_sleep_seg_pack(nap8, 0xF6u, 0u, 10u) < 0);
    nap8[0] = 0xF0u;
    EXPECT_TRUE(tk5_sleep_seg_unpack(nap8, &out_rec) < 0);

    /* Mid-sleep "S:%u" USERLOG formatter for stages 2..6 */
    char logbuf[8];
    const char *exp_logs[5] = { "S:2", "S:3", "S:4", "S:5", "S:6" };
    for (uint8_t st = 2u; st <= 6u; ++st) {
        EXPECT_EQ_INT(tk5_sleep_is_midsleep_stage(st), 1);
        memset(logbuf, 'X', sizeof(logbuf));
        EXPECT_EQ_INT(tk5_sleep_format_midsleep_log(st, logbuf, 4u), 3);
        EXPECT_TRUE(strcmp(logbuf, exp_logs[st - 2u]) == 0);
        EXPECT_EQ_U32((uint8_t)logbuf[4], (uint8_t)'X'); /* no overrun */
    }

    /* Out-of-range stages return 0 and leave buffer untouched */
    const uint8_t skip_stages[4] = { 0u, 1u, 7u, 255u };
    for (size_t i = 0u; i < 4u; ++i) {
        EXPECT_EQ_INT(tk5_sleep_is_midsleep_stage(skip_stages[i]), 0);
        memcpy(logbuf, "KEEP", 5u);
        EXPECT_EQ_INT(tk5_sleep_format_midsleep_log(skip_stages[i], logbuf, sizeof(logbuf)), 0);
        EXPECT_TRUE(strcmp(logbuf, "KEEP") == 0);
    }

    /* Buffer too small / NULL */
    EXPECT_EQ_INT(tk5_sleep_format_midsleep_log(3u, NULL, 8u), -1);
    EXPECT_EQ_INT(tk5_sleep_format_midsleep_log(3u, logbuf, 0u), -1);
    EXPECT_EQ_INT(tk5_sleep_format_midsleep_log(3u, logbuf, 3u), -1);
}

/* =========================================================================
 * 7a. Algo registry bits (src/sleep/algo_reg.c — Slice 3.5)
 * ========================================================================= */
static void test_algo_reg_host(void)
{
    EXPECT_EQ_U32(tk5_algo_tick_cache(10u, 0u), 10u);
    EXPECT_EQ_U32(tk5_algo_tick_cache(10u, 7u), 7u);

    EXPECT_EQ_INT(tk5_algo_evt_known(TK5_ALGO_EVT_STEPS), 1);
    EXPECT_EQ_INT(tk5_algo_evt_known(TK5_ALGO_EVT_SLEEP), 1);
    EXPECT_EQ_INT(tk5_algo_evt_known(TK5_ALGO_EVT_BLE_FRAME), 1);
    EXPECT_EQ_INT(tk5_algo_evt_known(0u), 0);

    EXPECT_EQ_U32(tk5_algo_enable_bits(0u, TK5_ALGO_MASK_SLEEP), TK5_ALGO_MASK_SLEEP);
    EXPECT_EQ_U32(tk5_algo_disable_bits(TK5_ALGO_MASK_SLEEP | TK5_ALGO_MASK_BLE,
                                        TK5_ALGO_MASK_SLEEP),
                  TK5_ALGO_MASK_BLE);

    EXPECT_EQ_INT(tk5_algo_slot_valid(0u), 1);
    EXPECT_EQ_INT(tk5_algo_slot_valid(TK5_ALGO_SLOT_MAX - 1u), 1);
    EXPECT_EQ_INT(tk5_algo_slot_valid(TK5_ALGO_SLOT_MAX), 0);
}

/* =========================================================================
 * 7b. History stream / ftype map (src/storage/history.c — Slice 3.4)
 * ========================================================================= */
static void test_history_stream_host(void)
{
    EXPECT_EQ_U32(tk5_stream_record_bytes(TK5_STREAM_SPORT), TK5_HIST_SPORT_REC);
    EXPECT_EQ_U32(tk5_stream_record_bytes(TK5_STREAM_HEART), TK5_HIST_HEART_REC);
    EXPECT_EQ_U32(tk5_stream_record_bytes(TK5_STREAM_BLOOD), TK5_HIST_BLOOD_REC);
    EXPECT_EQ_U32(tk5_stream_record_bytes(TK5_STREAM_ALL), TK5_HIST_ALL_REC);
    EXPECT_EQ_U32(tk5_stream_record_bytes(TK5_STREAM_BODY), TK5_HIST_BODY_REC);
    EXPECT_EQ_U32(tk5_stream_record_bytes(TK5_STREAM_SLEEP), 0u);
    EXPECT_EQ_U32(tk5_stream_record_bytes(0xffu), 0u);

    EXPECT_TRUE(tk5_stream_name(TK5_STREAM_SPORT) != NULL);
    EXPECT_TRUE(tk5_stream_name(0xffu) == NULL);

    EXPECT_TRUE(tk5_history_name(TK5_HIST_FTYPE_SPORT) != NULL);
    EXPECT_TRUE(tk5_history_name(0u) == NULL);
    EXPECT_EQ_INT(tk5_history_stream_id(TK5_HIST_FTYPE_HEART), (int)TK5_STREAM_HEART);
    EXPECT_EQ_INT(tk5_history_stream_id(TK5_HIST_FTYPE_BODY), (int)TK5_STREAM_BODY);
    EXPECT_EQ_INT(tk5_history_stream_id(0u), -1);

    EXPECT_EQ_U32(tk5_orbit_day_total(100u, 200u), 200u);
    EXPECT_EQ_U32(tk5_orbit_day_total(300u, 200u), 300u);
    EXPECT_EQ_U32(tk5_orbit_day_total(150u, 150u), 150u);

    EXPECT_EQ_INT(tk5_body_record_count(0u), 0);
    EXPECT_EQ_INT(tk5_body_record_count(1904u), 68); /* Suite A */
    EXPECT_EQ_INT(tk5_body_record_count(27u), -1);

    EXPECT_EQ_U32(tk5_hist_enable_norm(0u), 0u);
    EXPECT_EQ_U32(tk5_hist_enable_norm(5u), 1u);
    EXPECT_EQ_U32(tk5_hist_clear_bit13(0x2000u), 0u);
    EXPECT_EQ_U32(tk5_hist_clear_bit13(0x2001u), 1u);
}

/* =========================================================================
 * 8. USERLOG Geometry (src/storage/userlog_geom.c)
 * ========================================================================= */
static void test_userlog_geometry(void)
{
    EXPECT_EQ_U32(tk5_userlog_seek_off(0u), 0u);
    EXPECT_EQ_U32(tk5_userlog_seek_off(1u), 64u);
    EXPECT_EQ_U32(tk5_userlog_seek_off(0x40u), 0x1000u);
    EXPECT_EQ_U32(tk5_userlog_seek_off(0x7Fu), 0x1FC0u);
    EXPECT_EQ_U32(tk5_userlog_seek_off(0x80u), 0x2000u);

    EXPECT_EQ_INT(tk5_userlog_needs_rotate(0u), 0);
    EXPECT_EQ_INT(tk5_userlog_needs_rotate(0x40u), 0);
    EXPECT_EQ_INT(tk5_userlog_needs_rotate(0x7Fu), 0);
    EXPECT_EQ_INT(tk5_userlog_needs_rotate(0x80u), 1);
    EXPECT_EQ_INT(tk5_userlog_needs_rotate(0x81u), 1);
    EXPECT_EQ_U32(tk5_userlog_after_rotate(), 0x40u);

    EXPECT_EQ_INT(tk5_userlog_payload_ok(0u), 1);
    EXPECT_EQ_INT(tk5_userlog_payload_ok(63u), 1);
    EXPECT_EQ_INT(tk5_userlog_payload_ok(64u), 0);
    EXPECT_EQ_U32(tk5_userlog_clamp_payload_len(0u), 0u);
    EXPECT_EQ_U32(tk5_userlog_clamp_payload_len(63u), 63u);
    EXPECT_EQ_U32(tk5_userlog_clamp_payload_len(64u), 63u);
    EXPECT_EQ_U32(tk5_userlog_clamp_payload_len(200u), 63u);

    EXPECT_EQ_INT(tk5_userlog_magic_ok(0x12345678u), 1);
    EXPECT_EQ_INT(tk5_userlog_magic_ok(0x78563412u), 0);
    EXPECT_EQ_INT(tk5_userlog_magic_ok(0u), 0);

    tk5_userlog_hdr_t h_ok = { TK5_USERLOG_MAGIC, 0x80u };
    tk5_userlog_hdr_t h_over = { TK5_USERLOG_MAGIC, 0x81u };
    tk5_userlog_hdr_t h_badm = { 0xDEADBEEFu, 10u };
    EXPECT_EQ_INT(tk5_userlog_hdr_valid(&h_ok), 1);
    EXPECT_EQ_INT(tk5_userlog_hdr_valid(&h_over), 0);
    EXPECT_EQ_INT(tk5_userlog_hdr_valid(&h_badm), 0);
    EXPECT_EQ_INT(tk5_userlog_hdr_valid(NULL), 0);

    /* Stock fn_01e343ac: v - slot264 + slot260 */
    EXPECT_EQ_U32(tk5_userlog_flash_remap(100u, 10u, 20u), 90u);
    EXPECT_EQ_U32(tk5_userlog_flash_remap(0u, 5u, 5u), 0u);
    EXPECT_EQ_U32(tk5_userlog_flash_remap(0x1000u, 0x200u, 0x100u), 0x1100u);

    /* Stock fn_01e023ae: OR bit6 */
    EXPECT_EQ_U32(tk5_userlog_or_flag64(0u), 64u);
    EXPECT_EQ_U32(tk5_userlog_or_flag64(1u), 65u);
    EXPECT_EQ_U32(tk5_userlog_or_flag64(64u), 64u);
    EXPECT_EQ_U32(tk5_userlog_or_flag64(0xFFu), 0xFFu);

    /* Stock fn_01e040ae: gate byte pass-through (0 = off) */
    EXPECT_EQ_U32(tk5_userlog_magic_gate_byte(0u), 0u);
    EXPECT_EQ_U32(tk5_userlog_magic_gate_byte(1u), 1u);
    EXPECT_EQ_U32(tk5_userlog_magic_gate_byte(0xAAu), 0xAAu);

    /* Stock fn_01e352e4 end = dst + remain */
    {
        char buf[8];
        EXPECT_EQ_U32((uintptr_t)tk5_userlog_fmt_end(buf, 0), (uintptr_t)buf);
        EXPECT_EQ_U32((uintptr_t)tk5_userlog_fmt_end(buf, 7), (uintptr_t)(buf + 7));
    }

    /* Stock fn_01e34f22 buf-put */
    {
        uint8_t mem[4] = {0};
        uint8_t *cur = mem;
        uint32_t end = (uint32_t)(uintptr_t)(mem + 2);

        EXPECT_EQ_U32(tk5_userlog_buf_put(NULL, end, 0xABu), 1u);
        EXPECT_EQ_U32(tk5_userlog_buf_put(&cur, 0u, 0x11u), 1u);
        EXPECT_EQ_U32(mem[0], 0x11u);
        EXPECT_EQ_U32((uintptr_t)cur, (uintptr_t)(mem + 1));
        EXPECT_EQ_U32(tk5_userlog_buf_put(&cur, end, 0x22u), 1u);
        EXPECT_EQ_U32(mem[1], 0x22u);
        EXPECT_EQ_U32(tk5_userlog_buf_put(&cur, end, 0x33u), 0u);
        EXPECT_EQ_U32(mem[2], 0u);
    }
}

/* =========================================================================
 * 9. RCSP Mutual Auth (src/ota/rcsp_auth_core.c)
 * ========================================================================= */
static void test_rcsp_auth_core(void)
{
    uint8_t buf[32];
    tk5_rcsp_auth_pkt_t pkt;

    /* 02 || "pass" reply builder */
    EXPECT_EQ_INT(tk5_rcsp_auth_build_pass_reply(buf, sizeof(buf)), 5);
    const uint8_t exp_pass[5] = { 0x02, 'p', 'a', 's', 's' };
    EXPECT_TRUE(memcmp(buf, exp_pass, 5u) == 0);
    EXPECT_EQ_INT(tk5_rcsp_auth_build_pass_reply(NULL, 5u), -1);
    EXPECT_EQ_INT(tk5_rcsp_auth_build_pass_reply(buf, 4u), -1);

    /* Type parser */
    EXPECT_EQ_INT(tk5_rcsp_auth_parse_type(exp_pass, 5u), TK5_RCSP_AUTH_PKT_PASS);
    const uint8_t t0 = 0u, t1 = 1u, t3 = 3u, tff = 0xFFu;
    EXPECT_EQ_INT(tk5_rcsp_auth_parse_type(&t0, 1u), TK5_RCSP_AUTH_PKT_CHALLENGE);
    EXPECT_EQ_INT(tk5_rcsp_auth_parse_type(&t1, 1u), TK5_RCSP_AUTH_PKT_RESPONSE);
    EXPECT_EQ_INT(tk5_rcsp_auth_parse_type(&t3, 1u), TK5_RCSP_AUTH_PKT_UNKNOWN);
    EXPECT_EQ_INT(tk5_rcsp_auth_parse_type(&tff, 1u), TK5_RCSP_AUTH_PKT_UNKNOWN);
    EXPECT_EQ_INT(tk5_rcsp_auth_parse_type(NULL, 1u), TK5_RCSP_AUTH_PKT_UNKNOWN);
    EXPECT_EQ_INT(tk5_rcsp_auth_parse_type(&t0, 0u), TK5_RCSP_AUTH_PKT_UNKNOWN);

    /* Challenge (type 0) & E1 native vector response (type 1) round-trip */
    const uint8_t chal16[16] = {
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
        0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F
    };
    const uint8_t e1_vec[16] = {
        0xE5, 0x80, 0x7E, 0x88, 0x7B, 0xDE, 0x07, 0x63,
        0x0B, 0x4D, 0x0E, 0x71, 0x5B, 0x3E, 0x89, 0x91
    };

    EXPECT_EQ_INT(tk5_rcsp_auth_build_challenge_pkt(buf, sizeof(buf), chal16), 17);
    EXPECT_EQ_INT(tk5_rcsp_auth_parse_pkt(buf, 17u, &pkt), 0);
    EXPECT_EQ_INT(pkt.type, TK5_RCSP_AUTH_PKT_CHALLENGE);
    EXPECT_EQ_U32((uint32_t)pkt.payload_len, 16u);
    EXPECT_TRUE(memcmp(pkt.payload, chal16, 16u) == 0);
    EXPECT_TRUE(tk5_rcsp_auth_parse_pkt(buf, 16u, &pkt) < 0); /* truncated */

    EXPECT_EQ_INT(tk5_rcsp_auth_build_response_pkt(buf, sizeof(buf), e1_vec), 17);
    EXPECT_EQ_INT(tk5_rcsp_auth_parse_pkt(buf, 17u, &pkt), 0);
    EXPECT_EQ_INT(pkt.type, TK5_RCSP_AUTH_PKT_RESPONSE);
    EXPECT_EQ_U32((uint32_t)pkt.payload_len, 16u);
    EXPECT_TRUE(memcmp(pkt.payload, e1_vec, 16u) == 0);
    EXPECT_TRUE(tk5_rcsp_auth_parse_pkt(buf, 16u, &pkt) < 0); /* truncated */

    /* Type 2 pass validation */
    EXPECT_EQ_INT(tk5_rcsp_auth_is_pass_payload(exp_pass + 1, 4u), 1);
    EXPECT_EQ_INT(tk5_rcsp_auth_is_pass_payload(exp_pass + 1, 3u), 0);
    EXPECT_EQ_INT(tk5_rcsp_auth_is_pass_payload(NULL, 4u), 0);
    EXPECT_EQ_INT(tk5_rcsp_auth_parse_pkt(exp_pass, 5u, &pkt), 0);
    EXPECT_EQ_INT(pkt.type, TK5_RCSP_AUTH_PKT_PASS);
    EXPECT_EQ_U32((uint32_t)pkt.payload_len, 4u);

    const uint8_t bad_pass[5] = { 0x02, 'f', 'a', 'i', 'l' };
    EXPECT_TRUE(tk5_rcsp_auth_parse_pkt(bad_pass, 5u, &pkt) < 0);
    EXPECT_TRUE(tk5_rcsp_auth_parse_pkt(exp_pass, 4u, &pkt) < 0);
    EXPECT_TRUE(tk5_rcsp_auth_parse_pkt(NULL, 5u, &pkt) < 0);
    EXPECT_TRUE(tk5_rcsp_auth_parse_pkt(exp_pass, 5u, NULL) < 0);

    EXPECT_EQ_INT(tk5_rcsp_auth_build_challenge_pkt(buf, 16u, chal16), -1);
    EXPECT_EQ_INT(tk5_rcsp_auth_build_challenge_pkt(buf, 17u, NULL), -1);
    EXPECT_EQ_INT(tk5_rcsp_auth_build_response_pkt(buf, 16u, e1_vec), -1);
    EXPECT_EQ_INT(tk5_rcsp_auth_build_response_pkt(buf, 17u, NULL), -1);
}

/* =========================================================================
 * 10. ADV restart policy (src/ble/advt.c — Slice 3.6)
 * ========================================================================= */
static void test_advt_policy_host(void)
{
    EXPECT_EQ_U32(tk5_advt_period_ms(), TK5_ADVT_PERIOD_MS);
    EXPECT_EQ_U32(tk5_adv_interval_raw(), TK5_ADV_INTERVAL_RAW);

    EXPECT_EQ_INT(tk5_adv_rescan_wait_ok(29u), 0);
    EXPECT_EQ_INT(tk5_adv_rescan_wait_ok(30u), 1);
    EXPECT_EQ_INT(tk5_adv_rescan_wait_ok(60u), 1);
    EXPECT_EQ_INT(tk5_adv_rescan_wait_ok(61u), 0);

    EXPECT_EQ_INT(tk5_adv_case_prompt(2u), 0);
    EXPECT_EQ_INT(tk5_adv_case_prompt(3u), 1);
    EXPECT_EQ_INT(tk5_adv_case_prompt(9u), 1);
}

int main(void)
{
    RUN_TEST(test_crc16_vectors_and_streaming);
    RUN_TEST(test_ycbt_frame_roundtrip_and_errors);
    RUN_TEST(test_ycbt_history_delete_guard);
    RUN_TEST(test_deviceinfo_magic_and_reply_parity);
    RUN_TEST(test_settime_pack_unpack_and_day_jump);
    RUN_TEST(test_getdevicelog_phase_and_framing);
    RUN_TEST(test_power_fuel_lut_and_filters);
    RUN_TEST(test_power_charge_delay_host);
    RUN_TEST(test_sensors_adc_host);
    RUN_TEST(test_sensors_i2c_host);
    RUN_TEST(test_sensors_led_meas_host);
    RUN_TEST(test_sensors_measure_wear_host);
    RUN_TEST(test_sensors_live_hrmon_host);
    RUN_TEST(test_sleep_tags_records_and_midsleep);
    RUN_TEST(test_algo_reg_host);
    RUN_TEST(test_history_stream_host);
    RUN_TEST(test_userlog_geometry);
    RUN_TEST(test_rcsp_auth_core);
    RUN_TEST(test_advt_policy_host);

    printf("SUMMARY: %d/%d passed\n", g_tests_run - g_tests_failed, g_tests_run);
    return (g_tests_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
