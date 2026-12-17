/* YCBT BLE protocol: Orbit CRC16, wire framing, deviceInfo, setTime, GetDeviceLog.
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

/* 0x0100 setTime constants (wire layout from hw_smoke_suite / CRC vector). */
#define TK5_YCBT_CMD_SET_TIME      0x0100u
#define TK5_SETTIME_PAYLOAD_LEN    8u
#define TK5_SETTIME_DAY_JUMP_SECS  0x0E10u /* 3600 — clear day bank if |Δt| > this */
#define TK5_SETTIME_YEAR_MIN       2000u
#define TK5_SETTIME_YEAR_MAX       2099u

typedef struct {
    uint16_t year;    /* 2000..2099, LE on wire */
    uint8_t  month;   /* 1..12 */
    uint8_t  day;     /* 1..31 */
    uint8_t  hour;    /* 0..23 */
    uint8_t  minute;  /* 0..59 */
    uint8_t  second;  /* 0..59 */
    uint8_t  weekday; /* 0=Mon .. 6=Sun */
} tk5_settime_t;

/* 0x0208 GetDeviceLog constants (USERLOG multi-chunk reader). */
#define TK5_YCBT_CMD_GET_DEVICE_LOG 0x0208u
#define TK5_GDL_REQ_PAYLOAD_LEN     1u
#define TK5_GDL_FINAL_MARKER        0xFFu
#define TK5_GDL_CHUNK_PREFIX        0x02u

#define TK5_GDL_PHASE_FIRST 0
#define TK5_GDL_PHASE_MID   1
#define TK5_GDL_PHASE_LAST  2

/* --- Orbit swap/nibble CRC16 (src/ycbt/crc16.c; stock fn_01e092f0 / fn_01e09324) --- */
uint16_t tk5_ycbt_crc16(const uint8_t *data, size_t len, const uint16_t *seed_opt);
void     tk5_ycbt_crc16_append(uint8_t *buf, size_t len);

/* Stock ABI symbols for Phase 3 REPLACE_* hybrid link (same TU as host API). */
uint16_t fn_01e092f0(const uint8_t *data, int len, const uint16_t *seed_opt);
void     fn_01e09324(uint8_t *buf, int len);
uint16_t tk5_crc16_seeded(const uint8_t *data, int len, const uint16_t *seed_opt);
void     tk5_crc16_append(uint8_t *buf, int len);

#if defined(CONFIG_TK5_MIDSLEEP_USERLOG) && CONFIG_TK5_MIDSLEEP_USERLOG
void tk5_midsleep_userlog_wrap(const char *fmt, uint32_t a, uint32_t b);
#endif

/* --- Wire framing (src/ycbt/frame.c) --- */
uint16_t tk5_ycbt_frame_total_len(uint16_t payload_len);
int      tk5_ycbt_frame_encode(uint8_t *out, size_t out_cap,
                               uint16_t ftype,
                               const uint8_t *payload, uint16_t payload_len);
int      tk5_ycbt_frame_validate_crc(const uint8_t *buf, size_t len);
int      tk5_ycbt_frame_decode(const uint8_t *buf, size_t len,
                               tk5_ycbt_frame_t *out);
int      tk5_ycbt_is_history_delete(uint16_t ftype);
#if !defined(TK5_HOST_TEST)
/* Stock TX alloc+CRC+queue (REPLACE fn_01e0f07c; alias tk5_frame_alloc). */
void fn_01e0f07c(const uint8_t *type2, const uint8_t *payload, uint32_t payload_len);
void tk5_frame_alloc(const uint8_t *type2, const uint8_t *payload, uint32_t payload_len);
#endif

/* --- 0x0200 deviceInfo (src/ycbt/deviceinfo.c; stock .L_01e10cea) --- */
int     tk5_deviceinfo_magic_ok(const uint8_t *payload, size_t len);
uint8_t tk5_deviceinfo_batt_state(uint8_t battery_pct, uint8_t is_charging);
int     tk5_deviceinfo_build_reply(uint8_t out[TK5_DEVICEINFO_REPLY_LEN],
                                   uint8_t battery_pct,
                                   uint8_t batt_state,
                                   uint8_t flag_xor1);
int     tk5_deviceinfo_parse_reply(const uint8_t in[TK5_DEVICEINFO_REPLY_LEN],
                                   tk5_deviceinfo_t *out);
#if !defined(TK5_HOST_TEST)
void    fn_01e10cea(uint8_t *frame, uint8_t *ram4240, uint8_t *ram0b10);
#endif

/* --- 0x0100 setTime (src/ycbt/settime.c) — host-safe; no stock fn_* yet --- */
int tk5_settime_fields_ok(const tk5_settime_t *dt);
int tk5_settime_pack(uint8_t out[TK5_SETTIME_PAYLOAD_LEN], const tk5_settime_t *dt);
int tk5_settime_unpack(const uint8_t in[TK5_SETTIME_PAYLOAD_LEN], tk5_settime_t *out);
int tk5_settime_payload_ok(const uint8_t *payload, size_t len);
int tk5_settime_is_day_jump(uint32_t abs_delta_secs);
int tk5_settime_ack_ok(uint8_t status);

/* --- 0x0208 GetDeviceLog (src/ycbt/getdevicelog.c) — host-safe framing --- */
int    tk5_getdevicelog_phase(unsigned chunk_idx, unsigned total_chunks);
int    tk5_getdevicelog_build_request(uint8_t out[TK5_GDL_REQ_PAYLOAD_LEN]);
int    tk5_getdevicelog_is_final_payload(const uint8_t *payload, size_t len);
int    tk5_getdevicelog_is_status_ack(const uint8_t *payload, size_t len);
size_t tk5_getdevicelog_text_offset(const uint8_t *payload, size_t len);

/* ADV soft-timer restart policy (src/ble/advt.c; soft advt_fw.h). */
#define TK5_ADVT_PERIOD_MS       60000u
#define TK5_ADV_INTERVAL_RAW     0x640u
#define TK5_ADV_RESCAN_FLOOR_S   30u
#define TK5_ADV_RESCAN_CEIL_S    60u
#define TK5_ADV_CASE_PROMPT_MISS 3u

uint32_t tk5_advt_period_ms(void);
uint32_t tk5_adv_interval_raw(void);
int      tk5_adv_rescan_wait_ok(uint32_t seconds);
int      tk5_adv_case_prompt(uint32_t consecutive_misses);

#ifdef __cplusplus
}
#endif

#endif /* TK5_YCBT_H */
