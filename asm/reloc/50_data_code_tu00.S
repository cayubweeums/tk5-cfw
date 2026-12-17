/* Phase 1 relocatable data_code TU 00 */
.section .data_code.tu_00, "ax", @progbits
#ifndef REPLACE_fn_02005640

/* sub_02005640 (jieli_data_code, jieli_sdk) @ 0x02005640 */
.globl fn_02005640
.type fn_02005640, @function
fn_02005640:
    [--sp] = {rets, r7-r4}
    r1 = g_ram_0a74
    r0 = [r1 + 0]
    r2 = 1827056
    r3 = [r2 + 0]
    r2 = [r2 + 4]
    r3 = r3 * 20
    r2 = r3 / r2 (u)
    r4 = r0 & 134217727
    r3 = g_ram_33a0
    r0 = [r3 + 0]
    r6 = 20
    r5 = r2
    r5 += r4 * r6
    r6 = 1
    r7 = 1
    ifs (r5 < r0) goto .L_0200567a
    r7 = 0
.L_0200567a:
    if (r5 < r0) goto .L_02005680
    r6 = 0
.L_02005680:
    r6 &= r7
    r4 = r4 * 20
    if (r6 != 1) goto .L_0200569a
    r5 += 20
    ifs (r5 >= r0) goto .L_02005698
    r2 = [r1 + 0]
    r2 += 1
    [r1 + 0] = r2
    {pc, r7-r4} = [sp++]
.L_02005698:
    r4 += 20
.L_0200569a:
    r0 = r4 + r2
    [r3 + 0] = r0
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_02005640 */
#ifndef REPLACE_fn_020056a0

/* sub_020056a0 (jieli_data_code, jieli_sdk) @ 0x020056a0 */
.globl fn_020056a0
.type fn_020056a0, @function
fn_020056a0:
    [--sp] = rets
    call fn_02005640
    r0 = r0 >> 1
    pc = [sp++]
#endif /* REPLACE_fn_020056a0 */
#ifndef REPLACE_fn_020056a8

/* sub_020056a8 (jieli_data_code, jieli_sdk) @ 0x020056a8 */
.globl fn_020056a8
.type fn_020056a8, @function
fn_020056a8:
    [--sp] = {rets, r5, r4}
    call fn_02005860
    call rom_os_current_task_rom
    r4 = r0
    r5 = ro_01e381b0
    r0 = ro_01e378a8
.L_020056c0:
    r1 = r4
    call rom_strcmp
    if (r0 == 0) goto .L_020056d4
    r0 = [r5 + 12]
    r5 += 12
    if (r0 != 0) goto .L_020056c0
    call fn_02005864
    goto .L_020056da
.L_020056d4:
    call fn_02005864
    r4 = [r5 + 0]
.L_020056da:
    r0 = r4
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_020056a8 */
#ifndef REPLACE_fn_020056de

/* sub_020056de (jieli_data_code, jieli_sdk) @ 0x020056de */
.globl fn_020056de
.type fn_020056de, @function
fn_020056de:
    r0 += 8
    rts
#endif /* REPLACE_fn_020056de */
#ifndef REPLACE_fn_020056e2

/* sub_020056e2 (jieli_data_code, jieli_sdk) @ 0x020056e2 */
.globl fn_020056e2
.type fn_020056e2, @function
fn_020056e2:
    [--sp] = {rets, r7-r4}
    r2 = r1
    r3 = r0
    if (r2 == r3) goto .L_0200576c
    r0 = g_ram_3ab0
    [r0 + 40] = r3
    [r0 + 44] = r2
    r0 = [r3 + 64]
    r1 = [r3 + 0]
    r5 = r0 + 128
    if (r1 >= r5) goto .L_02005708
    call fn_01e32d56
    r1 = [r3 + 0]
.L_02005708:
    r3 = [r2 + 64]
    r0 = [r2 + 0]
    r4 = r3 + 128
    r3 = r1 & 4294967168
    if (r0 >= r4) goto .L_0200571e
    call fn_01e32d56
    r0 = [r2 + 0]
.L_0200571e:
    r1 = [r5 + 0]
    r7 = r3 - r5
    r0 = r0 & 4294967168
    r6 = r0 - r4
    if (r1 == 1515870810) goto .L_02005732
    call fn_01e32d56
.L_02005732:
    r1 = r7 - r6
    ifs (r1 < 1) goto .L_02005746
    r0 = r5 + r6
    call rom_vfree_v2
    r0 = r4
    r1 = r5
    r2 = r6
    goto .L_0200575a
.L_02005746:
    ifs (r1 > -1) goto .L_02005754
    r0 = r4 + r7
    r1 = 0 - r1
    call rom_vmalloc_v2
.L_02005754:
    r0 = r4
    r1 = r5
    r2 = r7
.L_0200575a:
    call rom_vcopy_
    if (r6 < 5) goto .L_0200576c
    r0 = 90
    b[r4 + 3] = r0
    b[r4 + 2] = r0
    b[r4 + 1] = r0
    b[r4 + 0] = r0
.L_0200576c:
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_020056e2 */
#ifndef REPLACE_fn_0200576e

/* sub_0200576e (jieli_data_code, jieli_sdk) @ 0x0200576e */
.globl fn_0200576e
.type fn_0200576e, @function
fn_0200576e:
    r0 = g_ram_33a4
    r0 = [r0 + 0]
    r1 = g_ram_562c
    r2 = [r1 + 0]
    r1 = [r0 + 0]
    r0 = [r2 + 0]
    goto fn_020056e2
#endif /* REPLACE_fn_0200576e */
#ifndef REPLACE_fn_02005784

/* sub_02005784 (jieli_data_code, jieli_sdk) @ 0x02005784 */
.globl fn_02005784
.type fn_02005784, @function
fn_02005784:
    r0 = [r0 + 64]
    rts
#endif /* REPLACE_fn_02005784 */
#ifndef REPLACE_fn_02005788

/* sub_02005788 (jieli_data_code, jieli_sdk) @ 0x02005788 */
.globl fn_02005788
.type fn_02005788, @function
fn_02005788:
    r0 = [r0 + 4]
    rts
#endif /* REPLACE_fn_02005788 */
#ifndef REPLACE_fn_0200578c

/* sub_0200578c (jieli_data_code, jieli_sdk) @ 0x0200578c */
.globl fn_0200578c
.type fn_0200578c, @function
fn_0200578c:
    cli
    [--sp] = {r1, r0}
    [--sp] = {psr}
    r0 = 1827328
    r1 = [r0 + 0]
    r1 &= 4294967287
    [r0 + 0] = r1
    {psr} = [sp++]
    {r1, r0} = [sp++]
    sp = usp
    [--sp] = {r15-r0}
    [--sp] = {psr, rets, reti}
    r1 = g_ram_562c
    r1 = [r1 + 0]
    r1 = [r1 + 0]
    r0 = sp
    [r1 + 0] = r0
    sp = ssp
    call fn_0200576e
    call rom_OS_ClrPending
    r0 = g_ram_33a4
    r0 = [r0 + 0]
    r0 = [r0 + 0]
    r0 = [r0 + 0]
    sp = r0
    {psr, rets, reti} = [sp++]
    {r15-r0} = [sp++]
    usp = sp
    sp = ssp
    [--sp] = {r0}
    [--sp] = {psr}
    r0 = 1827328
    [r0 + 0] |= 8
    {psr} = [sp++]
    {r0} = [sp++]
    sti
    rti
#endif /* REPLACE_fn_0200578c */
#ifndef REPLACE_fn_020057fa

/* sub_020057fa (jieli_data_code, jieli_sdk) @ 0x020057fa */
.globl fn_020057fa
.type fn_020057fa, @function
fn_020057fa:
    rts
#endif /* REPLACE_fn_020057fa */
#ifndef REPLACE_fn_020057fc

/* sub_020057fc (jieli_data_code, jieli_sdk) @ 0x020057fc */
.globl fn_020057fc
.type fn_020057fc, @function
fn_020057fc:
    cli
    r0 = g_ram_562c
    r0 = [r0 + 0]
    r0 = [r0 + 0]
    call fn_01e32da8
    call fn_01e33922
    r0 = g_ram_562c
    r0 = [r0 + 0]
    r0 = [r0 + 0]
    r0 = [r0 + 0]
    sp = r0
    {psr, rets, reti} = [sp++]
    {r15-r0} = [sp++]
    sti
    rti
#endif /* REPLACE_fn_020057fc */
#ifndef REPLACE_fn_0200582a

/* sub_0200582a (jieli_data_code, jieli_sdk) @ 0x0200582a */
.globl fn_0200582a
.type fn_0200582a, @function
fn_0200582a:
    [--sp] = {psr}
    [--sp] = {r1, r0}
    r0 = g_ram_0a74
    r1 = [r0 + 0]
    r1 += 1
    [r0 + 0] = r1
    {r1, r0} = [sp++]
    {psr} = [sp++]
    goto rom_vTickISR
#endif /* REPLACE_fn_0200582a */
    .byte 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    .byte 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
