/* TK5 sensors domain header: PPG/BP/SpO2/HRV/Stress measure (0x032F),
 * auto-HR monitor (0x010C), SpO2 monitor (0x0126), IMU wear detection,
 * I2C sensor bus probe, SAR ADC/VBAT fuel, and LED PWM control.
 *
 * Verified stock TK5 1.20 invariants (src/stubs/NAMED-RAM.md, src/ycbt/ headers):
 *   - Measure-obj +0x104 (RAM 0x4504) is CLOSED / stock NULL (no notify
 *     installer; LIVE TX uses soft-timer callbacks). RAM 0x4504 is reused by
 *     LED PWM as a 16-byte descriptor copy.
 *   - SpO2 monitor 0x0126 is ACK-only on stock 1.20 (no period RAM stored);
 *     timezone 0x0144 hits the same residual and returns 0xFC.
 *   - Mask-ROM callbacks at 0x4AF8 (LED PWM), 0x4B44 (sleep wear), and
 *     0x4B4C / 0x4B50 (charge/wear query) are declare-only slots — do not
 *     invent ROM bodies or installers.
 */
#ifndef TK5_SENSORS_H
#define TK5_SENSORS_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* -------------------------------------------------------------------------
 * 1. Live Measurement Control (YCBT 0x032F -> stock FUN_01e0e7c2)
 * ------------------------------------------------------------------------- */
typedef enum tk5_meas_type {
    TK5_MEAS_TYPE_HR     = 0,
    TK5_MEAS_TYPE_BP     = 1,
    TK5_MEAS_TYPE_SPO2   = 2,
    TK5_MEAS_TYPE_NOP4   = 4,  /* passthrough no-op */
    TK5_MEAS_TYPE_HRV    = 10,
    TK5_MEAS_TYPE_STRESS = 12,
} tk5_meas_type_t;

typedef enum tk5_meas_cmd {
    TK5_MEAS_CMD_STOP       = 0,
    TK5_MEAS_CMD_START      = 1,
    TK5_MEAS_CMD_CONTINUOUS = 2, /* >2 rejected after charge check */
} tk5_meas_cmd_t;

/* Active measurement enable bitmask (stock uRam0000436c) */
#define TK5_MEAS_MASK_HR               0x0001u
#define TK5_MEAS_MASK_BP               0x0002u
#define TK5_MEAS_MASK_SPO2             0x0004u
#define TK5_MEAS_MASK_HRV              0x0400u
#define TK5_MEAS_MASK_STRESS           0x1000u

/* Soft-timer cadences (FUN_01e0e5ee / FUN_01e0e5f0) */
#define TK5_MEAS_TIMER_DEFAULT_MS      1000u
#define TK5_MEAS_TIMER_MIN_MS          100u

/* Measure result object offsets from g_ram_4400 (0x4400) */
#define TK5_MEAS_OFF_NTF_CB_CLOSED     0x104u /* stock NULL; do not install */
#define TK5_MEAS_OFF_FLAGS             0x108u
#define TK5_MEAS_OFF_HR                0x118u
#define TK5_MEAS_OFF_BP_SYS            0x127u
#define TK5_MEAS_OFF_BP_DIA            0x128u
#define TK5_MEAS_OFF_SPO2              0x12Eu

/* LIVE TX telemetry frame types & payload lengths (src/ycbt/live_tx_fw.h) */
#define TK5_LIVE_FTYPE_HR              0x0601u
#define TK5_LIVE_FTYPE_SPO2            0x0602u
#define TK5_LIVE_FTYPE_BP_HRV          0x0603u
#define TK5_LIVE_FTYPE_STRESS          0x0610u
#define TK5_LIVE_LEN_HR                7u
#define TK5_LIVE_LEN_SPO2              7u
#define TK5_LIVE_LEN_BP                0x14u
#define TK5_LIVE_LEN_STRESS            0x1Cu

typedef struct tk5_meas_result {
    uint16_t active_mask;
    uint8_t  hr_bpm;
    uint8_t  bp_sys;
    uint8_t  bp_dia;
    uint8_t  spo2_pct;
    uint8_t  hrv_ms;
    uint8_t  stress_score;
    uint8_t  wear_ok;
    uint8_t  on_charger;
    uint8_t  reserved[2];
} tk5_meas_result_t;

_Static_assert(sizeof(tk5_meas_result_t) == 12u, "tk5_meas_result_t size mismatch");

/* -------------------------------------------------------------------------
 * 2. Periodic Auto-HR (0x010C) & SpO2 Monitor (0x0126)
 * ------------------------------------------------------------------------- */
#define TK5_SENSOR_FTYPE_HRMON         0x010Cu /* stores [enable, minutes] */
#define TK5_SENSOR_HRMON_FLAG_BIT      0x20u
#define TK5_SENSOR_FTYPE_SPO2MON       0x0126u /* ACK-only on stock 1.20 */
#define TK5_SENSOR_FTYPE_TZ            0x0144u /* unsupported -> 0xFC */
#define TK5_SENSOR_STATUS_UNSUPPORTED  0xFCu

typedef struct tk5_hrmon_cfg {
    uint8_t  enable;
    uint8_t  interval_min;
    uint16_t reserved;
    uint32_t flags;
} tk5_hrmon_cfg_t;

_Static_assert(sizeof(tk5_hrmon_cfg_t) == 8u, "tk5_hrmon_cfg_t size mismatch");

/* -------------------------------------------------------------------------
 * 3. IMU / Wear Detection & Charge-Wear Gate
 * ------------------------------------------------------------------------- */
#define TK5_WEAR_AXIS_MIN              5u
#define TK5_WEAR_AXIS_MAX              0x50u
#define TK5_CHARGE_WEAR_FAIL_CODE      5u /* return==5 from FUN_01e03e6c */

/* IMU object field offsets (src/ycbt/wear_fw.h) */
#define TK5_IMU_OFF_WEAR_FLAG          0x441u
#define TK5_IMU_OFF_WEAR_STICKY        0x442u
#define TK5_IMU_OFF_WEAR_QUALITY       0x443u
#define TK5_IMU_OFF_WEAR_COUNTER       0x444u

/* Declare-only ROM callback slots (do NOT invent bodies/installers) */
#define TK5_ROM_CB_SLOT_LED_PWM        0x4AF8u
#define TK5_ROM_CB_SLOT_SLEEP_WEAR     0x4B44u
#define TK5_ROM_CB_SLOT_CHARGE_0       0x4B4Cu
#define TK5_ROM_CB_SLOT_CHARGE_1       0x4B50u

typedef struct tk5_wear_state {
    uint8_t  worn;
    uint8_t  sticky;
    uint8_t  quality;
    uint8_t  on_charger;
    uint32_t counter;
} tk5_wear_state_t;

_Static_assert(sizeof(tk5_wear_state_t) == 8u, "tk5_wear_state_t size mismatch");

/* -------------------------------------------------------------------------
 * 4. I2C Bus & Algorithm Sensor Probe (stock FUN_01e07f64)
 * ------------------------------------------------------------------------- */
#define TK5_I2C_OK                     0
#define TK5_I2C_ERR_DISABLED           (-1)
#define TK5_I2C_ERR_XFER               (-2)
#define TK5_ALGO_PROBE_CLASS_ID        9u

/* -------------------------------------------------------------------------
 * 5. SAR ADC / VBAT Fuel & LED PWM
 * ------------------------------------------------------------------------- */
#define TK5_ADC_MEAN_SAMPLES           16u
#define TK5_LED_PWM_DESC_SIZE          16u /* 0x10 B copied to 0x4504 on start */
#define TK5_LED_STATE_STOPPED          6u  /* stored at 0x4570 on PWM stop */
/* Charge/LED event ids (stock table @0x1e38818; soft led_fw.h). */
#define TK5_LED_EVT_CHARGE_A           3u
#define TK5_LED_EVT_CHARGE_B           4u
#define TK5_LED_EVT_CHARG_FULL         5u

typedef struct tk5_led_pwm_desc {
    uint8_t raw[TK5_LED_PWM_DESC_SIZE];
} tk5_led_pwm_desc_t;

_Static_assert(sizeof(tk5_led_pwm_desc_t) == TK5_LED_PWM_DESC_SIZE,
               "tk5_led_pwm_desc_t size mismatch");

typedef struct tk5_battery_state {
    uint16_t vbat_mv;
    uint16_t cal_halfword; /* from tk5_boot_info()->adc_vbg_cal (0x081E) */
    uint8_t  pct;          /* 0..100 (stock g_ram_0b10 + 1) */
    uint8_t  charging;     /* (AC632N_MMIO_P33_CHG_STATUS >> 3) & 1 */
    uint8_t  reserved[2];
} tk5_battery_state_t;

_Static_assert(sizeof(tk5_battery_state_t) == 8u, "tk5_battery_state_t size mismatch");

/* -------------------------------------------------------------------------
 * Pure inline helpers
 * ------------------------------------------------------------------------- */
#if defined(__GNUC__) || defined(__clang__)
#define TK5_SENSORS_INLINE static inline __attribute__((unused))
#else
#define TK5_SENSORS_INLINE static inline
#endif

TK5_SENSORS_INLINE uint16_t tk5_meas_type_to_mask(uint8_t mtype)
{
    switch (mtype) {
    case TK5_MEAS_TYPE_HR:     return TK5_MEAS_MASK_HR;
    case TK5_MEAS_TYPE_BP:     return TK5_MEAS_MASK_BP;
    case TK5_MEAS_TYPE_SPO2:   return TK5_MEAS_MASK_SPO2;
    case TK5_MEAS_TYPE_HRV:    return TK5_MEAS_MASK_HRV;
    case TK5_MEAS_TYPE_STRESS: return TK5_MEAS_MASK_STRESS;
    default:                   return 0u;
    }
}

TK5_SENSORS_INLINE int tk5_wear_axis_in_band(uint8_t axis)
{
    return (axis >= TK5_WEAR_AXIS_MIN) && (axis <= TK5_WEAR_AXIS_MAX);
}

TK5_SENSORS_INLINE uint8_t tk5_i2c_write_addr8(uint8_t addr7)
{
    return (uint8_t)(addr7 << 1);
}

TK5_SENSORS_INLINE uint8_t tk5_i2c_read_addr8(uint8_t addr7)
{
    return (uint8_t)((addr7 << 1) | 1u);
}

/* -------------------------------------------------------------------------
 * Slice 3.2 host-safe SAR ADC / VBAT pure math (src/sensors/adc.c)
 * Soft drafts: src/ycbt/adc_fw.c — no tip REPLACE while app==MAX_APP_SIZE.
 * ------------------------------------------------------------------------- */
uint16_t tk5_adc_vbat_from_raw(uint32_t raw_ratio);
uint32_t tk5_adc_ratio(uint32_t sample, uint32_t ref, int cal_nibble, int cal_neg);
uint32_t tk5_adc_mean16(const uint16_t *samples);
uint32_t tk5_adc_ratio_leaf(uint32_t ref, uint32_t sample, uint16_t cal_h);

/* Host-safe I2C 7-bit → 8-bit R/W addr packers (src/sensors/i2c.c). */
uint32_t tk5_i2c_write_addr(uint8_t addr7);
uint32_t tk5_i2c_read_addr(uint8_t addr7);
uint32_t tk5_algo_probe_class(int xfer_ok);

/* Host-safe LED event name (src/sensors/led.c); NULL on unknown id. */
const char *tk5_led_evt_name(uint8_t id);

/* Slice 3.3 host-safe measure / wear (src/sensors/measure.c, wear.c). */
int      tk5_meas_cmd_ok(uint32_t start_stop);
int      tk5_meas_soft_timer_cb_ok(uint32_t cb);
int      tk5_meas_soft_timer_period_ok(uint32_t period_ms);
uint16_t tk5_meas_mask_apply(uint16_t mask, uint8_t mtype, int set_bit);
int      tk5_sleep_wear_abandoned(uint8_t abandon_flag);
int      tk5_charge_wear_failed(uint32_t query_rc);

/* LIVE TX 0x06xx framing (src/sensors/live.c). */
const char *tk5_live_ftype_name(uint16_t ftype);
int         tk5_live_hdr_fill(uint8_t *buf, uint32_t buflen, uint8_t lo, uint8_t len);
int         tk5_live_hr_ready_to_tx(uint8_t hr_bpm, uint8_t tick);

/* Auto-HR 0x010C / SpO2 mon ACK (src/sensors/hrmon.c). */
void     tk5_hrmon_payload(uint8_t enable, uint8_t minutes, uint8_t out[2]);
uint32_t tk5_hrmon_apply_flags(uint32_t flags38, uint8_t enable);
int      tk5_spo2mon_unsupported_status(uint8_t status);

/* -------------------------------------------------------------------------
 * Phase 3 C module declarations
 * ------------------------------------------------------------------------- */
uint32_t tk5_sensors_measure_ctrl(uint32_t mtype, uint32_t cmd);
void     tk5_sensors_read_result(tk5_meas_result_t *out);
int      tk5_sensors_is_charging(void);
void     tk5_sensors_wear_poll(tk5_wear_state_t *out);
int32_t  tk5_sensors_i2c_xfer(uint8_t addr7,
                              const uint8_t *wbuf, uint32_t wlen,
                              uint8_t *rbuf, uint32_t rlen);
uint16_t tk5_sensors_adc_vbat_mv(void);
uint8_t  tk5_sensors_battery_pct(void);

#ifdef __cplusplus
}
#endif

#endif /* TK5_SENSORS_H */
