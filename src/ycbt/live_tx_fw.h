/* LIVE TX builders 0x06xx — NON_MATCHING documentation (maps).
 * TX-only (not RX demux). Shared: FUN_01e09324 CRC append, FUN_01e0e9a2 BLE TX,
 * packer FUN_01e0678a. MATCHING bodies in asm/ when present.
 *
 * Cite-only deepening (2026-12-14 — soft-timer LIVE CLOSED):
 * - Arm: FUN_01e0e7c2(mtype,start) → FUN_01e0e5ee(...,1000) soft-timers
 *   (measure_fw.h TK5_MEAS_TMR_*). Periodic LIVE is soft-timer only — not
 *   measure-obj +0x104 notify (slot @0x4504 stock NULL; CLOSED / encoding lock).
 * - HR 0/0x0601: e7c2→e5ee → FUN_01e0eb1c (neighbor builder eb22).
 * - BP 1/0x0603: e7c2→e674→e5ee → FUN_01e0e9c0 (builder e9c6, len 0x14).
 * - SpO2 2/0x0602: e7c2→e5ee → FUN_01e0f402 (builder f414).
 * - HRV 10: e7c2→e6cc→e5ee → FUN_01e0ec04 (ec0a).
 * - STRESS 12/0x0610: e7c2→e726→e5ee → FUN_01e0ef18 (ef1e).
 * - Do not invent a stock +0x104 installer; 0x4504 may be LED desc copy only.
 */
#ifndef TK5_YCBT_LIVE_TX_FW_H
#define TK5_YCBT_LIVE_TX_FW_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define TK5_LIVE_HR     0x0601u /* FUN_01e0eb22 */
#define TK5_LIVE_SPO2   0x0602u /* FUN_01e0f414 */
#define TK5_LIVE_BP_HRV 0x0603u /* FUN_01e0e9c6 / FUN_01e0ec0a */
#define TK5_LIVE_STRESS 0x0610u /* FUN_01e0ef1e */

/* LIVE builders (wave24): common hdr [0]=6 [1]=lo [2]=len [3]=0; value@4… */
#define TK5_LIVE_HR_LEN     7u   /* FUN_01e0eb22: [1]=1 [4]=HR */
#define TK5_LIVE_SPO2_LEN   7u   /* FUN_01e0f414: [1]=2 [4]=SpO2 */
#define TK5_LIVE_VAL_OFF    4u
/* FUN_01e0e9c6 LIVE BP (len 0x14): [1]=3 [4]=sys [5]=dia [6]=param2 + CRC.
 * Host raw-after-hdr often sys@0 dia@1 (HA dump 75 4e → 117/78). */
#define TK5_LIVE_BP_SYS_OFF 4u
#define TK5_LIVE_BP_DIA_OFF 5u
#define TK5_LIVE_BP_PARAM2_OFF 6u
#define TK5_LIVE_BP_LEN     0x14u
/* FUN_01e0ef1e STRESS: len 0x1c; [1]=0x10; vals @[8]/[9] */
#define TK5_LIVE_STRESS_LEN 0x1cu
#define TK5_LIVE_STRESS_V0  8u
#define TK5_LIVE_STRESS_V1  9u

/* Soft-timer entries (measure_fw.h TMR_*); census often lists +6/+N neighbors too. */
void FUN_01e0eb1c(void); /* HR timer/LIVE */
void FUN_01e0eb22(void); /* HR — may be mid-body of eb1c */
void FUN_01e0e9c0(void); /* BP timer/LIVE */
void FUN_01e0e9c6(void);
void FUN_01e0f402(void); /* SpO2 timer/LIVE */
void FUN_01e0f414(void);
void FUN_01e0ec04(void); /* HRV timer/LIVE */
void FUN_01e0ec0a(void);
void FUN_01e0ef18(void); /* STRESS timer/LIVE */
void FUN_01e0ef1e(void);

const char *tk5_live_ftype_name(uint16_t ftype);

/* --- tk5_live_arm — readable NON_MATCHING draft of FUN_01e0e7c2(mtype,start) ---
 * Gate A prologue ONLY (stock_size=46 @0x1E0E7C2, report.json identical=true):
 * guards r1>2 / r1==0 / r2>12 + `tbb [r2]` dispatch head. Case arms live
 * OUTSIDE the Gate A slice — declare-only, no case-arm bytes invented.
 * Keep INCLUDE_ASM in units.json; do NOT flip kind=c (NON_MATCHING). */
#define TK5_LIVE_ARM_MTYPE_MAX 12u /* .lst +0x1c: if (r2 > 12) fail */

/* Helper call targets referenced by the Gate A prologue (.lst +0xc/+0x12);
 * bodies live outside the 46 B slice — declare-only stubs. */
uint32_t tk5_live_arm_helper(void);
uint32_t tk5_live_tbb_dispatch(uint32_t mtype);

uint32_t tk5_live_arm(uint32_t mtype, uint32_t start);
/* Device-side NON_MATCHING draft of FUN_01e0e774 (Gate A 78 @0x1E0E774) — bit5 on-tail.
 * Helpers @0x1E07FE0 / @0x1E06ED0 local-extern only; INCLUDE_ASM keep. */
void tk5_live_flags_bit5_tail_on(void);

/* Device-side NON_MATCHING draft of FUN_01e0f582 (Gate A 46) — bit5 flag @0x4240.
 * On-path tail deepened as tk5_live_flags_bit5_tail_on; off-tail still declare-only.
 * INCLUDE_ASM keep. */
void tk5_live_flags_bit5_set(uint32_t on);

/* Device-side NON_MATCHING draft of FUN_01e0f898 (Gate A stock_size=16 @ 0x1E0F898 AUTHORITATIVE) —
 * LIVE u32 LE store; fully inline. INCLUDE_ASM keep. */
void tk5_live_store_u32(uint32_t v, uint8_t *dst);

/* Device-side NON_MATCHING draft of FUN_01e0f8a8 (Gate A stock_size=8 @ 0x1E0F8A8) —
 * LIVE u16 LE store; fully inline. INCLUDE_ASM keep. */
void tk5_live_store_u16(uint32_t v, uint8_t *dst);

/* Device-side NON_MATCHING draft of FUN_01e0f980 (Gate A stock_size=58 @ 0x1E0F980) —
 * LIVE pkt fill; ROM declare-only / reuse CRC+TX. INCLUDE_ASM keep. */
void tk5_live_rom_20f7564(uint8_t *dst, uint32_t fill, uint32_t n); /* ROM 0x20F7564 */
void tk5_live_rom_20f7570(uint8_t *dst, uint32_t fill, uint32_t n); /* ROM 0x20F7570 */
void tk5_live_pkt_fill(uint32_t first, uint8_t *first_dst, uint8_t *pkt, const uint16_t *vals);

/* Device-side NON_MATCHING draft of FUN_01e0e9a2 (Gate A stock_size=30 @ 0x1E0E9A2) —
 * BLE LIVE TX gate; helpers @0x1E09D3C / @0x1E32B90 declare-only. INCLUDE_ASM keep. */
void tk5_ble_live_tx(uint8_t *frame, uint32_t len);

/* Device-side NON_MATCHING draft of FUN_01e017ba (Gate A stock_size=24 @ 0x1E017BA
 * AUTHORITATIVE) — ROM pack lit 0x1E378A8 / post 0x300000 via ROM @0x2105626
 * (`98 f3` tag 305626). Helper declare-only local extern. INCLUDE_ASM keep. */
void tk5_live_rom_2105626(const void *name, uint32_t post, uint32_t a2_unused,
                          void *out_slot); /* ROM 0x2105626 */
void tk5_live_rom_pack_017ba(void);

/* Device-side NON_MATCHING draft of FUN_01e0f500 (Gate A stock_size=22 @ 0x1E0F500
 * AUTHORITATIVE) — store pkt[4]=v, CRC@0x1E09324 len7, REUSE tk5_ble_live_tx@0x1E0E9A2
 * len7. INCLUDE_ASM keep. */
void tk5_live_dual_call_f500(uint32_t v, uint8_t *pkt);

#ifdef __cplusplus
}
#endif

#endif
