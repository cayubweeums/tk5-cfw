/* JieLi AC632N deep-sleep / low-power engine (fn_01e32e64).
 *
 * Dissolves the final gate of asm/reloc/10_text1_tu13.S (100% C for tu13.S).
 * Preserves exact nested IRQ lock depth, volatile MMIO ordering, dummy reads,
 * LRC coarse/medium/fine calibration loops, peripheral register save/restore,
 * voltage ramp-down/ramp-up, and post-wake P11 timer sync.
 */
#include <stddef.h>
#include <stdint.h>

#include "tk5/ram_layout.h"

#ifndef TK5_HOST_TEST

#define LP_MMIO8(addr)  (*(volatile uint8_t *)(uintptr_t)(addr))
#define LP_MMIO32(addr) (*(volatile uint32_t *)(uintptr_t)(addr))

/* RAM-resident .data_code helpers */
extern void fn_02005860(void);
extern void fn_02005864(void);
extern void fn_0200587e(void);
extern uint32_t fn_02006c06(void);
extern void fn_02006d02(void);

/* Low-power helper calls (10_text1_tu00.S) & 64-bit arithmetic */
extern void fn_01e12b6c(uint32_t stage);
extern void fn_01e12c80(void);
extern void fn_01e12d38(uint32_t mode);
extern uint32_t fn_01e12e3a(void *list_head);
extern uint32_t fn_01e12e78(void);
extern void fn_01e12e86(void);
extern uint32_t fn_01e12e9c(uint32_t timeout_us);
extern uint32_t fn_01e12f1a(void);
extern void fn_01e12f36(void *list_head, uint32_t timeout_us);
extern void fn_01e12f70(void);
extern uint32_t fn_01e12fb6(void);
extern uint32_t fn_01e12fba(void);
extern uint32_t fn_01e12fe8(uint32_t us);
extern uint64_t fn_01e2b926(uint32_t a_lo, uint32_t a_hi, uint32_t b_lo, uint32_t b_hi);
extern uint64_t fn_01e2baae(uint32_t n_lo, uint32_t n_hi, uint32_t d_lo, uint32_t d_hi);

/* Rodata anchors (asm/reloc/20_rodata.S) */
extern const uint8_t ro_01e35ebc[];
extern const uint8_t ro_01e35f40[];
extern const uint8_t ro_01e38ca2[];
extern const uint8_t ro_01e38d00[];

/* sub_01e32e64: FreeRTOS vPortSuppressTicksAndSleep deep-sleep engine. */
void fn_01e32e64(uint32_t expected_idle_time)
{
    (void)expected_idle_time;

    fn_02005860();
    __asm__ volatile("csync" ::: "memory");

    uint8_t *ram_38b0 = g_ram_38b0;
    if (ram_38b0[35] != 0u) {
        goto unlock1;
    }

    uint8_t *ram_7020 = g_ram_7020;
    if (ram_7020[51] == 0u) {
        goto unlock1;
    }

    uint8_t *ram_3ab0 = g_ram_3ab0;
    if (ram_7020[71] == 0u) {
        uint32_t min_cnt = (ram_3ab0[28] != 0u) ? 20u : 0u;
        if (g_ram_3348[0] < min_cnt) {
            goto unlock1;
        }
    }

    fn_02005860();
    __asm__ volatile("csync" ::: "memory");

    uint8_t mode = ram_7020[71];
    if (mode == 1u) {
        LP_MMIO8(0x001A1817u) |= 1u;
        mode = ram_7020[71];
        if (ram_7020[72] == mode) {
            goto after_mode_sync;
        }
        *(uint32_t *)(void *)(ram_7020 + 800u) = *(const uint32_t *)(const void *)(ram_7020 + 804u);
        fn_01e12c80();
        mode = ram_7020[71];
    }
    if (mode == 0u) {
        *(uint32_t *)(void *)(ram_7020 + 800u) = fn_02006c06();
        if (ram_7020[72] == 0u) {
            fn_01e12d38(0u);
            goto after_mode_sync;
        }
        fn_01e12d38(1u);
        mode = ram_7020[71];
    }
    ram_7020[72] = mode;

after_mode_sync:
    ;
    uint32_t t0 = fn_01e12e3a(ram_7020);
    uint8_t *list1_head = ram_7020 + 12u;
    uint32_t t1 = fn_01e12e3a(list1_head);
    uint32_t min_t = (t0 < t1) ? t0 : t1;
    if (min_t == 0u) {
        goto unlock2;
    }

    uint32_t wdt_ms = 0u;
    if ((LP_MMIO8(0x001A1F08u) & 16u) != 0u) {
        LP_MMIO8(0x001A1F08u) |= 64u;
        uint32_t sel = LP_MMIO8(0x001A1F08u) & 15u;
        wdt_ms = ((const uint32_t *)(const void *)ro_01e38d00)[sel];
    }
    uint32_t wdt_half_us = (wdt_ms * 1000u) >> 1;
    uint32_t sleep_req = (wdt_half_us != 0u && min_t > wdt_half_us) ? wdt_half_us : min_t;

    if (fn_01e12e78() != 0u) {
        fn_01e12e86();
        fn_0200587e();
    }

    uint32_t sleep_us;
    if (*(uint8_t **)(void *)(ram_7020 + 0u) != ram_7020) {
        if ((LP_MMIO8(0x001A1FD2u) & 32u) != 0u) {
            fn_01e12e86();
        }
        if (fn_01e12e9c(sleep_req) == 0u) {
            goto unlock2;
        }
        if ((LP_MMIO8(0x001A1FD2u) & 32u) != 0u) {
            fn_01e12e86();
        }
        sleep_us = fn_01e12f1a();
    } else {
        if (fn_01e12e9c(sleep_req) == 0u) {
            goto unlock2;
        }
        sleep_us = fn_01e12f1a();
        if (sleep_us != (uint32_t)-2) {
            LP_MMIO32(0x001E3E00u) |= 32u;
        }
    }

    fn_01e12f36(ram_7020, sleep_us);
    fn_01e12f36(list1_head, sleep_us);

    /* Query lp_target_table[+4] sleep-level callbacks */
    uint32_t lp_level = 0u;
    for (const uint8_t *p = ro_01e35ebc; p < ro_01e35f40; p += 12u) {
        uint32_t (*cb)(void) = *(uint32_t (**)(void))(const void *)(p + 4u);
        if (cb != (uint32_t (*)(void))0) {
            if (cb() != 0u) {
                cb = *(uint32_t (**)(void))(const void *)(p + 4u);
                if (cb() == 1u) {
                    lp_level = 1u;
                    break;
                }
                cb = *(uint32_t (**)(void))(const void *)(p + 4u);
                (void)cb();
            }
        }
    }
    *(uint32_t *)(void *)(ram_7020 + 28u) = lp_level;
    fn_01e12b6c(0u);

    /* Optional LRC / RC oscillator calibration */
    if (ram_7020[71] == 0u && g_ram_55d4[0] != 0u) {
        uint32_t saved_1920 = LP_MMIO32(0x001E1920u);
        LP_MMIO32(0x001E1920u) = (LP_MMIO32(0x001E1920u) & 0xFFFFFFE3u) | 8u;
        LP_MMIO32(0x001E0014u) = (LP_MMIO32(0x001E0014u) & 0x1FFFFFFFu) | 0x80000000u;
        LP_MMIO32(0x001E1924u) |= 2048u;
        LP_MMIO32(0x001E1920u) |= 0x40000000u;
        LP_MMIO32(0x001E1924u) = (LP_MMIO32(0x001E1924u) & 0xFFFFFFF8u) | 3u;

        uint32_t target_num = (uint32_t)g_ram_55dc[0] << 12;
        uint32_t target = target_num / 24u;

        /* Coarse 5-step binary search on bits [8:4] of 0x1E1924 */
        uint32_t cur = 15u;
        uint32_t hi_meas = 0u, lo_meas = 0u, hi_val = 0u, lo_val = 0u;
        for (uint32_t i = 0u; i < 5u; i++) {
            uint32_t cur_b = cur & 0xFFu;
            LP_MMIO32(0x001E1924u) = (LP_MMIO32(0x001E1924u) & ~(0x1Fu << 4)) | ((cur_b & 0x1Fu) << 4);
            fn_01e12f70();
            uint32_t m = LP_MMIO32(0x001E1104u);
            uint32_t step = (i < 4u) ? (1u << (3u - i)) : 0u;
            if (m > target) {
                hi_meas = m;
                hi_val = cur;
                cur = cur_b + step;
            } else {
                lo_meas = m;
                lo_val = cur;
                cur = cur_b - step;
            }
        }
        uint32_t best_coarse = ((target - lo_meas) < (hi_meas - target)) ? lo_val : hi_val;
        LP_MMIO32(0x001E1924u) = (LP_MMIO32(0x001E1924u) & ~(0x1Fu << 4)) | ((best_coarse & 0x1Fu) << 4);

        /* Medium 3-step binary search on bits [2:0] of 0x1E1924 */
        uint32_t fine = 3u;
        for (uint32_t i = 0u; i < 3u; i++) {
            LP_MMIO32(0x001E1924u) = (LP_MMIO32(0x001E1924u) & ~7u) | (fine & 7u);
            fn_01e12f70();
            uint32_t m = LP_MMIO32(0x001E1104u);
            uint32_t step = (i < 2u) ? (1u << (1u - i)) : 0u;
            uint32_t fine_b = fine & 0xFFu;
            fine = fine_b + ((m > target) ? (0u - step) : step);
        }

        LP_MMIO32(0x001E1924u) &= ~2048u;
        LP_MMIO32(0x001E1920u) &= ~0x40000000u;
        LP_MMIO32(0x001E1920u) = (LP_MMIO32(0x001E1920u) & ~(7u << 2)) | (((saved_1920 >> 2) & 7u) << 2);

        uint32_t saved2_1920 = LP_MMIO32(0x001E1920u);
        LP_MMIO32(0x001E1920u) = (LP_MMIO32(0x001E1920u) & 0xFFFFFFE3u) | 8u;
        (void)LP_MMIO32(0x001E1924u);
        uint32_t reg_1924 = LP_MMIO32(0x001E1924u);
        LP_MMIO32(0x001E0014u) = (LP_MMIO32(0x001E0014u) & 0x1FFFFFFFu) | 0x80000000u;
        LP_MMIO32(0x001E1924u) |= 2048u;
        LP_MMIO32(0x001E1920u) |= 0x40000000u;

        uint32_t center = reg_1924 & 7u;
        if (center <= 2u) {
            center = 2u;
        }
        if (center > 5u) {
            center = 5u;
        }

        uint32_t lo_b = target - 5u;
        uint32_t hi_b = target + 5u;
        uint32_t best_err = 0xFFFFFFFFu;
        uint32_t best_val = 0u;
        uint32_t first_hit = 255u;
        uint32_t last_hit = 255u;

        for (uint32_t k = 0u; k < 5u; k++) {
            uint32_t cand = (uint32_t)ro_01e38ca2[k] + center;
            LP_MMIO32(0x001E1924u) = (LP_MMIO32(0x001E1924u) & ~7u) | (cand & 7u);
            fn_01e12f70();
            uint32_t m = LP_MMIO32(0x001E1104u);
            int32_t diff = (int32_t)(m - target);
            uint32_t abs_err = (uint32_t)((diff < 0) ? -diff : diff) & 0xFFu;
            if (best_err > abs_err) {
                best_val = (uint32_t)ro_01e38ca2[k] + center;
                best_err = abs_err;
            }
            if (m < hi_b && m > lo_b) {
                if ((first_hit & 0xFFu) == 255u) {
                    first_hit = k;
                }
                last_hit = k;
            }
        }
        if (best_err < 5u) {
            uint32_t f = first_hit & 0xFFu;
            uint32_t l = last_hit & 0xFFu;
            uint32_t mid = (f + (uint32_t)((int32_t)(l - f) / 2)) & 0xFFu;
            best_val = (uint32_t)ro_01e38ca2[mid] + center;
        }
        LP_MMIO32(0x001E1924u) = (LP_MMIO32(0x001E1924u) & ~7u) | (best_val & 7u);
        fn_01e12f70();
        (void)LP_MMIO32(0x001E1104u);
        LP_MMIO32(0x001E1924u) &= ~2048u;
        LP_MMIO32(0x001E1920u) &= ~0x40000000u;
        LP_MMIO32(0x001E1920u) = (LP_MMIO32(0x001E1920u) & ~(7u << 2)) | (((saved2_1920 >> 2) & 7u) << 2);
    }

    /* Pre-sleep hook stage 1 */
    void (*pre_cb)(uint32_t) = *(void (**)(uint32_t))(void *)(ram_7020 + 816u);
    if (pre_cb != (void (*)(uint32_t))0) {
        pre_cb(1u);
    }

    /* Save & clear peripheral MMIO banks into ram_7020 + 80..620 */
    uint32_t *save = (uint32_t *)(void *)(ram_7020 + 80u);
    volatile uint32_t *m0 = (volatile uint32_t *)(uintptr_t)0x001E1900u;
    for (uint32_t i = 0u; i < 8u; i++) {
        save[i] = m0[i];
        m0[i] = 0u;
    }
    *(uint32_t *)(void *)(ram_7020 + 112u) = LP_MMIO32(0x001E1920u);
    *(uint32_t *)(void *)(ram_7020 + 116u) = LP_MMIO32(0x001E1924u);

    uint32_t *save1 = (uint32_t *)(void *)(ram_7020 + 120u);
    volatile uint32_t *m1 = (volatile uint32_t *)(uintptr_t)0x001E1928u;
    for (uint32_t i = 0u; i < 20u; i++) {
        save1[i] = m1[i];
        m1[i] = 0u;
    }

    uint32_t *save2 = (uint32_t *)(void *)(ram_7020 + 200u);
    volatile uint32_t *m2 = (volatile uint32_t *)(uintptr_t)0x001E5700u;
    for (uint32_t i = 0u; i < 57u; i++) {
        save2[i] = m2[i];
        m2[i] = 0u;
    }

    uint32_t *save3 = (uint32_t *)(void *)(ram_7020 + 428u);
    volatile uint32_t *m3 = (volatile uint32_t *)(uintptr_t)0x001E5600u;
    for (uint32_t i = 0u; i < 30u; i++) {
        save3[i] = m3[i];
        m3[i] = 0u;
    }

    uint32_t *gpio_save = (uint32_t *)(void *)(ram_7020 + 548u);
    gpio_save[0]  = LP_MMIO32(0x001E5008u);
    gpio_save[1]  = LP_MMIO32(0x001E500Cu);
    gpio_save[2]  = LP_MMIO32(0x001E5020u);
    gpio_save[3]  = LP_MMIO32(0x001E5010u);
    gpio_save[4]  = LP_MMIO32(0x001E5014u);
    gpio_save[5]  = LP_MMIO32(0x001E5108u);
    gpio_save[6]  = LP_MMIO32(0x001E510Cu);
    gpio_save[7]  = LP_MMIO32(0x001E5120u);
    gpio_save[8]  = LP_MMIO32(0x001E5110u);
    gpio_save[9]  = LP_MMIO32(0x001E5114u);
    gpio_save[10] = LP_MMIO32(0x001E5400u);
    gpio_save[11] = LP_MMIO32(0x001E1800u);
    gpio_save[12] = LP_MMIO32(0x001E1804u);
    gpio_save[13] = LP_MMIO32(0x001E5424u);
    gpio_save[14] = LP_MMIO32(0x001E5A00u);
    gpio_save[15] = LP_MMIO32(0x001E5A04u);
    gpio_save[16] = LP_MMIO32(0x001E3100u);
    LP_MMIO32(0x001E3100u) = 0u;
    gpio_save[17] = (LP_MMIO8(0x001A189Au) >> 4) & 1u;
    LP_MMIO8(0x001A189Au) &= (uint8_t)~16u;
    gpio_save[18] = LP_MMIO8(0x001A1897u) & 1u;
    LP_MMIO8(0x001A1897u) |= 1u;

    /* Pre-sleep hook stage 2 */
    pre_cb = *(void (**)(uint32_t))(void *)(ram_7020 + 816u);
    if (pre_cb != (void (*)(uint32_t))0) {
        pre_cb(2u);
    }

    uint32_t keep_osc = 0u;
    if (*(const uint32_t *)(const void *)(ram_7020 + 28u) == 1u) {
        keep_osc = ram_7020[56] & 1u;
    }

    LP_MMIO32(0x001E000Cu) |= 1u;
    LP_MMIO32(0x001E0010u) = (LP_MMIO32(0x001E0010u) & 0xFFFFF8FFu) | 768u;
    __asm__ volatile("csync" ::: "memory");
    *(uint32_t *)(void *)(ram_3ab0 + 0u) = LP_MMIO32(0x001E0008u);
    LP_MMIO32(0x001E0008u) = 0u;

    uint32_t lp_flag = *(const uint32_t *)(const void *)(ram_7020 + 28u);
    uint8_t lp_mode = ram_7020[71];
    if (lp_flag == 1u || lp_mode == 1u) {
        uint32_t bit25 = (lp_flag == 1u) ? (1u << 25) : 0u;
        uint32_t f0 = (LP_MMIO32(0x001E1920u) >> 6) & 31u;
        uint32_t f1 = (LP_MMIO32(0x001E1920u) >> 11) & 15u;
        uint32_t f2 = (LP_MMIO32(0x001E1920u) >> 15) & 15u;
        do {
            if (f0 > 3u) {
                f0--;
            }
            if (f1 > 3u) {
                f1--;
            }
            if (f2 > 3u) {
                f2--;
            }
            LP_MMIO32(0x001E1920u) = ((f0 << 6) & 1984u) | bit25 |
                                     ((f1 << 11) & 30720u) |
                                     ((f2 << 15) & 491520u) | 419954689u;
        } while (f0 != 3u || f1 != 3u || f2 != 3u);

        LP_MMIO32(0x001E1924u) = 169203u | ((lp_mode == 1u ? 1u : 0u) << 14);
    }

    if (keep_osc == 0u) {
        LP_MMIO32(0x001E4700u) &= ~3u;
        if (lp_mode != 1u) {
            LP_MMIO32(0x001E1920u) &= ~1u;
        }
    }

    LP_MMIO8(0x001A1895u) = (uint8_t)((LP_MMIO8(0x001A1895u) & 199u) | ((ram_7020[812] << 3) & 56u));
    ram_38b0[26] = LP_MMIO8(0x001A0FADu);
    if (fn_01e12fb6() != 0u) {
        LP_MMIO8(0x001A0FADu) = (uint8_t)(LP_MMIO8(0x001A0FADu) + 4u);
    }

    /* Enter RAM-resident deep-sleep WFI and resume on wakeup */
    fn_02006d02();

    /* Restore peripheral banks and ramp 0x1E1920 back up */
    for (uint32_t i = 0u; i < 8u; i++) {
        m0[i] = save[i];
    }

    uint32_t target_1920 = *(const uint32_t *)(const void *)(ram_7020 + 112u);
    uint32_t t_f0 = (target_1920 >> 6) & 31u;
    uint32_t t_f1 = (target_1920 >> 11) & 15u;
    uint32_t t_f2 = (target_1920 >> 15) & 15u;
    uint32_t c_f0 = (LP_MMIO32(0x001E1920u) >> 6) & 31u;
    uint32_t c_f1 = (LP_MMIO32(0x001E1920u) >> 11) & 15u;
    uint32_t c_f2 = (LP_MMIO32(0x001E1920u) >> 15) & 15u;
    uint32_t base_1920 = target_1920 & 0xFFF8003Fu;
    do {
        if (t_f0 > c_f0) {
            c_f0++;
        }
        if (t_f1 > c_f1) {
            c_f1++;
        }
        if (t_f2 > c_f2) {
            c_f2++;
        }
        LP_MMIO32(0x001E1920u) = base_1920 | ((c_f0 << 6) & 1984u) |
                                 ((c_f1 << 11) & 30720u) |
                                 ((c_f2 << 15) & 491520u);
    } while (c_f0 != t_f0 || c_f1 != t_f1 || c_f2 != t_f2);

    LP_MMIO32(0x001E1924u) = *(const uint32_t *)(const void *)(ram_7020 + 116u);
    for (uint32_t i = 0u; i < 20u; i++) {
        m1[i] = save1[i];
    }
    for (uint32_t i = 0u; i < 57u; i++) {
        m2[i] = save2[i];
    }
    for (uint32_t i = 0u; i < 30u; i++) {
        m3[i] = save3[i];
    }

    LP_MMIO32(0x001E5008u) = gpio_save[0];
    LP_MMIO32(0x001E500Cu) = gpio_save[1];
    LP_MMIO32(0x001E5020u) = gpio_save[2];
    LP_MMIO32(0x001E5010u) = gpio_save[3];
    LP_MMIO32(0x001E5014u) = gpio_save[4];
    LP_MMIO32(0x001E5108u) = gpio_save[5];
    LP_MMIO32(0x001E510Cu) = gpio_save[6];
    LP_MMIO32(0x001E5120u) = gpio_save[7];
    LP_MMIO32(0x001E5110u) = gpio_save[8];
    LP_MMIO32(0x001E5114u) = gpio_save[9];
    LP_MMIO32(0x001E5400u) = gpio_save[10];
    LP_MMIO32(0x001E1800u) = gpio_save[11];
    LP_MMIO32(0x001E1804u) = gpio_save[12];
    LP_MMIO32(0x001E5424u) = gpio_save[13];
    LP_MMIO32(0x001E5A00u) = gpio_save[14];
    LP_MMIO32(0x001E5A04u) = gpio_save[15];
    LP_MMIO32(0x001E3100u) = gpio_save[16];
    LP_MMIO32(0x001E3100u) |= 64u;

    LP_MMIO8(0x001A189Au) = (uint8_t)((LP_MMIO8(0x001A189Au) & 0xEFu) | ((gpio_save[17] << 4) & 16u));
    LP_MMIO8(0x001A1897u) = (uint8_t)((LP_MMIO8(0x001A1897u) & 0xFEu) | (gpio_save[18] & 1u));

    void (*post_cb)(uint32_t) = *(void (**)(uint32_t))(void *)(ram_7020 + 820u);
    if (post_cb != (void (*)(uint32_t))0) {
        post_cb(sleep_us);
    }
    fn_01e12b6c(1u);

    if (ram_7020[49] != 0u) {
        fn_01e12e86();
        if (ram_7020[49] != 0u) {
            fn_0200587e();
        }
    }

    uint8_t *list0_first = *(uint8_t **)(void *)(ram_7020 + 0u);
    uint32_t active = fn_01e12e78();
    if (list0_first == ram_7020) {
        if (active != 0u) {
            sleep_us = fn_01e12fba();
        }
        LP_MMIO8(0x001A1FD1u) &= (uint8_t)~1u;
        LP_MMIO8(0x001A1FD2u) |= 16u;
    } else {
        if (active != 0u) {
            uint32_t b0 = LP_MMIO8(0x001A1FD4u);
            uint32_t b1 = LP_MMIO8(0x001A1FD5u);
            uint32_t b2 = LP_MMIO8(0x001A1FD6u);
            uint32_t b3 = LP_MMIO8(0x001A1FD7u);
            LP_MMIO8(0x001A1FD3u) |= 64u;
            __asm__ volatile("nop\n\tnop" ::: "memory");
            while ((int8_t)LP_MMIO8(0x001A1FD3u) >= 0) {
            }
            uint32_t t_target = b0 | (b1 << 8) | (b2 << 16) | (b3 << 24);
            uint32_t c0 = LP_MMIO8(0x001A1FDCu);
            uint32_t c1 = LP_MMIO8(0x001A1FDDu);
            uint32_t c2 = LP_MMIO8(0x001A1FDEu);
            uint32_t c3 = LP_MMIO8(0x001A1FDFu);
            uint32_t t_now = c0 | (c1 << 8) | (c2 << 16) | (c3 << 24);

            uint64_t prod = fn_01e2b926(t_target - t_now, 0u, 1000000u, 0u);
            uint32_t clk_hz = *(const uint32_t *)(const void *)(ram_7020 + 800u);
            uint32_t rem_us = (uint32_t)fn_01e2baae((uint32_t)prod, (uint32_t)(prod >> 32), clk_hz, 0u);

            if ((*(const uint32_t *)(const void *)(ram_7020 + 36u) + 300u) < rem_us) {
                uint32_t total_ticks = fn_01e12fe8(fn_01e12fba() + 600u);
                uint32_t sub_ticks = total_ticks - fn_01e12fe8(300u);
                LP_MMIO8(0x001A1FDBu) = (uint8_t)(sub_ticks >> 24);
                LP_MMIO8(0x001A1FDAu) = (uint8_t)(sub_ticks >> 16);
                LP_MMIO8(0x001A1FD9u) = (uint8_t)(sub_ticks >> 8);
                LP_MMIO8(0x001A1FD8u) = (uint8_t)sub_ticks;
                LP_MMIO8(0x001A1FD7u) = (uint8_t)(total_ticks >> 24);
                LP_MMIO8(0x001A1FD6u) = (uint8_t)(total_ticks >> 16);
                LP_MMIO8(0x001A1FD5u) = (uint8_t)(total_ticks >> 8);
                LP_MMIO8(0x001A1FD4u) = (uint8_t)total_ticks;

                sleep_us = fn_01e12f1a();
                uint8_t s1 = LP_MMIO8(0x001A1FD2u);
                uint8_t s2 = LP_MMIO8(0x001A1FD2u);
                uint8_t flags = (uint8_t)((s1 & 32u) | (s2 & 0x80u));
                ram_7020[49] = flags;
                if ((flags & 160u) != 0u) {
                    fn_01e12e86();
                }
            }
        }

        do {
            if ((LP_MMIO8(0x001A1FD2u) & 32u) != 0u) {
                LP_MMIO8(0x001A1FD2u) |= 16u;
                ram_7020[48] = 0u;
                uint8_t *node = *(uint8_t **)(void *)(ram_7020 + 0u);
                while (node != ram_7020) {
                    uint8_t *ops = *(uint8_t **)(void *)(node + 12u);
                    uint8_t *next = *(uint8_t **)(void *)(node + 0u);
                    if (ops != (uint8_t *)0) {
                        void (*cb)(void *, uint32_t) = *(void (**)(void *, uint32_t))(void *)(ops + 16u);
                        if (cb != (void (*)(void *, uint32_t))0) {
                            cb(*(void **)(void *)(node + 8u), sleep_us);
                        }
                    }
                    node = next;
                }
                node = *(uint8_t **)(void *)(ram_7020 + 0u);
                while (node != ram_7020) {
                    uint8_t *ops = *(uint8_t **)(void *)(node + 12u);
                    uint8_t *next = *(uint8_t **)(void *)(node + 0u);
                    if (ops != (uint8_t *)0) {
                        void (*cb)(void *, uint32_t) = *(void (**)(void *, uint32_t))(void *)(ops + 20u);
                        if (cb != (void (*)(void *, uint32_t))0) {
                            cb(*(void **)(void *)(node + 8u), sleep_us);
                        }
                    }
                    node = next;
                }
            }
        } while ((int8_t)LP_MMIO8(0x001A1FD2u) >= 0);
    }

    LP_MMIO8(0x001A1FD2u) |= 64u;
    ram_7020[48] = 0u;
    uint8_t *node = *(uint8_t **)(void *)list1_head;
    while (node != list1_head) {
        uint8_t *ops = *(uint8_t **)(void *)(node + 12u);
        uint8_t *next = *(uint8_t **)(void *)(node + 0u);
        if (ops != (uint8_t *)0) {
            void (*cb)(void *, uint32_t) = *(void (**)(void *, uint32_t))(void *)(ops + 16u);
            cb(*(void **)(void *)(node + 8u), sleep_us);
        }
        node = next;
    }

    LP_MMIO8(0x001A1817u) &= (uint8_t)~1u;
    while ((LP_MMIO8(0x001A1FF4u) & 8u) == 0u) {
        __asm__ volatile("idle" ::: "memory");
    }
    LP_MMIO8(0x001A1FF3u) = 8u;
    LP_MMIO8(0x001A1FF1u) = ram_38b0[27];

unlock2:
    fn_02005864();
unlock1:
    fn_02005864();
}

#endif /* TK5_HOST_TEST */
