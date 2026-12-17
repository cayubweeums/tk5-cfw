/* Phase 1 relocatable text1 TU 14 */
.section .text1.tu_14, "ax", @progbits
#ifndef REPLACE_fn_01e33c9e

/* sub_01e33c9e (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e33c9e */
.globl fn_01e33c9e
.type fn_01e33c9e, @function
fn_01e33c9e:
    [--sp] = rets
    r0 = 292
    call fn_01e32b3a
    r1 = g_ram_0a48
    [r1 + 16] = r0
    if (r0 == 0) goto fn_01e33cc2
    r1 = r0 + 36
    r2 = 256
    call fn_01e33b00
    r0 = 0
    pc = [sp++]
#endif /* REPLACE_fn_01e33c9e */
#ifndef REPLACE_fn_01e33cc2

/* sub_01e33cc2 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e33cc2 */
.globl fn_01e33cc2
.type fn_01e33cc2, @function
fn_01e33cc2:
    r0 = -12
    pc = [sp++]
#endif /* REPLACE_fn_01e33cc2 */
#ifndef REPLACE_fn_01e33cc6

/* tk5_fatfs_pkt16_tail_33cc6 (jieli_sdk_ble, jieli_sdk) @ 0x01e33cc6 */
.globl fn_01e33cc6
.type fn_01e33cc6, @function
fn_01e33cc6:
.globl tk5_fatfs_pkt16_tail_33cc6
.set tk5_fatfs_pkt16_tail_33cc6, fn_01e33cc6
    [--sp] = {rets, r6-r4}
    r1 = rets
    r5 = g_ram_0a48
    r1 = [r5 + 16]
    r4 = r0
    if (r1 == 0) goto .L_01e33cf2
.L_01e33cd8:
    r0 = h[r4 + 0] (u)
    if (r0 != 1) goto .L_01e33d22
    call fn_02005860
    r0 = b[r5 + 3] (u)
    if (r0 == 0) goto .L_01e33cf8
    r0 = h[r4 + 10] (u)
    if (r0 == 3) goto .L_01e33d0c
    if (r0 == 1) goto .L_01e33d06
    goto .L_01e33d14
.L_01e33cf2:
    call fn_01e33c9e
    if (r0 != 0) goto .L_01e33d6e
    goto .L_01e33cd8
.L_01e33cf8:
    r0 = b[r5 + 4] (u)
    if (r0 == 0) goto .L_01e33d1a
    r0 = h[r4 + 10] (u)
    if (r0 == 3) goto .L_01e33d1a
    if (r0 != 1) goto .L_01e33d0c
.L_01e33d06:
    r0 = [r4 + 12]
    b[r5 + 5] = r0
    goto .L_01e33d14
.L_01e33d0c:
    r0 = [r4 + 12]
    r1 = b[r5 + 5] (u)
    if (r1 != r0) goto .L_01e33d1a
.L_01e33d14:
    {rets, r6-r4} = [sp++]
    goto fn_02005864
.L_01e33d1a:
    r0 = 255
    b[r5 + 5] = r0
    call fn_02005864
.L_01e33d22:
    r0 = r4
    call fn_01e42c90
    if (r0 != 0) goto .L_01e33d6e
    r0 = [r5 + 16]
    r2 = 24
    r1 = r4
    call fn_01e33b18
    if (r0 == 24) goto .L_01e33d66
    r6 = 246
.L_01e33d3a:
    r6 += 1
    if ((r6 & 255) == 0) goto .L_01e33d66
    r0 = icfg
    if ((r0 & 255) != 0) goto .L_01e33d66
    call fn_0200588e
    if (r0 != 0) goto .L_01e33d66
    r0 = 1
    call rom_os_time_dly
    r0 = [r5 + 16]
    r2 = 24
    r1 = r4
    call fn_01e33b18
    if (r0 != 24) goto .L_01e33d3a
.L_01e33d66:
    r0 = [r5 + 20]
    if (r0 == 0) goto .L_01e33d6e
    call rom_os_sem_post
.L_01e33d6e:
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e33cc6 */
#ifndef REPLACE_fn_01e33d70

/* sub_01e33d70 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e33d70 */
.globl fn_01e33d70
.type fn_01e33d70, @function
fn_01e33d70:
    [--sp] = rets
    call fn_02005860
    r0 = g_ram_0a48
    r1 = 0
    b[r0 + 3] = r1
    {rets} = [sp++]
    goto fn_02005864
#endif /* REPLACE_fn_01e33d70 */
#ifndef REPLACE_fn_01e33d86

/* sub_01e33d86 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e33d86 */
.globl fn_01e33d86
.type fn_01e33d86, @function
fn_01e33d86:
    [--sp] = {rets, r7-r4}
    r5 = g_ram_0a48
    r0 = b[r5 + 0] (u)
    r4 = 0
    if (r0 != 0) goto .L_01e33dec
    r4 = 1
    b[r5 + 0] = r4
    r0 = 255
    b[r5 + 5] = r0
    r6 = 0
    [r5 + 12] = r6
    [r5 + 24] = r6
    r7 = r5 + 28
    [r5 + 28] = r7
    [r5 + 32] = r7
    r0 = 56
    call fn_01e32b3a
    if (r0 == 0) goto .L_01e33dea
    b[r0 + 20] = r4
    [r0 + 12] = r6
    [r5 + 32] = r0
    [r0 + 0] = r7
    [r0 + 4] = r7
    [r5 + 28] = r0
    r1 = [r5 + 32]
    b[r0 + 48] = r4
    [r0 + 40] = r6
    [r0 + 28] = r7
    [r0 + 32] = r1
    r0 += 28
    [r1 + 0] = r0
    [r5 + 32] = r0
    r0 = [r5 + 16]
    if (r0 != 0) goto .L_01e33dd4
    call fn_01e33c9e
.L_01e33dd4:
    r0 = fn_01e33df0
    r2 = ro_01e377fb
    r1 = 0
    r4 = 0
    call fn_01e34224
    goto .L_01e33dec
.L_01e33dea:
    r4 = -12
.L_01e33dec:
    r0 = r4
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e33d86 */
#ifndef REPLACE_fn_01e33df0

/* sub_01e33df0 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e33df0 */
.globl fn_01e33df0
.type fn_01e33df0, @function
fn_01e33df0:
    sp += -24
    r0 = 80
    call fn_01e32b3a
    r4 = r0
    if (r4 != 0) goto .L_01e33e00
    call fn_0200587e
.L_01e33e00:
    r1 = 0
    r8 = 0
    r0 = r4
    call rom_os_sem_create
    r9 = g_ram_0a48
    [r9 + 20] = r4
    r4 = g_ram_33ac
    r15 = ro_01e35e68
.L_01e33e20:
    call fn_02005860
    r0 = [r9 + 16]
    r2 = 24
    r1 = r4
    call fn_01e33c2c
    if (r0 == 0) goto .L_01e33f92
    r0 = h[r4 + 0] (u)
    if (r0 != 1) goto .L_01e33e40
    r0 = b[r9 + 6] (u)
    b[r9 + 4] = r0
.L_01e33e40:
    call fn_02005864
    r0 = 80
    call fn_01e32b3a
    r13 = r0
    if (r0 != 0) goto .L_01e33e52
    call fn_0200587e
.L_01e33e52:
    b[r4 + 2] = r8
    r0 = ro_01e35e60
    if (r0 >= r15) goto .L_01e33e7a
    r5 = r0
.L_01e33e62:
    r0 = [r5 + 0]
    r1 = h[r4 + 0] (u)
    if ((r1 & r0) == 0) goto .L_01e33e74
    r1 = [r5 + 4]
    r0 = r4
    call r1
    r0 = b[r4 + 2] (u)
    if (r0 != 0) goto fn_01e33fa2
.L_01e33e74:
    r5 += 8
    if (r5 < r15) goto .L_01e33e62
.L_01e33e7a:
    r14 = [r9 + 12]
    call fn_02005860
    r7 = [r9 + 28]
    r5 = r9 + 28
    if (r7 == r5) goto .L_01e33f70
.L_01e33e8e:
    r12 = h[r4 + 0] (u)
    r2 = b[r9 + 1] (u)
    r0 = 1
    r1 = 1
    if ((r2 & r12) == 0) goto .L_01e33ea0
    r1 = 0
.L_01e33ea0:
    r3 = b[r9 + 2] (u)
    r2 = 1
    if (r3 != 0) goto .L_01e33eaa
    r2 = 0
.L_01e33eaa:
    r1 |= r2
    if (r14 == 0) goto .L_01e33eb2
    r0 = 0
.L_01e33eb2:
    r11 = [r4 + 4]
    r10 = r0 | r1
.L_01e33eba:
    r6 = r7
    r0 = b[r6 + 20] (u)
    r7 = [r6 + 0]
    if (r0 == 0) goto .L_01e33ec8
.L_01e33ec2:
    if (r7 != r5) goto .L_01e33eba
    goto .L_01e33f70
.L_01e33ec8:
    r0 = [r6 + 12]
    if (r0 == 0) goto .L_01e33ec2
    r0 = h[r6 + 22] (u)
    if ((r0 & r12) == 0) goto .L_01e33ec2
    r0 = [r6 + 24]
    if (r0 == 0) goto .L_01e33eda
    if (r0 != r11) goto .L_01e33ec2
.L_01e33eda:
    if (r10 != 0) goto .L_01e33ee8
    r0 = [r6 + 16]
    r1 = r14
    call rom_strcmp
    if (r0 != 0) goto .L_01e33ec2
.L_01e33ee8:
    call fn_02005864
    r1 = 0
    r0 = r13
    call rom_os_sem_create
    r0 = [r6 + 12]
    [sp] = r0
    r0 = 514
    [sp+4] = r0
    [sp+8] = r4
    r0 = [r6 + 8]
    [sp+12] = r0
    [sp+16] = r13
    goto .L_01e33f10
.L_01e33f0a:
    r0 = 2
    call rom_os_time_dly
.L_01e33f10:
    r0 = b[r6 + 20] (u)
    if (r0 != 0) goto .L_01e33f40
    r0 = [r6 + 16]
    r3 = sp + 0
    r1 = 3145728
    r2 = 5
    call rom_os_taskq_post_type
    if (r0 == 21) goto .L_01e33f0a
    if (r0 != 0) goto .L_01e33f40
    r0 = [r9 + 8]
    r1 = 10
    r1 = r0 / r1 (s)
    r0 = r13
    call rom_os_sem_pend
    if (r0 != 11) goto .L_01e33f40
    call fn_0200587e
.L_01e33f40:
    r0 = b[r9 + 2] (u)
    if (r0 == 0) goto .L_01e33f4c
    b[r4 + 2] = r8
    goto .L_01e33f50
.L_01e33f4c:
    r0 = b[r4 + 2] (u)
    if (r0 != 0) goto fn_01e33fa2
.L_01e33f50:
    call fn_02005860
    r0 = [r6 + 0]
    if (r0 == r7) goto .L_01e33f5c
    r7 = r0
.L_01e33f5c:
    r0 = [r9 + 12]
    if (r0 != 0) goto .L_01e33f64
    r0 = r14
.L_01e33f64:
    if (r14 == 0) goto .L_01e33f6a
    r0 = r14
.L_01e33f6a:
    r14 = r0
    if (r7 != r5) goto .L_01e33e8e
.L_01e33f70:
    r0 = r13
    call fn_01e32b90
    b[r9 + 2] = r8
    call fn_02005864
.globl L_code_01e33f7e
L_code_01e33f7e:
    call fn_02005860
    r0 = h[r4 + 0] (u)
    if (r0 != 1) goto .L_01e33f8c
    b[r9 + 4] = r8
.L_01e33f8c:
    call fn_02005864
    goto .L_01e33e20
.L_01e33f92:
    call fn_02005864
    r0 = [r9 + 20]
    r1 = 0
    call rom_os_sem_pend
    goto .L_01e33e20
#endif /* REPLACE_fn_01e33df0 */
#ifndef REPLACE_fn_01e33fa2

/* sub_01e33fa2 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e33fa2 */
.globl fn_01e33fa2
.type fn_01e33fa2, @function
fn_01e33fa2:
    r0 = r13
    call fn_01e32b90
    goto L_code_01e33f7e
#endif /* REPLACE_fn_01e33fa2 */
#ifndef REPLACE_fn_01e33faa

/* sub_01e33faa (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e33faa */
.globl fn_01e33faa
.type fn_01e33faa, @function
fn_01e33faa:
    [--sp] = {rets, r6-r4}
    r5 = g_ram_0a48
    r0 = b[r5 + 0] (u)
    if (r0 == 0) goto .L_01e33fd4
.L_01e33fb6:
    r4 = [r5 + 28]
    r6 = r5 + 28
    if (r4 == r6) goto .L_01e33fc8
.L_01e33fbe:
    r0 = b[r4 + 20] (u)
    if (r0 != 0) goto .L_01e33fda
    r4 = [r4 + 0]
    if (r4 != r6) goto .L_01e33fbe
.L_01e33fc8:
    r0 = 28
    call fn_01e32b3a
    r4 = r0
    if (r4 != 0) goto .L_01e33fea
    {pc, r6-r4} = [sp++]
.L_01e33fd4:
    call fn_01e33d86
    if (r0 != 0) goto .L_01e3402c
    goto .L_01e33fb6
.L_01e33fda:
    call fn_02005860
    r0 = [r4 + 0]
    r1 = [r4 + 4]
    [r0 + 4] = r1
    [r1 + 0] = r0
    call fn_02005864
.L_01e33fea:
    r0 = 0
    b[r4 + 20] = r0
    [r4 + 24] = r0
    r1 = fn_01e35c02
    [r4 + 12] = r1
    r1 = 65535
    h[r4 + 22] = r1
    b[r4 + 21] = r0
    call fn_020056a8
    [r4 + 16] = r0
    if (r0 != 0) goto .L_01e3400e
    call fn_0200587e
.L_01e3400e:
    call fn_02005860
    r0 = [r5 + 28]
    if (r0 == r6) goto .L_01e3401e
.L_01e34018:
    r0 = [r0 + 0]
    if (r0 != r6) goto .L_01e34018
.L_01e3401e:
    r0 = [r5 + 32]
    [r5 + 32] = r4
    [r4 + 0] = r6
    [r4 + 4] = r0
    [r0 + 0] = r4
    call fn_02005864
.L_01e3402c:
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e33faa */
#ifndef REPLACE_fn_01e3402e

/* tk5_userlog_obj_arena_init_402e (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e3402e */
.globl fn_01e3402e
.type fn_01e3402e, @function
fn_01e3402e:
.globl tk5_userlog_obj_arena_init_402e
.set tk5_userlog_obj_arena_init_402e, fn_01e3402e
    [--sp] = {rets, r6-r4}
    r2 = r0
    r0 = r2 & 3
    r0 = 4 - r0
    r3 = 0
    if ((r2 & 3) != 0) goto .L_01e34044
    r0 = 0
.L_01e34044:
    r0 += r2
    r4 = r0 + 36
    r5 = r4 & 3
    r6 = 4 - r5
    r5 = 0
    if ((r4 & 3) == 0) goto .L_01e3405c
    r5 = r6
.L_01e3405c:
    r4 += r5
    r2 += r1
    r2 = r2 - r4
    [r4 + 8] = r2
    r2 = 4
    b[r0 + 20] = r2
    h[r0 + 22] = r3
    [r0 + 28] = r3
    [r0 + 24] = r1
    [r0 + 16] = r3
    [r0 + 0] = r0
    [r0 + 4] = r0
    [r0 + 12] = r4
    r1 = r0 + 8
    [r4 + 0] = r1
    [r4 + 4] = r1
    [r0 + 8] = r4
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e3402e */
#ifndef REPLACE_fn_01e34080

/* sub_01e34080 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e34080 */
.globl fn_01e34080
.type fn_01e34080, @function
fn_01e34080:
    [--sp] = {rets, r8-r4}
    r1 = rets
    if (r0 == 0) goto .L_01e340c4
    r6 = r0 + -20
    r0 = h[r6 + 10] (u)
    r5 = r6 - r0
    r7 = h[r5 + 22] (u)
    r4 = b[r5 + 20] (u)
    r8 = h[r6 + 8] (u)
    call fn_02005860
    r0 = b[r6 + 12] (u)
    r0 += -1
    b[r6 + 12] = r0
    r1 = 131071
    r3 = r4 + r1
    r7 += 20
    r1 = r3 & r7
    r2 = r1 - r4
    r1 = 0
    if ((r3 & r7) == 0) goto .L_01e340ba
    r1 = r2
.L_01e340ba:
    if ((r0 & 255) == 0) goto fn_01e340c6
.globl L_code_01e340c0
L_code_01e340c0:
    call fn_02005864
.L_01e340c4:
    {pc, r8-r4} = [sp++]
#endif /* REPLACE_fn_01e34080 */
#ifndef REPLACE_fn_01e340c6

/* sub_01e340c6 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e340c6 */
.globl fn_01e340c6
.type fn_01e340c6, @function
fn_01e340c6:
    r2 = [r6 + 0]
    r3 = [r6 + 4]
    r0 = r6 + r1
    [r2 + 4] = r3
    [r3 + 0] = r2
    [r0 + 8] = r8
    r1 = [r5 + 8]
    r2 = r5 + 8
    if (r1 == r2) goto .L_01e340fa
.L_01e340dc:
    if (r1 <= r5) goto .L_01e34100
    r3 = [r5 + 24]
    r3 += r5
    if (r1 > r3) goto .L_01e34100
    if (r1 > r0) goto .L_01e34106
    r3 = [r1 + 8]
    r3 += r1
    if (r3 > r0) goto fn_01e34140
    r1 = [r1 + 0]
    if (r1 != r2) goto .L_01e340dc
.L_01e340fa:
    r3 = r2 + 4
    r1 = r2
    goto .L_01e34108
.L_01e34100:
    trigger
    goto L_code_01e340c0
.L_01e34106:
    r3 = r1 + 4
.L_01e34108:
    r2 = [r3 + 0]
    [r3 + 0] = r0
    [r0 + 0] = r1
    [r0 + 4] = r2
    [r2 + 0] = r0
    r3 = [r2 + 8]
    r1 = [r0 + 0]
    r4 = r3 + r2
    if (r4 != r0) goto .L_01e34128
    r8 += r3
    [r2 + 8] = r8
    [r1 + 4] = r2
    [r2 + 0] = r1
    r0 = r2
.L_01e34128:
    r2 = r0 + r8
    if (r2 != r1) goto L_code_01e340c0
    r2 = [r1 + 8]
    r2 += r8
    [r0 + 8] = r2
    r0 = [r1 + 0]
    r1 = [r1 + 4]
    [r0 + 4] = r1
    [r1 + 0] = r0
    goto L_code_01e340c0
#endif /* REPLACE_fn_01e340c6 */
#ifndef REPLACE_fn_01e34140

/* sub_01e34140 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e34140 */
.globl fn_01e34140
.type fn_01e34140, @function
fn_01e34140:
    trigger
    goto L_code_01e340c0
#endif /* REPLACE_fn_01e34140 */
#ifndef REPLACE_fn_01e34146

/* sub_01e34146 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e34146 */
.globl fn_01e34146
.type fn_01e34146, @function
fn_01e34146:
    [--sp] = {rets, r5, r4}
    r4 = r0
    call fn_02005860
    r0 = [r4 + 0]
    if (r0 == r4) goto .L_01e34160
.L_01e34154:
    r5 = [r0 ++= 20]
    call fn_01e34080
    r0 = r5
    if (r5 != r4) goto .L_01e34154
.L_01e34160:
    {rets, r5, r4} = [sp++]
    goto fn_02005864
#endif /* REPLACE_fn_01e34146 */
#ifndef REPLACE_fn_01e34166

/* sub_01e34166 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e34166 */
.globl fn_01e34166
.type fn_01e34166, @function
fn_01e34166:
    [--sp] = {rets, r7-r4}
    r4 = r0
    r0 = h[r4 + 22] (u)
    r2 = b[r4 + 20] (u)
    r3 = r0 + 20
    r0 = r2 + -1
    r5 = r0 & r3
    r6 = r2 - r5
    r7 = 0
    r5 = 0
    if ((r0 & r3) == 0) goto .L_01e34184
    r5 = r6
.L_01e34184:
    r1 += r3
    r1 += r5
    r3 = r1 & r0
    r3 = r2 - r3
    r2 = 0
    if ((r1 & r0) == 0) goto .L_01e34196
    r2 = r3
.L_01e34196:
    r6 = r2 + r1
    call fn_02005860
    r1 = [r4 + 8]
    r2 = r4 + 8
    r0 = 0
    if (r1 == r2) goto .L_01e341d8
.L_01e341a6:
    if (r1 <= r4) goto .L_01e341b2
    r3 = [r4 + 24]
    r3 += r4
    if (r1 <= r3) goto .L_01e341b6
.L_01e341b2:
    trigger
.L_01e341b6:
    r3 = [r1 + 8]
    if (r3 < r6) goto .L_01e341cc
    if (r0 == 0) goto .L_01e341c4
    r7 = [r0 + 8]
    if (r7 <= r3) goto .L_01e341c6
.L_01e341c4:
    r0 = r1
.L_01e341c6:
    r3 = [r4 + 28]
    if (r1 > r3) goto .L_01e341d6
.L_01e341cc:
    r1 = [r1 + 0]
    if (r1 != r2) goto .L_01e341a6
    r7 = 0
    goto .L_01e341d8
.L_01e341d6:
    r7 = r1
.L_01e341d8:
    if (r7 != 0) goto .L_01e341dc
    r7 = r0
.L_01e341dc:
    if (r7 == 0) goto .L_01e341f8
    [r4 + 28] = r7
    r2 = [r7 + 8]
    r0 = r6 + 12
    if (r2 <= r0) goto .L_01e341fc
    r0 = r7 + r6
    r1 = r2 - r6
    [r0 + 8] = r1
    r2 = [r7 + 0]
    r1 = [r7 + 4]
    [r2 + 4] = r0
    [r0 + 0] = r2
    goto .L_01e34202
.L_01e341f8:
    r4 = 0
    goto .L_01e3421c
.L_01e341fc:
    r0 = [r7 + 0]
    r1 = [r7 + 4]
    r6 = r2
.L_01e34202:
    [r0 + 4] = r1
    [r1 + 0] = r0
    r0 = r7 + r5
    h[r0 + 8] = r6
    r1 = r0 - r4
    h[r0 + 10] = r1
    r1 = 0
    b[r0 + 13] = r1
    r1 = 1
    b[r0 + 12] = r1
    [r0 + 0] = r0
    [r0 + 4] = r0
    r4 = r0 + 20
.L_01e3421c:
    call fn_02005864
    r0 = r4
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e34166 */
