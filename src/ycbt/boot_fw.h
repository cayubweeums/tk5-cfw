/* Product task bring-up — NON_MATCHING documentation.
 * Evidence: MISC-TASK / WAVE1/73. Not a ROM _start.
 * Entry: JieLi ROM → app_core posts → bring-up chain @ 0x1e143e8…
 *
 * Cite-only deepening (2026-12-14):
 * - BOOT-PATH.md (§Critical reframing / §Entry 0x1E00120): OTA CFW never links a
 *   bare-metal ELF needing JieLi ROM _start. Chip ROM + stock uboot.boot bring the
 *   SoC up and jump to entry 0x1E00120 inside app.bin; early imms in the 316 B
 *   preamble (FUN_01e0025c) are copy/bring-up regions, not a missing linker symbol.
 *   False lead: string "_start" @0x1e374a2 lives inside fatfs_padding_auto_start.
 * - WAVE73-FINDINGS.md (§Bring-up / app_core): FUN_01e00e58 wait-loop on event
 *   0x1e36a72 (≤0x14 retries + FUN_01e00e44(1) delay); FUN_01e017ba app_core post
 *   0x300000; FUN_01e0797e app_core post type 3; FUN_01e143f6 registers
 *   bphr_task/gs_task names, battery wait (FUN_01e07638), then FUN_01e0b174 +
 *   soft-power event 0x1e36440. FUN_01e32572 notify+wake @0x4240 (decomp truncated).
 * - parity/SDK-GLUE-NOTES.md (§Link gap / §Partial q32s link): flash path =
 *   replace app.bin (MATCHING stitch or patched) → reseal CDN-shaped UFW
 *   (dress_rehearsal_ufw.py) → RCSP dual-pass. smoke_combo.elf (0 ELF undef) proves
 *   archive/toolchain shape only — NOT the flash vehicle; never flash partial ELF.
 * - PROMOTE.md row 21: task bring-up soft gap = readable C / named symbols only.
 *
 * AllFns splits bring-up into adjacent MATCHING stubs (14/20/18/120/…).
 * ForceDecomp of the 20 B leaf can bleed into neighbors — trust MATCHING sizes.
 */
#ifndef TK5_YCBT_BOOT_FW_H
#define TK5_YCBT_BOOT_FW_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Named RTOS task entry VAs — MATCHING archive sizes (not wave "~2264" estimates). */
#define TK5_TASK_MISC_VA      0x01e0b256u
#define TK5_TASK_MISC_SIZE    138u /* next unit @ 0x1e0b2e0; more misc demux in later units */
#define TK5_TASK_BPHR_VA      0x01e0d570u
#define TK5_TASK_BPHR_SIZE    128u
#define TK5_TASK_GS_VA        0x01e09f3eu
#define TK5_TASK_GS_SIZE      80u

/* Bring-up chain (MATCHING sizes). Logical create spans several units. */
#define TK5_BOOT_MISC_CREATE  0x01e143e8u /* 14 B */
#define TK5_BOOT_BRINGUP_VA   0x01e143f6u /* 20 B — loads misc name / bphr ptr */
#define TK5_BOOT_TASK_CREATE  0x01e1440au /* 18 B — loads bphr/gs names */
#define TK5_BOOT_CONT_A       0x01e1441cu /* 120 B */
#define TK5_BOOT_CONT_B       0x01e144a2u /* 222 B */
#define TK5_BOOT_CONT_C       0x01e145acu /* 310 B */

#define TK5_APP_CORE_POST_A   0x01e017bau /* 24 B — func_0x02106de0("app_core", 0x300000, …); WAVE73 §Bring-up/app_core */
#define TK5_APP_CORE_POST_B   0x01e0797eu /* 22 B — app_core post type 3; WAVE73 same § */
#define TK5_APP_CORE_WAIT     0x01e00e58u /* 66 B — wait-loop on evt 0x1e36a72, ≤0x14 retries + FUN_01e00e44(1) delay; WAVE73 same § */

/* Stock entry: ROM + uboot.boot jump here inside app.bin (BOOT-PATH.md §Entry
 * 0x1E00120). Documentation macro — no _start body/installer invented. */
#define TK5_ROM_ENTRY_VA      0x01e00120u

void FUN_01e143e8(void);
void FUN_01e143f6(void);
void FUN_01e1440a(void);
void FUN_01e1441c(void);
void FUN_01e144a2(void);
void FUN_01e145ac(void);
void FUN_01e017ba(void);
void FUN_01e34224(void); /* register named task */
void FUN_01e0b256(void);
void FUN_01e0d570(void);
void FUN_01e09f3e(void);

#define TK5_MISC_EVT_PARSE_HIST 0x35u
#define TK5_MISC_EVT_PADDING    0x36u

const char *tk5_task_name_by_va(uint32_t va);
uint32_t tk5_task_matching_size(uint32_t va); /* 0 if unknown */
int tk5_misc_evt_is_factory(uint32_t evt);
/* Boot ctx fill @ absolute 0x3E10 (FUN_01e21940, Gate A stock_size=46). */
#define TK5_BOOT_CTX_ADDR   0x00003E10u
void *tk5_boot_rom_memset(void *dst, int c, uint32_t n); /* declare-only; .lst 0x10 → VA 0x2106EF0 ROM memset-class */
void tk5_boot_ctx_fill_3e10(void *obj);

/* Device-side NON_MATCHING draft of FUN_01e00cc8 (Gate A stock_size=24 AUTHORITATIVE) —
 * halfword store at abs [0x38B0+2*index] when mode==1, else [0x38B0+2*index+58].
 * Fully inline rts; INCLUDE_ASM keep; do not flip units.json kind. */
void tk5_boot_half_store_00cc8(uint16_t value, uint32_t mode, uint32_t index);

/* Device-side NON_MATCHING draft of FUN_01e0028e (Gate A stock_size=76 @ 0x1E0028E AUTHORITATIVE) —
 * clear half@0x38B0+46 to 0xFFFF; pack (r0<<8&0xF00)|0xF06E; if lo16==13 call helper(hi16) then maybe
 * (pack|107); write MMIO @0x1E3100 with |0x10|/0x40. Helper bare → @0x1E0025C declare-only local
 * (power owns tk5_pwr_flag_byte_arm — do not #include). INCLUDE_ASM keep. */
void tk5_boot_call_0025c(uint32_t mode); /* .lst +0x2c bare → VA 0x1E0025C (declare-only) */
void tk5_boot_mmio_pack_0028e(uint32_t packed);

/* Device-side NON_MATCHING draft of FUN_01e0d824 (BPHR evt 0x8, Gate A 40). */
uint32_t tk5_bphr_evt8_pre(void);
uint32_t tk5_bphr_evt8_open(uint32_t a0, uint32_t a1, uint32_t a2,
                            uint32_t a3, uint32_t saved_r14);
void     tk5_bphr_evt8_post(void);
void     tk5_bphr_evt8_continue(void);
void     tk5_bphr_evt8_setup(void *r11_arg, volatile uint32_t *r13_slot,
                             uint32_t saved_r14);
/* Device-side NON_MATCHING draft of FUN_01e0d96c (BPHR evt 0x16, Gate A 44). */
/* Device-side NON_MATCHING draft of FUN_01e0d462 (Gate A 124) — deepened guard_a. */
uint32_t tk5_bphr_evt16_guard_a(void);
/* Device-side NON_MATCHING draft of FUN_01e0d4de (Gate A 72) — deepened prep. */
void     tk5_bphr_evt16_prep(void);
uint32_t tk5_bphr_evt16_open(uint32_t a0, uint32_t a1, uint32_t a2,
                            uint32_t a3, uint32_t saved_r14);
void     tk5_bphr_evt16_continue(void);
void     tk5_bphr_evt16_setup(volatile uint8_t *r4_state, uint32_t saved_r14);
/* Device-side NON_MATCHING draft of FUN_01e0d8d4 (BPHR evt kind 3, Gate A 32). */
void     tk5_bphr_evt3_pre_a(void);
void     tk5_bphr_evt3_pre_b(void);
uint32_t tk5_bphr_evt3_probe(void);
void     tk5_bphr_evt3_continue(uint32_t a0, uint32_t a1, uint32_t mode,
                                uint32_t a3, uint32_t saved_r14);
void     tk5_bphr_evt3_setup(volatile uint8_t *r4_state, uint32_t saved_r14);
/* Device-side NON_MATCHING draft of FUN_01e08106 (BPHR evt 0xa probe, Gate A 30).
 * Fully inline: b[0x4A70+124]<5 gate & uextra(b[+120],p:6,l:1). */
uint32_t tk5_bphr_evta_probe(void); /* VA 0x1E08106 */
/* Device-side NON_MATCHING draft of FUN_01e0d84c (BPHR evt 0xa / kind 1, Gate A 56).
 * REUSE evt16 guard_a@0x1E0D462 + prep@0x1E0D4DE; probe deepened; continue declare-only. */
void     tk5_bphr_evta_continue(uint32_t a0, uint32_t a1, uint32_t mode,
                                uint32_t a3, uint32_t sp_arg); /* .lst +0x36 → 0x1E0D8EE */
void     tk5_bphr_evta_setup(volatile uint8_t *r4_state);
/* Device-side NON_MATCHING draft of FUN_01e0cbfa (Gate A stock_size=18 @ 0x1E0CBFA).
 * Fully inline: base 0x4A70; b[+33]=1; b[+113]=1; rts. Inverse of led clear_bytes_04d88. */
void     tk5_bphr_flags_arm_cbfa(void); /* VA 0x1E0CBFA */
/* Device-side NON_MATCHING draft of FUN_01e32ca8 (Gate A stock_size=38 @ 0x1E32CA8).
 * Pack 4 LE bytes at p into u32; ret 1 iff == 0x454C4448 ("HDLE"). Zero-call. */
uint32_t tk5_boot_magic_hdle_32ca8(const void *p); /* VA 0x1E32CA8 */

#ifdef __cplusplus
}
#endif

#endif
