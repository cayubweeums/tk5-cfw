/* AC632N (BD19) silicon mask-ROM external ABI declarations.
 *
 * All functions declared here reside in silicon mask ROM (0x02100000..0x02106FFC,
 * low alias 0x00100000) and are bound at link time via linker/rom_symbols.ld.
 * Signatures and parameter counts are verified against BD19 rom.lst and stock
 * TK5 1.20 app.bin call sites in asm/reloc/.
 *
 * Never define fake bodies for these symbols in any flashable image.
 */
#ifndef TK5_AC632N_ROM_API_H
#define TK5_AC632N_ROM_API_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Silicon mask-ROM address ranges */
#define AC632N_ROM_LOW_ALIAS          0x00100000u
#define AC632N_ROM_MAIN_ENTRY_ADDR    0x00106060u
#define AC632N_ROM_VMA_BASE           0x02100000u
#define AC632N_ROM_VMA_END            0x02107000u
#define AC632N_ROM_STUB_TABLE_START   0x02106D98u
#define AC632N_ROM_STUB_TABLE_END     0x02107000u
#define AC632N_ROM_REFERENCED_STUBS   46u

/* Fixed silicon/uboot RAM boundaries proven from crt0 (_start) and BD19 rom.lst */
#define AC632N_ROM_LOW_SCRATCH_START  0x0000u
#define AC632N_ROM_LOW_SCRATCH_END    0x0800u
#define AC632N_UBOOT_BOOT_INFO_ADDR   0x0800u
#define AC632N_UBOOT_BOOT_INFO_SIZE   0x0040u
#define AC632N_ROM_RUNTIME_RAM_START  0xFC00u
#define AC632N_ROM_RUNTIME_RAM_END    0x10000u
#define AC632N_ROM_SYS_CLK_HZ_ADDR    0xFC04u

/* JieLi OS wrapper common option / error constants */
#define AC632N_OS_NO_ERR              0
#define AC632N_OS_WAIT_FOREVER        0
#define AC632N_OS_DEL_NO_PEND         0
#define AC632N_OS_DEL_ALWAYS          1

/* Mask-ROM cold/OTA reboot entry jumped to via rti from _ota_reboot_trampoline (0x00106060) */
extern void rom_main_entry(void);

/* --- Interrupt control (mask_export.c) --- */
void rom_local_irq_enable(void);                                     /* 0x02106D98 */
void rom_local_irq_disable(void);                                    /* 0x02106D9C */

/* --- Mask-ROM hook registration (mask_export.c) --- */
void rom_mask_init(                                                  /* 0x02106F38 */
    void (*mask_free)(void *ptr),
    void *(*mask_malloc)(size_t size),
    void (*mask_stack_free)(void *ptr),
    void *(*mask_stack_malloc)(size_t size),
    void (*port_suppress_ticks_and_sleep)(uint32_t expected_idle_time),
    void (*port_start_first_task)(void),
    void (*exception_irq_hook)(void),
    void (*idle_hook)(void),
    void (*mask_putchar)(int ch),
    void (*mask_log_e)(const char *fmt, ...)
);

/* --- FreeRTOS / JieLi OS wrapper (os_api.c, tasks.c, port.c) --- */
void rom_os_init(void);                                              /* 0x02106DA4 */
void rom_os_start(void);                                             /* 0x02106DA8 */
void rom_os_get_curr_tcb_var(void **curr_tcb_out, void **high_curr_tcb_out); /* 0x02106DAC */
int rom_os_task_create(                                              /* 0x02106DB0 */
    void (*task_func)(void *arg),
    void *arg,
    uint8_t prio,
    uint32_t stack_size,
    int qsize,
    const char *name
);
const char *rom_os_current_task_rom(void);                           /* 0x02106DB4 */
void rom_os_time_dly(uint32_t ticks);                                /* 0x02106DB8 */
int rom_os_task_del(const char *name);                               /* 0x02106DC8 */
int rom_os_taskq_pend(const char *fmt, int *msg, int msg_size);      /* 0x02106DD0 */
int rom_os_taskq_post_type(const char *name, int type, int argc, int *argv); /* 0x02106DE0 */
int rom_os_taskq_del_type(const char *name, int type);               /* 0x02106DFC */

int rom_os_sem_create(void *sem, int count);                         /* 0x02106E00 */
int rom_os_sem_pend(void *sem, int timeout);                         /* 0x02106E08 */
int rom_os_sem_post(void *sem);                                      /* 0x02106E0C */

int rom_os_mutex_create(void *mutex);                                /* 0x02106E1C */
int rom_os_mutex_del(void *mutex, int block);                        /* 0x02106E20 */
int rom_os_mutex_pend(void *mutex, int timeout);                     /* 0x02106E24 */
int rom_os_mutex_post(void *mutex);                                  /* 0x02106E28 */

void *rom_xTaskGetHandle(const char *name);                          /* 0x02106E3C */
uint32_t rom_prvGetExpectedIdleTime(void);                           /* 0x02106E78 */
int rom_eTaskConfirmSleepModeStatus(void);                           /* 0x02106E7C */
void rom_vTaskStepTick(uint32_t ticks_to_jump);                      /* 0x02106E80 */
void rom_OS_ClrPending(void);                                        /* 0x02106E98 */
void rom_vTickISR(void);                                             /* 0x02106E9C */

/* --- Physical page allocator & VMM (pmalloc.c, vmalloc.c) --- */
void rom_pmalloc_init(uint32_t start_addr, uint32_t end_addr);       /* 0x02106EA0 */
uint32_t rom_pmalloc_get_unused_pages(void);                         /* 0x02106EAC */
void rom_vmm_init_(uint32_t vmem_base, uint32_t vmem_size);          /* 0x02106EB8 */
void *rom_vmalloc_(void *hint, size_t size);                         /* 0x02106EBC */
void rom_vfree_(void *ptr, size_t size);                             /* 0x02106EC0 */
uint32_t rom_vmem_start(void);                                       /* 0x02106EC8 */
uint32_t rom_vmem_end(void);                                         /* 0x02106ECC */
int rom_vmalloc_v2(void *ptr, size_t size);                          /* 0x02106ED4 */
void rom_vfree_v2(void *ptr, size_t size);                           /* 0x02106ED8 */
void rom_vcopy_(void *dst, const void *src, size_t size);            /* 0x02106EDC */

/* --- Standard memory & string routines (mask ROM libc) --- */
void *rom_memcpy(void *dst, const void *src, size_t n);              /* 0x02106EE4 */
int rom_memcmp(const void *a, const void *b, size_t n);              /* 0x02106EEC */
void *rom_memset(void *dst, int c, size_t n);                        /* 0x02106EF0 */
int rom_strcmp(const char *a, const char *b);                        /* 0x02106EF4 */
char *rom_strcpy(char *dst, const char *src);                        /* 0x02106EF8 */
size_t rom_strlen(const char *s);                                    /* 0x02106EFC */
int rom_strncmp(const char *a, const char *b, size_t n);             /* 0x02106F00 */
char *rom_strchr(const char *s, int c);                              /* 0x02106F08 */

/* --- Serial Flash Controller & cache control (sfc.c, cache.c) --- */
void rom_sfc_resume(uint32_t disable_dcache_bit);                    /* 0x02106F28 */
void rom_sfc_drop_cache(uint32_t addr, uint32_t len);                /* 0x02106F2C */

#ifdef __cplusplus
}
#endif

#endif /* TK5_AC632N_ROM_API_H */
