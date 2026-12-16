/* NON_MATCHING — charge LED event names. Hardware color (red/green) not
 * proven from strings alone; charge vs full maps to ids 3|4 vs 5.
 *
 * Cite-only deepening (2026-12-14):
 * - ROM PWM cb @0x4af8 declare-only (led_fw.h); 0x4504 dual-use CLOSED ≠ LIVE TX.
 * - Flash vehicle = packer-valid CDN UFW (BOOT-PATH.md), not smoke ELF.
 */
#include "led_fw.h"

const char *tk5_led_evt_name(uint8_t id)
{
    switch (id) {
    case TK5_LED_EVT_CHARGE_A:
        return "charge_A";
    case TK5_LED_EVT_CHARGE_B:
        return "charge_B";
    case TK5_LED_EVT_CHARG_FULL:
        return "charg_full";
    default:
        return 0;
    }
}

/* Declare-only: .lst call with opcode 230 / mode byte / flag. */
uint32_t tk5_led_rom_op230(uint32_t opcode, uint32_t mode_b, uint32_t flag1,
                           uint8_t *arg_byte);

/* Device-side draft of FUN_01e02eb6 (Gate A 40) — gated ROM op230.
 * .lst: if b[0x38B0+140]==0 →0; else stash r1, call (230, b[+6], 1, &byte).
 * INCLUDE_ASM keep. */
uint32_t tk5_led_gated_op230(uint8_t arg_byte)
{
    volatile uint8_t *st = (volatile uint8_t *)(uintptr_t)0x38B0u;
    uint8_t gate = st[140];                                  /* .lst b[r2+140] */
    uint8_t mode;
    uint8_t tmp;

    if (gate == 0u)
        return 0u;
    mode = st[6];                                            /* .lst b[r2+6] */
    tmp = arg_byte;                                          /* .lst b[sp+3]=r1 */
    return tk5_led_rom_op230(230u, mode, 1u, &tmp);
}

/* Declare-only: tbb case arms jump outside Gate A 46 (.lst +0x12 tbb). */
void tk5_led_pwm_stop_tbb(int32_t idx);
/* Declare-only helper (.lst call rel −2982 → VA 0x1E04D74; no units.json row). */
void tk5_led_pwm_stop_helper(void);

/* Device-side draft of FUN_01e0591a (Gate A 46) — PWM stop.
 * .lst: idx=[0x4400+272]-1; if idx>13 → [0x4570]=6 + helper; else tbb[idx].
 * INCLUDE_ASM keep; units.json not flipped. */
void tk5_led_pwm_stop(void)
{
    volatile uint8_t *base = (volatile uint8_t *)(uintptr_t)0x4400u;
    int32_t idx = (int32_t)(*(volatile uint32_t *)(base + 272)) - 1; /* .lst +0x8/+0xc */

    if (idx > 13) {                                          /* .lst +0xe if (r0 > 13) */
        *(volatile uint32_t *)(base + 368) = 6u;             /* .lst +0x22/+0x24 → @0x4570 */
        tk5_led_pwm_stop_helper();                           /* .lst +0x28 call */
        return;
    }
    tk5_led_pwm_stop_tbb(idx);                               /* .lst +0x12 tbb — arms declare-only */
}

/* Device-side draft of FUN_01e04d88 (Gate A stock_size=18 AUTHORITATIVE @0x1E04D88) —
 * absolute base 0x4A70; b[+33]=0; b[+113]=0; rts. Fully inline zero-call.
 * void(void). INCLUDE_ASM keep. */
void tk5_led_clear_bytes_04d88(void)
{
    volatile uint8_t *base = (volatile uint8_t *)(uintptr_t)0x4A70u; /* .lst +0x0: r0=19056 */

    base[33] = 0u;                                           /* .lst +0x6/+0x8: r1=0; b[r0+33]=r1 */
    base[113] = 0u;                                          /* .lst +0xc: b[r0+113]=r1 */
                                                             /* .lst +0x10: rts */
}

/* Device-side draft of FUN_01e05d82 (Gate A stock_size=12 AUTHORITATIVE @0x1E05D82) —
 * r0=0x4400; return zero-ext b[r0+335] (= TK5_RAM_LED_READY @0x454F); rts.
 * Fully inline zero-call. INCLUDE_ASM keep. */
uint32_t tk5_led_ready_05d82(void)
{
    volatile uint8_t *base = (volatile uint8_t *)(uintptr_t)0x4400u; /* .lst +0x0: r0=17408 */

    return (uint32_t)base[335];                              /* .lst +0x6: b[r0+335] → 0x454F */
                                                             /* .lst +0xa: rts */
}

/* Device-side draft of FUN_01e158ce (Gate A stock_size=20 AUTHORITATIVE @0x1E158CE) —
 * absolute base 0x7020; if b[+50]!=0 then b[+48]=1; else skip; rts.
 * Fully inline zero-call. void(void). INCLUDE_ASM keep. */
void tk5_led_slot7020_arm_158ce(void)
{
    volatile uint8_t *base = (volatile uint8_t *)(uintptr_t)0x7020u; /* .lst +0x0: r0=28704 */

    if (base[50] == 0u)                                      /* .lst +0x6/+0xa: b[r0+50]; if ==0 goto rts */
        return;
    base[48] = 1u;                                           /* .lst +0xc/+0xe: r1=1; b[r0+48]=r1 */
                                                             /* .lst +0x12: rts */
}
