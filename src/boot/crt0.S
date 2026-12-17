/* Phase 1 relocatable .text.startup (_start + _ota_reboot_trampoline) */
.section .text.startup, "ax", @progbits

/* _start (crt0, sdk_startup) @ 0x01e00120 */
.globl _start
.type _start, @function
_start:
    sp = __boot_sp
    ssp = __boot_sp
    call fn_01e35c70
    r0 = 0
    r1 = __bss1_start
    r2 = __bss1_zero_size
    r2 = r2 >> 2
    goto .L_01e00146
.L_01e00142:
    [r1 ++= 4] = r0
.L_01e00146:
    r2 = r2 - 1
    ifs (r2 >= 0) goto .L_01e00142
    r0 = 0
    r1 = __bss2_start
    r2 = __bss2_zero_size
    r2 = r2 >> 2
    goto .L_01e00164
.L_01e00160:
    [r1 ++= 4] = r0
.L_01e00164:
    r2 = r2 - 1
    ifs (r2 >= 0) goto .L_01e00160
    r0 = __data_vma_start
    r1 = __data_lma_start
    r2 = __data_size
    r2 = r2 >> 2
    goto .L_01e0018a
.L_01e00182:
    r3 = [r1 ++= 4]
    [r0 ++= 4] = r3
.L_01e0018a:
    r2 = r2 - 1
    ifs (r2 >= 0) goto .L_01e00182
    r0 = __data_code_ram_start
    r1 = __data_code_lma_start
    r2 = __data_code_copy_size
    r2 = r2 >> 2
    goto .L_01e001b0
.L_01e001a8:
    r3 = [r1 ++= 4]
    [r0 ++= 4] = r3
.L_01e001b0:
    r2 = r2 - 1
    ifs (r2 >= 0) goto .L_01e001a8
    r2 = icfg
    r2 = r2 & 4294966527
    icfg = r2
    call fn_01e03744
    call fn_01e32dd8
    goto fn_01e35c9a

/* _ota_reboot_trampoline (crt0, sdk_startup) @ 0x01e001d0 */
.globl _ota_reboot_trampoline
.type _ota_reboot_trampoline, @function
_ota_reboot_trampoline:
    r0 = 0
    r1 = 2080
    r2 = 2048
    r2 = r2 >> 2
    goto .L_01e001e2
.L_01e001de:
    [r1 ++= 4] = r0
.L_01e001e2:
    r2 = r2 - 1
    ifs (r2 >= 0) goto .L_01e001de
    r0 = 0
    r1 = 5056
    r2 = 264
    r2 = r2 >> 2
    goto .L_01e001fc
.L_01e001f8:
    [r1 ++= 4] = r0
.L_01e001fc:
    r2 = r2 - 1
    ifs (r2 >= 0) goto .L_01e001f8
    r1 = 24000000
    r0 = 64516
    [r0 + 0] = r1
    ssp = g_ram_0c20
    sp = ssp
    usp = g_ram_1020
    r0 = 0
    r1 = 0
    r2 = 0
    r3 = 0
    r4 = 0
    r5 = 0
    r6 = 0
    r7 = 0
    r8 = 0
    r9 = 0
    r10 = 0
    r11 = 0
    r12 = 0
    r13 = 0
    r14 = 0
    r15 = 0
    psr = r0
    rete = r0
    retx = r0
    rets = r0
    reti = r0
    reti = rom_main_entry
    rti
