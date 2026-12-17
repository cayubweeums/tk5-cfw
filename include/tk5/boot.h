/* TK5 boot sequence, RTOS task bring-up, and app_core startup definitions.
 *
 * AC632N silicon ROM + uboot.boot initialize flash XIP and jump to _start at
 * 0x01E00120 (asm/reloc/00_startup.S). _start saves uboot handoff info into
 * 0x0800..0x0840, zeroes .bss1/.bss2, copies .data/.data_code, and hands off
 * to the C runtime and RTOS task bring-up chain.
 */
#ifndef TK5_BOOT_H
#define TK5_BOOT_H

#include <stddef.h>
#include <stdint.h>

#include "ram_layout.h"

#ifdef __cplusplus
extern "C" {
#endif

/* -------------------------------------------------------------------------
 * Flash entry, layout boundaries, and boot constants
 * ------------------------------------------------------------------------- */
#define TK5_APP_ENTRY_VA               0x01E00120u
#define TK5_OTA_REBOOT_TRAMPOLINE_VA   0x01E001D0u
#define TK5_APP_TEXT1_START_VA         0x01E0025Cu
#define TK5_APP_FLASH_MAX_SIZE         293600u /* 0x01E00120..0x01E47C00 */
#define TK5_BOOT_SYS_CLK_DEFAULT_HZ    24000000u
#define TK5_BOOT_MAGIC_HDLE            0x454C4448u /* "HDLE" LE */

/* -------------------------------------------------------------------------
 * Named RTOS tasks and stock bring-up reference VAs (src/ycbt/boot_fw.h)
 * ------------------------------------------------------------------------- */
#define TK5_TASK_NAME_APP_CORE         "app_core"
#define TK5_TASK_NAME_MISC             "misc_task"
#define TK5_TASK_NAME_BPHR             "bphr_task"
#define TK5_TASK_NAME_GS               "gs_task"
#define TK5_TASK_NAME_BTCTRLER         "btctrler"
#define TK5_TASK_NAME_BTSTACK          "btstack"

#define TK5_TASK_MISC_VA               0x01E0B256u
#define TK5_TASK_BPHR_VA               0x01E0D570u
#define TK5_TASK_GS_VA                 0x01E09F3Eu

#define TK5_APP_CORE_MSG_BOOT          0x00300000u
#define TK5_APP_CORE_MSG_TYPE_3        3u
#define TK5_APP_CORE_WAIT_MAX_RETRIES  0x14u

/* Factory / misc_task event IDs */
#define TK5_MISC_EVT_PARSE_HIST        0x35u
#define TK5_MISC_EVT_PADDING           0x36u

/* BPHR task bring-up / measurement event IDs */
#define TK5_BPHR_EVT_KIND3             0x03u
#define TK5_BPHR_EVT_OPEN              0x08u
#define TK5_BPHR_EVT_KIND1             0x0Au
#define TK5_BPHR_EVT_INIT              0x16u

typedef enum tk5_task_id {
    TK5_TASK_ID_APP_CORE = 0,
    TK5_TASK_ID_MISC     = 1,
    TK5_TASK_ID_BPHR     = 2,
    TK5_TASK_ID_GS       = 3,
    TK5_TASK_ID_BTCTRLER = 4,
    TK5_TASK_ID_BTSTACK  = 5,
    TK5_TASK_ID_COUNT    = 6,
} tk5_task_id_t;

typedef struct tk5_task_desc {
    const char *name;
    void      (*entry)(void *arg);
    uint8_t     prio;
    uint8_t     reserved[3];
    uint32_t    stack_size;
    int32_t     queue_size;
} tk5_task_desc_t;

/* 32-byte boot context block corresponding to g_ram_3e10 (FUN_01e21940) */
typedef struct tk5_boot_ctx {
    uint32_t magic;
    uint32_t reset_reason;
    uint32_t sys_clk_hz;
    uint32_t flags;
    uint32_t reserved[4];
} tk5_boot_ctx_t;

_Static_assert(sizeof(tk5_boot_ctx_t) == 32u, "tk5_boot_ctx_t must be 32 B");

/* -------------------------------------------------------------------------
 * Pure inline helpers
 * ------------------------------------------------------------------------- */
#if defined(__GNUC__) || defined(__clang__)
#define TK5_BOOT_INLINE static inline __attribute__((unused))
#else
#define TK5_BOOT_INLINE static inline
#endif

TK5_BOOT_INLINE int tk5_boot_magic_is_hdle(const uint8_t bytes[4])
{
    uint32_t word = ((uint32_t)bytes[0]) |
                    ((uint32_t)bytes[1] << 8) |
                    ((uint32_t)bytes[2] << 16) |
                    ((uint32_t)bytes[3] << 24);
    return word == TK5_BOOT_MAGIC_HDLE;
}

TK5_BOOT_INLINE int tk5_boot_evt_is_factory(uint32_t evt)
{
    return (evt == TK5_MISC_EVT_PARSE_HIST) || (evt == TK5_MISC_EVT_PADDING);
}

/* -------------------------------------------------------------------------
 * Startup & bring-up entry points (asm/reloc/00_startup.S & Phase 3 C)
 * ------------------------------------------------------------------------- */
void tk5_boot_capture_uboot_info(const void *uboot_handoff);
void tk5_boot_init_ram(void);
void tk5_boot_tasks_start(void);
void tk5_boot_ota_reboot(void);

#ifdef __cplusplus
}
#endif

#endif /* TK5_BOOT_H */
