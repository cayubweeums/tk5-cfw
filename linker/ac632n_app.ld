/* AC632N (BD19) TK5 relocatable application linker script for ld -m elf32q32s.
 *
 * Linked together with linker/rom_symbols.ld:
 *   ld -m elf32q32s -T linker/rom_symbols.ld -T linker/ac632n_app.ld ...
 *
 * Layout proven from Phase 0 census (census/app_regions.json, census/ram_map.json):
 *   Flash XIP:   0x01E00120 .. 0x01E47C00 (293,600 B max before 16B-aligned cfg_tool.bin + EXT_RESERVED + p11_code.bin + 8B trailer @ 0x4AFF8)
 *   SRAM 64 KiB: 0x00000000 .. 0x00000840  ROM-pinned low vectors + uboot boot_info (NOLOAD)
 *                0x00000840 .. 0x000017A0  .data (initialized app globals, copied by _start)
 *                0x000017A0 .. 0x00001FC0  .boot_stack (sp = ssp = 0x1FB0)
 *                0x00001FC0 .. 0x00005640  .bss1 (zeroed by _start: 0x1FC0..0x5630)
 *                0x00005640 .. 0x00007020  .data_code + footer (exec VMA 0x02005640, copied by _start)
 *                0x00007020 .. 0x0000BB00  .bss2 (zeroed by _start)
 *                0x0000BB00 .. 0x0000FC00  dynamic pmalloc / vmm / FreeRTOS heap & BT pool
 *                0x0000FC00 .. 0x00010000  ROM-pinned runtime SRAM (NOLOAD)
 */

ENTRY(_start)

MEMORY
{
    FLASH        (rx)  : ORIGIN = 0x01E00120, LENGTH = 293600
    RAM_ROM_LOW  (rw)  : ORIGIN = 0x00000000, LENGTH = 0x0840
    RAM_DATA     (rw)  : ORIGIN = 0x00000840, LENGTH = 0x0F60
    RAM_STACK    (rw)  : ORIGIN = 0x000017A0, LENGTH = 0x0820
    RAM_BSS1     (rw)  : ORIGIN = 0x00001FC0, LENGTH = 0x3680
    RAM_DCODE    (rwx) : ORIGIN = 0x02005640, LENGTH = 0x19E0
    RAM_BSS2     (rw)  : ORIGIN = 0x00007020, LENGTH = 0x4AE0
    RAM_HEAP     (rw)  : ORIGIN = 0x0000BB00, LENGTH = 0x4100
    RAM_ROM_HIGH (rw)  : ORIGIN = 0x0000FC00, LENGTH = 0x0400
}

/* Guarded undefined weak symbols observed in stock app.bin */
PROVIDE(__weak_undef_0 = 0x00000000);
PROVIDE(__weak_undef_call_02000000 = 0x02000000);

/* Boot stack pointer loaded by _start */
PROVIDE(__boot_sp = 0x00001FB0);

/* Fixed stack/heap RAM address anchors (formerly in 60_bss_syms.S) */
PROVIDE(g_ram_17a0 = 0x000017A0);
PROVIDE(g_ram_1fb0 = 0x00001FB0);
PROVIDE(g_ram_c080 = 0x0000C080);
PROVIDE(g_ram_c350 = 0x0000C350);
PROVIDE(g_ram_c351 = 0x0000C351);
PROVIDE(g_ram_c4e0 = 0x0000C4E0);
PROVIDE(g_ram_d388 = 0x0000D388);
PROVIDE(g_ram_dfff = 0x0000DFFF);
PROVIDE(g_ram_ea60 = 0x0000EA60);
PROVIDE(g_ram_eb60 = 0x0000EB60);
PROVIDE(g_ram_effe = 0x0000EFFE);
PROVIDE(g_ram_f06e = 0x0000F06E);
PROVIDE(g_ram_f7ff = 0x0000F7FF);
PROVIDE(g_ram_f883 = 0x0000F883);
PROVIDE(g_ram_f884 = 0x0000F884);
PROVIDE(g_ram_fa8b = 0x0000FA8B);
PROVIDE(g_ram_faaf = 0x0000FAAF);
PROVIDE(g_ram_fb60 = 0x0000FB60);
PROVIDE(g_ram_fb68 = 0x0000FB68);

SECTIONS
{
    /* Reserved silicon/uboot low SRAM (0x0000..0x0840) — never allocate app symbols here */
    .rom_low_reserved (NOLOAD) :
    {
        __rom_low_start = .;
        . = ORIGIN(RAM_ROM_LOW) + LENGTH(RAM_ROM_LOW);
        __rom_low_end = .;
    } > RAM_ROM_LOW

    /* Application entry + OTA reboot trampoline at fixed entry VMA 0x01E00120 */
    .text.startup 0x01E00120 :
    {
        __app_flash_start = .;
        KEEP(*(.text.startup))
        KEEP(*(.text.startup.*))
        /* Optional relocation test sled (0 B in stock builds, >0 B in shifted-VA test) */
        KEEP(*(.text.pad_shift))
    } > FLASH

    /* Primary XIP code region (.text1 + compiled C .text) */
    .text1 :
    {
        __text1_start = .;
        *(SORT_BY_NAME(.text1.tu_*))
        *(.text1)
        *(.text1.*)
        *(.text)
        *(.text.*)
        __text1_end = .;
        . = ALIGN(4);
    } > FLASH

    /* Read-only tables, initcalls, strings, GATT/DSP tables */
    .rodata :
    {
        __rodata_start = .;
        KEEP(*(.rodata.vfs_sdfile_ops))
        KEEP(*(SORT_BY_NAME(.rodata.vfs_sdfile_ops.*)))
        KEEP(*(.rodata.initcall_tables))
        KEEP(*(SORT_BY_NAME(.rodata.initcall_tables.*)))
        KEEP(*(.rodata.device_and_event_tables))
        KEEP(*(SORT_BY_NAME(.rodata.device_and_event_tables.*)))
        KEEP(*(.rodata.lp_target_table))
        KEEP(*(SORT_BY_NAME(.rodata.lp_target_table.*)))
        *(.rodata.const_nibbles)
        *(SORT_BY_NAME(.rodata.const_nibbles.*))
        *(.rodata.string_pool)
        *(SORT_BY_NAME(.rodata.string_pool.*))
        *(.rodata.dsp_gatt_and_sdk_tables)
        *(SORT_BY_NAME(.rodata.dsp_gatt_and_sdk_tables.*))
        *(.rodata.emb_tables)
        *(SORT_BY_NAME(.rodata.emb_tables.*))
        *(.rodata)
        *(.rodata.*)
        . = ALIGN(4);
        __rodata_end = .;
    } > FLASH

    /* Secondary XIP code region (BT controller, crypto, OTA, clock/power) */
    .text2 :
    {
        __text2_start = .;
        *(SORT_BY_NAME(.text2.tu_*))
        *(.text2)
        *(.text2.*)
        __text2_end = .;
        . = ALIGN(4);
    } > FLASH

    /* Track flash load address cursor after .text2 */
    __data_lma_start = ALIGN(LOADADDR(.text2) + SIZEOF(.text2), 4);

    /* Initialized RAM globals (.data: VMA 0x0840, LMA in FLASH) */
    .data ORIGIN(RAM_DATA) : AT(__data_lma_start)
    {
        __data_vma_start = .;
        *(.data.stock)
        *(SORT_BY_NAME(.data.stock.*))
        *(.data)
        *(.data.*)
        . = ALIGN(4);
        __data_vma_end = .;
    } > RAM_DATA
    __data_size = __data_vma_end - __data_vma_start;

    /* Boot stack reservation (0x17A0..0x1FC0) */
    .boot_stack (NOLOAD) :
    {
        __boot_stack_start = .;
        . = ORIGIN(RAM_STACK) + LENGTH(RAM_STACK);
        __boot_stack_end = .;
    } > RAM_STACK

    /* Zero-initialized RAM region 1 (0x1FC0..0x5640; _start zeroes 0x3670 B) */
    .bss1 (NOLOAD) :
    {
        __bss1_start = .;
        *(.bss1.stock)
        *(SORT_BY_NAME(.bss1.stock.*))
        *(.bss1)
        *(.bss1.*)
        __bss1_end = .;
    } > RAM_BSS1
    __bss1_zero_size = 0x3670;

    /* RAM-resident fast/SFC/IRQ code + 20-byte D2AC footer (exec VMA 0x02005640) */
    __data_code_lma_start = __data_lma_start + SIZEOF(.data);
    .data_code ORIGIN(RAM_DCODE) : AT(__data_code_lma_start)
    {
        __data_code_vma_start = .;
        *(SORT_BY_NAME(.data_code.tu_*))
        *(.data_code)
        *(.data_code.*)
        KEEP(*(.data_code_footer))
        . = ALIGN(4);
        __data_code_vma_end = .;
    } > RAM_DCODE
    __data_code_ram_start = __data_code_vma_start - 0x02000000;
    __data_code_copy_size = __data_code_vma_end - __data_code_vma_start;
    __app_flash_end = __data_code_lma_start + SIZEOF(.data_code);
    __app_flash_size = __app_flash_end - __app_flash_start;

    /* Zero-initialized RAM region 2 (0x7020..0xBB00) + new compiled C .bss */
    .bss2 (NOLOAD) :
    {
        __bss2_start = .;
        *(.bss2.stock)
        *(SORT_BY_NAME(.bss2.stock.*))
        *(.bss2)
        *(.bss2.*)
        *(.bss)
        *(.bss.*)
        *(COMMON)
        . = ALIGN(4);
        __bss2_end = .;
    } > RAM_BSS2
    __bss2_zero_size = 0x4AE0;

    /* Reserved silicon mask-ROM runtime SRAM (0xFC00..0x10000) */
    .rom_high_reserved (NOLOAD) :
    {
        __rom_high_start = .;
        . = ORIGIN(RAM_ROM_HIGH) + LENGTH(RAM_ROM_HIGH);
        __rom_high_end = .;
    } > RAM_ROM_HIGH

    /DISCARD/ :
    {
        *(.comment)
        *(.note.*)
        *(.eh_frame)
    }
}

/* Hard safety assertions — fail build immediately on any layout collision */
ASSERT(_start == 0x01E00120, "Entry _start must remain at 0x01E00120")
ASSERT(__app_flash_size <= 293600, "app.bin overflows 0x4AFF8 flash partition (collides with cfg_tool.bin/EXT_RESERVED/p11_code.bin)")
ASSERT(__data_vma_start == 0x00000840, ".data must start after ROM/uboot 0x0840 boundary")
ASSERT(__data_vma_end <= 0x000017A0, ".data overflows into boot stack (0x17A0)")
ASSERT(__bss1_end <= 0x00005640, ".bss1 overflows into .data_code RAM (0x5640)")
ASSERT((__data_code_vma_end - 0x02000000) <= 0x00007020, ".data_code overflows into .bss2 (0x7020)")
ASSERT(__bss2_end <= 0x0000BB00, ".bss2 overflows into dynamic heap/BT pool (0xBB00)")
