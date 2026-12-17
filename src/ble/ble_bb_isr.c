/* TK5 JieLi BLE Baseband Hardware ISRs, Slot Scheduler & PHY/Sleep Timing Ops
 * (Slice 4 of asm/reloc/30_text2_tu01.S).
 *
 * Dissolves all 24 remaining gates in 0x01e3e8a6..0x01e3f94c (1,483 insns):
 *   fn_01e3e8a6 (+ absorbed fn_01e3e8c0, fn_01e3ea38),
 *   fn_01e3ea42 (+ alias tk5_algo_obj_flag_helper),
 *   fn_01e3ea80, fn_01e3ea9a,
 *   fn_01e3eb0c (+ absorbed fn_01e3ec7a),
 *   fn_01e3ec7e (hardware rti ISR, + absorbed fn_01e3f12a),
 *   fn_01e3f132 (+ absorbed fn_01e3f178),
 *   fn_01e3f17c (+ absorbed fn_01e3f466),
 *   fn_01e3f47a (hardware rti ISR),
 *   fn_01e3f594, fn_01e3f5a8, fn_01e3f5d8, fn_01e3f5fc, fn_01e3f6d0,
 *   fn_01e3f708, fn_01e3f7a8, fn_01e3f7e8, fn_01e3f94c.
 */

#include <stddef.h>
#include <stdint.h>

#include "ac632n/mmio.h"
#include "ac632n/rom_api.h"
#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

#define BB_CSYNC() __asm__ volatile("csync" ::: "memory")

/* External C / asm callees */
extern void     fn_02005860(void);
extern void     fn_02005864(void);
extern void     fn_0200587e(void);
extern void     fn_01e034fa(void *ptr);
extern void     fn_01e03574(void *pkt);
extern void     fn_01e1576e(void *q, void *node);
extern void     fn_01e158ce(void *lp_node);
extern uint32_t fn_01e3c95a(uint32_t ticks);
extern void     fn_01e3d0b6(void *slot, uint32_t cnt);
extern void    *fn_01e3d420(uint32_t payload_len);
extern uint32_t fn_01e3d43c(const void *ptr);
extern void     fn_01e3d45a(void *slot, void *pkt, uint32_t buf_idx);
extern void     fn_01e3d71e(void *slot);
extern void     fn_01e3d7ee(void *slot);
extern void     fn_01e3d950(uint8_t *ctx, uint32_t addr_type, const uint8_t *addr);
extern uint32_t fn_01e3e85e(void);
extern void     fn_01e3e88c(void *slot);

/* Forward declarations within this TU */
uint32_t fn_01e3ea42(void *slot, uint32_t reg_idx);
uint32_t fn_01e3ea80(void *slot);
uint32_t fn_01e3eb0c(void *slot, uint32_t delta_us, uint32_t win_us);
uint32_t fn_01e3f594(void *slot);
void     fn_01e3f7a8(void *slot, uint32_t reg_idx, uint32_t val);

static inline uint32_t isr_slot_idx(const void *slot)
{
    uint8_t *root = *(uint8_t **)(void *)g_ram_5204;
    uint8_t *slots = *(uint8_t **)(void *)(root + 16u);
    return (uint32_t)((int32_t)((const uint8_t *)slot - slots) / 28);
}

static uint32_t isr_read_reg(const void *slot, uint32_t idx_mask, uint32_t cmd)
{
    volatile uint32_t *ble1c = AC632N_MMIO_PTR(uint32_t, 0x001C801Cu);
    fn_02005860();
    BB_CSYNC();
    ble1c[0] = ((isr_slot_idx(slot) << 4) & idx_mask) | cmd;
    BB_CSYNC();
    uint32_t v = ble1c[2];
    fn_02005864();
    return v;
}

static void isr_write_reg(const void *slot, uint32_t val, uint32_t idx_mask,
                          uint32_t cmd)
{
    volatile uint32_t *ble1c = AC632N_MMIO_PTR(uint32_t, 0x001C801Cu);
    fn_02005860();
    BB_CSYNC();
    ble1c[1] = val;
    BB_CSYNC();
    ble1c[0] = ((isr_slot_idx(slot) << 4) & idx_mask) | cmd;
    fn_02005864();
}

/* sub_01e3e8a6 (30_text2_tu01.S:3366, absorbing e8c0, ea38) — multi-slot arb */
void fn_01e3e8a6(void)
{
    fn_02005860();
    BB_CSYNC();
    volatile uint32_t *lock = (volatile uint32_t *)(void *)g_ram_5208;
    if (*lock != 0u) {
        fn_02005864();
        return;
    }
    *lock = 1u;
    fn_02005864();

    uint8_t *root = *(uint8_t **)(void *)g_ram_5204;
    if (root[32] < 2u) {
        *lock = 0u;
        return;
    }

    volatile uint32_t *ble1c = AC632N_MMIO_PTR(uint32_t, 0x001C801Cu);
    uint32_t min_rem = 0xFFFFFFFFu;
    uint32_t cur_rem = 0xFFFFFFFFu;
    uint32_t role_mask = 0u;

    for (uint32_t i = 0u; i < 8u; i++) {
        root = *(uint8_t **)(void *)g_ram_5204;
        if (*(uint16_t *)(void *)(root + (i << 1)) != 0u) {
            uint8_t *slots = *(uint8_t **)(void *)(root + 16u);
            uint8_t *slot = slots + i * 28u;
            uint8_t *ctx = *(uint8_t **)(void *)slot;
            if (ctx == NULL) {
                continue;
            }
            uint32_t role = ctx[343];
            role_mask = (role_mask & 0xFFu) | (1u << role);

            if (role == 2u || role == 6u || role == 7u) {
                cur_rem = 0u;
                if ((ble1c[7] & 2u) == 0u && fn_01e3e85e() == 0u) {
                    uint32_t lo = isr_read_reg(slot, 4080u, 2u) & 0xFFFFu;
                    uint32_t hi = (isr_read_reg(slot, 2032u, 14338u) << 16) & 0x00FF0000u;
                    uint32_t full = lo | hi;
                    cur_rem = ((full + 1u) < 4u) ? 0u : (full - 3u);
                }
            } else if (role == 1u || role == 3u) {
                if ((ble1c[7] & 2u) != 0u) {
                    cur_rem = 0u;
                } else {
                    fn_01e3e88c(slot);
                    cur_rem = *(uint16_t *)(void *)(*(uint8_t **)(void *)slot + 608u);
                }
            }
        }
        if (cur_rem <= min_rem) {
            min_rem = cur_rem;
        }
    }

    if (min_rem >= 4u) {
        uint32_t rbits = role_mask & 10u;
        uint8_t target;
        if (rbits == 2u) {
            target = 1u;
            g_ram_16d0[0] = target;
        } else if (rbits == 8u) {
            target = 3u;
            g_ram_16d0[0] = target;
        } else if (rbits == 10u) {
            target = (g_ram_16d0[0] == 1u) ? 3u : 1u;
            g_ram_16d0[0] = target;
        } else {
            target = g_ram_16d0[0];
        }

        root = *(uint8_t **)(void *)g_ram_5204;
        for (uint32_t i = 0u; i < 8u; i++) {
            if (*(uint16_t *)(void *)(root + (i << 1)) == 0u) {
                continue;
            }
            uint8_t *slots = *(uint8_t **)(void *)(root + 16u);
            uint8_t *slot = slots + i * 28u;
            uint8_t *ctx = *(uint8_t **)(void *)slot;
            if (ctx != NULL && ctx[343] == target &&
                min_rem >= *(uint16_t *)(void *)(ctx + 608u) &&
                (target == 3u || target == 1u)) {
                /* Absorbed fn_01e3ea38 */
                fn_01e3d0b6(slot, *(uint16_t *)(void *)(ctx + 610u));
                break;
            }
        }
    }

    *lock = 0u;
}

/* tk5_algo_obj_flag_helper / sub_01e3ea42 (30_text2_tu01.S:3547) — read BB reg */
uint32_t fn_01e3ea42(void *slot, uint32_t reg_idx)
{
    return isr_read_reg(slot, 4080u, (reg_idx << 10) | 2u);
}
extern uint32_t tk5_algo_obj_flag_helper(void *slot, uint32_t reg_idx)
    __attribute__((alias("fn_01e3ea42")));

/* sub_01e3ea80 (30_text2_tu01.S:3579) — read 24-bit BB slot countdown */
uint32_t fn_01e3ea80(void *slot)
{
    uint32_t lo = fn_01e3ea42(slot, 0u) & 0xFFFFu;
    uint32_t hi = (fn_01e3ea42(slot, 14u) << 16) & 0x00FF0000u;
    return lo | hi;
}

/* sub_01e3ea9a (30_text2_tu01.S:3598) — set bit 15 of BB slot reg 7 */
void fn_01e3ea9a(void *slot, uint32_t bit15)
{
    uint32_t cur = isr_read_reg(slot, 1008u, 7170u);
    uint32_t val = (cur & 32767u) | ((bit15 << 15) & 0xFFFFu);
    isr_write_reg(slot, val, 1008u, 7173u);
}

/* sub_01e3eb0c (30_text2_tu01.S:3646, absorbing fn_01e3ec7a) — widen RX window */
uint32_t fn_01e3eb0c(void *slot_v, uint32_t delta_us, uint32_t win_us)
{
    uint8_t *slot = (uint8_t *)slot_v;
    uint8_t *ctx = *(uint8_t **)(void *)slot;
    uint32_t rem_slots = fn_01e3ea80(slot);

    volatile uint32_t *ble0c = AC632N_MMIO_PTR(uint32_t, 0x001C800Cu);
    uint32_t hw0 = ble0c[0];
    uint32_t hw8 = ble0c[2];

    uint32_t r7_raw = isr_read_reg(slot, 1008u, 7170u);
    int32_t off_s = ((r7_raw & 2048u) != 0u) ? (int32_t)(r7_raw | 0xFFFFF800u)
                                             : (int32_t)(r7_raw & 4095u);

    int32_t cur_us =
        (int32_t)((625u - (hw0 & 1023u) - (hw8 & 0xFFu)) & 0xFFFFu) + off_s;
    uint32_t mod_us = delta_us % 625u;
    uint32_t quo_slots = delta_us / 625u;
    int32_t diff = cur_us - (int32_t)mod_us;

    int32_t new_off;
    if ((cur_us >= 625 && diff <= 624) || (uint32_t)cur_us < mod_us) {
        new_off = off_s - (int32_t)mod_us;
        quo_slots = (quo_slots & 0xFFFFu) + 1u;
    } else if (cur_us >= 0 || diff >= -625) {
        /* Absorbed fn_01e3ec7a */
        new_off = off_s - (int32_t)mod_us;
    } else {
        new_off = (625 - (int32_t)mod_us) + off_s;
        quo_slots = (quo_slots & 0xFFFFu) + 1u;
    }

    uint32_t need = quo_slots & 0xFFFFu;
    if (need > rem_slots) {
        return 0u;
    }

    *(uint16_t *)(void *)(ctx + 34u) = (uint16_t)win_us;
    *(uint16_t *)(void *)(ctx + 36u) = (uint16_t)(win_us >> 16);

    if (need == rem_slots && need == 0u) {
        isr_write_reg(slot, (uint32_t)new_off, 1008u, 7173u);
        fn_01e3ea9a(slot, 0u);
        return 1u;
    }

    isr_write_reg(slot, need, 4080u, 16389u);
    isr_write_reg(slot, (uint32_t)new_off, 1008u, 7173u);
    fn_01e3ea9a(slot, 1u);
    return 1u;
}

/* sub_01e3ec7e (30_text2_tu01.S:3790, absorbing fn_01e3f12a) — BLE Event ISR (IRQ 39) */
void __attribute__((interrupt(""))) fn_01e3ec7e(void)
{
    uint8_t *root = *(uint8_t **)(void *)g_ram_5204;
    uint8_t *slot = *(uint8_t **)(void *)(root + 16u);
    volatile uint32_t *ble1c = AC632N_MMIO_PTR(uint32_t, 0x001C801Cu);

    if (((ble1c[3] & ble1c[5]) & 1u) != 0u) {
        ble1c[4] |= 1u;
        if (*(void **)(void *)(slot + 4u) == NULL &&
            *(void **)(void *)slot != NULL) {
            uint8_t *ctx = *(uint8_t **)(void *)slot;
            if (ctx[510] != 0u) {
                ctx[510]--;
            }

            uint8_t role = ctx[343];
            if (role == 2u) {
                uint32_t cur_buf = *(uint16_t *)(void *)(ctx + 14u) & 1u;
                if ((ctx[598] & 1u) != 0u) {
                    uint8_t *tx0 = *(uint8_t **)(void *)(ctx + 392u);
                    uint32_t ptype = *(uint16_t *)(void *)(tx0 + 16u) & 15u;
                    if (ptype <= 6u && (((1u << ptype) & 69u) != 0u)) {
                        uint8_t n = ctx[534];
                        tx0[18] = (uint8_t)(n + 6u);
                        rom_memcpy(tx0 + 26u, ctx + 535u, n);
                    }
                    ctx[598] &= (uint8_t)~1u;
                }
                if ((ctx[598] & 2u) != 0u) {
                    uint8_t *tx1 = *(uint8_t **)(void *)(ctx + 396u);
                    uint32_t ptype = *(uint16_t *)(void *)(tx1 + 16u) & 15u;
                    if (ptype <= 6u && (((1u << ptype) & 69u) != 0u)) {
                        uint8_t n = ctx[566];
                        tx1[18] = (uint8_t)(n + 6u);
                        rom_memcpy(tx1 + 26u, ctx + 567u, n);
                    }
                    ctx[598] &= (uint8_t)~2u;
                }
                fn_01e3d45a(slot, *(void **)(void *)(ctx + 392u), cur_buf);
                fn_01e3d45a(slot, *(void **)(void *)(ctx + 396u), cur_buf ^ 1u);

                uint16_t h326 = *(uint16_t *)(void *)(ctx + 326u);
                *(uint16_t *)(void *)(ctx + 326u) =
                    (uint16_t)((h326 & 0xE0FFu) | 6656u);
                if ((h326 & 8192u) == 0u) {
                    *(uint16_t *)(void *)(ctx + 96u) = 26u;
                    *(uint16_t *)(void *)(ctx + 94u) = 26u;
                }
            } else if (role == 6u || role == 7u) {
                typedef void (*evt_cb_t)(void *, uint32_t, uint32_t);
                if (role == 6u) {
                    uint8_t *ops = *(uint8_t **)(void *)(ctx + 484u);
                    if (ops != NULL) {
                        evt_cb_t cb = *(evt_cb_t *)(void *)(ops + 12u);
                        if (cb != NULL) {
                            cb(*(void **)(void *)(ctx + 480u), 1u,
                               *(uint16_t *)(void *)(ctx + 52u));
                        }
                    }
                }
                uint32_t ev_cnt = fn_01e3f594(slot);
                if (ctx[355] != 0u) {
                    uint32_t diff =
                        ((uint32_t)*(uint16_t *)(void *)(ctx + 356u) - ev_cnt) & 0xFFFFu;
                    if ((diff - 1u) >= 32766u) {
                        ctx[355] = 0u;
                        *(uint16_t *)(void *)(ctx + 356u) = 0u;
                        uint16_t h326 = *(uint16_t *)(void *)(ctx + 326u);
                        *(uint16_t *)(void *)(ctx + 326u) =
                            (uint16_t)((h326 & 0xE0FFu) | 7168u);
                        if ((h326 & 8192u) == 0u) {
                            *(uint16_t *)(void *)(ctx + 96u) = 28u;
                            *(uint16_t *)(void *)(ctx + 94u) = 28u;
                        }
                    }
                }
                uint8_t *ops = *(uint8_t **)(void *)(ctx + 484u);
                if (ops != NULL) {
                    evt_cb_t cb = *(evt_cb_t *)(void *)(ops + 12u);
                    if (cb != NULL) {
                        cb(*(void **)(void *)(ctx + 480u), 0u, ev_cnt & 0xFFFFu);
                    }
                }
            }
        }

        fn_01e3e8a6();

        /* Adaptive TX power / RSSI step & latency control */
        uint8_t *ctx = *(uint8_t **)(void *)slot;
        if (ctx != NULL) {
            uint8_t step_cnt = (uint8_t)(ctx[616] + 1u);
            ctx[616] = step_cnt;
            uint8_t role = ctx[343];
            uint16_t h326 = *(uint16_t *)(void *)(ctx + 326u);

            if ((role & 0xFEu) == 6u) {
                uint32_t lvl = (h326 >> 8) & 31u;
                int skip_adapt = 0;
                if ((h326 & 2u) != 0u) {
                    h326 &= (uint16_t)~252u;
                    *(uint16_t *)(void *)(ctx + 326u) = h326;
                } else {
                    h326 = (uint16_t)((h326 & ~252u) | ((h326 + 4u) & 252u));
                    *(uint16_t *)(void *)(ctx + 326u) = h326;
                    if (lvl == 30u) {
                        skip_adapt = 1;
                    }
                }
                if (!skip_adapt) {
                    if (ctx[347] != 0u && ctx[348] == 0u) {
                        if ((h326 & 252u) != 0u) {
                            *(uint16_t *)(void *)(ctx + 326u) =
                                (uint16_t)((h326 & 0xE0FFu) | 7680u);
                            if ((h326 & 8192u) == 0u) {
                                *(uint16_t *)(void *)(ctx + 96u) = 30u;
                                *(uint16_t *)(void *)(ctx + 94u) = 30u;
                            }
                        }
                    } else if (*(void **)(void *)(ctx + 408u) != (void *)(ctx + 408u) ||
                               (h326 & 240u) != 0u) {
                        *(uint16_t *)(void *)(ctx + 326u) =
                            (uint16_t)((h326 & 0xE0FFu) | 7680u);
                        if ((h326 & 8192u) == 0u) {
                            *(uint16_t *)(void *)(ctx + 96u) = 30u;
                            *(uint16_t *)(void *)(ctx + 94u) = 30u;
                        }
                    } else if (*(void **)(void *)(ctx + 416u) != (void *)(ctx + 416u)) {
                        uint16_t n326 = (uint16_t)((h326 & 0xE0FFu) | 7168u);
                        *(uint16_t *)(void *)(ctx + 326u) = n326;
                        if ((h326 & 8192u) == 0u) {
                            *(uint16_t *)(void *)(ctx + 96u) = 28u;
                            *(uint16_t *)(void *)(ctx + 94u) = 28u;
                        }
                        *(uint16_t *)(void *)(ctx + 326u) =
                            (uint16_t)((n326 & 64515u) | ((h326 + 4u) & 252u));
                    } else {
                        uint32_t dec = (lvl - 1u) & 0xFFu;
                        uint32_t nlvl;
                        if (dec > 27u) {
                            nlvl = 27u;
                        } else if (dec == 25u) {
                            nlvl = 19u;
                        } else if (dec > 19u) {
                            nlvl = dec;
                        } else {
                            nlvl = ((h326 & 252u) == 0u) ? 19u : 28u;
                        }
                        *(uint16_t *)(void *)(ctx + 326u) =
                            (uint16_t)((h326 & 0xE0FFu) | ((nlvl & 31u) << 8));
                        if ((h326 & 8192u) == 0u) {
                            *(uint16_t *)(void *)(ctx + 96u) = (uint16_t)(nlvl & 0xFFu);
                            *(uint16_t *)(void *)(ctx + 94u) = (uint16_t)(nlvl & 0xFFu);
                        }
                    }
                }
            } else if ((role | 2u) == 3u) {
                uint32_t nval;
                if ((step_cnt % 6u) == 0u) {
                    nval = (role == 3u) ? 30u : 26u;
                } else {
                    nval = (role == 3u) ? 26u : 17u;
                }
                *(uint16_t *)(void *)(ctx + 326u) =
                    (uint16_t)((h326 & 0xE0FFu) | (nval << 8));
                if ((h326 & 8192u) == 0u) {
                    *(uint16_t *)(void *)(ctx + 96u) = (uint16_t)nval;
                    *(uint16_t *)(void *)(ctx + 94u) = (uint16_t)nval;
                }
            }
        }

        /* Slave latency park/wake management */
        ctx = *(uint8_t **)(void *)slot;
        if (ctx != NULL && (ctx[343] & 0xFEu) == 6u && ctx[347] != 0u) {
            if (*(void **)(void *)(ctx + 392u) != NULL ||
                *(void **)(void *)(ctx + 396u) != NULL) {
                uint16_t cnt = *(uint16_t *)(void *)(ctx + 352u);
                if (cnt == 0u) {
                    cnt = 1u;
                }
                *(uint16_t *)(void *)(ctx + 352u) = (uint16_t)(cnt - 1u);
                fn_01e3d7ee(slot);
            } else {
                uint16_t h326 = *(uint16_t *)(void *)(ctx + 326u);
                uint16_t cnt = *(uint16_t *)(void *)(ctx + 352u);
                if (((h326 & 2u) | cnt) == 0u) {
                    *(uint16_t *)(void *)(ctx + 352u) = 0u;
                    fn_01e3d7ee(slot);
                } else if (cnt != 0u) {
                    *(uint16_t *)(void *)(ctx + 352u) = (uint16_t)(cnt - 1u);
                    fn_01e3d7ee(slot);
                } else {
                    ctx[348] = 0u;
                    *(uint16_t *)(void *)(ctx + 326u) =
                        (uint16_t)((h326 & 0xE0FFu) | 7680u);
                    if ((h326 & 8192u) == 0u) {
                        *(uint16_t *)(void *)(ctx + 96u) = 30u;
                        *(uint16_t *)(void *)(ctx + 94u) = 30u;
                    }
                    uint32_t r2 = (isr_read_reg(slot, 2032u, 2050u) & 0xF7FFu) | 2048u;
                    isr_write_reg(slot, r2, 2032u, 2053u);
                    uint32_t r9 = (isr_read_reg(slot, 3056u, 9218u) & 65471u) | 64u;
                    isr_write_reg(slot, r9, 3056u, 9221u);
                }
            }
        }

        /* RX window drift tracking & widening */
        ctx = *(uint8_t **)(void *)slot;
        if (ctx != NULL) {
            int done_win = 0;
            if (ctx[347] != 0u && ctx[343] == 7u) {
                if (ctx[348] != 0u) {
                    if (ctx[340] == 0u && *(uint16_t *)(void *)(ctx + 352u) >= 2u &&
                        *(uint32_t *)(void *)(ctx + 364u) <= 15000u) {
                        ctx[340] = 1u;
                        *(uint16_t *)(void *)(ctx + 72u) = 0u;
                        /* Absorbed fn_01e3f12a */
                        *(uint16_t *)(void *)(ctx + 74u) =
                            ((*(uint32_t *)(void *)(ctx + 364u) >> 6) > 124u)
                                ? 20512u
                                : 20496u;
                        done_win = 1;
                    }
                } else if (ctx[340] != 0u) {
                    ctx[340] = 0u;
                    int32_t base_us = *(int32_t *)(void *)(ctx + 328u);
                    *(uint16_t *)(void *)(ctx + 72u) = (uint16_t)(base_us / 625);
                    *(uint16_t *)(void *)(ctx + 74u) =
                        (uint16_t)((base_us % 625) | 20480);
                    uint32_t half = (uint32_t)base_us >> 1;
                    fn_01e3eb0c(slot, (uint32_t)base_us,
                                *(uint32_t *)(void *)(ctx + 336u) + (half << 1));
                    done_win = 1;
                }
            }

            if (!done_win) {
                int run_track = 1;
                if (ctx[325] == 0u && *(uint16_t *)(void *)(ctx + 88u) != 0u) {
                    ctx[325] = 1u;
                    run_track = 0;
                }
                if (run_track) {
                    if (ctx[343] == 7u) {
                        if ((ctx[326] & 1u) != 0u) {
                            if (*(uint32_t *)(void *)(ctx + 332u) >= 100u) {
                                *(uint32_t *)(void *)(ctx + 332u) = 0u;
                                uint32_t w = *(uint32_t *)(void *)(ctx + 336u);
                                *(uint16_t *)(void *)(ctx + 34u) = (uint16_t)w;
                                *(uint16_t *)(void *)(ctx + 36u) = (uint16_t)(w >> 16);
                            }
                        } else {
                            uint32_t cur_ext = *(uint32_t *)(void *)(ctx + 332u);
                            uint32_t base_us = *(uint32_t *)(void *)(ctx + 328u);
                            if (base_us + cur_ext + 100u <= 1999u) {
                                uint32_t win = *(uint32_t *)(void *)(ctx + 336u) +
                                               (cur_ext << 1) + 200u;
                                if (fn_01e3eb0c(slot, 100u, win) != 0u) {
                                    *(uint32_t *)(void *)(ctx + 332u) = cur_ext + 100u;
                                }
                                (void)*(volatile uint16_t *)(void *)(ctx + 36u);
                                (void)*(volatile uint16_t *)(void *)(ctx + 34u);
                            }
                        }
                    }
                    *(uint16_t *)(void *)(ctx + 326u) &= (uint16_t)~3u;
                }
            }
        }

        void *lp = *(void **)(void *)(slot + 20u);
        if (lp != NULL) {
            fn_01e158ce(lp);
        }
    }

    if (((ble1c[13] & ble1c[12]) & 1u) != 0u) {
        ble1c[12] |= 256u;
    }
    if ((int8_t)(ble1c[7] & 0xFFu) < 0) {
        ble1c[7] |= 64u;
    }
}

/* sub_01e3f132 (30_text2_tu01.S:4266, absorbing fn_01e3f178) — re-arm RX buf */
uint32_t fn_01e3f132(uint8_t *ctx, uint32_t buf_idx, uint32_t need)
{
    if (need == 0u) {
        return 0u;
    }
    uint8_t *pkt = (uint8_t *)fn_01e3d420(255u);
    *(uint8_t **)(void *)(ctx + 384u + (buf_idx << 2)) = pkt;
    if (pkt != NULL) {
        uint16_t off = (uint16_t)fn_01e3d43c(pkt + 20u);
        *(uint16_t *)(void *)(ctx + (buf_idx != 0u ? 32u : 30u)) = off;
        ctx[buf_idx != 0u ? 103u : 102u] &= (uint8_t)~1u;
    }
    return 1u;
}

/* sub_01e3f17c (30_text2_tu01.S:4315, absorbing fn_01e3f466) — process RX PDU */
void fn_01e3f17c(void *slot_v, uint8_t *pkt, uint32_t buf_idx)
{
    uint8_t *slot = (uint8_t *)slot_v;
    uint8_t *ctx = *(uint8_t **)(void *)slot;

    uint16_t st16 = *(uint16_t *)(void *)(ctx + (buf_idx != 0u ? 58u : 56u));
    uint16_t ha   = *(uint16_t *)(void *)(ctx + (buf_idx != 0u ? 40u : 38u));
    uint16_t hb   = *(uint16_t *)(void *)(ctx + (buf_idx != 0u ? 44u : 42u));

    uint8_t *hdr = pkt - 8u;
    hdr[18] = (uint8_t)(hb >> 8);
    uint16_t old16 = *(uint16_t *)(void *)(hdr + 16u);
    uint16_t new16 = (uint16_t)((old16 & 63488u) |
                                ((hb << 4) & 48u) |
                                ((hb << 6) & 1792u) |
                                (ha & 15u) |
                                ((ha >> 1) & 64u) |
                                ((ha << 1) & 128u));
    *(uint16_t *)(void *)(hdr + 16u) = new16;

    uint8_t crc_ok = (uint8_t)((st16 >> 8) & 1u);
    ctx[324] = crc_ok;
    if (crc_ok != 0u) {
        *(uint16_t *)(void *)(ctx + 326u) |= 2u;
    }

    *(uint16_t *)(void *)(hdr + 22u) = *(uint16_t *)(void *)(ctx + 88u);
    hdr[19] = (uint8_t)*(uint16_t *)(void *)(ctx + 52u);
    uint32_t rssi_w = *(uint32_t *)(void *)(ctx + 300u);
    hdr[20] = (uint8_t)((((rssi_w >> 8) | 192u) ^ 63u) - (rssi_w >> 16));
    *(uint16_t *)(void *)(hdr + 16u) &= (uint16_t)~2048u;

    uint8_t role = ctx[343];
    uint32_t rx_kind = st16 & 15u;
    if (role == 1u && ctx[460] == 0u && *(uint16_t *)(void *)(ctx + 608u) == 2u) {
        *AC632N_MMIO_PTR(uint32_t, 0x001C8000u) |= 64u;
    }

    if (rx_kind != 1u) {
        if ((st16 & 4u) != 0u) {
            hdr[18] = 0u;
            *(uint16_t *)(void *)(hdr + 16u) =
                (uint16_t)((*(uint16_t *)(void *)(hdr + 16u) & 0xF7CFu) | 2064u);
            *(uint16_t *)(void *)(ctx + 326u) &= (uint16_t)~2u;
        } else if ((st16 & 8u) != 0u) {
            hdr[18] = 0u;
            *(uint16_t *)(void *)(hdr + 16u) =
                (uint16_t)((*(uint16_t *)(void *)(hdr + 16u) & 0xF7CFu) | 2064u);
        } else {
            fn_01e03574(pkt);
            return;
        }
    } else {
        uint16_t p16 = *(uint16_t *)(void *)(hdr + 16u);
        uint32_t ptype = p16 & 15u;
        if (role == 1u) {
            if (ptype == 3u || ptype == 5u || ctx[354] > 2u) {
                fn_01e03574(pkt);
                return;
            }
            ctx[354]++;
        } else if (role == 3u) {
            if (ptype <= 6u) {
                uint32_t mask = 1u << ptype;
                if ((mask & 85u) != 0u) {
                    if (ctx[375] != ((p16 >> 7) & 1u) ||
                        rom_memcmp(ctx + 376u, hdr + 28u, 6u) != 0) {
                        fn_01e03574(pkt);
                        return;
                    }
                } else if ((mask & 40u) != 0u) {
                    fn_01e03574(pkt);
                    return;
                } else if (ctx[496] == 0u) {
                    /* Absorbed fn_01e3f466 */
                    if (ctx[368] != ((p16 >> 6) & 1u) ||
                        rom_memcmp(ctx + 369u, hdr + 34u, 6u) != 0) {
                        fn_01e03574(pkt);
                        return;
                    }
                }
            }
        } else if (role == 2u && ptype <= 6u) {
            if (((1u << ptype) & 87u) != 0u) {
                fn_01e03574(pkt);
                return;
            }
            if (ptype == 5u && ctx[496] == 0u) {
                uint8_t *tx0 = *(uint8_t **)(void *)(ctx + 392u);
                if ((*(uint16_t *)(void *)(tx0 + 16u) & 15u) == 1u) {
                    if (ctx[375] != ((p16 >> 7) & 1u) ||
                        rom_memcmp(ctx + 376u, hdr + 28u, 6u) != 0) {
                        fn_01e03574(pkt);
                        return;
                    }
                }
            }
        }

        uint8_t *cur = *(uint8_t **)(void *)slot;
        if (cur[343] == 2u) {
            uint16_t ph = *(uint16_t *)(void *)(hdr + 16u);
            uint32_t pt = ph & 15u;
            if (pt == 5u) {
                uint16_t h14 = *(uint16_t *)(void *)(cur + 14u);
                uint16_t bit16 = (ph >> 2) & 16u;
                uint16_t sn = (uint16_t)((h14 << 2) & 4u);
                *(uint16_t *)(void *)(cur + 22u) = bit16;
                *(uint16_t *)(void *)(cur + 26u) = (uint16_t)(sn | 1u);
                *(uint16_t *)(void *)(cur + 24u) = bit16;
                *(uint16_t *)(void *)(cur + 28u) = (uint16_t)(sn ^ 5u);
                cur[341] = 0u;
                fn_01e03574(*(void **)(void *)(cur + 392u));
                fn_01e03574(*(void **)(void *)(cur + 396u));
                *(void **)(void *)(cur + 392u) = NULL;
                *(void **)(void *)(cur + 396u) = NULL;
            } else if (pt == 3u) {
                fn_01e3d950(cur, (ph >> 7) & 1u, hdr + 28u);
            } else {
                fn_0200587e();
            }
        }
    }

    typedef void (*rx_cb_t)(void *, void *);
    uint8_t *ops = *(uint8_t **)(void *)(ctx + 484u);
    if (ops != NULL) {
        rx_cb_t pre_cb = *(rx_cb_t *)(void *)(ops + 4u);
        if (pre_cb != NULL) {
            pre_cb(*(void **)(void *)(ctx + 480u), pkt);
        }
    }

    uint8_t *q_pkt = pkt;
    if (!((*(uint16_t *)(void *)(hdr + 16u) & 48u) == 16u && hdr[18] == 0u)) {
        uint32_t raw_sz = (uint32_t)hdr[18] + 20u;
        uint32_t pad = ((raw_sz & 3u) != 0u) ? (4u - (raw_sz & 3u)) : 0u;
        uint32_t need_sz = raw_sz + pad;
        uint32_t blk_sz = *(uint16_t *)(void *)(hdr + 4u);
        if (need_sz >= blk_sz) {
            fn_0200587e();
            blk_sz = *(uint16_t *)(void *)(hdr + 4u);
        }
        q_pkt = NULL;
        if (need_sz <= blk_sz - 16u) {
            fn_02005860();
            uint32_t cur_sz = *(uint16_t *)(void *)(hdr + 4u);
            if (need_sz + 32u < cur_sz) {
                uint8_t *tail = pkt + need_sz;
                *(void **)(void *)(tail + 8u) = *(void **)(void *)hdr;
                *(uint16_t *)(void *)(tail + 12u) =
                    (uint16_t)(cur_sz - need_sz - 16u);
                tail[15] = 0u;
                *(void **)(void *)(tail + 0u) = tail;
                *(void **)(void *)(tail + 4u) = tail;
                *(uint16_t *)(void *)(hdr + 4u) = (uint16_t)(need_sz + 16u);
                fn_01e034fa(tail + 16u);
            }
            fn_02005864();
            q_pkt = pkt;
        }
        if (((uintptr_t)q_pkt & 3u) != 0u) {
            fn_0200587e();
        }
        if (q_pkt == NULL) {
            fn_0200587e();
        }

        fn_01e1576e(ctx + 400u, q_pkt);
        if ((*(uint16_t *)(void *)(q_pkt + 8u) & 48u) != 48u &&
            *(uint16_t *)(void *)(ctx + 352u) <= 2u) {
            *(uint16_t *)(void *)(ctx + 352u) = 3u;
        }
    }

    ops = *(uint8_t **)(void *)(ctx + 484u);
    if (ops != NULL) {
        rx_cb_t post_cb = *(rx_cb_t *)(void *)(ops + 0u);
        if (post_cb != NULL) {
            post_cb(*(void **)(void *)(ctx + 480u), q_pkt);
        }
    }

    if ((*(uint16_t *)(void *)(q_pkt + 8u) & 48u) == 16u && q_pkt[10] == 0u) {
        fn_01e03574(q_pkt);
    }
}

/* sub_01e3f47a (30_text2_tu01.S:4624) — BLE RX/TX Packet ISR (IRQ 38) */
void __attribute__((interrupt(""))) fn_01e3f47a(void)
{
    uint8_t *root = *(uint8_t **)(void *)g_ram_5204;
    uint8_t *slot = *(uint8_t **)(void *)(root + 16u);
    volatile uint32_t *reg = AC632N_MMIO_PTR(uint32_t, 0x001C8028u);

    if (((reg[0] & reg[2]) & 256u) == 0u) {
        return;
    }
    reg[1] |= 256u;
    if (*(void **)(void *)(slot + 4u) != NULL) {
        return;
    }

    uint8_t *ctx = *(uint8_t **)(void *)slot;
    uint8_t *saved[2];
    saved[0] = *(uint8_t **)(void *)(ctx + 384u);
    saved[1] = *(uint8_t **)(void *)(ctx + 388u);

    uint32_t role_pair = ctx[343] & 0xFEu;
    uint32_t first_idx;
    uint32_t first_ok;
    uint32_t second_need;

    if (role_pair == 6u) {
        volatile uint16_t *hw16 = (volatile uint16_t *)(void *)(ctx + 16u);
        volatile uint8_t *st102 = (volatile uint8_t *)(void *)(ctx + 102u);
        uint32_t b0, b1;
        for (;;) {
            uint32_t h0 = *hw16 & 1u;
            b0 = st102[h0];
            b1 = st102[h0 ^ 1u];
            if ((*hw16 & 1u) == h0) {
                first_idx = h0;
                break;
            }
        }
        uint32_t res = fn_01e3f132(ctx, first_idx, b0 & 1u);
        *(uint16_t *)(void *)(ctx + 326u) |= 1u;
        first_ok = (res == 1u) ? 1u : 0u;
        second_need = b1 & 1u;
    } else {
        uint32_t h0 = *(volatile uint16_t *)(void *)(ctx + 16u) & 1u;
        first_idx = h0 ^ 1u;
        uint8_t *npkt = (uint8_t *)fn_01e3d420(255u);
        *(uint8_t **)(void *)(ctx + 384u + (first_idx << 2)) = npkt;
        uint16_t off = (npkt != NULL) ? (uint16_t)fn_01e3d43c(npkt + 20u) : 0u;
        *(uint16_t *)(void *)(ctx + (h0 != 0u ? 30u : 32u)) = off;
        first_ok = 1u;
        second_need = 0u;
    }

    if (first_ok != 0u && saved[first_idx] != NULL) {
        fn_01e3f17c(slot, saved[first_idx], first_idx);
    }

    if (role_pair == 6u) {
        uint32_t second_idx = first_idx ^ 1u;
        uint8_t *spkt = saved[second_idx];
        uint32_t res2 = fn_01e3f132(ctx, second_idx, second_need);
        if (spkt != NULL && res2 == 1u) {
            fn_01e3f17c(slot, spkt, second_idx);
        }
    }

    fn_01e3d71e(slot);
}

/* sub_01e3f594 (30_text2_tu01.S:4744) — read connEventCounter - 1 */
uint32_t fn_01e3f594(void *slot)
{
    return (fn_01e3ea42(slot, 3u) - 1u) & 0xFFFFu;
}

/* sub_01e3f5a8 (30_text2_tu01.S:4758) — check if slave latency skip is active */
uint32_t fn_01e3f5a8(void *slot)
{
    uint8_t *ctx = *(uint8_t **)(void *)slot;
    if (ctx[347] == 0u || ctx[348] == 1u) {
        return 0u;
    }
    return ((fn_01e3ea42(slot, 9u) & 65408u) != 0u) ? 1u : 0u;
}

/* sub_01e3f5d8 (30_text2_tu01.S:4783) — read 24-bit BB slot interval (slots) */
uint32_t fn_01e3f5d8(void *slot)
{
    uint32_t lo = fn_01e3ea42(slot, 1u) & 32767u;
    uint32_t hi = (fn_01e3ea42(slot, 15u) << 16) & 0x00FF0000u;
    return lo | hi;
}

/* Helper shared by fn_01e3f5fc & fn_01e3f708: effective slots until next wake */
static uint32_t bb_effective_wake_slots(void *slot, uint32_t cur_slots)
{
    if (fn_01e3f5a8(slot) == 0u) {
        return cur_slots;
    }
    uint8_t *ctx = *(uint8_t **)(void *)slot;
    uint32_t r9 = fn_01e3ea42(slot, 9u);
    uint32_t itv = fn_01e3f5d8(slot);
    uint32_t r5 = fn_01e3ea42(slot, 5u);
    uint32_t r3 = fn_01e3ea42(slot, 3u);
    uint32_t lat = (r9 >> 7) & 511u;
    uint32_t eff = cur_slots + lat * itv;
    if (ctx[355] != 0u) {
        uint32_t gap = (r5 - (r3 - 1u)) & 0xFFFFu;
        if (gap >= 2u && (lat + 1u) >= gap) {
            eff = cur_slots + (gap - 2u) * itv;
        }
    }
    return eff;
}

/* sub_01e3f5fc (30_text2_tu01.S:4803) — PHY LP op: query sleep budget (us) */
uint32_t fn_01e3f5fc(void *slot)
{
    uint8_t *ctx = *(uint8_t **)(void *)slot;
    volatile uint32_t *ble38 = AC632N_MMIO_PTR(uint32_t, 0x001C8038u);

    for (;;) {
        if ((ble38[0] & 2u) != 0u || fn_01e3e85e() != 0u) {
            return 0u;
        }
        if (ctx[355] == 1u) {
            uint32_t c3 = (fn_01e3ea42(slot, 3u) - 1u) & 0xFFFFu;
            uint32_t c5 = (fn_01e3ea42(slot, 5u) & 0xFFFFu) - 1u;
            if (c3 == c5) {
                return 0u;
            }
        }
        uint32_t rem = fn_01e3ea80(slot);
        uint32_t eff = bb_effective_wake_slots(slot, rem);
        uint32_t rem2 = fn_01e3ea80(slot);
        if (rem == 0u && rem2 > rem) {
            continue;
        }
        if (rem2 < 5u || (ble38[0] & 2u) != 0u || fn_01e3e85e() != 0u) {
            return 0u;
        }
        return (eff >= 4u) ? (eff * 625u - 2500u) : 0u;
    }
}

/* sub_01e3f6d0 (30_text2_tu01.S:4889) — PHY LP op: enter sleep */
void fn_01e3f6d0(void)
{
    volatile uint32_t *rf70 = AC632N_MMIO_PTR(uint32_t, 0x001CFC70u);
    volatile uint32_t *ble38 = AC632N_MMIO_PTR(uint32_t, 0x001C8038u);
    *rf70 |= 2u;
    *ble38 &= ~4u;
    *ble38 |= 32u;
    *ble38 |= 1u;
    if ((*ble38 & 256u) != 0u && ((*ble38 & 0xFFFFFC00u) != 6144u)) {
        fn_0200587e();
    }
}

/* sub_01e3f708 (30_text2_tu01.S:4914) — PHY LP op: wait sleep-sync & check budget */
void fn_01e3f708(void *slot, uint32_t extra_us)
{
    volatile uint32_t *ble38 = AC632N_MMIO_PTR(uint32_t, 0x001C8038u);
    while ((*ble38 & 8u) == 0u) {
    }
    volatile uint32_t *rf6c = AC632N_MMIO_PTR(uint32_t, 0x001CFC6Cu);
    while ((*rf6c & 2048u) != 0u) {
    }
    uint32_t guard_slots = (((*rf6c & 2047u) / 12u) + extra_us) / 625u + 1u;
    uint32_t rem = fn_01e3ea80(slot);
    uint32_t eff = bb_effective_wake_slots(slot, rem);
    if (eff <= guard_slots) {
        fn_0200587e();
    }
}

/* sub_01e3f7a8 (30_text2_tu01.S:4982) — write BB slot register by index */
void fn_01e3f7a8(void *slot, uint32_t reg_idx, uint32_t val)
{
    isr_write_reg(slot, val, 4080u, (reg_idx << 10) | 5u);
}

/* sub_01e3f7e8 (30_text2_tu01.S:5012) — PHY LP op: compensate BB clock on wake */
void fn_01e3f7e8(void *slot, uint32_t sleep_ticks)
{
    uint8_t *ctx = *(uint8_t **)(void *)slot;
    uint32_t slept_us = *(uint32_t *)(void *)g_ram_16d4 + fn_01e3c95a(sleep_ticks);
    uint32_t rem_slots = fn_01e3ea80(slot);
    if (rem_slots == 0u) {
        fn_0200587e();
    }

    uint32_t elapsed_slots = slept_us / 625u;
    uint32_t itv = fn_01e3f5d8(slot);
    uint8_t role = ctx[343];
    if (role == 7u) {
        elapsed_slots %= itv;
    }

    uint32_t next_slot = elapsed_slots + 1u;
    uint32_t adj = (rem_slots < next_slot) ? itv : 0u;
    int32_t comp_slots = (int32_t)(next_slot - adj);

    volatile uint32_t *ble38 = AC632N_MMIO_PTR(uint32_t, 0x001C8038u);
    ble38[2] = (uint32_t)comp_slots;
    ble38[3] = (uint32_t)(comp_slots >> 16);
    ble38[1] = slept_us % 625u;

    if ((role & 0xFEu) == 6u) {
        uint32_t itv2 = fn_01e3f5d8(slot);
        uint32_t first_us = (625u - ble38[4]) + (rem_slots & 0xFFFFu) * 625u;
        uint32_t extra = 0u;
        if (((rem_slots - (uint32_t)comp_slots) & 0xFFFFu) == (itv2 - 1u)) {
            if (ble38[4] + ble38[1] < 625u) {
                extra = 1u;
            }
        }
        uint32_t skipped = extra;
        if (slept_us >= first_us) {
            skipped = ((slept_us - first_us) / 625u) / itv2 + extra + 1u;
        }
        uint32_t skip16 = skipped & 0xFFFFu;

        if (fn_01e3f5a8(slot) != 0u) {
            uint32_t r6 = fn_01e3ea42(slot, 6u);
            uint32_t hop = (r6 >> 8) & 31u;
            uint32_t ch = ((r6 & 63u) + hop * skip16) % 37u;
            fn_01e3f7a8(slot, 6u, (r6 & 65472u) | ch);
        }

        uint8_t *cur = *(uint8_t **)(void *)slot;
        uint32_t r9 = fn_01e3ea42(slot, 9u);
        uint32_t lat = (r9 >> 7) & 511u;
        if (lat < skip16) {
            lat += *(uint16_t *)(void *)(cur + 350u);
        }
        uint32_t nlat = lat - skip16;

        uint32_t r2 = fn_01e3ea42(slot, 2u);
        fn_01e3f7a8(slot, 2u, (r2 & 65024u) | (nlat & 511u));
        fn_01e3f7a8(slot, 9u, (((nlat << 7) & 0xFFFFu) | (r9 & 63u) | 64u));
        fn_01e3f7a8(slot, 2u,
                    ((r2 & 0xFE00u) | (*(uint16_t *)(void *)(cur + 350u) & 511u)) & 0xFFFFu);
        uint32_t r3 = fn_01e3ea42(slot, 3u) & 0xFFFFu;
        fn_01e3f7a8(slot, 3u, r3 + skip16);
    }

    ble38[0] |= 4u;
}

/* sub_01e3f94c (30_text2_tu01.S:5150) — PHY LP op: post-wake sync */
void fn_01e3f94c(void *slot)
{
    volatile uint32_t *ble38 = AC632N_MMIO_PTR(uint32_t, 0x001C8038u);
    while ((*ble38 & 8u) != 0u) {
    }
    (void)fn_01e3ea80(slot);
    if ((int8_t)(*ble38 & 0xFFu) < 0) {
        *AC632N_MMIO_PTR(uint32_t, 0x001CFC70u) |= 2u;
    }
}

/* Inert mid-entry stubs suppressing absorbed shared-frame gates in 30_text2_tu01.S */
void fn_01e3e8c0(void) {}
void fn_01e3ea38(void) {}
void fn_01e3ec7a(void) {}
void fn_01e3f12a(void) {}
void fn_01e3f178(void) {}
void fn_01e3f466(void) {}

#else
typedef int tk5_ble_bb_isr_host_stub_t;
#endif /* !TK5_HOST_TEST */
