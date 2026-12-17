/* Phase 5 deterministic host simulation harness (ASan + UBSan).
 *
 * Exercises stateful multi-step TK5 scenarios natively on the host:
 *   1. Overnight 8-hour sleep session: stage transitions (NONE -> LIGHT ->
 *      DEEP -> REM -> WAKE -> LIGHT -> END), 12B on-disk form records (F1..F4),
 *      8B wire segments + afternoon Nap (F5), mid-sleep "S:2".."S:6" USERLOG
 *      formatting, and 128->64 record USERLOG ring-buffer rotation.
 *   2. Daytime PPG live-measurement lifecycle: 0x032F command/mask state
 *      machine, live HR/SpO2 YCBT frame encode + CRC16 validation + decode
 *      round-trip, and corruption detection.
 *   3. Battery fuel-gauge discharge + recharge curve: LUT -> EMA -> directional
 *      hysteresis monotonicity across a full 4.10V -> 3.30V -> 4.15V cycle.
 */
#include "tk5/power.h"
#include "tk5/sensors.h"
#include "tk5/sleep.h"
#include "tk5/storage.h"
#include "tk5/ycbt.h"

#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static void sim_overnight_sleep_and_userlog(void)
{
    const uint8_t stages[] = {
        TK5_SLEEP_STAGE_NONE,
        TK5_SLEEP_STAGE_LIGHT,
        TK5_SLEEP_STAGE_DEEP,
        TK5_SLEEP_STAGE_LIGHT,
        TK5_SLEEP_STAGE_REM,
        TK5_SLEEP_STAGE_WAKE,
        TK5_SLEEP_STAGE_LIGHT,
        TK5_SLEEP_STAGE_DEEP,
        TK5_SLEEP_STAGE_REM,
        TK5_SLEEP_STAGE_END,
    };
    const uint32_t durs_s[] = {
        0u, 1800u, 5400u, 1200u, 2700u, 600u, 3600u, 4200u, 3000u, 0u
    };

    uint8_t disk_forms[16][TK5_SLEEP_FORM_REC_SIZE];
    uint8_t wire_segs[16][TK5_SLEEP_SEG_REC_SIZE];
    size_t n_forms = 0u;
    size_t n_segs = 0u;
    uint32_t ts = 1765929600u; /* 2025-12-17 00:00:00 UTC */

    /* Simulate 128-record USERLOG ring journal with 64-record rotation. */
    tk5_userlog_hdr_t ul = { TK5_USERLOG_MAGIC, 124u };
    uint32_t rotations = 0u;
    char log_buf[8];

    assert(tk5_userlog_hdr_valid(&ul));
    for (size_t i = 0u; i < sizeof(stages) / sizeof(stages[0]); ++i) {
        uint8_t st = stages[i];
        int log_rc = tk5_sleep_format_midsleep_log(st, log_buf, sizeof(log_buf));
        if (st == TK5_SLEEP_STAGE_NONE) {
            assert(log_rc == 0);
        } else {
            assert(log_rc == 3);
            assert(log_buf[0] == 'S' && log_buf[1] == ':' && log_buf[2] == (char)('0' + st));
            assert(tk5_userlog_payload_ok((uint32_t)log_rc));
            assert(tk5_userlog_seek_off(ul.count) == ul.count * TK5_USERLOG_RECORD_BYTES);
            ul.count++;
            if (tk5_userlog_needs_rotate(ul.count)) {
                ul.count = tk5_userlog_after_rotate();
                rotations++;
            }
            assert(tk5_userlog_hdr_valid(&ul));
        }

        uint8_t tag = tk5_sleep_stage_to_form_tag(st);
        if (tag != 0u) {
            tk5_sleep_form_record_t rec = { tag, ts, durs_s[i] };
            assert(tk5_sleep_form_pack(disk_forms[n_forms], &rec) == (int)TK5_SLEEP_FORM_REC_SIZE);

            tk5_sleep_form_record_t back;
            assert(tk5_sleep_form_unpack(disk_forms[n_forms], &back) == 0);
            assert(back.tag == tag && back.start_ts == ts && back.duration_s == durs_s[i]);
            assert(tk5_sleep_form_tag_to_stage(back.tag) == st);

            assert(tk5_sleep_seg_pack(wire_segs[n_segs], tag, ts, durs_s[i]) == (int)TK5_SLEEP_SEG_REC_SIZE);
            n_forms++;
            n_segs++;
            ts += durs_s[i];
        }
    }
    assert(n_forms == 8u);
    assert(n_segs == 8u);
    assert(rotations == 1u);
    assert(ul.count == TK5_USERLOG_ROTATE_TO + 5u);

    /* Afternoon Nap (0xF5 wire segment only — rejected by 12B form packer). */
    assert(tk5_sleep_nap_seg_pack(wire_segs[n_segs], ts + 28800u, 2400u) == (int)TK5_SLEEP_SEG_REC_SIZE);
    tk5_sleep_form_record_t nap_back;
    assert(tk5_sleep_seg_unpack(wire_segs[n_segs], &nap_back) == 0);
    assert(nap_back.tag == TK5_SLEEP_WIRE_STAGE_NAP && nap_back.duration_s == 2400u);
    assert(!tk5_sleep_is_valid_form_tag(TK5_SLEEP_WIRE_STAGE_NAP));
}

static void sim_ppg_live_measure_and_wear_fsm(void)
{
    uint16_t mask = 0u;

    /* 1. Arm HR + SpO2 live measurement via 0x032F commands. */
    assert(tk5_meas_cmd_ok((uint32_t)TK5_MEAS_CMD_START));
    assert(tk5_meas_cmd_ok((uint32_t)TK5_MEAS_CMD_CONTINUOUS));
    assert(!tk5_meas_cmd_ok(3u));
    assert(tk5_meas_soft_timer_period_ok(1000u));
    assert(!tk5_meas_soft_timer_period_ok(50u));

    mask = tk5_meas_mask_apply(mask, (uint8_t)TK5_MEAS_TYPE_HR, 1);
    mask = tk5_meas_mask_apply(mask, (uint8_t)TK5_MEAS_TYPE_SPO2, 1);
    assert((mask & TK5_MEAS_MASK_HR) != 0u);
    assert((mask & TK5_MEAS_MASK_SPO2) != 0u);

    /* 2. Build a YCBT live HR frame (0x0601) and validate CRC16 + decode round-trip. */
    const uint8_t payload[4] = { 72u, 98u, 118u, 76u }; /* HR=72, SpO2=98, SBP=118, DBP=76 */
    uint8_t frame[32];
    int flen = tk5_ycbt_frame_encode(frame, sizeof(frame), 0x0601u, payload, sizeof(payload));
    assert(flen == (int)(TK5_YCBT_FRAME_OVERHEAD + sizeof(payload)));
    assert(tk5_ycbt_frame_validate_crc(frame, (size_t)flen) == 1);

    tk5_ycbt_frame_t dec;
    assert(tk5_ycbt_frame_decode(frame, (size_t)flen, &dec) == TK5_YCBT_OK);
    assert(dec.ftype == 0x0601u && dec.payload_len == sizeof(payload));
    assert(memcmp(dec.payload, payload, sizeof(payload)) == 0);

    /* Corrupting a single payload byte must fail CRC verification and decode. */
    frame[5] ^= 0x01u;
    assert(tk5_ycbt_frame_validate_crc(frame, (size_t)flen) == 0);
    assert(tk5_ycbt_frame_decode(frame, (size_t)flen, &dec) == TK5_YCBT_ERR_BAD_CRC);

    /* 3. Disarm HR; SpO2 stays armed until explicitly stopped. */
    mask = tk5_meas_mask_apply(mask, (uint8_t)TK5_MEAS_TYPE_HR, 0);
    assert((mask & TK5_MEAS_MASK_HR) == 0u);
    assert((mask & TK5_MEAS_MASK_SPO2) != 0u);
    mask = tk5_meas_mask_apply(mask, (uint8_t)TK5_MEAS_TYPE_SPO2, 0);
    assert(mask == 0u);
}

static void sim_battery_discharge_and_charge_cycle(void)
{
    /* Full discharge curve 410 (4.10V) -> 330 (3.30V) in 50 mV steps. */
    uint8_t prev_pct = 100u;
    uint32_t ema_mv = 410u;
    for (uint32_t mv = 410u; mv >= 330u; mv -= 5u) {
        ema_mv = tk5_power_ema_step(ema_mv, mv, 1u, 4u);
        uint8_t lut_pct = tk5_power_pct_from_mv(ema_mv);
        uint8_t shown = tk5_power_hysteresis_step(prev_pct, lut_pct, 0u /* discharging */);
        assert(shown <= prev_pct);
        prev_pct = shown;
    }
    assert(prev_pct <= 25u);

    /* Charging curve 335 -> 415: displayed percentage must be monotonically non-decreasing. */
    for (uint32_t mv = 335u; mv <= 415u; mv += 5u) {
        ema_mv = tk5_power_ema_step(ema_mv, mv, 1u, 4u);
        uint8_t lut_pct = tk5_power_pct_from_mv(ema_mv);
        uint8_t shown = tk5_power_hysteresis_step(prev_pct, lut_pct, 1u /* charging */);
        assert(shown >= prev_pct);
        prev_pct = shown;
    }
    assert(prev_pct >= 85u);
}

int main(void)
{
    sim_overnight_sleep_and_userlog();
    sim_ppg_live_measure_and_wear_fsm();
    sim_battery_discharge_and_charge_cycle();
    printf("SIM SUMMARY: 3/3 stateful scenarios passed\n");
    return 0;
}
