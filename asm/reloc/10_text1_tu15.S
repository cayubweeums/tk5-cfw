/* Phase 1 relocatable text1 TU 15 */
.section .text1.tu_15, "ax", @progbits
#ifndef REPLACE_fn_01e34224

/* sub_01e34224 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e34224 */
.globl fn_01e34224
.type fn_01e34224, @function
fn_01e34224:
    [--sp] = {rets, r7-r4}
    sp += -8
    r6 = r2
    r4 = r1
    r5 = r0
    r7 = ro_01e381b6
    r0 = ro_01e378a8
.L_01e3423a:
    r1 = r6
    call rom_strcmp
    if (r0 == 0) goto .L_01e3424c
    r0 = [r7 + 6]
    r7 += 12
    if (r0 != 0) goto .L_01e3423a
    goto .L_01e34262
.L_01e3424c:
    r3 = h[r7 + 0] (u)
    r2 = b[r7 + -2] (u)
    r0 = h[r7 + 2] (u)
    [sp+4] = r6
    [sp] = r0
    r0 = r5
    r1 = r4
    call fn_01e32b60
    if (r0 == 0) goto .L_01e34266
.L_01e34262:
    call fn_0200587e
.L_01e34266:
    sp += 8
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e34224 */
#ifndef REPLACE_fn_01e3426a

/* sub_01e3426a (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e3426a */
.globl fn_01e3426a
.type fn_01e3426a, @function
fn_01e3426a:
    goto rom_os_task_del
#endif /* REPLACE_fn_01e3426a */
#ifndef REPLACE_fn_01e3426e

/* sub_01e3426e (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e3426e */
.globl fn_01e3426e
.type fn_01e3426e, @function
fn_01e3426e:
    r0 = 0
    rts
#endif /* REPLACE_fn_01e3426e */
#ifndef REPLACE_fn_01e34272

/* sub_01e34272 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e34272 */
.globl fn_01e34272
.type fn_01e34272, @function
fn_01e34272:
    [--sp] = rets
    sp += -4
    r0 = 0
    [sp] = r0
    r1 = sp + 0
    r0 = 103
    call fn_01e01f10
    r0 = [sp]
    sp += 4
    pc = [sp++]
#endif /* REPLACE_fn_01e34272 */
#ifndef REPLACE_fn_01e34288

/* sub_01e34288 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e34288 */
.globl fn_01e34288
.type fn_01e34288, @function
fn_01e34288:
    [--sp] = {rets, r13-r4}
    r10 = r1
    r13 = r0
    call fn_02005860
    r6 = g_ram_0a6c
    r7 = [r6 + 0]
    if (r7 == r6) goto .L_01e342c2
.L_01e3429e:
    r0 = b[r7 + 92] (u)
    r4 = r7 + -64
    if (r0 == 0) goto .L_01e342bc
    r5 = [r4 + 4]
    r0 = r5
    call rom_strlen
    r2 = r0
    r0 = r5
    r1 = r13
    call rom_memcmp
    if (r0 == 0) goto fn_01e342cc
.L_01e342bc:
    r7 = [r4 + 64]
    if (r7 != r6) goto .L_01e3429e
.L_01e342c2:
    call fn_02005864
    r12 = 0
.globl L_code_01e342c8
L_code_01e342c8:
    r0 = r12
    {pc, r13-r4} = [sp++]
#endif /* REPLACE_fn_01e34288 */
#ifndef REPLACE_fn_01e342cc

/* sub_01e342cc (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e342cc */
.globl fn_01e342cc
.type fn_01e342cc, @function
fn_01e342cc:
    call fn_02005864
    r11 = r4 + 76
    r1 = 0
    r12 = 0
    r0 = r11
    call rom_os_mutex_pend
    r1 = b[r7 + 92] (u)
    if (r1 == 0) goto .L_01e3436e
    if (r0 != 0) goto L_code_01e342c8
    r0 = [r4 + 4]
    call rom_strlen
    r0 += r13
    r0 += 1
    r5 = r4 + 24
.L_01e342f2:
    r2 = b[r5 + 18] (u)
    r8 = r5 + 18
    r1 = 0
.L_01e342f8:
    r3 = b[r0+r1] (u)
    if (r2 != r3) goto .L_01e3430a
    r2 = r5 + r1
    r2 = b[r2 + 19] (u)
    r1 += 1
    if (r2 != 0) goto .L_01e342f8
    goto .L_01e34310
.L_01e3430a:
    r5 = [r5 + 0]
    if (r5 != 0) goto .L_01e342f2
    goto .L_01e3436e
.L_01e34310:
    if (r5 == 0) goto .L_01e3436e
    call fn_02005860
    r0 = 16
    call fn_01e32b3a
    r9 = r0
    [r0 + 0] = r4
    call fn_02005864
    if (r9 == 0) goto .L_01e3436e
    [r9 + 8] = r5
    r0 = r4 + 12
    [r9 + 4] = r0
    r0 = [r4 + 8]
    r5 = [r0 + 24]
    if (r5 == 0) goto .L_01e3435c
    r0 = [r4 + 4]
    call rom_strlen
    r6 = r13 + r0
    r0 = r8
    call rom_strlen
    r0 += r6
    r1 = r0 + 1
    r0 = r9
    r2 = r10
    call r5
    if (r0 == 0) goto .L_01e3435c
    r0 = r9
    call fn_01e32b90
    goto .L_01e3436e
.L_01e3435c:
    call fn_02005860
    csync
    r0 = [r4 + 72]
    r0 += 1
    [r4 + 72] = r0
    call fn_02005864
    r12 = r9
.L_01e3436e:
    r0 = r11
    call rom_os_mutex_post
    goto L_code_01e342c8
#endif /* REPLACE_fn_01e342cc */
#ifndef REPLACE_fn_01e34376

/* tk5_userlog_call_343ac (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e34376 */
.globl fn_01e34376
.type fn_01e34376, @function
fn_01e34376:
.globl tk5_userlog_call_343ac
.set tk5_userlog_call_343ac, fn_01e34376
    [--sp] = {rets, r5, r4}
    r4 = r0
    r0 = [r4 + 0]
    r5 = r1
    r0 += 76
    r1 = 0
    call rom_os_mutex_pend
    r1 = [r4 + 0]
    r2 = b[r1 + 156] (u)
    if (r2 == 0) goto .L_01e343a2
    if (r0 != 0) goto .L_01e343aa
    r0 = 0
    b[r5 + 0] = r0
    r0 = [r1 + 8]
    r2 = [r0 + 104]
    if (r2 == 0) goto .L_01e343a2
    r0 = r4
    r1 = r5
    call r2
    r1 = [r4 + 0]
.L_01e343a2:
    r0 = r1 + 76
    call rom_os_mutex_post
.L_01e343aa:
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e34376 */
#ifndef REPLACE_fn_01e343ac

/* tk5_userlog_call_023ae (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e343ac */
.globl fn_01e343ac
.type fn_01e343ac, @function
fn_01e343ac:
    r1 = g_ram_3cb0
    r2 = [r1 + 264]
    r1 = [r1 + 260]
    r0 = r0 - r2
    r0 += r1
    rts
#endif /* REPLACE_fn_01e343ac */
#ifndef REPLACE_fn_01e343c0

/* tk5_userlog_fatfs_write_344d4 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e343c0 */
.globl fn_01e343c0
.type fn_01e343c0, @function
fn_01e343c0:
.globl tk5_userlog_fatfs_write_344d4
.set tk5_userlog_fatfs_write_344d4, fn_01e343c0
    [--sp] = {rets, r7-r4}
    r5 = r0
    r0 = [r5 + 0]
    r6 = r2
    r7 = r1
    r0 += 76
    r1 = 0
    r4 = 0
    call rom_os_mutex_pend
    r1 = [r5 + 0]
    r2 = b[r1 + 156] (u)
    if (r2 == 0) goto .L_01e343f2
    if (r0 != 0) goto .L_01e343fa
    r0 = [r1 + 8]
    r3 = [r0 + 28]
    if (r3 == 0) goto .L_01e343f2
    r0 = r5
    r1 = r7
    r2 = r6
    call r3
    r1 = [r5 + 0]
    r4 = r0
    nop
.L_01e343f2:
    r0 = r1 + 76
    call rom_os_mutex_post
.L_01e343fa:
    r0 = r4
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e343c0 */
#ifndef REPLACE_fn_01e343fe

/* tk5_userlog_fatfs_read_343c0 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e343fe */
.globl fn_01e343fe
.type fn_01e343fe, @function
fn_01e343fe:
.globl tk5_userlog_fatfs_read_343c0
.set tk5_userlog_fatfs_read_343c0, fn_01e343fe
    [--sp] = {rets, r7-r4}
    r4 = r0
    r0 = [r4 + 0]
    r5 = r2
    r6 = r1
    r0 += 76
    r1 = 0
    call rom_os_mutex_pend
    r1 = [r4 + 0]
    r2 = b[r1 + 156] (u)
    if (r2 == 0) goto .L_01e34430
    r7 = -19
    if (r0 != 0) goto .L_01e34446
    r0 = [r1 + 8]
    r3 = [r0 + 40]
    if (r3 == 0) goto .L_01e3443c
    r0 = r4
    r1 = r6
    r2 = r5
    call r3
    r1 = [r4 + 0]
    r7 = r0
    goto .L_01e3443e
.L_01e34430:
    r0 = r1 + 76
    call rom_os_mutex_post
    r7 = -19
    goto .L_01e34446
.L_01e3443c:
    r7 = 0
.L_01e3443e:
    r0 = r1 + 76
    call rom_os_mutex_post
.L_01e34446:
    r0 = r7
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e343fe */
#ifndef REPLACE_fn_01e3444a

/* sub_01e3444a (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e3444a */
.globl fn_01e3444a
.type fn_01e3444a, @function
fn_01e3444a:
    [--sp] = {rets, r7-r4}
    r4 = r0
    r0 = [r4 + 0]
    r0 += 76
    r1 = 0
    call rom_os_mutex_pend
    r1 = [r4 + 0]
    r2 = b[r1 + 156] (u)
    r5 = r0
    if (r2 != 0) goto .L_01e3446e
    r0 = r1 + 76
    call rom_os_mutex_post
    r1 = [r4 + 0]
    r5 = -22
.L_01e3446e:
    r0 = [r1 + 8]
    r2 = [r0 + 72]
    if (r2 == 0) goto .L_01e3447a
    r0 = r4
    call r2
    r1 = [r4 + 0]
.L_01e3447a:
    r0 = [r1 + 12]
    if (r0 == 0) goto .L_01e34482
    call fn_01e34e34
.L_01e34482:
    if (r5 != 0) goto .L_01e3448c
    r0 = [r4 + 0]
    r0 += 76
    call rom_os_mutex_post
.L_01e3448c:
    r6 = [r4 + 0]
    call fn_02005860
    csync
    r0 = [r6 + 72]
    r7 = r0 + -1
    [r6 + 72] = r7
    call fn_02005864
    if (r7 != 0) goto .L_01e344ca
    call fn_02005860
    r0 = [r6 + 64]
    r1 = [r6 + 68]
    [r0 + 4] = r1
    [r1 + 0] = r0
    r0 = r6 + 64
    [r6 + 64] = r0
    [r6 + 68] = r0
    call fn_02005864
    r0 = [r6 + 8]
    r1 = [r0 + 8]
    if (r1 == 0) goto .L_01e344c4
    r0 = r6
    call r1
.L_01e344c4:
    r0 = r6
    call fn_01e32b90
.L_01e344ca:
    r0 = r4
    call fn_01e32b90
    r0 = r5
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e3444a */
#ifndef REPLACE_fn_01e344d4

/* tk5_userlog_call_0418c (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e344d4 */
.globl fn_01e344d4
.type fn_01e344d4, @function
fn_01e344d4:
.globl tk5_userlog_call_0418c
.set tk5_userlog_call_0418c, fn_01e344d4
    [--sp] = {rets, r7-r4}
    r5 = r0
    r0 = [r5 + 0]
    r6 = r2
    r7 = r1
    r0 += 76
    r1 = 0
    r4 = 0
    call rom_os_mutex_pend
    r1 = [r5 + 0]
    r2 = b[r1 + 156] (u)
    if (r2 == 0) goto .L_01e34506
    if (r0 != 0) goto .L_01e3450e
    r0 = [r1 + 8]
    r3 = [r0 + 36]
    if (r3 == 0) goto .L_01e34506
    r0 = r5
    r1 = r7
    r2 = r6
    call r3
    r1 = [r5 + 0]
    r4 = r0
    nop
.L_01e34506:
    r0 = r1 + 76
    call rom_os_mutex_post
.L_01e3450e:
    r0 = r4
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e344d4 */
#ifndef REPLACE_fn_01e34512

/* sub_01e34512 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e34512 */
.globl fn_01e34512
.type fn_01e34512, @function
fn_01e34512:
    [--sp] = {rets, r4}
    r4 = r0
    r0 = [r4 + 0]
    r0 += 76
    r1 = 0
    call rom_os_mutex_pend
    r1 = [r4 + 0]
    r2 = b[r1 + 156] (u)
    if (r2 == 0) goto .L_01e34536
    if (r0 != 0) goto .L_01e3453e
    r0 = [r1 + 8]
    r2 = [r0 + 52]
    if (r2 == 0) goto .L_01e34536
    r0 = r4
    call r2
    r1 = [r4 + 0]
.L_01e34536:
    r0 = r1 + 76
    call rom_os_mutex_post
.L_01e3453e:
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e34512 */
#ifndef REPLACE_fn_01e34540

/* sub_01e34540 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e34540 */
.globl fn_01e34540
.type fn_01e34540, @function
fn_01e34540:
    r0 = 131072
    rts
#endif /* REPLACE_fn_01e34540 */
#ifndef REPLACE_fn_01e34546

/* sub_01e34546 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e34546 */
.globl fn_01e34546
.type fn_01e34546, @function
fn_01e34546:
    [--sp] = {rets, r5, r4}
    sp += -36
    r4 = r1
    r1 = r0
    r5 = 0
    b[sp+35] = r5
    r0 = sp + 19
    r2 = 16
    call rom_memcpy
    b[sp+18] = r5
    r0 = sp + 2
    r2 = 16
    r1 = r4
    call rom_memcpy
.L_01e3456a:
    r0 = sp + 19
    r0 = b[r0+r5] (u)
    r1 = r0 + -97
    r1 = r1.b0 (u)
    if (r1 > 25) goto .L_01e34582
    r0 += -32
    r1 = sp + 19
    b[r1+r5] = r0
.L_01e34582:
    r5 += 1
    if (r5 != 16) goto .L_01e3456a
    r0 = 0
.L_01e3458a:
    r1 = sp + 2
    r1 = b[r1+r0] (u)
    r2 = r1 + -97
    r2 = r2.b0 (u)
    if (r2 > 25) goto .L_01e345a2
    r1 += -32
    r2 = sp + 2
    b[r2+r0] = r1
.L_01e345a2:
    r0 += 1
    if (r0 != 16) goto .L_01e3458a
    r0 = 0
    r1 = 240
    r2 = sp + 19
    r3 = sp + 2
.L_01e345b0:
    r4 = b[r2 ++= 1] (u)
    if ((r0 & 255) == 0) goto .L_01e345c6
    r5 = 0
    if (r4 == 46) goto .L_01e345c2
    r5 = r0
.L_01e345c2:
    r0 = r5
    goto .L_01e345d8
.L_01e345c6:
    r5 = b[r3 + 0] (u)
    if (r4 != r5) goto .L_01e345d2
    r0 = 0
    if (r4 != 0) goto .L_01e345d8
    goto .L_01e345e4
.L_01e345d2:
    r0 = 1
    if (r5 != 42) goto fn_01e345e8
.L_01e345d8:
    r1 += 1
    r3 += 1
    if ((r1 & 255) != 0) goto .L_01e345b0
    r0 = 0
.globl L_code_01e345e4
L_code_01e345e4:
.L_01e345e4:
    sp += 36
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e34546 */
#ifndef REPLACE_fn_01e345e8

/* sub_01e345e8 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e345e8 */
.globl fn_01e345e8
.type fn_01e345e8, @function
fn_01e345e8:
    r0 = 0
    if (r5 == 63) goto L_code_01e345e4
    r0 = -1
    goto L_code_01e345e4
#endif /* REPLACE_fn_01e345e8 */
#ifndef REPLACE_fn_01e345f2

/* sub_01e345f2 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e345f2 */
.globl fn_01e345f2
.type fn_01e345f2, @function
fn_01e345f2:
    [--sp] = {rets, r9-r4}
    sp += -32
    r1 = g_ram_3cb0
    r5 = [r1 + 264]
    r6 = r0
    r8 = 0
    if (r5 == 0) goto .L_01e34646
    r0 = sp + 0
    r7 = r0 + 16
    r4 = ro_01e37805
    r9 = ro_01e37813
.L_01e34616:
    r0 = sp + 0
    r2 = 32
    r1 = r5
    call rom_memcpy
    r0 = r7
    r1 = r4
    call fn_01e34546
    if (r0 == 0) goto .L_01e34630
    r0 = r7
    r1 = r9
    call fn_01e34546
    if (r0 != 0) goto .L_01e34644
.L_01e34630:
    r0 = r6
    r1 = r7
    call fn_01e34546
    if (r0 == 0) goto .L_01e34644
    r0 = [sp+8]
    r1 = h[sp+14] (u)
    r5 += r0
    if (r1 == 0) goto .L_01e34616
    goto .L_01e34646
.L_01e34644:
    r8 = r5
.L_01e34646:
    r0 = r8
    sp += 32
    {pc, r9-r4} = [sp++]
#endif /* REPLACE_fn_01e345f2 */
#ifndef REPLACE_fn_01e3464c

/* sub_01e3464c (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e3464c */
.globl fn_01e3464c
.type fn_01e3464c, @function
fn_01e3464c:
    [--sp] = {rets, r11-r4}
    r10 = r3
    r6 = r2
    r8 = r1
    r9 = 0
    r11 = 0
    if (r0 == 0) goto .L_01e34664
    r1 = [sp+36]
    call fn_01e34e44
    r11 = r0
    if (r0 == 0) goto .L_01e346c8
.L_01e34664:
    r0 = 160
    call fn_01e32b44
    r5 = r0
    if (r5 == 0) goto .L_01e346ee
    [r5 + 12] = r11
    r4 = 1
    b[r5 + 156] = r4
    call fn_02005860
    csync
    [r5 + 72] = r4
    call fn_02005864
    r0 = r5 + 76
    call rom_os_mutex_create
    r7 = ro_01e35e20
    r4 = __rodata_start
    if (r4 >= r7) goto .L_01e346b6
.L_01e3469c:
    r0 = [r4 + 0]
    r1 = r6
    call rom_strcmp
    if (r0 != 0) goto .L_01e346b0
    r2 = [r4 + 4]
    r0 = r5
    r1 = r10
    call r2
    if (r0 == 0) goto .L_01e346ca
.L_01e346b0:
    r4 += 116
    if (r4 < r7) goto .L_01e3469c
.L_01e346b6:
    if (r11 == 0) goto .L_01e346c0
    r0 = r11
    call fn_01e34e9c
.L_01e346c0:
    r0 = r5
    call fn_01e32b90
    goto .L_01e346ee
.L_01e346c8:
    goto .L_01e346ee
.L_01e346ca:
    [r5 + 8] = r4
    [r5 + 4] = r8
    call fn_02005860
    r0 = g_ram_0a6c
    r1 = [r0 + 4]
    r2 = r5 + 64
    [r0 + 4] = r2
    [r5 + 64] = r0
    [r5 + 68] = r1
    [r1 + 0] = r2
    call fn_02005864
    r9 = r5
.L_01e346ee:
    r0 = r9
    {pc, r11-r4} = [sp++]
#endif /* REPLACE_fn_01e3464c */
#ifndef REPLACE_fn_01e346f2

/* sub_01e346f2 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e346f2 */
.globl fn_01e346f2
.type fn_01e346f2, @function
fn_01e346f2:
    [--sp] = {rets, r7-r4}
    sp += -40
    r7 = g_ram_3cb0
    r5 = r7 + 260
    r0 = r5 + 8
    r1 = 0
    r2 = 20
    call rom_memset
    .byte 0xc4, 0xff, 0x00, 0x08, 0x00, 0x00 /* exact-enc: r4 = 2048 */
    r0 = [r4 + 16]
    r1 = [r4 + 20]
    [r5 + 0] = r0
    [r5 + 4] = r1
    r0 = ro_01e37805
    call fn_01e345f2
    [r5 + 8] = r0
    r0 = ro_01e37813
    call fn_01e345f2
    [r5 + 12] = r0
    r0 = ro_01e37820
    call fn_01e345f2
    [r5 + 16] = r0
    r0 = [r5 + 8]
    r1 = h[r0 + 46] (u)
    if (r1 != 0) goto .L_01e34758
    r0 += 32
    r6 = r0 + 46
    r5 = ro_01e37824
.L_01e34748:
    r1 = r6 + -30
    r0 = r5
    call fn_01e34546
    if (r0 == 0) goto fn_01e34766
    r0 = h[r6 ++= 32] (u)
    if (r0 == 0) goto .L_01e34748
.L_01e34758:
    call fn_0200587e
    r4 = -252
.globl L_code_01e34760
L_code_01e34760:
    r0 = r4
    sp += 40
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e346f2 */
#ifndef REPLACE_fn_01e34766

/* sub_01e34766 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e34766 */
.globl fn_01e34766
.type fn_01e34766, @function
fn_01e34766:
    r0 = [r6 + -42]
    [r4 + 4] = r0
    r0 = [r6 + -38]
    [r4 + 12] = r0
    r0 = 0
    r5 = 0
    call fn_01e1304a
    r0 = 1074025985
    r1 = r4
    call fn_01e01f10
    [sp+4] = r5
    r1 = sp + 4
    r0 = 103
    call fn_01e01f10
    r0 = [r7 + 268]
    r1 = sp + 8
    r6 = r1 | 2
.L_01e3479a:
    r5 = r0
    r0 = sp + 8
    r2 = 32
    r1 = r5
    call rom_memcpy
    r1 = 30
    r0 = r6
    call fn_01e01e62
    r1 = h[sp+8] (u)
    if (r0 != r1) goto .L_01e347ee
    r1 = [sp+16]
    r2 = h[sp+22] (u)
    r0 = r1 + r5
    if (r2 == 0) goto .L_01e3479a
    r0 = r7 + 148
    r2 = [r0 + 112]
    r6 = b[r4 + 0] (u)
    r4 = [r0 + 116]
    r3 = 256
    if (r6 == 1) goto .L_01e347d6
    r3 = 4096
.L_01e347d6:
    r6 = 0 - r3
    r4 = r5 - r4
    r2 += r4
    r1 += r2
    r1 += r3
    r1 += 31
    r1 &= r6
    r1 += -16
    r2 = 16
    call fn_01e01e14
.L_01e347ee:
    r4 = 0
    r1 = ro_01e37827
    r2 = ro_01e3782b
    r0 = 0
    r3 = 0
    [sp] = r4
    call fn_01e3464c
    goto L_code_01e34760
#endif /* REPLACE_fn_01e34766 */
#ifndef REPLACE_fn_01e34806

/* sub_01e34806 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e34806 */
.globl fn_01e34806
.type fn_01e34806, @function
fn_01e34806:
    [--sp] = {rets, r8-r4}
    r8 = g_ram_3cb0
    r5 = [r8 + 272]
    r4 = r0
    r0 = 40
    call fn_01e32b44
    r6 = r0
    r7 = r4 + 24
    if (r6 == 0) goto .L_01e34822
    [r7 + 0] = r6
.L_01e34822:
    if (r5 == 0) goto .L_01e34856
    r0 = 40
    call fn_01e32b44
    r5 = r0
    if (r5 == 0) goto .L_01e34830
    [r6 + 0] = r5
.L_01e34830:
    r0 = [r8 + 272]
    [r6 + 4] = r0
    r6 += 18
    r1 = ro_01e37813
    r2 = 16
    r0 = r6
    call rom_memcpy
    r0 = r6
    call rom_strlen
    r1 = 0
    b[r6+r0] = r1
    r0 = 3
    goto .L_01e3485a
.L_01e34856:
    r0 = 2
    r5 = r6
.L_01e3485a:
    b[r4 + 157] = r0
    r0 = [r8 + 268]
    [r7 + 4] = r0
    r0 = 97
    b[r7 + 18] = r0
    r0 = 112
    b[r7 + 19] = r0
    b[r7 + 20] = r0
    r1 = 0
    b[r7 + 21] = r1
    r0 = [r8 + 276]
    [r5 + 4] = r0
    r0 = 114
    b[r5 + 18] = r0
    r0 = 101
    b[r5 + 19] = r0
    r0 = 115
    b[r5 + 20] = r0
    r0 = 0
    b[r5 + 21] = r1
    {pc, r8-r4} = [sp++]
#endif /* REPLACE_fn_01e34806 */
#ifndef REPLACE_fn_01e3488a

/* sub_01e3488a (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e3488a */
.globl fn_01e3488a
.type fn_01e3488a, @function
fn_01e3488a:
    [--sp] = {rets, r7-r4}
    r2 = b[r0 + 0] (u)
    r4 = r0 + 1
    r5 = r1
    if (r2 == 47) goto .L_01e34898
    r4 = r0
.L_01e34898:
    r1 = 47
    r0 = r4
    call rom_strchr
    if (r0 == 0) goto .L_01e348a6
    r6 = r0 - r4
    goto .L_01e348ae
.L_01e348a6:
    r0 = r4
    call rom_strlen
    r6 = r0
.L_01e348ae:
    r7 = r6
    ifs (r6 < 15) goto .L_01e348b6
    r7 = 15
.L_01e348b6:
    r0 = r5
    r1 = r4
    r2 = r7
    call rom_memcpy
    r0 = 0
    b[r5+r7] = r0
    if (r7 == 0) goto .L_01e348e8
    r0 = ~r6
    ifs (r0 > -16) goto .L_01e348d0
    r0 = -16
.L_01e348d0:
    r0 += 1
.L_01e348d2:
    r1 = b[r5 + 0] (u)
    r2 = r1 + -97
    r2 = r2.b0 (u)
    if (r2 > 25) goto .L_01e348e2
    r1 += -32
    b[r5 + 0] = r1
.L_01e348e2:
    r0 += 1
    r5 += 1
    if (r0 != 0) goto .L_01e348d2
.L_01e348e8:
    r1 = r4 + r6
    r2 = b[r1 + 0] (u)
    r0 = r1 + 1
    if (r2 == 47) goto .L_01e348f4
    r0 = r1
.L_01e348f4:
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e3488a */
#ifndef REPLACE_fn_01e348f6

/* sub_01e348f6 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e348f6 */
.globl fn_01e348f6
.type fn_01e348f6, @function
fn_01e348f6:
    [--sp] = {rets, r10-r4}
    sp += -32
    r4 = r2
    r5 = r1
    r9 = r0
    r1 = ro_01e37805
    r0 = r4
    call fn_01e34546
    r6 = g_ram_3cb0
    if (r0 == 0) goto .L_01e34936
    r1 = ro_01e37813
    r0 = r4
    call fn_01e34546
    if (r0 == 0) goto .L_01e3493c
    r1 = ro_01e37820
    r0 = r4
    call fn_01e34546
    r1 = r0
    r0 = -255
    if (r1 != 0) goto .L_01e349ae
    r0 = r6 + 276
    goto .L_01e34940
.L_01e34936:
    r0 = r6 + 268
    goto .L_01e34940
.L_01e3493c:
    r0 = r6 + 272
.L_01e34940:
    r1 = [r9 + 8]
    if (r1 == 0) goto .L_01e34956
    r0 = [r6 + 260]
    r2 = [r6 + 264]
    r0 = r1 - r0
    r6 = r0 + r2
    r10 = 1
    goto .L_01e3495a
.L_01e34956:
    r6 = [r0 + 0]
    r10 = 0
.L_01e3495a:
    r8 = r9 + 4
    r0 = sp + 0
    r7 = r0 + 16
    r4 = r0 | 2
.L_01e34966:
    r0 = sp + 0
    r2 = 32
    r1 = r6
    call rom_memcpy
    r1 = 30
    r0 = r4
    call fn_01e01e62
    r1 = h[sp] (u)
    if (r0 != r1) goto .L_01e34992
    r0 = r7
    r1 = r5
    call fn_01e34546
    if (r0 == 0) goto .L_01e34998
    r1 = h[sp+14] (u)
    r6 += 32
    if (r1 == 0) goto .L_01e34966
    goto .L_01e349ae
.L_01e34992:
    r0 = -251
    goto .L_01e349ae
.L_01e34998:
    r1 = sp + 0
    r2 = 32
    r0 = r8
    call rom_memcpy
    if (r10 != 0) goto .L_01e349a8
    r6 = [sp+4]
.L_01e349a8:
    [r9 + 8] = r6
    r0 = 0
.L_01e349ae:
    sp += 32
    {pc, r10-r4} = [sp++]
#endif /* REPLACE_fn_01e348f6 */
#ifndef REPLACE_fn_01e349b2

/* sub_01e349b2 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e349b2 */
.globl fn_01e349b2
.type fn_01e349b2, @function
fn_01e349b2:
    [--sp] = {rets, r9-r4}
    sp += -32
    r5 = r2
    r8 = r1
    r6 = r0
    r0 = sp + 0
    r7 = r0 + 16
    r4 = r0 | 2
    r9 = 32
.L_01e349c6:
    r0 = sp + 0
    r2 = 32
    r1 = r6
    call rom_memcpy
    r1 = 30
    r0 = r4
    call fn_01e01e62
    r1 = h[sp] (u)
    if (r0 != r1) goto .L_01e349f2
    r0 = r7
    r1 = r5
    call fn_01e34546
    if (r0 == 0) goto .L_01e34a00
    r0 = h[sp+14] (u)
    if (r0 != 0) goto .L_01e34a12
    r6 += 32
    goto .L_01e349c6
.L_01e349f2:
    r9 += -1
    r6 += 32
    ifs (r9 > 0) goto .L_01e349c6
    r4 = -254
    goto .L_01e34a14
.L_01e34a00:
    r4 = 0
    if (r8 == 0) goto .L_01e34a14
    r1 = sp + 0
    r2 = 32
    r0 = r8
    call rom_memcpy
    goto .L_01e34a14
.L_01e34a12:
    r4 = 1
.L_01e34a14:
    r0 = r4
    sp += 32
    {pc, r9-r4} = [sp++]
#endif /* REPLACE_fn_01e349b2 */
#ifndef REPLACE_fn_01e34a1a

/* sub_01e34a1a (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e34a1a */
.globl fn_01e34a1a
.type fn_01e34a1a, @function
fn_01e34a1a:
    [--sp] = {rets, r5, r4}
    r5 = r1
    r3 = [r5 + 8]
    r4 = r0
    r1 = r4 + 4
    r0 = r3 + 32
    call fn_01e349b2
    if (r0 != 0) goto .L_01e34a4e
    r2 = b[r4 + 16] (u)
    r1 = [r4 + 8]
    if ((r2 & 16) != 0) goto .L_01e34a38
    r2 = r5 + 8
    goto .L_01e34a48
.L_01e34a38:
    r2 = g_ram_3cb0
    r3 = [r2 + 260]
    r1 = r1 - r3
    r2 = r2 + 264
.L_01e34a48:
    r2 = [r2 + 0]
    r1 += r2
    [r4 + 8] = r1
.L_01e34a4e:
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e34a1a */
#ifndef REPLACE_fn_01e34a50

/* sub_01e34a50 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e34a50 */
.globl fn_01e34a50
.type fn_01e34a50, @function
fn_01e34a50:
    [--sp] = {rets, r4}
    r4 = r0
    r0 = r1 + 32
    r1 = r4 + 4
    call fn_01e349b2
    if (r0 != 0) goto .L_01e34a66
    r0 = b[r4 + 16] (u)
    r0 = uextra(r0, p:1, l:1)
    r0 += -1
.L_01e34a66:
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e34a50 */
#ifndef REPLACE_fn_01e34a68

/* sub_01e34a68 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e34a68 */
.globl fn_01e34a68
.type fn_01e34a68, @function
fn_01e34a68:
    [--sp] = {rets, r8-r4}
    sp += -32
    r6 = r1
    r8 = r0
    r0 = g_ram_3cb0
    r5 = [r0 + 276]
    r0 = sp + 0
    r7 = r0 + 16
    r4 = r0 | 2
.L_01e34a82:
    r0 = sp + 0
    r2 = 32
    r1 = r5
    call rom_memcpy
    r1 = 30
    r0 = r4
    call fn_01e01e62
    r1 = h[sp] (u)
    if (r0 != r1) goto .L_01e34ab4
    r0 = r7
    r1 = r6
    call fn_01e34546
    if (r0 == 0) goto .L_01e34aba
    r0 = [sp+8]
    r1 = h[sp+14] (u)
    r5 += r0
    if (r1 == 0) goto .L_01e34a82
    r0 = -255
    goto .L_01e34aca
.L_01e34ab4:
    r0 = -251
    goto .L_01e34aca
.L_01e34aba:
    r1 = sp + 0
    r2 = 32
    r0 = r8
    call rom_memcpy
    [r8 + 4] = r5
    r0 = 0
.L_01e34aca:
    sp += 32
    {pc, r8-r4} = [sp++]
#endif /* REPLACE_fn_01e34a68 */
#ifndef REPLACE_fn_01e34ace

/* sub_01e34ace (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e34ace */
.globl fn_01e34ace
.type fn_01e34ace, @function
fn_01e34ace:
    [--sp] = {rets, r10-r4}
    sp += -128
    r6 = r1
    r9 = r0
    if (r6 == 0) goto .L_01e34b8e
    r0 = 36
    call fn_01e32b3a
    r5 = r0
    if (r5 == 0) goto .L_01e34c7e
    r1 = 0
    r2 = 36
    call rom_memset
    r0 = [r9 + 8]
    r7 = r0 + 18
    r1 = ro_01e37832
    r0 = r7
    call rom_strcmp
    r10 = g_ram_3cb0
    if (r0 == 0) goto .L_01e34b94
    r1 = ro_01e37820
    r0 = r7
    call rom_strcmp
    if (r0 == 0) goto .L_01e34c02
    r8 = ro_01e37813
    r0 = r7
    r1 = r8
    call rom_strcmp
    r7 = 0
    if (r0 != 0) goto .L_01e34c72
    r7 = sp + 39
    r1 = 0
    r2 = 17
    r0 = r7
    call rom_memset
    r4 = [r10 + 272]
    r0 = sp + 92
    r0 += 4
    r2 = 32
    r1 = r4
    call rom_memcpy
    [sp+100] = r4
    r0 = r6
    r1 = r7
    call fn_01e3488a
    r6 = r0
    r0 = b[r6 + 0] (u)
    if (r0 == 0) goto .L_01e34c66
    r4 = sp + 92
    r1 = 0
    r2 = 36
    r0 = r4
    call rom_memset
    r1 = sp + 39
    r0 = r4
    r2 = r8
    call fn_01e348f6
    r7 = r0
    if (r7 != 0) goto .L_01e34c70
    r1 = sp + 39
    r0 = r6
    call fn_01e3488a
    r6 = r0
    r0 = b[r6 + 0] (u)
    if (r0 == 0) goto .L_01e34c9a
    r0 = sp + 92
    r1 = sp + 39
    r2 = r8
    call fn_01e348f6
    r7 = r0
    if (r7 != 0) goto .L_01e34c70
    r4 = sp + 39
    r0 = r6
    r1 = r4
    call fn_01e3488a
    r1 = sp + 92
    r0 = r5
    r2 = r4
    goto .L_01e34c6c
.L_01e34b8e:
    r7 = -254
    goto .L_01e34c80
.L_01e34b94:
    r7 = sp + 39
    r1 = 0
    r2 = 17
    r0 = r7
    call rom_memset
    r1 = [r10 + 268]
    r0 = sp + 0
    r0 += 4
    r2 = 32
    call rom_memcpy
    r0 = [r10 + 264]
    [sp+8] = r0
    r0 = r6
    r1 = r7
    call fn_01e3488a
    r6 = r0
    r0 = b[r6 + 0] (u)
    if (r0 == 0) goto .L_01e34c46
    r7 = sp + 0
    r1 = 0
    r2 = 36
    r0 = r7
    call rom_memset
    r1 = sp + 39
    r8 = ro_01e37805
    r0 = r7
    r2 = r8
    call fn_01e348f6
    r7 = r0
    if (r7 != 0) goto .L_01e34c70
    r1 = sp + 39
    r0 = r6
    call fn_01e3488a
    r6 = r0
    r0 = b[r6 + 0] (u)
    if (r0 == 0) goto .L_01e34c86
    r0 = sp + 0
    r1 = sp + 39
    r2 = r8
    call fn_01e348f6
    r7 = r0
    if (r7 != 0) goto .L_01e34c70
    r7 = sp + 39
    r0 = r6
    r1 = r7
    call fn_01e3488a
    r1 = sp + 0
    goto .L_01e34c40
.L_01e34c02:
    r7 = sp + 39
    r1 = 0
    r2 = 17
    r0 = r7
    call rom_memset
    r0 = r6
    r1 = r7
    call fn_01e3488a
    r6 = r0
    r0 = b[r6 + 0] (u)
    if (r0 == 0) goto .L_01e34c4a
    r0 = sp + 56
    r0 += 4
    r1 = sp + 39
    call fn_01e34a68
    r7 = r0
    if (r7 != 0) goto .L_01e34c70
    r0 = b[sp+72] (u)
    r0 = r0 & 15
    r7 = -255
    if (r0 != 3) goto .L_01e34c70
    r7 = sp + 39
    r0 = r6
    r1 = r7
    call fn_01e3488a
    r1 = sp + 56
.L_01e34c40:
    r0 = r5
    r2 = r7
    goto .L_01e34c6c
.L_01e34c46:
    r1 = sp + 0
    goto .L_01e34c68
.L_01e34c4a:
    r0 = r5 + 4
    r1 = sp + 39
    call fn_01e34a68
    r1 = [r5 + 8]
    r7 = r0
    if (r7 != 0) goto .L_01e34c60
    r1 += 32
    [r5 + 8] = r1
    r0 = [r5 + 12]
    r0 += -32
    [r5 + 12] = r0
.L_01e34c60:
    [r10 + 72] = r1
    goto .L_01e34c70
.L_01e34c66:
    r1 = sp + 92
.L_01e34c68:
    r2 = sp + 39
    r0 = r5
.L_01e34c6c:
    call fn_01e34a1a
.L_01e34c6e:
    r7 = r0
.L_01e34c70:
    if (r7 == 0) goto .L_01e34c7a
.L_01e34c72:
    r0 = r5
    call fn_01e32b90
    goto .L_01e34c80
.L_01e34c7a:
    [r9 + 12] = r5
.L_01e34c7e:
    r7 = 0
.L_01e34c80:
    r0 = r7
    sp += 128
    {pc, r10-r4} = [sp++]
.L_01e34c86:
    r0 = [sp+8]
    r1 = [r10 + 260]
    r2 = [r10 + 264]
    r0 += -32
    r0 = r0 - r1
    r1 = r0 + r2
    [sp+8] = r1
    goto .L_01e34cac
.L_01e34c9a:
    r0 = [sp+100]
    r1 = [r10 + 260]
    r2 = [r10 + 264]
    r0 += -32
    r0 = r0 - r1
    r1 = r0 + r2
    [sp+100] = r1
.L_01e34cac:
    r2 = sp + 39
    r0 = r5
    call fn_01e34a50
    goto .L_01e34c6e
#endif /* REPLACE_fn_01e34ace */
#ifndef REPLACE_fn_01e34cb4

/* sub_01e34cb4 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e34cb4 */
.globl fn_01e34cb4
.type fn_01e34cb4, @function
fn_01e34cb4:
    [--sp] = {rets, r7-r4}
    r4 = r2
    r2 = r0
    r0 = 0
    if (r2 == 0) goto .L_01e34ce2
    r5 = [r2 + 12]
    if (r5 == 0) goto .L_01e34ce2
    r6 = [r5 + 0]
    r0 = [r5 + 8]
    r7 = [r5 + 12]
    r2 = r0 + r6
    r0 = r1
    r1 = r2
    r2 = r4
    call rom_memcpy
    r0 = r7 - r6
    if (r0 < r4) goto .L_01e34cdc
    r0 = r4
.L_01e34cdc:
    r1 = [r5 + 0]
    r1 += r0
    [r5 + 0] = r1
.L_01e34ce2:
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e34cb4 */
#ifndef REPLACE_fn_01e34ce4

/* sub_01e34ce4 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e34ce4 */
.globl fn_01e34ce4
.type fn_01e34ce4, @function
fn_01e34ce4:
    [--sp] = {rets, r8-r4}
    r3 = r0
    r0 = 0
    if (r3 == 0) goto .L_01e34d40
    r5 = [r3 + 12]
    if (r5 == 0) goto .L_01e34d40
    r3 = [r5 + 0]
    r0 = [r5 + 12]
    r4 = r0 - r3
    if (r4 < r2) goto .L_01e34cfc
    r4 = r2
.L_01e34cfc:
    r6 = [r5 + 8]
    r2 = g_ram_3cb0
    r8 = [r2 + 264]
    r2 = [r2 + 260]
    r3 += r6
    if (r4 == 0) goto .L_01e34d26
    r6 = 0
.L_01e34d12:
    r7 = b[r1+r6] (u)
    r0 = b[r3+r6] (u)
    r0 &= r7
    if (r0 != r7) goto fn_01e34d42
    r6 += 1
    if (r6 < r4) goto .L_01e34d12
.L_01e34d26:
    r0 = r3 - r8
    r2 += r0
    r0 = r1
    r1 = r4
    call fn_01e020d0
    if (r0 != r4) goto .L_01e34d40
    r0 = [r5 + 0]
    r0 += r4
    [r5 + 0] = r0
    r0 = r4
.L_01e34d40:
    {pc, r8-r4} = [sp++]
#endif /* REPLACE_fn_01e34ce4 */
#ifndef REPLACE_fn_01e34d42

/* sub_01e34d42 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e34d42 */
.globl fn_01e34d42
.type fn_01e34d42, @function
fn_01e34d42:
    r0 = -250
    {pc, r8-r4} = [sp++]
#endif /* REPLACE_fn_01e34d42 */
#ifndef REPLACE_fn_01e34d48

/* sub_01e34d48 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e34d48 */
.globl fn_01e34d48
.type fn_01e34d48, @function
fn_01e34d48:
    if (r0 == 0) goto .L_01e34d66
    r0 = [r0 + 12]
    if (r0 == 0) goto .L_01e34d66
    if (r2 == 2) goto .L_01e34d5a
    if (r2 == 1) goto .L_01e34d60
    if (r2 == 0) goto .L_01e34d64
    goto .L_01e34d66
.L_01e34d5a:
    r2 = [r0 + 12]
    r1 = r2 - r1
    goto .L_01e34d64
.L_01e34d60:
    r2 = [r0 + 0]
    r1 += r2
.L_01e34d64:
    [r0 + 0] = r1
.L_01e34d66:
    r0 = 0
    rts
#endif /* REPLACE_fn_01e34d48 */
#ifndef REPLACE_fn_01e34d6a

/* sub_01e34d6a (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e34d6a */
.globl fn_01e34d6a
.type fn_01e34d6a, @function
fn_01e34d6a:
    r1 = r0
    r0 = 0
    if (r1 == 0) goto .L_01e34d76
    r1 = [r1 + 12]
    if (r1 == 0) goto .L_01e34d76
    r0 = [r1 + 12]
.L_01e34d76:
    rts
#endif /* REPLACE_fn_01e34d6a */
#ifndef REPLACE_fn_01e34d78

/* sub_01e34d78 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e34d78 */
.globl fn_01e34d78
.type fn_01e34d78, @function
fn_01e34d78:
    r1 = r0
    r0 = 0
    if (r1 == 0) goto .L_01e34d84
    r1 = [r1 + 12]
    if (r1 == 0) goto .L_01e34d84
    r0 = [r1 + 0]
.L_01e34d84:
    rts
#endif /* REPLACE_fn_01e34d78 */
#ifndef REPLACE_fn_01e34d86

/* sub_01e34d86 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e34d86 */
.globl fn_01e34d86
.type fn_01e34d86, @function
fn_01e34d86:
    [--sp] = {rets, r4}
    r4 = r2
    r2 = r0
    r0 = 0
    if (r2 == 0) goto .L_01e34da8
    r2 = [r2 + 12]
    if (r2 == 0) goto .L_01e34da8
    ifs (r4 < 16) goto .L_01e34d9a
    r4 = 16
.L_01e34d9a:
    r2 += 20
    r0 = r1
    r1 = r2
    r2 = r4
    call rom_memcpy
    r0 = r4
.L_01e34da8:
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e34d86 */
#ifndef REPLACE_fn_01e34daa

/* sub_01e34daa (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e34daa */
.globl fn_01e34daa
.type fn_01e34daa, @function
fn_01e34daa:
    [--sp] = rets
    if (r0 == 0) goto .L_01e34db6
    r0 = [r0 + 12]
    if (r0 == 0) goto .L_01e34db6
    call fn_01e32b90
.L_01e34db6:
    r0 = 0
    pc = [sp++]
#endif /* REPLACE_fn_01e34daa */
#ifndef REPLACE_fn_01e34dba

/* sub_01e34dba (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e34dba */
.globl fn_01e34dba
.type fn_01e34dba, @function
fn_01e34dba:
    [--sp] = {rets, r8-r4}
    r0 = [r0 + 12]
    r8 = 0
    if (r0 == 0) goto .L_01e34e0e
    r1 = g_ram_4b70
    r1 = b[r1 + 365] (u)
    r7 = 4096
    if ((r1 & 4) == 0) goto .L_01e34dd8
    r7 = 256
.L_01e34dd8:
    r2 = g_ram_3cb0
    r3 = [r2 + 264]
    r4 = [r0 + 8]
    r2 = [r2 + 260]
    r0 = [r0 + 12]
    r3 = r4 - r3
    r5 = r3 + r2
    r4 = r0 + r5
    if (r4 <= r5) goto .L_01e34e0c
    r0 = uextra(r1, p:2, l:1)
    r6 = r0 | 2
.L_01e34dfc:
    r0 = r6
    r1 = r5
    call fn_01e023bc
    if (r0 == 0) goto .L_01e34e0e
    r5 += r7
    if (r5 < r4) goto .L_01e34dfc
.L_01e34e0c:
    r8 = 1
.L_01e34e0e:
    r0 = r8
    {pc, r8-r4} = [sp++]
#endif /* REPLACE_fn_01e34dba */
#ifndef REPLACE_fn_01e34e12

/* sub_01e34e12 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e34e12 */
.globl fn_01e34e12
.type fn_01e34e12, @function
fn_01e34e12:
    if (r0 == 0) goto .L_01e34e30
    r0 = [r0 + 12]
    if (r0 == 0) goto .L_01e34e30
    r2 = b[r0 + 16] (u)
    r2 = r2 & 15
    if (r2 != 3) goto .L_01e34e28
    r2 = b[r1 + 0] (u)
    r2 |= 4
    b[r1 + 0] = r2
.L_01e34e28:
    r2 = [r0 + 12]
    [r1 + 4] = r2
    r0 = [r0 + 8]
    [r1 + 8] = r0
.L_01e34e30:
    r0 = 0
    rts
#endif /* REPLACE_fn_01e34e12 */
#ifndef REPLACE_fn_01e34e34

/* sub_01e34e34 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e34e34 */
.globl fn_01e34e34
.type fn_01e34e34, @function
fn_01e34e34:
    [--sp] = rets
    r1 = [r0 + 8]
    r3 = [r1 + 24]
    if (r3 == 0) goto .L_01e34e42
    r1 = 16
    r2 = 0
    call r3
.L_01e34e42:
    pc = [sp++]
#endif /* REPLACE_fn_01e34e34 */
