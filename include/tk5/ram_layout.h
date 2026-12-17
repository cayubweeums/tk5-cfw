/* TK5 AC632N 64 KiB SRAM layout, ROM-pinned slot accessors, and core RAM structs.
 *
 * All segment bounds match census/ram_map.json and linker/ac632n_app.ld.
 * Only 0x0000..0x0840 and 0xFC00..0x10000 are hardware/mask-ROM pinned;
 * app .data, .bss1, .data_code, .bss2, and heap are relocatable via symbols.
 */
#ifndef TK5_RAM_LAYOUT_H
#define TK5_RAM_LAYOUT_H

#include <stddef.h>
#include <stdint.h>

#include "../ac632n/rom_api.h"

#ifdef __cplusplus
extern "C" {
#endif

/* -------------------------------------------------------------------------
 * 64 KiB SRAM segment table (census/ram_map.json — 9 contiguous segments)
 * ------------------------------------------------------------------------- */
#define TK5_SRAM_TOTAL_SIZE           0x10000u /* 65,536 B */

/* 1. Hardware vectors & mask-ROM cold-boot scratch (ROM-pinned, NOLOAD) */
#define TK5_RAM_ROM_LOW_START         0x0000u
#define TK5_RAM_ROM_LOW_END           0x0800u
#define TK5_RAM_ROM_LOW_SIZE          0x0800u /* 2,048 B */

/* 2. uboot handoff boot_info written by _start -> fn_01e35c70 (ROM-pinned) */
#define TK5_RAM_BOOT_INFO_START       0x0800u
#define TK5_RAM_BOOT_INFO_END         0x0840u
#define TK5_RAM_BOOT_INFO_SIZE        0x0040u /* 64 B */

/* 3. Initialized app .data copied by _start from flash LMA */
#define TK5_RAM_DATA_START            0x0840u
#define TK5_RAM_DATA_END              0x17A0u
#define TK5_RAM_DATA_SIZE             0x0F60u /* 3,936 B */

/* 4. Boot stack (sp = ssp = 0x1FB0; 16 B canary guard at bottom/top) */
#define TK5_RAM_BOOT_STACK_START      0x17A0u
#define TK5_RAM_BOOT_STACK_END        0x1FC0u
#define TK5_RAM_BOOT_STACK_SIZE       0x0820u /* 2,080 B */
#define TK5_RAM_BOOT_SP_INIT          0x1FB0u

/* 5. Zero-initialized app .bss1 (_start zeroes 0x3670 B + 16 B align pad) */
#define TK5_RAM_BSS1_START            0x1FC0u
#define TK5_RAM_BSS1_END              0x5640u
#define TK5_RAM_BSS1_SIZE             0x3680u /* 13,952 B */
#define TK5_RAM_BSS1_ZERO_SIZE        0x3670u /* 13,936 B */

/* 6. RAM-resident fast/SFC/IRQ code (.data_code, exec alias 0x02005640) */
#define TK5_RAM_DATA_CODE_START       0x5640u
#define TK5_RAM_DATA_CODE_END         0x7020u
#define TK5_RAM_DATA_CODE_SIZE        0x19E0u /* 6,624 B */
#define TK5_RAM_DATA_CODE_EXEC_VMA    0x02005640u
#define TK5_RAM_DATA_CODE_COPY_SIZE   0x19D4u /* 6,612 B */

/* 7. Zero-initialized app .bss2 */
#define TK5_RAM_BSS2_START            0x7020u
#define TK5_RAM_BSS2_END              0xBB00u
#define TK5_RAM_BSS2_SIZE             0x4AE0u /* 19,168 B */

/* 8. Dynamic pmalloc / vmm / FreeRTOS heap & BT pool */
#define TK5_RAM_HEAP_START            0xBB00u
#define TK5_RAM_HEAP_END              0xFC00u
#define TK5_RAM_HEAP_SIZE             0x4100u /* 16,640 B */

/* 9. Mask-ROM runtime SRAM (FreeRTOS/vmm/pmalloc/IRQ globals, ROM-pinned) */
#define TK5_RAM_ROM_HIGH_START        0xFC00u
#define TK5_RAM_ROM_HIGH_END          0x10000u
#define TK5_RAM_ROM_HIGH_SIZE         0x0400u /* 1,024 B */

_Static_assert(
    (TK5_RAM_ROM_LOW_SIZE + TK5_RAM_BOOT_INFO_SIZE + TK5_RAM_DATA_SIZE +
     TK5_RAM_BOOT_STACK_SIZE + TK5_RAM_BSS1_SIZE + TK5_RAM_DATA_CODE_SIZE +
     TK5_RAM_BSS2_SIZE + TK5_RAM_HEAP_SIZE + TK5_RAM_ROM_HIGH_SIZE) == TK5_SRAM_TOTAL_SIZE,
    "SRAM segments must partition exactly 64 KiB"
);

/* -------------------------------------------------------------------------
 * Mask-ROM runtime SRAM symbols (0xFC00..0x10000, census/ram_map.json)
 * ------------------------------------------------------------------------- */
#define TK5_ROM_SLOT_SYS_CLK_HZ                0xFC04u
#define TK5_ROM_SYM_THE_DEBUG_ISR_STACK        0xFC8Cu
#define TK5_ROM_SYM_UX_CURRENT_NUMBER_OF_TASKS 0xFC90u
#define TK5_ROM_SYM_CURRENT_TCB                0xFC94u
#define TK5_ROM_SYM_X_SCHEDULER_RUNNING        0xFC98u
#define TK5_ROM_SYM_UX_TASK_NUMBER             0xFC9Cu
#define TK5_ROM_SYM_UX_TOP_READY_PRIORITY      0xFCA0u
#define TK5_ROM_SYM_UX_DELETED_TASKS_CLEANUP   0xFCA4u
#define TK5_ROM_SYM_UX_SCHEDULER_SUSPENDED     0xFCA8u
#define TK5_ROM_SYM_X_NEXT_TASK_UNBLOCK_TIME   0xFCACu
#define TK5_ROM_SYM_X_TICK_COUNT               0xFCB0u
#define TK5_ROM_SYM_X_YIELD_PENDING            0xFCB4u
#define TK5_ROM_SYM_UX_PENDED_TICKS            0xFCB8u
#define TK5_ROM_SYM_X_NUM_OF_OVERFLOWS         0xFCBCu
#define TK5_ROM_SYM_HIGH_CURRENT_TCB           0xFCC0u
#define TK5_ROM_SYM_X_IDLE_TASK_HANDLE         0xFCC4u
#define TK5_ROM_SYM_UX_CRITICAL_NESTING        0xFCC8u
#define TK5_ROM_SYM_MASK_FREE                  0xFCCCu
#define TK5_ROM_SYM_MASK_MALLOC                0xFCD0u
#define TK5_ROM_SYM_MASK_STACK_MALLOC          0xFCD4u
#define TK5_ROM_SYM_MASK_STACK_FREE            0xFCD8u
#define TK5_ROM_SYM_VPORT_START_FIRST_TASK     0xFCDCu
#define TK5_ROM_SYM_MASK_SUPPRESS_TICKS_SLEEP  0xFCE0u
#define TK5_ROM_SYM_MASK_PUTCHAR               0xFCE4u
#define TK5_ROM_SYM_MASK_LOG_E                 0xFCE8u
#define TK5_ROM_SYM_EXCEPTION_IRQ_HOOK         0xFCECu
#define TK5_ROM_SYM_IDLE_HOOK                  0xFCF0u
#define TK5_ROM_SYM_PX_READY_TASKS_LISTS       0xFCF4u
#define TK5_ROM_SYM_X_DELAYED_TASK_LIST1       0xFD94u
#define TK5_ROM_SYM_X_DELAYED_TASK_LIST2       0xFDA8u
#define TK5_ROM_SYM_X_PENDING_READY_LIST       0xFDBCu
#define TK5_ROM_SYM_X_TASKS_WAITING_TERM       0xFDD0u
#define TK5_ROM_SYM_X_SUSPENDED_TASK_LIST      0xFDE4u
#define TK5_ROM_SYM_PX_DELAYED_TASK_LIST       0xFDF8u
#define TK5_ROM_SYM_PX_OVERFLOW_DELAYED_LIST   0xFDFCu
#define TK5_ROM_SYM_HEAD                       0xFE00u
#define TK5_ROM_SYM_PHYSICS_MEM                0xFE08u
#define TK5_ROM_SYM_V_MEMS                     0xFE60u

/* -------------------------------------------------------------------------
 * Core typed structs: uboot handoff info (0x0800..0x0840) & RAM bounds
 * ------------------------------------------------------------------------- */

/* Exact 64-byte boot_info structure at 0x0800..0x0840 populated by
 * _start -> fn_01e35c70 from uboot r0 handoff pointer. */
typedef struct tk5_boot_info {
    uint8_t  flash_cfg_byte; /* +0x00: b[[r0+0]+13] */
    uint8_t  reserved0[15];  /* +0x01..+0x0F */
    uint32_t sfc_base_addr;  /* +0x10: [r0+4] */
    uint32_t flash_size;     /* +0x14: [r0+8] */
    uint32_t flash_id;       /* +0x18: [[r0+0]+8] */
    uint16_t uboot_field_1c; /* +0x1C: h[r0+12] */
    uint16_t adc_vbg_cal;    /* +0x1E: h[r0+14] (0x081E ADC calibration halfword) */
    uint32_t uboot_field_20; /* +0x20: [r0+16] */
    uint32_t uboot_field_24; /* +0x24: [r0+20] */
    uint8_t  reserved1;      /* +0x28 */
    uint8_t  boot_flag_29;   /* +0x29: dereferenced at 0x0829 */
    uint8_t  reserved2[22];  /* +0x2A..+0x3F */
} tk5_boot_info_t;

_Static_assert(sizeof(tk5_boot_info_t) == TK5_RAM_BOOT_INFO_SIZE, "tk5_boot_info_t must be 64 B");
_Static_assert(offsetof(tk5_boot_info_t, sfc_base_addr) == 0x10u, "sfc_base_addr offset mismatch");
_Static_assert(offsetof(tk5_boot_info_t, adc_vbg_cal) == 0x1Eu, "adc_vbg_cal offset mismatch");
_Static_assert(offsetof(tk5_boot_info_t, uboot_field_20) == 0x20u, "uboot_field_20 offset mismatch");
_Static_assert(offsetof(tk5_boot_info_t, boot_flag_29) == 0x29u, "boot_flag_29 offset mismatch");

/* Runtime / linker-verified SRAM segment bounds descriptor */
typedef struct tk5_ram_bounds {
    uint32_t data_start;
    uint32_t data_end;
    uint32_t bss1_start;
    uint32_t bss1_end;
    uint32_t data_code_ram_start;
    uint32_t data_code_copy_size;
    uint32_t bss2_start;
    uint32_t bss2_end;
    uint32_t heap_start;
    uint32_t heap_end;
} tk5_ram_bounds_t;

_Static_assert(sizeof(tk5_ram_bounds_t) == 40u, "tk5_ram_bounds_t size mismatch");

/* -------------------------------------------------------------------------
 * ROM-pinned SRAM slot accessors (0x0000..0x0840, 0xFC00..0x10000)
 * ------------------------------------------------------------------------- */
#if defined(__GNUC__) || defined(__clang__)
#define TK5_RAM_INLINE static inline __attribute__((unused))
#else
#define TK5_RAM_INLINE static inline
#endif

#ifdef TK5_HOST_TEST

extern volatile void *tk5_ram_mock_ptr(uint32_t sram_addr);

TK5_RAM_INLINE volatile tk5_boot_info_t *tk5_boot_info(void)
{
    return (volatile tk5_boot_info_t *)tk5_ram_mock_ptr(TK5_RAM_BOOT_INFO_START);
}

TK5_RAM_INLINE uint32_t tk5_rom_slot_read32(uint32_t sram_addr)
{
    return *(volatile uint32_t *)tk5_ram_mock_ptr(sram_addr);
}

TK5_RAM_INLINE void tk5_rom_slot_write32(uint32_t sram_addr, uint32_t val)
{
    *(volatile uint32_t *)tk5_ram_mock_ptr(sram_addr) = val;
}

#else

TK5_RAM_INLINE volatile tk5_boot_info_t *tk5_boot_info(void)
{
    return (volatile tk5_boot_info_t *)(uintptr_t)TK5_RAM_BOOT_INFO_START;
}

TK5_RAM_INLINE uint32_t tk5_rom_slot_read32(uint32_t sram_addr)
{
    return *(volatile uint32_t *)(uintptr_t)sram_addr;
}

TK5_RAM_INLINE void tk5_rom_slot_write32(uint32_t sram_addr, uint32_t val)
{
    *(volatile uint32_t *)(uintptr_t)sram_addr = val;
}

#endif /* TK5_HOST_TEST */

TK5_RAM_INLINE uint32_t tk5_rom_sys_clk_hz(void)
{
    return tk5_rom_slot_read32(TK5_ROM_SLOT_SYS_CLK_HZ);
}

TK5_RAM_INLINE void tk5_rom_set_sys_clk_hz(uint32_t hz)
{
    tk5_rom_slot_write32(TK5_ROM_SLOT_SYS_CLK_HZ, hz);
}

TK5_RAM_INLINE int tk5_ram_addr_is_rom_pinned(uint32_t addr)
{
    return (addr < TK5_RAM_BOOT_INFO_END) ||
           (addr >= TK5_RAM_ROM_HIGH_START && addr < TK5_RAM_ROM_HIGH_END);
}

TK5_RAM_INLINE int tk5_ram_addr_is_app_relocatable(uint32_t addr)
{
    return (addr >= TK5_RAM_DATA_START) && (addr < TK5_RAM_ROM_HIGH_START);
}

/* -------------------------------------------------------------------------
 * Linker script symbols (linker/ac632n_app.ld) & relocatable asm RAM anchors
 * ------------------------------------------------------------------------- */
extern uint8_t __rom_low_start[];
extern uint8_t __rom_low_end[];
extern uint8_t __data_vma_start[];
extern uint8_t __data_vma_end[];
extern uint8_t __bss1_start[];
extern uint8_t __bss1_end[];
extern uint8_t __data_code_vma_start[];
extern uint8_t __data_code_vma_end[];
extern uint8_t __bss2_start[];
extern uint8_t __bss2_end[];
extern uint8_t __rom_high_start[];
extern uint8_t __rom_high_end[];

/* Relocatable stock RAM anchors exported by asm/reloc/40_data.S & 60_bss_syms.S
 * (use these linker symbols in lifted C instead of raw hex address casts). */
extern uint8_t g_ram_0a36[]; /* RAM .data_code IRQ/SFC flag (50_data_code_tu01) */
extern uint8_t g_ram_0a48[]; /* VFS/BLE alloc ctx slot (fn_01e33c9e) */
extern uint8_t g_ram_0a74[]; /* VFS scale word (fn_01e32676) */
extern uint8_t g_ram_0a78[]; /* soft-timer intrusive list head */
extern uint8_t g_ram_0ad5[]; /* spo2/sleep hour window bytes (fn_01e21f10) */
extern uint8_t g_ram_0a40[]; /* OS init list head (fn_01e35cc2) */
extern uint8_t g_ram_0b10[]; /* fuel/battery state (+0x01 = batt %) */
extern uint8_t g_ram_0b6c[]; /* crypto cfg blob addr (fn_01e42c7e) */
extern uint8_t g_ram_0c90[]; /* FatFS obj ptr slot (fn_01e2a98a) */
extern uint8_t g_ram_10c0[]; /* FatFS flag byte (fn_01e2cab4) */
extern uint8_t g_ram_0a6c[]; /* VFS mount list head (tu15) */
extern uint8_t g_ram_10c8[]; /* FatFS list start (fn_01e2c2fe) */
extern uint8_t g_ram_1fc0[]; /* btstack/FatFS BSS1 base (fn_01e2f438 +533) */
extern uint8_t g_ram_1fc4[]; /* FatFS list start (fn_01e2f0e4) */
extern uint8_t g_ram_10cc[]; /* FatFS halfword slot (fn_01e2f40e) */
extern uint8_t g_ram_10d0[]; /* FatFS byte bank (fn_01e2e68a +17) */
extern uint8_t g_ram_1104[]; /* object pointer slot (fn_01e2f984) */
extern uint8_t g_ram_1108[]; /* OS init node pool start (fn_01e35cc2) */
extern uint8_t g_ram_1148[]; /* algo table1148 gate/half (fn_01e3c904) */
extern uint8_t g_ram_1548[]; /* algo slot cb word (fn_01e3ca18) */
extern uint8_t g_ram_1564[]; /* btctrler byte bank (fn_01e3cb7a) */
extern uint8_t g_ram_1608[]; /* btctrler halfword slot (fn_01e410ba) */
extern uint8_t g_ram_161c[]; /* power word-pair slot (fn_01e41a9a) */
extern uint8_t g_ram_16dc[]; /* crypto word slot (fn_01e42706) */
extern uint8_t g_ram_16e0[]; /* delay/crypto callback slot (fn_01e42710) */
extern uint8_t g_ram_16e8[]; /* clock voltage trim table (fn_01e446ea) */
extern uint8_t g_ram_16fa[]; /* clock default voltage trim byte (fn_01e446ea) */
extern uint8_t g_ram_170c[]; /* clock/PLL stride-20 limit table (fn_01e444e0) */
extern uint8_t g_ram_1710[]; /* fuel LUT stride-20 table (fn_01e444b8) */
extern uint8_t g_ram_17a0[]; /* boot-stack bottom canary guard (fn_01e32dd8) */
extern uint8_t g_ram_1fb0[]; /* boot-stack top canary guard (fn_01e32dd8) */
extern uint8_t g_ram_21ec[]; /* FatFS cb object (fn_01e2cd08) */
extern uint8_t g_ram_21f4[]; /* FatFS list head (fn_01e2ceac) */
extern uint8_t g_ram_21fc[]; /* delay slot store (fn_01e2cd1e) */
extern uint8_t g_ram_2208[]; /* FatFS slot table (fn_01e2cce4) */
extern uint8_t g_ram_2220[]; /* FatFS halfword bank (fn_01e2e4e0 +274) */
extern uint8_t g_ram_2350[]; /* FatFS obj ptr (fn_01e2c208) */
extern uint8_t g_ram_23b4[]; /* FatFS flag bank (fn_01e2cae2 +181) */
extern uint8_t g_ram_246c[]; /* FatFS ptr table (fn_01e2f6cc/f874) */
extern uint8_t g_ram_248c[]; /* delay cb table base (fn_01e31ba0) */
extern uint8_t g_ram_24ac[]; /* half-open list head (fn_01e14834) */
extern uint8_t g_ram_24d0[]; /* mirrored system-clock word (fn_01e00abc) */
extern uint8_t g_ram_24d4[]; /* byte probe (fn_01e00b7e) */
extern uint8_t g_ram_2530[]; /* word store slot (fn_01e015be) */
extern uint8_t g_ram_2534[]; /* pointer-return leaf (fn_01e0383a) */
extern uint8_t g_ram_3344[]; /* byte store (fn_01e00518) */
extern uint8_t g_ram_3348[]; /* deep-sleep hold counter byte (fn_01e32e64) */
extern uint8_t g_ram_334c[]; /* OS system mutex (fn_01e35cc2) */
extern uint8_t g_ram_339c[]; /* app_core async RPC sequence halfword (fn_01e35b68) */
extern uint8_t g_ram_33a0[]; /* OS monotonic 0.5 ms tick watermark (fn_02005640) */
extern uint8_t g_ram_33a4[]; /* OS high_curr_tcb ptr slot (fn_01e32dd8) */
extern uint8_t g_ram_33a8[]; /* OS tickless LP ops handle (fn_01e33aea) */
extern uint8_t g_ram_33ac[]; /* system event dispatcher scratch (fn_01e33df0) */
extern uint8_t g_ram_3504[]; /* cfg_tool.bin + btif override ctx (fn_01e354b2) */
extern uint8_t g_ram_351c[]; /* btif flash base address (fn_01e357b0) */
extern uint8_t g_ram_3520[]; /* btif OS mutex (fn_01e35862/58ae) */
extern uint8_t g_ram_253c[]; /* settime half-fill bank (fn_01e09204) */
extern uint8_t g_ram_29d8[]; /* word load base (fn_01e0e4b4 +248) */
extern uint8_t g_ram_306c[]; /* history-live halfword stamp (fn_01e0e2d0 +546) */
extern uint8_t g_ram_32cc[]; /* byte load (fn_01e0ed6e) */
extern uint8_t g_ram_32e8[]; /* measure soft-timer handle/state cluster */
extern uint8_t g_ram_32f0[]; /* measure active soft-timer callback ptr */
extern uint8_t g_ram_38b0[]; /* global device/product state block */
extern uint8_t g_ram_38ea[]; /* board/OTA halfword key slot (fn_01e01020) */
extern uint8_t g_ram_3ab0[]; /* system/sleep/algo root pointers */
extern uint8_t g_ram_3b04[]; /* RCSP OTA receive arena */
extern uint8_t g_ram_3cb0[]; /* bphr callback registration slot */
extern uint8_t g_ram_3cb8[]; /* VMM heap free-list head node (g_ram_3cb0 + 8) */
extern uint8_t g_ram_3e10[]; /* 32-byte boot context block */
extern uint8_t g_ram_3e30[]; /* ADC calibration/channel scratch */
extern uint8_t g_ram_3654[]; /* history-live slot table stride-36 (fn_01e0cc2a) */
extern uint8_t g_ram_3ea0[]; /* board/power OTA state (fn_01e00d30 +54) */
extern uint8_t g_ram_4100[]; /* OS semaphore (OTA/worker) */
extern uint8_t g_ram_4150[]; /* I2C bus OS mutex */
extern uint8_t g_ram_4240[]; /* BLE ADVT state & mode block */
extern uint8_t g_ram_4400[]; /* measure / LED shared state object */
extern uint8_t g_ram_4548[]; /* crc obj clear fields (fn_01e042be) */
extern uint8_t g_ram_4640[]; /* history-live slot table (fn_01e13e8a) */
extern uint8_t g_ram_464c[]; /* PPG measure-time slot cursor (fn_01e0b0c4) */
extern uint8_t g_ram_46f0[]; /* HRV clear base (fn_01e1dac6 +173) */
extern uint8_t g_ram_4a70[]; /* algo / TBH / callback cluster */
extern uint8_t g_ram_4e3c[]; /* BT RF IQ/DC cal blob (24 B, syscfg ID 93) */
extern uint8_t g_ram_4e54[]; /* BT RF AGC mode flag byte (fn_01e3b2fa) */
extern uint8_t g_ram_4e55[]; /* BT RF 8-rail LDO trim blob (15 B, syscfg ID 93) */
extern uint8_t g_ram_4e64[]; /* BT RF sleep save ptr (1020 B ANA/WL/RF regs) */
extern uint8_t g_ram_4e68[]; /* BT RF sleep save ptr (352 B BLE baseband regs) */
extern uint8_t g_ram_4e70[]; /* active HCI H4 transport ops vtable ptr */
extern uint8_t g_ram_33c4[]; /* sys_timer/usr_timer static node pool (10x32 B) */
extern uint8_t g_ram_3d54[]; /* sys_timer dual list head (16 B) */
/* BTstack 10_text1_tu11.S .data & .bss globals (40_data.S / 60_bss_syms.S) */
extern uint8_t g_ram_0c3c[]; /* BTstack CRC/task data */
extern uint8_t g_ram_10c4[]; /* BTstack task state ptr */
extern uint8_t g_ram_10ce[]; /* BTstack HCI flag */
extern uint8_t g_ram_10f4[]; /* BLE adv/timer handle */
extern uint8_t g_ram_10f6[]; /* BLE bond/VM table state */
extern uint8_t g_ram_16c8[]; /* HCI callback table ptr */
extern uint8_t g_ram_1fc8[]; /* L2CAP outgoing buffer ptr */
extern uint8_t g_ram_1fd0[]; /* L2CAP ACL buffer ptr */
extern uint8_t g_ram_21de[]; /* RFCOMM global state */
extern uint8_t g_ram_21f8[]; /* RFCOMM multiplexer list */
extern uint8_t g_ram_2200[]; /* L2CAP channel list */
extern uint8_t g_ram_220c[]; /* L2CAP run-loop callback ptr */
extern uint8_t g_ram_22a8[]; /* BTstack device/profile table */
extern uint8_t g_ram_2334[]; /* BLE scan/adv buffer */
extern uint8_t g_ram_2354[]; /* HCI command ring state */
extern uint8_t g_ram_2358[]; /* HCI transport state */
extern uint8_t g_ram_2390[]; /* HCI ACL queue head */
extern uint8_t g_ram_23a4[]; /* HCI event handler list */
extern uint8_t g_ram_4e74[]; /* word store (fn_01e3cd22) */
extern uint8_t g_ram_4f28[]; /* algo list registry (fn_01e3fd54) */
extern uint8_t g_ram_536d[]; /* crypto slot table (fn_01e426aa) */
extern uint8_t g_ram_53d0[]; /* active OTA update context ptr (fn_01e42f8a) */
extern uint8_t g_ram_53d4[]; /* selected OTA firmware dir entry (32 B) */
extern uint8_t g_ram_53f4[]; /* OTA candidate flash dir entries (6x80 B) */
extern uint8_t g_ram_4b70[]; /* FatFS geometry & storage state */
extern uint8_t g_ram_4ce0[]; /* crypto slot table & cache (fn_01e42baa) */
extern uint8_t g_ram_5204[]; /* btctrler obj ptr slot (fn_01e3d304) */
extern uint8_t g_ram_520c[]; /* crypto slot store (fn_01e42c7e +8) */
extern uint8_t g_ram_4e6c[]; /* algo byte bump counter (fn_01e3caf6) */
extern uint8_t g_ram_55d4[]; /* LRC calibration enable byte (fn_01e32e64) */
extern uint8_t g_ram_55d8[]; /* clock PLL active mode word (fn_01e44932) */
extern uint8_t g_ram_55dc[]; /* LRC target clock scale byte (fn_01e32e64) */
extern uint8_t g_ram_55e0[]; /* clock PLL init flag byte (fn_01e44932) */
extern uint8_t g_ram_55e4[]; /* cached PLL target freq Hz (fn_01e4484a) */
extern uint8_t g_ram_55e8[]; /* SFC clock divider byte (fn_01e4462e/4804) */
extern uint8_t g_ram_55ec[]; /* SFC timing param byte (fn_01e4462e/4804) */
extern uint8_t g_ram_55f0[]; /* HSB clock divider halfword (fn_01e4462e/4804) */
extern uint8_t g_ram_55f4[]; /* LSB clock divider byte (fn_01e4462e/4804) */
extern uint8_t g_ram_55f8[]; /* PLL post-div sel byte (fn_01e4452c) */
extern uint8_t g_ram_55fc[]; /* PLL div2 sel byte (fn_01e4452c) */
extern uint8_t g_ram_5600[]; /* clock/power flag byte (fn_01e44926) */
extern uint8_t g_ram_5604[]; /* fuel LUT band index byte (fn_01e444b8) */
extern uint8_t g_ram_5608[]; /* computed sysclk Hz word (fn_01e4462e) */
extern uint8_t g_ram_560c[]; /* OS tick timer base clock Hz (fn_01e32d88/33898) */
extern uint8_t g_ram_5610[]; /* cached system clock frequency (Hz) */
extern uint8_t g_ram_5614[]; /* PLL search best delta word (fn_01e44388) */
extern uint8_t g_ram_5618[]; /* PLL search best div0 idx byte */
extern uint8_t g_ram_561c[]; /* PLL search best div1 idx byte */
extern uint8_t g_ram_561e[]; /* PLL search best div2 idx byte */
extern uint8_t g_ram_5620[]; /* PLL 96MHz clock sel byte (fn_01e4452c) */
extern uint8_t g_ram_5624[]; /* bt_init clock boost applied flag byte */
extern uint8_t g_ram_4028[]; /* RAM .data_code SFC/PMU state (50_data_code_tu01) */
extern uint8_t g_ram_5628[]; /* RAM .data_code IRQ/OS state (50_data_code_tu01) */
extern uint8_t g_ram_562c[]; /* OS curr_tcb ptr slot (fn_01e32dd8) */
extern uint8_t g_ram_7020[]; /* LED slot / BSS2 base object */
extern uint8_t g_ram_7350[]; /* history-live cb table (fn_01e137a8) */
extern uint8_t g_ram_8850[]; /* algo half packing base addr (fn_01e3a614) */
extern uint8_t g_ram_eb60[]; /* OTA reboot BT link-state SRAM handoff (0xEB60) */
extern uint8_t g_ram_fb60[]; /* OTA reboot status SRAM handoff (0xFB60) */
/* BLE Link Layer & Crypto 30_text2_tu01.S .data & .bss globals */
extern uint8_t g_ram_154c[]; /* btctrler init/task state */
extern uint8_t g_ram_160c[]; /* LL connection/adv state ptr */
extern uint8_t g_ram_1610[]; /* LL config field 0 */
extern uint8_t g_ram_1614[]; /* LL config field 1 */
extern uint8_t g_ram_1618[]; /* LL config field 2 */
extern uint8_t g_ram_1624[]; /* LL local device address / white-list data */
extern uint8_t g_ram_162a[]; /* LL peer/random address data */
extern uint8_t g_ram_163e[]; /* LL link_layer version/feature data */
extern uint8_t g_ram_1665[]; /* LL event mask / flags */
extern uint8_t g_ram_16cc[]; /* BLE baseband ioctl table/state */
extern uint8_t g_ram_16d0[]; /* BLE baseband ISR state */
extern uint8_t g_ram_16d4[]; /* BLE baseband sleep save/PHY state */
extern uint8_t g_ram_16d8[]; /* BLE crypto AES state */
extern uint8_t g_ram_16e4[]; /* BLE crypto key/buffer state */
extern uint8_t g_ram_4e78[]; /* btctrler RX queue / buffer */
extern uint8_t g_ram_4ea8[]; /* LL HCI event buffer */
extern uint8_t g_ram_4f30[]; /* LL connection scheduler queue */
extern uint8_t g_ram_4f48[]; /* LL OS mutex */
extern uint8_t g_ram_4f98[]; /* LL timer/event pool */
extern uint8_t g_ram_4fb0[]; /* LL link_layer control block */
extern uint8_t g_ram_51b0[]; /* LL adv/scan active ptr */
extern uint8_t g_ram_51b4[]; /* LL adv params block */
extern uint8_t g_ram_51c3[]; /* LL adv data buffer */
extern uint8_t g_ram_51e3[]; /* LL scan rsp data buffer */
extern uint8_t g_ram_5208[]; /* BLE baseband ISR pending flags */
/* Application / OEM 10_text1_tu00.S .data & .bss globals */
extern uint8_t g_ram_0840[]; /* .data OEM config byte 0 */
extern uint8_t g_ram_0841[]; /* .data OEM config byte 1 */
extern uint8_t g_ram_0842[]; /* .data OEM config byte 2 */
extern uint8_t g_ram_0844[]; /* .data OEM config word */
extern uint8_t g_ram_08b0[]; /* .data OEM table/state 08b0 */
extern uint8_t g_ram_08b4[]; /* .data OEM table/state 08b4 */
extern uint8_t g_ram_0a80[]; /* .data OEM algo state 0a80 */
extern uint8_t g_ram_0a84[]; /* .data OEM algo state 0a84 */
extern uint8_t g_ram_0a88[]; /* .data OEM algo state 0a88 */
extern uint8_t g_ram_0ac8[]; /* .data OEM algo state 0ac8 */
extern uint8_t g_ram_0acc[]; /* .data OEM algo state 0acc */
extern uint8_t g_ram_0ad4[]; /* .data OEM IMU/sleep state 0ad4 */
extern uint8_t g_ram_0adc[]; /* .data OEM SpO2 state 0adc */
extern uint8_t g_ram_0ae0[]; /* .data OEM HRM state 0ae0 */
extern uint8_t g_ram_0af4[]; /* .data OEM HRM state 0af4 */
extern uint8_t g_ram_0b38[]; /* .data OEM sensor state 0b38 */
extern uint8_t g_ram_0b4e[]; /* .data OEM sensor state 0b4e */
extern uint8_t g_ram_0b90[]; /* .data OEM sensor state 0b90 */
extern uint8_t g_ram_0bd8[]; /* .data OEM sensor state 0bd8 */
extern uint8_t g_ram_0bf8[]; /* .data OEM SpO2 state 0bf8 */
extern uint8_t g_ram_0bfc[]; /* .data OEM SpO2 state 0bfc */
extern uint8_t g_ram_0c1c[]; /* .data OEM board/power state 0c1c */
extern uint8_t g_ram_0c50[]; /* .data OEM state 0c50 */
extern uint8_t g_ram_2340[]; /* .bss1 OEM state 2340 */
extern uint8_t g_ram_24a0[]; /* .bss1 OEM state 24a0 */
extern uint8_t g_ram_24d6[]; /* .bss1 OEM state 24d6 */
extern uint8_t g_ram_2538[]; /* .bss1 OEM state 2538 */
extern uint8_t g_ram_253a[]; /* .bss1 OEM state 253a */
extern uint8_t g_ram_27c4[]; /* .bss1 OEM state 27c4 */
extern uint8_t g_ram_2800[]; /* .bss1 OEM state 2800 */
extern uint8_t g_ram_29a0[]; /* .bss1 OEM state 29a0 */
extern uint8_t g_ram_29a8[]; /* .bss1 OEM state 29a8 */
extern uint8_t g_ram_29ac[]; /* .bss1 OEM state 29ac */
extern uint8_t g_ram_29b0[]; /* .bss1 OEM state 29b0 */
extern uint8_t g_ram_29e0[]; /* .bss1 OEM state 29e0 */
extern uint8_t g_ram_2b24[]; /* .bss1 OEM state 2b24 */
extern uint8_t g_ram_2ee8[]; /* .bss1 OEM state 2ee8 */
extern uint8_t g_ram_2efc[]; /* .bss1 OEM state 2efc */
extern uint8_t g_ram_2f10[]; /* .bss1 OEM state 2f10 */
extern uint8_t g_ram_2f38[]; /* .bss1 OEM state 2f38 */
extern uint8_t g_ram_2f7c[]; /* .bss1 OEM state 2f7c */
extern uint8_t g_ram_3054[]; /* .bss1 OEM state 3054 */
extern uint8_t g_ram_3068[]; /* .bss1 OEM state 3068 */
extern uint8_t g_ram_3290[]; /* .bss1 OEM state 3290 */
extern uint8_t g_ram_32bc[]; /* .bss1 OEM state 32bc */
extern uint8_t g_ram_32c0[]; /* .bss1 OEM state 32c0 */
extern uint8_t g_ram_32c5[]; /* .bss1 OEM state 32c5 */
extern uint8_t g_ram_32d0[]; /* .bss1 OEM state 32d0 */
extern uint8_t g_ram_32d4[]; /* .bss1 OEM state 32d4 */
extern uint8_t g_ram_32ec[]; /* .bss1 OEM state 32ec */
extern uint8_t g_ram_32f4[]; /* .bss1 OEM state 32f4 */
extern uint8_t g_ram_334a[]; /* .bss1 OEM state 334a */
extern uint8_t g_ram_3570[]; /* .bss1 OEM state 3570 */
extern uint8_t g_ram_3650[]; /* .bss1 OEM state 3650 */
extern uint8_t g_ram_3664[]; /* .bss1 OEM state 3664 */
extern uint8_t g_ram_3894[]; /* .bss1 OEM state 3894 */
extern uint8_t g_ram_3898[]; /* .bss1 OEM state 3898 */
extern uint8_t g_ram_389c[]; /* .bss1 OEM state 389c */
extern uint8_t g_ram_38a0[]; /* .bss1 OEM state 38a0 */
extern uint8_t g_ram_38d9[]; /* .bss1 OEM state 38d9 */
extern uint8_t g_ram_3984[]; /* .bss1 OEM state 3984 */
extern uint8_t g_ram_39c8[]; /* .bss1 OEM state 39c8 */
extern uint8_t g_ram_3a10[]; /* .bss1 OEM state 3a10 */
extern uint8_t g_ram_3a84[]; /* .bss1 OEM state 3a84 */
extern uint8_t g_ram_3c64[]; /* .bss1 OEM state 3c64 */
extern uint8_t g_ram_3c6a[]; /* .bss1 OEM state 3c6a */
extern uint8_t g_ram_3c78[]; /* .bss1 OEM state 3c78 */
extern uint8_t g_ram_3c88[]; /* .bss1 OEM state 3c88 */
extern uint8_t g_ram_3cc8[]; /* .bss1 OEM state 3cc8 */
extern uint8_t g_ram_3d64[]; /* .bss1 OEM state 3d64 */
extern uint8_t g_ram_3d74[]; /* .bss1 OEM state 3d74 */
extern uint8_t g_ram_3df0[]; /* .bss1 OEM state 3df0 */
extern uint8_t g_ram_3ec3[]; /* .bss1 OEM state 3ec3 */
extern uint8_t g_ram_3ef4[]; /* .bss1 OEM state 3ef4 */
extern uint8_t g_ram_3fa8[]; /* .bss1 OEM state 3fa8 */
extern uint8_t g_ram_4024[]; /* .bss1 OEM state 4024 */
extern uint8_t g_ram_4080[]; /* .bss1 OEM state 4080 */
extern uint8_t g_ram_41a0[]; /* .bss1 OEM state 41a0 */
extern uint8_t g_ram_41f4[]; /* .bss1 OEM state 41f4 */
extern uint8_t g_ram_42ac[]; /* .bss1 OEM state 42ac */
extern uint8_t g_ram_42ea[]; /* .bss1 OEM state 42ea */
extern uint8_t g_ram_4380[]; /* .bss1 OEM state 4380 (stock only) */
extern uint8_t g_ram_4480[]; /* .bss1 OEM state 4480 */
extern uint8_t g_ram_4518[]; /* .bss1 OEM state 4518 */
extern uint8_t g_ram_454a[]; /* .bss1 OEM state 454a */
extern uint8_t g_ram_455c[]; /* .bss1 OEM state 455c */
extern uint8_t g_ram_45a0[]; /* .bss1 OEM state 45a0 */
extern uint8_t g_ram_4644[]; /* .bss1 OEM state 4644 */
extern uint8_t g_ram_4890[]; /* .bss1 OEM state 4890 */
extern uint8_t g_ram_48a8[]; /* .bss1 OEM state 48a8 */
extern uint8_t g_ram_7368[]; /* .bss2 OEM state 7368 */
extern uint8_t g_ram_fb68[]; /* fixed SRAM 0xFB68 handoff */

#ifdef __cplusplus
}
#endif

#endif /* TK5_RAM_LAYOUT_H */
