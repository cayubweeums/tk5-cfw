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
#include "tk5/ram_layout.h"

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

/* Rodata log format strings (asm/reloc/20_rodata.S) */
extern const char ro_01e37a47[];
extern const char ro_01e37a69[];
extern const char ro_01e37a7c[];
extern const char ro_01e37a9a[];
extern const char ro_01e37aad[];
extern const char ro_01e37ac6[];
extern const char ro_01e37ae6[];
extern const char ro_01e37b04[];
extern const char ro_01e37b13[];
extern const char ro_01e37b2b[];
extern const char ro_01e37b3f[];
extern const char ro_01e37b48[];
extern const char ro_01e37b5b[];
extern const char ro_01e37b78[];
extern const char ro_01e37b8c[];
extern const char ro_01e37ba5[];
extern const char ro_01e37bb8[];
extern const char ro_01e37bc7[];
extern const char ro_01e37bd0[];
extern const char ro_01e37be4[];
extern const char ro_01e37c08[];
extern const char ro_01e37c20[];
extern const char ro_01e37c3d[];
extern const char ro_01e37c57[];
extern const char ro_01e37c73[];
extern const char ro_01e37c8f[];
extern const char ro_01e37caa[];
extern const char ro_01e37cc3[];
extern const char ro_01e37cdd[];
extern const char ro_01e37cf6[];
extern const char ro_01e37d11[];
extern const char ro_01e37d29[];
extern const char ro_01e37d4c[];
extern const char ro_01e37d67[];
extern const char ro_01e37d8b[];
extern const char ro_01e37da5[];
extern const char ro_01e37dc7[];
extern const char ro_01e37de2[];
extern const char ro_01e37e03[];
extern const char ro_01e37e1d[];
extern const char ro_01e37e35[];
extern const char ro_01e37e4a[];
extern const char ro_01e37e63[];
extern const char ro_01e37e7f[];
extern const char ro_01e37ea1[];
extern const char ro_01e37ec3[];
extern const char ro_01e37ed8[];
extern const char ro_01e37ef7[];
extern const char ro_01e37f0f[];

#define RD8(p, off)   (*(const uint8_t *)((const uint8_t *)(p) + (off)))
#define WR8(p, off,v) (*(uint8_t *)((uint8_t *)(p) + (off)) = (uint8_t)(v))
#define RD16U(p, off) (*(const uint16_t *)((const uint8_t *)(p) + (off)))
#define RD16S(p, off) (*(const int16_t *)((const uint8_t *)(p) + (off)))
#define WR16(p, off,v)(*(uint16_t *)((uint8_t *)(p) + (off)) = (uint16_t)(v))
#define RD32(p, off)  (*(const uint32_t *)((const uint8_t *)(p) + (off)))
#define WR32(p, off,v)(*(uint32_t *)((uint8_t *)(p) + (off)) = (uint32_t)(v))
#define RDPTR(p, off) (*(void *const *)((const uint8_t *)(p) + (off)))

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
    fn_evt_cb_t cb = (fn_evt_cb_t)RDPTR(slp, 28u);
    cb(evt, t1, t2);
}

static void sleep_end_with_evt1_evt3(uint8_t *root, uint8_t *slp, uint32_t t_end)
{
    uint32_t t88 = RD32(slp, 88u);
    if ((t_end - t88) >= 60u) {
        sleep_emit_cb(slp, 1u, t88, t_end);
        slp = (uint8_t *)RDPTR(root, 236u);
        sleep_emit_cb(slp, 3u, t_end, t_end);
    } else {
        sleep_emit_cb(slp, 3u, t88, t88);
    }
}

static void sleep_end_with_evt1_t100_evt3(uint8_t *root, uint8_t *slp, uint32_t t100)
{
    uint32_t t88 = RD32(slp, 88u);
    if ((t100 - t88) >= 60u) {
        sleep_emit_cb(slp, 1u, t88, t100);
        slp = (uint8_t *)RDPTR(root, 236u);
        uint32_t t_cur = RD32(slp, 100u);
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
        WR8(slp, 238u, 1u);
    }
    WR32(slp, 160u, now);
    WR16(slp, 210u, (uint16_t)(RD16U(slp, 210u) + 1u));
    uint8_t *h0 = (uint8_t *)RDPTR(slp, 0u);
    fn_msg_cb_t cb16 = (fn_msg_cb_t)RDPTR(h0, 16u);
    cb16(8u, msg_buf);
}

static void sleep_abort_and_rearm(uint8_t *root, const char *fmt, uint32_t now)
{
    fn_01e21b7e(fmt);
    fn_01e2196e();
    uint8_t *slp = (uint8_t *)RDPTR(root, 236u);
    WR8(slp, 234u, 1u);
    WR8(root, 240u, 1u);
    WR32(root, 244u, now);
}

static void sleep_stage_inactivity_abort(uint8_t *root, uint8_t *slp, uint32_t t100,
                                         const char *fmt)
{
    sleep_end_with_evt1_t100_evt3(root, slp, t100);
    slp = (uint8_t *)RDPTR(root, 236u);
    fn_01e21b7e(fmt, (uint32_t)RD16U(slp, 168u));
    fn_01e2196e();
    slp = (uint8_t *)RDPTR(root, 236u);
    WR8(slp, 237u, 1u);
}

uint32_t fn_01e22000(void *arg0, void *arg1)
{
    uint8_t *root = g_ram_3ab0;
    uint8_t *slp = (uint8_t *)RDPTR(root, 236u);
    uint8_t *batch = (uint8_t *)arg1;
    uint32_t msg_buf[11];

    fn_u32_v_t get_ts = (fn_u32_v_t)RDPTR(slp, 8u);
    uint32_t now = get_ts();
    slp = (uint8_t *)RDPTR(root, 236u);

    if (RD8(root, 256u) == 0u) {
        uint8_t *ops = (uint8_t *)RDPTR(slp, 4u);
        if (((fn_u32_v_t)RDPTR(ops, 8u))() == 0u)
            return 0u;
        if (fn_01e21f10(now) == 0u)
            return 0u;

        slp = (uint8_t *)RDPTR(root, 236u);
        uint32_t mode = RD32(slp, 216u);
        int do_3cb0_check = 0;

        if ((uint32_t)(mode - 1u) < 2u) {
            uint8_t sp159 = 0u;
            uint8_t *ops2 = (uint8_t *)RDPTR(slp, 4u);
            uint32_t res = ((fn_u32_p8_t)RDPTR(ops2, 12u))(&sp159);
            if (sp159 == 0u) {
                do_3cb0_check = 1;
            } else {
                if (res == 0u) {
                    /* Absorbed fn_01e23bea epilogue */
                    WR16(RDPTR(root, 236u), 212u, 0u);
                    return 0u;
                }
                slp = (uint8_t *)RDPTR(root, 236u);
                uint16_t cnt = (uint16_t)(RD16U(slp, 212u) + RD32(batch, 0u));
                WR16(slp, 212u, cnt);
                uint32_t cnt_f = fn_01e2bd84((uint32_t)cnt);
                uint32_t lim_f = fn_01e2b95c(RD32(slp, 76u), 1092616192u); /* 10.0f */
                if (fn_01e2b032(cnt_f, lim_f) >= 0) {
                    WR16(slp, 212u, 0u);
                    WR8(root, 256u, 1u);
                }
            }
        } else if (mode == 0u || mode == 3u) {
            do_3cb0_check = 1;
        } else {
            WR8(root, 256u, 1u);
            goto start_session;
        }

        if (do_3cb0_check) {
            uint8_t *g = g_ram_3cb0;
            uint32_t dt = now - RD32(g, 356u);
            if (RD16U(g, 364u) != 0u && RD32(g, 368u) == 0u && dt <= 19u) {
                WR8(root, 256u, 1u);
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

        if (RD8(root, 256u) == 0u)
            return 0u;
        slp = (uint8_t *)RDPTR(root, 236u);

    start_session:
        WR32(slp, 164u, now);
        uint32_t t0 = ((fn_u32_v_t)RDPTR(RDPTR(arg0, 8u), 28u))();
        slp = (uint8_t *)RDPTR(root, 236u);
        WR32(slp, 92u, t0);
        WR32(slp, 160u, t0);
        fn_01e21940(arg0);
    } else {
        uint32_t last_ts = RD32(slp, 164u);
        int time_jump = 0;
        if (now >= last_ts) {
            if ((now - last_ts) >= 61u) {
                fn_01e21b7e(ro_01e37ed8);
                time_jump = 1;
            }
        } else {
            if ((last_ts - now) >= 61u) {
                fn_01e21b7e(ro_01e37ef7, (uint32_t)RD8(slp, 235u));
                time_jump = 1;
            }
        }

        if (time_jump) {
            slp = (uint8_t *)RDPTR(root, 236u);
            if (RD8(slp, 236u) != 0u) {
                uint32_t t164 = RD32(slp, 164u);
                sleep_emit_cb(slp, 3u, t164, t164);
            }
            fn_01e2196e();
            WR8(root, 256u, 0u);
            return 0u;
        }

        WR32(slp, 164u, now);
        uint32_t r4 = 0u;
        uint8_t sp67 = 0u;
        uint8_t *ops = (uint8_t *)RDPTR(slp, 4u);
        fn_u32_p8_t cb12 = (fn_u32_p8_t)RDPTR(ops, 12u);
        if (cb12 != NULL) {
            r4 = cb12(&sp67);
            ops = (uint8_t *)RDPTR(RDPTR(root, 236u), 4u);
        }
        uint32_t worn = ((fn_u32_v_t)RDPTR(ops, 8u))();
        slp = (uint8_t *)RDPTR(root, 236u);

        int wear_ok = 0;
        if (worn != 0u) {
            uint32_t mode = RD32(slp, 216u);
            if (mode <= 4u && (((1u << mode) & 25u) != 0u)) {
                wear_ok = 1;
            } else if (((sp67 == 0u ? 1u : 0u) | r4) != 0u) {
                wear_ok = 1;
            }
        }

        if (wear_ok) {
            WR16(slp, 212u, 0u);
        } else {
            uint16_t cnt = (uint16_t)(RD16U(slp, 212u) + RD32(batch, 0u));
            WR16(slp, 212u, cnt);
            uint32_t cnt_f = fn_01e2bd84((uint32_t)cnt);
            uint32_t lim_f = fn_01e2b95c(RD32(slp, 76u), 1084227584u); /* 5.0f */
            if (fn_01e2b092(cnt_f, lim_f) >= 1) {
                if (RD8(slp, 236u) != 0u) {
                    fn_01e21b7e(ro_01e37f0f, (uint32_t)RD8(slp, 235u));
                    slp = (uint8_t *)RDPTR(root, 236u);
                    uint32_t t88 = RD32(slp, 88u);
                    sleep_emit_cb(slp, 3u, t88, t88);
                    slp = (uint8_t *)RDPTR(root, 236u);
                }
                WR16(slp, 212u, 0u);
                fn_01e2196e();
                WR8(root, 256u, 0u);
                return 0u;
            }
        }

        if (fn_01e21f10(now) == 0u && RD8(slp, 236u) == 0u) {
            fn_01e2196e();
            WR8(root, 256u, 0u);
            return 0u;
        }
        fn_u32_v_t cb4 = (fn_u32_v_t)RDPTR(RDPTR(slp, 4u), 4u);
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
        slp = (uint8_t *)RDPTR(root, 236u);
        WR32(slp, 180u, RD32(slp, 180u) + 1u);

        uint32_t f_a = (w_sp32 > 674u) ? 1u : 0u;
        uint32_t f_b = (w_sp28 > 1124u) ? 1u : 0u;
        uint32_t f_c = (w_sp24 > 1124u) ? 1u : 0u;
        uint32_t night_flag = f_a & f_b & f_c;
        uint32_t cfg_idx = night_flag ^ 1u;

        /* 3-axis ACC FIR filtering */
        int32_t fx = fn_01e2b57c(
            fn_01e16f24((uint32_t *)RDPTR(slp, 16u), fn_01e2b602((uint32_t)(int32_t)samples[0])));
        slp = (uint8_t *)RDPTR(root, 236u);
        int32_t fy = fn_01e2b57c(
            fn_01e16f24((uint32_t *)RDPTR(slp, 20u), fn_01e2b602((uint32_t)(int32_t)samples[1])));
        slp = (uint8_t *)RDPTR(root, 236u);
        int32_t fz = fn_01e2b57c(
            fn_01e16f24((uint32_t *)RDPTR(slp, 24u), fn_01e2b602((uint32_t)(int32_t)samples[2])));
        slp = (uint8_t *)RDPTR(root, 236u);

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
            uint32_t dx = fn_01e2a982((uint32_t)(fx - (int32_t)RD16S(slp, 56u)));
            uint32_t dy = fn_01e2a982((uint32_t)(fy - (int32_t)RD16S(RDPTR(root, 236u), 58u)));
            uint32_t dz = fn_01e2a982((uint32_t)(fz - (int32_t)RD16S(RDPTR(root, 236u), 60u)));
            uint32_t dz_f = fn_01e2b602(dz);
            slp = (uint8_t *)RDPTR(root, 236u);
            const uint8_t *cfg = (const uint8_t *)RDPTR(slp, 12u);
            uint32_t thr_f = fn_01e2bd84((uint32_t)cfg[38u + cfg_idx]);
            int32_t cmp_z = fn_01e2b032(dz_f, thr_f);
            uint32_t dx_f = fn_01e2b602(dx);
            uint32_t dy_f = fn_01e2b602(dy);

            if (cmp_z >= 0 || fn_01e2b032(dx_f, thr_f) >= 0 || fn_01e2b032(dy_f, thr_f) >= 0) {
                WR8(slp, 232u, 1u);
                WR16(slp, 116u, (uint16_t)(RD16U(slp, 116u) + 1u));
                WR16(slp, 82u, (uint16_t)(RD16U(slp, 82u) + 1u));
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
        if ((now - RD32(slp, 92u)) >= 60u) {
            if (RD8(slp, 238u) != 0u) {
                WR8(slp, 238u, 0u);
                uint8_t *g = g_ram_3cb0;
                uint32_t mode = RD32(slp, 216u);
                int trig = 0;
                if (RD32(g, 368u) != 0u && (mode == 0u || mode == 3u))
                    trig = 1;
                else if (RD32(g, 372u) != 0u && mode != 0u && mode != 3u)
                    trig = 1;

                if (trig && RD16U(g, 364u) <= 1u) {
                    sleep_send_probe(slp, now, msg_buf, 10u, 2120u, 0);
                    slp = (uint8_t *)RDPTR(root, 236u);
                    avg_x = RD16S(slp, 56u);
                }
            }

            /* Posture delta check against previous 1-min mean (slp+62..66) */
            int posture_moved = 0;
            uint32_t dpx = fn_01e2a982((uint32_t)((int32_t)RD16S(slp, 62u) - (int32_t)avg_x));
            uint8_t *slp_cur = (uint8_t *)RDPTR(root, 236u);
            uint32_t pthr = RD16U(RDPTR(slp_cur, 12u), 42u);
            if ((int32_t)dpx > (int32_t)pthr) {
                posture_moved = 1;
            } else {
                uint32_t dpy = fn_01e2a982(
                    (uint32_t)((int32_t)RD16S(slp, 64u) - (int32_t)RD16S(slp, 58u)));
                slp_cur = (uint8_t *)RDPTR(root, 236u);
                pthr = RD16U(RDPTR(slp_cur, 12u), 42u);
                if ((int32_t)dpy > (int32_t)pthr) {
                    posture_moved = 1;
                } else {
                    uint32_t dpz = fn_01e2a982(
                        (uint32_t)((int32_t)RD16S(slp, 66u) - (int32_t)RD16S(slp, 60u)));
                    slp_cur = (uint8_t *)RDPTR(root, 236u);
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
            slp = (uint8_t *)RDPTR(root, 236u);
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

            WR32(slp, 92u, now);
            uint8_t pre_state = RD8(slp, 234u);

            if (pre_state == 2u) {
                const uint8_t *cfg = (const uint8_t *)RDPTR(slp, 12u) + cfg_idx;
                uint32_t prev_sub = RD16U(slp, 122u);
                uint32_t pair_act = prev_sub + sub_act;
                uint32_t hi_cnt = RD16U(slp, 124u);

                if (pair_act < cfg[8u]) {
                    hi_cnt = 0u;
                    WR16(slp, 124u, 0u);
                    uint8_t stg = RD8(slp, 235u);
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
                        if (RD8(slp, 235u) >= 2u)
                            sleep_end_with_evt1_evt3(root, slp, now);
                        sleep_abort_and_rearm(root, ro_01e37aad, now);
                        continue;
                    }
                }

                if ((uint32_t)(uint16_t)hi_cnt >= cfg[10u] && RD8(slp, 235u) != 1u) {
                    if (RD8(slp, 235u) == 0u) {
                        fn_01e21b7e(ro_01e37ac6, hour, min, sec);
                        uint8_t *s2 = (uint8_t *)RDPTR(root, 236u);
                        WR8(s2, 234u, 1u);
                        WR32(s2, 108u, 0u);
                        WR16(s2, 134u, 0u);
                        WR16(s2, 126u, 0u);
                        WR16(s2, 124u, 0u);
                        WR16(s2, 118u, 0u);
                        WR16(s2, 128u, 0u);
                    } else {
                        sleep_end_with_evt1_evt3(root, slp, now);
                        sleep_abort_and_rearm(root, ro_01e37ae6, now);
                        continue;
                    }
                }
            } else if (pre_state == 1u) {
                if (fn_01e21f7e(now) != 0u) {
                    fn_01e21b7e(ro_01e37a47);
                    fn_01e2196e();
                    WR8(RDPTR(root, 236u), 234u, 1u);
                    continue;
                }
                if (fn_01e21f82(now) == 0u) {
                    fn_01e21b7e(ro_01e37a69);
                    fn_01e2196e();
                    sleep_reset_3cb0_hr_state();
                    WR8(RDPTR(root, 236u), 237u, 1u);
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
                    WR16(slp, 82u, 0u);
                    WR16(slp, 128u, 0u);
                } else {
                    if (pair_act < cfg[20u])
                        WR16(slp, 128u, (uint16_t)(RD16U(slp, 128u) + 1u));
                    quiet_mins = (uint16_t)(RD16U(slp, 126u) + 1u);
                    WR16(slp, 126u, quiet_mins);
                }

                if ((uint32_t)quiet_mins >= cfg[6u]) {
                    uint32_t pct_f = fn_01e2b3c2(
                        fn_01e2b95c(fn_01e2bd84((uint32_t)RD16U(slp, 128u)), 1120403456u /*100.0f*/),
                        fn_01e2bd84((uint32_t)quiet_mins));
                    if (fn_01e2b092(pct_f, fn_01e2bd84((uint32_t)cfg[12u])) >= 1) {
                        fn_01e21b7e(ro_01e37a7c, hour, min, sec);
                        uint8_t *s2 = (uint8_t *)RDPTR(root, 236u);
                        WR8(s2, 234u, 2u);
                        WR16(s2, 126u, 0u);
                        WR16(s2, 82u, 0u);
                        WR16(s2, 118u, 0u);
                        WR32(s2, 136u, 0u);
                    } else if (fn_01e2b08e(pct_f, fn_01e2bd84((uint32_t)cfg[16u])) < 0) {
                        WR16(slp, 126u, 0u);
                        WR32(slp, 108u, 0u);
                        WR16(slp, 118u, 0u);
                        WR16(slp, 82u, 0u);
                        WR16(slp, 128u, 0u);
                        fn_01e21b7e(ro_01e37a9a);
                    }
                }
            } else {
                /* pre_state == 0 (or other) */
                uint8_t b237 = RD8(slp, 237u);
                if (b237 == 0u && fn_01e21f82(now) == 0u) {
                    fn_01e21b7e(ro_01e37b04);
                    fn_01e2196e();
                    sleep_reset_3cb0_hr_state();
                    WR8(RDPTR(root, 236u), 237u, 1u);
                    continue;
                }
                if (fn_01e21f7e(now) != 0u) {
                    fn_01e2196e();
                    WR8(RDPTR(root, 236u), 234u, 1u);
                    fn_01e21b7e(ro_01e37b13);
                } else if (b237 != 0u) {
                    int keep_clear = 0;
                    if (sub_act != 0u && RD16U(slp, 82u) != 0u && RD16U(slp, 168u) == 0u) {
                        const uint8_t *cfg = (const uint8_t *)RDPTR(slp, 12u) + cfg_idx;
                        if (RD16U(slp, 192u) > 5u || RD16U(slp, 194u) > 5u ||
                            (uint32_t)(RD16U(slp, 116u) + RD16U(slp, 120u)) > 20u ||
                            (RD16U(slp, 122u) + sub_act) >= cfg[2u]) {
                            WR8(slp, 237u, 0u);
                            sleep_reset_3cb0_hr_state();
                            WR16(slp, 126u, 0u);
                            WR16(slp, 82u, 0u);
                            WR32(slp, 136u, 0u);
                            WR8(slp, 234u, 1u);
                            fn_01e21b7e(ro_01e37b2b);
                            slp = (uint8_t *)RDPTR(root, 236u);
                        }
                        keep_clear = 1;
                    }
                    if (!keep_clear)
                        WR16(slp, 82u, 0u);
                    WR32(slp, 108u, 0u);
                    WR16(slp, 126u, 0u);
                    WR16(slp, 118u, 0u);
                } else {
                    const uint8_t *cfg_base = (const uint8_t *)RDPTR(slp, 12u);
                    const uint8_t *cfg = cfg_base + cfg_idx;
                    uint32_t pair_act = RD16U(slp, 122u) + sub_act;
                    if (pair_act < cfg[20u])
                        WR16(slp, 128u, (uint16_t)(RD16U(slp, 128u) + 1u));

                    if (pair_act >= cfg[2u] || RD16U(slp, 82u) >= 11u) {
                        fn_01e21b7e(ro_01e37b3f);
                        uint8_t *s2 = (uint8_t *)RDPTR(root, 236u);
                        WR8(s2, 234u, 1u);
                        WR8(root, 240u, 0u);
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
                            uint32_t still_cur = RD16U(slp, 168u);
                            if (still_cur >= still_thr && tot_act <= 3u) {
                                WR8(slp, 237u, 1u);
                                WR32(slp, 108u, 0u);
                                WR16(slp, 82u, 0u);
                                WR32(slp, 136u, 0u);
                                fn_01e21b7e(ro_01e37b48);
                            } else {
                                uint32_t pct_f = fn_01e2b3c2(
                                    fn_01e2b95c(fn_01e2bd84((uint32_t)RD16U(slp, 128u)),
                                                1120403456u /* 100.0f */),
                                    fn_01e2bd84(dur108 / 60u));
                                if (fn_01e2b092(pct_f, fn_01e2bd84((uint32_t)cfg[14u])) >= 1) {
                                    int enter_cand = 1;
                                    if (RD32(slp, 136u) <= 2u && sub_act == 0u &&
                                        tot_act <= 3u && still_cur > 4u)
                                        enter_cand = 0;
                                    if (enter_cand) {
                                        fn_01e21b7e(ro_01e37b5b, hour, min, sec);
                                        uint8_t *s2 = (uint8_t *)RDPTR(root, 236u);
                                        WR8(s2, 234u, 2u);
                                        WR8(root, 240u, 0u);
                                        WR16(s2, 124u, 0u);
                                        WR16(s2, 82u, 0u);
                                        WR32(s2, 136u, 0u);
                                    }
                                } else if (fn_01e2b08e(pct_f, fn_01e2bd84((uint32_t)cfg[18u])) < 0) {
                                    WR8(slp, 234u, 1u);
                                    WR8(root, 240u, 0u);
                                    WR32(slp, 108u, 0u);
                                    WR16(slp, 124u, 0u);
                                    WR16(slp, 126u, 0u);
                                    WR16(slp, 82u, 0u);
                                    WR32(slp, 136u, 0u);
                                    WR16(slp, 128u, 0u);
                                    fn_01e21b7e(ro_01e37b78);
                                } else if (dur108 >= RD16U(cfg_h, 48u)) {
                                    fn_01e21b7e(ro_01e37b8c);
                                    uint8_t *s2 = (uint8_t *)RDPTR(root, 236u);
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
            slp = (uint8_t *)RDPTR(root, 236u);
            WR16(slp, 120u, RD16U(slp, 116u));
            WR16(slp, 122u, RD16U(slp, 80u));
            WR16(slp, 80u, 0u);
            WR16(slp, 116u, 0u);
            WR16(slp, 208u, 0u);
            WR32(slp, 200u, fn_01e21bbc());
            WR16(slp, 204u, 0u);
        }

        /* Active sleep-stage FSM (stage = b[slp + 235]) */
        uint8_t stage = RD8(slp, 235u);
        int run_cand_check = 0;

        if (stage == 0u) {
            if (RD8(slp, 234u) == 2u && fn_01e21f7e(now) != 0u) {
                fn_01e2196e();
                WR8(RDPTR(root, 236u), 234u, 1u);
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
                        fn_01e21b7e(ro_01e37ba5);
                        uint8_t *s2 = (uint8_t *)RDPTR(root, 236u);
                        uint32_t start_t = now - RD32(s2, 108u);
                        sleep_emit_cb(s2, 1u, start_t, now);
                        s2 = (uint8_t *)RDPTR(root, 236u);
                        sleep_emit_cb(s2, 3u, now, now);
                    }
                } else if (f7e != 0u) {
                    sleep_end_with_evt1_evt3(root, slp, now);
                } else {
                    sleep_end_with_evt1_t100_evt3(root, slp, RD32(slp, 100u));
                }

                const char *tag = (fn_01e21f82(now) != 0u) ? ro_01e37bb8 : ro_01e37bc7;
                fn_01e21b7e(ro_01e37bd0, tag, hour, min, sec);
                fn_01e2196e();
                uint8_t *s2 = (uint8_t *)RDPTR(root, 236u);
                if (f82 == 0u) {
                    WR8(s2, 237u, 1u);
                    sleep_reset_3cb0_hr_state();
                }
                WR8(s2, 234u, 1u);
                WR8(root, 240u, 1u);
                WR32(root, 244u, now);
                continue;
            }

            switch (stage) {
            case 1u:
                if (RD16U(slp, 82u) != 0u) {
                    WR16(slp, 82u, 0u);
                    const uint8_t *cfg = (const uint8_t *)RDPTR(slp, 12u);
                    uint32_t t88 = RD32(slp, 88u);
                    if ((int32_t)(now - t88) >= (int32_t)RD16U(cfg, 44u + (cfg_idx << 1))) {
                        fn_01e21b7e(ro_01e37be4, hour, min, sec);
                        fn_01e2196e();
                        WR8(RDPTR(root, 236u), 237u, 1u);
                        continue;
                    }
                    int32_t dt = (int32_t)(now - RD32(slp, 100u));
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
                        burst_f = fn_01e2bd84((uint32_t)acc206);
                    }

                    uint32_t thr_m = night_flag ? 15u : 12u;
                    uint32_t thr_b = night_flag ? 25u : 20u;
                    uint32_t thr_s = night_flag ? 1106247680u /* 30.0f */
                                                : 1103626240u /* 25.0f */;
                    uint32_t m192 = RD16U(slp, 192u);
                    if (m192 > thr_m || RD16U(slp, 194u) > thr_m ||
                        RD16U(slp, 132u) > thr_b ||
                        fn_01e2b092(fn_01e2b3c2(burst_f, RD32(slp, 76u)), thr_s) >= 1) {
                        uint32_t cfg0 = cfg[cfg_idx];
                        tk5_u32x2 d = fn_01e2bcca(fn_01e2b3c2(burst_f, RD32(slp, 76u)));
                        fn_01e21b7e(ro_01e37c08, (uint32_t)RD16U(slp, 132u),
                                    cfg0 * m192, (uint32_t)d, (uint32_t)(d >> 32));
                        fn_01e2196e();
                        uint8_t *s2 = (uint8_t *)RDPTR(root, 236u);
                        WR8(s2, 234u, 1u);
                        WR8(root, 240u, 1u);
                        WR32(root, 244u, now);
                        continue;
                    }

                    if (RD16U(slp, 140u) >= 2u) {
                        sleep_emit_cb(slp, 1u, t88, now);
                        fn_01e21b7e(ro_01e37c20, hour, min, sec);
                        slp = (uint8_t *)RDPTR(root, 236u);
                        WR32(slp, 88u, now);
                        WR8(slp, 235u, 2u);
                        WR16(slp, 140u, 0u);
                        WR16(slp, 142u, 0u);
                        WR16(slp, 144u, 0u);
                        WR16(slp, 148u, 0u);
                        WR16(slp, 132u, 0u);
                        WR16(slp, 118u, 0u);
                        WR32(slp, 176u, 0u);
                        WR16(slp, 206u, 0u);
                    }
                    WR32(slp, 100u, now);
                } else {
                    uint32_t t100 = RD32(slp, 100u);
                    uint32_t lim = RD16U(RDPTR(slp, 12u), 48u + (cfg_idx << 1));
                    if ((now > t100 && (now - t100) >= lim) ||
                        RD16U(slp, 168u) >= (lim / 60u)) {
                        fn_01e21b7e(ro_01e37c3d);
                        fn_01e2196e();
                        WR8(RDPTR(root, 236u), 237u, 1u);
                        continue;
                    }
                }
                break;

            case 2u:
                if (RD16U(slp, 82u) != 0u) {
                    WR16(slp, 82u, 0u);
                    int32_t dt = (int32_t)(now - RD32(slp, 100u));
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
                        fn_01e21b7e(ro_01e37c57, hour, min, sec);
                        slp = (uint8_t *)RDPTR(root, 236u);
                        sleep_emit_cb(slp, 1u, RD32(slp, 88u), now);
                        slp = (uint8_t *)RDPTR(root, 236u);
                        WR32(slp, 88u, now);
                        WR8(slp, 235u, 5u);
                        WR16(slp, 142u, 0u);
                        WR16(slp, 144u, 0u);
                        WR16(slp, 148u, 0u);
                        WR16(slp, 152u, 0u);
                        WR16(slp, 154u, 0u);
                        WR16(slp, 118u, 0u);
                    } else if (RD16U(slp, 144u) >= 2u) {
                        fn_01e21b7e(ro_01e37c73, hour, min, sec);
                        slp = (uint8_t *)RDPTR(root, 236u);
                        sleep_emit_cb(slp, 1u, RD32(slp, 88u), now);
                        slp = (uint8_t *)RDPTR(root, 236u);
                        WR32(slp, 88u, now);
                        WR8(slp, 235u, 3u);
                        WR16(slp, 142u, 0u);
                        WR16(slp, 144u, 0u);
                        WR16(slp, 148u, 0u);
                        WR16(slp, 146u, 0u);
                        WR16(slp, 118u, 0u);
                    } else if (RD16U(slp, 148u) >= 2u) {
                        fn_01e21b7e(ro_01e37c8f, hour, min, sec);
                        slp = (uint8_t *)RDPTR(root, 236u);
                        sleep_emit_cb(slp, 1u, RD32(slp, 88u), now);
                        slp = (uint8_t *)RDPTR(root, 236u);
                        WR32(slp, 88u, now);
                        WR8(slp, 235u, 4u);
                        WR16(slp, 142u, 0u);
                        WR16(slp, 144u, 0u);
                        WR16(slp, 148u, 0u);
                        WR16(slp, 150u, 0u);
                        WR16(slp, 118u, 0u);
                    }
                    WR32(slp, 100u, now);
                } else {
                    uint32_t t100 = RD32(slp, 100u);
                    uint32_t lim = RD16U(RDPTR(slp, 12u), 48u + (cfg_idx << 1));
                    if ((now > t100 && (now - t100) >= lim) ||
                        RD16U(slp, 168u) >= (lim / 60u)) {
                        sleep_stage_inactivity_abort(root, slp, t100, ro_01e37caa);
                        continue;
                    }
                }
                break;

            case 3u:
                if (RD16U(slp, 82u) != 0u) {
                    WR16(slp, 82u, 0u);
                    uint16_t cnt146 = RD16U(slp, 146u);
                    if ((int32_t)(now - RD32(slp, 100u)) >= 1) {
                        cnt146 = (uint16_t)(cnt146 + 1u);
                        WR16(slp, 146u, cnt146);
                    }
                    int do_tr = (cnt146 > 14u);
                    if (!do_tr) {
                        uint32_t dt88 = now - RD32(slp, 88u);
                        uint32_t rnd_thr = (uint32_t)((((int32_t)fn_01e2a99e() % 6) * 60) + 600);
                        slp = (uint8_t *)RDPTR(root, 236u);
                        if (dt88 > rnd_thr)
                            do_tr = 1;
                    }
                    if (do_tr) {
                        uint32_t t88 = RD32(slp, 88u);
                        if ((now - t88) >= 60u) {
                            sleep_emit_cb(slp, 2u, t88, now);
                            WR32(RDPTR(root, 236u), 88u, now);
                        }
                        fn_01e21b7e(ro_01e37cc3, hour, min, sec);
                        slp = (uint8_t *)RDPTR(root, 236u);
                        WR8(slp, 235u, 4u);
                        WR16(slp, 118u, 0u);
                    }
                    WR32(slp, 100u, now);
                } else {
                    uint32_t t100 = RD32(slp, 100u);
                    uint32_t lim = RD16U(RDPTR(slp, 12u), 48u + (cfg_idx << 1));
                    if ((now > t100 && (now - t100) >= lim) ||
                        RD16U(slp, 168u) >= (lim / 60u)) {
                        sleep_stage_inactivity_abort(root, slp, t100, ro_01e37cdd);
                        continue;
                    }
                }
                break;

            case 4u:
                if (RD16U(slp, 82u) != 0u) {
                    WR16(slp, 82u, 0u);
                    uint16_t cnt150 = RD16U(slp, 150u);
                    if ((int32_t)(now - RD32(slp, 100u)) >= 1) {
                        cnt150 = (uint16_t)(cnt150 + 1u);
                        WR16(slp, 150u, cnt150);
                    }
                    int do_tr = (cnt150 > 12u);
                    if (!do_tr) {
                        uint32_t dt88 = now - RD32(slp, 88u);
                        uint32_t rnd_thr = (uint32_t)((((int32_t)fn_01e2a99e() % 6) * 60) + 600);
                        slp = (uint8_t *)RDPTR(root, 236u);
                        if (dt88 > rnd_thr)
                            do_tr = 1;
                    }
                    if (do_tr) {
                        uint32_t t88 = RD32(slp, 88u);
                        if ((now - t88) >= 61u) {
                            sleep_emit_cb(slp, 5u, t88, now);
                            WR32(RDPTR(root, 236u), 88u, now);
                        }
                        fn_01e21b7e(ro_01e37cf6, hour, min, sec);
                        slp = (uint8_t *)RDPTR(root, 236u);
                        WR8(slp, 235u, 2u);
                        WR16(slp, 118u, 0u);
                    }
                    WR32(slp, 100u, now);
                } else {
                    uint32_t t100 = RD32(slp, 100u);
                    uint32_t lim = RD16U(RDPTR(slp, 12u), 48u + (cfg_idx << 1));
                    if ((now > t100 && (now - t100) >= lim) ||
                        RD16U(slp, 168u) >= (lim / 60u)) {
                        sleep_stage_inactivity_abort(root, slp, t100, ro_01e37d11);
                        continue;
                    }
                }
                break;

            case 5u:
                if (RD16U(slp, 82u) != 0u) {
                    WR16(slp, 82u, 0u);
                    uint32_t t100 = RD32(slp, 100u);
                    int32_t dt = (int32_t)(now - t100);
                    uint16_t cnt152 = RD16U(slp, 152u);
                    if (dt > 4) {
                        cnt152 = 0u;
                        WR16(slp, 152u, 0u);
                        WR16(slp, 154u, (uint16_t)(RD16U(slp, 154u) + 1u));
                        if (dt >= 120) {
                            WR16(slp, 154u, 0u);
                            uint32_t t88 = RD32(slp, 88u);
                            if ((t100 - t88) >= 60u) {
                                sleep_emit_cb(slp, 5u, t88, t100);
                                uint8_t *s2 = (uint8_t *)RDPTR(root, 236u);
                                WR32(s2, 88u, RD32(s2, 100u));
                            }
                            fn_01e21b7e(ro_01e37d29, hour, min, sec);
                            slp = (uint8_t *)RDPTR(root, 236u);
                            WR8(slp, 235u, 2u);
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
                        uint32_t t88 = RD32(slp, 88u);
                        if ((now - t88) >= 60u) {
                            sleep_emit_cb(slp, 6u, t88, now);
                            WR32(RDPTR(root, 236u), 88u, now);
                        }
                        fn_01e21b7e(ro_01e37d4c, hour, min, sec);
                        slp = (uint8_t *)RDPTR(root, 236u);
                        WR8(slp, 235u, 6u);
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
                        uint32_t t88 = RD32(slp, 88u);
                        if ((now - t88) >= 60u) {
                            sleep_emit_cb(slp, 5u, t88, now);
                            WR32(RDPTR(root, 236u), 88u, now);
                        }
                        fn_01e21b7e(ro_01e37d67, hour, min, sec);
                        slp = (uint8_t *)RDPTR(root, 236u);
                        WR8(slp, 235u, 2u);
                        WR16(slp, 118u, 0u);
                        WR32(slp, 156u, 0u);
                        WR32(slp, 152u, 0u);
                    }
                    WR32(slp, 100u, now);
                } else {
                    uint32_t t100 = RD32(slp, 100u);
                    uint32_t lim = RD16U(RDPTR(slp, 12u), 48u + (cfg_idx << 1));
                    if ((now > t100 && (now - t100) >= lim) ||
                        RD16U(slp, 168u) >= (lim / 60u)) {
                        sleep_stage_inactivity_abort(root, slp, t100, ro_01e37d8b);
                        continue;
                    }
                }
                break;

            case 6u:
                if (RD16U(slp, 82u) != 0u) {
                    WR16(slp, 82u, 0u);
                    int32_t dt = (int32_t)(now - RD32(slp, 100u));
                    uint16_t cnt158 = RD16U(slp, 158u);
                    if (dt > 4) {
                        cnt158 = 0u;
                        WR16(slp, 158u, 0u);
                        WR16(slp, 156u, (uint16_t)(RD16U(slp, 156u) + 1u));
                        if (dt >= 120) {
                            WR16(slp, 156u, 0u);
                            WR16(slp, 118u, 0u);
                            WR16(slp, 154u, 0u);
                            WR8(slp, 235u, 2u);
                            fn_01e21b7e(ro_01e37da5, hour, min, sec);
                            break;
                        }
                    } else if (dt >= 1) {
                        cnt158 = (uint16_t)(cnt158 + 1u);
                        WR16(slp, 158u, cnt158);
                        WR16(slp, 156u, 0u);
                    }

                    uint32_t thr6 = night_flag ? 20u : 18u;
                    if (cnt158 > thr6) {
                        fn_01e21b7e(ro_01e37e03, hour, min, sec);
                        slp = (uint8_t *)RDPTR(root, 236u);
                        uint32_t t88 = RD32(slp, 88u);
                        sleep_emit_cb(slp, 3u, t88, t88);
                        fn_01e2196e();
                        slp = (uint8_t *)RDPTR(root, 236u);
                        WR8(slp, 234u, 1u);
                        WR8(root, 240u, 1u);
                        WR32(root, 244u, now);
                        continue;
                    }

                    if (RD16U(slp, 156u) >= 21u) {
                        WR8(slp, 235u, 5u);
                        fn_01e21b7e(ro_01e37dc7, hour, min, sec);
                        slp = (uint8_t *)RDPTR(root, 236u);
                    }
                    if (RD16U(slp, 134u) >= 5u) {
                        WR8(slp, 235u, 2u);
                        WR16(slp, 118u, 0u);
                        WR32(slp, 156u, 0u);
                        WR32(slp, 152u, 0u);
                        fn_01e21b7e(ro_01e37de2, hour, min, sec);
                        slp = (uint8_t *)RDPTR(root, 236u);
                    }
                    WR32(slp, 100u, now);
                } else {
                    uint32_t t100 = RD32(slp, 100u);
                    uint32_t lim = RD16U(RDPTR(slp, 12u), 48u + (cfg_idx << 1));
                    if ((now > t100 && (now - t100) >= lim) ||
                        RD16U(slp, 168u) >= (lim / 60u)) {
                        uint32_t t88 = RD32(slp, 88u);
                        sleep_emit_cb(slp, 3u, t88, t88);
                        slp = (uint8_t *)RDPTR(root, 236u);
                        fn_01e21b7e(ro_01e37e1d, (uint32_t)RD16U(slp, 168u));
                        fn_01e2196e();
                        WR8(RDPTR(root, 236u), 237u, 1u);
                        continue;
                    }
                }
                break;

            default:
                run_cand_check = 1;
                break;
            }
        }

        if (run_cand_check && RD8(slp, 234u) == 2u) {
            if (fn_01e21f82(now) == 0u) {
                fn_01e21b7e(ro_01e37e35);
                fn_01e2196e();
                sleep_reset_3cb0_hr_state();
                WR8(RDPTR(root, 236u), 237u, 1u);
                continue;
            }

            const uint8_t *cfg_base = (const uint8_t *)RDPTR(slp, 12u);
            const uint8_t *cfg = cfg_base + cfg_idx;
            uint32_t m192 = RD16U(slp, 192u);
            uint32_t m194 = RD16U(slp, 194u);
            uint32_t m172 = RD16U(slp, 172u);
            if (m192 >= cfg[26u] || m194 > cfg[28u] || m172 > 3u ||
                RD16U(slp, 208u) >= 11u) {
                WR8(slp, 234u, 1u);
                WR16(slp, 82u, 0u);
                WR32(slp, 108u, 0u);
                WR32(slp, 124u, 0u);
                fn_01e21b7e(ro_01e37e4a, m192, m194, m172);
            } else {
                const uint8_t *cfg_h = cfg_base + (cfg_idx << 1);
                uint32_t dur108 = RD32(slp, 108u);
                if (dur108 >= RD16U(cfg_h, 34u)) {
                    uint32_t pct_f = fn_01e2b3c2(
                        fn_01e2b95c(fn_01e2bd84((uint32_t)RD16U(slp, 128u)),
                                    1120403456u /* 100.0f */),
                        fn_01e2bd84(dur108 / 60u));
                    int confirmed = 0;
                    if (fn_01e2b092(pct_f, fn_01e2bd84((uint32_t)cfg[14u])) >= 1) {
                        uint32_t thr_c = night_flag ? 2u : 3u;
                        if (RD16U(slp, 204u) > thr_c || RD16U(slp, 118u) > 30u ||
                            RD16U(slp, 82u) > 10u ||
                            (uint32_t)(RD16U(slp, 116u) + RD16U(slp, 120u)) >= 6u) {
                            confirmed = 1;
                        }
                    }

                    if (confirmed) {
                        WR8(slp, 235u, 1u);
                        WR8(root, 240u, 0u);
                        uint32_t start_t = now - dur108;
                        WR32(slp, 88u, start_t);
                        WR32(slp, 96u, start_t);
                        WR16(slp, 82u, 0u);
                        WR16(slp, 140u, 0u);
                        WR16(slp, 118u, 0u);
                        WR32(slp, 100u, now);
                        uint32_t st_tod = start_t % 86400u;
                        uint32_t st_rem = start_t % 3600u;
                        fn_01e21b7e(ro_01e37e63, st_tod / 3600u, st_rem / 60u, st_rem % 60u);
                    } else if (fn_01e2b08e(pct_f, fn_01e2bd84((uint32_t)cfg[18u])) < 0) {
                        tk5_u32x2 d = fn_01e2bcca(pct_f);
                        fn_01e21b7e(ro_01e37e7f, (uint32_t)d, (uint32_t)(d >> 32));
                        fn_01e2196e();
                        uint8_t *s2 = (uint8_t *)RDPTR(root, 236u);
                        WR8(s2, 234u, 1u);
                        WR8(root, 240u, 1u);
                        WR32(root, 244u, now);
                        continue;
                    } else {
                        uint32_t still168 = RD16U(slp, 168u);
                        uint32_t lim48 = RD16U(cfg_h, 48u);
                        if ((still168 >= 90u &&
                             (RD16U(slp, 118u) == 0u || RD16U(slp, 82u) == 0u)) ||
                            still168 >= (lim48 / 60u) || dur108 >= lim48) {
                            fn_01e21b7e(ro_01e37ea1);
                            uint8_t *s2 = (uint8_t *)RDPTR(root, 236u);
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
        slp = (uint8_t *)RDPTR(root, 236u);
        uint16_t sub_cnt = (uint16_t)(RD16U(slp, 84u) + 1u);
        WR16(slp, 84u, sub_cnt);
        uint32_t w86 = RD16U(slp, 86u);
        const uint8_t *cfg_base;

        if ((uint32_t)sub_cnt >= (w86 / 3u)) {
            WR16(slp, 84u, 0u);
            uint32_t dx = fn_01e2a982((uint32_t)(fx - (int32_t)RD16S(slp, 68u)));
            uint32_t dy = fn_01e2a982((uint32_t)(fy - (int32_t)RD16S(RDPTR(root, 236u), 70u)));
            uint32_t dz = fn_01e2a982((uint32_t)(fz - (int32_t)RD16S(RDPTR(root, 236u), 72u)));
            uint32_t dz_f = fn_01e2b602(dz);
            slp = (uint8_t *)RDPTR(root, 236u);
            cfg_base = (const uint8_t *)RDPTR(slp, 12u);
            uint32_t thr_f = fn_01e2bd84((uint32_t)cfg_base[40u + cfg_idx]);
            int32_t cmp_z = fn_01e2b092(dz_f, thr_f);
            uint32_t dx_f = fn_01e2b602(dx);
            uint32_t dy_f = fn_01e2b602(dy);

            if (cmp_z > 0 || fn_01e2b092(dx_f, thr_f) > 0 || fn_01e2b092(dy_f, thr_f) > 0) {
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
                        uint8_t st234 = RD8(slp, 234u);
                        if (st234 == 1u) {
                            WR16(slp, 126u, 0u);
                            WR16(slp, 196u, 0u);
                        } else if (st234 == 2u && RD8(slp, 235u) == 1u) {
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
                    uint8_t st234 = RD8(slp, 234u);
                    if (st234 == 1u) {
                        WR16(slp, 126u, 0u);
                    } else if (st234 == 2u && RD8(slp, 235u) == 1u) {
                        wake_action = 1;
                    }
                }
            } else {
                WR16(slp, 192u, 0u);
            }
        }

        if (wake_action) {
            uint8_t st234 = RD8(slp, 234u);
            if (st234 == 1u) {
                WR16(slp, 126u, 0u);
                WR32(slp, 184u, s188);
            } else if (st234 == 2u) {
                if (RD8(slp, 235u) >= 2u)
                    sleep_end_with_evt1_evt3(root, slp, now);
                sleep_abort_and_rearm(root, ro_01e37ec3, now);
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
