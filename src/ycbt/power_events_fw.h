/* Power/selfcheck event table @ 0x1e38818 stride 0x1c (NON_MATCHING).
 * Host: parity/ycbt_power_events.*; LED/charge visual: led_fw.h (evt 3/4/5).
 * Dispatch: FUN_01e068dc(id, on) — "app_led_set".
 *
 * Cite-only deepening (2026-12-14):
 * - Soft-poweroff is POWER_LOW-only halt (FUN_01e07228…); NOT ADV quiet
 *   (ADV = CUS_ADVT/ADVT; 0x0208 USERLOG-only — ADV-DARK-FINDINGS.md).
 * - Charge/LED evt ids 3/4/5 cross-cite led_fw; fuel % @0xb11 ≠ this leaf.
 * - ROM halt / charge cbs stay declare-only (NAMED-RAM.md); no invent.
 */
#ifndef TK5_YCBT_POWER_EVENTS_FW_H
#define TK5_YCBT_POWER_EVENTS_FW_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define TK5_PWR_EVT_STRIDE  0x1cu
#define TK5_PWR_EVT_COUNT   11u
#define TK5_PWR_EVT_BASE_VA 0x01e38818u

#define TK5_PWR_BATLOW      2u
#define TK5_PWR_BLE_CON     3u
#define TK5_PWR_CHARGE      4u
#define TK5_PWR_CHARG_FULL  5u

typedef struct {
    uint8_t id;
    uint8_t flags;
    uint32_t param;
    const char *name;
} tk5_pwr_evt_t;

extern const tk5_pwr_evt_t TK5_PWR_EVT_TABLE[TK5_PWR_EVT_COUNT];

const tk5_pwr_evt_t *tk5_pwr_evt_by_id(uint8_t id);

/* Soft-poweroff chain (POWER_LOW only) — WAVE67-FINDINGS.md / POWER-FINDINGS.md;
 * ADV-DARK-FINDINGS.md §2 confirms it is a halt/reboot path, NOT an ADV pause.
 * FUN_01e07228 → 05d08(1) → 07016 → sleep(200) [func_0x02106db8] → 06cc0
 *   → schedules FUN_01e32592(…, SUB_01e0ee86, 300) → delayed ROM halt (WAVE69). */
#define TK5_PWR_STR_SOFT_POWEROFF 0x01e36447u /* "POWER_LOW TO SOFT_POWEROFF"
                                               * (frame/app-strings.txt:1485, POWER-FINDINGS.md) */
uint32_t FUN_01e07228(void); /* logs POWER_LOW TO SOFT_POWEROFF via FUN_01e041a0;
                              * MATCHING asm size=30 (asm/FUN_01e07228.s) */
void FUN_01e05d08(uint32_t mode); /* mode 1 = soft-off path; 0 = Recover_off
                                   * (Parse.* factory path, ADV-DARK-FINDINGS.md) */
/* Device-side NON_MATCHING draft of FUN_01e05d08 (36B). */
void tk5_pwr_quiesce_mode(uint32_t mode);
void FUN_01e07016(void);          /* I2C down via FUN_01e06fe2 (WAVE71-FINDINGS.md) */
/* Device-side NON_MATCHING draft of FUN_01e07016 (38B). */
void tk5_pwr_i2c_down(void);
void FUN_01e06cc0(void);          /* schedules the delayed ROM halt (WAVE71/69) */
/* Device-side NON_MATCHING draft of FUN_01e06cc0. */
void tk5_soft_poweroff_schedule(void);
/* Device-side NON_MATCHING draft of FUN_01e07228. */
void tk5_soft_poweroff_entry(void);

/* Device-side NON_MATCHING draft of FUN_01e00e0a (42B) — object teardown if flag set.
 * WAVE72: "object teardown if obj+0x11 set"; WAVE71: free via 00e0a for slot 03a2c. */
uint32_t tk5_obj_teardown_if_flag(void *obj);

/* Device-side NON_MATCHING draft of FUN_01e06ed0 (44B) — object setup/alloc if flag set.
 * Sibling of tk5_obj_teardown_if_flag; Gate A stock_size=44 AUTHORITATIVE; INCLUDE_ASM keep. */
uint32_t tk5_obj_setup_if_flag(void *obj);

/* Device-side NON_MATCHING draft of FUN_01e148f6 (44B) — object wait/half-equal poll.
 * Sibling of tk5_obj_setup_if_flag / tk5_obj_teardown_if_flag; Gate A stock_size=44
 * AUTHORITATIVE; INCLUDE_ASM keep; rel-call step helper declare-only (VA 0x1E146C8). */
uint32_t tk5_obj_wait_half_eq(void *obj, uint16_t expect);

/* Device-side NON_MATCHING draft of FUN_01e14834 (Gate A stock_size=52 AUTHORITATIVE @0x1E14834) —
 * obj half-range probe leaf. Sibling of tk5_obj_wait_half_eq; all three call targets declare-only
 * (next-insn PC-relative VAs: arm 0x1E2D426 no units row; step 0x1E2BFEA no units row; find-by-half
 * 0x1E2C00E = FUN_01e2c00e units row size 46, mirrored as local extern — fatfs_fw.* not edited).
 * Retry re-enters before the step call (.lst annotations +0x12; next-insn decode confirms —
 * skips arm). Gate A stock_size=52 AUTHORITATIVE; INCLUDE_ASM keep; do not flip units.json kind. */
uint32_t tk5_obj_half_range_probe(uint16_t bound);

/* Device-side NON_MATCHING draft of FUN_01e15bd8 (44B) — obj slot clear @ 0x3AB0+168.
 * Sibling of tk5_obj_teardown_if_flag / tk5_obj_setup_if_flag / tk5_obj_wait_half_eq;
 * Gate A stock_size=44 AUTHORITATIVE; indirect/vtable ops declare-only
 * (tk5_obj_slot_op_a/b/c/d); INCLUDE_ASM keep — do not flip units.json kind. */
void tk5_obj_slot_clear_3ab0(void);

/* Device-side NON_MATCHING draft of FUN_01e15744 (Gate A 42) — pick @0x3AB0+72/+68 then apply.
 * Gate A stock_size=42 AUTHORITATIVE; ROM/tail helpers declare-only; INCLUDE_ASM keep. */
void tk5_obj_slot_pick_apply_bail(void); /* .lst +0x1e ROM-range call */
void tk5_obj_slot_pick_apply_tail(void *fn, uint32_t arg); /* .lst +0x28 goto */
void tk5_obj_slot_pick_apply(uint32_t use_hi_slot, uint32_t arg);

/* Device-side NON_MATCHING draft of FUN_01e157e4 (Gate A 40) — clear +22, bump +21, vtable.
 * Gate A stock_size=40 AUTHORITATIVE; ROM/vtable helpers declare-only; INCLUDE_ASM keep. */
void tk5_obj_byte21_rom_a(void); /* .lst +0x4 ROM-range call */
void tk5_obj_byte21_rom_b(void); /* .lst +0x1c ROM-range call */
void tk5_obj_byte21_bump_vt(void *obj);

/* Device-side NON_MATCHING draft of FUN_01e157ba (Gate A 42) — bump cnt @obj-16; insert if was 0.
 * Gate A stock_size=42 AUTHORITATIVE; ROM helpers declare-only; INCLUDE_ASM keep. */
void tk5_obj_list_rom_enter(void); /* .lst +0x4 ROM-range call */
void tk5_obj_list_rom_exit(void);  /* .lst +0x26 ROM-range goto */
void tk5_obj_list_insert_if_fresh(void *obj);

/* Device-side NON_MATCHING draft of FUN_01e0ee86 (78B). */
void tk5_soft_poweroff_halt_cb(void);

/* Quiesce helpers called by 05d08(1)/07016/06cc0 — declare-only, bodies stay
 * MATCHING asm; roles per WAVE71-FINDINGS.md + WAVE72-FINDINGS.md.
 * Sizes cited from q32s-out/all-fns.txt / all-fns-ge1.txt. */
void    FUN_01e041a0(const char *msg); /* USERLOG sink; size=282 (all-fns.txt:93) */
void    FUN_01e05af2(void);            /* BLE/stack teardown, uses bRam00003a28; size=170 (all-fns.txt:185) */
/* Device-side NON_MATCHING draft of FUN_01e05af2 (170B). */
void    tk5_pwr_ble_teardown(void);
/* Device-side NON_MATCHING draft of FUN_01e05c84 (42B). */
void    tk5_pwr_soft_flag_clear(void);
/* Device-side NON_MATCHING draft of FUN_01e05cde (42B). */
void    tk5_pwr_mmio_bit5(uint32_t enable);
void    FUN_01e06fe2(void);            /* I2C pad isolate @0x1e5008/0x1e5000; size=52 (all-fns.txt:602) */
/* Device-side NON_MATCHING draft of FUN_01e06fe2 (52B). */
void    tk5_pwr_i2c_pad_isolate(void);
uint32_t FUN_01e0ee86(uint32_t delay_ms, void *sub); /* ROM halt scheduler sub; size=78 (all-fns.txt:425) */

/* Device-side NON_MATCHING draft of FUN_01e00c9a (46B) — 0x38B0 halfword flag scan
 * (ptr = base+58 when use_base==0 else base; limit=(use_base==0)?1:0; zero-hit exits
 * with index i, exhausted-without-hit returns -1). Gate A stock_size=46 AUTHORITATIVE;
 * fully inline — no outside helpers. MATCHING-C unrealistic → INCLUDE_ASM keep;
 * do not flip units.json kind. */
int8_t tk5_pwr_halfword_flag_scan(uint32_t use_base);

/* Device-side NON_MATCHING draft of FUN_01e00abc (Gate A stock_size=18 AUTHORITATIVE) —
 * absolute lit word mirror: load [0x5610] → store [0x24D0]; fully inline rts (zero-call).
 * Tick source @0x5610 (WAVE59); dest @0x24D0. MATCHING-C unrealistic → INCLUDE_ASM keep;
 * do not flip units.json kind. */
void tk5_pwr_word_mirror_00abc(void);

/* Device-side NON_MATCHING draft of FUN_01e0c81e (Gate A stock_size=46 AUTHORITATIVE) — power
 * evt-table bit scan: cursor lit 0x1E3881C (= TK5_PWR_EVT_BASE_VA+4), stride 28/entry, mask seed
 * 1926=0x786 (bits {1,2,7,8,9,10}); on b==id and mask bit i set → dispatch helper with r1=0 then
 * return; else i++ until i>10; fall-through void return (r0 unused). MATCHING-C unrealistic →
 * NON_MATCHING + INCLUDE_ASM keep; do not flip units.json kind. */
void tk5_pwr_evt_table_bit_scan(uint32_t id);

/* Device-side NON_MATCHING draft of FUN_01e05bec (Gate A stock_size=48 AUTHORITATIVE) —
 * shift 1<<bit_idx into lo/hi bytes, write @0x1A1850+8/+9, clear matching bits in
 * @0x1A1850+0/+1; ROM sync helpers declare-only (next-insn → VA 0x2005860 / 0x2005864).
 * INCLUDE_ASM keep; do not flip units.json kind. */
void tk5_pwr_rom_mask_sync_a(void); /* .lst call → VA 0x2005860 */
void tk5_pwr_rom_mask_sync_b(void); /* .lst tail goto → VA 0x2005864 */
void tk5_pwr_mask_clear_by_shift(uint32_t bit_idx);

/* Device-side NON_MATCHING draft of FUN_01e05c1c (Gate A stock_size=36 AUTHORITATIVE @0x1E05C1C) —
 * walk 12 slots @0x3AB0: table=[base+16]; off+=4/idx++ until off==48; ptr=[table+off];
 * if b[ptr+4]==0 → tk5_pwr_mask_clear_by_shift(idx.b0) (next-insn → VA 0x1E05BEC, reuse).
 * INCLUDE_ASM keep; do not flip units.json kind. */
void tk5_pwr_slot_byte4_walk_05c1c(void);

/* Device-side NON_MATCHING draft of FUN_01e05cae (Gate A stock_size=48 AUTHORITATIVE) —
 * GPIO bit1 @0x1E5000/+8: enable → delay(200), OR bit1 on [base], clear bit1 on [base+8],
 * tail-delay(100); disable → clear bit1 on both. Delay helpers declare-only
 * (next-insn → VA 0x1E00E44 units row size 12; tail-goto → VA 0x1E00E42 no units row).
 * WAVE71: called from 05d08 quiesce chain. INCLUDE_ASM keep; do not flip units.json. */
void tk5_pwr_gpio_delay(uint32_t ms);      /* .lst call → VA 0x1E00E44 = FUN_01e00e44 */
void tk5_pwr_gpio_delay_tail(uint32_t ms); /* .lst tail goto → VA 0x1E00E42 */
void tk5_pwr_gpio_bit1_arm(uint32_t on);
/* Device-side NON_MATCHING draft of FUN_01e0025c (Gate A stock_size=50 AUTHORITATIVE) —
 * arm flag bytes at @0x1A1894 (sibling of mask @0x1A1850). Fully inline.
 * INCLUDE_ASM keep; do not flip units.json. */
void tk5_pwr_flag_byte_arm(uint32_t mode);
/* Device-side NON_MATCHING draft of FUN_01e02da8 (Gate A stock_size=50 AUTHORITATIVE) —
 * mode slot @0x38B0+108; ROM helper declare-only @0x210413C (`98 f3` tag 30413c).
 * INCLUDE_ASM keep; do not flip units.json. */
void tk5_pwr_mode_slot_rom(void); /* .lst call → VA 0x210413C */
void tk5_pwr_mode_slot_apply(uint32_t mode, uint32_t arg);
/* Device-side NON_MATCHING draft of FUN_01e02d0a (Gate A stock_size=52 AUTHORITATIVE) —
 * pack w32+w16 into 6B and call helper(0xE5,…) declare-only @0x1E01DAC (size 104).
 * INCLUDE_ASM keep; do not flip units.json. */
void tk5_pwr_e5_send6(uint32_t opcode, void *buf, uint32_t len, uint32_t flag); /* .lst call → VA 0x1E01DAC */
void tk5_pwr_e5_pack6_call(uint32_t w32, uint32_t w16);

/* Device-side NON_MATCHING draft of FUN_01e0e644 (Gate A stock_size=48 AUTHORITATIVE) —
 * power slot-clear leaf @0x38B0+420. Probe gate → LED-pwm-stop / settime quiesce; if
 * [0x38B0+420]!=0 call helper then clear; r0=4096 delay. All five helpers declare-only
 * (outside Gate A): probe @0x1E11DCE (no units row), led_pwm_stop_decl @0x1E0591A,
 * settime_quiesce_decl @0x1E0B20C, slot_helper @0x1E32BB0, deepened tk5_pwr_delay4096_decl @0x1E0A578 (Gate A 38).
 * INCLUDE_ASM keep; do not flip units.json kind. */
void tk5_pwr_slot420_clear_if_probe(void);

/* Device-side NON_MATCHING draft of FUN_01e01e62 (Gate A stock_size=56 AUTHORITATIVE) —
 * ROM-locked byte feed to mailbox @0x1E3500. Helpers declare-only: lock ROM @0x2104FC2 /
 * unlock ROM @0x2104FC6 (`98 f3` tags). Lit lock slot @0x32F4. INCLUDE_ASM keep. */
void tk5_pwr_rom_lock_32f4(void *slot);   /* .lst call → VA 0x2104FC2 */
void tk5_pwr_rom_unlock_32f4(void *slot); /* .lst call → VA 0x2104FC6 */
uint32_t tk5_pwr_rom_locked_byte_feed(const uint8_t *src, uint32_t len);

/* Device-side NON_MATCHING draft of FUN_01e033e6 (Gate A stock_size=56 AUTHORITATIVE) —
 * opcode-gated 16B stack copy via ROM then helper. ROM `98 f3` → `@0x2103AFE`;
 * `82 f3` → declare-only `@0x1E43F6A`. INCLUDE_ASM keep. */
void tk5_pwr_rom_copy16(void *dst, const void *src, uint32_t n); /* .lst +0x2a → ROM VA 0x2103AFE */
void tk5_pwr_call_43f6a(void *buf);                             /* .lst +0x30 → VA 0x1E43F6A (declare-only) */
void tk5_pwr_opcode_copy16_then(uint32_t opcode);

/* Device-side NON_MATCHING draft of FUN_01e03842 (Gate A stock_size=56 AUTHORITATIVE) —
 * stack probe then ROM fill then pack-call. `81 f3` → `@0x1E41A94`; ROM `98 f3` →
 * `@0x21036B6`; `81 f3` → `@0x1E352FA`. INCLUDE_ASM keep. */
void tk5_pwr_call_41a94(void *slot); /* .lst +0x6 → VA 0x1E41A94 (declare-only) */
void tk5_pwr_rom_fill_c1c(void *dst, uint32_t lit_c1c); /* .lst +0x14 → ROM VA 0x21036B6 */
void tk5_pwr_call_352fa(uint32_t opcode, const void *a, uint32_t b, uint32_t c, uint32_t sp0); /* .lst +0x30 → VA 0x1E352FA */
void tk5_pwr_stack_probe_rom_pack(void);

/* Device-side NON_MATCHING draft of FUN_01e09e26 (Gate A stock_size=38 AUTHORITATIVE) —
 * I2C/pad flag arm (up); inverse sibling of tk5_pwr_i2c_down (07016). ROM ≠07016 tag. */
void tk5_pwr_i2c_rom_up(uint32_t a0);   /* .lst → ROM VA 0x20FCFF6 (≠ @0x20FFE0A) */
void tk5_pwr_call_09de0(uint32_t z);    /* .lst → VA 0x1E09DE0 (declare-only; ≠ @0x1E06FE2) */
uint32_t tk5_pwr_i2c_up(void);

/* Device-side NON_MATCHING draft of FUN_01e2d414 (Gate A stock_size=12 AUTHORITATIVE) —
 * obj link fill fully inline. INCLUDE_ASM keep. */
void tk5_pwr_obj_link_2d414(uint32_t *obj, uint32_t *src); /* .lst → VA 0x1E2D414; body deepened 2026-12-15 */

/* Device-side NON_MATCHING draft of FUN_01e0f01c (Gate A stock_size=18 AUTHORITATIVE @0x1E0F01C) —
 * [0x38B0+312] |= mask; fully inline zero-call rts. Absolute lit+off (→0x39E8).
 * Inverse of tk5_pwr_mask_clear_f068. INCLUDE_ASM keep; do not flip units.json kind. */
void tk5_pwr_mask_or_f01c(uint32_t mask);

/* Device-side NON_MATCHING draft of FUN_01e0f068 (Gate A stock_size=20 AUTHORITATIVE @0x1E0F068) —
 * [0x38B0+312] &= ~mask; fully inline zero-call rts. Absolute lit+off (→0x39E8).
 * INCLUDE_ASM keep; do not flip units.json kind. */
void tk5_pwr_mask_clear_f068(uint32_t mask);

/* Device-side NON_MATCHING draft of FUN_01e069b4 (Gate A stock_size=18 AUTHORITATIVE @0x1E069B4) —
 * if b[0x3AB0+469]==0 rts; else b[0x3AB0+468]=r0. Fully inline zero-call.
 * Absolute lit+off (gate 0x3C85 / stash 0x3C84). void(uint32_t v): r0 live-in.
 * INCLUDE_ASM keep; do not flip units.json kind. */
void tk5_pwr_obj_cond_store_69b4(uint32_t v);

/* Device-side NON_MATCHING draft of FUN_01e004c8 (Gate A stock_size=34 AUTHORITATIVE @0x1E004C8) —
 * if b[0x840]==r0 (u8 vs full r0) rts; else b[0x840]=r0 and RMW b[0x1A181A]
 * (&15; insert(r0,p:4,l:8); byte store). Fully inline zero-call rts.
 * Absolute lits. void(uint32_t v): r0 live-in. INCLUDE_ASM keep. */
void tk5_pwr_byte_clear_rmw_04c8(uint32_t v);

/* Device-side NON_MATCHING draft of FUN_01e41a9a (Gate A stock_size=24 AUTHORITATIVE @0x1E41A9A) —
 * absolute word pair store: r0=lit 0x161C; [r0+4]=0x3DBFF807; [r0+0]=0xFFFBFFFF; rts.
 * Fully inline zero-call. Immediates from insn bytes / listing decimal (reloc angle −1).
 * void(void). INCLUDE_ASM keep; do not flip units.json kind. */
void tk5_pwr_word_pair_store_41a9a(void);

/* Device-side NON_MATCHING draft of FUN_01e1584c (Gate A stock_size=20 AUTHORITATIVE @0x1E1584C) —
 * fill n bytes at dst from absolute word @0x1E3B00 (reload each iter; src ptr does not advance).
 * Fully inline zero-call rts. void(uint8_t *dst, uint32_t n): r0=dst, r1=n.
 * INCLUDE_ASM keep; do not flip units.json kind. */
void tk5_pwr_fill_from_3b00(uint8_t *dst, uint32_t n);

/* Device-side NON_MATCHING draft of FUN_01e03924 (Gate A stock_size=116 AUTHORITATIVE @0x1E03924) —
 * peel years from days_in (r0.l) from year=2000+idx with Gregorian leap (366/365); store year
 * halfword at out+0; walk month-length table (leap @0x1E3910B / non-leap @0x1E39118) from idx 1;
 * store month at out+2, day=(remain+1) at out+3. Fully inline zero-call; closed {pc,r9-r4}.
 * uint32_t(uint32_t days, uint16_t *out): r0=days, r1=out; returns day in r0.
 * INCLUDE_ASM keep; do not flip units.json kind. */
uint32_t tk5_pwr_loop_scale_3924(uint32_t days, uint16_t *out);

/* Related power VAs/RAM (cite only — src/stubs/NAMED-RAM.md):
 *   fuel % byte        bRam00000b11  ← FUN_01e075ea (NAMED-RAM.md; POWER-FINDINGS.md §Fuel gauge)
 *   charge ROM cbs     @0x4b4c/0x4b50 via FUN_01e03e6c trampoline (NAMED-RAM.md; COVERAGE evidence)
 *   LED PWM cb         @0x4af8 → FUN_01e02e62 opcode path (NAMED-RAM.md; WAVE67/68)
 *   sleep obj base     *(0x3ab0+0xec); +0xeb stage / +0xed wear-abandon (SLEEP-WEAR-GATE.md)
 * Trigger is low battery, not GATT disconnect: live 0x0200 batt byte was 0x50 (~80%)
 * and soft-poweroff did NOT fire (ADV-DARK-FINDINGS.md / ADV-DARK-AFTER-GATT.md). */

#ifdef __cplusplus
}
#endif

#endif
