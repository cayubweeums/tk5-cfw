/* AC632N (BD19) silicon mask-ROM external ABI declarations.
 *
 * All functions declared here reside in silicon mask ROM (0x02100000..0x02106FFC,
 * low alias 0x00100000) and are bound at link time via linker/rom_symbols.ld.
 * Signatures and parameter counts are verified against BD19 rom.lst and stock
 * TK5 1.20 app.bin call sites.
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

/* Fixed silicon/uboot RAM boundaries proven from crt0 (_start) and BD19 rom.lst */
#define AC632N_ROM_LOW_SCRATCH_START 0x0000u
#define AC632N_ROM_LOW_SCRATCH_END   0x0800u
#define AC632N_UBOOT_BOOT_INFO_ADDR  0x0800u
#define AC632N_UBOOT_BOOT_INFO_SIZE  0x0040u
#define AC632N_ROM_RUNTIME_RAM_START 0xFC00u
#define AC632N_ROM_RUNTIME_RAM_END   0x10000u
#define AC632N_ROM_SYS_CLK_HZ_ADDR   0xFC04u

/* Mask-ROM cold/OTA reboot entry jumped to via rti from _ota_reboot_trampoline */
extern void rom_main_entry(void);

/* --- Interrupt control (mask_export.c) --- */
void rom_local_irq_enable(void);
void rom_local_irq_disable(void);

/* --- Mask-ROM hook registration (mask_export.c) --- */
void rom_mask_init(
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
void rom_os_init(void);
void rom_os_start(void);
void rom_os_get_curr_tcb_var(void **curr_tcb_out, void **high_curr_tcb_out);
int rom_os_task_create(
    void (*task_func)(void *arg),
    void *arg,
    uint8_t prio,
    uint32_t stack_size,
    int qsize,
    const char *name
);
const char *rom_os_current_task_rom(void);
void rom_os_time_dly(uint32_t ticks);
int rom_os_task_del(const char *name);
int rom_os_taskq_pend(const char *fmt, int *msg, int msg_size);
int rom_os_taskq_post_type(const char *name, int type, int argc, int *argv);
int rom_os_taskq_del_type(const char *name, int type);

int rom_os_sem_create(void *sem, int count);
int rom_os_sem_pend(void *sem, int timeout);
int rom_os_sem_post(void *sem);

int rom_os_mutex_create(void *mutex);
int rom_os_mutex_del(void *mutex);
int rom_os_mutex_pend(void *mutex, int timeout);
int rom_os_mutex_post(void *mutex);

void *rom_xTaskGetHandle(const char *name);
uint32_t rom_prvGetExpectedIdleTime(void);
int rom_eTaskConfirmSleepModeStatus(void);
void rom_vTaskStepTick(uint32_t ticks_to_jump);
void rom_OS_ClrPending(void);
void rom_vTickISR(void);

/* --- Physical page allocator & VMM (pmalloc.c, vmalloc.c) --- */
void rom_pmalloc_init(uint32_t start_addr, uint32_t end_addr);
uint32_t rom_pmalloc_get_unused_pages(void);
void rom_vmm_init_(uint32_t vmem_base, uint32_t vmem_size);
void *rom_vmalloc_(void *hint, size_t size);
void rom_vfree_(void *ptr, size_t size);
uint32_t rom_vmem_start(void);
uint32_t rom_vmem_end(void);
int rom_vmalloc_v2(void *ptr, size_t size);
void rom_vfree_v2(void *ptr, size_t size);
void rom_vcopy_(void *dst, const void *src, size_t size);

/* --- Standard memory & string routines (mask ROM libc) --- */
void *rom_memcpy(void *dst, const void *src, size_t n);
int rom_memcmp(const void *a, const void *b, size_t n);
void *rom_memset(void *dst, int c, size_t n);
int rom_strcmp(const char *a, const char *b);
char *rom_strcpy(char *dst, const char *src);
size_t rom_strlen(const char *s);
int rom_strncmp(const char *a, const char *b, size_t n);
char *rom_strchr(const char *s, int c);

/* --- Serial Flash Controller & cache control (sfc.c, cache.c) --- */
void rom_sfc_resume(uint32_t disable_dcache_bit);
void rom_sfc_drop_cache(uint32_t addr, uint32_t len);

#ifdef __cplusplus
}
#endif

#endif /* TK5_AC632N_ROM_API_H */
