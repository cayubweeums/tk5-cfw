/* Phase 1 relocatable data_code TU 01 */
.section .data_code.tu_01, "ax", @progbits
#ifndef REPLACE_fn_02005860

/* sub_02005860 (jieli_data_code, jieli_sdk) @ 0x02005860 */
.globl fn_02005860
.type fn_02005860, @function
fn_02005860:
    goto rom_local_irq_disable
#endif /* REPLACE_fn_02005860 */
#ifndef REPLACE_fn_02005864

/* sub_02005864 (jieli_data_code, jieli_sdk) @ 0x02005864 */
.globl fn_02005864
.type fn_02005864, @function
fn_02005864:
    goto rom_local_irq_enable
#endif /* REPLACE_fn_02005864 */
#ifndef REPLACE_fn_02005868

/* sub_02005868 (jieli_data_code, jieli_sdk) @ 0x02005868 */
.globl fn_02005868
.type fn_02005868, @function
fn_02005868:
    r1 = g_ram_7020
    r1 = b[r1 + 69] (u)
    r0 = r1 * r0
    if (r0 == 0) goto .L_0200587c
.L_02005876:
    r0 += -1
    nop
    if (r0 != 0) goto .L_02005876
.L_0200587c:
    rts
#endif /* REPLACE_fn_02005868 */
#ifndef REPLACE_fn_0200587e

/* sub_0200587e (jieli_data_code, jieli_sdk) @ 0x0200587e */
.globl fn_0200587e
.type fn_0200587e, @function
fn_0200587e:
    r0 = 1710240
    r1 = b[r0 + 0] (u)
    r1 = r1 | 48
    b[r0 + 0] = r1
    rts
#endif /* REPLACE_fn_0200587e */
#ifndef REPLACE_fn_0200588e

/* sub_0200588e (jieli_data_code, jieli_sdk) @ 0x0200588e */
.globl fn_0200588e
.type fn_0200588e, @function
fn_0200588e:
    r0 = icfg
    r1 = r0 & 768
    r0 = 1
    if (r1 != 768) goto .L_020058a0
    r0 = 0
.L_020058a0:
    rts
#endif /* REPLACE_fn_0200588e */
#ifndef REPLACE_fn_020058a2

/* sub_020058a2 (jieli_data_code, jieli_sdk) @ 0x020058a2 */
.globl fn_020058a2
.type fn_020058a2, @function
fn_020058a2:
    if (r0 == 0) goto .L_020058aa
.L_020058a4:
    r0 += -1
    nop
    if (r0 != 0) goto .L_020058a4
.L_020058aa:
    rts
#endif /* REPLACE_fn_020058a2 */
#ifndef REPLACE_fn_020058ac

/* sub_020058ac (jieli_data_code, jieli_sdk) @ 0x020058ac */
.globl fn_020058ac
.type fn_020058ac, @function
fn_020058ac:
    csync
    r1 = 1827840
.L_020058b4:
    r2 = [r1 + 0]
    ifs (r2 > -1) goto .L_020058b4
    csync
    r1 = 1770752
.L_020058c2:
    r2 = [r1 + 0]
    ifs (r2 > -1) goto .L_020058c2
    r1 = 2032128
.L_020058ce:
    r2 = [r1 + 0]
    ifs (r2 < 0) goto .L_020058ce
    r2 = 1987328
    [r2 + 16] |= 8
    [r2 + 8] |= 8
    r3 = [r1 + 0]
    r3 &= 4294967294
    [r1 + 0] = r3
    [r2 + 0] |= 8
    r1 = [r2 + 8]
    r1 &= 4294967287
    [r2 + 8] = r1
    r1 = [r2 + 16]
    r1 &= 4294967287
    [r2 + 16] = r1
    if (r0 == 0) goto .L_02005902
    r0 = r2 + -14080
    [r0 + 0] |= 1
.L_02005902:
    rts
#endif /* REPLACE_fn_020058ac */
#ifndef REPLACE_fn_02005904

/* sub_02005904 (jieli_data_code, jieli_sdk) @ 0x02005904 */
.globl fn_02005904
.type fn_02005904, @function
fn_02005904:
    [--sp] = rets
    call fn_02005860
    csync
    r0 = g_ram_38b0
    r1 = 1
    b[r0 + 25] = r1
    r0 = 1
    call fn_020058ac
    r0 = 2032128
    r0 = [r0 + 0]
    r0 = 1988176
    [r0 + 0] = 67
    [r0 + 4] = 71
    [r0 + 8] = 75
    r0 = r0 + 244
    [r0 + 0] = 22
    [r0 + 4] = 23
    pc = [sp++]
#endif /* REPLACE_fn_02005904 */
#ifndef REPLACE_fn_02005940

/* sub_02005940 (jieli_data_code, jieli_sdk) @ 0x02005940 */
.globl fn_02005940
.type fn_02005940, @function
fn_02005940:
    r1 = 1973248
    [r1 + 0] |= 8
    r2 = [r1 + 0]
    r2 &= 4294963199
    [r1 + 0] = r2
    [r1 + 8] = r0
    csync
.L_02005954:
    r0 = [r1 + 0]
    r0 = r0.l (s)
    ifs (r0 > -1) goto .L_02005954
    [r1 + 0] |= 16384
    r0 = [r1 + 0]
    r0 &= 4294967287
    [r1 + 0] = r0
    rts
#endif /* REPLACE_fn_02005940 */
#ifndef REPLACE_fn_02005968

/* sub_02005968 (jieli_data_code, jieli_sdk) @ 0x02005968 */
.globl fn_02005968
.type fn_02005968, @function
fn_02005968:
    [--sp] = rets
    r3 = r0
    r0 = uextra(r3, p:16, l:8)
    call fn_02005940
    r0 = uextra(r3, p:8, l:8)
    call fn_02005940
    r0 = r3.b0 (u)
    {rets} = [sp++]
    goto fn_02005940
#endif /* REPLACE_fn_02005968 */
#ifndef REPLACE_fn_0200597e

/* sub_0200597e (jieli_data_code, jieli_sdk) @ 0x0200597e */
.globl fn_0200597e
.type fn_0200597e, @function
fn_0200597e:
    r0 = 1973248
    [r0 + 8] = 255
    csync
.L_0200598a:
    r1 = [r0 + 0]
    r1 = r1.l (s)
    ifs (r1 > -1) goto .L_0200598a
    [r0 + 0] |= 16384
    r0 = [r0 + 8]
    r0 = r0.b0 (u)
    rts
#endif /* REPLACE_fn_0200597e */
#ifndef REPLACE_fn_0200599c

/* sub_0200599c (jieli_data_code, jieli_sdk) @ 0x0200599c */
.globl fn_0200599c
.type fn_0200599c, @function
fn_0200599c:
    [--sp] = {rets, r5, r4}
    r2 = 2032128
    r2 = [r2 + 0]
    r4 = 1973248
    [r4 + 0] |= 4096
    r5 = uextra(r2, p:8, l:4)
    r2 = r1
    r3 = r0
    if (r5 > 9) goto .L_020059e0
    r0 = 1
    r1 = r0 << r5
    r5 = 340
    r0 = 1024
    if ((r1 & r5) != 0) goto .L_020059da
    r0 = 680
    if ((r1 & r0) == 0) goto .L_020059e0
    r0 = 2048
.L_020059da:
    r1 = [r4 + 0]
    r0 |= r1
    [r4 + 0] = r0
.L_020059e0:
    if (r2 == 0) goto .L_020059ee
.L_020059e2:
    call fn_0200597e
    r2 += -1
    r1 = r2.l (u)
    b[r3 ++= 1] = r0
    if (r1 != 0) goto .L_020059e2
.L_020059ee:
    r0 = [r4 + 0]
    r1 = r0 & 4294964223
    r0 = 0
    [r4 + 0] = r1
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_0200599c */
#ifndef REPLACE_fn_020059fa

/* sub_020059fa (jieli_data_code, jieli_sdk) @ 0x020059fa */
.globl fn_020059fa
.type fn_020059fa, @function
fn_020059fa:
    r1 = 1973248
    [r1 + 0] |= 8
    [r1 + 0] |= 4096
    [r1 + 8] = 255
    csync
.L_02005a0e:
    r0 = [r1 + 0]
    r0 = r0.l (s)
    ifs (r0 > -1) goto .L_02005a0e
    [r1 + 0] |= 16384
    r0 = [r1 + 8]
    r2 = [r1 + 0]
    r2 &= 4294967287
    r0 = r0.b0 (u)
    [r1 + 0] = r2
    rts
#endif /* REPLACE_fn_020059fa */
#ifndef REPLACE_fn_02005a26

/* sub_02005a26 (jieli_data_code, jieli_sdk) @ 0x02005a26 */
.globl fn_02005a26
.type fn_02005a26, @function
fn_02005a26:
    [--sp] = {rets, r5, r4}
    r2 = 2032128
    r3 = [r2 + 0]
    r2 = 1973248
    r4 = [r2 + 0]
    r4 &= 4294963199
    r3 = uextra(r3, p:8, l:4)
    [r2 + 0] = r4
    if (r3 > 9) goto .L_02005a6e
    r4 = 1
    r4 <<= r3
    r5 = 340
    r3 = 1024
    if ((r4 & r5) != 0) goto .L_02005a68
    r3 = 680
    if ((r4 & r3) == 0) goto .L_02005a6e
    r3 = 2048
    goto .L_02005a68
.L_02005a62:
    r1 += -1
    r3 = 16384
.L_02005a68:
    r4 = [r2 + 0]
    r3 |= r4
    [r2 + 0] = r3
.L_02005a6e:
    r3 = r1.l (u)
    if (r3 == 0) goto fn_02005a84
    r3 = b[r0 ++= 1] (u)
    [r2 + 8] = r3
    csync
.L_02005a7a:
    r3 = [r2 + 0]
    r3 = r3.l (s)
    ifs (r3 > -1) goto .L_02005a7a
    goto .L_02005a62
#endif /* REPLACE_fn_02005a26 */
#ifndef REPLACE_fn_02005a84

/* sub_02005a84 (jieli_data_code, jieli_sdk) @ 0x02005a84 */
.globl fn_02005a84
.type fn_02005a84, @function
fn_02005a84:
    r0 = [r2 + 0]
    r1 = r0 & 4294964223
    r0 = 0
    [r2 + 0] = r1
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_02005a84 */
#ifndef REPLACE_fn_02005a90

/* sub_02005a90 (jieli_data_code, jieli_sdk) @ 0x02005a90 */
.globl fn_02005a90
.type fn_02005a90, @function
fn_02005a90:
    [--sp] = {rets, r9-r4}
    sp += -68
    r4 = 2032128
    r7 = [r4 + 0]
    r5 = sextra(r7, p:8, l:4)
    r4 = r2
    r6 = r1
    r9 = r0
    ifs (r5 < 0) goto .L_02005af4
    r0 = uextra(r7, p:8, l:4)
    r1 = r0 << 1
    r7 = 1987328
    tbh [r1]
.Ljtbl_02005ab8:
    .short (.L_02005ac8 - .Ljtbl_02005ab8) / 2
    .short (.L_02005af8 - .Ljtbl_02005ab8) / 2
    .short (.L_02005b26 - .Ljtbl_02005ab8) / 2
    .short (.L_02005b58 - .Ljtbl_02005ab8) / 2
    .short (.L_02005b8a - .Ljtbl_02005ab8) / 2
    .short (.L_02005bce - .Ljtbl_02005ab8) / 2
    .short (.L_02005c1a - .Ljtbl_02005ab8) / 2
    .short (.L_02005c60 - .Ljtbl_02005ab8) / 2
.L_02005ac8:
    r0 = [r7 + 8]
    r0 &= 4294967287
    [r7 + 8] = r0
    r0 = [r7 + 0]
    r0 &= 4294967287
    [r7 + 0] = r0
    r5 = 10
    [sp+4] = r5
    r0 = 3
    call fn_02005940
    r0 = r6
    call fn_02005968
    r0 = r9
    r1 = r4
    call fn_0200599c
    r0 = [r7 + 8]
    r0 &= 4294967287
    [r7 + 8] = r0
    [r7 + 0] |= 8
    [sp+12] = r5
    goto .L_02005cb0
.L_02005af4:
    r4 = -1
    goto .L_02005cb0
.L_02005af8:
    r0 = [r7 + 8]
    r0 &= 4294967287
    [r7 + 8] = r0
    r0 = [r7 + 0]
    r0 &= 4294967287
    [r7 + 0] = r0
    r5 = 10
    [sp+16] = r5
    r0 = 11
    call fn_02005940
    r0 = r6
    call fn_02005968
    call fn_020059fa
    r0 = r9
    r1 = r4
    call fn_0200599c
    r0 = [r7 + 8]
    r0 &= 4294967287
    [r7 + 8] = r0
    [r7 + 0] |= 8
    [sp+20] = r5
    goto .L_02005cb0
.L_02005b26:
    r0 = [r7 + 8]
    r0 &= 4294967287
    [r7 + 8] = r0
    r0 = [r7 + 0]
    r0 &= 4294967287
    [r7 + 0] = r0
    r5 = 10
    [sp+48] = r5
    r0 = 59
    call fn_02005940
    r0 = r6
    call fn_02005968
    r0 = sp + 0
    r1 = 2
    call fn_0200599c
    r0 = r9
    r1 = r4
    call fn_0200599c
    r0 = [r7 + 8]
    r0 &= 4294967287
    [r7 + 8] = r0
    [r7 + 0] |= 8
    [sp+60] = r5
    goto .L_02005cb0
.L_02005b58:
    r0 = [r7 + 8]
    r0 &= 4294967287
    [r7 + 8] = r0
    r0 = [r7 + 0]
    r0 &= 4294967287
    [r7 + 0] = r0
    r5 = 10
    [sp+64] = r5
    r0 = 107
    call fn_02005940
    r0 = r6
    call fn_02005968
    r0 = sp + 0
    r1 = 4
    call fn_0200599c
    r0 = r9
    r1 = r4
    call fn_0200599c
    r0 = [r7 + 8]
    r0 &= 4294967287
    [r7 + 8] = r0
    [r7 + 0] |= 8
    [sp+56] = r5
    goto .L_02005cb0
.L_02005b8a:
    r0 = r6 >> 16
    b[sp] = r0
    r0 = r6 >> 8
    b[sp+1] = r0
    b[sp+2] = r6
    r0 = 0
    b[sp+3] = r0
    r0 = [r7 + 8]
    r0 &= 4294967287
    [r7 + 8] = r0
    r0 = [r7 + 0]
    r0 &= 4294967287
    [r7 + 0] = r0
    r5 = 10
    [sp+24] = r5
    r0 = 187
    call fn_02005940
    r0 = sp + 0
    r1 = 4
    call fn_02005a26
    r0 = r9
    r1 = r4
    call fn_0200599c
    r0 = [r7 + 8]
    r0 &= 4294967287
    [r7 + 8] = r0
    [r7 + 0] |= 8
    [sp+36] = r5
    goto .L_02005cb0
.L_02005bce:
    r0 = r6 >> 16
    b[sp] = r0
    r0 = r6 >> 8
    b[sp+1] = r0
    b[sp+2] = r6
    r0 = 0
    b[sp+3] = r0
    r0 = [r7 + 8]
    r0 &= 4294967287
    [r7 + 8] = r0
    r0 = [r7 + 0]
    r0 &= 4294967287
    [r7 + 0] = r0
    r5 = 10
    [sp+52] = r5
    r0 = 235
    call fn_02005940
    r6 = sp + 0
    r1 = 4
    r0 = r6
    call fn_02005a26
    r1 = 2
    r0 = r6
    call fn_0200599c
    r0 = r9
    r1 = r4
    call fn_0200599c
    r0 = [r7 + 8]
    r0 &= 4294967287
    [r7 + 8] = r0
    [r7 + 0] |= 8
    [sp+32] = r5
    goto .L_02005cb0
.L_02005c1a:
    r0 = r6 >> 16
    b[sp] = r0
    r0 = r6 >> 8
    b[sp+1] = r0
    b[sp+2] = r6
    r0 = 160
    b[sp+3] = r0
    r0 = [r7 + 8]
    r0 &= 4294967287
    [r7 + 8] = r0
    r0 = [r7 + 0]
    r0 &= 4294967287
    [r7 + 0] = r0
    r6 = 10
    [sp+40] = r6
    if (r3 == 0) goto .L_02005c46
    r0 = 187
    call fn_02005940
.L_02005c46:
    r0 = sp + 0
    r1 = 4
    call fn_02005a26
    r0 = r9
    r1 = r4
    call fn_0200599c
    r0 = [r7 + 8]
    r0 &= 4294967287
    [r7 + 8] = r0
    [r7 + 0] |= 8
    [sp+44] = r6
    goto .L_02005cb0
.L_02005c60:
    r0 = r6 >> 16
    b[sp] = r0
    r0 = r6 >> 8
    b[sp+1] = r0
    b[sp+2] = r6
    r0 = 160
    b[sp+3] = r0
    r0 = [r7 + 8]
    r0 &= 4294967287
    [r7 + 8] = r0
    r0 = [r7 + 0]
    r0 &= 4294967287
    [r7 + 0] = r0
    r8 = 10
    [sp+28] = r8
    if (r3 == 0) goto .L_02005c8e
    r0 = 235
    call fn_02005940
.L_02005c8e:
    r6 = sp + 0
    r1 = 4
    r0 = r6
    call fn_02005a26
    r1 = 2
    r0 = r6
    call fn_0200599c
    r0 = r9
    r1 = r4
    call fn_0200599c
    r0 = [r7 + 8]
    r0 &= 4294967287
    [r7 + 8] = r0
    [r7 + 0] |= 8
    [sp+8] = r8
.L_02005cb0:
    r0 = r4
    sp += 68
    {pc, r9-r4} = [sp++]
#endif /* REPLACE_fn_02005a90 */
#ifndef REPLACE_fn_02005cb6

/* sub_02005cb6 (jieli_data_code, jieli_sdk) @ 0x02005cb6 */
.globl fn_02005cb6
.type fn_02005cb6, @function
fn_02005cb6:
    [--sp] = {rets, r7-r4}
    r4 = r2
    r5 = r1
    r6 = r0
    call fn_02005904
    r2 = r4.l (u)
    r3 = 0
    r7 = 0
    r0 = r6
    r1 = r5
    call fn_02005a90
    r0 = 1
    call rom_sfc_resume
    r0 = g_ram_38b0
    b[r0 + 25] = r7
    r0 = 2032128
    r0 = [r0 + 0]
    r0 = 1988176
    [r0 + 0] = r7
    [r0 + 4] = r7
    [r0 + 8] = r7
    r0 = r0 + 244
    [r0 + 0] = r7
    [r0 + 4] = r7
    call fn_02005864
    r0 = r4
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_02005cb6 */
#ifndef REPLACE_fn_02005cfc

/* sub_02005cfc (jieli_data_code, jieli_sdk) @ 0x02005cfc */
.globl fn_02005cfc
.type fn_02005cfc, @function
fn_02005cfc:
    r1 = g_ram_3ea0
    r2 = [r1 + 404]
    r1 = [r1 + 408]
    r0 = r0 - r2
    r0 += r1
    rts
#endif /* REPLACE_fn_02005cfc */
#ifndef REPLACE_fn_02005d10

/* sub_02005d10 (jieli_data_code, jieli_sdk) @ 0x02005d10 */
.globl fn_02005d10
.type fn_02005d10, @function
fn_02005d10:
    [--sp] = {rets, r4}
    sp += -16
    r0 = 2032128
    r0 = [r0 + 0]
    r1 = uextra(r0, p:8, l:4)
    r3 = 1987328
    if (r1 == 6) goto .L_02005d52
    r0 = 0
    if (r1 != 7) goto .L_02005d78
    r0 = [r3 + 8]
    r0 &= 4294967287
    [r3 + 8] = r0
    r0 = [r3 + 0]
    r0 &= 4294967287
    [r3 + 0] = r0
    r4 = 10
    [sp] = r4
    r0 = 255
    call fn_02005940
    r0 = [r3 + 8]
    r0 &= 4294967287
    [r3 + 8] = r0
    [r3 + 0] |= 8
    [sp+8] = r4
    goto .L_02005d76
.L_02005d52:
    r0 = [r3 + 8]
    r0 &= 4294967287
    [r3 + 8] = r0
    r0 = [r3 + 0]
    r0 &= 4294967287
    [r3 + 0] = r0
    r4 = 10
    [sp+12] = r4
    r0 = 255
    call fn_02005940
    r0 = 255
    call fn_02005940
    r0 = [r3 + 8]
    r0 &= 4294967287
    [r3 + 8] = r0
    [r3 + 0] |= 8
    [sp+4] = r4
.L_02005d76:
    r0 = 1
.L_02005d78:
    sp += 16
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_02005d10 */
#ifndef REPLACE_fn_02005d7c

/* sub_02005d7c (jieli_data_code, jieli_sdk) @ 0x02005d7c */
.globl fn_02005d7c
.type fn_02005d7c, @function
fn_02005d7c:
    [--sp] = {rets, r7-r4}
    sp += -20
    call fn_02005904
    call fn_02005d10
    r5 = 1987328
    r1 = [r5 + 8]
    r1 &= 4294967287
    [r5 + 8] = r1
    r1 = [r5 + 0]
    r3 = r0
    r0 = r1 & 4294967287
    [r5 + 0] = r0
    r0 = 10
    [sp] = r0
    r0 = 159
    call fn_02005940
    r4 = g_ram_3ea0
    r6 = 0
    [r4 + 384] = r6
.L_02005dae:
    r7 = r6 + r4
    call fn_020059fa
    b[r7 + 356] = r0
    r1 = [r4 + 384]
    r0 |= r1
    r0 = r0 << 8
    r6 += 1
    [r4 + 384] = r0
    if (r6 != 3) goto .L_02005dae
    r0 = [r5 + 8]
    r0 &= 4294967287
    [r5 + 8] = r0
    [r5 + 0] |= 8
    r0 = 10
    [sp+4] = r0
    r1 = [r5 + 8]
    r1 &= 4294967287
    [r5 + 8] = r1
    r1 = [r5 + 0]
    r1 &= 4294967287
    [r5 + 0] = r1
    [sp+8] = r0
    r0 = 75
    call fn_02005940
    r0 = 0
    r6 = 0
    call fn_02005940
    r0 = 0
    call fn_02005940
    r0 = 0
    call fn_02005940
    r0 = 0
    call fn_02005940
.L_02005dfa:
    r7 = r6 + r4
    call fn_020059fa
    r6 += 1
    b[r7 + 359] = r0
    if (r6 != 16) goto .L_02005dfa
    r0 = [r5 + 8]
    r0 &= 4294967287
    [r5 + 8] = r0
    [r5 + 0] |= 8
    r0 = 10
    [sp+16] = r0
    if (r3 == 0) goto .L_02005e22
    r0 = sp + 12
    r1 = 0
    r2 = 1
    r3 = 1
    call fn_02005a90
.L_02005e22:
    r0 = [r4 + 384]
    r0 = r0 >> 8
    [r4 + 384] = r0
    r0 = 1
    call rom_sfc_resume
    r0 = g_ram_38b0
    r1 = 0
    b[r0 + 25] = r1
    r0 = r5 + 44800
    r0 = [r0 + 0]
    r0 = r5 + 848
    [r0 + 0] = r1
    [r0 + 4] = r1
    [r0 + 8] = r1
    r0 = r0 + 244
    [r0 + 0] = r1
    [r0 + 4] = r1
    call fn_02005864
    sp += 20
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_02005d7c */
#ifndef REPLACE_fn_02005e5a

/* sub_02005e5a (jieli_data_code, jieli_sdk) @ 0x02005e5a */
.globl fn_02005e5a
.type fn_02005e5a, @function
fn_02005e5a:
    [--sp] = {rets, r4}
    sp += -8
    r3 = 1987328
    r0 = [r3 + 8]
    r0 &= 4294967287
    [r3 + 8] = r0
    r0 = [r3 + 0]
    r0 &= 4294967287
    [r3 + 0] = r0
    r4 = 10
    [sp] = r4
    r0 = 6
    call fn_02005940
    r0 = [r3 + 8]
    r0 &= 4294967287
    [r3 + 8] = r0
    [r3 + 0] |= 8
    [sp+4] = r4
    sp += 8
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_02005e5a */
#ifndef REPLACE_fn_02005e88

/* sub_02005e88 (jieli_data_code, jieli_sdk) @ 0x02005e88 */
.globl fn_02005e88
.type fn_02005e88, @function
fn_02005e88:
    [--sp] = {rets, r5, r4}
    sp += -8
    r3 = 500000
    r4 = 1987328
    r5 = 10
.L_02005e9a:
    r0 = [r4 + 8]
    r0 &= 4294967287
    [r4 + 8] = r0
    r0 = [r4 + 0]
    r0 &= 4294967287
    [r4 + 0] = r0
    [sp] = r5
    r0 = 5
    call fn_02005940
    call fn_020059fa
    r1 = [r4 + 8]
    r1 &= 4294967287
    [r4 + 8] = r1
    [r4 + 0] |= 8
    r0 = r0 & 1
    r3 = r3 - r0
    [sp+4] = r5
    if (r3 == 0) goto .L_02005ec4
    if (r0 != 0) goto .L_02005e9a
.L_02005ec4:
    sp += 8
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_02005e88 */
#ifndef REPLACE_fn_02005ec8

/* sub_02005ec8 (jieli_data_code, jieli_sdk) @ 0x02005ec8 */
.globl fn_02005ec8
.type fn_02005ec8, @function
fn_02005ec8:
    [--sp] = {rets, r10-r4}
    sp += -12
    r5 = -1
    if (r0 == 200) goto .L_02005ee8
    if (r0 == 204) goto .L_02005ef0
    if (r0 != 201) goto .L_02005f9e
    r8 = 216
    r4 = 65536
    goto .L_02005ef6
.L_02005ee8:
    r8 = 32
    r4 = 4096
    goto .L_02005ef6
.L_02005ef0:
    r8 = 129
    r4 = 256
.L_02005ef6:
    r6 = g_ram_3ea0
    r0 = [r6 + 380]
    r2 = 0 - r4
    r7 = r2 & r1
    r0 &= r2
    if (r7 == r0) goto .L_02005f9e
    r0 = r7
    r1 = r4
    call fn_01e3426e
    if (r0 != 0) goto .L_02005f9e
    call fn_02005904
    call fn_02005d10
    r9 = r0
    call fn_02005e5a
    r5 = 1987328
    r0 = [r5 + 8]
    r0 &= 4294967287
    [r5 + 8] = r0
    r0 = [r5 + 0]
    r0 &= 4294967287
    [r5 + 0] = r0
    r10 = 10
    [sp] = r10
    r0 = r8
    call fn_02005940
    r0 = r7
    call fn_02005968
    r0 = [r5 + 8]
    r0 &= 4294967287
    [r5 + 8] = r0
    [r5 + 0] |= 8
    [sp+4] = r10
    r0 = [r6 + 404]
    r1 = [r6 + 408]
    r0 = r7 - r0
    r0 += r1
    r1 = r4
    call rom_sfc_drop_cache
    call fn_02005e88
    if (r9 == 0) goto .L_02005f70
    r0 = sp + 8
    r1 = 0
    r2 = 1
    r3 = 1
    call fn_02005a90
.L_02005f70:
    r0 = 1
    call rom_sfc_resume
    r0 = g_ram_38b0
    r5 = 0
    b[r0 + 25] = r5
    r0 = 2032128
    r0 = [r0 + 0]
    r0 = 1988176
    [r0 + 0] = r5
    [r0 + 4] = r5
    [r0 + 8] = r5
    r0 = r0 + 244
    [r0 + 0] = r5
    [r0 + 4] = r5
    call fn_02005864
.L_02005f9e:
    r0 = r5
    sp += 12
    {pc, r10-r4} = [sp++]
#endif /* REPLACE_fn_02005ec8 */
#ifndef REPLACE_fn_02005fa4

/* sub_02005fa4 (jieli_data_code, jieli_sdk) @ 0x02005fa4 */
.globl fn_02005fa4
.type fn_02005fa4, @function
fn_02005fa4:
    [--sp] = {rets, r5, r4}
    r4 = r1
    r5 = r0
    call fn_02005904
    r0 = g_ram_3ea0
    r1 = [r0 + 404]
    r0 = [r0 + 408]
    r1 = r5 - r1
    r0 += r1
    r1 = r4
    call rom_sfc_drop_cache
    r0 = 1
    call rom_sfc_resume
    r0 = g_ram_38b0
    r1 = 0
    b[r0 + 25] = r1
    r0 = 2032128
    r0 = [r0 + 0]
    r0 = 1988176
    [r0 + 0] = r1
    [r0 + 4] = r1
    [r0 + 8] = r1
    r0 = r0 + 244
    [r0 + 0] = r1
    [r0 + 4] = r1
    {rets, r5, r4} = [sp++]
    goto fn_02005864
#endif /* REPLACE_fn_02005fa4 */
#ifndef REPLACE_fn_02005ff4

/* sub_02005ff4 (jieli_data_code, jieli_sdk) @ 0x02005ff4 */
.globl fn_02005ff4
.type fn_02005ff4, @function
fn_02005ff4:
    [--sp] = {rets, r8-r4}
    sp += -12
    r4 = r2
    r5 = r1
    r7 = r0
    if (r4 == 0) goto .L_02006096
    call fn_02005904
    call fn_02005d10
    r8 = r0
    call fn_02005e5a
    r6 = 1987328
    r0 = [r6 + 8]
    r0 &= 4294967287
    [r6 + 8] = r0
    r0 = [r6 + 0]
    r0 &= 4294967287
    [r6 + 0] = r0
    r0 = 10
    [sp] = r0
    r0 = 2
    call fn_02005940
    r0 = r5
    call fn_02005968
    r3 = 0
.L_02006028:
    r0 = b[r7+r3] (u)
    call fn_02005940
    r3 += 1
    if (r4 != r3) goto .L_02006028
    r0 = [r6 + 8]
    r0 &= 4294967287
    [r6 + 8] = r0
    [r6 + 0] |= 8
    r0 = 10
    [sp+4] = r0
    r0 = g_ram_3ea0
    r1 = [r0 + 404]
    r0 = [r0 + 408]
    r1 = r5 - r1
    r0 += r1
    r1 = r4
    call rom_sfc_drop_cache
    call fn_02005e88
    if (r8 == 0) goto .L_0200606a
    r0 = sp + 8
    r1 = 0
    r2 = 1
    r3 = 1
    call fn_02005a90
.L_0200606a:
    r0 = 1
    call rom_sfc_resume
    r0 = g_ram_38b0
    r1 = 0
    b[r0 + 25] = r1
    r0 = r6 + 44800
    r0 = [r0 + 0]
    r0 = r6 + 848
    [r0 + 0] = r1
    [r0 + 4] = r1
    [r0 + 8] = r1
    r0 = r0 + 244
    [r0 + 0] = r1
    [r0 + 4] = r1
    call fn_02005864
.L_02006096:
    r0 = 0
    sp += 12
    {pc, r8-r4} = [sp++]
#endif /* REPLACE_fn_02005ff4 */
#ifndef REPLACE_fn_0200609c

/* sub_0200609c (jieli_data_code, jieli_sdk) @ 0x0200609c */
.globl fn_0200609c
.type fn_0200609c, @function
fn_0200609c:
    [--sp] = {rets, r5, r4}
    r5 = r1
    r4 = r0
    call fn_02005860
    csync
    csync
    r0 = 1770752
.L_020060b0:
    r1 = [r0 + 0]
    ifs (r1 > -1) goto .L_020060b0
    csync
    r0 = r0 + 57088
.L_020060bc:
    r1 = [r0 + 0]
    ifs (r1 > -1) goto .L_020060bc
    r0 = 2032128
.L_020060c8:
    r1 = [r0 + 0]
    ifs (r1 < 0) goto .L_020060c8
    r1 = [r0 + 0]
    r1 &= 4294967294
    [r0 + 0] = r1
    [r0 + 4] = r4
    r1 = [r0 + 0]
    r2 = r5 & 15
    r1 = r1 & 4279238655
    r1 <= insert(r2, p:20, l:4)
    [r0 + 0] = r1
    [r0 + 0] |= 1
    r0 = g_ram_5628
    h[r0 + 0] = r4
    {rets, r5, r4} = [sp++]
    goto fn_02005864
#endif /* REPLACE_fn_0200609c */
#ifndef REPLACE_fn_020060f8

/* sub_020060f8 (jieli_data_code, jieli_sdk) @ 0x020060f8 */
.globl fn_020060f8
.type fn_020060f8, @function
fn_020060f8:
    r1 = 1981952
    [r1 + 0] |= 4
    r1 = 1707948
    r1 = b[r1 + 0] (u)
    r2 = r0 / r1 (u)
    r1 = 2
    if (r2 > 2) goto .L_02006116
    r2 = 2
.L_02006116:
    r3 = r2 >> 8
    r0 = 1712097
    b[r0 + 4] = r3
    b[r0 + 3] = r2
    b[r0 + 2] = r1
    r1 = 88
    b[r0 + 1] = r1
    r1 = b[r0 + 0] (u)
    r1 |= 1
    b[r0 + 0] = r1
    r1 = b[r0 + 2] (u)
    r1 |= 16
    b[r0 + 2] = r1
    r1 = 1966080
    [r1 + 0] |= 4
.L_0200613c:
    r1 = b[r0 + 1] (s)
    ifs (r1 > -1) goto .L_0200613c
    r1 = 80
    b[r0 + 0] = r1
    b[r0 + 1] = r1
    rts
#endif /* REPLACE_fn_020060f8 */
#ifndef REPLACE_fn_0200614c

/* sub_0200614c (jieli_data_code, jieli_sdk) @ 0x0200614c */
.globl fn_0200614c
.type fn_0200614c, @function
fn_0200614c:
    [--sp] = {rets, r4}
    csync
    r0 = 1770752
.L_02006156:
    r1 = [r0 + 0]
    ifs (r1 > -1) goto .L_02006156
    csync
    r0 = r0 + 57088
.L_02006162:
    r1 = [r0 + 0]
    ifs (r1 > -1) goto .L_02006162
    r0 = 2032128
.L_0200616e:
    r1 = [r0 + 0]
    ifs (r1 < 0) goto .L_0200616e
    r1 = [r0 + 0]
    r1 &= 4294967294
    [r0 + 0] = r1
    r4 = 1987328
    r0 = [r4 + 12]
    r0 &= 4294967294
    [r4 + 12] = r0
    r0 = [r4 + 32]
    r0 &= 4294967294
    [r4 + 32] = r0
    r0 = [r4 + 16]
    r0 &= 4294967294
    [r4 + 16] = r0
    r0 = [r4 + 20]
    r0 &= 4294967294
    [r4 + 20] = r0
    [r4 + 8] |= 1
    r0 = [r4 + 12]
    r0 &= 4294967293
    [r4 + 12] = r0
    r0 = [r4 + 32]
    r0 &= 4294967293
    [r4 + 32] = r0
    r0 = [r4 + 16]
    r0 &= 4294967293
    [r4 + 16] = r0
    r0 = [r4 + 20]
    r0 &= 4294967293
    [r4 + 20] = r0
    [r4 + 8] |= 2
    r0 = [r4 + 12]
    r0 &= 4294967291
    [r4 + 12] = r0
    r0 = [r4 + 32]
    r0 &= 4294967291
    [r4 + 32] = r0
    r0 = [r4 + 16]
    r0 &= 4294967291
    [r4 + 16] = r0
    r0 = [r4 + 20]
    r0 &= 4294967291
    [r4 + 20] = r0
    [r4 + 8] |= 4
    r0 = [r4 + 12]
    r0 &= 4294967287
    [r4 + 12] = r0
    r0 = [r4 + 32]
    r0 &= 4294967287
    [r4 + 32] = r0
    r0 = [r4 + 20]
    r0 &= 4294967287
    [r4 + 20] = r0
    [r4 + 16] |= 8
    [r4 + 8] |= 8
    r0 = [r4 + 0]
    r0 &= 4294967279
    [r4 + 0] = r0
    r0 = [r4 + 8]
    r0 &= 4294967279
    [r4 + 8] = r0
    r0 = 100
    call fn_020060f8
    r0 = [r4 + 16]
    r0 &= 4294967287
    [r4 + 16] = r0
    [r4 + 8] |= 16
    r0 = [r4 + 16]
    r0 &= 4294967279
    [r4 + 16] = r0
    r0 = [r4 + 20]
    r0 &= 4294967279
    [r4 + 20] = r0
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_0200614c */
#ifndef REPLACE_fn_02006216

/* sub_02006216 (jieli_data_code, jieli_sdk) @ 0x02006216 */
.globl fn_02006216
.type fn_02006216, @function
fn_02006216:
    r0 = 1707948
    r0 = b[r0 + 0] (u)
    call fn_01e0ed78
    call fn_0200614c
    r0 = 1
    r1 = 1710288
    r2 = g_ram_38b0
    r3 = 0
    r4 = 8
.L_02006236:
    b[r1 + 0] = r0
    b[r1 + 1] = r0
    b[r1 + 2] = r0
    b[r1 + 3] = r0
    b[r1 + 4] = r0
    b[r2 + 27] = r3
    b[r1 + 1825] = r4
    b[r1 + 1834] = r4
    idle
    goto .L_02006236
#endif /* REPLACE_fn_02006216 */
#ifndef REPLACE_fn_0200624e

/* sub_0200624e (jieli_data_code, jieli_sdk) @ 0x0200624e */
.globl fn_0200624e
.type fn_0200624e, @function
fn_0200624e:
    r4 = r0
    r0 = 2
    call fn_01e005a8
    call fn_01e0ed78
    call fn_0200614c
    r2 = 0
    r0 = 1710097
    b[r0 + 5] = r2
    r9 = r0 + 129
    r3 = b[r9 + 0] (u)
    r3 &= 4294967287
    b[r9 + 0] = r3
    r3 = b[r0 + 0] (u)
    r3 &= 4294967294
    b[r0 + 0] = r3
    b[r0 + 2] = r2
    b[r0 + 3] = r2
    r2 = r0 + 49
    if (r4 != 1) goto .L_02006294
    r3 = b[r9 + 11] (u)
    r3 |= 64
    b[r9 + 11] = r3
    r3 = 4
    b[r2 + 0] = r3
.L_02006294:
    r3 = 1
    r4 = r0 + 191
    r8 = 168
    r6 = 255
    r10 = r0 + 86
    r5 = 1
.L_020062a4:
    b[r9 + 18] = r3
    b[r4 + 0] = r3
    b[r4 + 1] = r3
    b[r4 + 2] = r3
    b[r4 + 3] = r3
    b[r4 + 4] = r3
    r1 = b[r0 + 6] (u)
    r1 &= 4294967291
    b[r0 + 6] = r1
    b[r2 + 0] = r8
    b[r2 + 22] = r6
    b[r2 + 23] = r6
    b[r10 + 0] = r6
    b[r10 + 1] = r6
    r1 = b[r0 + 0] (u)
    r1 |= 64
    b[r0 + 0] = r1
    r1 = b[r2 + 7] (u)
    r1 |= 64
    r7 = r5.b0 (u)
    b[r2 + 7] = r1
    if (r7 < 101) goto .L_020062e6
    r1 = b[r9 + 14] (u)
    r1 = r1 | 48
    b[r9 + 14] = r1
.L_020062e6:
    r5 += 1
    goto .L_020062a4
#endif /* REPLACE_fn_0200624e */
#ifndef REPLACE_fn_020062ea

/* sub_020062ea (jieli_data_code, jieli_sdk) @ 0x020062ea */
.globl fn_020062ea
.type fn_020062ea, @function
fn_020062ea:
    rts
#endif /* REPLACE_fn_020062ea */
#ifndef REPLACE_fn_020062ec

/* sub_020062ec (jieli_data_code, jieli_sdk) @ 0x020062ec */
.globl fn_020062ec
.type fn_020062ec, @function
fn_020062ec:
    r0 = g_ram_5628
    r0 = h[r0 + 0] (u)
    r1 = 2032132
    [r1 + 0] = r0
    rts
#endif /* REPLACE_fn_020062ec */
#ifndef REPLACE_fn_020062fe

/* sub_020062fe (jieli_data_code, jieli_sdk) @ 0x020062fe */
.globl fn_020062fe
.type fn_020062fe, @function
fn_020062fe:
    r0 = g_ram_3a84
    r1 = [r0 + 0]
    r2 = 1967360
    [r2 + 4] = r1
    r1 = [r0 + 4]
    [r2 + 8] = r1
    r0 = [r0 + 8]
    [r2 + 0] = r0
    [r2 + 0] |= 16384
    r2 = fn_01e123f0
    r0 = 5
    r1 = 1
    goto fn_01e32d0c
#endif /* REPLACE_fn_020062fe */
#ifndef REPLACE_fn_02006328

/* sub_02006328 (jieli_data_code, jieli_sdk) @ 0x02006328 */
.globl fn_02006328
.type fn_02006328, @function
fn_02006328:
    r1 = 1967104
    [r1 + 0] = 16384
    [r1 + 4] = 0
    r0 = r0 << 2
    [r1 + 8] = r0
    [r1 + 0] = 17
.L_0200633e:
    r0 = [r1 + 0]
    r0 = r0.l (s)
    ifs (r0 > -1) goto .L_0200633e
    [r1 + 0] = 16384
    rts
#endif /* REPLACE_fn_02006328 */
#ifndef REPLACE_fn_0200634c

/* sub_0200634c (jieli_data_code, jieli_sdk) @ 0x0200634c */
.globl fn_0200634c
.type fn_0200634c, @function
fn_0200634c:
    [--sp] = {rets, r4}
    r1 = 1987328
    r2 = [r1 + 0]
    r3 = [r1 + 8]
    r3 &= 4294967293
    [r1 + 8] = r3
    r3 = r0 >> 7
    r4 = r2
    r4 <= insert(r3, p:1, l:1)
    [r1 + 0] = r4
    [r1 + 0] |= 1
    r3 = [r1 + 0]
    r3 &= 4294967294
    [r1 + 0] = r3
    r3 = r0 >> 6
    r4 = r2
    r4 <= insert(r3, p:1, l:1)
    [r1 + 0] = r4
    [r1 + 0] |= 1
    r3 = [r1 + 0]
    r3 &= 4294967294
    [r1 + 0] = r3
    r3 = r0 >> 5
    r4 = r2
    r4 <= insert(r3, p:1, l:1)
    [r1 + 0] = r4
    [r1 + 0] |= 1
    r3 = [r1 + 0]
    r3 &= 4294967294
    [r1 + 0] = r3
    r3 = r0 >> 4
    r4 = r2
    r4 <= insert(r3, p:1, l:1)
    [r1 + 0] = r4
    [r1 + 0] |= 1
    r3 = [r1 + 0]
    r3 &= 4294967294
    [r1 + 0] = r3
    r3 = r0 >> 3
    r4 = r2
    r4 <= insert(r3, p:1, l:1)
    [r1 + 0] = r4
    [r1 + 0] |= 1
    r3 = [r1 + 0]
    r3 &= 4294967294
    [r1 + 0] = r3
    r3 = r0 >> 2
    r4 = r2
    r4 <= insert(r3, p:1, l:1)
    [r1 + 0] = r4
    [r1 + 0] |= 1
    r3 = [r1 + 0]
    r3 &= 4294967294
    [r1 + 0] = r3
    r3 = r0 >> 1
    r4 = r2
    r4 <= insert(r3, p:1, l:1)
    [r1 + 0] = r4
    [r1 + 0] |= 1
    r3 = [r1 + 0]
    r3 &= 4294967294
    [r1 + 0] = r3
    r2 <= insert(r0, p:1, l:1)
    [r1 + 0] = r2
    [r1 + 0] |= 1
    r0 = [r1 + 0]
    r0 &= 4294967294
    [r1 + 0] = r0
    r0 = [r1 + 0]
    r0 &= 4294967293
    [r1 + 0] = r0
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_0200634c */
#ifndef REPLACE_fn_02006400

/* sub_02006400 (jieli_data_code, jieli_sdk) @ 0x02006400 */
.globl fn_02006400
.type fn_02006400, @function
fn_02006400:
    [--sp] = {rets, r5, r4}
    sp += -24
    r0 = 10
    r4 = 10
    call fn_02006328
    r5 = 1987328
    r0 = [r5 + 8]
    r0 &= 4294967287
    [r5 + 8] = r0
    r0 = [r5 + 0]
    r0 &= 4294967287
    [r5 + 0] = r0
    [sp] = r4
    r0 = 54
    call fn_0200634c
    r0 = [r5 + 8]
    r0 &= 4294967287
    [r5 + 8] = r0
    [r5 + 0] |= 8
    [sp+4] = r4
    r0 = 2
    call fn_02006328
    r0 = [r5 + 8]
    r0 &= 4294967287
    [r5 + 8] = r0
    r0 = [r5 + 0]
    r0 &= 4294967287
    [r5 + 0] = r0
    [sp+12] = r4
    r0 = 215
    call fn_0200634c
    r0 = [r5 + 8]
    r0 &= 4294967287
    [r5 + 8] = r0
    [r5 + 0] |= 8
    [sp+20] = r4
    r0 = 2
    call fn_02006328
    r0 = [r5 + 8]
    r0 &= 4294967287
    [r5 + 8] = r0
    r0 = [r5 + 0]
    r0 &= 4294967287
    [r5 + 0] = r0
    [sp+16] = r4
    r0 = 160
    call fn_0200634c
    r0 = [r5 + 8]
    r0 &= 4294967287
    [r5 + 8] = r0
    [r5 + 0] |= 8
    [sp+8] = r4
    r0 = 2
    call fn_02006328
    sp += 24
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_02006400 */
#ifndef REPLACE_fn_0200647a

/* sub_0200647a (jieli_data_code, jieli_sdk) @ 0x0200647a */
.globl fn_0200647a
.type fn_0200647a, @function
fn_0200647a:
    [--sp] = {rets, r5, r4}
    sp += -24
    r0 = 2
    call fn_02006328
    r4 = 1987328
    r0 = [r4 + 8]
    r0 &= 4294967287
    [r4 + 8] = r0
    r0 = [r4 + 0]
    r0 &= 4294967287
    [r4 + 0] = r0
    r5 = 10
    [sp] = r5
    r0 = 15
    call fn_0200634c
    r0 = 0
    call fn_0200634c
    r0 = 0
    call fn_0200634c
    r0 = 3
    call fn_0200634c
    r0 = 0
    call fn_0200634c
    r0 = [r4 + 8]
    r0 &= 4294967287
    [r4 + 8] = r0
    [r4 + 0] |= 8
    [sp+4] = r5
    r0 = 2
    call fn_02006328
    r0 = [r4 + 8]
    r0 &= 4294967287
    [r4 + 8] = r0
    r0 = [r4 + 0]
    r0 &= 4294967287
    [r4 + 0] = r0
    [sp+12] = r5
    r0 = 15
    call fn_0200634c
    r0 = 0
    call fn_0200634c
    r0 = 0
    call fn_0200634c
    r0 = 1
    call fn_0200634c
    r0 = 0
    call fn_0200634c
    r0 = [r4 + 8]
    r0 &= 4294967287
    [r4 + 8] = r0
    [r4 + 0] |= 8
    [sp+20] = r5
    r0 = 2
    call fn_02006328
    r0 = [r4 + 8]
    r0 &= 4294967287
    [r4 + 8] = r0
    r0 = [r4 + 0]
    r0 &= 4294967287
    [r4 + 0] = r0
    [sp+16] = r5
    r0 = 24
    call fn_0200634c
    r0 = [r4 + 8]
    r0 &= 4294967287
    [r4 + 8] = r0
    [r4 + 0] |= 8
    [sp+8] = r5
    r0 = 2
    call fn_02006328
    sp += 24
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_0200647a */
#ifndef REPLACE_fn_02006514

/* sub_02006514 (jieli_data_code, jieli_sdk) @ 0x02006514 */
.globl fn_02006514
.type fn_02006514, @function
fn_02006514:
    [--sp] = {rets, r5, r4}
    r0 = 1987328
    [r0 + 8] |= 4
    r1 = 8
.L_02006522:
    [r0 + 0] |= 1
    r3 = [r0 + 4]
    r4 = [r0 + 0]
    r5 = r2
    r2 = r4 & 4294967294
    [r0 + 0] = r2
    r2 = uextra(r3, p:2, l:1)
    r1 += -1
    r2 <= insert(r5, p:1, l:31)
    if ((r1 & 255) != 0) goto .L_02006522
    r0 = r2.b0 (u)
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_02006514 */
#ifndef REPLACE_fn_02006546

/* sub_02006546 (jieli_data_code, jieli_sdk) @ 0x02006546 */
.globl fn_02006546
.type fn_02006546, @function
fn_02006546:
    [--sp] = {rets, r9-r4}
    sp += -32
    call fn_02006400
    r0 = 2
    call fn_02006328
    r4 = 1987328
    r0 = [r4 + 8]
    r0 &= 4294967287
    [r4 + 8] = r0
    r0 = [r4 + 0]
    r0 &= 4294967287
    [r4 + 0] = r0
    r9 = 10
    [sp] = r9
    r0 = 15
    call fn_0200634c
    r0 = 0
    r6 = 0
    call fn_0200634c
    r0 = 0
    call fn_0200634c
    r0 = 3
    call fn_0200634c
    r0 = 64
    call fn_0200634c
    r0 = [r4 + 8]
    r0 &= 4294967287
    [r4 + 8] = r0
    [r4 + 0] |= 8
    [sp+4] = r9
    r0 = 2
    call fn_02006328
    r7 = 131071
    r8 = g_ram_0a36
    r5 = 1966080
.L_020065a0:
    r0 = [r4 + 8]
    r0 &= 4294967287
    [r4 + 8] = r0
    r0 = [r4 + 0]
    r0 &= 4294967287
    [r4 + 0] = r0
    [sp+12] = r9
    r0 = 6
    call fn_0200634c
    r0 = [r4 + 8]
    r0 &= 4294967287
    [r4 + 8] = r0
    [r4 + 0] |= 8
    [sp+16] = r9
    r0 = 2
    call fn_02006328
    r0 = [r4 + 8]
    r0 &= 4294967287
    [r4 + 8] = r0
    r0 = [r4 + 0]
    r0 &= 4294967287
    [r4 + 0] = r0
    [sp+24] = r9
    r0 = 2
    call fn_0200634c
    r0 = 0
    call fn_0200634c
    r0 = 0
    call fn_0200634c
    r0 = r6.b0 (u)
    call fn_0200634c
    r0 = b[r6+r8] (u)
    call fn_0200634c
    r0 = [r4 + 8]
    r0 &= 4294967287
    [r4 + 8] = r0
    [r4 + 0] |= 8
    [sp+28] = r9
    r0 = 2
    call fn_02006328
    r0 = [r4 + 8]
    r0 &= 4294967287
    [r4 + 8] = r0
    r0 = [r4 + 0]
    r0 &= 4294967287
    [r4 + 0] = r0
    [sp+20] = r9
    goto .L_0200661a
.L_02006610:
    r7 += -1
    if (r7 != 0) goto .L_0200661a
    [r5 + 0] |= 16
    r7 = 0
.L_0200661a:
    r0 = 5
    call fn_0200634c
    call fn_02006514
    if (r0 != 0) goto .L_02006610
    r0 = [r4 + 8]
    r0 &= 4294967287
    [r4 + 8] = r0
    [r4 + 0] |= 8
    [sp+8] = r9
    r0 = 2
    call fn_02006328
    r6 += 1
    if (r6 != 7) goto .L_020065a0
    call fn_0200647a
    sp += 32
    {pc, r9-r4} = [sp++]
#endif /* REPLACE_fn_02006546 */
#ifndef REPLACE_fn_02006640

/* sub_02006640 (jieli_data_code, jieli_sdk) @ 0x02006640 */
.globl fn_02006640
.type fn_02006640, @function
fn_02006640:
    [--sp] = {rets, r5, r4}
    sp += -16
    r0 = g_ram_3ea0
    r0 = [r0 + 384]
    r1 = 4288794093
    r0 += r1
    if (r0 > 1) goto .L_020066be
    r0 = 20
    call fn_02006328
    call fn_02006546
    call fn_02006400
    r4 = 1987328
    r0 = [r4 + 8]
    r0 &= 4294967287
    [r4 + 8] = r0
    r0 = [r4 + 0]
    r0 &= 4294967287
    [r4 + 0] = r0
    r5 = 10
    [sp] = r5
    r0 = 15
    call fn_0200634c
    r0 = 0
    call fn_0200634c
    r0 = 0
    call fn_0200634c
    r0 = 2
    call fn_0200634c
    r0 = 112
    call fn_0200634c
    r0 = [r4 + 8]
    r0 &= 4294967287
    [r4 + 8] = r0
    [r4 + 0] |= 8
    [sp+4] = r5
    r0 = 4
    call fn_02006328
    r0 = [r4 + 8]
    r0 &= 4294967287
    [r4 + 8] = r0
    r0 = [r4 + 0]
    r0 &= 4294967287
    [r4 + 0] = r0
    [sp+12] = r5
    r0 = 24
    call fn_0200634c
    r0 = [r4 + 8]
    r0 &= 4294967287
    [r4 + 8] = r0
    [r4 + 0] |= 8
    [sp+8] = r5
    r0 = 4
    call fn_02006328
.L_020066be:
    sp += 16
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_02006640 */
#ifndef REPLACE_fn_020066c2

/* sub_020066c2 (jieli_data_code, jieli_sdk) @ 0x020066c2 */
.globl fn_020066c2
.type fn_020066c2, @function
fn_020066c2:
    [--sp] = {rets, r4}
    r4 = g_ram_3ea0
    r0 = [r4 + 384]
    if (r0 != 0) goto .L_020066d8
    call fn_02005d7c
    r0 = [r4 + 384]
.L_020066d8:
    r1 = 4288794093
    r1 += r0
    r0 = 1
    if (r1 < 2) goto .L_020066e8
    r0 = 0
.L_020066e8:
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_020066c2 */
#ifndef REPLACE_fn_020066ea

/* sub_020066ea (jieli_data_code, jieli_sdk) @ 0x020066ea */
.globl fn_020066ea
.type fn_020066ea, @function
fn_020066ea:
    r1 = g_ram_3ea0
    r2 = [r1 + 404]
    r1 = [r1 + 408]
    r0 += r2
    r0 = r0 - r1
    rts
#endif /* REPLACE_fn_020066ea */
#ifndef REPLACE_fn_020066fe

/* sub_020066fe (jieli_data_code, jieli_sdk) @ 0x020066fe */
.globl fn_020066fe
.type fn_020066fe, @function
fn_020066fe:
    [--sp] = rets
    sp += -4
    r0 = sp + 0
    r1 = 0
    r2 = 1
    r3 = 1
    call fn_02005a90
    sp += 4
    pc = [sp++]
#endif /* REPLACE_fn_020066fe */
#ifndef REPLACE_fn_02006712

/* sub_02006712 (jieli_data_code, jieli_sdk) @ 0x02006712 */
.globl fn_02006712
.type fn_02006712, @function
fn_02006712:
    [--sp] = {rets, r4}
    r4 = r0
    r0 = 1
    call rom_sfc_resume
    r0 = g_ram_38b0
    b[r0 + 25] = r4
    r0 = 2032128
    r0 = [r0 + 0]
    r0 = 0
    r1 = 1988176
    [r1 + 0] = r0
    [r1 + 4] = r0
    [r1 + 8] = r0
    r1 = r1 + 244
    [r1 + 0] = r0
    [r1 + 4] = r0
    {rets, r4} = [sp++]
    goto fn_02005864
#endif /* REPLACE_fn_02006712 */
#ifndef REPLACE_fn_02006748

/* sub_02006748 (jieli_data_code, jieli_sdk) @ 0x02006748 */
.globl fn_02006748
.type fn_02006748, @function
fn_02006748:
    [--sp] = {rets, r4}
    sp += -8
    r4 = 1987328
    r0 = [r4 + 8]
    r0 &= 4294967287
    [r4 + 8] = r0
    r0 = [r4 + 0]
    r0 &= 4294967287
    [r4 + 0] = r0
    r0 = 10
    [sp] = r0
    r0 = 187
    call fn_0200634c
    r0 = [r4 + 0]
    r0 &= 4294967291
    [r4 + 0] = r0
    r0 = [r4 + 8]
    r0 &= 4294967291
    [r4 + 8] = r0
    r0 = [r4 + 0]
    r0 &= 4294967293
    [r4 + 0] = r0
    r0 = [r4 + 8]
    r0 &= 4294967293
    [r4 + 8] = r0
    r1 = [r4 + 0]
    r0 = 12
.L_02006782:
    r1 |= 1
    [r4 + 0] = r1
    r1 = [r4 + 0]
    r1 &= 4294967294
    [r4 + 0] = r1
    r1 = [r4 + 0]
    r0 += -1
    if ((r0 & 255) != 0) goto .L_02006782
    r0 = r1 & 4294967293
    [r4 + 0] = r0
    [r4 + 0] |= 4
    [r4 + 0] |= 1
    r0 = [r4 + 0]
    r0 &= 4294967294
    [r4 + 0] = r0
    [r4 + 0] |= 1
    r0 = [r4 + 0]
    r0 &= 4294967294
    [r4 + 0] = r0
    r0 = [r4 + 0]
    r0 &= 4294967293
    [r4 + 0] = r0
    r0 = [r4 + 0]
    r0 &= 4294967291
    [r4 + 0] = r0
    [r4 + 0] |= 1
    r0 = [r4 + 0]
    r0 &= 4294967294
    [r4 + 0] = r0
    [r4 + 0] |= 1
    r0 = [r4 + 0]
    r0 &= 4294967294
    [r4 + 0] = r0
    [r4 + 8] |= 4
    r0 = 8
.L_020067da:
    [r4 + 0] |= 1
    r1 = [r4 + 0]
    r1 &= 4294967294
    r0 += -1
    [r4 + 0] = r1
    if ((r0 & 255) != 0) goto .L_020067da
    r0 = [r4 + 8]
    r0 &= 4294967287
    [r4 + 8] = r0
    [r4 + 0] |= 8
    r0 = 10
    [sp+4] = r0
    sp += 8
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_02006748 */
#ifndef REPLACE_fn_020067fe

/* sub_020067fe (jieli_data_code, jieli_sdk) @ 0x020067fe */
.globl fn_020067fe
.type fn_020067fe, @function
fn_020067fe:
    [--sp] = {rets, r4}
    sp += -8
    r4 = 1987328
    r0 = [r4 + 8]
    r0 &= 4294967287
    [r4 + 8] = r0
    r0 = [r4 + 0]
    r0 &= 4294967287
    [r4 + 0] = r0
    r0 = 10
    [sp] = r0
    r0 = 235
    call fn_0200634c
    r0 = [r4 + 0]
    r0 &= 4294967291
    [r4 + 0] = r0
    r0 = [r4 + 8]
    r0 &= 4294967291
    [r4 + 8] = r0
    r0 = r4 + -512
    r1 = [r0 + 0]
    r1 &= 4294966783
    [r0 + 0] = r1
    r1 = [r0 + 8]
    r1 &= 4294966783
    [r0 + 8] = r1
    r1 = [r0 + 0]
    r1 &= 4294967039
    [r0 + 0] = r1
    r1 = [r0 + 8]
    r1 &= 4294967039
    [r0 + 8] = r1
    r1 = [r4 + 0]
    r1 &= 4294967293
    [r4 + 0] = r1
    r1 = [r4 + 8]
    r1 &= 4294967293
    [r4 + 8] = r1
    r2 = [r4 + 0]
    r1 = 6
.L_02006854:
    r2 |= 1
    [r4 + 0] = r2
    r2 = [r4 + 0]
    r2 &= 4294967294
    [r4 + 0] = r2
    r2 = [r4 + 0]
    r1 += -1
    if ((r1 & 255) != 0) goto .L_02006854
    r1 = r2 & 4294967293
    [r4 + 0] = r1
    [r4 + 0] |= 4
    r1 = [r0 + 0]
    r1 &= 4294966783
    [r0 + 0] = r1
    [r0 + 0] |= 256
    [r4 + 0] |= 1
    r1 = [r4 + 0]
    r1 &= 4294967294
    [r4 + 0] = r1
    r1 = [r4 + 0]
    r1 &= 4294967293
    [r4 + 0] = r1
    r1 = [r4 + 0]
    r1 &= 4294967291
    [r4 + 0] = r1
    r1 = [r0 + 0]
    r1 &= 4294966783
    [r0 + 0] = r1
    r1 = [r0 + 0]
    r1 &= 4294967039
    [r0 + 0] = r1
    [r4 + 0] |= 1
    r1 = [r4 + 0]
    r1 &= 4294967294
    [r4 + 0] = r1
    [r4 + 8] |= 4
    [r0 + 0] |= 512
    [r0 + 0] |= 256
    r0 = 8
.L_020068b6:
    [r4 + 0] |= 1
    r1 = [r4 + 0]
    r1 &= 4294967294
    r0 += -1
    [r4 + 0] = r1
    if ((r0 & 255) != 0) goto .L_020068b6
    r0 = [r4 + 8]
    r0 &= 4294967287
    [r4 + 8] = r0
    [r4 + 0] |= 8
    r0 = 10
    [sp+4] = r0
    sp += 8
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_020067fe */
#ifndef REPLACE_fn_020068da

/* sub_020068da (jieli_data_code, jieli_sdk) @ 0x020068da */
.globl fn_020068da
.type fn_020068da, @function
fn_020068da:
    sp += -8
    r0 = 1987328
    r1 = [r0 + 8]
    r1 &= 4294967287
    [r0 + 8] = r1
    r1 = [r0 + 0]
    r1 &= 4294967287
    [r0 + 0] = r1
    r1 = 10
    [sp] = r1
    [r0 + 0] |= 4
    r1 = [r0 + 8]
    r1 &= 4294967291
    [r0 + 8] = r1
    [r0 + 0] |= 2
    r1 = [r0 + 8]
    r1 &= 4294967293
    [r0 + 8] = r1
    r1 = 8
.L_02006908:
    [r0 + 0] |= 1
    r2 = [r0 + 0]
    r2 &= 4294967294
    r1 += -1
    [r0 + 0] = r2
    if ((r1 & 255) != 0) goto .L_02006908
    [r0 + 8] |= 4
    r1 = [r0 + 0]
    r1 &= 4294967293
    [r0 + 0] = r1
    r1 = [r0 + 8]
    r1 &= 4294967287
    [r0 + 8] = r1
    [r0 + 0] |= 8
    r0 = 10
    [sp+4] = r0
    sp += 8
    rts
#endif /* REPLACE_fn_020068da */
#ifndef REPLACE_fn_02006936

/* sub_02006936 (jieli_data_code, jieli_sdk) @ 0x02006936 */
.globl fn_02006936
.type fn_02006936, @function
fn_02006936:
    sp += -8
    r0 = 1987328
    r1 = [r0 + 8]
    r1 &= 4294967287
    [r0 + 8] = r1
    r1 = [r0 + 0]
    r1 &= 4294967287
    [r0 + 0] = r1
    r1 = 10
    [sp] = r1
    [r0 + 0] |= 4
    r1 = [r0 + 8]
    r1 &= 4294967291
    [r0 + 8] = r1
    r1 = r0 + -512
    [r1 + 0] |= 512
    r2 = [r1 + 8]
    r2 &= 4294966783
    [r1 + 8] = r2
    [r1 + 0] |= 256
    r2 = [r1 + 8]
    r2 &= 4294967039
    [r1 + 8] = r2
    [r0 + 0] |= 2
    r1 = [r0 + 8]
    r1 &= 4294967293
    [r0 + 8] = r1
    r1 = 2
.L_0200697c:
    [r0 + 0] |= 1
    r2 = [r0 + 0]
    r2 &= 4294967294
    r1 += -1
    [r0 + 0] = r2
    if ((r1 & 255) != 0) goto .L_0200697c
    [r0 + 8] |= 4
    r1 = [r0 + 0]
    r1 &= 4294967293
    [r0 + 0] = r1
    r1 = [r0 + 8]
    r1 &= 4294967287
    [r0 + 8] = r1
    [r0 + 0] |= 8
    r0 = 10
    [sp+4] = r0
    sp += 8
    rts
#endif /* REPLACE_fn_02006936 */
#ifndef REPLACE_fn_020069aa

/* sub_020069aa (jieli_data_code, jieli_sdk) @ 0x020069aa */
.globl fn_020069aa
.type fn_020069aa, @function
fn_020069aa:
    rts
#endif /* REPLACE_fn_020069aa */
#ifndef REPLACE_fn_020069ac

/* sub_020069ac (jieli_data_code, jieli_sdk) @ 0x020069ac */
.globl fn_020069ac
.type fn_020069ac, @function
fn_020069ac:
    [--sp] = {rets, r5, r4}
    sp += -12
    call fn_02005904
    call fn_02005d10
    r4 = 1987328
    r1 = [r4 + 8]
    r1 &= 4294967287
    [r4 + 8] = r1
    r1 = [r4 + 0]
    r3 = r0
    r0 = r1 & 4294967287
    [r4 + 0] = r0
    r5 = 10
    [sp] = r5
    r0 = 185
    call fn_02005940
    r0 = [r4 + 8]
    r0 &= 4294967287
    [r4 + 8] = r0
    [r4 + 0] |= 8
    [sp+4] = r5
    if (r3 == 0) goto .L_020069f2
    r0 = sp + 8
    r1 = 0
    r2 = 1
    r3 = 1
    call fn_02005a90
.L_020069f2:
    r0 = 1
    call rom_sfc_resume
    r0 = g_ram_38b0
    r1 = 0
    b[r0 + 25] = r1
    r0 = r4 + 44800
    r0 = [r0 + 0]
    r0 = r4 + 848
    [r0 + 0] = r1
    [r0 + 4] = r1
    [r0 + 8] = r1
    r0 = r0 + 244
    [r0 + 0] = r1
    [r0 + 4] = r1
    call fn_02005864
    sp += 12
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_020069ac */
#ifndef REPLACE_fn_02006a22

/* sub_02006a22 (jieli_data_code, jieli_sdk) @ 0x02006a22 */
.globl fn_02006a22
.type fn_02006a22, @function
fn_02006a22:
    [--sp] = {rets, r5, r4}
    sp += -12
    call fn_02005904
    call fn_02005d10
    r4 = 1987328
    r1 = [r4 + 8]
    r1 &= 4294967287
    [r4 + 8] = r1
    r1 = [r4 + 0]
    r3 = r0
    r0 = r1 & 4294967287
    [r4 + 0] = r0
    r5 = 10
    [sp] = r5
    r0 = 171
    call fn_02005940
    r0 = [r4 + 8]
    r0 &= 4294967287
    [r4 + 8] = r0
    [r4 + 0] |= 8
    [sp+4] = r5
    if (r3 == 0) goto .L_02006a68
    r0 = sp + 8
    r1 = 0
    r2 = 1
    r3 = 1
    call fn_02005a90
.L_02006a68:
    r0 = 1
    call rom_sfc_resume
    r0 = g_ram_38b0
    r1 = 0
    b[r0 + 25] = r1
    r0 = r4 + 44800
    r0 = [r0 + 0]
    r0 = r4 + 848
    [r0 + 0] = r1
    [r0 + 4] = r1
    [r0 + 8] = r1
    r0 = r0 + 244
    [r0 + 0] = r1
    [r0 + 4] = r1
    call fn_02005864
    sp += 12
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_02006a22 */
#ifndef REPLACE_fn_02006a98

/* sub_02006a98 (jieli_data_code, jieli_sdk) @ 0x02006a98 */
.globl fn_02006a98
.type fn_02006a98, @function
fn_02006a98:
    [--sp] = {rets, r4}
    sp += -8
    r3 = 1987328
    r0 = [r3 + 8]
    r0 &= 4294967287
    [r3 + 8] = r0
    r0 = [r3 + 0]
    r0 &= 4294967287
    [r3 + 0] = r0
    r4 = 10
    [sp] = r4
    r0 = 5
    call fn_02005940
    call fn_020059fa
    r1 = [r3 + 8]
    r1 &= 4294967287
    [r3 + 8] = r1
    [r3 + 0] |= 8
    r0 = r0 & 1
    [sp+4] = r4
    sp += 8
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_02006a98 */
#ifndef REPLACE_fn_02006ad0

/* sub_02006ad0 (jieli_data_code, jieli_sdk) @ 0x02006ad0 */
.globl fn_02006ad0
.type fn_02006ad0, @function
fn_02006ad0:
    [--sp] = {rets, r4}
    sp += -8
    r3 = 1987328
    r0 = [r3 + 8]
    r0 &= 4294967287
    [r3 + 8] = r0
    r0 = [r3 + 0]
    r0 &= 4294967287
    [r3 + 0] = r0
    r4 = 10
    [sp] = r4
    r0 = 122
    call fn_02005940
    r0 = [r3 + 8]
    r0 &= 4294967287
    [r3 + 8] = r0
    [r3 + 0] |= 8
    [sp+4] = r4
    sp += 8
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_02006ad0 */
#ifndef REPLACE_fn_02006b00

/* sub_02006b00 (jieli_data_code, jieli_sdk) @ 0x02006b00 */
.globl fn_02006b00
.type fn_02006b00, @function
fn_02006b00:
    [--sp] = {rets, r4}
    sp += -8
    r3 = 1987328
    r0 = [r3 + 8]
    r0 &= 4294967287
    [r3 + 8] = r0
    r0 = [r3 + 0]
    r0 &= 4294967287
    [r3 + 0] = r0
    r4 = 10
    [sp] = r4
    r0 = 117
    call fn_02005940
    r0 = [r3 + 8]
    r0 &= 4294967287
    [r3 + 8] = r0
    [r3 + 0] |= 8
    [sp+4] = r4
    sp += 8
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_02006b00 */
#ifndef REPLACE_fn_02006b30

/* sub_02006b30 (jieli_data_code, jieli_sdk) @ 0x02006b30 */
.globl fn_02006b30
.type fn_02006b30, @function
fn_02006b30:
    sp += -4
    [sp] = r0
    sp += 4
    rts
#endif /* REPLACE_fn_02006b30 */
#ifndef REPLACE_fn_02006b38

/* sub_02006b38 (jieli_data_code, jieli_sdk) @ 0x02006b38 */
.globl fn_02006b38
.type fn_02006b38, @function
fn_02006b38:
    sp += -4
    r1 = 1987328
    r2 = [r1 + 8]
    r2 &= 4294967287
    [r1 + 8] = r2
    r2 = [r1 + 0]
    r3 = r2 | 8
    r2 &= 4294967287
    if (r0 == 0) goto .L_02006b52
    r2 = r3
.L_02006b52:
    [r1 + 0] = r2
    r0 = 10
    [sp] = r0
    sp += 4
    rts
#endif /* REPLACE_fn_02006b38 */
#ifndef REPLACE_fn_02006b5c

/* sub_02006b5c (jieli_data_code, jieli_sdk) @ 0x02006b5c */
.globl fn_02006b5c
.type fn_02006b5c, @function
fn_02006b5c:
    csync
    r0 = 1973248
.L_02006b64:
    r1 = [r0 + 0]
    r1 = r1.l (s)
    ifs (r1 > -1) goto .L_02006b64
    [r0 + 0] |= 16384
    rts
#endif /* REPLACE_fn_02006b5c */
#ifndef REPLACE_fn_02006b72

/* sub_02006b72 (jieli_data_code, jieli_sdk) @ 0x02006b72 */
.globl fn_02006b72
.type fn_02006b72, @function
fn_02006b72:
    r2 = 1973248
    [r2 + 12] = r0
    [r2 + 16] = r1
    csync
.L_02006b7e:
    r0 = [r2 + 0]
    r0 = r0.l (s)
    ifs (r0 > -1) goto .L_02006b7e
    [r2 + 0] |= 16384
    rts
#endif /* REPLACE_fn_02006b72 */
#ifndef REPLACE_fn_02006b8c

/* sub_02006b8c (jieli_data_code, jieli_sdk) @ 0x02006b8c */
.globl fn_02006b8c
.type fn_02006b8c, @function
fn_02006b8c:
    r1 = 1973248
    [r1 + 8] = r0
    csync
.L_02006b96:
    r0 = [r1 + 0]
    r0 = r0.l (s)
    ifs (r0 > -1) goto .L_02006b96
    [r1 + 0] |= 16384
    rts
#endif /* REPLACE_fn_02006b8c */
#ifndef REPLACE_fn_02006ba4

/* sub_02006ba4 (jieli_data_code, jieli_sdk) @ 0x02006ba4 */
.globl fn_02006ba4
.type fn_02006ba4, @function
fn_02006ba4:
    r0 = 1973248
    r1 = [r0 + 0]
    r2 = g_ram_3ab0
    [r2 + 428] = r1
    r0 = [r0 + 256]
    [r2 + 432] = r0
    rts
#endif /* REPLACE_fn_02006ba4 */
#ifndef REPLACE_fn_02006bc0

/* sub_02006bc0 (jieli_data_code, jieli_sdk) @ 0x02006bc0 */
.globl fn_02006bc0
.type fn_02006bc0, @function
fn_02006bc0:
    r0 = g_ram_3ab0
    r1 = [r0 + 428]
    r2 = 1973248
    [r2 + 0] = r1
    r0 = [r0 + 432]
    r1 = r2 + 256
    [r1 + 0] = r0
    [r2 + 0] |= 16384
    [r1 + 0] |= 16384
    r0 = g_ram_4028
    r1 = [r0 + 12]
    r2 = [r0 + 0]
    r0 = [r0 + 16]
    r1 = r2 - r1
    r0 += r1
    r1 = 2032156
    [r1 + 4] = r0
    r0 = 33554431
    [r1 + 0] = r0
    rts
#endif /* REPLACE_fn_02006bc0 */
#ifndef REPLACE_fn_02006c06

/* sub_02006c06 (jieli_data_code, jieli_sdk) @ 0x02006c06 */
.globl fn_02006c06
.type fn_02006c06, @function
fn_02006c06:
    r0 = g_ram_3ab0
    r0 = [r0 + 24]
    rts
#endif /* REPLACE_fn_02006c06 */
#ifndef REPLACE_fn_02006c10

/* sub_02006c10 (jieli_data_code, jieli_sdk) @ 0x02006c10 */
.globl fn_02006c10
.type fn_02006c10, @function
fn_02006c10:
    [--sp] = {rets, r8-r4}
    r4 = 1972512
    r0 = [r4 + 0]
    if ((r0 & 1) != 0) goto .L_02006cc2
    [r4 + 0] |= 1
    r0 = g_ram_7020
    r6 = [r0 + 808]
    r8 = [r4 + 0]
    r0 = [r4 + 0]
    r1 = 1984
    r0 |= r1
    [r4 + 0] = r0
    r7 = [r4 + 4]
    [r4 + 4] |= 1048576
    r0 = [r4 + 0]
    r0 = [r4 + 0]
    r0 = r0 & 4294967267
    r0 |= 8
    [r4 + 0] = r0
    r0 = [r4 + 4]
    r0 = [r4 + 4]
    [r4 + 4] |= 2048
    [r4 + 4] |= 8
    r5 = r0 & 7
    if (r5 == 7) goto .L_02006c66
    if (r5 != 0) goto .L_02006c68
    r5 = 1
    goto .L_02006c68
.L_02006c66:
    r5 = 6
.L_02006c68:
    r0 = [r4 + 4]
    r1 = r5 + 7
    r0 = r0 >> 3
    r1 <= insert(r0, p:3, l:29)
    [r4 + 4] = r1
    r0 = 300
    call fn_020060f8
    r0 = [r4 + 4]
    r0 = r0 & 4294967288
    r0 |= r5
    [r4 + 4] = r0
    r0 = 300
    call fn_020060f8
    r0 = [r4 + 4]
    r1 = r5 + 1
    r0 = r0 >> 3
    r1 <= insert(r0, p:3, l:29)
    [r4 + 4] = r1
    r0 = 300
    call fn_020060f8
    r0 = [r4 + 4]
    r0 &= 4294965247
    [r4 + 4] = r0
    r0 = [r4 + 4]
    r0 &= 4294967287
    [r4 + 4] = r0
    r0 = 200
    call fn_020060f8
    [r4 + 4] = r7
    if (r6 == 0) goto .L_02006cbe
    r0 = r6.l (u)
    call fn_020060f8
.L_02006cbe:
    [r4 + 0] = r8
.L_02006cc2:
    r5 = r4 + 11744
    r0 = [r5 + 0]
    if ((r0 & 1) != 0) goto .L_02006ce4
    [r4 + 0] |= 33554432
    [r5 + 0] |= 1
    r0 = 10
    call fn_020060f8
    [r5 + 0] |= 2
    r0 = 200
    call fn_020060f8
.L_02006ce4:
    r0 = g_ram_3ab0
    r0 = [r0 + 0]
    r1 = r4 + -6424
    [r1 + 0] = r0
    r0 = [r1 + 8]
    r0 = r0 & 4294965503
    r0 = r0 | 1536
    [r1 + 8] = r0
    csync
    {pc, r8-r4} = [sp++]
#endif /* REPLACE_fn_02006c10 */
#ifndef REPLACE_fn_02006d02

/* sub_02006d02 (jieli_data_code, jieli_sdk) @ 0x02006d02 */
.globl fn_02006d02
.type fn_02006d02, @function
fn_02006d02:
    [--sp] = {rets, r15-r4}
    r8 = 1972512
    r0 = [r8 + 0]
    r10 = g_ram_38b0
    r14 = r8 + 14816
    r13 = r14 + 44800
    if ((r0 & 1) != 0) goto .L_02006db4
    r0 = 0
    call fn_020058ac
    csync
    r0 = [r14 + 12]
    b[r10 + 28] = r0
    r0 = [r14 + 32]
    b[r10 + 29] = r0
    r0 = [r14 + 16]
    b[r10 + 30] = r0
    r0 = [r14 + 20]
    b[r10 + 31] = r0
    r0 = [r14 + 0]
    b[r10 + 32] = r0
    r0 = [r14 + 8]
    b[r10 + 33] = r0
    r0 = [r14 + 16]
    r0 = r0 & 4294967264
    [r14 + 16] = r0
    r0 = [r14 + 20]
    r0 = r0 & 4294967264
    [r14 + 20] = r0
    r0 = [r14 + 0]
    r0 = r0 & 4294967264
    r0 |= 8
    [r14 + 0] = r0
    r0 = [r14 + 8]
    r0 = r0 & 4294967264
    r0 = r0 | 7
    [r14 + 8] = r0
    r0 = [r14 + 0]
    r0 = r0 & 4294967264
    [r14 + 0] = r0
    r0 = [r14 + 12]
    r0 = r0 & 4294967264
    [r14 + 12] = r0
    r0 = [r14 + 32]
    r0 = r0 & 4294967264
    [r14 + 32] = r0
    goto .L_02006dd6
.L_02006db4:
    csync
    r0 = 1770752
.L_02006dbc:
    r1 = [r0 + 0]
    ifs (r1 > -1) goto .L_02006dbc
    csync
    r0 = r0 + 57088
.L_02006dc8:
    r1 = [r0 + 0]
    ifs (r1 > -1) goto .L_02006dc8
.L_02006dce:
    r0 = [r13 + 0]
    ifs (r0 < 0) goto .L_02006dce
.L_02006dd6:
    r0 = 1712082
    r1 = b[r0 + 0] (u)
    r0 = b[r0 + 0] (u)
    r1 = r1 & 32
    r0 = r0 & 128
    r0 |= r1
    r11 = g_ram_7020
    b[r11 + 49] = r0
    r12 = 1966080
    [r12 + 0] |= 8
    r0 = [r11 + 28]
    r15 = 1707887
    r9 = r15 + 62
    r7 = r9 + 4164
    if (r0 != 1) goto .L_02006e44
    r0 = b[r7 + 0] (u)
    b[r10 + 27] = r0
    r0 = 1
    b[r7 + 0] = r0
    call fn_02005860
    r0 = 2
    b[r9 + 6] = r0
    r0 = 16
    b[r7 + 9] = r0
.L_02006e2a:
    csync
    r0 = b[r7 + 3] (u)
    if ((r0 & 16) == 0) goto .L_02006e2a
    r0 = b[r15 + 0] (u)
    if (r0 != 2) goto .L_02006e2a
    r0 = 16
    b[r7 + 2] = r0
    call fn_02005864
    goto .L_02006e56
.L_02006e44:
    r0 = b[r7 + 7] (u)
    r0 |= 4
    b[r7 + 7] = r0
    r0 = b[r7 + 0] (u)
    b[r10 + 27] = r0
    r0 = 1
    b[r7 + 0] = r0
    b[r7 + 9] = r0
.L_02006e56:
    csync
    [r12 + 0] |= 4
    csync
    r12 = 255
    r1 = r7 + -113
    r2 = 238
    r3 = 171
    r4 = 14
    r6 = 85
    r5 = r8 + 9444
.L_02006e70:
    b[r1 + 0] = r12
    b[r1 + 0] = r2
    b[r1 + 0] = r3
    b[r1 + 0] = r4
    b[r1 + 0] = r6
    r0 = [r5 + 0]
    if ((r0 & 1) == 0) goto .L_02006e70
.L_02006e82:
    r0 = b[r7 + 3] (u)
    if ((r0 & 1) == 0) goto .L_02006e82
    r4 = 1
    b[r7 + 2] = r4
    r0 = 8
    b[r7 + 0] = r0
    r0 = [r11 + 28]
    if (r0 != 1) goto .L_02006ebc
    call fn_02005860
    b[r9 + 6] = r4
    r0 = 16
    b[r7 + 9] = r0
.L_02006ea4:
    csync
    r0 = b[r7 + 3] (u)
    if ((r0 & 16) == 0) goto .L_02006ea4
    r0 = b[r15 + 0] (u)
    if (r0 != 1) goto .L_02006ea4
    r0 = 16
    b[r7 + 2] = r0
    call fn_02005864
.L_02006ebc:
    r1 = [r8 + 0]
    r0 = r7 + -1884
    if ((r1 & 1) != 0) goto .L_02006f3c
    r1 = [r14 + 28]
    r1 &= 4294967279
    [r14 + 28] = r1
    r1 = [r14 + 24]
    r1 &= 4294967279
    [r14 + 24] = r1
    r1 = b[r10 + 32] (u)
    [r14 + 0] = r1
    r1 = b[r10 + 33] (u)
    [r14 + 8] = r1
    r1 = b[r10 + 30] (u)
    [r14 + 16] = r1
    r1 = b[r10 + 31] (u)
    [r14 + 20] = r1
    r1 = b[r10 + 28] (u)
    [r14 + 12] = r1
    r1 = b[r10 + 29] (u)
    [r14 + 32] = r1
    r1 = -10
.L_02006f0e:
    r1 += 1
    nop
    if (r1 != 0) goto .L_02006f0e
    [r14 + 24] |= 16
    r1 = -10
.L_02006f1a:
    r1 += 1
    nop
    if (r1 != 0) goto .L_02006f1a
    [r14 + 28] |= 16
    r1 = b[r0 + 0] (u)
    r1 = r1 & 199
    b[r0 + 0] = r1
    r0 = b[r10 + 26] (u)
    b[r9 + 0] = r0
    call fn_02006c10
    call fn_02006640
    goto .L_02006f4e
.L_02006f3c:
    r1 = b[r0 + 0] (u)
    r1 = r1 & 199
    b[r0 + 0] = r1
    r0 = b[r10 + 26] (u)
    b[r9 + 0] = r0
    call fn_02006c10
.L_02006f4e:
    [r13 + 0] |= 1
    csync
    r4 = ro_01e390c0
    r5 = (fn_02006f80 - 0x02000000)
.L_02006f60:
    r1 = 32
    r0 = r4
    call rom_sfc_drop_cache
    r0 = r4
    r1 = r5
    call rom_strcmp
    if (r0 != 0) goto .L_02006f60
    {pc, r15-r4} = [sp++]
#endif /* REPLACE_fn_02006d02 */
    .byte 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
#ifndef REPLACE_fn_02006f80

/* sub_02006f80 (jieli_data_code, jieli_sdk) @ 0x02006f80 */
.globl fn_02006f80
.type fn_02006f80, @function
fn_02006f80:
    r6 = b[r6 + 6] (u)
    r1 = 54
    h[r7 + 44] = r0
    r0 = b[r7 + 23] (u)
    r7 = b[r2 + 23] (u)
    r2 = 87
    r0 = h[r7 + 46] (u)
    b[r5 + 22] = r7
    nop
    nop
    nop
    nop
    nop
    nop
    nop
    nop
.globl L_code_02006fa0
L_code_02006fa0:
    [--sp] = {ssp, usp, icfg, psr, rets, retx, rete, reti}
    [--sp] = {r15-r0}
    r0 = sp
    call fn_01e12496
.L_02006fb0:
    goto .L_02006fb0
#endif /* REPLACE_fn_02006f80 */
    .byte 0x00, 0x00
#ifndef REPLACE_fn_02006fb4

/* sub_02006fb4 (jieli_data_code, jieli_sdk) @ 0x02006fb4 */
.globl fn_02006fb4
.type fn_02006fb4, @function
fn_02006fb4:
    [--sp] = {rets, r6-r4}
    r5 = r0
    call fn_02005860
    r6 = g_ram_536d
    r4 = r6
.L_02006fc4:
    r0 = h[r4 + 31] (u)
    if (r0 == 0) goto .L_02006fde
    r0 = [r4 + 39]
    if (r0 == 0) goto .L_02006fde
    if (r5 == 0) goto fn_02006ff6
    r2 = 6
    r0 = r4
    r1 = r5
    call rom_memcmp
    if (r0 == 0) goto fn_02006ff6
.L_02006fde:
    r0 = r4 + 99
    r4 = r4 + 280
    r1 = r6 + 99
    if (r0 < r1) goto .L_02006fc4
    call fn_02005864
    r0 = 0
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_02006fb4 */
#ifndef REPLACE_fn_02006ff6

/* sub_02006ff6 (jieli_data_code, jieli_sdk) @ 0x02006ff6 */
.globl fn_02006ff6
.type fn_02006ff6, @function
fn_02006ff6:
    call fn_02005864
    r0 = r4 + -181
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_02006ff6 */
