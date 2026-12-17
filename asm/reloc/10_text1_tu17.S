/* Phase 1 relocatable text1 TU 17 */
.section .text1.tu_17, "ax", @progbits
#ifndef REPLACE_fn_01e35cc2

/* sub_01e35cc2 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e35cc2 */
.globl fn_01e35cc2
.type fn_01e35cc2, @function
fn_01e35cc2:
    [--sp] = {rets, r5, r4}
    r4 = ro_01e35e30
    r5 = ro_01e35e28
    if (r5 >= r4) goto .L_01e35cde
.L_01e35cd4:
    r0 = [r5 ++= 4]
    call r0
    if (r5 < r4) goto .L_01e35cd4
.L_01e35cde:
    r4 = ro_01e35e44
    r5 = ro_01e35e40
    if (r5 >= r4) goto .L_01e35cf8
.L_01e35cee:
    r0 = [r5 ++= 4]
    call r0
    if (r5 < r4) goto .L_01e35cee
.L_01e35cf8:
    call fn_01e13f40
    r4 = ro_01e35e28
    r5 = ro_01e35e24
    if (r5 >= r4) goto .L_01e35d16
.L_01e35d0c:
    r0 = [r5 ++= 4]
    call r0
    if (r5 < r4) goto .L_01e35d0c
.L_01e35d16:
    r4 = ro_01e35e60
    r5 = ro_01e35e60
    if (r5 >= r4) goto .L_01e35d30
.L_01e35d26:
    r0 = [r5 ++= 4]
    call r0
    if (r5 < r4) goto .L_01e35d26
.L_01e35d30:
    r4 = ro_01e35e40
    r5 = ro_01e35e30
    if (r5 >= r4) goto .L_01e35d4a
.L_01e35d40:
    r0 = [r5 ++= 4]
    call r0
    if (r5 < r4) goto .L_01e35d40
.L_01e35d4a:
    r0 = g_ram_0a40
    [r0 + 0] = r0
    [r0 + 4] = r0
    r0 = g_ram_334c
    call rom_os_mutex_create
    r0 = g_ram_1148
    r1 = g_ram_1108
    if (r1 >= r0) goto .L_01e35d80
    r1 += 16
.L_01e35d70:
    [r1 + 0] = r1
    r2 = r1 + 16
    r3 = r1 + 32
    [r1 + 4] = r1
    r1 = r3
    if (r2 < r0) goto .L_01e35d70
.L_01e35d80:
    call fn_01e33faa
    {rets, r5, r4} = [sp++]
    goto fn_01e14340
#endif /* REPLACE_fn_01e35cc2 */
#ifndef REPLACE_fn_01e35d8a

/* sub_01e35d8a (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e35d8a */
.globl fn_01e35d8a
.type fn_01e35d8a, @function
fn_01e35d8a:
    sp += -128
    call fn_01e35cc2
    r4 = ro_01e37836
.L_01e35d94:
    r1 = sp + 0
    r2 = 32
    r0 = r4
    call rom_os_taskq_pend
    if (r0 != 13) goto .L_01e35d94
    r0 = sp + 0
    call fn_01e35c20
    goto .L_01e35d94
#endif /* REPLACE_fn_01e35d8a */
    .byte 0x00, 0x00
