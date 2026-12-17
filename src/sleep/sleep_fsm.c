/* TK5 Sleep-Stage State Machine (fn_01e22000 + absorbed epilogue fn_01e23bea).
 *
 * Hand-lifted from verified q32s instruction disassembly of
 * asm/reloc/10_text1_tu00.S (lines 59529..62073, 0x01e22000..0x01e23bf5),
 * retiring the legacy Ghidra "poison" skip permanently per docs/ROADMAP.md
 * Slice 3.5.
 *
 * Exact stock 1.20 parity:
 *   - Wear/time gate & session startup / teardown
 *   - Time-of-day sleep-window classification (night vs day config tables)
 *   - Per-sample 3-axis ACC FIR filtering (fn_01e16f24) & sliding-window mean
 *   - 60-second stillness / posture check, periodic HR probe, and pre-sleep FSM
 *   - 6-stage sleep FSM (1=Init, 2=Light, 3=Deep, 4=REM, 5=BriefAwake, 6=LongAwake)
 *   - Sub-interval sustained-motion wake-out detector
 */

#include <stddef.h>
#include <stdint.h>

#include "ac632n/rom_api.h"
#include "tk5/fw_api.h"
#include "tk5/ram_layout.h"
#include "tk5/sleep.h"

#ifndef TK5_HOST_TEST

typedef uint64_t tk5_u32x2;

/* Soft-float, math, and sleep/IMU helpers */
extern uint32_t  fn_01e16f24(uint32_t *fir, uint32_t f32);
extern void      fn_01e21940(void *ctx_ptr);
extern void      fn_01e2196e(void);
extern void      fn_01e21b7e(const char *fmt, ...);
extern uint32_t  fn_01e21bbc(void);
extern uint32_t  fn_01e21f10(uint32_t ts);
extern uint32_t  fn_01e21f7e(uint32_t ts);
extern uint32_t  fn_01e21f82(uint32_t ts);
extern uint32_t  fn_01e2a982(uint32_t v);
extern uint32_t  fn_01e2a99e(void);
extern int32_t   fn_01e2b032(uint32_t a, uint32_t b);
extern int32_t   fn_01e2b08e(uint32_t a, uint32_t b);
extern int32_t   fn_01e2b092(uint32_t a, uint32_t b);
extern uint32_t  fn_01e2b3c2(uint32_t a, uint32_t b);
extern int32_t   fn_01e2b57c(uint32_t f32);
extern uint32_t  fn_01e2b602(uint32_t i32);
extern uint32_t  fn_01e2b95c(uint32_t a, uint32_t b);
extern tk5_u32x2 fn_01e2bcca(uint32_t f32);
extern uint32_t  fn_01e2bd84(uint32_t u32);


#define RD8(p, off)   (*(const uint8_t *)((const uint8_t *)(p) + (off)))
#define WR8(p, off,v) (*(uint8_t *)((uint8_t *)(p) + (off)) = (uint8_t)(v))
#define RD16U(p, off) (*(const uint16_t *)((const uint8_t *)(p) + (off)))
#define RD16S(p, off) (*(const int16_t *)((const uint8_t *)(p) + (off)))
#define WR16(p, off,v)(*(uint16_t *)((uint8_t *)(p) + (off)) = (uint16_t)(v))
#define RD32(p, off)  (*(const uint32_t *)((const uint8_t *)(p) + (off)))
#define WR32(p, off,v)(*(uint32_t *)((uint8_t *)(p) + (off)) = (uint32_t)(v))
#define RDPTR(p, off) (*(void *const *)((const uint8_t *)(p) + (off)))

/* IEEE-754 single-precision bit constants (passed directly to soft-float ABI) */
#define TK5_F32_5_0    0x40A00000u /* 5.0f */
#define TK5_F32_10_0   0x41200000u /* 10.0f */
#define TK5_F32_25_0   0x41C80000u /* 25.0f */
#define TK5_F32_30_0   0x41F00000u /* 30.0f */
#define TK5_F32_100_0  0x42C80000u /* 100.0f */

/* Sleep root context (g_ram_3ab0) field offsets */
#define ROOT_OFF_SLP_PTR        236u
#define ROOT_OFF_REARM_PENDING  240u
#define ROOT_OFF_REARM_TS       244u
#define ROOT_OFF_SESSION_ACTIVE 256u

/* Sleep FSM state struct (slp = root->slp_ptr) key field offsets */
#define SLP_OFF_HOST_OPS        0u
#define SLP_OFF_WEAR_OPS        4u
#define SLP_OFF_GET_TS          8u
#define SLP_OFF_EVT_CB          28u
#define SLP_OFF_SAMPLE_RATE_F32 76u
#define SLP_OFF_STAGE_MIN       82u
#define SLP_OFF_STAGE_START_TS  88u
#define SLP_OFF_SESSION_START   92u
#define SLP_OFF_WINDOW_TS       100u
#define SLP_OFF_LAST_PROBE_TS   160u
#define SLP_OFF_LAST_SAMPLE_TS  164u
#define SLP_OFF_INACTIVITY_MIN  168u
#define SLP_OFF_PROBE_COUNT     210u
#define SLP_OFF_WEAR_ACCUM      212u
#define SLP_OFF_WEAR_MODE       216u
#define SLP_OFF_REARM_FLAG      234u
#define SLP_OFF_LIVE_STAGE      235u
#define SLP_OFF_IN_SLEEP        236u
#define SLP_OFF_ABORT_FLAG      237u
#define SLP_OFF_HR_PROBE_ARMED  238u

typedef uint32_t (*fn_u32_v_t)(void);
typedef uint32_t (*fn_u32_p8_t)(uint8_t *);
typedef void     (*fn_evt_cb_t)(uint32_t evt, uint32_t t1, uint32_t t2);
typedef void     (*fn_msg_cb_t)(uint32_t id, void *msg);

static void sleep_reset_3cb0_hr_state(void)
{
    uint8_t *g = g_ram_3cb0;
    WR16(g, 364u, 0u);
    WR32(g, 368u, 3u);
    WR16(g, 366u, 0u);
    WR32(g, 372u, 3u);
}

static void sleep_emit_cb(const uint8_t *slp, uint32_t evt, uint32_t t1, uint32_t t2)
{
    fn_evt_cb_t cb = (fn_evt_cb_t)RDPTR(slp, SLP_OFF_EVT_CB);
    cb(evt, t1, t2);
}

static void sleep_end_with_evt1_evt3(uint8_t *root, uint8_t *slp, uint32_t t_end)
{
    uint32_t t88 = RD32(slp, SLP_OFF_STAGE_START_TS);
    if ((t_end - t88) >= 60u) {
        sleep_emit_cb(slp, 1u, t88, t_end);
        slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
        sleep_emit_cb(slp, 3u, t_end, t_end);
    } else {
        sleep_emit_cb(slp, 3u, t88, t88);
    }
}

static void sleep_end_with_evt1_t100_evt3(uint8_t *root, uint8_t *slp, uint32_t t100)
{
    uint32_t t88 = RD32(slp, SLP_OFF_STAGE_START_TS);
    if ((t100 - t88) >= 60u) {
        sleep_emit_cb(slp, 1u, t88, t100);
        slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
        uint32_t t_cur = RD32(slp, SLP_OFF_WINDOW_TS);
        sleep_emit_cb(slp, 3u, t_cur, t_cur);
    } else {
        sleep_emit_cb(slp, 3u, t88, t88);
    }
}

static void sleep_send_probe(uint8_t *slp, uint32_t now, uint32_t *msg_buf,
                             uint32_t code0, uint32_t code3, int reset_3cb0)
{
    msg_buf[0] = code0;
    msg_buf[3] = code3;
    if (reset_3cb0) {
        uint8_t *g = g_ram_3cb0;
        WR32(g, 368u, 3u);
        WR16(g, 364u, 0u);
        WR8(slp, SLP_OFF_HR_PROBE_ARMED, 1u);
    }
    WR32(slp, SLP_OFF_LAST_PROBE_TS, now);
    WR16(slp, SLP_OFF_PROBE_COUNT, (uint16_t)(RD16U(slp, SLP_OFF_PROBE_COUNT) + 1u));
    uint8_t *h0 = (uint8_t *)RDPTR(slp, SLP_OFF_HOST_OPS);
    fn_msg_cb_t cb16 = (fn_msg_cb_t)RDPTR(h0, 16u);
    cb16(8u, msg_buf);
}

static void sleep_abort_and_rearm(uint8_t *root, const char *fmt, uint32_t now)
{
    tk5_sleep_log_printf(fmt);
    fn_01e2196e();
    uint8_t *slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
    WR8(slp, SLP_OFF_REARM_FLAG, 1u);
    WR8(root, ROOT_OFF_REARM_PENDING, 1u);
    WR32(root, ROOT_OFF_REARM_TS, now);
}

static void sleep_stage_inactivity_abort(uint8_t *root, uint8_t *slp, uint32_t t100,
                                         const char *fmt)
{
    sleep_end_with_evt1_t100_evt3(root, slp, t100);
    slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
    tk5_sleep_log_printf(fmt, (uint32_t)RD16U(slp, SLP_OFF_INACTIVITY_MIN));
    fn_01e2196e();
    slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
    WR8(slp, SLP_OFF_ABORT_FLAG, 1u);
}

uint32_t fn_01e22000(void *arg0, void *arg1)
{
    uint8_t *root = g_ram_3ab0;
    uint8_t *slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
    uint8_t *batch = (uint8_t *)arg1;
    uint32_t msg_buf[11];

    fn_u32_v_t get_ts = (fn_u32_v_t)RDPTR(slp, SLP_OFF_GET_TS);
    uint32_t now = get_ts();
    slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);

    if (RD8(root, ROOT_OFF_SESSION_ACTIVE) == 0u) {
        uint8_t *ops = (uint8_t *)RDPTR(slp, SLP_OFF_WEAR_OPS);
        if (((fn_u32_v_t)RDPTR(ops, 8u))() == 0u)
            return 0u;
        if (fn_01e21f10(now) == 0u)
            return 0u;

        slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
        uint32_t mode = RD32(slp, SLP_OFF_WEAR_MODE);
        int do_3cb0_check = 0;

        if ((uint32_t)(mode - 1u) < 2u) {
            uint8_t sp159 = 0u;
            uint8_t *ops2 = (uint8_t *)RDPTR(slp, SLP_OFF_WEAR_OPS);
            uint32_t res = ((fn_u32_p8_t)RDPTR(ops2, 12u))(&sp159);
            if (sp159 == 0u) {
                do_3cb0_check = 1;
            } else {
                if (res == 0u) {
                    /* Absorbed fn_01e23bea epilogue */
                    WR16(RDPTR(root, ROOT_OFF_SLP_PTR), 212u, 0u);
                    return 0u;
                }
                slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
                uint16_t cnt = (uint16_t)(RD16U(slp, SLP_OFF_WEAR_ACCUM) + RD32(batch, 0u));
                WR16(slp, SLP_OFF_WEAR_ACCUM, cnt);
                uint32_t cnt_f = tk5_u32_to_f32((uint32_t)cnt);
                uint32_t lim_f = tk5_f32_mul(RD32(slp, SLP_OFF_SAMPLE_RATE_F32), TK5_F32_10_0); /* 10.0f */
                if (tk5_f32_cmp_le(cnt_f, lim_f) >= 0) {
                    WR16(slp, SLP_OFF_WEAR_ACCUM, 0u);
                    WR8(root, ROOT_OFF_SESSION_ACTIVE, 1u);
                }
            }
        } else if (mode == 0u || mode == 3u) {
            do_3cb0_check = 1;
        } else {
            WR8(root, ROOT_OFF_SESSION_ACTIVE, 1u);
            goto start_session;
        }

        if (do_3cb0_check) {
            uint8_t *g = g_ram_3cb0;
            uint32_t dt = now - RD32(g, 356u);
            if (RD16U(g, 364u) != 0u && RD32(g, 368u) == 0u && dt <= 19u) {
                WR8(root, ROOT_OFF_SESSION_ACTIVE, 1u);
                msg_buf[0] = 11u;
                msg_buf[3] = 64u;
                WR32(g, 368u, 3u);
                WR16(g, 364u, 0u);
                ((fn_msg_cb_t)RDPTR(arg0, 16u))(8u, msg_buf);
            } else if (dt >= 86401u) {
                WR32(g, 356u, now);
            } else if (dt >= 61u) {
                WR32(g, 356u, now);
                msg_buf[0] = 10u;
                msg_buf[3] = 64u;
                WR32(g, 368u, 3u);
                WR16(g, 364u, 0u);
                ((fn_msg_cb_t)RDPTR(arg0, 16u))(8u, msg_buf);
            }
        }

        if (RD8(root, ROOT_OFF_SESSION_ACTIVE) == 0u)
            return 0u;
        slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);

    start_session:
        WR32(slp, SLP_OFF_LAST_SAMPLE_TS, now);
        uint32_t t0 = ((fn_u32_v_t)RDPTR(RDPTR(arg0, 8u), 28u))();
        slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
        WR32(slp, SLP_OFF_SESSION_START, t0);
        WR32(slp, SLP_OFF_LAST_PROBE_TS, t0);
        fn_01e21940(arg0);
    } else {
        uint32_t last_ts = RD32(slp, SLP_OFF_LAST_SAMPLE_TS);
        int time_jump = 0;
        if (now >= last_ts) {
            if ((now - last_ts) >= 61u) {
                tk5_sleep_log_printf("exit sleep because time change");
                time_jump = 1;
            }
        } else {
            if ((last_ts - now) >= 61u) {
                tk5_sleep_log_printf("exit on time change: %d", (uint32_t)RD8(slp, SLP_OFF_LIVE_STAGE));
                time_jump = 1;
            }
        }

        if (time_jump) {
            slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
            if (RD8(slp, SLP_OFF_IN_SLEEP) != 0u) {
                uint32_t t164 = RD32(slp, SLP_OFF_LAST_SAMPLE_TS);
                sleep_emit_cb(slp, 3u, t164, t164);
            }
            fn_01e2196e();
            WR8(root, ROOT_OFF_SESSION_ACTIVE, 0u);
            return 0u;
        }

        WR32(slp, SLP_OFF_LAST_SAMPLE_TS, now);
        uint32_t r4 = 0u;
        uint8_t sp67 = 0u;
        uint8_t *ops = (uint8_t *)RDPTR(slp, SLP_OFF_WEAR_OPS);
        fn_u32_p8_t cb12 = (fn_u32_p8_t)RDPTR(ops, 12u);
        if (cb12 != NULL) {
            r4 = cb12(&sp67);
            ops = (uint8_t *)RDPTR(RDPTR(root, ROOT_OFF_SLP_PTR), 4u);
        }
        uint32_t worn = ((fn_u32_v_t)RDPTR(ops, 8u))();
        slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);

        int wear_ok = 0;
        if (worn != 0u) {
            uint32_t mode = RD32(slp, SLP_OFF_WEAR_MODE);
            if (mode <= 4u && (((1u << mode) & 25u) != 0u)) {
                wear_ok = 1;
            } else if (((sp67 == 0u ? 1u : 0u) | r4) != 0u) {
                wear_ok = 1;
            }
        }

        if (wear_ok) {
            WR16(slp, SLP_OFF_WEAR_ACCUM, 0u);
        } else {
            uint16_t cnt = (uint16_t)(RD16U(slp, SLP_OFF_WEAR_ACCUM) + RD32(batch, 0u));
            WR16(slp, SLP_OFF_WEAR_ACCUM, cnt);
            uint32_t cnt_f = tk5_u32_to_f32((uint32_t)cnt);
            uint32_t lim_f = tk5_f32_mul(RD32(slp, SLP_OFF_SAMPLE_RATE_F32), TK5_F32_5_0); /* 5.0f */
            if (tk5_f32_cmp_gt(cnt_f, lim_f) >= 1) {
                if (RD8(slp, SLP_OFF_IN_SLEEP) != 0u) {
                    tk5_sleep_log_printf("exit on wear off: %d", (uint32_t)RD8(slp, SLP_OFF_LIVE_STAGE));
                    slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
                    uint32_t t88 = RD32(slp, SLP_OFF_STAGE_START_TS);
                    sleep_emit_cb(slp, 3u, t88, t88);
                    slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
                }
                WR16(slp, SLP_OFF_WEAR_ACCUM, 0u);
                fn_01e2196e();
                WR8(root, ROOT_OFF_SESSION_ACTIVE, 0u);
                return 0u;
            }
        }

        if (fn_01e21f10(now) == 0u && RD8(slp, SLP_OFF_IN_SLEEP) == 0u) {
            fn_01e2196e();
            WR8(root, ROOT_OFF_SESSION_ACTIVE, 0u);
            return 0u;
        }
        fn_u32_v_t cb4 = (fn_u32_v_t)RDPTR(RDPTR(slp, SLP_OFF_WEAR_OPS), 4u);
        if (cb4 != NULL && cb4() != 0u)
            return 0u;
    }

    /* Precompute time-of-day fields and sleep-window flags */
    uint32_t tod = now % 86400u;
    uint32_t rem3600 = now % 3600u;
    uint32_t hour = tod / 3600u;
    uint32_t min = rem3600 / 60u;
    uint32_t sec = rem3600 % 60u;

    uint32_t w_sp32 = (tod + 4294898896u) >> 4;
    uint32_t w_sp28 = (tod - 25200u) >> 4;
    uint32_t w_sp24 = (tod + 4294916896u) >> 4;

    uint8_t *acc_holder = (uint8_t *)RDPTR(batch, 4u);
    const int16_t *samples = (const int16_t *)RDPTR(acc_holder, 0u);

    for (uint32_t idx = 0u; idx < RD32(batch, 0u); idx++, samples += 3) {
        WR32(root, 252u, RD32(root, 252u) + 1u);
        slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
        WR32(slp, 180u, RD32(slp, 180u) + 1u);

        uint32_t f_a = (w_sp32 > 674u) ? 1u : 0u;
        uint32_t f_b = (w_sp28 > 1124u) ? 1u : 0u;
        uint32_t f_c = (w_sp24 > 1124u) ? 1u : 0u;
        uint32_t night_flag = f_a & f_b & f_c;
        uint32_t cfg_idx = night_flag ^ 1u;

        /* 3-axis ACC FIR filtering */
        int32_t fx = tk5_f32_to_i32(
            fn_01e16f24((uint32_t *)RDPTR(slp, 16u), tk5_i32_to_f32((uint32_t)(int32_t)samples[0])));
        slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
        int32_t fy = tk5_f32_to_i32(
            fn_01e16f24((uint32_t *)RDPTR(slp, 20u), tk5_i32_to_f32((uint32_t)(int32_t)samples[1])));
        slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
        int32_t fz = tk5_f32_to_i32(
            fn_01e16f24((uint32_t *)RDPTR(slp, 24u), tk5_i32_to_f32((uint32_t)(int32_t)samples[2])));
        slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);

        uint32_t prev_t = RD32(slp, 104u);
        if (prev_t == 0u) {
            WR16(slp, 56u, fx);
            WR16(slp, 58u, fy);
            WR16(slp, 60u, fz);
            WR16(slp, 62u, fx);
            WR16(slp, 64u, fy);
            WR16(slp, 66u, fz);
            WR32(slp, 104u, now);
            WR16(slp, 68u, fx);
            WR16(slp, 70u, fy);
            WR16(slp, 72u, fz);
        } else if (now > prev_t) {
            WR32(slp, 108u, RD32(slp, 108u) + (now - prev_t));
            WR32(slp, 104u, now);
        } else if (now < prev_t) {
            continue;
        }

        /* Instantaneous motion detection against sliding average */
        uint16_t cool = RD16U(slp, 130u);
        if (cool != 0u) {
            WR16(slp, 130u, (uint16_t)(cool - 1u));
        } else {
            uint32_t dx = tk5_i32_abs((uint32_t)(fx - (int32_t)RD16S(slp, 56u)));
            uint32_t dy = tk5_i32_abs((uint32_t)(fy - (int32_t)RD16S(RDPTR(root, ROOT_OFF_SLP_PTR), 58u)));
            uint32_t dz = tk5_i32_abs((uint32_t)(fz - (int32_t)RD16S(RDPTR(root, ROOT_OFF_SLP_PTR), 60u)));
            uint32_t dz_f = tk5_i32_to_f32(dz);
            slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
            const uint8_t *cfg = (const uint8_t *)RDPTR(slp, 12u);
            uint32_t thr_f = tk5_u32_to_f32((uint32_t)cfg[38u + cfg_idx]);
            int32_t cmp_z = tk5_f32_cmp_le(dz_f, thr_f);
            uint32_t dx_f = tk5_i32_to_f32(dx);
            uint32_t dy_f = tk5_i32_to_f32(dy);

            if (cmp_z >= 0 || tk5_f32_cmp_le(dx_f, thr_f) >= 0 || tk5_f32_cmp_le(dy_f, thr_f) >= 0) {
                WR8(slp, 232u, 1u);
                WR16(slp, 116u, (uint16_t)(RD16U(slp, 116u) + 1u));
                WR16(slp, SLP_OFF_STAGE_MIN, (uint16_t)(RD16U(slp, SLP_OFF_STAGE_MIN) + 1u));
                uint32_t w86 = RD16U(slp, 86u);
                WR16(slp, 130u, (uint16_t)(w86 / 3u));
                uint32_t s180 = RD32(slp, 180u);
                uint32_t c198 = 1u;
                if ((s180 - RD32(slp, 112u)) < w86)
                    c198 = (uint32_t)(uint16_t)(RD16U(slp, 198u) + 1u);
                WR16(slp, 198u, c198);
                if (c198 > RD16U(slp, 204u))
                    WR16(slp, 204u, c198);
                WR32(slp, 112u, s180);
            } else {
                uint32_t s180 = RD32(slp, 180u);
                if ((s180 - RD32(slp, 112u)) >= RD16U(slp, 86u)) {
                    WR16(slp, 198u, 0u);
                    WR32(slp, 112u, s180);
                }
            }
        }

        /* Circular buffer moving average (cap = h[slp+48], head = h[slp+50], len = h[slp+52]) */
        int32_t sum_x = (int32_t)RD32(slp, 32u) + fx;
        int32_t sum_y = (int32_t)RD32(slp, 36u) + fy;
        int32_t sum_z = (int32_t)RD32(slp, 40u) + fz;
        WR32(slp, 32u, (uint32_t)sum_x);
        WR32(slp, 36u, (uint32_t)sum_y);
        WR32(slp, 40u, (uint32_t)sum_z);

        uint16_t ring_len = RD16U(slp, 52u);
        uint16_t ring_cap = RD16U(slp, 48u);
        int16_t *ring = (int16_t *)RDPTR(slp, 44u);
        if (ring_len < ring_cap) {
            WR16(slp, 52u, (uint16_t)(ring_len + 1u));
            int16_t *slot = ring + (uint32_t)ring_len * 3u;
            slot[0] = (int16_t)fx;
            slot[1] = (int16_t)fy;
            slot[2] = (int16_t)fz;
        } else {
            uint16_t head = RD16U(slp, 50u);
            int16_t *slot = ring + (uint32_t)head * 3u;
            sum_x -= (int32_t)slot[0];
            sum_y -= (int32_t)slot[1];
            sum_z -= (int32_t)slot[2];
            WR32(slp, 32u, (uint32_t)sum_x);
            WR32(slp, 36u, (uint32_t)sum_y);
            WR32(slp, 40u, (uint32_t)sum_z);
            slot[0] = (int16_t)fx;
            slot[1] = (int16_t)fy;
            slot[2] = (int16_t)fz;
            uint16_t next_head = (uint16_t)(head + 1u);
            if (next_head >= RD16U(slp, 48u))
                next_head = 0u;
            WR16(slp, 50u, next_head);
        }

        int32_t avg_len = (int32_t)(uint32_t)RD16U(slp, 52u);
        int16_t avg_x = (int16_t)((int32_t)RD32(slp, 32u) / avg_len);
        int16_t avg_y = (int16_t)((int32_t)RD32(slp, 36u) / avg_len);
        int16_t avg_z = (int16_t)((int32_t)RD32(slp, 40u) / avg_len);
        WR16(slp, 56u, avg_x);
        WR16(slp, 58u, avg_y);
        WR16(slp, 60u, avg_z);

        /* 60-second tick: stillness probe + pre-sleep state machine */
        if ((now - RD32(slp, SLP_OFF_SESSION_START)) >= 60u) {
            if (RD8(slp, SLP_OFF_HR_PROBE_ARMED) != 0u) {
                WR8(slp, SLP_OFF_HR_PROBE_ARMED, 0u);
                uint8_t *g = g_ram_3cb0;
                uint32_t mode = RD32(slp, SLP_OFF_WEAR_MODE);
                int trig = 0;
                if (RD32(g, 368u) != 0u && (mode == 0u || mode == 3u))
                    trig = 1;
                else if (RD32(g, 372u) != 0u && mode != 0u && mode != 3u)
                    trig = 1;

                if (trig && RD16U(g, 364u) <= 1u) {
                    sleep_send_probe(slp, now, msg_buf, 10u, 2120u, 0);
                    slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
                    avg_x = RD16S(slp, 56u);
                }
            }

            /* Posture delta check against previous 1-min mean (slp+62..66) */
            int posture_moved = 0;
            uint32_t dpx = tk5_i32_abs((uint32_t)((int32_t)RD16S(slp, 62u) - (int32_t)avg_x));
            uint8_t *slp_cur = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
            uint32_t pthr = RD16U(RDPTR(slp_cur, 12u), 42u);
            if ((int32_t)dpx > (int32_t)pthr) {
                posture_moved = 1;
            } else {
                uint32_t dpy = tk5_i32_abs(
                    (uint32_t)((int32_t)RD16S(slp, 64u) - (int32_t)RD16S(slp, 58u)));
                slp_cur = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
                pthr = RD16U(RDPTR(slp_cur, 12u), 42u);
                if ((int32_t)dpy > (int32_t)pthr) {
                    posture_moved = 1;
                } else {
                    uint32_t dpz = tk5_i32_abs(
                        (uint32_t)((int32_t)RD16S(slp, 66u) - (int32_t)RD16S(slp, 60u)));
                    slp_cur = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
                    pthr = RD16U(RDPTR(slp_cur, 12u), 42u);
                    if ((int32_t)dpz > (int32_t)pthr)
                        posture_moved = 1;
                }
            }

            if (posture_moved) {
                WR16(slp_cur, 168u, 0u);
                rom_memcpy(slp_cur + 62u, slp_cur + 56u, 6u);
            } else {
                uint16_t still_min = (uint16_t)(RD16U(slp_cur, 168u) + 1u);
                WR16(slp_cur, 168u, still_min);
                if (RD8(slp_cur, 237u) == 0u) {
                    uint32_t mode = RD32(slp_cur, 216u);
                    int long_win = (mode == 0u || mode == 3u) ? 1 : 0;
                    uint32_t probe_sec = long_win ? 1200u : 600u;
                    uint32_t elapsed = now - RD32(slp_cur, 160u);
                    if (elapsed >= probe_sec) {
                        uint32_t still_lim = long_win ? 20u : 10u;
                        if ((uint32_t)still_min <= still_lim ||
                            (still_min != 0u && ((uint32_t)still_min % 30u) == 0u)) {
                            sleep_send_probe(slp_cur, now, msg_buf, 10u, 2120u, 1);
                        }
                    } else {
                        uint32_t early_min = night_flag ? 7u : 4u;
                        if (elapsed >= early_min * 60u && (uint32_t)still_min == early_min) {
                            sleep_send_probe(slp_cur, now, msg_buf, 10u, 2120u, 1);
                        }
                    }
                }
            }

            /* 1-minute activity counters & pre-sleep FSM */
            slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
            uint32_t sub_act = RD16U(slp, 80u);
            uint16_t tot_act = (uint16_t)(RD16U(slp, 118u) + sub_act);
            WR16(slp, 118u, tot_act);

            if (sub_act >= 21u) {
                WR16(slp, 172u, (uint16_t)(RD16U(slp, 172u) + 1u));
                WR32(slp, 136u, RD32(slp, 136u) + 1u);
            } else {
                WR16(slp, 172u, 0u);
                if (sub_act != 0u || RD16U(slp, 116u) != 0u)
                    WR32(slp, 136u, RD32(slp, 136u) + 1u);
            }

            WR32(slp, SLP_OFF_SESSION_START, now);
            uint8_t pre_state = RD8(slp, SLP_OFF_REARM_FLAG);

            if (pre_state == 2u) {
                const uint8_t *cfg = (const uint8_t *)RDPTR(slp, 12u) + cfg_idx;
                uint32_t prev_sub = RD16U(slp, 122u);
                uint32_t pair_act = prev_sub + sub_act;
                uint32_t hi_cnt = RD16U(slp, 124u);

                if (pair_act < cfg[8u]) {
                    hi_cnt = 0u;
                    WR16(slp, 124u, 0u);
                    uint8_t stg = RD8(slp, SLP_OFF_LIVE_STAGE);
                    if (stg == 0u) {
                        if (pair_act < cfg[20u])
                            WR16(slp, 128u, (uint16_t)(RD16U(slp, 128u) + 1u));
                    } else if (stg == 6u) {
                        WR16(slp, 134u, (uint16_t)(RD16U(slp, 134u) + 1u));
                    }
                } else {
                    hi_cnt = (uint16_t)(hi_cnt + 1u);
                    WR16(slp, 124u, hi_cnt);
                    WR16(slp, 134u, 0u);
                    if (sub_act >= cfg[30u] || pair_act >= cfg[32u]) {
                        if (RD8(slp, SLP_OFF_LIVE_STAGE) >= 2u)
                            sleep_end_with_evt1_evt3(root, slp, now);
                        sleep_abort_and_rearm(root, "Force end high activity!", now);
                        continue;
                    }
                }

                if ((uint32_t)(uint16_t)hi_cnt >= cfg[10u] && RD8(slp, SLP_OFF_LIVE_STAGE) != 1u) {
                    if (RD8(slp, SLP_OFF_LIVE_STAGE) == 0u) {
                        tk5_sleep_log_printf("ASLEEP -> AWAKE: %02d:%02d:%02d", hour, min, sec);
                        uint8_t *s2 = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
                        WR8(s2, 234u, 1u);
                        WR32(s2, 108u, 0u);
                        WR16(s2, 134u, 0u);
                        WR16(s2, 126u, 0u);
                        WR16(s2, 124u, 0u);
                        WR16(s2, 118u, 0u);
                        WR16(s2, 128u, 0u);
                    } else {
                        sleep_end_with_evt1_evt3(root, slp, now);
                        sleep_abort_and_rearm(root, "Force end multi low activity!", now);
                        continue;
                    }
                }
            } else if (pre_state == 1u) {
                if (fn_01e21f7e(now) != 0u) {
                    tk5_sleep_log_printf("Awake exit because operate device");
                    fn_01e2196e();
                    WR8(RDPTR(root, ROOT_OFF_SLP_PTR), 234u, 1u);
                    continue;
                }
                if (fn_01e21f82(now) == 0u) {
                    tk5_sleep_log_printf("Wear off on AWAKE!");
                    fn_01e2196e();
                    sleep_reset_3cb0_hr_state();
                    WR8(RDPTR(root, ROOT_OFF_SLP_PTR), 237u, 1u);
                    continue;
                }

                const uint8_t *cfg = (const uint8_t *)RDPTR(slp, 12u) + cfg_idx;
                uint32_t pair_act = RD16U(slp, 122u) + sub_act;
                uint32_t pair_mot = RD16U(slp, 116u) + RD16U(slp, 120u);
                uint16_t quiet_mins;
                if (pair_act > cfg[4u] || pair_mot > cfg[4u]) {
                    quiet_mins = 0u;
                    WR16(slp, 126u, 0u);
                    WR32(slp, 108u, 0u);
                    WR16(slp, 118u, 0u);
                    WR16(slp, SLP_OFF_STAGE_MIN, 0u);
                    WR16(slp, 128u, 0u);
                } else {
                    if (pair_act < cfg[20u])
                        WR16(slp, 128u, (uint16_t)(RD16U(slp, 128u) + 1u));
                    quiet_mins = (uint16_t)(RD16U(slp, 126u) + 1u);
                    WR16(slp, 126u, quiet_mins);
                }

                if ((uint32_t)quiet_mins >= cfg[6u]) {
                    uint32_t pct_f = tk5_f32_add(
                        tk5_f32_mul(tk5_u32_to_f32((uint32_t)RD16U(slp, 128u)), TK5_F32_100_0 /*100.0f*/),
                        tk5_u32_to_f32((uint32_t)quiet_mins));
                    if (tk5_f32_cmp_gt(pct_f, tk5_u32_to_f32((uint32_t)cfg[12u])) >= 1) {
                        tk5_sleep_log_printf("Awake->Asleep: %02d:%02d:%02d", hour, min, sec);
                        uint8_t *s2 = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
                        WR8(s2, 234u, 2u);
                        WR16(s2, 126u, 0u);
                        WR16(s2, 82u, 0u);
                        WR16(s2, 118u, 0u);
                        WR32(s2, 136u, 0u);
                    } else if (tk5_f32_cmp_ge(pct_f, tk5_u32_to_f32((uint32_t)cfg[16u])) < 0) {
                        WR16(slp, 126u, 0u);
                        WR32(slp, 108u, 0u);
                        WR16(slp, 118u, 0u);
                        WR16(slp, SLP_OFF_STAGE_MIN, 0u);
                        WR16(slp, 128u, 0u);
                        tk5_sleep_log_printf("Active goto ASLEEP");
                    }
                }
            } else {
                /* pre_state == 0 (or other) */
                uint8_t b237 = RD8(slp, SLP_OFF_ABORT_FLAG);
                if (b237 == 0u && fn_01e21f82(now) == 0u) {
                    tk5_sleep_log_printf("BIO: Wear off!");
                    fn_01e2196e();
                    sleep_reset_3cb0_hr_state();
                    WR8(RDPTR(root, ROOT_OFF_SLP_PTR), 237u, 1u);
                    continue;
                }
                if (fn_01e21f7e(now) != 0u) {
                    fn_01e2196e();
                    WR8(RDPTR(root, ROOT_OFF_SLP_PTR), 234u, 1u);
                    tk5_sleep_log_printf("Reset on operate device");
                } else if (b237 != 0u) {
                    int keep_clear = 0;
                    if (sub_act != 0u && RD16U(slp, SLP_OFF_STAGE_MIN) != 0u && RD16U(slp, SLP_OFF_INACTIVITY_MIN) == 0u) {
                        const uint8_t *cfg = (const uint8_t *)RDPTR(slp, 12u) + cfg_idx;
                        if (RD16U(slp, 192u) > 5u || RD16U(slp, 194u) > 5u ||
                            (uint32_t)(RD16U(slp, 116u) + RD16U(slp, 120u)) > 20u ||
                            (RD16U(slp, 122u) + sub_act) >= cfg[2u]) {
                            WR8(slp, SLP_OFF_ABORT_FLAG, 0u);
                            sleep_reset_3cb0_hr_state();
                            WR16(slp, 126u, 0u);
                            WR16(slp, SLP_OFF_STAGE_MIN, 0u);
                            WR32(slp, 136u, 0u);
                            WR8(slp, SLP_OFF_REARM_FLAG, 1u);
                            tk5_sleep_log_printf("Device wear on now!");
                            slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
                        }
                        keep_clear = 1;
                    }
                    if (!keep_clear)
                        WR16(slp, SLP_OFF_STAGE_MIN, 0u);
                    WR32(slp, 108u, 0u);
                    WR16(slp, 126u, 0u);
                    WR16(slp, 118u, 0u);
                } else {
                    const uint8_t *cfg_base = (const uint8_t *)RDPTR(slp, 12u);
                    const uint8_t *cfg = cfg_base + cfg_idx;
                    uint32_t pair_act = RD16U(slp, 122u) + sub_act;
                    if (pair_act < cfg[20u])
                        WR16(slp, 128u, (uint16_t)(RD16U(slp, 128u) + 1u));

                    if (pair_act >= cfg[2u] || RD16U(slp, SLP_OFF_STAGE_MIN) >= 11u) {
                        tk5_sleep_log_printf("AWAKE...");
                        uint8_t *s2 = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
                        WR8(s2, 234u, 1u);
                        WR8(root, ROOT_OFF_REARM_PENDING, 0u);
                        WR32(s2, 108u, 0u);
                        WR16(s2, 126u, 0u);
                        WR16(s2, 118u, 0u);
                        WR16(s2, 82u, 0u);
                        WR32(s2, 136u, 0u);
                        WR16(s2, 128u, 0u);
                    } else {
                        const uint8_t *cfg_h = cfg_base + (cfg_idx << 1);
                        uint32_t dur108 = RD32(slp, 108u);
                        if (dur108 >= RD16U(cfg_h, 34u)) {
                            uint32_t still_thr = night_flag ? 60u : 30u;
                            uint32_t still_cur = RD16U(slp, SLP_OFF_INACTIVITY_MIN);
                            if (still_cur >= still_thr && tot_act <= 3u) {
                                WR8(slp, SLP_OFF_ABORT_FLAG, 1u);
                                WR32(slp, 108u, 0u);
                                WR16(slp, SLP_OFF_STAGE_MIN, 0u);
                                WR32(slp, 136u, 0u);
                                tk5_sleep_log_printf("Wear off bl fixed!");
                            } else {
                                uint32_t pct_f = tk5_f32_add(
                                    tk5_f32_mul(tk5_u32_to_f32((uint32_t)RD16U(slp, 128u)),
                                                TK5_F32_100_0 /* 100.0f */),
                                    tk5_u32_to_f32(dur108 / 60u));
                                if (tk5_f32_cmp_gt(pct_f, tk5_u32_to_f32((uint32_t)cfg[14u])) >= 1) {
                                    int enter_cand = 1;
                                    if (RD32(slp, 136u) <= 2u && sub_act == 0u &&
                                        tot_act <= 3u && still_cur > 4u)
                                        enter_cand = 0;
                                    if (enter_cand) {
                                        tk5_sleep_log_printf("Enter ASLEEP: %02d:%02d:%02d", hour, min, sec);
                                        uint8_t *s2 = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
                                        WR8(s2, 234u, 2u);
                                        WR8(root, ROOT_OFF_REARM_PENDING, 0u);
                                        WR16(s2, 124u, 0u);
                                        WR16(s2, 82u, 0u);
                                        WR32(s2, 136u, 0u);
                                    }
                                } else if (tk5_f32_cmp_ge(pct_f, tk5_u32_to_f32((uint32_t)cfg[18u])) < 0) {
                                    WR8(slp, SLP_OFF_REARM_FLAG, 1u);
                                    WR8(root, ROOT_OFF_REARM_PENDING, 0u);
                                    WR32(slp, 108u, 0u);
                                    WR16(slp, 124u, 0u);
                                    WR16(slp, 126u, 0u);
                                    WR16(slp, SLP_OFF_STAGE_MIN, 0u);
                                    WR32(slp, 136u, 0u);
                                    WR16(slp, 128u, 0u);
                                    tk5_sleep_log_printf("Cont move on Ready!");
                                } else if (dur108 >= RD16U(cfg_h, 48u)) {
                                    tk5_sleep_log_printf("Not wear on ENTER ASLEEP");
                                    uint8_t *s2 = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
                                    WR32(s2, 108u, 0u);
                                    WR32(s2, 136u, 0u);
                                    WR16(s2, 118u, 0u);
                                    WR8(s2, 237u, 1u);
                                }
                            }
                        }
                    }
                }
            }

            /* Rotate 1-minute activity counters */
            slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
            WR16(slp, 120u, RD16U(slp, 116u));
            WR16(slp, 122u, RD16U(slp, 80u));
            WR16(slp, 80u, 0u);
            WR16(slp, 116u, 0u);
            WR16(slp, 208u, 0u);
            WR32(slp, 200u, fn_01e21bbc());
            WR16(slp, 204u, 0u);
        }

        /* Active sleep-stage FSM (stage = b[slp + 235]) */
        uint8_t stage = RD8(slp, SLP_OFF_LIVE_STAGE);
        int run_cand_check = 0;

        if (stage == 0u) {
            if (RD8(slp, SLP_OFF_REARM_FLAG) == 2u && fn_01e21f7e(now) != 0u) {
                fn_01e2196e();
                WR8(RDPTR(root, ROOT_OFF_SLP_PTR), 234u, 1u);
                continue;
            }
            run_cand_check = 1;
        } else {
            uint32_t f7e = fn_01e21f7e(now);
            uint32_t f82 = fn_01e21f82(now);
            if (f7e != 0u || f82 == 0u) {
                /* Window exit while sleeping */
                if (stage == 1u) {
                    uint32_t dur108 = RD32(slp, 108u);
                    if (dur108 >= 7201u) {
                        tk5_sleep_log_printf("Save unknown sleep");
                        uint8_t *s2 = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
                        uint32_t start_t = now - RD32(s2, 108u);
                        sleep_emit_cb(s2, 1u, start_t, now);
                        s2 = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
                        sleep_emit_cb(s2, 3u, now, now);
                    }
                } else if (f7e != 0u) {
                    sleep_end_with_evt1_evt3(root, slp, now);
                } else {
                    sleep_end_with_evt1_t100_evt3(root, slp, RD32(slp, SLP_OFF_WINDOW_TS));
                }

                const char *tag = (fn_01e21f82(now) != 0u) ? "Operate device" : "Wear off";
                tk5_sleep_log_printf("%s!  %02d:%02d:%02d", tag, hour, min, sec);
                fn_01e2196e();
                uint8_t *s2 = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
                if (f82 == 0u) {
                    WR8(s2, 237u, 1u);
                    sleep_reset_3cb0_hr_state();
                }
                WR8(s2, 234u, 1u);
                WR8(root, ROOT_OFF_REARM_PENDING, 1u);
                WR32(root, ROOT_OFF_REARM_TS, now);
                continue;
            }

            switch (stage) {
            case 1u:
                if (RD16U(slp, SLP_OFF_STAGE_MIN) != 0u) {
                    WR16(slp, SLP_OFF_STAGE_MIN, 0u);
                    const uint8_t *cfg = (const uint8_t *)RDPTR(slp, 12u);
                    uint32_t t88 = RD32(slp, SLP_OFF_STAGE_START_TS);
                    if ((int32_t)(now - t88) >= (int32_t)RD16U(cfg, 44u + (cfg_idx << 1))) {
                        tk5_sleep_log_printf("Wait START timeout!  %02d:%02d:%02d", hour, min, sec);
                        fn_01e2196e();
                        WR8(RDPTR(root, ROOT_OFF_SLP_PTR), 237u, 1u);
                        continue;
                    }
                    int32_t dt = (int32_t)(now - RD32(slp, SLP_OFF_WINDOW_TS));
                    uint32_t s176 = RD32(slp, 176u);
                    if (s176 == 0u) {
                        s176 = RD32(slp, 180u);
                        WR32(slp, 176u, s176);
                    }
                    uint32_t burst_f = 0u;
                    if (dt > 4) {
                        if (dt >= 61)
                            WR16(slp, 140u, (uint16_t)(RD16U(slp, 140u) + 1u));
                        WR16(slp, 132u, 0u);
                        WR32(slp, 176u, 0u);
                        WR16(slp, 206u, 0u);
                    } else {
                        if (dt >= 1)
                            WR16(slp, 132u, (uint16_t)(RD16U(slp, 132u) + 1u));
                        uint32_t s180 = RD32(slp, 180u);
                        uint16_t acc206 = (uint16_t)((s180 - s176) + RD16U(slp, 206u));
                        WR16(slp, 206u, acc206);
                        WR32(slp, 176u, s180);
                        burst_f = tk5_u32_to_f32((uint32_t)acc206);
                    }

                    uint32_t thr_m = night_flag ? 15u : 12u;
                    uint32_t thr_b = night_flag ? 25u : 20u;
                    uint32_t thr_s = night_flag ? TK5_F32_30_0 /* 30.0f */
                                                : TK5_F32_25_0 /* 25.0f */;
                    uint32_t m192 = RD16U(slp, 192u);
                    if (m192 > thr_m || RD16U(slp, 194u) > thr_m ||
                        RD16U(slp, 132u) > thr_b ||
                        tk5_f32_cmp_gt(tk5_f32_add(burst_f, RD32(slp, SLP_OFF_SAMPLE_RATE_F32)), thr_s) >= 1) {
                        uint32_t cfg0 = cfg[cfg_idx];
                        tk5_u32x2 d = tk5_f32_to_f64(tk5_f32_add(burst_f, RD32(slp, SLP_OFF_SAMPLE_RATE_F32)));
                        tk5_sleep_log_printf("Cnst move! %d %dS %.1fS", (uint32_t)RD16U(slp, 132u),
                                    cfg0 * m192, (uint32_t)d, (uint32_t)(d >> 32));
                        fn_01e2196e();
                        uint8_t *s2 = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
                        WR8(s2, 234u, 1u);
                        WR8(root, ROOT_OFF_REARM_PENDING, 1u);
                        WR32(root, ROOT_OFF_REARM_TS, now);
                        continue;
                    }

                    if (RD16U(slp, 140u) >= 2u) {
                        sleep_emit_cb(slp, 1u, t88, now);
                        tk5_sleep_log_printf("START->LIGHT: %02d:%02d:%02d", hour, min, sec);
                        slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
                        WR32(slp, SLP_OFF_STAGE_START_TS, now);
                        WR8(slp, SLP_OFF_LIVE_STAGE, 2u);
                        WR16(slp, 140u, 0u);
                        WR16(slp, 142u, 0u);
                        WR16(slp, 144u, 0u);
                        WR16(slp, 148u, 0u);
                        WR16(slp, 132u, 0u);
                        WR16(slp, 118u, 0u);
                        WR32(slp, 176u, 0u);
                        WR16(slp, 206u, 0u);
                    }
                    WR32(slp, SLP_OFF_WINDOW_TS, now);
                } else {
                    uint32_t t100 = RD32(slp, SLP_OFF_WINDOW_TS);
                    uint32_t lim = RD16U(RDPTR(slp, 12u), 48u + (cfg_idx << 1));
                    if ((now > t100 && (now - t100) >= lim) ||
                        RD16U(slp, SLP_OFF_INACTIVITY_MIN) >= (lim / 60u)) {
                        tk5_sleep_log_printf("START: Maybe not wear! %d");
                        fn_01e2196e();
                        WR8(RDPTR(root, ROOT_OFF_SLP_PTR), 237u, 1u);
                        continue;
                    }
                }
                break;

            case 2u:
                if (RD16U(slp, SLP_OFF_STAGE_MIN) != 0u) {
                    WR16(slp, SLP_OFF_STAGE_MIN, 0u);
                    int32_t dt = (int32_t)(now - RD32(slp, SLP_OFF_WINDOW_TS));
                    if (dt > 2) {
                        WR16(slp, 142u, 0u);
                        if (dt >= 181)
                            WR16(slp, 144u, (uint16_t)(RD16U(slp, 144u) + 1u));
                        else
                            WR16(slp, 144u, 0u);
                    } else if (dt >= 1) {
                        WR16(slp, 142u, (uint16_t)(RD16U(slp, 142u) + 1u));
                    }

                    if ((uint32_t)(dt - 51) <= 129u)
                        WR16(slp, 148u, (uint16_t)(RD16U(slp, 148u) + 1u));
                    else if (dt >= 3)
                        WR16(slp, 148u, 0u);

                    uint32_t thr2 = night_flag ? 10u : 9u;
                    if (RD16U(slp, 142u) > thr2 || RD16U(slp, 194u) > 5u ||
                        RD16U(slp, 192u) >= 6u) {
                        tk5_sleep_log_printf("LIGHT->WAKE: %02d:%02d:%02d", hour, min, sec);
                        slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
                        sleep_emit_cb(slp, 1u, RD32(slp, SLP_OFF_STAGE_START_TS), now);
                        slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
                        WR32(slp, SLP_OFF_STAGE_START_TS, now);
                        WR8(slp, SLP_OFF_LIVE_STAGE, 5u);
                        WR16(slp, 142u, 0u);
                        WR16(slp, 144u, 0u);
                        WR16(slp, 148u, 0u);
                        WR16(slp, 152u, 0u);
                        WR16(slp, 154u, 0u);
                        WR16(slp, 118u, 0u);
                    } else if (RD16U(slp, 144u) >= 2u) {
                        tk5_sleep_log_printf("LIGHT->DEEP: %02d:%02d:%02d", hour, min, sec);
                        slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
                        sleep_emit_cb(slp, 1u, RD32(slp, SLP_OFF_STAGE_START_TS), now);
                        slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
                        WR32(slp, SLP_OFF_STAGE_START_TS, now);
                        WR8(slp, SLP_OFF_LIVE_STAGE, 3u);
                        WR16(slp, 142u, 0u);
                        WR16(slp, 144u, 0u);
                        WR16(slp, 148u, 0u);
                        WR16(slp, 146u, 0u);
                        WR16(slp, 118u, 0u);
                    } else if (RD16U(slp, 148u) >= 2u) {
                        tk5_sleep_log_printf("LIGHT->REM: %02d:%02d:%02d", hour, min, sec);
                        slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
                        sleep_emit_cb(slp, 1u, RD32(slp, SLP_OFF_STAGE_START_TS), now);
                        slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
                        WR32(slp, SLP_OFF_STAGE_START_TS, now);
                        WR8(slp, SLP_OFF_LIVE_STAGE, 4u);
                        WR16(slp, 142u, 0u);
                        WR16(slp, 144u, 0u);
                        WR16(slp, 148u, 0u);
                        WR16(slp, 150u, 0u);
                        WR16(slp, 118u, 0u);
                    }
                    WR32(slp, SLP_OFF_WINDOW_TS, now);
                } else {
                    uint32_t t100 = RD32(slp, SLP_OFF_WINDOW_TS);
                    uint32_t lim = RD16U(RDPTR(slp, 12u), 48u + (cfg_idx << 1));
                    if ((now > t100 && (now - t100) >= lim) ||
                        RD16U(slp, SLP_OFF_INACTIVITY_MIN) >= (lim / 60u)) {
                        sleep_stage_inactivity_abort(root, slp, t100, "LIGHT: Maybe not wear %d");
                        continue;
                    }
                }
                break;

            case 3u:
                if (RD16U(slp, SLP_OFF_STAGE_MIN) != 0u) {
                    WR16(slp, SLP_OFF_STAGE_MIN, 0u);
                    uint16_t cnt146 = RD16U(slp, 146u);
                    if ((int32_t)(now - RD32(slp, SLP_OFF_WINDOW_TS)) >= 1) {
                        cnt146 = (uint16_t)(cnt146 + 1u);
                        WR16(slp, 146u, cnt146);
                    }
                    int do_tr = (cnt146 > 14u);
                    if (!do_tr) {
                        uint32_t dt88 = now - RD32(slp, SLP_OFF_STAGE_START_TS);
                        uint32_t rnd_thr = (uint32_t)((((int32_t)fn_01e2a99e() % 6) * 60) + 600);
                        slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
                        if (dt88 > rnd_thr)
                            do_tr = 1;
                    }
                    if (do_tr) {
                        uint32_t t88 = RD32(slp, SLP_OFF_STAGE_START_TS);
                        if ((now - t88) >= 60u) {
                            sleep_emit_cb(slp, 2u, t88, now);
                            WR32(RDPTR(root, ROOT_OFF_SLP_PTR), 88u, now);
                        }
                        tk5_sleep_log_printf("DEEP->REM: %02d:%02d:%02d", hour, min, sec);
                        slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
                        WR8(slp, SLP_OFF_LIVE_STAGE, 4u);
                        WR16(slp, 118u, 0u);
                    }
                    WR32(slp, SLP_OFF_WINDOW_TS, now);
                } else {
                    uint32_t t100 = RD32(slp, SLP_OFF_WINDOW_TS);
                    uint32_t lim = RD16U(RDPTR(slp, 12u), 48u + (cfg_idx << 1));
                    if ((now > t100 && (now - t100) >= lim) ||
                        RD16U(slp, SLP_OFF_INACTIVITY_MIN) >= (lim / 60u)) {
                        sleep_stage_inactivity_abort(root, slp, t100, "DEEP: Maybe not wear! %d");
                        continue;
                    }
                }
                break;

            case 4u:
                if (RD16U(slp, SLP_OFF_STAGE_MIN) != 0u) {
                    WR16(slp, SLP_OFF_STAGE_MIN, 0u);
                    uint16_t cnt150 = RD16U(slp, 150u);
                    if ((int32_t)(now - RD32(slp, SLP_OFF_WINDOW_TS)) >= 1) {
                        cnt150 = (uint16_t)(cnt150 + 1u);
                        WR16(slp, 150u, cnt150);
                    }
                    int do_tr = (cnt150 > 12u);
                    if (!do_tr) {
                        uint32_t dt88 = now - RD32(slp, SLP_OFF_STAGE_START_TS);
                        uint32_t rnd_thr = (uint32_t)((((int32_t)fn_01e2a99e() % 6) * 60) + 600);
                        slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
                        if (dt88 > rnd_thr)
                            do_tr = 1;
                    }
                    if (do_tr) {
                        uint32_t t88 = RD32(slp, SLP_OFF_STAGE_START_TS);
                        if ((now - t88) >= 61u) {
                            sleep_emit_cb(slp, 5u, t88, now);
                            WR32(RDPTR(root, ROOT_OFF_SLP_PTR), 88u, now);
                        }
                        tk5_sleep_log_printf("REM->LIGHT: %02d:%02d:%02d", hour, min, sec);
                        slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
                        WR8(slp, SLP_OFF_LIVE_STAGE, 2u);
                        WR16(slp, 118u, 0u);
                    }
                    WR32(slp, SLP_OFF_WINDOW_TS, now);
                } else {
                    uint32_t t100 = RD32(slp, SLP_OFF_WINDOW_TS);
                    uint32_t lim = RD16U(RDPTR(slp, 12u), 48u + (cfg_idx << 1));
                    if ((now > t100 && (now - t100) >= lim) ||
                        RD16U(slp, SLP_OFF_INACTIVITY_MIN) >= (lim / 60u)) {
                        sleep_stage_inactivity_abort(root, slp, t100, "REM: Maybe not wear! %d");
                        continue;
                    }
                }
                break;

            case 5u:
                if (RD16U(slp, SLP_OFF_STAGE_MIN) != 0u) {
                    WR16(slp, SLP_OFF_STAGE_MIN, 0u);
                    uint32_t t100 = RD32(slp, SLP_OFF_WINDOW_TS);
                    int32_t dt = (int32_t)(now - t100);
                    uint16_t cnt152 = RD16U(slp, 152u);
                    if (dt > 4) {
                        cnt152 = 0u;
                        WR16(slp, 152u, 0u);
                        WR16(slp, 154u, (uint16_t)(RD16U(slp, 154u) + 1u));
                        if (dt >= 120) {
                            WR16(slp, 154u, 0u);
                            uint32_t t88 = RD32(slp, SLP_OFF_STAGE_START_TS);
                            if ((t100 - t88) >= 60u) {
                                sleep_emit_cb(slp, 5u, t88, t100);
                                uint8_t *s2 = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
                                WR32(s2, 88u, RD32(s2, 100u));
                            }
                            tk5_sleep_log_printf("AWAKE->LIGHT(Long): %02d:%02d:%02d", hour, min, sec);
                            slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
                            WR8(slp, SLP_OFF_LIVE_STAGE, 2u);
                            WR16(slp, 118u, 0u);
                            WR32(slp, 156u, 0u);
                            WR32(slp, 152u, 0u);
                            break;
                        }
                    } else if (dt >= 1) {
                        cnt152 = (uint16_t)(cnt152 + 1u);
                        WR16(slp, 152u, cnt152);
                    }

                    uint32_t thr5 = night_flag ? 25u : 20u;
                    uint32_t chk154;
                    if (cnt152 > thr5 || RD16U(slp, 194u) > 15u || RD16U(slp, 192u) > 20u) {
                        uint32_t t88 = RD32(slp, SLP_OFF_STAGE_START_TS);
                        if ((now - t88) >= 60u) {
                            sleep_emit_cb(slp, 6u, t88, now);
                            WR32(RDPTR(root, ROOT_OFF_SLP_PTR), 88u, now);
                        }
                        tk5_sleep_log_printf("AWAKE->END: %02d:%02d:%02d", hour, min, sec);
                        slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
                        WR8(slp, SLP_OFF_LIVE_STAGE, 6u);
                        WR16(slp, 134u, 0u);
                        WR16(slp, 118u, 0u);
                        WR32(slp, 156u, 0u);
                        WR32(slp, 152u, 0u);
                        chk154 = 0u;
                    } else {
                        chk154 = RD16U(slp, 154u);
                    }

                    uint32_t thr5_b = night_flag ? 4u : 8u;
                    if (chk154 >= thr5_b) {
                        uint32_t t88 = RD32(slp, SLP_OFF_STAGE_START_TS);
                        if ((now - t88) >= 60u) {
                            sleep_emit_cb(slp, 5u, t88, now);
                            WR32(RDPTR(root, ROOT_OFF_SLP_PTR), 88u, now);
                        }
                        tk5_sleep_log_printf("AWAKE->LIGHT(Short): %02d:%02d:%02d", hour, min, sec);
                        slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
                        WR8(slp, SLP_OFF_LIVE_STAGE, 2u);
                        WR16(slp, 118u, 0u);
                        WR32(slp, 156u, 0u);
                        WR32(slp, 152u, 0u);
                    }
                    WR32(slp, SLP_OFF_WINDOW_TS, now);
                } else {
                    uint32_t t100 = RD32(slp, SLP_OFF_WINDOW_TS);
                    uint32_t lim = RD16U(RDPTR(slp, 12u), 48u + (cfg_idx << 1));
                    if ((now > t100 && (now - t100) >= lim) ||
                        RD16U(slp, SLP_OFF_INACTIVITY_MIN) >= (lim / 60u)) {
                        sleep_stage_inactivity_abort(root, slp, t100, "AWAKE: Maybe not wear! %d");
                        continue;
                    }
                }
                break;

            case 6u:
                if (RD16U(slp, SLP_OFF_STAGE_MIN) != 0u) {
                    WR16(slp, SLP_OFF_STAGE_MIN, 0u);
                    int32_t dt = (int32_t)(now - RD32(slp, SLP_OFF_WINDOW_TS));
                    uint16_t cnt158 = RD16U(slp, 158u);
                    if (dt > 4) {
                        cnt158 = 0u;
                        WR16(slp, 158u, 0u);
                        WR16(slp, 156u, (uint16_t)(RD16U(slp, 156u) + 1u));
                        if (dt >= 120) {
                            WR16(slp, 156u, 0u);
                            WR16(slp, 118u, 0u);
                            WR16(slp, 154u, 0u);
                            WR8(slp, SLP_OFF_LIVE_STAGE, 2u);
                            tk5_sleep_log_printf("END->LIGHT(Short): %02d:%02d:%02d", hour, min, sec);
                            break;
                        }
                    } else if (dt >= 1) {
                        cnt158 = (uint16_t)(cnt158 + 1u);
                        WR16(slp, 158u, cnt158);
                        WR16(slp, 156u, 0u);
                    }

                    uint32_t thr6 = night_flag ? 20u : 18u;
                    if (cnt158 > thr6) {
                        tk5_sleep_log_printf("END->WAKE: %02d:%02d:%02d", hour, min, sec);
                        slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
                        uint32_t t88 = RD32(slp, SLP_OFF_STAGE_START_TS);
                        sleep_emit_cb(slp, 3u, t88, t88);
                        fn_01e2196e();
                        slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
                        WR8(slp, SLP_OFF_REARM_FLAG, 1u);
                        WR8(root, ROOT_OFF_REARM_PENDING, 1u);
                        WR32(root, ROOT_OFF_REARM_TS, now);
                        continue;
                    }

                    if (RD16U(slp, 156u) >= 21u) {
                        WR8(slp, SLP_OFF_LIVE_STAGE, 5u);
                        tk5_sleep_log_printf("END->AWAKE: %02d:%02d:%02d", hour, min, sec);
                        slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
                    }
                    if (RD16U(slp, 134u) >= 5u) {
                        WR8(slp, SLP_OFF_LIVE_STAGE, 2u);
                        WR16(slp, 118u, 0u);
                        WR32(slp, 156u, 0u);
                        WR32(slp, 152u, 0u);
                        tk5_sleep_log_printf("END->LIGHT(Long): %02d:%02d:%02d", hour, min, sec);
                        slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
                    }
                    WR32(slp, SLP_OFF_WINDOW_TS, now);
                } else {
                    uint32_t t100 = RD32(slp, SLP_OFF_WINDOW_TS);
                    uint32_t lim = RD16U(RDPTR(slp, 12u), 48u + (cfg_idx << 1));
                    if ((now > t100 && (now - t100) >= lim) ||
                        RD16U(slp, SLP_OFF_INACTIVITY_MIN) >= (lim / 60u)) {
                        uint32_t t88 = RD32(slp, SLP_OFF_STAGE_START_TS);
                        sleep_emit_cb(slp, 3u, t88, t88);
                        slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
                        tk5_sleep_log_printf("END: Maybe not wear! %d", (uint32_t)RD16U(slp, SLP_OFF_INACTIVITY_MIN));
                        fn_01e2196e();
                        WR8(RDPTR(root, ROOT_OFF_SLP_PTR), 237u, 1u);
                        continue;
                    }
                }
                break;

            default:
                run_cand_check = 1;
                break;
            }
        }

        if (run_cand_check && RD8(slp, SLP_OFF_REARM_FLAG) == 2u) {
            if (fn_01e21f82(now) == 0u) {
                tk5_sleep_log_printf("Wear off goto START!");
                fn_01e2196e();
                sleep_reset_3cb0_hr_state();
                WR8(RDPTR(root, ROOT_OFF_SLP_PTR), 237u, 1u);
                continue;
            }

            const uint8_t *cfg_base = (const uint8_t *)RDPTR(slp, 12u);
            const uint8_t *cfg = cfg_base + cfg_idx;
            uint32_t m192 = RD16U(slp, 192u);
            uint32_t m194 = RD16U(slp, 194u);
            uint32_t m172 = RD16U(slp, 172u);
            if (m192 >= cfg[26u] || m194 > cfg[28u] || m172 > 3u ||
                RD16U(slp, 208u) >= 11u) {
                WR8(slp, SLP_OFF_REARM_FLAG, 1u);
                WR16(slp, SLP_OFF_STAGE_MIN, 0u);
                WR32(slp, 108u, 0u);
                WR32(slp, 124u, 0u);
                tk5_sleep_log_printf("Awake, cont: %d ,rot: %d", m192, m194, m172);
            } else {
                const uint8_t *cfg_h = cfg_base + (cfg_idx << 1);
                uint32_t dur108 = RD32(slp, 108u);
                if (dur108 >= RD16U(cfg_h, 34u)) {
                    uint32_t pct_f = tk5_f32_add(
                        tk5_f32_mul(tk5_u32_to_f32((uint32_t)RD16U(slp, 128u)),
                                    TK5_F32_100_0 /* 100.0f */),
                        tk5_u32_to_f32(dur108 / 60u));
                    int confirmed = 0;
                    if (tk5_f32_cmp_gt(pct_f, tk5_u32_to_f32((uint32_t)cfg[14u])) >= 1) {
                        uint32_t thr_c = night_flag ? 2u : 3u;
                        if (RD16U(slp, 204u) > thr_c || RD16U(slp, 118u) > 30u ||
                            RD16U(slp, SLP_OFF_STAGE_MIN) > 10u ||
                            (uint32_t)(RD16U(slp, 116u) + RD16U(slp, 120u)) >= 6u) {
                            confirmed = 1;
                        }
                    }

                    if (confirmed) {
                        WR8(slp, SLP_OFF_LIVE_STAGE, 1u);
                        WR8(root, ROOT_OFF_REARM_PENDING, 0u);
                        uint32_t start_t = now - dur108;
                        WR32(slp, SLP_OFF_STAGE_START_TS, start_t);
                        WR32(slp, 96u, start_t);
                        WR16(slp, SLP_OFF_STAGE_MIN, 0u);
                        WR16(slp, 140u, 0u);
                        WR16(slp, 118u, 0u);
                        WR32(slp, SLP_OFF_WINDOW_TS, now);
                        uint32_t st_tod = start_t % 86400u;
                        uint32_t st_rem = start_t % 3600u;
                        tk5_sleep_log_printf("START SLEEP: %02d:%02d:%02d", st_tod / 3600u, st_rem / 60u, st_rem % 60u);
                    } else if (tk5_f32_cmp_ge(pct_f, tk5_u32_to_f32((uint32_t)cfg[18u])) < 0) {
                        tk5_u32x2 d = tk5_f32_to_f64(pct_f);
                        tk5_sleep_log_printf("Force end goto START, quiet: %.1f", (uint32_t)d, (uint32_t)(d >> 32));
                        fn_01e2196e();
                        uint8_t *s2 = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
                        WR8(s2, 234u, 1u);
                        WR8(root, ROOT_OFF_REARM_PENDING, 1u);
                        WR32(root, ROOT_OFF_REARM_TS, now);
                        continue;
                    } else {
                        uint32_t still168 = RD16U(slp, SLP_OFF_INACTIVITY_MIN);
                        uint32_t lim48 = RD16U(cfg_h, 48u);
                        if ((still168 >= 90u &&
                             (RD16U(slp, 118u) == 0u || RD16U(slp, SLP_OFF_STAGE_MIN) == 0u)) ||
                            still168 >= (lim48 / 60u) || dur108 >= lim48) {
                            tk5_sleep_log_printf("Not move to START, maybe wear off");
                            uint8_t *s2 = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
                            WR16(s2, 124u, 0u);
                            WR16(s2, 126u, 0u);
                            WR16(s2, 82u, 0u);
                            WR32(s2, 108u, 0u);
                            WR16(s2, 118u, 0u);
                            WR8(s2, 237u, 1u);
                            WR8(s2, 234u, 0u);
                        }
                    }
                }
            }
        }

        /* Sub-interval posture-delta motion & wake-out detector */
        slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
        uint16_t sub_cnt = (uint16_t)(RD16U(slp, 84u) + 1u);
        WR16(slp, 84u, sub_cnt);
        uint32_t w86 = RD16U(slp, 86u);
        const uint8_t *cfg_base;

        if ((uint32_t)sub_cnt >= (w86 / 3u)) {
            WR16(slp, 84u, 0u);
            uint32_t dx = tk5_i32_abs((uint32_t)(fx - (int32_t)RD16S(slp, 68u)));
            uint32_t dy = tk5_i32_abs((uint32_t)(fy - (int32_t)RD16S(RDPTR(root, ROOT_OFF_SLP_PTR), 70u)));
            uint32_t dz = tk5_i32_abs((uint32_t)(fz - (int32_t)RD16S(RDPTR(root, ROOT_OFF_SLP_PTR), 72u)));
            uint32_t dz_f = tk5_i32_to_f32(dz);
            slp = (uint8_t *)RDPTR(root, ROOT_OFF_SLP_PTR);
            cfg_base = (const uint8_t *)RDPTR(slp, 12u);
            uint32_t thr_f = tk5_u32_to_f32((uint32_t)cfg_base[40u + cfg_idx]);
            int32_t cmp_z = tk5_f32_cmp_gt(dz_f, thr_f);
            uint32_t dx_f = tk5_i32_to_f32(dx);
            uint32_t dy_f = tk5_i32_to_f32(dy);

            if (cmp_z > 0 || tk5_f32_cmp_gt(dx_f, thr_f) > 0 || tk5_f32_cmp_gt(dy_f, thr_f) > 0) {
                WR16(slp, 80u, (uint16_t)(RD16U(slp, 80u) + 1u));
                WR8(slp, 232u, 1u);
                if ((int32_t)dx > 1000 || (int32_t)dy > 1000 || (int32_t)dz >= 1001)
                    WR16(slp, 208u, (uint16_t)(RD16U(slp, 208u) + 1u));
            }

            WR16(slp, 68u, fx);
            WR16(slp, 70u, fy);
            WR16(slp, 72u, fz);
            w86 = RD16U(slp, 86u);
        } else {
            cfg_base = (const uint8_t *)RDPTR(slp, 12u);
        }

        uint32_t win_lim = w86 * (uint32_t)cfg_base[cfg_idx];
        uint32_t s184 = RD32(slp, 184u);
        uint32_t s188 = RD32(slp, 188u);
        if ((s188 - s184) <= win_lim) {
            WR32(slp, 188u, s188 + 1u);
            continue;
        }

        int wake_action = 0;
        uint16_t s196 = RD16U(slp, 196u);
        uint8_t b232 = RD8(slp, 232u);
        if (s196 <= 1u) {
            if (b232 != 0u)
                WR8(slp, 233u, 1u);
            s196 = (uint16_t)(s196 + 1u);
            WR16(slp, 196u, s196);
            if (s196 == 2u) {
                if (RD8(slp, 233u) != 0u) {
                    WR8(slp, 233u, 0u);
                    uint16_t s194 = (uint16_t)(RD16U(slp, 194u) + 1u);
                    WR16(slp, 194u, s194);
                    const uint8_t *cfg = cfg_base + cfg_idx;
                    if ((uint32_t)s194 >= cfg[24u]) {
                        WR16(slp, 196u, 0u);
                        wake_action = 1;
                    } else if ((uint32_t)s194 >= cfg[28u]) {
                        uint8_t st234 = RD8(slp, SLP_OFF_REARM_FLAG);
                        if (st234 == 1u) {
                            WR16(slp, 126u, 0u);
                            WR16(slp, 196u, 0u);
                        } else if (st234 == 2u && RD8(slp, SLP_OFF_LIVE_STAGE) == 1u) {
                            wake_action = 1;
                        } else {
                            WR16(slp, 196u, 0u);
                        }
                    } else {
                        WR16(slp, 196u, 0u);
                    }
                } else {
                    WR16(slp, 194u, 0u);
                    WR16(slp, 196u, 0u);
                }
            }
        }

        if (!wake_action) {
            if (b232 != 0u) {
                WR8(slp, 232u, 0u);
                uint16_t s192 = (uint16_t)(RD16U(slp, 192u) + 1u);
                WR16(slp, 192u, s192);
                const uint8_t *cfg = cfg_base + cfg_idx;
                if ((uint32_t)s192 >= cfg[22u]) {
                    wake_action = 1;
                } else if ((uint32_t)s192 >= cfg[26u]) {
                    uint8_t st234 = RD8(slp, SLP_OFF_REARM_FLAG);
                    if (st234 == 1u) {
                        WR16(slp, 126u, 0u);
                    } else if (st234 == 2u && RD8(slp, SLP_OFF_LIVE_STAGE) == 1u) {
                        wake_action = 1;
                    }
                }
            } else {
                WR16(slp, 192u, 0u);
            }
        }

        if (wake_action) {
            uint8_t st234 = RD8(slp, SLP_OFF_REARM_FLAG);
            if (st234 == 1u) {
                WR16(slp, 126u, 0u);
                WR32(slp, 184u, s188);
            } else if (st234 == 2u) {
                if (RD8(slp, SLP_OFF_LIVE_STAGE) >= 2u)
                    sleep_end_with_evt1_evt3(root, slp, now);
                sleep_abort_and_rearm(root, "Force end cont move!", now);
            } else {
                WR32(slp, 184u, s188);
            }
        } else {
            WR32(slp, 184u, s188);
        }
    }

    return 0u;
}

/* Suppress standalone asm epilogue gate fn_01e23bea (absorbed into fn_01e22000). */
__asm__(".globl fn_01e23bea\n.set fn_01e23bea, fn_01e22000\n");

#endif /* !TK5_HOST_TEST */