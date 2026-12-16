/* I2C/probe helper FUN_01e07f64 (NON_MATCHING). Gate B: parity/ycbt_i2c_probe.*
 *
 * Cite-only deepening (2026-12-14):
 * - TK5_ALGO_PROBE_CLASS=9 feeds algo_fw registry (@0x1e38640); sensors_power
 *   bring-up uses probe before wear/HR paths — no YCBT BLE opcode on this leaf.
 * - Measure LIVE TX stays soft-timer (live_tx_fw.h); I2C is bus helper only.
 * - Do not invent ROM installer for charge/LED cbs (@0x4af8) from this header.
 */
#ifndef TK5_YCBT_I2C_FW_H
#define TK5_YCBT_I2C_FW_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define TK5_I2C_FN_VA         0x01e07f64u
#define TK5_ALGO_PROBE_CLASS  9u

uint32_t tk5_i2c_write_addr(uint8_t addr7);
uint32_t tk5_i2c_read_addr(uint8_t addr7);
uint32_t tk5_algo_probe_class(int xfer_ok);

/* Device-side NON_MATCHING draft of FUN_01e07f64 (probe xfer). */
int32_t tk5_i2c_probe_xfer(uint8_t addr7, const uint8_t *wbuf, uint32_t wlen,
                           uint8_t *rbuf, uint32_t rlen);

/* Device-side FUN_01e07f30 (Gate A stock_size=52 AUTHORITATIVE) — fill buf via
 * helper @0x1E07E98 (declare-only; short next-insn). INCLUDE_ASM keep. */
uint32_t tk5_i2c_fill_via_helper(uint32_t ctx_r6, uint8_t *buf_r5, uint32_t count_r2,
                                 uint32_t ret_r8);
uint32_t tk5_i2c_byte_via_helper(uint32_t ctx, uint32_t last_flag); /* VA 0x1E07E98 */

/* Device-side NON_MATCHING draft of FUN_01e07fe0 (Gate A stock_size=58 AUTHORITATIVE) —
 * alloc/zero 20-byte slot then fill fields. Helpers declare-only: alloc @0x1E32B3A
 * (`81 f3` next-insn; local extern — do NOT #include algo_fw.h); ROM zero-fill
 * @0x20FEF10 (`97 f3` tag 0x2FEF10 → 0x1E00000+tag). INCLUDE_ASM keep. */
uint32_t tk5_i2c_alloc_n(uint32_t nbytes); /* .lst +0x14 → VA 0x1E32B3A (declare-only) */
void     tk5_i2c_rom_memset(void *dst, uint32_t fill, uint32_t n); /* .lst +0x1e → ROM 0x20FEF10 */
/* r0=out_slot, r1→[+12], r2 live-in unused in Gate A, r3→[+0], a4=[sp+0]→b[+16], a5=[sp+4]→[+4] */
uint32_t tk5_i2c_slot20_alloc_fill(uint32_t *out_slot, uint32_t field12, uint32_t a2_unused,
                                   uint32_t field0, uint32_t field16_b, uint32_t field4);

/* Device-side NON_MATCHING draft of FUN_01e01526 (Gate A stock_size=80 AUTHORITATIVE) —
 * mode half-pack then helper. `81 f3` +0x48 next-insn → VA 0x1E2C384 (mid +0x4C of
 * FUN_01e2c338; ≠ naive base+rel 0x1E2C338). Half lits: mode==4 → 0x55A2; mode==3 →
 * 0x55A1 (enc a1 55; :55a0 artifact); else pass-through a2/a3. a0==0 → 0xFFFFFFA1.
 * INCLUDE_ASM keep. */
uint32_t tk5_i2c_call_2c384(uint32_t lit26, uint32_t lit5, uint32_t a0, uint32_t a1,
                            void *p_or_a2, uint32_t two_or_a3, uint32_t mode); /* VA 0x1E2C384 */
uint32_t tk5_i2c_mode_pack_01526(uint32_t a0, uint32_t a1, void *a2, uint32_t a3,
                                 uint32_t mode);

/* Device-side NON_MATCHING draft of FUN_01e092c4 (Gate A stock_size=24 AUTHORITATIVE) —
 * algo desc +0x28: call helper then nonzero→TK5_ALGO_PROBE_CLASS(9) else 0.
 * Helper declare-only: .lst +0x8 `bf f3` next-insn → VA 0x1E07F64 (do NOT wire the
 * 5-arg tk5_i2c_probe_xfer draft; call-site arity is 1-arg obj). INCLUDE_ASM keep. */
uint32_t tk5_i2c_call_07f64(uint32_t obj); /* .lst +0x8 → VA 0x1E07F64 (declare-only) */
uint32_t tk5_i2c_call_status_92c4(uint32_t obj);

#ifdef __cplusplus
}
#endif

#endif
