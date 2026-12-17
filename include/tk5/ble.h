/* TK5 BLE subsystem header: GATT/ATT table constants, ADVT/CUS_ADVT soft-timers,
 * and JieLi btctrler command-queue interface.
 *
 * Derived from verified stock TK5 1.20 maps (src/ycbt/{gatt,advt,btctrler}_fw.h).
 * Note: ADV UUIDs can lag GATT state — treat GATT services as authoritative:
 *   - AE00-only GATT = RCSP OTA loader mode
 *   - BE94 present   = normal YCBT app mode
 */
#ifndef TK5_BLE_H
#define TK5_BLE_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* -------------------------------------------------------------------------
 * GATT 16-bit UUIDs and ATT handles (stock ATT cluster @ 0x01E38280)
 * ------------------------------------------------------------------------- */
#define TK5_BLE_UUID16_YCBT            0xBE94u
#define TK5_BLE_UUID16_FEE7            0xFEE7u
#define TK5_BLE_UUID16_NUS             0x6E40u
#define TK5_BLE_UUID16_RCSP_SVC        0xAE00u /* RCSP OTA service */
#define TK5_BLE_UUID16_RCSP_WR         0xAE01u /* RCSP OTA write char */
#define TK5_BLE_UUID16_RCSP_NTF        0xAE02u /* RCSP OTA notify char */

#define TK5_ATT_HDL_YCBT_SVC           0x000Au
#define TK5_ATT_HDL_YCBT_CHAR_CMD      0x000Bu
#define TK5_ATT_HDL_YCBT_CHAR_NTF      0x0010u
#define TK5_ATT_HDL_FEE7_SVC           0x0019u
#define TK5_ATT_HDL_HR_SVC             0x006Cu

/* 128-bit base UUIDs (LE byte order as stored in app.bin GATT table) */
extern const uint8_t tk5_ble_uuid128_ycbt_base[16];
extern const uint8_t tk5_ble_uuid128_nus_service[16];

typedef enum tk5_ble_mode {
    TK5_BLE_MODE_UNKNOWN = 0,
    TK5_BLE_MODE_APP     = 1, /* YCBT BE94 service exposed */
    TK5_BLE_MODE_LOADER  = 2, /* AE00-only RCSP OTA loader */
} tk5_ble_mode_t;

/* -------------------------------------------------------------------------
 * Advertising restart timers (ADVT & CUS_ADVT)
 * ------------------------------------------------------------------------- */
#define TK5_ADV_PERIOD_MS              60000u
#define TK5_ADV_INTERVAL_FAST_RAW      0x0320u /* 800 * 0.625 ms = 500 ms */
#define TK5_ADV_INTERVAL_SLOW_RAW      0x0640u /* 1600 * 0.625 ms = 1000 ms */
#define TK5_ADV_RESCAN_FLOOR_S         30u
#define TK5_ADV_RESCAN_CEIL_S          60u
#define TK5_ADV_CASE_PROMPT_MISS       3u
#define TK5_ADV_PAYLOAD_MAX            31u

#define TK5_ADV_MODE_IDLE              0u
#define TK5_ADV_MODE_ADVERTISING       1u
#define TK5_ADV_MODE_CONNECTED         2u

/* Advertising control context (corresponds to g_ram_4240 / g_ram_42ac cluster) */
typedef struct tk5_adv_ctx {
    uint32_t advt_timer_handle;
    uint32_t cus_advt_timer_handle;
    uint32_t mode;
    uint8_t  once_flag;
    uint8_t  adv_len;
    uint8_t  scan_rsp_len;
    uint8_t  reserved;
    uint8_t  adv_payload[TK5_ADV_PAYLOAD_MAX];
    uint8_t  pad0;
    uint8_t  scan_rsp[TK5_ADV_PAYLOAD_MAX];
    uint8_t  pad1;
} tk5_adv_ctx_t;

_Static_assert(sizeof(tk5_adv_ctx_t) == 80u, "tk5_adv_ctx_t size mismatch");

/* -------------------------------------------------------------------------
 * JieLi btctrler command-queue interface (stock FUN_01e2c338 op table)
 * ------------------------------------------------------------------------- */
typedef enum tk5_btctrler_op {
    TK5_BTCTRLER_OP_ADV_TOGGLE = 1,    /* (1, 1, 0/1) enable/disable ADV */
    TK5_BTCTRLER_OP_ADV_PARAM  = 2,    /* (2, 3, interval, 0, 7) ADV params */
    TK5_BTCTRLER_OP_STACK_3    = 3,    /* (3, 2, len, ptr) ADV payload set */
    TK5_BTCTRLER_OP_STACK_4    = 4,    /* (4, 2, len, ptr) scan rsp set */
    TK5_BTCTRLER_OP_NOTIFY_AUX = 5,    /* (5, 1, handle) aux notify */
    TK5_BTCTRLER_OP_STACK_7    = 7,    /* set-param path */
    TK5_BTCTRLER_OP_STATE_Q    = 9,    /* controller state query */
    TK5_BTCTRLER_OP_DATA_POST  = 10,   /* (0xA, 4, sub, src, len, flags) */
    TK5_BTCTRLER_OP_OTA_TX     = 0x0B, /* RCSP OTA chunk TX */
    TK5_BTCTRLER_OP_STACK_E    = 0x0E, /* post-unlock callback path */
    TK5_BTCTRLER_OP_SET_PARAM  = 0x18, /* (0x18, 3, ...) controller param */
    TK5_BTCTRLER_OP_SLOT_SCAN  = 0x19, /* 8-slot table scan/patch */
    TK5_BTCTRLER_OP_CTRL_A     = 0x1A, /* control tail (flag=0) */
    TK5_BTCTRLER_OP_STACK_1C   = 0x1C, /* slot query (flag=0) */
    TK5_BTCTRLER_OP_UNBIND     = 0x1D, /* connection/slot teardown */
    TK5_BTCTRLER_OP_STACK_20   = 0x20, /* slot clear/free */
    TK5_BTCTRLER_OP_BIND       = 0x21, /* slot bind/rebind */
    TK5_BTCTRLER_OP_CTRL_B     = 0x22, /* control tail (flag=1) */
    TK5_BTCTRLER_OP_STATE_Q1   = 0x23, /* slot query (flag=1) */
} tk5_btctrler_op_t;

/* Early-out return codes from btctrler post dispatcher (not POSIX errno) */
#define TK5_BTCTRLER_OK                0u
#define TK5_BTCTRLER_ERR_NO_CTX        0xFFFFFFA2u /* controller ctx unbound */
#define TK5_BTCTRLER_ERR_RANGE         0xFFFFFFA1u /* op 3/4 payload > 31 B */
#define TK5_BTCTRLER_ERR_BIND          0xFFFFFF9Eu /* slot bind fail / nibble full */
#define TK5_BTCTRLER_ERR_ARGC          0xFFFFFF9Du /* argc > TK5_BTCTRLER_ARGC_MAX */
#define TK5_BTCTRLER_ERR_QUEUE         0xFFFFFF9Cu /* queue depth full */

#define TK5_BTCTRLER_ARGC_MAX          5u

/* Packed btctrler queue packet (LE word 0 = (argc << 16) | op) */
typedef struct tk5_btctrler_cmd {
    uint16_t op;
    uint16_t argc;
    uint32_t args[TK5_BTCTRLER_ARGC_MAX];
} tk5_btctrler_cmd_t;

_Static_assert(sizeof(tk5_btctrler_cmd_t) == 24u, "tk5_btctrler_cmd_t size mismatch");

typedef struct tk5_ble_conn_info {
    uint16_t       conn_handle;
    uint16_t       att_mtu;
    tk5_ble_mode_t mode;
    uint8_t        notify_enabled;
    uint8_t        reserved[3];
} tk5_ble_conn_info_t;

/* -------------------------------------------------------------------------
 * Pure inline helpers & Phase 3 module entry declarations
 * ------------------------------------------------------------------------- */
#if defined(__GNUC__) || defined(__clang__)
#define TK5_BLE_INLINE static inline __attribute__((unused))
#else
#define TK5_BLE_INLINE static inline
#endif

TK5_BLE_INLINE int tk5_ble_uuid16_is_ycbt(uint16_t uuid16)
{
    return uuid16 == TK5_BLE_UUID16_YCBT;
}

TK5_BLE_INLINE int tk5_ble_uuid16_is_nus_family(uint16_t uuid16)
{
    return (uuid16 & 0xFFF0u) == TK5_BLE_UUID16_NUS;
}

TK5_BLE_INLINE int tk5_ble_uuid16_is_rcsp(uint16_t uuid16)
{
    return uuid16 == TK5_BLE_UUID16_RCSP_SVC ||
           uuid16 == TK5_BLE_UUID16_RCSP_WR ||
           uuid16 == TK5_BLE_UUID16_RCSP_NTF;
}

TK5_BLE_INLINE uint32_t tk5_btctrler_pack_header(uint16_t op, uint16_t argc)
{
    return ((uint32_t)argc << 16) | (uint32_t)op;
}

void     tk5_ble_adv_arm(void);
uint32_t tk5_ble_adv_set_mode(uint32_t mode);
uint32_t tk5_ble_btctrler_post(uint32_t op, uint32_t argc, const uint32_t *args);
int      tk5_ble_notify(uint16_t att_handle, const uint8_t *data, uint16_t len);

#ifdef __cplusplus
}
#endif

#endif /* TK5_BLE_H */
