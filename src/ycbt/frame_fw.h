/* YCBT GATT frame layout — NON_MATCHING documentation.
 * Host pack/unpack: parity/ycbt_frame.c (Orbit Frame.encode).
 * CRC leaf: FUN_01e092f0 / FUN_01e09324 (MATCHING INCLUDE_ASM).
 *
 * Wire: [type_hi, type_lo, total_lo, total_hi, payload..., crc_lo, crc_hi]
 * total = payload_len + 6 (4 hdr + 2 crc). CRC covers [0 .. total-3].
 *
 * Cite-only deepening (2026-12-14):
 * - Refuse history-delete group 0x054x unless user opts in (read-only YCBT
 *   default; tk5_frame_is_history_delete). Never clear USERLOG/history here.
 * - BE94 ATT path carries these frames; AE00/RCSP is a separate plane
 *   (gatt_fw.h). Frame pack is host Gate B only — not a flash vehicle.
 * - CRC MATCHING INCLUDE_ASM leaves stay asm; this header is layout docs.
 */
#ifndef TK5_YCBT_FRAME_FW_H
#define TK5_YCBT_FRAME_FW_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define TK5_FRAME_HDR_CRC 6u

/* Host-readable: declared total from length field. */
uint16_t tk5_frame_total_from_payload(uint16_t payload_len);

/* 1 if ftype is history-delete group 0x054x (never send unless user opts in). */
int tk5_frame_is_history_delete(uint16_t ftype);

/* Device-side NON_MATCHING draft of FUN_01e0f07c (86B) — TX alloc+pack+dual post. */
void tk5_frame_tx_pack(const uint8_t hdr[2], const uint8_t *payload, uint32_t plen);

#ifdef __cplusplus
}
#endif

#endif
