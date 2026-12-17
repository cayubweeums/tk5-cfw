/* Phase 1 relocatable text1 TU 16 */
.section .text1.tu_16, "ax", @progbits
#ifndef REPLACE_fn_01e34e44

/* sub_01e34e44 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e34e44 */
.globl fn_01e34e44
.type fn_01e34e44, @function
fn_01e34e44:
    [--sp] = {rets, r7-r4}
    sp += -4
    r5 = r1
    r1 = r0
    r7 = emb_01e32244
    r6 = emb_01e32238
    r4 = 0
    if (r6 >= r7) goto .L_01e34e96
.L_01e34e5e:
    r0 = [r6 + 0]
    call fn_01e35c3a
    if (r0 == 0) goto .L_01e34e6e
    r6 += 12
    if (r6 < r7) goto .L_01e34e5e
    goto .L_01e34e96
.L_01e34e6e:
    r0 = [r6 + 4]
    r3 = [r0 + 8]
    r2 = sp + 0
    r0 = r1
    r1 = r2
    r2 = r5
    call r3
    if (r0 != 0) goto .L_01e34e96
    r0 = [r6 + 4]
    r4 = [sp]
    [r4 + 8] = r0
    call fn_02005860
    csync
    r0 = [r4 + 0]
    r0 += 1
    [r4 + 0] = r0
    call fn_02005864
    r4 = [sp]
.L_01e34e96:
    r0 = r4
    sp += 4
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e34e44 */
#ifndef REPLACE_fn_01e34e9c

/* sub_01e34e9c (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e34e9c */
.globl fn_01e34e9c
.type fn_01e34e9c, @function
fn_01e34e9c:
    [--sp] = {rets, r5, r4}
    r4 = r0
    call fn_02005860
    csync
    r0 = [r4 + 0]
    r5 = r0 + -1
    [r4 + 0] = r5
    call fn_02005864
    if (r5 != 0) goto .L_01e34ebe
    r0 = [r4 + 8]
    r1 = [r0 + 28]
    if (r1 == 0) goto .L_01e34ebe
    r0 = r4
    call r1
.L_01e34ebe:
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e34e9c */
#ifndef REPLACE_fn_01e34ec0

/* sub_01e34ec0 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e34ec0 */
.globl fn_01e34ec0
.type fn_01e34ec0, @function
fn_01e34ec0:
    [--sp] = {rets, r5, r4}
    r5 = emb_01e32244
    r4 = emb_01e32238
    if (r4 >= r5) goto .L_01e34eec
.L_01e34ed2:
    r0 = [r4 + 4]
    if (r0 == 0) goto .L_01e34ee6
    r2 = [r0 + 4]
    if (r2 == 0) goto .L_01e34ee6
    r1 = [r4 + 8]
    r0 = r4
    call r2
    if (r0 == 0) goto .L_01e34ee6
    call fn_0200587e
.L_01e34ee6:
    r4 += 12
    if (r4 < r5) goto .L_01e34ed2
.L_01e34eec:
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e34ec0 */
#ifndef REPLACE_fn_01e34eee

/* tk5_algo_parse_digits (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e34eee */
.globl fn_01e34eee
.type fn_01e34eee, @function
fn_01e34eee:
.globl tk5_algo_parse_digits
.set tk5_algo_parse_digits, fn_01e34eee
    [--sp] = {rets, r5, r4}
    r2 = [r0 + 0]
    r1 = b[r2 ++= 1] (u)
    r1 += -48
    r3 = r1.b0 (u)
    r1 = 0
    if (r3 > 9) goto .L_01e34f1e
    r3 = 10
.L_01e34f02:
    [r0 + 0] = r2
    r4 = b[r2 + -1] (s)
    r5 = b[r2 ++= 1] (u)
    r4 += r1 * r3
    r1 = r5 + -48
    r5 = r1.b0 (u)
    r1 = r4 + -48
    if (r5 < 10) goto .L_01e34f02
.L_01e34f1e:
    r0 = r1
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e34eee */
#ifndef REPLACE_fn_01e34f22

/* tk5_userlog_buf_put_34f22 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e34f22 */
.globl fn_01e34f22
.type fn_01e34f22, @function
fn_01e34f22:
.globl tk5_userlog_buf_put_34f22
.set tk5_userlog_buf_put_34f22, fn_01e34f22
    [--sp] = {rets, r4}
    r3 = 1
    if (r0 == 0) goto .L_01e34f3c
    r4 = [r0 + 0]
    if (r1 == 0) goto .L_01e34f32
    r3 = 0
    if (r4 >= r1) goto .L_01e34f3c
.L_01e34f32:
    b[r4 + 0] = r2
    r1 = [r0 + 0]
    r1 += 1
    [r0 + 0] = r1
    r3 = 1
.L_01e34f3c:
    r0 = r3
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e34f22 */
#ifndef REPLACE_fn_01e34f40

/* sub_01e34f40 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e34f40 */
.globl fn_01e34f40
.type fn_01e34f40, @function
fn_01e34f40:
    [--sp] = {rets, r10-r4}
    r4 = r3
    r7 = r2
    r9 = r1
    r10 = r0
    ifs (r4 < 1) goto .L_01e34f96
    r1 = r7
    r2 = b[r1 ++= 1] (u)
    r5 = 0
    r0 = 0
    if (r2 == 0) goto .L_01e34f62
.L_01e34f5a:
    r2 = b[r1+r0] (u)
    r0 += 1
    if (r2 != 0) goto .L_01e34f5a
.L_01e34f62:
    r2 = [sp+32]
    r6 = r4 - r0
    r1 = r6
    ifs (r0 < r4) goto .L_01e34f6e
    r1 = 0
.L_01e34f6e:
    r0 = r2 << 3
    r0 = r0 & 16
    r8 = r0 | 32
    if ((r2 & 1) != 0) goto .L_01e34f9c
    ifs (r1 < 1) goto .L_01e34f9c
.L_01e34f80:
    r0 = r10
    r1 = r9
    r2 = r8
    call fn_01e34f22
    if (r0 == 0) goto .L_01e34f92
    r6 += -1
    r5 += 1
    ifs (r6 > 0) goto .L_01e34f80
.L_01e34f92:
    r4 = r6
    goto .L_01e34f9e
.L_01e34f96:
    r5 = 0
    r8 = 32
    goto .L_01e34f9e
.L_01e34f9c:
    r4 = r1
.L_01e34f9e:
    r0 = b[r7 ++= 1] (u)
    if (r0 == 0) goto .L_01e34fb6
.L_01e34fa4:
    r2 = r0.b0 (s)
    r0 = r10
    r1 = r9
    call fn_01e34f22
    if (r0 == 0) goto .L_01e34fb6
    r0 = b[r7 ++= 1] (u)
    r5 += 1
    if (r0 != 0) goto .L_01e34fa4
.L_01e34fb6:
    ifs (r4 < 1) goto .L_01e34fcc
.L_01e34fba:
    r0 = r10
    r1 = r9
    r2 = r8
    call fn_01e34f22
    if (r0 == 0) goto .L_01e34fcc
    r4 += -1
    r5 += 1
    ifs (r4 > 0) goto .L_01e34fba
.L_01e34fcc:
    r0 = r5
    {pc, r10-r4} = [sp++]
#endif /* REPLACE_fn_01e34f40 */
#ifndef REPLACE_fn_01e34fd0

/* sub_01e34fd0 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e34fd0 */
.globl fn_01e34fd0
.type fn_01e34fd0, @function
fn_01e34fd0:
    [--sp] = {rets, r10-r4}
    sp += -16
    r10 = [sp+56]
    r4 = [sp+52]
    r8 = r1
    r9 = r0
    if (r2 == 0) goto .L_01e3504e
    r5 = [sp+48]
    r0 = 0
    b[sp+15] = r0
    r0 = 1
    r1 = 1
    if (r5 != 0) goto .L_01e34ff0
    r1 = 0
.L_01e34ff0:
    if (r3 == 10) goto .L_01e34ff6
    r0 = 0
.L_01e34ff6:
    r0 &= r1
    r1 = 0 - r2
    r6 = r2 >> 31
    if ((r6 & r0) != 0) goto .L_01e35004
    r1 = r2
.L_01e35004:
    r0 &= r6
    r2 = sp + 4
    r7 = r2 + 11
    if (r1 == 0) goto .L_01e35032
    r2 = [sp+60]
    r5 = r2 + 198
.L_01e35012:
    r6 = r1
    r1 = r6 % r3 (u)
    r2 = r5
    ifs (r1 > 9) goto .L_01e35020
    r2 = 0
.L_01e35020:
    r1 += r2
    r1 += 48
    b[r7 + -1] = r1
    r1 = r6 / r3 (u)
    r7 += -1
    if (r6 >= r3) goto .L_01e35012
.L_01e35032:
    r6 = 0
    if (r0 == 0) goto .L_01e35070
    if (r4 == 0) goto .L_01e35068
    if ((r10 & 2) == 0) goto .L_01e35068
    r2 = 45
    r0 = r9
    r1 = r8
    call fn_01e34f22
    r6 = 1
    if (r0 != 0) goto .L_01e3504a
    r6 = 0
.L_01e3504a:
    r4 = r4 - r6
    goto .L_01e35070
.L_01e3504e:
    r0 = 48
    b[sp+4] = r0
    r0 = 0
    b[sp+5] = r0
    r2 = sp + 4
    [sp] = r10
    r0 = r9
    r3 = r4
    call fn_01e34f40
    goto .L_01e35080
.L_01e35068:
    r0 = 45
    b[r7 + -1] = r0
    r7 += -1
.L_01e35070:
    [sp] = r10
    r0 = r9
    r1 = r8
    r2 = r7
    r3 = r4
    call fn_01e34f40
    r0 += r6
.L_01e35080:
    sp += 16
    {pc, r10-r4} = [sp++]
#endif /* REPLACE_fn_01e34fd0 */
#ifndef REPLACE_fn_01e35084

/* tk5_userlog_fmt_352e4 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e35084 */
.globl fn_01e35084
.type fn_01e35084, @function
fn_01e35084:
.globl tk5_userlog_fmt_352e4
.set tk5_userlog_fmt_352e4, fn_01e35084
    [--sp] = {rets, r13-r4}
    sp += -28
    r13 = r1
    r4 = r0
    [sp+24] = r2
    [sp+20] = r3
    r8 = 0
    r9 = 65
    r10 = 97
    r11 = 1
    r12 = ro_01e3783c
    r6 = 0
    goto .L_01e352b0
.L_01e350a2:
    r1 = r2 + 1
    [sp+24] = r1
    r3 = b[r2 + 1] (u)
    if (r3 == 37) goto .L_01e350b8
    if (r3 == 45) goto .L_01e350c6
    if (r3 == 0) goto .L_01e352b8
    r5 = 0
    goto .L_01e350ce
.L_01e350b8:
    r0 = 37
.L_01e350ba:
    r2 = r0.b0 (s)
    r0 = r4
    r1 = r13
    call fn_01e34f22
.L_01e350c2:
    r6 += r0
    goto .L_01e3515c
.L_01e350c6:
    r1 = r2 + 2
    [sp+24] = r1
    r3 = b[r2 + 2] (u)
    r5 = 1
.L_01e350ce:
    if (r3 != 48) goto .L_01e350e4
    r0 = r1 + 1
.L_01e350d4:
    [sp+24] = r0
    r3 = b[r0 ++= 1] (u)
    r5 |= 2
    if (r3 == 48) goto .L_01e350d4
    r1 = r0 + -1
.L_01e350e4:
    r0 = r3 + -48
    r0 = r0.b0 (u)
    r7 = -1
    if (r0 > 9) goto .L_01e350fa
    r0 = sp + 24
    call fn_01e34eee
    r1 = [sp+24]
    r3 = b[r1 + 0] (u)
    r7 = r0
.L_01e350fa:
    if (r3 != 46) goto .L_01e35116
    r0 = r1 + 1
    [sp+24] = r0
    r2 = b[r1 + 1] (u)
    r3 = r2 + -48
    r3 = r3.b0 (u)
    if (r3 > 9) goto .L_01e35172
    r0 = sp + 24
    call fn_01e34eee
    r0 = [sp+24]
    goto .L_01e35118
.L_01e35116:
    r0 = r1
.L_01e35118:
    r1 = b[r0 + 0] (u)
    ifs (r1 > 99) goto .L_01e35148
    if (r1 == 76) goto .L_01e35182
    if (r1 == 88) goto .L_01e351ac
    if (r1 != 99) goto .L_01e3515c
    r0 = [sp+20]
    r1 = r0 + 4
    [sp+20] = r1
    r0 = [r0 + 0]
    b[sp+18] = r0
    b[sp+19] = r8
    r2 = sp + 18
    [sp] = r5
.L_01e3513e:
    r0 = r4
    r1 = r13
    r3 = r7
    call fn_01e34f40
    goto .L_01e350c2
.L_01e35148:
    r2 = r1 + -112
    if (r2 > 8) goto .L_01e351ca
    tbb [r2]
.Ljtbl_01e35152:
    .byte (.L_01e35164 - .Ljtbl_01e35152) / 2
    .byte (.L_01e3515c - .Ljtbl_01e35152) / 2
    .byte (.L_01e3515c - .Ljtbl_01e35152) / 2
    .byte (.L_01e35204 - .Ljtbl_01e35152) / 2
    .byte (.L_01e3515c - .Ljtbl_01e35152) / 2
    .byte (.L_01e35214 - .Ljtbl_01e35152) / 2
    .byte (.L_01e3515c - .Ljtbl_01e35152) / 2
    .byte (.L_01e3515c - .Ljtbl_01e35152) / 2
    .byte (.L_01e35164 - .Ljtbl_01e35152) / 2
    .byte 0x00 /* tbb align pad */
.L_01e3515c:
    r0 = [sp+24]
    r2 = r0 + 1
    [sp+24] = r2
    goto .L_01e352b0
.L_01e35164:
    r0 = [sp+20]
    r1 = r0 + 4
    [sp+20] = r1
    r2 = [r0 + 0]
    [sp+12] = r10
    goto .L_01e351b8
.L_01e35172:
    if (r2 != 42) goto .L_01e35118
    r2 = [sp+20]
    r0 = r1 + 2
    [sp+24] = r0
    r1 = r2 + 4
    [sp+20] = r1
    goto .L_01e35118
.L_01e35182:
    r0 = b[r0 + 1] (u)
    if (r0 != 88) goto .L_01e3515c
    r0 = [sp+20]
    r1 = r0 + 4
    [sp+20] = r1
    r2 = [r0 + 0]
    [sp+12] = r9
.L_01e35194:
    [sp+8] = r5
    [sp+4] = r7
    r3 = 16
.L_01e3519a:
    [sp] = r8
.L_01e3519e:
    r0 = r4
    r1 = r13
    call fn_01e34fd0
    r1 = [sp+24]
    r1 += 1
.L_01e351a8:
    [sp+24] = r1
    goto .L_01e350c2
.L_01e351ac:
    r0 = [sp+20]
    r1 = r0 + 4
    [sp+20] = r1
    r2 = [r0 + 0]
    [sp+12] = r9
.L_01e351b8:
    [sp+8] = r5
    [sp+4] = r7
    r3 = 16
.L_01e351be:
    [sp] = r8
.L_01e351c2:
    r0 = r4
    r1 = r13
    call fn_01e34fd0
    goto .L_01e350c2
.L_01e351ca:
    if (r1 == 100) goto .L_01e35228
    if (r1 != 108) goto .L_01e3515c
    r1 = b[r0 + 1] (u)
    ifs (r1 > 116) goto .L_01e35240
    if (r1 == 100) goto .L_01e35256
    if (r1 != 108) goto .L_01e3515c
    r1 = b[r0 + 2] (u)
    if (r1 != 100) goto .L_01e35282
    r0 = [sp+20]
    r1 = r0 + 4
    [sp+20] = r1
    r1 = [sp+20]
    r2 = [r0 + 0]
    r0 = r1 + 4
    [sp+20] = r0
    [sp+12] = r10
    [sp+8] = r5
    [sp+4] = r7
    r3 = 10
    [sp] = r11
    goto .L_01e352a4
.L_01e35204:
    r0 = [sp+20]
    r1 = r0 + 4
    [sp+20] = r1
    r2 = [r0 + 0]
    [sp] = r5
    if (r2 != 0) goto .L_01e3513e
    r2 = r12
    goto .L_01e3513e
.L_01e35214:
    r0 = [sp+20]
    r1 = r0 + 4
    [sp+20] = r1
    r2 = [r0 + 0]
    [sp+12] = r10
    [sp+8] = r5
    [sp+4] = r7
    r3 = 10
    goto .L_01e351be
.L_01e35228:
    r0 = [sp+20]
    r1 = r0 + 4
    [sp+20] = r1
    r2 = [r0 + 0]
    [sp+12] = r10
    [sp+8] = r5
    [sp+4] = r7
    r3 = 10
    [sp] = r11
    goto .L_01e351c2
.L_01e35240:
    if (r1 == 117) goto .L_01e3526e
    if (r1 != 120) goto .L_01e3515c
    r0 = [sp+20]
    r1 = r0 + 4
    [sp+20] = r1
    r2 = [r0 + 0]
    [sp+12] = r10
    goto .L_01e35194
.L_01e35256:
    r0 = [sp+20]
    r1 = r0 + 4
    [sp+20] = r1
    r2 = [r0 + 0]
    [sp+12] = r10
    [sp+8] = r5
    [sp+4] = r7
    r3 = 10
    [sp] = r11
    goto .L_01e3519e
.L_01e3526e:
    r0 = [sp+20]
    r1 = r0 + 4
    [sp+20] = r1
    r2 = [r0 + 0]
    [sp+12] = r10
    [sp+8] = r5
    [sp+4] = r7
    r3 = 10
    goto .L_01e3519a
.L_01e35282:
    r0 = b[r0 + 2] (u)
    if (r0 != 117) goto .L_01e3515c
    r0 = [sp+20]
    r1 = r0 + 4
    [sp+20] = r1
    r1 = [sp+20]
    r2 = [r0 + 0]
    r0 = r1 + 4
    [sp+20] = r0
    [sp+12] = r10
    [sp+8] = r5
    [sp+4] = r7
    r3 = 10
    [sp] = r8
.L_01e352a4:
    r0 = r4
    r1 = r13
    call fn_01e34fd0
    r1 = [sp+24]
    r1 += 2
    goto .L_01e351a8
.L_01e352b0:
    r0 = b[r2 + 0] (u)
    if (r0 == 37) goto .L_01e350a2
    if (r0 != 0) goto .L_01e350ba
.L_01e352b8:
    if (r4 == 0) goto .L_01e352c0
    r0 = [r4 + 0]
    r1 = 0
    b[r0 + 0] = r1
.L_01e352c0:
    r0 = r6
    sp += 28
    {pc, r13-r4} = [sp++]
#endif /* REPLACE_fn_01e35084 */
#ifndef REPLACE_fn_01e352c6

/* tk5_userlog_fmt_352c6 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e352c6 */
.globl fn_01e352c6
.type fn_01e352c6, @function
fn_01e352c6:
.globl tk5_userlog_fmt_352c6
.set tk5_userlog_fmt_352c6, fn_01e352c6
    [--sp] = {r3, r2}
    [--sp] = {rets, r4}
    sp += -8
    r4 = r1
    [sp+4] = r0
    r3 = sp + 16
    [sp] = r3
    r0 = sp + 4
    r1 = 0
    r2 = r4
    call fn_01e35084
    sp += 8
    {rets, r4} = [sp++]
    sp += 8
    rts
#endif /* REPLACE_fn_01e352c6 */
#ifndef REPLACE_fn_01e352e4

/* tk5_userlog_magic_gate (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e352e4 */
.globl fn_01e352e4
.type fn_01e352e4, @function
fn_01e352e4:
    [--sp] = rets
    sp += -4
    [sp] = r0
    r1 += r0
    r0 = sp + 0
    call fn_01e35084
    sp += 4
    pc = [sp++]
#endif /* REPLACE_fn_01e352e4 */
#ifndef REPLACE_fn_01e352f4

/* sub_01e352f4 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e352f4 */
.globl fn_01e352f4
.type fn_01e352f4, @function
fn_01e352f4:
    [--sp] = {r3}
    [--sp] = rets
    sp += -8
    r3 = sp + 12
    [sp] = r3
    [sp+4] = r0
    r1 += r0
    r0 = sp + 4
    call fn_01e35084
    sp += 8
    {rets} = [sp++]
    sp += 4
    rts
#endif /* REPLACE_fn_01e352f4 */
#ifndef REPLACE_fn_01e3530e

/* sub_01e3530e (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e3530e */
.globl fn_01e3530e
.type fn_01e3530e, @function
fn_01e3530e:
    [--sp] = rets
    r3 = r1
    r2 = r0
    r0 = 0
    r1 = 0
    call fn_01e35084
    pc = [sp++]
#endif /* REPLACE_fn_01e3530e */
#ifndef REPLACE_fn_01e3531c

/* sub_01e3531c (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e3531c */
.globl fn_01e3531c
.type fn_01e3531c, @function
fn_01e3531c:
    r0 = 0
    rts
#endif /* REPLACE_fn_01e3531c */
#ifndef REPLACE_fn_01e35320

/* sub_01e35320 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e35320 */
.globl fn_01e35320
.type fn_01e35320, @function
fn_01e35320:
    [--sp] = {rets, r9-r4}
    r8 = r2
    r9 = r1
    r6 = r0
    r0 = r6 + -1
    r0 = r0.l (u)
    r4 = ro_01e35e84
    if (r0 < 49) goto .L_01e35352
    r0 = r6 + -50
    r0 = r0.l (u)
    if (r0 < 50) goto .L_01e35352
    r0 = r6 + -512
    r0 = r0.l (u)
    if (r0 >= 189) goto .L_01e35366
    r4 = ro_01e35ea0
.L_01e35352:
    r3 = [r4 + 12]
    if (r3 == 0) goto .L_01e35362
    r0 = r6
    r1 = r9
    r2 = r8
    call r3
    r7 = r0
    goto .L_01e3538a
.L_01e35362:
    r7 = 0
    goto .L_01e3538a
.L_01e35366:
    r5 = ro_01e35ebc
    r4 = ro_01e35e68
    r7 = 0
    if (r4 >= r5) goto .L_01e3538a
.L_01e35378:
    r1 = [r4 + 4]
    if (r1 == 0) goto .L_01e35384
    r0 = r6
    call r1
    if (r0 == 1) goto .L_01e35352
.L_01e35384:
    r4 += 28
    if (r4 < r5) goto .L_01e35378
.L_01e3538a:
    r0 = r7
    {pc, r9-r4} = [sp++]
#endif /* REPLACE_fn_01e35320 */
#ifndef REPLACE_fn_01e3538e

/* sub_01e3538e (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e3538e */
.globl fn_01e3538e
.type fn_01e3538e, @function
fn_01e3538e:
    [--sp] = {rets, r9-r4}
    r5 = r0
    r6 = [r5 + 4]
    r8 = r3
    r9 = r2
    r7 = r1
    r4 = 0
    if (r6 == 0) goto .L_01e353b4
    r0 = r7
    call r6
    if (r0 != 1) goto .L_01e353b4
    r3 = [r5 + 8]
    if (r3 == 0) goto .L_01e353b4
    r0 = r7
    r1 = r9
    r2 = r8
    call r3
    r4 = r0
.L_01e353b4:
    r0 = r4
    {pc, r9-r4} = [sp++]
#endif /* REPLACE_fn_01e3538e */
#ifndef REPLACE_fn_01e353b8

/* tk5_fatfs_call_353b8 (jieli_sdk_ble, jieli_sdk) @ 0x01e353b8 */
.globl fn_01e353b8
.type fn_01e353b8, @function
fn_01e353b8:
.globl tk5_fatfs_call_353b8
.set tk5_fatfs_call_353b8, fn_01e353b8
    [--sp] = {rets, r10-r4}
    r10 = r2
    r8 = r1
    r6 = r0
    if (r6 != 102) goto .L_01e35414
    r4 = 0
    if (r2 < 6) goto .L_01e3547e
    r0 = 0
    .byte 0xc7, 0xff, 0x00, 0x08, 0x00, 0x00 /* exact-enc: r7 = 2048 */
    r1 = 0
.L_01e353d4:
    r2 = r0 + r7
    r3 = b[r2 + 32] (u)
    r2 = 1
    if (r3 == 0) goto .L_01e353e0
    r2 = 0
.L_01e353e0:
    r0 += 1
    r1 += r2
    if (r0 != 6) goto .L_01e353d4
    r0 = r1.b0 (u)
    if (r0 == 6) goto .L_01e35414
    r9 = r7 + 32
    r1 = 6
    r4 = 6
    r0 = r9
    call fn_01e01e62
    r1 = h[r7 + 38] (u)
    r1 = rev8(r1)
    r1 = r1 >> 16
    if (r0 != r1) goto .L_01e35414
    r2 = 6
    r0 = r8
    r1 = r9
    call rom_memcpy
    goto .L_01e3547e
.L_01e35414:
    r0 = r6 + -1
    r0 = r0.l (u)
    r7 = ro_01e35e84
    if (r0 < 49) goto .L_01e35472
    r0 = r6 + -50
    r0 = r0.l (u)
    if (r0 < 50) goto .L_01e35472
    r0 = r6 + -512
    r0 = r0.l (u)
    r7 = ro_01e35ea0
    if (r0 < 189) goto .L_01e35472
    r5 = ro_01e35ebc
    r4 = ro_01e35e68
    if (r4 >= r5) goto .L_01e35472
.L_01e3544e:
    r1 = [r4 + 4]
    if (r1 == 0) goto .L_01e3545a
    r0 = r6
    call r1
    if (r0 == 1) goto .L_01e35462
.L_01e3545a:
    r4 += 28
    if (r4 < r5) goto .L_01e3544e
    goto .L_01e35472
.L_01e35462:
    r0 = r4
    r1 = r6
    r2 = r8
    r3 = r10
    call fn_01e3538e
    r4 = r0
    ifs (r4 > 0) goto .L_01e3547e
.L_01e35472:
    r0 = r7
    r1 = r6
    r2 = r8
    r3 = r10
    call fn_01e3538e
    r4 = r0
.L_01e3547e:
    r0 = r4
    {pc, r10-r4} = [sp++]
#endif /* REPLACE_fn_01e353b8 */
#ifndef REPLACE_fn_01e35482

/* sub_01e35482 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e35482 */
.globl fn_01e35482
.type fn_01e35482, @function
fn_01e35482:
    [--sp] = {rets, r5, r4}
    r4 = ro_01e35ebc
    r5 = ro_01e35e68
    if (r5 >= r4) goto .L_01e354a0
.L_01e35494:
    r0 = [r5 ++= 28]
    if (r0 == 0) goto .L_01e3549c
    call r0
.L_01e3549c:
    if (r5 < r4) goto .L_01e35494
.L_01e354a0:
    r0 = 0
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e35482 */
#ifndef REPLACE_fn_01e354a4

/* sub_01e354a4 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e354a4 */
.globl fn_01e354a4
.type fn_01e354a4, @function
fn_01e354a4:
    [--sp] = rets
    r1 = ro_01e377df
    call fn_01e34288
    pc = [sp++]
#endif /* REPLACE_fn_01e354a4 */
#ifndef REPLACE_fn_01e354b2

/* sub_01e354b2 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e354b2 */
.globl fn_01e354b2
.type fn_01e354b2, @function
fn_01e354b2:
    [--sp] = {rets, r7-r4}
    sp += -36
    r0 = sp + 0
    r1 = 0
    r2 = 36
    r7 = 0
    call rom_memset
    r0 = ro_01e37850
    call fn_01e354a4
    r5 = r0
    r4 = -256
    if (r5 == 0) goto .L_01e35570
    r1 = sp + 0
    call fn_01e34376
    r6 = g_ram_3504
    r0 = [sp+8]
    r1 = 1
    r2 = [sp+4]
    b[r6 + 0] = r1
    r0 += 4
    [r6 + 4] = r0
    r0 = r2 + -4
    [r6 + 8] = r0
    r0 = r5
    call fn_01e3444a
    b[r6 + 12] = r7
    r0 = ro_01e3786c
    call fn_01e354a4
    r5 = r0
    if (r5 == 0) goto .L_01e35570
    r1 = sp + 0
    call fn_01e34376
    r0 = r5
    call fn_01e3444a
    r0 = [sp+8]
    r0 = r0 + 512
    [r6 + 16] = r0
    r1 = b[r0 + 3] (u)
    r2 = b[r0 + 2] (u)
    r3 = b[r0 + 1] (u)
    r5 = b[r0 + 0] (u)
    r2 <= insert(r1, p:8, l:8)
    r5 <= insert(r3, p:8, l:8)
    r5 <= insert(r2, p:16, l:16)
    r1 = r5 + -1
    r4 = 0
    if (r1 > 2047) goto .L_01e35570
    r1 = b[r0 + 7] (u)
    r2 = b[r0 + 6] (u)
    r3 = b[r0 + 5] (u)
    r7 = b[r0 + 4] (u)
    r2 <= insert(r1, p:8, l:8)
    r7 <= insert(r3, p:8, l:8)
    r7 <= insert(r2, p:16, l:16)
    r1 = r7 >> 20
    if (r1 > 800) goto .L_01e35570
    r0 += 4
    r0 += 4
    call fn_01e01e62
    r0 = r0.b0 (u)
    r1 = r7.b0 (u)
    if (r0 != r1) goto .L_01e35570
    r0 = 1
    b[r6 + 12] = r0
    r0 = [r6 + 16]
    r0 += 4
    [r6 + 16] = r0
    [r6 + 20] = r5
.L_01e35570:
    r0 = r4
    sp += 36
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e354b2 */
#ifndef REPLACE_fn_01e35576

/* sub_01e35576 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e35576 */
.globl fn_01e35576
.type fn_01e35576, @function
fn_01e35576:
    r0 = 1
    rts
#endif /* REPLACE_fn_01e35576 */
#ifndef REPLACE_fn_01e3557a

/* sub_01e3557a (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e3557a */
.globl fn_01e3557a
.type fn_01e3557a, @function
fn_01e3557a:
    [--sp] = {rets, r7-r4}
    r4 = r2
    r1 += r0
.L_01e35580:
    r2 = b[r0 + 3] (u)
    r3 = b[r0 + 2] (u)
    r5 = b[r0 + 1] (u)
    r7 = b[r0 + 0] (u)
    r3 <= insert(r2, p:8, l:8)
    r7 <= insert(r5, p:8, l:8)
    r7 <= insert(r3, p:16, l:16)
    r5 = r7 >> 20
    if (r5 > 800) goto .L_01e355b4
    r2 = h[r4 + 0] (u)
    r3 = uextra(r7, p:8, l:12)
    if (r3 == r2) goto fn_01e355ba
    r0 += r5
    r0 += 4
    if (r0 < r1) goto .L_01e35580
    r0 = -251
    {pc, r7-r4} = [sp++]
.L_01e355b4:
    r0 = -249
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e3557a */
#ifndef REPLACE_fn_01e355ba

/* sub_01e355ba (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e355ba */
.globl fn_01e355ba
.type fn_01e355ba, @function
fn_01e355ba:
    r6 = r0 + 4
    r0 = r6
    r1 = r5
    call fn_01e01e62
    r1 = r0.b0 (u)
    r2 = r7.b0 (u)
    r0 = -253
    if (r1 != r2) goto fn_01e355d8
    h[r4 + 2] = r5
    [r4 + 4] = r6
    r0 = 0
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e355ba */
#ifndef REPLACE_fn_01e355d8

/* sub_01e355d8 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e355d8 */
.globl fn_01e355d8
.type fn_01e355d8, @function
fn_01e355d8:
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e355d8 */
#ifndef REPLACE_fn_01e355da

/* sub_01e355da (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e355da */
.globl fn_01e355da
.type fn_01e355da, @function
fn_01e355da:
    [--sp] = {rets, r5, r4}
    r5 = g_ram_3504
    r1 = b[r5 + 12] (u)
    r4 = r0
    if (r1 != 1) goto .L_01e355f4
    r1 = [r5 + 20]
    r0 = [r5 + 16]
    r2 = r4
    call fn_01e3557a
    if (r0 == 0) goto fn_01e355fe
.L_01e355f4:
    r1 = [r5 + 8]
    r0 = [r5 + 4]
    r2 = r4
    call fn_01e3557a
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e355da */
#ifndef REPLACE_fn_01e355fe

/* sub_01e355fe (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e355fe */
.globl fn_01e355fe
.type fn_01e355fe, @function
fn_01e355fe:
    r0 = 0
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e355fe */
#ifndef REPLACE_fn_01e35602

/* sub_01e35602 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e35602 */
.globl fn_01e35602
.type fn_01e35602, @function
fn_01e35602:
    [--sp] = {rets, r7-r4}
    sp += -8
    r7 = ro_01e39140
    r6 = r3
    r5 = r2
    r4 = r1
    r1 = r0
    r2 = r7
    if (r1 == 101) goto .L_01e3561c
    r2 = 0
.L_01e3561c:
    r0 = -251
    if (r1 != 101) goto .L_01e35640
    r1 = b[r2 + 4] (u)
    r0 += 1
    if (r1 <= r6) goto .L_01e35640
    r1 = h[r2 + 2] (u)
    r0 += -4
    if (r1 > r5) goto .L_01e35640
    r0 = 101
    h[sp] = r0
    r0 = sp + 0
    call fn_01e355da
    if (r0 == 0) goto fn_01e35644
.globl L_code_01e35640
L_code_01e35640:
.L_01e35640:
    sp += 8
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e35602 */
#ifndef REPLACE_fn_01e35644

/* sub_01e35644 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e35644 */
.globl fn_01e35644
.type fn_01e35644, @function
fn_01e35644:
    r0 = h[sp] (u)
    if (r0 == 101) goto .L_01e3564e
    r7 = 0
.L_01e3564e:
    r7 = h[r7 + 2] (u)
    r1 = [sp+4]
    r0 = r7 + 1
    r0 = r0.l (u)
    r1 += r0 * r6
    r0 = b[r1 ++= 1] (u)
    if (r0 == 0) goto .L_01e35678
    h[sp+2] = r7
    [sp+4] = r1
    r0 = -254
    if (r7 > r5) goto L_code_01e35640
    r0 = [sp+28]
    if (r0 != 1) goto .L_01e3567e
    [r4 + 0] = r1
    goto .L_01e35686
.L_01e35678:
    r0 = -251
    goto L_code_01e35640
.L_01e3567e:
    r0 = r4
    r2 = r7
    call rom_memcpy
.L_01e35686:
    r0 = r7
    goto L_code_01e35640
#endif /* REPLACE_fn_01e35644 */
#ifndef REPLACE_fn_01e3568a

/* sub_01e3568a (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e3568a */
.globl fn_01e3568a
.type fn_01e3568a, @function
fn_01e3568a:
    [--sp] = {rets, r6-r4}
    sp += -12
    r5 = r2
    r4 = r1
    if (r0 != 101) goto .L_01e356a4
    r1 = 0
    r0 = 101
    r3 = 0
    [sp] = r1
    r1 = r4
    call fn_01e35602
    goto .L_01e356c6
.L_01e356a4:
    h[sp+4] = r0
    r0 = sp + 4
    call fn_01e355da
    if (r0 != 0) goto .L_01e356c6
    r6 = h[sp+6] (u)
    r0 = -254
    if (r6 > r5) goto .L_01e356c6
    r1 = [sp+8]
    r0 = r4
    r2 = r6
    call rom_memcpy
    r0 = r6
.L_01e356c6:
    sp += 12
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e3568a */
#ifndef REPLACE_fn_01e356ca

/* sub_01e356ca (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e356ca */
.globl fn_01e356ca
.type fn_01e356ca, @function
fn_01e356ca:
    [--sp] = {rets, r4}
    sp += -4
    r4 = 0
    [sp] = r4
    call fn_01e35602
    sp += 4
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e356ca */
#ifndef REPLACE_fn_01e356d8

/* sub_01e356d8 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e356d8 */
.globl fn_01e356d8
.type fn_01e356d8, @function
fn_01e356d8:
    [--sp] = {rets, r5, r4}
    sp += -16
    r4 = r1
    r5 = 0
    [sp+12] = r5
    h[r4 + 0] = r5
    if (r0 != 101) goto .L_01e35704
    r5 = 1
    r1 = sp + 12
    r2 = 65535
    r0 = 101
    r3 = 0
    [sp] = r5
    call fn_01e35602
    ifs (r0 < 1) goto .L_01e35700
    h[r4 + 0] = r0
.L_01e35700:
    r5 = [sp+12]
    goto .L_01e35718
.L_01e35704:
    h[sp+4] = r0
    r0 = sp + 4
    call fn_01e355da
    if (r0 != 0) goto .L_01e35718
    r0 = h[sp+6] (u)
    h[r4 + 0] = r0
    r5 = [sp+8]
    [sp+12] = r5
.L_01e35718:
    r0 = r5
    sp += 16
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e356d8 */
#ifndef REPLACE_fn_01e3571e

/* sub_01e3571e (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e3571e */
.globl fn_01e3571e
.type fn_01e3571e, @function
fn_01e3571e:
    [--sp] = rets
    if (r0 == 0) goto .L_01e35726
    call fn_01e3444a
.L_01e35726:
    pc = [sp++]
#endif /* REPLACE_fn_01e3571e */
#ifndef REPLACE_fn_01e35728

/* tk5_algo_table_bind_by_key (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e35728 */
.globl fn_01e35728
.type fn_01e35728, @function
fn_01e35728:
    [--sp] = {rets, r5, r4}
    r2 = h[r0 + 0] (u)
    r3 = ro_01e385ba
    r1 = 0
    r4 = 102
.L_01e35736:
    r5 = h[r3 + -2] (u)
    if (r4 == r2) goto fn_01e3574c
    r4 = h[r3 ++= 4] (u)
    r1 += r5
    r1 += 4
    if (r4 != 0) goto .L_01e35736
    r0 = 0
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e35728 */
#ifndef REPLACE_fn_01e3574c

/* sub_01e3574c (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e3574c */
.globl fn_01e3574c
.type fn_01e3574c, @function
fn_01e3574c:
    h[r0 + 2] = r5
    [r0 + 4] = r1
    r0 = 1
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e3574c */
#ifndef REPLACE_fn_01e35754

/* sub_01e35754 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e35754 */
.globl fn_01e35754
.type fn_01e35754, @function
fn_01e35754:
    [--sp] = {rets, r7-r4}
    r4 = r0
    call fn_01e35728
    if (r0 == 0) goto .L_01e357a2
    r0 = [r4 + 4]
    r1 = g_ram_351c
    r1 = [r1 + 0]
    r0 += r1
    r1 = b[r0 + 3] (u)
    r2 = b[r0 + 2] (u)
    r3 = b[r0 + 1] (u)
    r7 = b[r0 + 0] (u)
    r2 <= insert(r1, p:8, l:8)
    r7 <= insert(r3, p:8, l:8)
    r7 <= insert(r2, p:16, l:16)
    if (r7 == -1) goto .L_01e357a8
    r2 = h[r4 + 2] (u)
    r1 = r7 >> 20
    r5 = -243
    if (r2 != r1) goto .L_01e357ac
    r6 = r0 + 4
    r0 = r6
    call fn_01e01e62
    r0 = r0.b0 (u)
    r1 = r7.b0 (u)
    if (r0 != r1) goto .L_01e357ac
    [r4 + 4] = r6
    r5 = 0
    goto .L_01e357ac
.L_01e357a2:
    r5 = -245
    goto .L_01e357ac
.L_01e357a8:
    r5 = -248
.L_01e357ac:
    r0 = r5
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e35754 */
#ifndef REPLACE_fn_01e357b0

/* sub_01e357b0 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e357b0 */
.globl fn_01e357b0
.type fn_01e357b0, @function
fn_01e357b0:
    [--sp] = {rets, r9-r4}
    sp += -44
    r8 = g_ram_351c
    r0 = r8 + 4
    call rom_os_mutex_create
    r0 = ro_01e3786c
    call fn_01e354a4
    r4 = r0
    if (r4 == 0) goto .L_01e35840
    r5 = sp + 0
    r1 = 0
    r2 = 36
    r0 = r5
    call rom_memset
    r0 = r4
    r1 = r5
    call fn_01e34376
    r0 = [sp+8]
    [r8 + 0] = r0
    r0 = r4
    call fn_01e3571e
    r7 = ro_01e385ba
    r0 = 102
    .byte 0xc9, 0xff, 0x00, 0x08, 0x00, 0x00 /* exact-enc: r9 = 2048 */
.L_01e357fa:
    h[sp+36] = r0
    r0 = sp + 36
    call fn_01e35754
    if (r0 == -248) goto .L_01e35836
    if (r0 == 0) goto .L_01e35836
    r0 = [r8 + 0]
    call fn_01e343ac
    r6 = b[r9 + 0] (u)
    r5 = r0
    r4 = 204
    if (r6 == 1) goto .L_01e35820
    r4 = 200
.L_01e35820:
    r0 = r4
    r1 = r5
    call fn_01e01f10
    if (r6 != 1) goto .L_01e35836
    r1 = r5 + 256
    r0 = r4
    call fn_01e01f10
.L_01e35836:
    r0 = h[r7 ++= 4] (u)
    if (r0 != 0) goto .L_01e357fa
    r0 = 0
    goto .L_01e35844
.L_01e35840:
    r0 = -246
.L_01e35844:
    sp += 44
    {pc, r9-r4} = [sp++]
#endif /* REPLACE_fn_01e357b0 */
#ifndef REPLACE_fn_01e35848

/* tk5_algo_table_bind_by_key (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e35848 */
.globl fn_01e35848
.type fn_01e35848, @function
fn_01e35848:
    r1 = ro_01e385ba
    r2 = 102
.L_01e35850:
    if (r2 == r0) goto fn_01e3585e
    r2 = h[r1 ++= 4] (u)
    if (r2 != 0) goto .L_01e35850
    r0 = 0
    rts
#endif /* REPLACE_fn_01e35848 */
#ifndef REPLACE_fn_01e3585e

/* sub_01e3585e (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e3585e */
.globl fn_01e3585e
.type fn_01e3585e, @function
fn_01e3585e:
    r0 = 1
    rts
#endif /* REPLACE_fn_01e3585e */
#ifndef REPLACE_fn_01e35862

/* sub_01e35862 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e35862 */
.globl fn_01e35862
.type fn_01e35862, @function
fn_01e35862:
    [--sp] = {rets, r8-r4}
    sp += -8
    r6 = r2
    r8 = r1
    r1 = 0
    [sp+4] = r1
    [sp] = r1
    h[sp] = r0
    r4 = g_ram_3520
    r1 = -1
    r0 = r4
    call rom_os_mutex_pend
    r0 = sp + 0
    call fn_01e35754
    r7 = r0
    if (r7 != 0) goto .L_01e358a2
    r5 = h[sp+2] (u)
    r7 = -241
    if (r5 > r6) goto .L_01e358a2
    r1 = [sp+4]
    r0 = r8
    r2 = r5
    call rom_memcpy
    r7 = r5
.L_01e358a2:
    r0 = r4
    call rom_os_mutex_post
    r0 = r7
    sp += 8
    {pc, r8-r4} = [sp++]
#endif /* REPLACE_fn_01e35862 */
#ifndef REPLACE_fn_01e358ae

/* sub_01e358ae (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e358ae */
.globl fn_01e358ae
.type fn_01e358ae, @function
fn_01e358ae:
    [--sp] = {rets, r14-r4}
    sp += -8
    r4 = r2
    r9 = r1
    r5 = r0
    r8 = g_ram_3520
    r1 = -1
    r0 = r8
    call rom_os_mutex_pend
    h[sp] = r5
    r0 = sp + 0
    call fn_01e35754
    if (r0 != -248) goto .L_01e35974
    r0 = sp + 0
    call fn_01e35728
    r5 = h[sp+2] (u)
    r7 = r5
    if (r4 > r5) goto .L_01e358e4
    r7 = r4
.L_01e358e4:
    r11 = r5 + 4
    r0 = r11
    call fn_01e32b3a
    r6 = r0
    if (r6 == 0) goto .L_01e35980
    r0 = ro_01e3786c
    call fn_01e354a4
    r10 = r0
    if (r0 == 0) goto .L_01e35986
    r1 = 0
    r0 = r6
    r2 = r11
    call rom_memset
    r0 = h[sp] (u)
    r0 = r0 << 8
    r1 = 1048320
    r0 &= r1
    r0 <= insert(r5, p:20, l:12)
    b[r6 + 0] = r0
    r12 = r0 >> 24
    b[r6 + 3] = r12
    r13 = r0 >> 16
    b[r6 + 2] = r13
    r14 = r0 >> 8
    b[r6 + 1] = r14
    r4 = r6 + 4
    r0 = r4
    r1 = r9
    r2 = r7
    call rom_memcpy
    r1 = r5 & 4294905855
    r0 = r4
    call fn_01e01e62
    b[r6 + 3] = r12
    b[r6 + 2] = r13
    b[r6 + 1] = r14
    b[r6 + 0] = r0
    r1 = [sp+4]
    r2 = 0
    r0 = r10
    call fn_01e343fe
    r0 = r10
    r1 = r6
    r2 = r11
    call fn_01e344d4
    if (r0 == r11) goto .L_01e3598a
    r7 = -242
    goto .L_01e3598a
.L_01e35974:
    r0 = r8
    call rom_os_mutex_post
    r7 = -247
    goto .L_01e3599a
.L_01e35980:
    r7 = -240
    goto .L_01e35994
.L_01e35986:
    r7 = -246
.L_01e3598a:
    r0 = r6
    call fn_01e32b90
    r0 = r10
    call fn_01e3571e
.L_01e35994:
    r0 = r8
    call rom_os_mutex_post
.L_01e3599a:
    r0 = r7
    sp += 8
    {pc, r14-r4} = [sp++]
#endif /* REPLACE_fn_01e358ae */
#ifndef REPLACE_fn_01e359a0

/* sub_01e359a0 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e359a0 */
.globl fn_01e359a0
.type fn_01e359a0, @function
fn_01e359a0:
    [--sp] = {rets, r7-r4}
    r5 = g_ram_334c
    r1 = 0
    r4 = 0
    r0 = r5
    call rom_os_mutex_pend
    r6 = g_ram_0a40
    r7 = [r6 + 0]
    r0 = r5
    call rom_os_mutex_post
    r0 = r7 + -16
    if (r7 == r6) goto .L_01e359ca
    r4 = r0
.L_01e359ca:
    r0 = r4
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e359a0 */
#ifndef REPLACE_fn_01e359ce

/* sub_01e359ce (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e359ce */
.globl fn_01e359ce
.type fn_01e359ce, @function
fn_01e359ce:
    [--sp] = {rets, r13-r4}
    r9 = r0
    r8 = g_ram_334c
    r1 = 0
    r13 = 0
    r0 = r8
    call rom_os_mutex_pend
    r10 = g_ram_0a40
    r1 = [r10 + 0]
    r0 = r1 + -16
    if (r1 == r10) goto .L_01e359f6
    r13 = r0
.L_01e359f6:
    r4 = [r9 + 4]
    r0 = 169552897
    if (r4 == r0) goto .L_01e35a72
    r11 = r0 + -1
    if (r4 != r11) goto .L_01e35a8a
    if (r13 == 0) goto .L_01e35abe
    r0 = [r13 + 16]
    r1 = [r13 + 20]
    [r0 + 4] = r1
    [r1 + 0] = r0
    r0 = r13 + 16
    [r13 + 16] = r0
    [r13 + 20] = r0
    r0 = [r13 + 28]
    r3 = [r0 + 0]
    r1 = 4
    r2 = 0
    r12 = 0
    r0 = r13
    call r3
    r0 = [r13 + 28]
    r3 = [r0 + 0]
    r1 = 5
    r2 = 0
    r4 = 5
    r0 = r13
    call r3
    b[r13 + 0] = r4
    r0 = [r10 + 0]
    if (r0 == r10) goto .L_01e35b5e
    r7 = r0 + -16
.L_01e35a58:
    r0 = b[r7 + 0] (u)
    if (r0 == 2) goto .L_01e35ae4
    if (r0 != 5) goto .L_01e35afa
    r0 = [r7 + 28]
    r3 = [r0 + 0]
    r1 = 0
    r2 = 0
    r0 = r7
    call r3
    r12 = r0
    goto .L_01e35af6
.L_01e35a72:
    r0 = [r13 + 28]
    r3 = [r0 + 0]
    r4 = 4
    r1 = 4
    r2 = 0
    r12 = 0
    r0 = r13
    call r3
    b[r13 + 0] = r4
    goto .L_01e35b5e
.L_01e35a8a:
    r5 = g_ram_1148
    r7 = g_ram_1108
    r12 = -22
    if (r7 >= r5) goto .L_01e35b5e
    r6 = [r9 + 0]
.L_01e35aa0:
    if (r6 == 0) goto .L_01e35aae
    r0 = [r7 + 12]
    r1 = r6
    call rom_strcmp
    if (r0 != 0) goto .L_01e35ab6
    goto .L_01e35ac2
.L_01e35aae:
    r0 = [r7 + 4]
    r0 &= r4
    r0 = r0 >> 12
    if (r0 != 0) goto .L_01e35ac2
.L_01e35ab6:
    r7 += 32
    if (r7 < r5) goto .L_01e35aa0
    goto .L_01e35b5e
.L_01e35abe:
    r12 = -22
    goto .L_01e35b5e
.L_01e35ac2:
    if (r13 == r7) goto .L_01e35b4e
    if (r13 == 0) goto .L_01e35a58
    r0 = [r13 + 28]
    r3 = [r0 + 0]
    r1 = 2
    r4 = 2
    r0 = r13
    r2 = r9
    call r3
    r12 = r0
    if (r0 != 0) goto .L_01e35b5e
    b[r13 + 0] = r4
    goto .L_01e35a58
.L_01e35ae4:
    r0 = [r7 + 28]
    r3 = [r0 + 0]
    r1 = 3
    r2 = 0
    r0 = r7
    call r3
    r12 = r0
    r0 = 1
    b[r7 + 0] = r0
.L_01e35af6:
    if (r12 != 0) goto .L_01e35b12
.L_01e35afa:
    r0 = [r9 + 4]
    if (r0 == r11) goto .L_01e35b2c
    r0 = [r7 + 28]
    r3 = [r0 + 0]
    r1 = 1
    r0 = r7
    r2 = r9
    call r3
    r12 = r0
    if (r0 == 0) goto .L_01e35b2c
.L_01e35b12:
    if (r13 == 0) goto .L_01e35b5e
    r0 = [r13 + 28]
    r3 = [r0 + 0]
    r1 = 3
    r2 = 0
    r0 = r13
    call r3
    r0 = 1
    b[r13 + 0] = r0
    goto .L_01e35b5e
.L_01e35b2c:
    r0 = 1
    b[r7 + 0] = r0
    r0 = [r7 + 16]
    r1 = [r7 + 20]
    [r0 + 4] = r1
    [r1 + 0] = r0
    r0 = [r10 + 0]
    r1 = r7 + 16
    [r0 + 4] = r1
    [r7 + 16] = r0
    [r7 + 20] = r10
    [r10 + 0] = r1
    r12 = 0
    goto .L_01e35b5e
.L_01e35b4e:
    r0 = [r13 + 28]
    r3 = [r0 + 0]
    r1 = 1
    r0 = r13
    r2 = r9
    call r3
    r12 = r0
.L_01e35b5e:
    r0 = r8
    call rom_os_mutex_post
    r0 = r12
    {pc, r13-r4} = [sp++]
#endif /* REPLACE_fn_01e359ce */
#ifndef REPLACE_fn_01e35b68

/* sub_01e35b68 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e35b68 */
.globl fn_01e35b68
.type fn_01e35b68, @function
fn_01e35b68:
    [--sp] = {rets, r6-r4}
    sp += -24
    r6 = r0
    r0 = -14
    [sp+20] = r0
    call fn_020056a8
    r4 = ro_01e378a8
    r1 = r4
    call rom_strcmp
    if (r0 == 0) goto .L_01e35bfa
    r0 = 80
    call fn_01e32b3a
    r5 = r0
    if (r5 != 0) goto .L_01e35b92
    call fn_0200587e
.L_01e35b92:
    r1 = 0
    r0 = r5
    call rom_os_sem_create
    r0 = 32
    [sp] = r0
    [sp+4] = r6
    [sp+8] = r5
    r0 = sp + 20
    [sp+12] = r0
    r6 = g_ram_339c
    goto .L_01e35bb4
.L_01e35bae:
    r0 = 1
    call rom_os_time_dly
.L_01e35bb4:
    r0 = h[r6 + 0] (u)
    r1 = r0 | 4194304
    r3 = sp + 0
    r2 = 4
    r0 = r4
    call rom_os_taskq_post_type
    if (r0 == 21) goto .L_01e35bae
    if (r0 != 0) goto .L_01e35bf2
.L_01e35bca:
    r1 = 200
    r0 = r5
    call rom_os_sem_pend
    if (r0 == 0) goto .L_01e35bec
    r0 = h[r6 + 0] (u)
    r1 = r0 | 4194304
    r0 = r4
    call rom_os_taskq_del_type
    if (r0 == 0) goto .L_01e35bec
    r1 = 0
    r0 = r5
    call rom_os_sem_pend
    if (r0 != 0) goto .L_01e35bca
.L_01e35bec:
    r0 = r5
    call fn_01e32b90
.L_01e35bf2:
    r0 = h[r6 + 0] (u)
    r0 += 1
    h[r6 + 0] = r0
    goto .L_01e35bfe
.L_01e35bfa:
    r0 = r6
    call fn_01e359ce
.L_01e35bfe:
    sp += 24
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e35b68 */
#ifndef REPLACE_fn_01e35c02

/* sub_01e35c02 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e35c02 */
.globl fn_01e35c02
.type fn_01e35c02, @function
fn_01e35c02:
    [--sp] = rets
    r3 = g_ram_0a40
    r2 = [r3 + 0]
    r1 = r0
    if (r2 == r3) goto .L_01e35c1e
    r0 = [r2 + 12]
    r3 = [r0 + 4]
    if (r3 == 0) goto .L_01e35c1e
    r0 = r2 + -16
    call r3
.L_01e35c1e:
    pc = [sp++]
#endif /* REPLACE_fn_01e35c02 */
#ifndef REPLACE_fn_01e35c20

/* sub_01e35c20 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e35c20 */
.globl fn_01e35c20
.type fn_01e35c20, @function
fn_01e35c20:
    [--sp] = {rets, r4}
    r4 = r0
    r0 = [r4 + 4]
    if (r0 != 32) goto .L_01e35c38
    r0 = [r4 + 8]
    call fn_01e359ce
    r1 = [r4 + 16]
    [r1 + 0] = r0
    r0 = [r4 + 12]
    call rom_os_sem_post
.L_01e35c38:
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e35c20 */
#ifndef REPLACE_fn_01e35c3a

/* sub_01e35c3a (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e35c3a */
.globl fn_01e35c3a
.type fn_01e35c3a, @function
fn_01e35c3a:
    [--sp] = {rets, r4}
    r2 = 0
.L_01e35c3e:
    r4 = b[r0+r2] (u)
    r3 = b[r1+r2] (u)
    if (r4 == 0) goto .L_01e35c66
    if (r3 == 0) goto .L_01e35c68
    if (r4 == 42) goto .L_01e35c5e
    if (r4 == 63) goto .L_01e35c5e
    if (r3 == 42) goto .L_01e35c5e
    if (r4 == r3) goto .L_01e35c5e
    if (r3 != 63) goto .L_01e35c68
.L_01e35c5e:
    r2 += 1
    if (r2 != -1) goto .L_01e35c3e
    goto fn_01e35c6c
.L_01e35c66:
    if (r3 == 0) goto fn_01e35c6c
.L_01e35c68:
    r0 = r2 + 1
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e35c3a */
#ifndef REPLACE_fn_01e35c6c

/* sub_01e35c6c (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e35c6c */
.globl fn_01e35c6c
.type fn_01e35c6c, @function
fn_01e35c6c:
    r0 = 0
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e35c6c */
#ifndef REPLACE_fn_01e35c70

/* sub_01e35c70 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e35c70 */
.globl fn_01e35c70
.type fn_01e35c70, @function
fn_01e35c70:
    r1 = [r0 + 8]
    r2 = [r0 + 4]
    .byte 0xc3, 0xff, 0x00, 0x08, 0x00, 0x00 /* exact-enc: r3 = 2048 */
    [r3 + 20] = r1
    [r3 + 16] = r2
    r1 = [r0 + 0]
    r2 = [r1 + 8]
    [r3 + 24] = r2
    r1 = b[r1 + 13] (u)
    b[r3 + 0] = r1
    r1 = h[r0 + 12] (u)
    h[r3 + 28] = r1
    r1 = h[r0 + 14] (u)
    h[r3 + 30] = r1
    r1 = [r0 + 20]
    r0 = [r0 + 16]
    [r3 + 36] = r1
    [r3 + 32] = r0
    rts
#endif /* REPLACE_fn_01e35c70 */
#ifndef REPLACE_fn_01e35c9a

/* sub_01e35c9a (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e35c9a */
.globl fn_01e35c9a
.type fn_01e35c9a, @function
fn_01e35c9a:
    [--sp] = rets
    call fn_01e1303c
    call rom_os_init
    call fn_01e1340c
    r0 = fn_01e35d8a
    r2 = ro_01e378a8
    r1 = 0
    call fn_01e34224
    call rom_os_start
.L_01e35cbe:
    idle
    goto .L_01e35cbe
#endif /* REPLACE_fn_01e35c9a */
