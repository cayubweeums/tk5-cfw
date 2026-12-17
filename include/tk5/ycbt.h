/* YCBT BLE protocol: Orbit CRC16, wire framing, and 0x0200 deviceInfo.
 *
 * Wire format (verified against fn_01e10ab8, fn_01e0f07c, fn_01e092f0):
 *   [0]        type_hi  (command group; bit 7 set skips CRC in stock RX)
 *   [1]        type_lo  (sub-command)
 *   [2..3]     total_len (u16 LE; equals payload_len + 6)
 *   [4..N-3]   payload   (payload_len bytes)
 *   [N-2..N-1] crc16     (u16 LE; Orbit swap/nibble CRC over bytes [0..N-3])
 */
#ifndef TK5_YCBT_H
#define TK5_YCBT_H

#include <stddef.h>
#include <stdint.h>

#include "config.h"

#ifdef __cplusplus
extern "C" {
#endif

#define TK5_YCBT_HEADER_SIZE   4u
#define TK5_YCBT_CRC_SIZE      2u
#define TK5_YCBT_FRAME_OVERHEAD (TK5_YCBT_HEADER_SIZE + TK5_YCBT_CRC_SIZE)
#define TK5_YCBT_CRC_INIT      0xFFFFu

/* Stock YCBT error status bytes sent in 1-byte NACK replies (fn_01e10ab8). */
#define TK5_YCBT_STATUS_CRC_ERR   0xFFu
#define TK5_YCBT_STATUS_MAGIC_ERR 0xFEu
#define TK5_YCBT_STATUS_LEN_ERR   0xFDu

/* History delete opcode range (0x0540..0x054F). */
#define TK5_YCBT_HIST_DEL_MIN 0x0540u
#define TK5_YCBT_HIST_DEL_MAX 0x054Fu

/* 0x0200 deviceInfo constants (verified against .L_01e10cea). */
#define TK5_YCBT_CMD_DEVICE_INFO   0x0200u
#define TK5_DEVICEINFO_MAGIC_0     0x47u /* 'G' */
#define TK5_DEVICEINFO_MAGIC_1     0x43u /* 'C' */
#define TK5_DEVICEINFO_REPLY_LEN   24u
#define TK5_DEVICEINFO_DEV_ID_LO   0xA3u
#define TK5_DEVICEINFO_DEV_ID_HI   0x00u
#define TK5_DEVICEINFO_LOW_BATT_PCT 9u

#define TK5_DEVICEINFO_BATT_NORMAL   0u
#define TK5_DEVICEINFO_BATT_LOW      1u
#define TK5_DEVICEINFO_BATT_CHARGING 2u

/* Decode / encode return codes. */
typedef enum {
    TK5_YCBT_OK                =  0,
    TK5_YCBT_ERR_NULL          = -1,
    TK5_YCBT_ERR_TOO_SHORT     = -2,
    TK5_YCBT_ERR_LEN_MISMATCH  = -3,
    TK5_YCBT_ERR_BAD_CRC       = -4,
    TK5_YCBT_ERR_BUF_TOO_SMALL = -5,
    TK5_YCBT_ERR_OVERFLOW      = -6
} tk5_ycbt_status_t;

typedef struct {
    uint16_t       ftype;
    uint16_t       total_len;
    const uint8_t *payload;
    uint16_t       payload_len;
    uint16_t       crc;
} tk5_ycbt_frame_t;

typedef struct {
    uint16_t device_id;
    uint8_t  fw_minor;
    uint8_t  fw_major;
    uint8_t  batt_state;
    uint8_t  battery_pct;
    uint8_t  flag_xor1;
} tk5_deviceinfo_t;

/* --- Orbit swap/nibble CRC16 (src/ycbt/crc16.c; stock fn_01e092f0 / fn_01e09324) --- */
uint16_t tk5_ycbt_crc16(const uint8_t *data, size_t len, const uint16_t *seed_opt);
void     tk5_ycbt_crc16_append(uint8_t *buf, size_t len);

/* --- Wire framing (src/ycbt/frame.c) --- */
uint16_t tk5_ycbt_frame_total_len(uint16_t payload_len);
int      tk5_ycbt_frame_encode(uint8_t *out, size_t out_cap,
                               uint16_t ftype,
                               const uint8_t *payload, uint16_t payload_len);
int      tk5_ycbt_frame_validate_crc(const uint8_t *buf, size_t len);
int      tk5_ycbt_frame_decode(const uint8_t *buf, size_t len,
                               tk5_ycbt_frame_t *out);
int      tk5_ycbt_is_history_delete(uint16_t ftype);

/* --- 0x0200 deviceInfo (src/ycbt/deviceinfo.c; stock .L_01e10cea) --- */
int     tk5_deviceinfo_magic_ok(const uint8_t *payload, size_t len);
uint8_t tk5_deviceinfo_batt_state(uint8_t battery_pct, uint8_t is_charging);
int     tk5_deviceinfo_build_reply(uint8_t out[TK5_DEVICEINFO_REPLY_LEN],
                                   uint8_t battery_pct,
                                   uint8_t batt_state,
                                   uint8_t flag_xor1);
int     tk5_deviceinfo_parse_reply(const uint8_t in[TK5_DEVICEINFO_REPLY_LEN],
                                   tk5_deviceinfo_t *out);

#ifdef __cplusplus
}
#endif

#endif /* TK5_YCBT_H */
