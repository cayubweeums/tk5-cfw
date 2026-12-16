/* YCBT measure start/stop 0x032F — stock FUN_01e0e7c2 (NON_MATCHING readable).
 * MATCHING: asm/FUN_01e0e7c2.s size=46 (AllFns OK — not truncated).
 * Sources: wave68-force.txt + Local bite ABI (2026-12-14).
 * Host: parity/ycbt_measure.*; maps: ble-device-integration tk5-app-bin-maps.
 * Call: RX ~0x1e11220 / hi=3 lo=0x2f → FUN_01e0e7c2(mtype, start_stop);
 *       caller inverts return for reply status byte.
 *
 * Cite-only deepening (2026-12-14, soft; PROMOTE rows 7/7b):
 * - +0x104 CLOSED — do NOT reopen as installer. Stock never installs a code
 *   ptr at measure-obj +0x104: bphr bring-up memset(0x4504,0,0x90) leaves it
 *   NULL (MEASURE-NTF-CB-HUNT.md "Why no writer"). Encoding lock verified by
 *   q32s-out/gate-c-flash-20261214/scan_st_w_104_enc.py + classify_st_w_104.py:
 *   22 `st.w [rN+0x104]` sites in stitched-app.bin, 0 near measure bring-up
 *   (08934/d570/d778/e7c2/e5ee/057ee). TK5_MEAS_OBJ_NTF_CB stays optional NULL hook.
 * - LIVE TX entrypoints e7c2→e5ee: HR start arms pcVar3=FUN_01e0eb1c then
 *   FUN_01e0e5ee(pcVar3,1000) (wave68-force.txt lines 229–231); BP/HRV/STRESS
 *   route e7c2 → e674/e6cc/e726 → e5ee (same table, MEASURE-NTF-CB-HUNT.md).
 *   All five cbs LIVE-mapped in live_tx_fw.h (CLOSED) — do not re-map here.
 * - Charge gate: start fails when FUN_01e09590() != 0 ((bRam001a1819>>3)&1;
 *   wave68-force.txt lines 209–211); >2 also → fail after calling 09590
 *   (lines 200–204). Cross-cites: fuel_fw.h, frame-fuel-cite-deepen-20261214.md.
 * - 0x010C ≠ this leaf: that is the hrmonitor auto-HR interval opcode only
 *   (hrmonitor_fw.h; frame-hrmonitor-cite-deepen-20261214.md). LIVE HR/BP/SpO2
 *   start/stop is 0x032F → FUN_01e0e7c2; Suite A live proved it.
 */
#ifndef TK5_YCBT_MEASURE_FW_H
#define TK5_YCBT_MEASURE_FW_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Stock: uint32 args; return 1=accepted (after FUN_01e0e774), 0=fail. */
uint32_t FUN_01e0e7c2(uint32_t mtype, uint32_t start_stop);

/* start_stop: 0=stop, 1=start; stock accepts 0..2; >2 → fail.
 * Start also fails when FUN_01e09590() charge flag != 0. */

#define TK5_MTYPE_HR     0u
#define TK5_MTYPE_BP     1u
#define TK5_MTYPE_SPO2   2u
#define TK5_MTYPE_NOP4   4u /* passthrough no-op */
#define TK5_MTYPE_HRV    10u
#define TK5_MTYPE_STRESS 12u

#define TK5_MEAS_BIT_HR     0x0001u /* uRam0000436c */
#define TK5_MEAS_BIT_BP     0x0002u
#define TK5_MEAS_BIT_SPO2   0x0004u
#define TK5_MEAS_BIT_HRV    0x0400u
#define TK5_MEAS_BIT_STRESS 0x1000u

/* Per-type state bytes (1 start / 0 stop): HR 0x4347, BP 0x4349, SpO2 0x4348,
 * HRV 0x434b, STRESS 0x4356. */

/* Algo result obj fields (FUN_01e08934) — BPHR-FINDINGS */
#define TK5_MEAS_OBJ_HR     0x118u
#define TK5_MEAS_OBJ_BP_SYS 0x127u
#define TK5_MEAS_OBJ_BP_DIA 0x128u
#define TK5_MEAS_OBJ_SPO2   0x12eu
#define TK5_MEAS_OBJ_BASE   0x4400u /* lit @0x1e08964; HR@0x4518 */
#define TK5_MEAS_OBJ_NTF_CB 0x104u /* RAM 0x4504; stock NULL — optional hook */

/* Algo result cb install (BPHR): FUN_01e0d778 → slots +0xc/+0x34/+0x5c = FUN_01e08934.
 * FUN_01e08934 is TBH @0x1e0896a: cmd0→089b6 HR, 1→08aac BP, 2→08b0a SpO2.
 * Handlers null-check (*(obj+0x104)) after FUN_01e0678a — stock never installs
 * (memset 0x4504@bphr init; LIVE TX = soft-timer). See MEASURE-NTF-CB-HUNT.md.
 * Soft-timer arm: FUN_01e0e5ee(cb, ms). */
void FUN_01e0d778(void);
uint32_t FUN_01e08934(uint32_t cmd); /* TBH demux; pkt via unaff measure obj */
uint32_t FUN_01e0e5ee(uint32_t cb, uint32_t period_ms); /* arms cb @ iRam000032f0 */
#define TK5_MEAS_ALGO_TBH 0x01e0896au
#define TK5_MEAS_CMD_HR_HANDLER   0x01e089b6u
#define TK5_MEAS_CMD_BP_HANDLER   0x01e08aacu
#define TK5_MEAS_CMD_SPO2_HANDLER 0x01e08b0au

/* Soft-timer cbs armed by FUN_01e0e7c2 start (via FUN_01e0e5ee(...,1000)):
 * these ARE the LIVE TX entrypoints (AllFns often splits a short "trampoline"
 * size from the following LIVE builder VA — treat as one body). */
#define TK5_MEAS_TMR_HR     0x01e0eb1cu /* LIVE HR; census also lists eb22 */
#define TK5_MEAS_TMR_BP     0x01e0e9c0u /* via FUN_01e0e674; LIVE e9c6 */
#define TK5_MEAS_TMR_SPO2   0x01e0f402u /* LIVE SpO2; census also lists f414 */
#define TK5_MEAS_TMR_STRESS 0x01e0ef18u /* via FUN_01e0e726; near ef1e */
#define TK5_MEAS_TMR_HRV    0x01e0ec04u /* via FUN_01e0e6cc; near ec0a */
uint32_t FUN_01e0e674(void); /* BP start → e5ee(e9c0) */
uint32_t FUN_01e0e726(void); /* STRESS start → e5ee(ef18) */
uint32_t FUN_01e0e6cc(void); /* HRV start → e5ee(ec04) */

uint16_t tk5_measure_enable_bit(uint8_t mtype);

/* Device-side FUN_01e0e3ac (Gate A 40) — walk type table @0x3AB0+16. */
void tk5_meas_type_walk(uint32_t mtype);
void tk5_meas_type_hit(uint32_t idx); /* declare-only; .lst call @+0x1c */

/* Device-side FUN_01e0c84c (Gate A 40) — algo stage + obj bit4 gate. */
uint32_t tk5_meas_gate(void);

/* Device-side FUN_01e0ce18 (Gate A 42 AUTHORITATIVE) — measure/algo stage arm + toggle commit.
 * Register-context bases unresolved in Gate A → passed as params; no invented addresses.
 * stock_size=42 AUTHORITATIVE; both tail gotos outside Gate A → declare-only stubs.
 * INCLUDE_ASM keep (asm/FUN_01e0ce18.s); do NOT flip units.json kind to c. */
uint32_t tk5_meas_stage_arm_toggle(volatile uint8_t *guard_r14,
                                   volatile uint8_t *ctrl_r3,
                                   volatile uint8_t *half_r9,
                                   uint32_t payload_r7);
void tk5_meas_stage_arm_bail(void); /* declare-only; .lst tail goto +0x280 outside Gate A */

/* Device-side FUN_01e0cef8 (Gate A 42 AUTHORITATIVE) — measure/algo stage arm sibling of
 * tk5_meas_stage_arm_toggle (FUN_01e0ce18) with runtime callback slot ([r9+192]).
 * Register-context bases unresolved in Gate A → passed as params; no invented addresses.
 * stock_size=42 AUTHORITATIVE; both tail gotos (+0x2c2, +0x68) outside Gate A → declare-only.
 * INCLUDE_ASM keep (asm/FUN_01e0cef8.s); do NOT flip units.json kind to c. */
uint32_t tk5_meas_stage_arm_cb5(volatile uint8_t *guard_r14,
                                volatile uint8_t *half_r9,
                                volatile uint8_t *ctrl_ctx);
void tk5_meas_stage_arm_cb5_bail(void); /* declare-only; .lst +0x4 guard tail goto +0x2c2 outside Gate A */

/* Device-side FUN_01e0ce4e (Gate A stock_size=48 AUTHORITATIVE) — stage arm sibling of
 * tk5_meas_stage_arm_toggle with half=40 / float 0x42C80000 (100.0f) + ctrl bytes +30/+31.
 * INCLUDE_ASM keep; do NOT flip units.json. */
uint32_t tk5_meas_stage_arm_v100(volatile uint8_t *guard_r14,
                                 volatile uint8_t *ctrl_r3,
                                 volatile uint8_t *half_r9,
                                 uint32_t payload_r7);
void tk5_meas_stage_arm_v100_bail(void); /* .lst +0x4 goto +0x2A4 */
void tk5_meas_stage_arm_v100_cont(void); /* .lst +0x2e goto +0x3D0 */

/* Device-side FUN_01e0cec8 (Gate A stock_size=48 AUTHORITATIVE) — stage arm sibling of
 * tk5_meas_stage_arm_v100 with half=80 / float 0x42480000 (50.0f) + ctrl bytes +30/+31.
 * INCLUDE_ASM keep; do NOT flip units.json. */
uint32_t tk5_meas_stage_arm_v50(volatile uint8_t *guard_r14,
                                volatile uint8_t *ctrl_r3,
                                volatile uint8_t *half_r9);
void tk5_meas_stage_arm_v50_bail(void); /* .lst +0x4 goto +0x2F2 */
void tk5_meas_stage_arm_v50_cont(void); /* .lst +0x2e goto +0x356 */

/* Device-side FUN_01e0c6a0 (Gate A stock_size=52 AUTHORITATIVE) — measure opcode-32 pack leaf:
 * guards opcode==32 && kind==4 && b[src]==1; else epilogue. ROM copy + short call targets are
 * OUTSIDE Gate A → declare-only stubs; register-context ABI unresolved (no invented addresses
 * beyond the observed 0xB38 literal). INCLUDE_ASM keep (asm/FUN_01e0c6a0.s); do NOT flip
 * units.json kind to c. */
uint32_t tk5_meas_opcode32_pack_call(uint32_t opcode, uint32_t kind, volatile uint8_t *src);
void tk5_meas_rom_copy(uint32_t stage_r4, volatile uint8_t *src_r1, uint32_t kind_r3); /* declare-only; .lst +0x1e ROM `97 f3` → VA 0x20FA844 (0x1E00000+unsigned tag family) */
void tk5_meas_pack_emit(void); /* declare-only; .lst +0x30 short call `c9 17` rel=-110 → VA 0x1E0C664 (next-insn rule: call_site+2+rel, NOT naive base+rel) */
/* Device-side NON_MATCHING draft of FUN_01e0c712 (Gate A stock_size=54 AUTHORITATIVE) —
 * ROM-fill half; 12→mode4 / 17→mode5; call if abs [0x38B0+412] nonzero.
 * Helpers declare-only: ROM VA 0x20FA7D2 / VA 0x1E0C3BA (FUN_01e0c3ba size 22).
 * INCLUDE_ASM keep; do not flip units.json. */
void tk5_meas_rom_half_fill(void *dst, uint32_t arg, uint32_t n); /* .lst → VA 0x20FA7D2 */
void tk5_meas_mode_call_c3ba(uint32_t mode, uint32_t z1, uint32_t z2); /* .lst → VA 0x1E0C3BA */
void tk5_meas_half_mode_dispatch(uint32_t arg);

/* Device-side FUN_01e0c668 (Gate A stock_size=56 AUTHORITATIVE) — B10 flag set + conditional pack call leaf.
 * b[0xB38]=1 then r1=0xB39; call @0x1E0684C (`bf f3`, next-insn rule); if b[0x38B0+404]==0 → epilogue,
 * else pack [sp+4]=2 / [sp]=4 / r4=4 / r3=0xB38 / r0=10 / r1=4 / r2=32; call @0x1E2C36C (`80 f3`,
 * next-insn rule). Both call targets outside Gate A → declare-only stubs; callee ABI unresolved in
 * Gate A → register-suffix params, no invented addresses beyond observed literals (0xB10/0xB39/0x38B0).
 * INCLUDE_ASM keep (asm/FUN_01e0c668.s); do NOT flip units.json kind to c. */
void tk5_meas_b10_flag_then_pack(void);
void tk5_meas_call_0684c(uint32_t v, volatile uint8_t *dst); /* .lst → VA 0x1E0684C; body deepened in measure_fw.c (LE 3-byte store; prior dest-only declare under-modeled live-in r0) */
void tk5_meas_call_2c36c(uint32_t sp_slot0, uint32_t sp_slot1, uint32_t r0, uint32_t r1, uint32_t r2, uint32_t r3, uint32_t r4); /* declare-only; .lst +0x30 `80 f3` rel=+0x1FCD0 → VA 0x1E2C36C (next-insn, NOT base+rel) */

/* Device-side NON_MATCHING draft of FUN_01e0e5f0 (Gate A stock_size=58 @ 0x1E0E5F0) —
 * soft-timer arm min-100; helpers declare-only / settime quiesce local extern. INCLUDE_ASM keep. */
uint32_t tk5_meas_call_3253c(uint32_t z, uint32_t lit, uint32_t period); /* VA 0x1E3253C */
void tk5_meas_soft_timer_arm_min100(uint32_t cb, uint32_t period_ms);

/* Device-side NON_MATCHING draft of FUN_01e10530 (Gate A stock_size=58 @ 0x1E10530 AUTHORITATIVE) —
 * measure bank slot clear / bring-up leaf, DUAL-PATH window. Path A (entry +0x0): call gap VA
 * 0x1E09E5C; live-in r4 stored at [0x844+56]; tail goto gap VA 0x1E099B8. Path B (+0x12 glued alt
 * entry, tk5_meas_bank_slot_clear_alt): r4=0x306C literal base; conditional free_ish([r4+528])+clear;
 * word copy [r4+516+4]→[r4+516]; byte zero b[+16]/b[+18]. Helpers declare-only (gap VAs) + REUSE
 * free-ish FUN_01e32b90 as local extern tk5_meas_free_ish — do NOT #include sleep_evt_helper_fw.h.
 * INCLUDE_ASM keep; do not flip units.json kind to c. */
uint32_t tk5_meas_bank_slot_clear(uint32_t arg_r4); /* Path A primary entry */
void tk5_meas_bank_slot_clear_alt(void);            /* Path B glued alternate entry @+0x12 */

/* Device-side NON_MATCHING draft of FUN_01e01020 (Gate A stock_size=32 @ 0x1E01020 AUTHORITATIVE) —
 * halfword scan @0x38EA post-inc; index r1 from 0; match → return index; while (int8_t)idx<=0 loop;
 * else return 255. Fully inline closed rts. INCLUDE_ASM keep; do NOT flip units.json kind to c. */
uint32_t tk5_meas_half_scan_01020(uint32_t needle);

/* Device-side NON_MATCHING draft of FUN_01e014cc (Gate A stock_size=24 @ 0x1E014CC AUTHORITATIVE) —
 * REUSE scan @0x1E01020; miss→0; else return b[0x38B0+idx+3]. INCLUDE_ASM keep. */
uint32_t tk5_meas_call_014cc(uint32_t needle);

/* Device-side NON_MATCHING draft of FUN_01e01040 (Gate A stock_size=22 @ 0x1E01040 AUTHORITATIVE) —
 * REUSE scan @0x1E01020; on hit store mode at [0x38B0+idx+3]. INCLUDE_ASM keep. */
uint32_t tk5_meas_call_01040(uint32_t arg_r0, uint32_t mode_r1);

/* Device-side NON_MATCHING draft of FUN_01e014e4 (Gate A stock_size=32 @ 0x1E014E4 AUTHORITATIVE) —
 * mode-pack leaf: save r4=r0; if r4==0 → epi; call deepened @0x1E014CC(r4); if ret==4 → epi;
 * else r1=4 r0=r4 call deepened @0x1E01040; then call @0x1E2C356. Remaining helper → declare-only
 * local extern in measure_fw.c. INCLUDE_ASM keep; do NOT flip units.json. */
uint32_t tk5_meas_mode_pack_014e4(uint32_t arg);

/* Device-side NON_MATCHING draft of FUN_01e068be (Gate A stock_size=30 @ 0x1E068BE AUTHORITATIVE) —
 * bit-index scan of exact single-bit mask in r0: r1=0 r2=1 r3=0; loop while r3<=10, if r2==mask
 * return index else r1++/r3++/r2<<=1; miss → 0x800. Zero-call closed rts. INCLUDE_ASM keep. */
uint32_t tk5_meas_bit_scan_68be(uint32_t mask);

/* Device-side NON_MATCHING draft of FUN_01e11dc8 (Gate A stock_size=16 @ 0x1E11DC8 AUTHORITATIVE) —
 * halfword nonzero probe: return h[0x32E8]!=0 ? 1 : 0. Zero-call closed rts. INCLUDE_ASM keep. */
uint32_t tk5_meas_half_probe_11dc8(void);

#ifdef __cplusplus
}
#endif

#endif
