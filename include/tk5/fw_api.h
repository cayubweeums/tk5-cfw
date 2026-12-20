/* TK5 Firmware Internal Service API — readable domain names over stock ABI symbols.
 *
 * Maps clean tk5_* domain names directly to stock ABI fn_01e* symbols with zero
 * flash/runtime overhead, plus canonical YCBT command/status constants.
 * Device builds only (gated by !TK5_HOST_TEST where firmware symbols are used).
 */
#ifndef TK5_FW_API_H
#define TK5_FW_API_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* -------------------------------------------------------------------------
 * Canonical YCBT Command / Subcommand / Status Constants (fn_01e10ab8)
 * ------------------------------------------------------------------------- */
#define TK5_YCBT_CMD_SET               0x01u
#define TK5_YCBT_CMD_GET               0x02u
#define TK5_YCBT_CMD_APP_CTRL          0x03u
#define TK5_YCBT_CMD_HISTORY           0x05u
#define TK5_YCBT_CMD_LIVE_TX           0x06u

#define TK5_YCBT_SUB_SETTIME           0x00u /* 0x0100 */
#define TK5_YCBT_SUB_GOAL              0x02u /* 0x0102 */
#define TK5_YCBT_SUB_USER_INFO         0x03u /* 0x0103 */
#define TK5_YCBT_SUB_HR_MONITOR        0x0Cu /* 0x010C */
#define TK5_YCBT_SUB_FACTORY_RESET     0x0Eu /* 0x010E */
#define TK5_YCBT_SUB_SPO2_MONITOR      0x26u /* 0x0126 */

#define TK5_YCBT_SUB_DEVICE_INFO       0x00u /* 0x0200 */
#define TK5_YCBT_SUB_SUPPORT_CFG       0x01u /* 0x0201 */
#define TK5_YCBT_SUB_DEVICE_LOG        0x08u /* 0x0208 */

#define TK5_YCBT_SUB_MEASURE_CTRL      0x2Fu /* 0x032F */

#define TK5_YCBT_SUB_HIST_SLEEP        0x04u /* 0x0504 */

#define TK5_YCBT_STATUS_OK             0x00u
#define TK5_YCBT_STATUS_ERR            0x01u
#define TK5_YCBT_STATUS_UNSUPPORTED    0xFCu /* 252 */
#define TK5_YCBT_STATUS_BAD_MAGIC      0xFEu /* 254 */

#ifndef TK5_HOST_TEST

/* -------------------------------------------------------------------------
 * Zero-overhead readable aliases for core firmware services
 * ------------------------------------------------------------------------- */
/* Dynamic heap (src/sdk/heap_cbuf.c) */
#define tk5_malloc                 fn_01e32b3a
#define tk5_free                   fn_01e32b90

/* VFS / FatFS file I/O (src/sdk/vfs.c) */
#define tk5_vfs_open               fn_01e34288
#define tk5_vfs_read               fn_01e343c0
#define tk5_vfs_seek               fn_01e343fe
#define tk5_vfs_write              fn_01e344d4
#define tk5_vfs_close              fn_01e34512

/* Logging & USERLOG (src/board/board_sys.c, src/storage/userlog_fs.c, imu_sc7a2x.c) */
#define tk5_log_printf             fn_01e03886
#define tk5_userlog_printf         fn_01e041a0
#define tk5_sleep_log_printf       fn_01e21b7e

/* RTC / Civil Time (src/power/fuel_lut.c, src/storage/userlog_fs.c) */
#define tk5_rtc_get_epoch          fn_01e04076
#define tk5_rtc_set_epoch          fn_01e0406a
#define tk5_rtc_write_p11          fn_01e04026
#define tk5_rtc_read_datetime      fn_01e03e54
#define tk5_rtc_civil_to_epoch     fn_01e03c56
#define tk5_rtc_epoch_to_civil     fn_01e03d44

/* Sleep Storage & History FS (src/storage/userlog_geom.c, userlog_fs.c) */
#define tk5_sleep_fs_ready         fn_01e040ae
#define tk5_sleep_form_reset       fn_01e04336
#define tk5_sleep_form_write_rec   fn_01e043c2
#define tk5_sleep_form_load_window fn_01e04db2
#define tk5_sleep_event_dispatch   fn_01e04fb2
#define tk5_wear_query             fn_01e03e6c

/* YCBT Framing & Power (src/ycbt/frame.c, power/fuel_lut.c, ycbt_rtc_sched.c) */
#define tk5_ycbt_send_reply        fn_01e0f07c
#define tk5_is_charging            fn_01e09590
#define tk5_delay_us               fn_01e095d6

/* PPG Measure & RCSP Auth (src/sensors/ppg_hal_drv.c, src/ota/rcsp_ota.c) */
#define tk5_meas_timer_arm         fn_01e0e5ee
#define tk5_live_measure_ctrl      fn_01e0e7c2
#define tk5_rcsp_tx_send           fn_01e015ec
#define tk5_rcsp_auth_handle       fn_01e01606

/* IEEE-754 Soft-Float Helpers (src/power/fuel_lut.c — zero libgcc ABI) */
#define tk5_i32_abs                fn_01e2a982
#define tk5_f32_cmp_le             fn_01e2b032
#define tk5_f32_cmp_ge             fn_01e2b08e
#define tk5_f32_cmp_gt             fn_01e2b092
#define tk5_f32_add                fn_01e2b3c2
#define tk5_f32_to_i32             fn_01e2b57c
#define tk5_i32_to_f32             fn_01e2b602
#define tk5_f32_mul                fn_01e2b95c
#define tk5_f32_to_f64             fn_01e2bcca
#define tk5_u32_to_f32             fn_01e2bd84

#endif /* !TK5_HOST_TEST */

#ifdef __cplusplus
}
#endif

#endif /* TK5_FW_API_H */
