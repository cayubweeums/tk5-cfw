/* Firmware-facing CRC16 — stock FUN_01e092f0 / FUN_01e09324.
 * MATCHING bodies: asm/FUN_01e092f0.s, asm/FUN_01e09324.s
 * Host algorithm: parity/ycbt_crc16.c (NON_MATCHING 2-arg wrapper for Gate B).
 *
 * Cite-only deepening (2026-12-14):
 * - RX demux FUN_01e10ab8 calls FUN_01e092f0 before type_hi TBH (rx_dispatch.h).
 * - Append path FUN_01e09324 used by TX builders (live_tx / ACK); seed NULL→0xFFFF.
 * - MATCHING INCLUDE_ASM leaves stay asm — this header is ABI docs for Gate B.
 */
#ifndef TK5_YCBT_CRC16_FW_H
#define TK5_YCBT_CRC16_FW_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Stock ABI: optional seed pointer; NULL → 0xFFFF. */
uint16_t FUN_01e092f0(uint8_t *data, int len, uint16_t *seed_opt);

/* Append CRC16 lo/hi after computing FUN_01e092f0 on buf[0..len). */
void FUN_01e09324(uint8_t *buf, int len);

/* Device-side NON_MATCHING drafts (Gate A 52/30). INCLUDE_ASM keep. */
uint16_t tk5_crc16_seeded(const uint8_t *data, int len, const uint16_t *seed_opt);
void tk5_crc16_append(uint8_t *buf, int len);

/* FUN_01e05700 Gate A 38 — obj field clear + b[r9+836]; helpers declare-only. */
uint32_t tk5_crc_obj_clear_05700(uint32_t *obj, uint8_t *ctx_r9);

#ifdef __cplusplus
}
#endif

#endif
