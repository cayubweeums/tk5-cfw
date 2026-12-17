/* Phase 1 relocatable text2 TU 01 */
.section .text2.tu_01, "ax", @progbits
#ifndef REPLACE_fn_01e3cb88

/* sub_01e3cb88 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3cb88 */
.globl fn_01e3cb88
.type fn_01e3cb88, @function
fn_01e3cb88:
    [--sp] = {rets, r4}
    call fn_01e3b2fa
    r4 = g_ram_4e70
    r0 = [r4 + 0]
    r1 = g_ram_154c
    [r1 + 0] = r1
    [r1 + 4] = r1
    if (r0 == 0) goto .L_01e3cbc0
    r1 = [r0 + 4]
    if (r1 == 0) goto .L_01e3cbac
    r0 = 0
    call r1
    r0 = [r4 + 0]
.L_01e3cbac:
    r1 = [r0 + 8]
    if (r1 == 0) goto .L_01e3cbb4
    call r1
    r0 = [r4 + 0]
.L_01e3cbb4:
    r1 = [r0 + 16]
    if (r1 == 0) goto .L_01e3cbc0
    r0 = fn_01e3cd3e
    call r1
.L_01e3cbc0:
    {rets, r4} = [sp++]
    goto fn_01e3fca6
#endif /* REPLACE_fn_01e3cb88 */
#ifndef REPLACE_fn_01e3cbc6

/* tk5_algo_call_16e6a (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3cbc6 */
.globl fn_01e3cbc6
.type fn_01e3cbc6, @function
fn_01e3cbc6:
    [--sp] = {r3, r2}
    [--sp] = rets
    sp += -520
    b[sp+4] = r0
    r2 = sp + 524
    [sp] = r2
    r0 = sp + 4
    r0 |= 2
    call fn_01e15546
    r2 = r0
    ifs (r2 < 256) goto .L_01e3cbec
    call fn_0200587e
.L_01e3cbec:
    r0 = g_ram_4e70
    r0 = [r0 + 0]
    b[sp+5] = r2
    if (r0 == 0) goto .L_01e3cc0a
    r3 = [r0 + 24]
    if (r3 == 0) goto .L_01e3cc0a
    r0 = b[sp+5] (u)
    r2 = r0 + 2
    r1 = sp + 4
    r0 = 4
    call r3
.L_01e3cc0a:
    sp += 520
    {rets} = [sp++]
    sp += 8
    rts
#endif /* REPLACE_fn_01e3cbc6 */
#ifndef REPLACE_fn_01e3cc14

/* sub_01e3cc14 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3cc14 */
.globl fn_01e3cc14
.type fn_01e3cc14, @function
fn_01e3cc14:
    [--sp] = {r3, r2}
    [--sp] = {rets, r4}
    sp += -520
    r4 = r0
    r0 = 14
    b[sp+4] = r0
    r2 = sp + 528
    [sp] = r2
    r0 = sp + 4
    r0 += 5
    call fn_01e15546
    r2 = r0
    ifs (r2 < 256) goto .L_01e3cc3e
    call fn_0200587e
.L_01e3cc3e:
    r0 = r2 + 3
    b[sp+5] = r0
    r1 = 1
    r0 = g_ram_4e70
    r0 = [r0 + 0]
    b[sp+6] = r1
    b[sp+7] = r4
    r1 = r4 >> 8
    b[sp+8] = r1
    if (r0 == 0) goto .L_01e3cc6e
    r3 = [r0 + 24]
    if (r3 == 0) goto .L_01e3cc6e
    r0 = b[sp+5] (u)
    r2 = r0 + 2
    r1 = sp + 4
    r0 = 4
    call r3
.L_01e3cc6e:
    sp += 520
    {rets, r4} = [sp++]
    sp += 8
    rts
#endif /* REPLACE_fn_01e3cc14 */
#ifndef REPLACE_fn_01e3cc78

/* sub_01e3cc78 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3cc78 */
.globl fn_01e3cc78
.type fn_01e3cc78, @function
fn_01e3cc78:
    sp += -56
    call fn_01e3cb88
    r0 = sp + 0
    r4 = r0 + 4
    r6 = 4290772986
    r5 = g_ram_154c
    r7 = g_ram_1548
    r8 = g_ram_4e70
.L_01e3cc98:
    r1 = sp + 0
    r0 = 0
    r2 = 14
    call rom_os_taskq_pend
    if (r0 != 13) goto .L_01e3cc98
    r0 = [sp]
    r1 = r0 + r6
    if (r1 > 7) goto .L_01e3ccee
    tbb [r1]
.Ljtbl_01e3ccb0:
    .byte (.L_01e3ccca - .Ljtbl_01e3ccb0) / 2
    .byte (.L_01e3ccee - .Ljtbl_01e3ccb0) / 2
    .byte (.L_01e3ccb8 - .Ljtbl_01e3ccb0) / 2
    .byte (.L_01e3ccb8 - .Ljtbl_01e3ccb0) / 2
    .byte (.L_01e3ccb8 - .Ljtbl_01e3ccb0) / 2
    .byte (.L_01e3ccb8 - .Ljtbl_01e3ccb0) / 2
    .byte (.L_01e3ccc2 - .Ljtbl_01e3ccb0) / 2
    .byte (.L_01e3ccd2 - .Ljtbl_01e3ccb0) / 2
.L_01e3ccb8:
    r1 = [r7 + 0]
    if (r1 == 0) goto .L_01e3ccee
    call fn_01e033e6
    goto .L_01e3ccee
.L_01e3ccc2:
    r0 = [sp+4]
    call rom_os_sem_post
    goto .L_01e3ccee
.L_01e3ccca:
    r0 = r4
    call fn_01e420e0
    goto .L_01e3ccee
.L_01e3ccd2:
    r0 = [r8 + 0]
    r0 = [r0 + 12]
    call r0
    call fn_01e3fba4
    call fn_01e3c8a8
    r0 = [sp+4]
    call rom_os_sem_post
    r0 = 20
    call rom_os_time_dly
.L_01e3ccee:
    r0 = r5
    call fn_01e158aa
    goto .L_01e3cc98
#endif /* REPLACE_fn_01e3cc78 */
#ifndef REPLACE_fn_01e3ccf6

/* sub_01e3ccf6 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3ccf6 */
.globl fn_01e3ccf6
.type fn_01e3ccf6, @function
fn_01e3ccf6:
    r0 = 0
    rts
#endif /* REPLACE_fn_01e3ccf6 */
#ifndef REPLACE_fn_01e3ccfa

/* sub_01e3ccfa (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3ccfa */
.globl fn_01e3ccfa
.type fn_01e3ccfa, @function
fn_01e3ccfa:
    r0 = 0
    rts
#endif /* REPLACE_fn_01e3ccfa */
#ifndef REPLACE_fn_01e3ccfe

/* sub_01e3ccfe (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3ccfe */
.globl fn_01e3ccfe
.type fn_01e3ccfe, @function
fn_01e3ccfe:
    r0 = 0
    rts
#endif /* REPLACE_fn_01e3ccfe */
#ifndef REPLACE_fn_01e3cd02

/* sub_01e3cd02 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3cd02 */
.globl fn_01e3cd02
.type fn_01e3cd02, @function
fn_01e3cd02:
    [--sp] = rets
    r0 = ro_01e378b4
    r1 = 255
    r2 = 0
    r3 = 0
    call rom_os_taskq_post_type
    r0 = 0
    pc = [sp++]
#endif /* REPLACE_fn_01e3cd02 */
#ifndef REPLACE_fn_01e3cd18

/* sub_01e3cd18 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3cd18 */
.globl fn_01e3cd18
.type fn_01e3cd18, @function
fn_01e3cd18:
    rts
#endif /* REPLACE_fn_01e3cd18 */
#ifndef REPLACE_fn_01e3cd1a

/* sub_01e3cd1a (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3cd1a */
.globl fn_01e3cd1a
.type fn_01e3cd1a, @function
fn_01e3cd1a:
    r0 = 0
    rts
#endif /* REPLACE_fn_01e3cd1a */
#ifndef REPLACE_fn_01e3cd1e

/* sub_01e3cd1e (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3cd1e */
.globl fn_01e3cd1e
.type fn_01e3cd1e, @function
fn_01e3cd1e:
    r0 = 0
    rts
#endif /* REPLACE_fn_01e3cd1e */
#ifndef REPLACE_fn_01e3cd22

/* sub_01e3cd22 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3cd22 */
.globl fn_01e3cd22
.type fn_01e3cd22, @function
fn_01e3cd22:
    r1 = g_ram_4e74
    [r1 + 0] = r0
    rts
#endif /* REPLACE_fn_01e3cd22 */
#ifndef REPLACE_fn_01e3cd2c

/* sub_01e3cd2c (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3cd2c */
.globl fn_01e3cd2c
.type fn_01e3cd2c, @function
fn_01e3cd2c:
    r0 = 0
    rts
#endif /* REPLACE_fn_01e3cd2c */
#ifndef REPLACE_fn_01e3cd30

/* sub_01e3cd30 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3cd30 */
.globl fn_01e3cd30
.type fn_01e3cd30, @function
fn_01e3cd30:
    [--sp] = rets
    r0 = r0.b0 (u)
    r2 = r2.l (u)
    call fn_01e2f642
    r0 = 0
    pc = [sp++]
#endif /* REPLACE_fn_01e3cd30 */
#ifndef REPLACE_fn_01e3cd3e

/* sub_01e3cd3e (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3cd3e */
.globl fn_01e3cd3e
.type fn_01e3cd3e, @function
fn_01e3cd3e:
    [--sp] = {rets, r7-r4}
    r5 = r2
    r4 = r1
    if (r0 == 2) goto .L_01e3cd82
    if (r0 != 1) goto .L_01e3cd9a
    ifs (r5 < 255) goto .L_01e3cd56
    call fn_0200587e
.L_01e3cd56:
    r7 = g_ram_4e78
    r0 = [r7 + 8]
    r1 = r5 + 2
    call fn_01e156d8
    r6 = r0
    if (r6 == 0) goto .L_01e3cd9a
    h[r6 + 0] = r5
    r0 = r6 + 2
    r1 = r4
    r2 = r5
    call rom_memcpy
    r0 = r6
    call fn_01e157ba
    r0 = r7 + 24
    {rets, r7-r4} = [sp++]
    goto fn_01e157e4
.L_01e3cd82:
    r1 = 0
    r0 = r4
    call fn_01e157ac
    r0 = r0 & 4294905855
    call fn_01e3fd54
    if (r0 == 0) goto .L_01e3cd9a
    r0 = r4
    call fn_01e422c0
.L_01e3cd9a:
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e3cd3e */
/* embedded_rodata: rodata_btctrler_ptr_tbl_2 (0x01e3cd9c..0x01e3cdb4) */
.globl emb_01e3cd9c
emb_01e3cd9c:
    .long ro_01e37927
    .long fn_01e3f5fc
    .long fn_01e3f6d0
    .long fn_01e3f708
    .long fn_01e3f7e8
    .long fn_01e3f94c
#ifndef REPLACE_fn_01e3cdb4

/* sub_01e3cdb4 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3cdb4 */
.globl fn_01e3cdb4
.type fn_01e3cdb4, @function
fn_01e3cdb4:
    [--sp] = {rets, r4}
    r4 = r0
    r0 = [r4 + 20]
    if (r0 == 0) goto .L_01e3cdcc
    r1 = [r0 + 0]
    r2 = [r0 + 4]
    [r1 + 4] = r2
    [r2 + 0] = r1
    call fn_01e32b90
    [r4 + 20] = 0
.L_01e3cdcc:
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e3cdb4 */
#ifndef REPLACE_fn_01e3cdce

/* sub_01e3cdce (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3cdce */
.globl fn_01e3cdce
.type fn_01e3cdce, @function
fn_01e3cdce:
    [--sp] = {rets, r6-r4}
    r5 = r1
    r4 = r0
    call fn_02005860
    csync
    r0 = 1867816
    if (r5 == 0) goto .L_01e3ce1c
    r2 = r5 & 1
    r3 = [r0 + 4]
    r1 = r2 << r4
    r5 = 1
    r5 <<= r4
    r3 = r3 & ~r5
    r3 |= r1
    [r0 + 4] = r3
    r3 = r4 + 8
    r6 = [r0 + 4]
    r2 <<= r3
    r3 = 256
    r3 <<= r4
    r4 = r6 & ~r3
    r4 |= r2
    [r0 + 4] = r4
    r4 = [r0 + 36]
    r4 = r4 & ~r3
    r4 |= r2
    [r0 + 36] = r4
    r3 = ~r3
    r4 = ~r5
    goto .L_01e3ce2e
.L_01e3ce1c:
    r1 = 256
    r1 <<= r4
    r3 = ~r1
    r1 = 1
    r1 <<= r4
    r4 = ~r1
    r2 = 0
    r1 = 0
.L_01e3ce2e:
    r5 = [r0 + 0]
    r5 &= r4
    r5 |= r1
    [r0 + 0] = r5
    r5 = [r0 + 0]
    r3 &= r5
    r2 |= r3
    [r0 + 0] = r2
    r2 = [r0 + 36]
    r2 &= r4
    r1 |= r2
    [r0 + 36] = r1
    {rets, r6-r4} = [sp++]
    goto fn_02005864
#endif /* REPLACE_fn_01e3cdce */
#ifndef REPLACE_fn_01e3ce4c

/* sub_01e3ce4c (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3ce4c */
.globl fn_01e3ce4c
.type fn_01e3ce4c, @function
fn_01e3ce4c:
    [--sp] = {rets, r6-r4}
    r4 = r0
    call fn_02005860
    csync
    r5 = 1867804
    [r5 + 4] = 0
    csync
    r6 = g_ram_5204
    r0 = [r6 + 0]
    r0 = [r0 + 16]
    r0 = r4 - r0
    r1 = 28
    r0 = r0 / r1 (s)
    r0 = r0 << 4
    r1 = 2032
    r0 &= r1
    r1 = 14341
    r0 |= r1
    [r5 + 0] = r0
    call fn_02005864
.L_01e3ce88:
    r0 = [r5 + 28]
    if ((r0 & 2) != 0) goto .L_01e3ce88
    r0 = [r6 + 0]
    r0 = [r0 + 16]
    r0 = r4 - r0
    r1 = 28
    r0 = r0 / r1 (s)
    r0 = r0.b0 (u)
    r1 = 0
    {rets, r6-r4} = [sp++]
    goto fn_01e3cdce
#endif /* REPLACE_fn_01e3ce4c */
#ifndef REPLACE_fn_01e3cea2

/* sub_01e3cea2 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3cea2 */
.globl fn_01e3cea2
.type fn_01e3cea2, @function
fn_01e3cea2:
    [--sp] = {rets, r9-r4}
    r4 = r0
    r8 = 0
    r6 = 1867804
    r9 = g_ram_5204
    r5 = 28
    r7 = 0
.L_01e3ceb8:
    call fn_02005860
    csync
    [r6 + 4] = r8
    csync
    r0 = [r9 + 0]
    r0 = [r0 + 16]
    r0 = r4 - r0
    r0 = r0 / r5 (s)
    r0 = r0 << 4
    r0 = r0 & 4080
    r0 |= r7
    r0 = r0 | 5
    [r6 + 0] = r0
    call fn_02005864
    r7 = r7 + 1024
    if (r7 != 17408) goto .L_01e3ceb8
    {pc, r9-r4} = [sp++]
#endif /* REPLACE_fn_01e3cea2 */
#ifndef REPLACE_fn_01e3ceee

/* sub_01e3ceee (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3ceee */
.globl fn_01e3ceee
.type fn_01e3ceee, @function
fn_01e3ceee:
    if (r0 == 0) goto .L_01e3cef6
    r1 = 0
    b[r0 + 620] = r1
.L_01e3cef6:
    rts
#endif /* REPLACE_fn_01e3ceee */
#ifndef REPLACE_fn_01e3cef8

/* sub_01e3cef8 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3cef8 */
.globl fn_01e3cef8
.type fn_01e3cef8, @function
fn_01e3cef8:
    [--sp] = {rets, r9-r4}
    r4 = r0
    r0 = [r4 + 0]
    r8 = r2
    if (r0 == 0) goto .L_01e3cf06
    [r0 + 364] = r1
.L_01e3cf06:
    r0 = 625
    r7 = r1 / r0 (s)
    r5 = r7.l (u)
    call fn_02005860
    csync
    r6 = 1867804
    [r6 + 4] = r5
    csync
    r9 = g_ram_5204
    r0 = [r9 + 0]
    r0 = [r0 + 16]
    r0 = r4 - r0
    r5 = 28
    r0 = r0 / r5 (s)
    r0 = r0 << 4
    r0 = r0 & 3056
    r1 = 1029
    r0 |= r1
    [r6 + 0] = r0
    r0 = r7 >>> 16
    r1 = r8 << 15
    r7 = r1 | r0
    call fn_02005864
    call fn_02005860
    csync
    [r6 + 4] = r7
    csync
    r0 = [r9 + 0]
    r0 = [r0 + 16]
    r0 = r4 - r0
    r0 = r0 / r5 (s)
    r0 = r0 << 4
    r1 = 1008
    r0 &= r1
    r1 = 15365
    r0 |= r1
    [r6 + 0] = r0
    {rets, r9-r4} = [sp++]
    goto fn_02005864
#endif /* REPLACE_fn_01e3cef8 */
#ifndef REPLACE_fn_01e3cf7c

/* sub_01e3cf7c (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3cf7c */
.globl fn_01e3cf7c
.type fn_01e3cf7c, @function
fn_01e3cf7c:
    [--sp] = {rets, r5, r4}
    r3 = [r0 + 0]
    r4 = 625
    r1 = r1 * r4
    h[r3 + 34] = r1
    r5 = r1 >> 16
    h[r3 + 36] = r5
    r5 = 50
    h[r3 + 274] = r5
    [r3 + 336] = r1
    r1 = r2 * r4
    r2 = 0
    {rets, r5, r4} = [sp++]
    goto fn_01e3cef8
#endif /* REPLACE_fn_01e3cf7c */
#ifndef REPLACE_fn_01e3cf9e

/* sub_01e3cf9e (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3cf9e */
.globl fn_01e3cf9e
.type fn_01e3cf9e, @function
fn_01e3cf9e:
    [--sp] = {rets, r11-r4}
    r5 = r1
    r4 = r0
    call fn_02005860
    csync
    r7 = 0
    r6 = 1867804
    [r6 + 4] = r7
    csync
    r8 = g_ram_5204
    r0 = [r8 + 0]
    r0 = [r0 + 16]
    r0 = r4 - r0
    r11 = 28
    r0 = r0 / r11 (s)
    r0 = r0 << 4
    r1 = 1008
    r0 &= r1
    r1 = 7173
    r0 |= r1
    [r6 + 0] = r0
    call fn_02005864
    call fn_02005860
    csync
    [r6 + 4] = r7
    csync
    r0 = [r8 + 0]
    r0 = [r0 + 16]
    r0 = r4 - r0
    r0 = r0 / r11 (s)
    r0 = r0 << 4
    r0 = r0 & 4080
    r0 = r0 | 5
    [r6 + 0] = r0
    call fn_02005864
    call fn_02005860
    csync
    [r6 + 4] = r7
    csync
    r0 = [r8 + 0]
    r0 = [r0 + 16]
    r0 = r4 - r0
    r0 = r0 / r11 (s)
    r0 = r0 << 4
    r9 = 2032
    r0 = r0 & r9
    r10 = 14341
    r0 = r0 | r10
    r7 = r5 + -1
    [r6 + 0] = r0
    if (r5 != 0) goto .L_01e3d036
    r7 = 0
.L_01e3d036:
    r5 = r7.l (u)
    call fn_02005864
    call fn_02005860
    csync
    [r6 + 4] = r5
    csync
    r0 = [r8 + 0]
    r0 = [r0 + 16]
    r0 = r4 - r0
    r0 = r0 / r11 (s)
    r0 = r0 << 4
    r0 = r0 & 4080
    r0 = r0 | 5
    [r6 + 0] = r0
    r0 = r7 >> 16
    r5 = r0 | 32768
    call fn_02005864
    call fn_02005860
    csync
    [r6 + 4] = r5
    csync
    r0 = [r8 + 0]
    r0 = [r0 + 16]
    r0 = r4 - r0
    r0 = r0 / r11 (s)
    r0 = r0 << 4
    r0 = r0 & r9
    r0 = r0 | r10
    [r6 + 0] = r0
    {rets, r11-r4} = [sp++]
    goto fn_02005864
#endif /* REPLACE_fn_01e3cf9e */
#ifndef REPLACE_fn_01e3d090

/* sub_01e3d090 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3d090 */
.globl fn_01e3d090
.type fn_01e3d090, @function
fn_01e3d090:
    [--sp] = {rets, r5, r4}
    r2 = g_ram_5204
    r2 = [r2 + 0]
    r2 = [r2 + 16]
    r4 = r1
    r5 = r0
    r0 = r5 - r2
    r1 = 28
    r0 = r0 / r1 (s)
    r0 = r0.b0 (u)
    r1 = 1
    call fn_01e3cdce
    r0 = r5
    r1 = r4
    {rets, r5, r4} = [sp++]
    goto fn_01e3cf9e
#endif /* REPLACE_fn_01e3d090 */
#ifndef REPLACE_fn_01e3d0b6

/* sub_01e3d0b6 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3d0b6 */
.globl fn_01e3d0b6
.type fn_01e3d0b6, @function
fn_01e3d0b6:
    [--sp] = rets
    r2 = [r0 + 0]
    r3 = b[r2 + 344] (u)
    r3 &= 4294967294
    if (r3 == 2) goto .L_01e3d0cc
    r3 = 2
    b[r2 + 344] = r3
    call fn_01e3d090
.L_01e3d0cc:
    pc = [sp++]
#endif /* REPLACE_fn_01e3d0b6 */
#ifndef REPLACE_fn_01e3d0ce

/* tk5_algo_call_3d0ce (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3d0ce */
.globl fn_01e3d0ce
.type fn_01e3d0ce, @function
fn_01e3d0ce:
.globl tk5_algo_call_3d0ce
.set tk5_algo_call_3d0ce, fn_01e3d0ce
    [--sp] = {rets, r7-r4}
    r4 = r0
    r5 = [r4 + 0]
    if (r5 == 0) goto .L_01e3d1b0
    call fn_01e3cdb4
    r0 = r4
    call fn_01e3ce4c
    r6 = r5 + 384
    r0 = [r6 + 12]
    call fn_01e03574
    r0 = [r6 + 8]
    call fn_01e03574
    r5 = 0
    [r6 + 8] = r5
    [r6 + 12] = r5
    r0 = [r6 + 4]
    call fn_01e03574
    r0 = [r6 + 0]
    call fn_01e03574
    [r6 + 0] = r5
    [r6 + 4] = r5
    r0 = r6 + 32
    call fn_01e03576
    r0 = r6 + 24
    call fn_01e03576
    r0 = r6 + 16
    call fn_01e03576
    r0 = [r4 + 0]
    r6 = g_ram_5204
    if (r0 == 0) goto .L_01e3d150
    r0 = r4
    call fn_01e3cea2
    r0 = [r4 + 0]
    r0 = [r0 + 492]
    call fn_01e03596
    r0 = [r6 + 0]
    r1 = [r0 + 16]
    r1 = r4 - r1
    r2 = 28
    r1 = r1 / r2 (s)
    r1 = r1.b0 (u)
    h[r0+r1<<1] = r5
    r1 = b[r0 + 32] (u)
    r1 += -1
    b[r0 + 32] = r1
    r0 = [r4 + 0]
    call fn_01e3ceee
    [r4 + 0] = r5
.L_01e3d150:
    call fn_02005860
    csync
    r1 = [r6 + 0]
    r2 = r1
    r3 = 0
.L_01e3d15c:
    r0 = h[r2 ++= 2] (u)
    if (r0 == 0) goto .L_01e3d182
    r0 = [r1 + 16]
    r4 = [r0+r5]
    if (r4 == 0) goto .L_01e3d182
    r6 = r4 + 342
    r7 = b[r6 + 1] (u)
    r4 = r4 + 606
    if (r7 == 3) goto .L_01e3d17c
    if (r7 != 1) goto .L_01e3d182
.L_01e3d17c:
    r6 = b[r6 + 2] (u)
    if (r6 == 1) goto .L_01e3d18c
.L_01e3d182:
    r3 += 1
    r5 += 28
    if (r3 < 8) goto .L_01e3d15c
    goto .L_01e3d1ac
.L_01e3d18c:
    r2 = h[r4 + 2] (u)
    r3 = b[r4 + 11] (u)
    r1 = r2 + 48
    if (r3 == 0) goto .L_01e3d198
    r2 = r1
.L_01e3d198:
    r1 = h[r4 + 0] (u)
    r2 = r2.l (u)
    r4 = r0 + r5
    r0 = r4
    call fn_01e3cf7c
    r0 = [r4 + 0]
    r1 = h[r0 + 610] (u)
    r0 = r4
    call fn_01e3d0b6
.L_01e3d1ac:
    call fn_02005864
.L_01e3d1b0:
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e3d0ce */
#ifndef REPLACE_fn_01e3d1b2

/* sub_01e3d1b2 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3d1b2 */
.globl fn_01e3d1b2
.type fn_01e3d1b2, @function
fn_01e3d1b2:
    [--sp] = {rets, r6-r4}
    r4 = g_ram_5204
    r0 = [r4 + 0]
    if (r0 == 0) goto .L_01e3d202
    r5 = 0
    r6 = 0
    goto .L_01e3d1ca
.L_01e3d1c4:
    r0 = [r4 + 0]
    r5 += 28
    r6 += 2
.L_01e3d1ca:
    r1 = h[r0+r6] (u)
    if (r1 == 0) goto .L_01e3d1d6
    r0 = [r0 + 16]
    r0 += r5
    call fn_01e3d0ce
.L_01e3d1d6:
    if (r6 != 14) goto .L_01e3d1c4
    r5 = g_ram_3ab0
    r0 = [r5 + 72]
    if (r0 == 0) goto .L_01e3d1f2
    r1 = [r5 + 68]
    if (r1 == 0) goto .L_01e3d1f2
    call fn_01e035d4
    r0 = [r5 + 68]
    call fn_01e035d4
.L_01e3d1f2:
    r0 = [r4 + 0]
    call fn_01e32b90
    r0 = 0
    [r4 + 0] = r0
    r1 = 1867776
    [r1 + 0] = r0
.L_01e3d202:
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e3d1b2 */
#ifndef REPLACE_fn_01e3d204

/* sub_01e3d204 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3d204 */
.globl fn_01e3d204
.type fn_01e3d204, @function
fn_01e3d204:
    [--sp] = {rets, r5, r4}
    r4 = r0
    r1 = 1867776
    r2 = 92
    call rom_memcpy
    r0 = r4 + 92
    r2 = 2
    r1 = 1867804
    r3 = 16386
.L_01e3d222:
    [r1 + 0] = r2
    csync
    r5 = [r1 + 8]
    r2 = r2 + 1024
    h[r0 ++= 2] = r5
    if (r2 != r3) goto .L_01e3d222
    r0 = [r1 + 44]
    [r4 + 348] = r0
    r0 = g_ram_16d4
    [r0 + 0] = 0
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e3d204 */
#ifndef REPLACE_fn_01e3d246

/* sub_01e3d246 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3d246 */
.globl fn_01e3d246
.type fn_01e3d246, @function
fn_01e3d246:
    [--sp] = {rets, r7-r4}
    r4 = r0
    r0 = 1867776
    r2 = 92
    r1 = r4
    call rom_memcpy
    r0 = 1867804
    [r0 + 28] |= 1
    [r0 + 28] |= 4
    r1 = r4 + 92
    r2 = 0
    r3 = 5
    r5 = 16389
    r6 = r1
.L_01e3d272:
    if (r2 == 2) goto .L_01e3d282
    if (r2 == 9) goto .L_01e3d282
    r7 = h[r6 + 0] (u)
    [r0 + 4] = r7
    csync
    [r0 + 0] = r3
.L_01e3d282:
    r6 += 2
    r3 = r3 + 1024
    r2 += 1
    if (r3 != r5) goto .L_01e3d272
    r2 = h[r1 + 18] (u)
    r1 = h[r1 + 4] (u)
    r3 = r2 >> 7
    r1 = r1 & 65024
    r1 |= r3
    [r0 + 4] = r1
    csync
    r1 = 2053
    [r0 + 0] = r1
    r1 = r2 | 64
    [r0 + 4] = r1
    csync
    r1 = 9221
    [r0 + 0] = r1
    r0 = [r4 + 348]
    r1 = g_ram_16d4
    [r1 + 0] = r0
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e3d246 */
#ifndef REPLACE_fn_01e3d2c0

/* tk5_algo_obj_clamp_store_d2c0 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3d2c0 */
.globl fn_01e3d2c0
.type fn_01e3d2c0, @function
fn_01e3d2c0:
.globl tk5_algo_obj_clamp_store_d2c0
.set tk5_algo_obj_clamp_store_d2c0, fn_01e3d2c0
    [--sp] = {rets, r4}
    r2 = r0 + 468
    b[r2 + 3] = r1
    ifs (r1 < 0) goto .L_01e3d2d4
    r3 = 10
    ifs (r1 >= 11) goto .L_01e3d2d6
    goto .L_01e3d2da
.L_01e3d2d4:
    r3 = 0
.L_01e3d2d6:
    b[r2 + 3] = r3
    r1 = r3
.L_01e3d2da:
    r3 = g_ram_1148
    r4 = b[r3 + 3] (u)
    if (r4 == 255) goto .L_01e3d2f0
    ifs (r1 <= r4) goto .L_01e3d2f0
    b[r2 + 3] = r4
    r1 = r4
.L_01e3d2f0:
    r3 = h[r3 + 0] (u)
    r1 = r1.b0 (s)
    r3 = r3 >> 12
    ifs (r1 < r3) goto .L_01e3d2fc
    r1 = r3
.L_01e3d2fc:
    b[r2 + 3] = r1
    [r0 + 288] = r1
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e3d2c0 */
#ifndef REPLACE_fn_01e3d304

/* sub_01e3d304 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3d304 */
.globl fn_01e3d304
.type fn_01e3d304, @function
fn_01e3d304:
    [--sp] = rets
    r0 = g_ram_5204
    r0 = [r0 + 0]
    r0 = [r0 + 20]
    r1 = b[r0 + 620] (u)
    if (r1 == 0) goto .L_01e3d31a
    r1 = 10
    call fn_01e3d2c0
.L_01e3d31a:
    pc = [sp++]
#endif /* REPLACE_fn_01e3d304 */
#ifndef REPLACE_fn_01e3d31c

/* sub_01e3d31c (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3d31c */
.globl fn_01e3d31c
.type fn_01e3d31c, @function
fn_01e3d31c:
    [--sp] = {rets, r7-r4}
    r7 = 1899648
    [r7 + 0] |= 1
    r6 = 1867776
    [r6 + 0] = 1
    r0 = 4865
    [r6 + 52] = r0
    r0 += 1
    call fn_01e32b3a
    r4 = r0
    r0 = g_ram_5204
    [r0 + 0] = r4
    if (r4 != 0) goto .L_01e3d34c
    call fn_0200587e
.L_01e3d34c:
    r1 = 0
    r2 = 4866
    r0 = r4
    call rom_memset
    r0 = r4 + 36
    [r4 + 16] = r0
    r0 = r4 + 64
    [r4 + 20] = r0
    r0 = r4 + 688
    [r4 + 24] = r0
    r5 = r4 + 2777
    [r4 + 28] = r5
    [r7 + 4] = r4
    r1 = r4 + 4866
    [r7 + 64] = r1
    r1 = 2089
    call fn_01e15360
    r4 = g_ram_3ab0
    [r4 + 68] = r0
    r1 = 2089
    r0 = r5
    call fn_01e15360
    [r4 + 72] = r0
    r2 = fn_01e3ec7e
    r0 = 39
    r1 = 2
    call fn_01e32d0c
    r2 = fn_01e3f47a
    r0 = 38
    r1 = 2
    call fn_01e32d0c
    [r6 + 0] |= 8192
    [r6 + 0] |= 16384
    r0 = [r6 + 0]
    r0 &= 4294967279
    [r6 + 0] = r0
    r0 = [r6 + 8]
    r1 = -1024
    r0 &= r1
    r0 = r0 | 70
    [r6 + 8] = r0
    r0 = [r6 + 8]
    r0 = r0 & 4294903807
    r0 = r0 | 30720
    [r6 + 8] = r0
    r0 = [r6 + 12]
    r0 &= r1
    r0 = r0 | 70
    [r6 + 12] = r0
    r0 = [r6 + 16]
    r0 = r0 & 4294967040
    r0 = r0 | 62
    [r6 + 16] = r0
    r0 = [r6 + 16]
    r0 = r0 & 4294902015
    r0 = r0 | 15872
    [r6 + 16] = r0
    r0 = [r6 + 20]
    r0 = r0 & 4294967040
    r0 = r0 | 30
    [r6 + 20] = r0
    r0 = [r6 + 24]
    r0 = r0 & 4294967040
    r0 = r0 | 20
    [r6 + 24] = r0
    r0 = [r6 + 24]
    r0 = r0 & 4294902015
    r0 = r0 | 5120
    [r6 + 24] = r0
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e3d31c */
#ifndef REPLACE_fn_01e3d420

/* sub_01e3d420 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3d420 */
.globl fn_01e3d420
.type fn_01e3d420, @function
fn_01e3d420:
    [--sp] = rets
    r1 = r0 + 20
    r0 = 0
    call fn_01e15744
    r2 = r0
    if (r2 == 0) goto .L_01e3d438
    if ((r2 & 3) == 0) goto .L_01e3d438
    call fn_0200587e
.L_01e3d438:
    r0 = r2
    pc = [sp++]
#endif /* REPLACE_fn_01e3d420 */
#ifndef REPLACE_fn_01e3d43c

/* sub_01e3d43c (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3d43c */
.globl fn_01e3d43c
.type fn_01e3d43c, @function
fn_01e3d43c:
    [--sp] = rets
    r1 = g_ram_5204
    r1 = [r1 + 0]
    r2 = r0 - r1
    r0 = 65535
    if (r2 < r0) goto .L_01e3d456
    call fn_0200587e
.L_01e3d456:
    r0 = r2
    pc = [sp++]
#endif /* REPLACE_fn_01e3d43c */
#ifndef REPLACE_fn_01e3d45a

/* sub_01e3d45a (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3d45a */
.globl fn_01e3d45a
.type fn_01e3d45a, @function
fn_01e3d45a:
    [--sp] = {rets, r6-r4}
    r5 = r1
    r3 = r0
    r0 = b[r5 + 18] (u)
    r6 = [r3 + 0]
    r4 = r2
    if (r4 == 0) goto .L_01e3d476
    if (r0 == 0) goto .L_01e3d484
    r0 = r5 + 20
    call fn_01e3d43c
    h[r6 + 20] = r0
    r0 = b[r5 + 18] (u)
    r0 = r0 << 8
    goto .L_01e3d486
.L_01e3d476:
    if (r0 == 0) goto .L_01e3d4b2
    r0 = r5 + 20
    call fn_01e3d43c
    h[r6 + 18] = r0
    r0 = b[r5 + 18] (u)
    r0 = r0 << 8
    goto .L_01e3d4b4
.L_01e3d484:
    r0 = 0
.L_01e3d486:
    r1 = h[r5 + 16] (u)
    r2 = r1 & 15
    r1 = r1 >> 2
    r1 = r1 & 48
    r1 |= r2
    h[r6 + 24] = r1
    r1 = h[r6 + 28] (u)
    r2 = h[r5 + 16] (u)
    r1 = r1 & 4
    r0 |= r1
    r1 = r2 >> 6
    r1 = r1 & 8
    r0 |= r1
    r1 = uextra(r2, p:4, l:2)
    r0 |= r1
    h[r6 + 28] = r0
    goto .L_01e3d4de
.L_01e3d4b2:
    r0 = 0
.L_01e3d4b4:
    r1 = h[r5 + 16] (u)
    r2 = r1 & 15
    r1 = r1 >> 2
    r1 = r1 & 48
    r1 |= r2
    h[r6 + 22] = r1
    r1 = h[r6 + 26] (u)
    r2 = h[r5 + 16] (u)
    r1 = r1 & 4
    r0 |= r1
    r1 = r2 >> 6
    r1 = r1 & 8
    r0 |= r1
    r1 = uextra(r2, p:4, l:2)
    r0 |= r1
    h[r6 + 26] = r0
.L_01e3d4de:
    r0 = b[r3 + 24] (u)
    if (r0 == 0) goto .L_01e3d4f4
    if (r4 == 0) goto fn_01e3d4f6
    r0 = h[r6 + 28] (u)
    r1 = b[r3 + 16] (u)
    r0 &= 4294967279
    r1 = r1 << 4
    r1 = r1 & 16
    r0 |= r1
    h[r6 + 28] = r0
.L_01e3d4f4:
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e3d45a */
#ifndef REPLACE_fn_01e3d4f6

/* sub_01e3d4f6 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3d4f6 */
.globl fn_01e3d4f6
.type fn_01e3d4f6, @function
fn_01e3d4f6:
    r0 = h[r6 + 26] (u)
    r1 = b[r3 + 16] (u)
    r0 &= 4294967279
    r1 = r1 << 4
    r1 = r1 & 16
    r0 |= r1
    h[r6 + 26] = r0
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e3d4f6 */
#ifndef REPLACE_fn_01e3d508

/* sub_01e3d508 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3d508 */
.globl fn_01e3d508
.type fn_01e3d508, @function
fn_01e3d508:
    [--sp] = {rets, r14-r4}
    sp += -332
    r8 = r0
    r7 = [r0 + 0]
    r9 = r1
    r0 = r1 << 2
    r0 += r7
    r12 = r0 + 392
    r1 = [r12 + 0]
    r14 = r7 + 340
    if (r2 == 0) goto .L_01e3d6f4
    r11 = r7 + 424
    if (r1 == 0) goto .L_01e3d552
    r0 = [r11 + 60]
    if (r0 == 0) goto .L_01e3d53e
    r2 = [r0 + 8]
    if (r2 == 0) goto .L_01e3d53e
    r0 = [r11 + 56]
    call r2
    r1 = [r12 + 0]
.L_01e3d53e:
    r2 = [r1 + 12]
    if (r2 == 0) goto .L_01e3d54c
    r0 = [r11 + 56]
    call r2
    r1 = [r12 + 0]
.L_01e3d54c:
    r0 = r1
    call fn_01e03574
.L_01e3d552:
    r4 = r7 + 88
    r0 = h[r4 + 0] (u)
    if (r0 == 0) goto .L_01e3d6e8
    r0 = b[r7 + 509] (u)
    r6 = 0
    if (r0 != 0) goto .L_01e3d56c
    r0 = r14 + 68
    call fn_01e15788
    r6 = r0
.L_01e3d56c:
    if (r6 != 0) goto .L_01e3d57e
    r0 = b[r7 + 508] (u)
    if (r0 != 0) goto .L_01e3d57e
    r0 = r14 + 76
    call fn_01e15788
    r6 = r0
.L_01e3d57e:
    if (r6 == 0) goto .L_01e3d6e8
    r2 = [r14 + 76]
    r3 = r14 + 76
    r0 = 0
    r1 = 1
    if (r2 != r3) goto .L_01e3d592
    r1 = 0
.L_01e3d592:
    r2 = h[r6 + 16] (u)
    r2 &= 4294966783
    r2 <= insert(r1, p:9, l:1)
    h[r6 + 16] = r2
    [sp+328] = r0
    [sp+324] = r0
    [sp+320] = r0
    [sp+316] = r0
    r0 = sp + 28
    r1 = 0
    r2 = 275
    call rom_memset
    r0 = h[r6 + 16] (u)
    r0 = uextra(r0, p:4, l:2)
    b[sp+27] = r0
    r0 = b[r11 + 1] (u)
    if (r0 == 0) goto .L_01e3d6ae
    r0 = [r14 + 88]
    b[sp+303] = r0
    r1 = r0 >> 8
    b[sp+304] = r1
    r1 = r0 >> 16
    b[sp+305] = r1
    r0 = r0 >> 24
    b[sp+306] = r0
    r0 = b[r11 + 2] (u)
    b[sp+307] = r0
    r1 = b[r14 + 3] (u)
    if (r1 != 6) goto .L_01e3d5f8
    r0 |= 128
    b[sp+307] = r0
.L_01e3d5f8:
    r0 = b[r11 + 14] (u)
    r1 = b[r11 + 18] (u)
    r2 = b[r11 + 12] (u)
    r10 = b[r11 + 13] (u)
    r7 = b[r11 + 19] (u)
    r13 = b[r11 + 17] (u)
    r3 = b[r11 + 16] (u)
    r5 = b[r11 + 15] (u)
    b[sp+315] = r7
    b[sp+313] = r13
    b[sp+312] = r3
    b[sp+311] = r5
    b[sp+309] = r10
    b[sp+308] = r2
    r1 <= insert(r7, p:8, l:8)
    r3 <= insert(r1, p:16, l:16)
    r1 = r3 >> 16
    b[sp+314] = r1
    r0 <= insert(r5, p:8, l:8)
    r2 <= insert(r0, p:16, l:16)
    r0 = r2 >> 16
    b[sp+310] = r0
    r0 = b[r6 + 18] (u)
    r1 = 0
    [sp+20] = r1
    r1 = 4
    [sp+16] = r1
    r1 = sp + 316
    [sp+12] = r1
    r1 = sp + 28
    [sp+8] = r1
    [sp+4] = r0
    r10 = r6 + 20
    r0 = r14 + 104
    r1 = sp + 303
    r2 = sp + 27
    r3 = 1
    [sp] = r10
    call fn_01e158e2
    r0 = [r14 + 88]
    r0 += 1
    [r14 + 88] = r0
    if (r0 != -1) goto .L_01e3d68a
    call fn_0200587e
.L_01e3d68a:
    r5 = b[r6 + 18] (u)
    r1 = sp + 28
    r0 = r10
    r2 = r5
    call rom_memcpy
    r0 = [sp+316]
    r1 = r6 + r5
    b[r1 + 20] = r0
    r2 = r0 >> 24
    b[r1 + 23] = r2
    r2 = r0 >> 16
    b[r1 + 22] = r2
    r0 = r0 >> 8
    b[r1 + 21] = r0
    r0 = r5 + 4
    b[r6 + 18] = r0
.L_01e3d6ae:
    [r12 + 0] = r6
    r0 = r8
    r1 = r6
    r2 = r9
    call fn_01e3d45a
    r0 = h[r4 + 10] (u)
    r1 = h[r6 + 16] (u)
    r0 &= 4294967231
    r1 = r1 >> 3
    r1 = r1 & 64
    r2 = r1 | r0
    r1 = r4 + 12
    r0 = r4 + 13
    h[r4 + 10] = r2
    if (r9 != 0) goto .L_01e3d6d6
    r0 = r1
.L_01e3d6d6:
    r1 = b[r0 + 0] (u)
    r1 &= 4294967294
    b[r0 + 0] = r1
    r1 = [r6 + 8]
    if (r1 == 0) goto .L_01e3d71a
    r0 = [r11 + 56]
    call r1
    goto .L_01e3d71a
.L_01e3d6e8:
    r0 = h[r4 + 10] (u)
    r0 &= 4294967231
    h[r4 + 10] = r0
    [r12 + 0] = 0
    goto .L_01e3d71a
.L_01e3d6f4:
    if (r1 == 0) goto .L_01e3d71a
    r0 = h[r1 + 16] (u)
    if ((r0 & 512) != 0) goto .L_01e3d71a
    r3 = [r14 + 76]
    r4 = r14 + 76
    r2 = 1
    if (r3 != r4) goto .L_01e3d70c
    r2 = 0
.L_01e3d70c:
    r0 &= 4294966783
    r0 <= insert(r2, p:9, l:1)
    h[r1 + 16] = r0
    r0 = r8
    r2 = r9
    call fn_01e3d45a
.L_01e3d71a:
    sp += 332
    {pc, r14-r4} = [sp++]
#endif /* REPLACE_fn_01e3d508 */
#ifndef REPLACE_fn_01e3d71e

/* sub_01e3d71e (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3d71e */
.globl fn_01e3d71e
.type fn_01e3d71e, @function
fn_01e3d71e:
    [--sp] = {rets, r7-r4}
    sp += -4
    r4 = r0
    r7 = [r4 + 0]
    if (r7 == 0) goto .L_01e3d7ea
    r0 = b[r7 + 343] (u)
    r0 &= 4294967294
    if (r0 != 6) goto .L_01e3d7ea
    call fn_02005860
    csync
    csync
    r6 = r7 + 500
    r0 = [r6 + 0]
    if (r0 == 1) goto .L_01e3d7e6
    call fn_02005860
    csync
    r5 = 1
    [r6 + 0] = r5
    call fn_02005864
    call fn_02005864
    r0 = h[r7 + 14] (u)
    r1 = r7 + 100
    r2 = b[r1 + 0] (u)
    r0 = r0 & 1
    r3 = b[r1 + 1] (u)
    r2 = r2 << 1
    r2 = r2 & 2
    r0 |= r2
    r2 = r3 << 2
    r2 = r2 & 4
    r0 |= r2
    b[sp+2] = r0
    r2 = h[r7 + 14] (u)
    r3 = b[r1 + 0] (u)
    r2 = r2 & 1
    r1 = b[r1 + 1] (u)
    r3 = r3 << 1
    r3 = r3 & 2
    r2 |= r3
    r1 = r1 << 2
    r1 = r1 & 4
    r1 |= r2
    r0 ^= r1
    b[sp+3] = r1
    if (r0 > 7) goto .L_01e3d7a8
    r1 = 1
    r0 = r1 << r0
    if ((r0 & 138) != 0) goto .L_01e3d7aa
.L_01e3d7a8:
    r5 = 0
.L_01e3d7aa:
    r0 = sp + 2
    r0 |= r5
    r7 = b[r0 + 0] (u)
    r5 = r7 & 1
    r0 = r5 + 1
    r0 = r7 >> r0
    r2 = r0 & 1
    r0 = r4
    r1 = r5
    call fn_01e3d508
    r0 = 2
    if ((r7 & 1) == 0) goto .L_01e3d7cc
    r0 = 1
.L_01e3d7cc:
    r0 = r7 >> r0
    r2 = r0 & 1
    r1 = r5 ^ 1
    r0 = r4
    call fn_01e3d508
    call fn_02005860
    csync
    [r6 + 0] = 0
.L_01e3d7e6:
    call fn_02005864
.L_01e3d7ea:
    sp += 4
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e3d71e */
#ifndef REPLACE_fn_01e3d7ee

/* sub_01e3d7ee (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3d7ee */
.globl fn_01e3d7ee
.type fn_01e3d7ee, @function
fn_01e3d7ee:
    [--sp] = {rets, r9-r4}
    r4 = r0
    r0 = [r4 + 0]
    r1 = 1
    b[r0 + 348] = r1
    call fn_02005860
    csync
    r8 = g_ram_5204
    r0 = [r8 + 0]
    r0 = [r0 + 16]
    r0 = r4 - r0
    r9 = 28
    r0 = r0 / r9 (s)
    r0 = r0 << 4
    r7 = 2032
    r0 &= r7
    r1 = r7 + 18
    r0 |= r1
    r5 = r9 + 1867776
    [r5 + 0] = r0
    csync
    r0 = [r5 + 8]
    r1 = g_ram_f7ff
    r6 = r0 & r1
    call fn_02005864
    call fn_02005860
    csync
    [r5 + 4] = r6
    csync
    r0 = [r8 + 0]
    r0 = [r0 + 16]
    r0 = r4 - r0
    r0 = r0 / r9 (s)
    r0 = r0 << 4
    r0 &= r7
    r1 = r7 + 21
    r0 |= r1
    [r5 + 0] = r0
    {rets, r9-r4} = [sp++]
    goto fn_02005864
#endif /* REPLACE_fn_01e3d7ee */
#ifndef REPLACE_fn_01e3d85e

/* sub_01e3d85e (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3d85e */
.globl fn_01e3d85e
.type fn_01e3d85e, @function
fn_01e3d85e:
    [--sp] = {rets, r5, r4}
    r4 = r0
    r5 = [r4 + 0]
    call fn_02005860
    csync
    r0 = b[r5 + 347] (u)
    if (r0 == 0) goto .L_01e3d874
    r0 = r4
    call fn_01e3d7ee
.L_01e3d874:
    {rets, r5, r4} = [sp++]
    goto fn_02005864
#endif /* REPLACE_fn_01e3d85e */
#ifndef REPLACE_fn_01e3d87a

/* sub_01e3d87a (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3d87a */
.globl fn_01e3d87a
.type fn_01e3d87a, @function
fn_01e3d87a:
    [--sp] = {rets, r11-r4}
    r4 = r0
    r6 = [r4 + 0]
    r0 = h[r6 + 498] (u)
    r5 = [sp+40]
    r8 = r3
    r10 = r2
    r11 = r1
    ifs (r0 >= r5) goto .L_01e3d894
    call fn_0200587e
.L_01e3d894:
    r9 = [sp+36]
    r0 = 27
    call fn_01e3d420
    r7 = r0
    if (r7 != 0) goto .L_01e3d8a6
    call fn_0200587e
    r7 = 0
.L_01e3d8a6:
    r1 = 0
    r2 = 20
    r0 = r7
    call rom_memset
    [r7 + 8] = r11
    [r7 + 12] = r10
    r0 = r8 << 4
    r0 = r0 & 48
    h[r7 + 16] = r0
    b[r7 + 18] = r5
    r0 = r7 + 20
    r1 = r9
    r2 = r5
    call rom_memcpy
    r5 = r6 + 326
    r0 = r5 + 82
    r1 = r7
    call fn_01e1576e
    r0 = h[r5 + 0] (u)
    r1 = r0 & 4294959359
    r1 = r1 | 7680
    h[r5 + 0] = r1
    if ((r0 & 8192) != 0) goto .L_01e3d8f6
    r0 = 30
    h[r6 + 96] = r0
    h[r6 + 94] = r0
.L_01e3d8f6:
    r0 = r4
    call fn_01e3d71e
    r0 = h[r5 + 26] (u)
    if (r0 > 1) goto .L_01e3d904
    r0 = 2
    h[r5 + 26] = r0
.L_01e3d904:
    r0 = r4
    {rets, r11-r4} = [sp++]
    goto fn_01e3d85e
#endif /* REPLACE_fn_01e3d87a */
#ifndef REPLACE_fn_01e3d90a

/* sub_01e3d90a (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3d90a */
.globl fn_01e3d90a
.type fn_01e3d90a, @function
fn_01e3d90a:
    [--sp] = {rets, r5, r4}
    r5 = r0
    r0 = h[r5 + 6] (u)
    r4 = r2
    r0 |= 8
    h[r5 + 6] = r0
    r0 = 1
    if (r1 != 0) goto .L_01e3d91c
    r0 = 0
.L_01e3d91c:
    b[r5 + 368] = r0
    r0 = r5 + 369
    r2 = 6
    r1 = r4
    call rom_memcpy
    r0 = b[r4 + 1] (u)
    r1 = b[r4 + 0] (u)
    r1 <= insert(r0, p:8, l:24)
    r0 = r5 + 82
    h[r0 + 0] = r1
    r1 = b[r4 + 3] (u)
    r2 = b[r4 + 2] (u)
    r2 <= insert(r1, p:8, l:24)
    h[r0 + 2] = r2
    r1 = b[r4 + 5] (u)
    r2 = b[r4 + 4] (u)
    r2 <= insert(r1, p:8, l:24)
    h[r0 + 4] = r2
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e3d90a */
#ifndef REPLACE_fn_01e3d950

/* sub_01e3d950 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3d950 */
.globl fn_01e3d950
.type fn_01e3d950, @function
fn_01e3d950:
    [--sp] = {rets, r5, r4}
    r4 = r2
    r5 = r0
    r0 = 1
    if (r1 != 0) goto .L_01e3d95c
    r0 = 0
.L_01e3d95c:
    b[r5 + 375] = r0
    r0 = r5 + 376
    r2 = 6
    r1 = r4
    call rom_memcpy
    r0 = b[r4 + 1] (u)
    r1 = b[r4 + 0] (u)
    r1 <= insert(r0, p:8, l:24)
    r0 = r5 + 76
    h[r0 + 0] = r1
    r1 = b[r4 + 3] (u)
    r2 = b[r4 + 2] (u)
    r2 <= insert(r1, p:8, l:24)
    h[r0 + 2] = r2
    r1 = b[r4 + 5] (u)
    r2 = b[r4 + 4] (u)
    r2 <= insert(r1, p:8, l:24)
    h[r0 + 4] = r2
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e3d950 */
#ifndef REPLACE_fn_01e3d990

/* sub_01e3d990 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3d990 */
.globl fn_01e3d990
.type fn_01e3d990, @function
fn_01e3d990:
    [--sp] = {rets, r10-r4}
    r8 = 0
    r9 = 1
    r10 = 0
    r4 = 0
.L_01e3d99a:
    r2 = r4 << 1
    r7 = r2 + 2
    r6 = r4
.L_01e3d9a0:
    ifs (r4 >= 37) goto fn_01e3d9ea
    if (r4 == 0) goto .L_01e3d9ae
    if (r4 != 11) goto .L_01e3d9b0
    r10 = 2
    goto .L_01e3d9b0
.L_01e3d9ae:
    r10 = 0
.L_01e3d9b0:
    r3 = r0 + r4
    b[r3 + 104] = r6
    r2 = r10 + r7
    b[r3 + 184] = r2
    r3 = r4 & 7
    r5 = r4 >>> 3
    r5 = b[r1+r5] (u)
    r3 = r9 << r3
    r6 += 1
    r7 += 2
    r4 += 1
    if ((r5 & r3) == 0) goto .L_01e3d9a0
    r3 = r0 + r8
    r5 = r6 + -1
    b[r3 + 144] = r5
    b[r3 + 224] = r2
    r8 += 1
    goto .L_01e3d99a
#endif /* REPLACE_fn_01e3d990 */
#ifndef REPLACE_fn_01e3d9ea

/* sub_01e3d9ea (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3d9ea */
.globl fn_01e3d9ea
.type fn_01e3d9ea, @function
fn_01e3d9ea:
    r3 = r0 + 141
    r4 = 0
    r5 = 37
    r2 = ro_01e39156
.L_01e3d9f8:
    r6 = b[r4+r2] (u)
    r7 = r3 + r4
    b[r7 + 0] = r5
    b[r7 + 80] = r6
    b[r7 + 40] = r5
    b[r7 + 120] = r6
    r4 += 1
    r5 += 1
    if (r4 != 3) goto .L_01e3d9f8
    r2 = b[r1 + 1] (u)
    r3 = b[r1 + 0] (u)
    r3 <= insert(r2, p:8, l:24)
    h[r0 + 46] = r3
    r2 = b[r1 + 3] (u)
    r3 = b[r1 + 2] (u)
    r3 <= insert(r2, p:8, l:24)
    h[r0 + 48] = r3
    r1 = b[r1 + 4] (u)
    r1 = r1 & 31
    r1 <= insert(r8, p:5, l:27)
    h[r0 + 50] = r1
    r1 = h[r0 + 46] (u)
    r2 = r0 + 600
    h[r2 + 0] = r1
    r1 = h[r0 + 48] (u)
    h[r2 + 2] = r1
    r0 = h[r0 + 50] (u)
    h[r2 + 4] = r0
    {pc, r10-r4} = [sp++]
#endif /* REPLACE_fn_01e3d9ea */
#ifndef REPLACE_fn_01e3da46

/* sub_01e3da46 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3da46 */
.globl fn_01e3da46
.type fn_01e3da46, @function
fn_01e3da46:
    [--sp] = {rets, r5, r4}
    r4 = r0
    r0 = [r4 + 0]
    r0 = r0 + 342
    b[r0 + 1] = r1
    h[r0 + 8] = r3
    b[r0 + 5] = r2
    r5 = 0
    b[r0 + 6] = r5
    r0 = r1 << 12
    r1 = r2 << 11
    r0 |= r1
    r5 = r0 | r3
    call fn_02005860
    csync
    r0 = 1867804
    [r0 + 4] = r5
    csync
    r1 = g_ram_5204
    r1 = [r1 + 0]
    r1 = [r1 + 16]
    r1 = r4 - r1
    r2 = 28
    r1 = r1 / r2 (s)
    r1 = r1 << 4
    r2 = 2032
    r1 &= r2
    r2 += 21
    r1 |= r2
    [r0 + 0] = r1
    {rets, r5, r4} = [sp++]
    goto fn_02005864
#endif /* REPLACE_fn_01e3da46 */
#ifndef REPLACE_fn_01e3da9a

/* sub_01e3da9a (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3da9a */
.globl fn_01e3da9a
.type fn_01e3da9a, @function
fn_01e3da9a:
    [--sp] = {rets, r7-r4}
    r5 = r1
    r4 = r0
    r7 = g_ram_5204
    r6 = 1867804
    if (r5 == 0) goto .L_01e3dabe
    call fn_02005860
    csync
    r0 = r5 | 32768
    [r6 + 4] = r0
    csync
    goto .L_01e3daca
.L_01e3dabe:
    call fn_02005860
    csync
    [r6 + 4] = 0
    csync
.L_01e3daca:
    r0 = [r7 + 0]
    r0 = [r0 + 16]
    r0 = r4 - r0
    r1 = 28
    r0 = r0 / r1 (s)
    r0 = r0 << 4
    r0 = r0 & 4080
    r1 = 4101
    r0 |= r1
    [r6 + 0] = r0
    {rets, r7-r4} = [sp++]
    goto fn_02005864
#endif /* REPLACE_fn_01e3da9a */
#ifndef REPLACE_fn_01e3daea

/* tk5_algo_obj_method_call (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3daea */
.globl fn_01e3daea
.type fn_01e3daea, @function
fn_01e3daea:
.globl tk5_algo_obj_method_call
.set tk5_algo_obj_method_call, fn_01e3daea
    [--sp] = {r3, r2}
    [--sp] = {rets, r14-r4}
    sp += -4
    r5 = r0
    r0 = sp + 52
    [sp] = r0
    if (r1 > 23) goto .L_01e3e148
    r4 = [r5 + 0]
    r3 = r1 << 1
    r9 = g_ram_5204
    r10 = 1867776
    r7 = r4 + 64
    r13 = r4 + 272
    r11 = r4 + 340
    r0 = r4 + 424
    r2 = r4 + 496
    r6 = r4 + 596
    tbh [r3]
.Ljtbl_01e3db22:
    .short (.L_01e3db52 - .Ljtbl_01e3db22) / 2
    .short (.L_01e3db94 - .Ljtbl_01e3db22) / 2
    .short (.L_01e3dba8 - .Ljtbl_01e3db22) / 2
    .short (.L_01e3dbbe - .Ljtbl_01e3db22) / 2
    .short (.L_01e3dbd4 - .Ljtbl_01e3db22) / 2
    .short (.L_01e3dc38 - .Ljtbl_01e3db22) / 2
    .short (.L_01e3dc58 - .Ljtbl_01e3db22) / 2
    .short (.L_01e3dd8e - .Ljtbl_01e3db22) / 2
    .short (.L_01e3ddd4 - .Ljtbl_01e3db22) / 2
    .short (.L_01e3dde2 - .Ljtbl_01e3db22) / 2
    .short (.L_01e3de34 - .Ljtbl_01e3db22) / 2
    .short (.L_01e3de4e - .Ljtbl_01e3db22) / 2
    .short (.L_01e3e148 - .Ljtbl_01e3db22) / 2
    .short (.L_01e3de68 - .Ljtbl_01e3db22) / 2
    .short (.L_01e3e148 - .Ljtbl_01e3db22) / 2
    .short (.L_01e3deb2 - .Ljtbl_01e3db22) / 2
    .short (.L_01e3e148 - .Ljtbl_01e3db22) / 2
    .short (.L_01e3debe - .Ljtbl_01e3db22) / 2
    .short (.L_01e3deca - .Ljtbl_01e3db22) / 2
    .short (.L_01e3ded6 - .Ljtbl_01e3db22) / 2
    .short (.L_01e3def2 - .Ljtbl_01e3db22) / 2
    .short (.L_01e3df10 - .Ljtbl_01e3db22) / 2
    .short (.L_01e3df30 - .Ljtbl_01e3db22) / 2
    .short (.L_01e3df52 - .Ljtbl_01e3db22) / 2
.L_01e3db52:
    r1 = [sp]
    r2 = r1 + 4
    [sp] = r2
    r1 = [r1 + 0]
    r2 = b[r1 + 2] (u)
    r3 = b[r1 + 6] (u)
    r4 = b[r1 + 0] (u)
    r8 = b[r1 + 1] (u)
    r6 = b[r1 + 7] (u)
    r7 = b[r1 + 5] (u)
    r5 = b[r1 + 4] (u)
    r1 = b[r1 + 3] (u)
    b[r0 + 19] = r6
    b[r0 + 17] = r7
    b[r0 + 16] = r5
    b[r0 + 15] = r1
    b[r0 + 13] = r8
    b[r0 + 12] = r4
    r3 <= insert(r6, p:8, l:8)
    r5 <= insert(r3, p:16, l:16)
    r3 = r5 >> 16
    b[r0 + 18] = r3
    r2 <= insert(r1, p:8, l:8)
    r4 <= insert(r2, p:16, l:16)
    r1 = r4 >> 16
    b[r0 + 14] = r1
    goto .L_01e3e148
.L_01e3db94:
    r0 = [sp]
    r1 = r0 + 4
    [sp] = r1
    r1 = [r0 + 0]
    r0 = r11 + 104
    r2 = 16
    call rom_memcpy
    goto .L_01e3e148
.L_01e3dba8:
    r0 = [sp]
    r1 = r0 + 4
    [sp] = r1
    r2 = [sp]
    r1 = b[r0 + 0] (u)
    r0 = r2 + 4
    [sp] = r0
    r2 = [r2 + 0]
    r0 = r4
    call fn_01e3d90a
    goto .L_01e3e148
.L_01e3dbbe:
    r0 = [sp]
    r1 = r0 + 4
    [sp] = r1
    r2 = [sp]
    r1 = b[r0 + 0] (u)
    r0 = r2 + 4
    [sp] = r0
    r2 = [r2 + 0]
    r0 = r4
    call fn_01e3d950
    goto .L_01e3e148
.L_01e3dbd4:
    r0 = [sp]
    r1 = r0 + 4
    [sp] = r1
    r1 = [sp]
    r4 = [r0 + 0]
    r0 = r1 + 4
    [sp] = r0
    r6 = [r1 + 0]
    call fn_02005860
    csync
    [r10 + 32] = r4
    csync
    r0 = [r9 + 0]
    r0 = [r0 + 16]
    r0 = r5 - r0
    r1 = 28
    r0 = r0 / r1 (s)
    r0 = r0 << 4
    r0 = r0 & 3056
    r1 = 5125
    r0 |= r1
    [r10 + 28] = r0
    call fn_02005864
    h[r11 + 16] = r4
    r0 = r6 + 1
    b[r11 + 15] = r0
    r0 = h[r13 + 54] (u)
    r1 = r0 & 4294959359
    r1 = r1 | 7680
    h[r13 + 54] = r1
    if ((r0 & 8192) != 0) goto .L_01e3e148
    r0 = 30
    h[r7 + 32] = r0
    h[r7 + 30] = r0
    goto .L_01e3e148
.L_01e3dc38:
    r0 = [sp]
    r1 = r0 + 4
    [sp] = r1
    r1 = [sp]
    r0 = [r0 + 0]
    r2 = r1 + 4
    [sp] = r2
    r1 = [r1 + 0]
    h[r4 + 34] = r1
    r2 = r1 >> 16
    h[r4 + 36] = r2
    h[r13 + 2] = r0
    [r13 + 64] = r1
    goto .L_01e3e148
.L_01e3dc58:
    r0 = [sp]
    r1 = r0 + 4
    [sp] = r1
    r8 = [r0 + 0]
    r0 = g_ram_16cc
    [r0 + 0] = r4
    r0 = h[r13 + 54] (u)
    r1 = r0 & 4294959359
    r1 = r1 | 7168
    h[r13 + 54] = r1
    if ((r0 & 8192) != 0) goto .L_01e3dc84
    r0 = 28
    h[r7 + 32] = r0
    h[r7 + 30] = r0
.L_01e3dc84:
    r0 = 32768
    h[r4 + 0] = r0
    r0 = h[r4 + 14] (u)
    r0 &= 4294967293
    h[r4 + 14] = r0
    r12 = 0
    h[r4 + 16] = r12
    r1 = 0
    r0 = r8
    call fn_01e157ac
    h[r4 + 10] = r0
    r1 = 2
    r0 = r8
    call fn_01e157ac
    h[r4 + 12] = r0
    r0 = r8 + 4
    r1 = 0
    call fn_01e157ac
    h[r7 + 4] = r0
    r0 = b[r8 + 6] (u)
    h[r7 + 6] = r0
    r0 = h[r4 + 8] (u)
    r0 |= 4
    h[r4 + 8] = r0
    r0 = h[r4 + 8] (u)
    r0 &= 4294966783
    h[r4 + 8] = r0
    r0 = h[r4 + 8] (u)
    r0 = r0 | 3072
    h[r4 + 8] = r0
    r0 = h[r4 + 8] (u)
    r0 |= 4096
    h[r4 + 8] = r0
    r0 = h[r7 + 34] (u)
    r0 = r0 & 4294967247
    r0 |= 16
    h[r7 + 34] = r0
    r0 = r4 + 100
    r1 = b[r0 + 0] (u)
    r1 |= 1
    b[r0 + 0] = r1
    r1 = b[r0 + 1] (u)
    r1 |= 1
    b[r0 + 1] = r1
    r0 = b[r5 + 14] (u)
    r6 = [r5 + 0]
    if (r0 != 0) goto .L_01e3dd00
    r0 = h[r6 + 0] (u)
    r0 = r0 & 32768
    r0 |= 4
    h[r6 + 0] = r0
.L_01e3dd00:
    call fn_02005860
    csync
    [r10 + 32] = r12
    csync
    r0 = [r9 + 0]
    r0 = [r0 + 16]
    r0 = r5 - r0
    r14 = 28
    r0 = r0 / r14 (s)
    r0 = r0 << 4
    r0 = r0 & 3056
    r1 = 5125
    r0 |= r1
    [r10 + 28] = r0
    call fn_02005864
    h[r6 + 356] = r12
    r0 = 1
    b[r6 + 355] = r0
    b[r11 + 15] = r12
    r0 = b[r11 + 3] (u)
    if (r0 != 3) goto .L_01e3df64
    call fn_02005860
    csync
    r0 = 0
    [r10 + 32] = r0
    csync
    r0 = [r9 + 0]
    r0 = [r0 + 16]
    r0 = r5 - r0
    r0 = r0 / r14 (s)
    r0 = r0 << 4
    r0 = r0 & 4080
    r1 = 4101
    r0 |= r1
    [r10 + 28] = r0
    call fn_02005864
    r0 = h[r8 + 8] (u)
    r0 = r0 << 1
    r1 = r0 + 4
    r0 = r5
    call fn_01e3cf9e
    r3 = h[r8 + 12] (u)
    r1 = 6
    r2 = 0
    r0 = r5
    call fn_01e3da46
    goto .L_01e3dfc2
.L_01e3dd8e:
    r0 = [sp]
    r1 = r0 + 4
    [sp] = r1
    r8 = [r0 + 0]
    r0 = b[r8 + 7] (u)
    r1 = b[r11 + 3] (u)
    r10 = h[r8 + 8] (u)
    r2 = 1250
    r0 = r0 * r2
    r0 = r0 + 625
    if (r1 != 6) goto .L_01e3e0cc
    h[r4 + 34] = r0
    r1 = r0 >> 16
    h[r4 + 36] = r1
    r1 = 50
    h[r13 + 2] = r1
    [r13 + 64] = r0
    r3 = h[r8 + 12] (u)
    r1 = 6
    r2 = 0
    r0 = r5
    call fn_01e3da46
    r4 = r10 << 1
    goto .L_01e3e130
.L_01e3ddd4:
    r0 = [sp]
    r1 = r0 + 4
    [sp] = r1
    r1 = [r0 + 0]
    r0 = r4
    call fn_01e3d990
    goto .L_01e3e148
.L_01e3dde2:
    r1 = [sp]
    r0 = r1 + 4
    [sp] = r0
    r0 = [sp]
    r2 = b[r1 + 0] (u)
    r1 = r0 + 4
    [sp] = r1
    r1 = 1
    if (r2 != 0) goto .L_01e3ddf6
    r1 = 0
.L_01e3ddf6:
    r0 = [r0 + 0]
    r2 = h[r4 + 60] (u)
    r2 = r2 & 126
    r2 <= insert(r1, p:8, l:1)
    r1 = r2 | 1
    h[r4 + 60] = r1
    r1 = h[r4 + 60] (u)
    r1 |= 16
    h[r4 + 60] = r1
    r1 = b[r0 + 1] (u)
    r2 = b[r0 + 0] (u)
    r2 <= insert(r1, p:8, l:24)
    h[r4 + 62] = r2
    r1 = b[r0 + 3] (u)
    r2 = b[r0 + 2] (u)
    r2 <= insert(r1, p:8, l:24)
    h[r7 + 0] = r2
    r1 = b[r0 + 5] (u)
    r0 = b[r0 + 4] (u)
    r0 <= insert(r1, p:8, l:24)
    h[r7 + 2] = r0
    r0 = h[r4 + 8] (u)
    r0 &= 4294967287
    h[r4 + 8] = r0
    goto .L_01e3e148
.L_01e3de34:
    r1 = [sp]
    r2 = r1 + 4
    [sp] = r2
    r1 = [r1 + 0]
    b[r0 + 1] = r1
    if ((r1 & 255) != 0) goto .L_01e3e148
    r1 = 0
    [r11 + 88] = r1
    b[r0 + 2] = r1
    goto .L_01e3e148
.L_01e3de4e:
    r1 = [sp]
    r2 = r1 + 4
    [sp] = r2
    r1 = [r1 + 0]
    b[r0 + 0] = r1
    if ((r1 & 255) != 0) goto .L_01e3e148
    r1 = 0
    [r11 + 92] = r1
    b[r0 + 3] = r1
    goto .L_01e3e148
.L_01e3de68:
    r0 = [sp]
    r1 = r0 + 4
    [sp] = r1
    r1 = [sp]
    r2 = b[r0 + 0] (u)
    r0 = r1 + 4
    [sp] = r0
    r5 = [r1 + 0]
    r0 = h[r4 + 6] (u)
    r0 &= 4294967287
    h[r4 + 6] = r0
    r0 = 1
    if (r2 != 0) goto .L_01e3de84
    r0 = 0
.L_01e3de84:
    b[r11 + 28] = r0
    r0 = r13 + 97
    r2 = 6
    r1 = r5
    call rom_memcpy
    r0 = h[r4 + 18] (u)
    r6 = [r9 + 0]
    r0 += r6
    r2 = 6
    r1 = r5
    call rom_memcpy
    r0 = h[r4 + 20] (u)
    r0 += r6
    r2 = 6
    r1 = r5
    call rom_memcpy
    goto .L_01e3e148
.L_01e3deb2:
    r0 = [sp]
    r1 = r0 + 4
    [sp] = r1
    r0 = [r0 + 0]
    h[r2 + 2] = r0
    goto .L_01e3e148
.L_01e3debe:
    r0 = [sp]
    r1 = r0 + 4
    [sp] = r1
    r0 = [r0 + 0]
    b[r2 + 12] = r0
    goto .L_01e3e148
.L_01e3deca:
    r0 = [sp]
    r1 = r0 + 4
    [sp] = r1
    r0 = [r0 + 0]
    b[r2 + 13] = r0
    goto .L_01e3e148
.L_01e3ded6:
    r0 = [sp]
    r2 = [r11 + 60]
    r1 = r0 + 4
    [sp] = r1
    r3 = r11 + 60
    r1 = 1
    if (r2 == r3) goto .L_01e3deec
    r1 = 0
.L_01e3deec:
    r0 = [r0 + 0]
    [r0 + 0] = r1
    goto .L_01e3e148
.L_01e3def2:
    r0 = [sp]
    r1 = r0 + 4
    [sp] = r1
    r0 = [r0 + 0]
    r1 = [r10 + 0]
    if (r1 == 0) goto .L_01e3e148
    r0 = r0.l (u)
    r1 = 1
    r1 <= insert(r0, p:8, l:16)
    [r10 + 52] = r1
    goto .L_01e3e148
.L_01e3df10:
    r1 = [sp]
    r2 = r1 + 4
    [sp] = r2
    r1 = [r1 + 0]
    r5 = b[r1 ++= 1] (u)
    r0 += 111
    r2 = r5
    call rom_memcpy
    b[r4 + 534] = r5
    r0 = b[r6 + 2] (u)
    r0 |= 1
    b[r6 + 2] = r0
    goto .L_01e3e148
.L_01e3df30:
    r0 = [sp]
    r1 = r0 + 4
    [sp] = r1
    r1 = [r0 + 0]
    r5 = b[r1 ++= 1] (u)
    r0 = r2 + 71
    r2 = r5
    call rom_memcpy
    b[r4 + 566] = r5
    r0 = b[r6 + 2] (u)
    r0 |= 2
    b[r6 + 2] = r0
    goto .L_01e3e148
.L_01e3df52:
    r0 = [sp]
    r1 = r0 + 4
    [sp] = r1
    r0 = [r0 + 0]
    h[r11 + 12] = r0
    r0 = r5
    call fn_01e3d85e
    goto .L_01e3e148
.L_01e3df64:
    r0 = h[r8 + 8] (u)
    r1 = 0
    if (r0 == 0) goto .L_01e3df72
    r0 = r0 << 1
    r1 = r0 + -1
.L_01e3df72:
    r0 = r5
    call fn_01e3da9a
    r0 = [r9 + 0]
    r0 = b[r0 + 32] (u)
    r3 = 0
    if (r0 > 1) goto .L_01e3df88
    r3 = h[r8 + 12] (u)
.L_01e3df88:
    r2 = 1
    if (r3 != 0) goto .L_01e3df8e
    r2 = 0
.L_01e3df8e:
    r1 = 7
    r0 = r5
    call fn_01e3da46
    r0 = h[r8 + 22] (u)
    r1 = 625
    r2 = r0 / r1 (u)
    h[r7 + 8] = r2
    r1 = r0 % r1 (u)
    r1 = r1 | 20480
    h[r7 + 10] = r1
    r1 = b[r11 + 0] (u)
    if (r1 != 0) goto .L_01e3dfb6
    [r13 + 56] = r0
.L_01e3dfb6:
    r0 = h[r8 + 22] (u)
    h[r5 + 12] = r0
    r0 = 6
    h[r11 + 12] = r0
.L_01e3dfc2:
    call fn_02005860
    csync
    r7 = 0
    [r10 + 32] = r7
    csync
    r0 = [r9 + 0]
    r0 = [r0 + 16]
    r0 = r5 - r0
    r12 = 28
    r0 = r0 / r12 (s)
    r0 = r0 << 4
    r0 = r0 & 4080
    r1 = 8197
    r0 |= r1
    [r10 + 28] = r0
    call fn_02005864
    r6 = [r5 + 0]
    call fn_02005860
    csync
    [r10 + 32] = r7
    csync
    r0 = [r9 + 0]
    r0 = [r0 + 16]
    r0 = r5 - r0
    r0 = r0 / r12 (s)
    r0 = r0 << 4
    r1 = 1008
    r0 &= r1
    r1 = 3077
    r0 |= r1
    [r10 + 28] = r0
    call fn_02005864
    h[r6 + 88] = r7
    r0 = b[r8 + 7] (u)
    r1 = 1250
    r0 = r0 * r1
    r0 = r0 + 1250
    h[r4 + 34] = r0
    r2 = r0 >> 16
    h[r4 + 36] = r2
    r2 = 50
    h[r13 + 2] = r2
    [r13 + 64] = r0
    r0 = h[r8 + 10] (u)
    r1 = r0 * r1
    r2 = 1
    r0 = r5
    call fn_01e3cef8
    r1 = r8 + 16
    r0 = r4
    call fn_01e3d990
    r6 = b[r8 + 21] (u)
    call fn_02005860
    csync
    r0 = r6 & 31
    r0 <= insert(r0, p:8, l:5)
    r0 |= 32768
    [r10 + 32] = r0
    csync
    r0 = [r9 + 0]
    r0 = [r0 + 16]
    r0 = r5 - r0
    r0 = r0 / r12 (s)
    r0 = r0 << 4
    r1 = 2032
    r0 &= r1
    r1 = 6149
    r0 |= r1
    [r10 + 28] = r0
    call fn_02005864
    r0 = [r13 + 120]
    call fn_01e03574
    r0 = [r13 + 124]
    call fn_01e03574
    [r13 + 120] = r7
    [r13 + 124] = r7
    b[r11 + 1] = r7
    r0 = h[r4 + 14] (u)
    h[r4 + 22] = r7
    r0 = r0 << 2
    r0 = r0 & 4
    r1 = r0 | 1
    h[r4 + 26] = r1
    h[r4 + 24] = r7
    r0 = r0 ^ 5
    h[r4 + 28] = r0
    goto .L_01e3e148
.L_01e3e0cc:
    r1 = h[r8 + 24] (u)
    r0 += r1
    h[r4 + 34] = r0
    r1 = r0 >> 16
    h[r4 + 36] = r1
    r1 = 50
    h[r13 + 2] = r1
    [r13 + 64] = r0
    r0 = [r9 + 0]
    r0 = b[r0 + 32] (u)
    r4 = 0
    r3 = 0
    if (r0 > 1) goto .L_01e3e0f6
    r3 = h[r8 + 12] (u)
.L_01e3e0f6:
    r2 = 1
    if (r3 != 0) goto .L_01e3e0fc
    r2 = 0
.L_01e3e0fc:
    r1 = 7
    r0 = r5
    call fn_01e3da46
    r0 = h[r8 + 22] (u)
    r1 = 625
    r2 = r0 / r1 (u)
    h[r7 + 8] = r2
    r1 = r0 % r1 (u)
    r2 = r1 | 20480
    r1 = r10 << 1
    r1 += -1
    h[r7 + 10] = r2
    if (r10 == 0) goto .L_01e3e126
    r4 = r1
.L_01e3e126:
    r1 = b[r11 + 0] (u)
    if (r1 != 0) goto .L_01e3e130
    [r13 + 56] = r0
.L_01e3e130:
    r0 = r5
    r1 = r4
    call fn_01e3da9a
    r0 = h[r8 + 10] (u)
    r1 = 1250
    r1 = r0 * r1
    r2 = 1
    r0 = r5
    call fn_01e3cef8
.L_01e3e148:
    sp += 4
    {rets, r14-r4} = [sp++]
    sp += 8
    rts
#endif /* REPLACE_fn_01e3daea */
#ifndef REPLACE_fn_01e3e150

/* sub_01e3e150 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3e150 */
.globl fn_01e3e150
.type fn_01e3e150, @function
fn_01e3e150:
    [--sp] = {rets, r4}
    r0 = g_ram_5204
    r0 = [r0 + 0]
    r1 = h[r0 + 0] (u)
    if (r1 != 0) goto .L_01e3e16c
    r4 = [r0 + 16]
    r1 = 0
    r2 = 28
    r0 = r4
    call rom_memset
    if (r4 != 0) goto .L_01e3e172
.L_01e3e16c:
    call fn_0200587e
    r4 = 0
.L_01e3e172:
    r0 = r4
    call fn_01e3cea2
    r0 = r4
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e3e150 */
#ifndef REPLACE_fn_01e3e17c

/* sub_01e3e17c (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3e17c */
.globl fn_01e3e17c
.type fn_01e3e17c, @function
fn_01e3e17c:
    [--sp] = {rets, r4}
    r0 = g_ram_5204
    r0 = [r0 + 0]
    r4 = [r0 + 20]
    r0 = b[r4 + 620] (u)
    if (r0 != 0) goto .L_01e3e1a2
    r1 = 0
    r2 = 624
    r0 = r4
    call rom_memset
    r0 = 1
    b[r4 + 620] = r0
    if (r4 != 0) goto .L_01e3e1a8
.L_01e3e1a2:
    call fn_0200587e
    r4 = 0
.L_01e3e1a8:
    r0 = r4
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e3e17c */
#ifndef REPLACE_fn_01e3e1ac

/* sub_01e3e1ac (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3e1ac */
.globl fn_01e3e1ac
.type fn_01e3e1ac, @function
fn_01e3e1ac:
    r1 = [r0 + 0]
    r2 = 0
    b[r1 + 343] = r2
    goto fn_01e3ce4c
#endif /* REPLACE_fn_01e3e1ac */
#ifndef REPLACE_fn_01e3e1b8

/* sub_01e3e1b8 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3e1b8 */
.globl fn_01e3e1b8
.type fn_01e3e1b8, @function
fn_01e3e1b8:
    [--sp] = {rets, r8-r4}
    sp += -8
    call fn_01e3e150
    r4 = r0
    call fn_01e3e17c
    [r4 + 0] = r0
    r8 = g_ram_5204
    r3 = [r8 + 0]
    r1 = [r3 + 16]
    r1 = r4 - r1
    r2 = 28
    r1 = r1 / r2 (s)
    r5 = r1.b0 (u)
    call fn_01e3d43c
    r0 |= 32768
    h[r3+r5<<1] = r0
    r0 = [r4 + 0]
    r6 = 0
    h[r0 + 0] = r6
    h[r0 + 2] = r6
    r1 = g_ram_d388
    h[r0 + 4] = r1
    r7 = r0 + 68
    h[r7 + 4] = r6
    r1 = 20967
    h[r7 + 6] = r1
    r1 = r1 + 27887
    h[r0 + 10] = r1
    r1 = r1 + -12365
    h[r0 + 12] = r1
    r1 = 21845
    h[r7 + 0] = r1
    r1 = 85
    h[r7 + 2] = r1
    r1 = 40
    h[r0 + 8] = r1
    r5 = 1
    h[r0 + 18] = r5
    h[r0 + 20] = r5
    r1 = h[r0 + 8] (u)
    r1 |= 512
    h[r0 + 8] = r1
    r1 = h[r7 + 30] (u)
    r1 |= 2
    h[r7 + 30] = r1
    r1 = h[r7 + 30] (u)
    r1 |= 4
    h[r7 + 30] = r1
    r1 = r0 + 100
    r2 = b[r1 + 2] (u)
    r2 &= 4294967294
    b[r1 + 2] = r2
    r2 = b[r1 + 3] (u)
    r2 &= 4294967294
    b[r1 + 3] = r2
    r1 = 10
    call fn_01e3d2c0
    r1 = g_ram_1148
    r2 = h[r1 + 10] (u)
    r2 = 0 - r2
    r3 = b[r1 + 12] (u)
    r1 = r2 << 20
    r2 = 24000
    r2 = r1 / r2 (s)
    r1 = 0
    if (r3 == 0) goto .L_01e3e266
    r1 = r2
.L_01e3e266:
    [r0 + 292] = r1
    r1 = 257
    h[r7 + 28] = r1
    h[r7 + 26] = r5
    h[r0 + 14] = r6
    h[r0 + 16] = r6
    h[r0 + 22] = r6
    h[r0 + 26] = r5
    h[r0 + 24] = r6
    h[r0 + 28] = r5
    r1 = 255
    h[r0 + 54] = r1
    r2 = g_ram_8295
    h[r7 + 24] = r2
    h[r0 + 60] = r6
    h[r7 + 8] = r6
    h[r7 + 10] = r6
    h[r7 + 12] = r6
    b[sp+4] = r1
    r1 = -1
    [sp] = r1
    r1 = sp + 0
    call fn_01e3d990
    r0 = [r4 + 0]
    if (r0 == 0) goto .L_01e3e2be
    r0 = 40
    call fn_01e1580c
    r6 = [r4 + 0]
    [r6 + 492] = r0
    r0 = [r8 + 0]
    r1 = b[r0 + 32] (u)
    r1 += 1
    b[r0 + 32] = r1
.L_01e3e2be:
    r0 = r6 + 384
    r1 = r0 + 16
    [r0 + 16] = r1
    [r0 + 20] = r1
    r1 = r0 + 32
    [r0 + 32] = r1
    [r0 + 36] = r1
    r1 = r0 + 24
    [r0 + 24] = r1
    [r0 + 28] = r1
    r1 = 0
    [r0 + 12] = r1
    [r0 + 8] = r1
    [r0 + 4] = r1
    [r0 + 0] = r1
    r0 = r4
    call fn_01e3e1ac
    r0 = r4
    sp += 8
    {pc, r8-r4} = [sp++]
#endif /* REPLACE_fn_01e3e1b8 */
#ifndef REPLACE_fn_01e3e2ea

/* sub_01e3e2ea (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3e2ea */
.globl fn_01e3e2ea
.type fn_01e3e2ea, @function
fn_01e3e2ea:
    [r0 + 480] = r1
    [r0 + 484] = r2
    rts
#endif /* REPLACE_fn_01e3e2ea */
#ifndef REPLACE_fn_01e3e2f4

/* sub_01e3e2f4 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3e2f4 */
.globl fn_01e3e2f4
.type fn_01e3e2f4, @function
fn_01e3e2f4:
    [--sp] = {rets, r7-r4}
    r4 = r0
    r2 = 0
    r0 = 9472
    r5 = 37
    r6 = 1
    r3 = 0
.L_01e3e304:
    r7 = r6 << r2
    if ((r7 & r1) == 0) goto .L_01e3e316
    r7 = r5
    if ((r3 & 255) == 0) goto .L_01e3e318
    goto .L_01e3e32a
.L_01e3e316:
    r7 = r3
.L_01e3e318:
    r5 += 1
    r2 += 1
    r0 = r0 + 256
    r3 = r7
    if (r2 < 3) goto .L_01e3e304
    r0 = 0
    goto .L_01e3e332
.L_01e3e32a:
    r2 = r3 << 8
    r0 = r0 - r2
    r0 = r0 & 65280
.L_01e3e332:
    r2 = r1 << 5
    r2 = r2 & 128
    r1 = r1 << 6
    r1 = r1 & 64
    r1 |= r2
    r1 ^= 64
    r1 |= r3
    r1 = r1.b0 (u)
    r0 |= r1
    r5 = r0 | 16384
    call fn_02005860
    csync
    r0 = 1867804
    [r0 + 4] = r5
    csync
    r1 = g_ram_5204
    r1 = [r1 + 0]
    r1 = [r1 + 16]
    r1 = r4 - r1
    r2 = 28
    r1 = r1 / r2 (s)
    r1 = r1 << 4
    r2 = 2032
    r1 &= r2
    r2 = 6149
    r1 |= r2
    [r0 + 0] = r1
    {rets, r7-r4} = [sp++]
    goto fn_02005864
#endif /* REPLACE_fn_01e3e2f4 */
#ifndef REPLACE_fn_01e3e384

/* sub_01e3e384 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3e384 */
.globl fn_01e3e384
.type fn_01e3e384, @function
fn_01e3e384:
    [--sp] = {rets, r4}
    r1 = r0 + 24
    r0 = 1
    call fn_01e15744
    r4 = r0
    if (r4 == 0) goto .L_01e3e39a
    r1 = 0
    r2 = 20
    call rom_memset
.L_01e3e39a:
    r0 = r4
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e3e384 */
#ifndef REPLACE_fn_01e3e39e

/* sub_01e3e39e (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3e39e */
.globl fn_01e3e39e
.type fn_01e3e39e, @function
fn_01e3e39e:
    [--sp] = {rets, r7-r4}
    r6 = r3
    r4 = r1
    if (r2 > 6) goto .L_01e3e438
    r5 = r0 + 368
    tbb [r2]
.Ljtbl_01e3e3ae:
    .byte (.L_01e3e3b6 - .Ljtbl_01e3e3ae) / 2
    .byte (.L_01e3e3f2 - .Ljtbl_01e3e3ae) / 2
    .byte (.L_01e3e3b6 - .Ljtbl_01e3e3ae) / 2
    .byte (.L_01e3e438 - .Ljtbl_01e3e3ae) / 2
    .byte (.L_01e3e438 - .Ljtbl_01e3e3ae) / 2
    .byte (.L_01e3e438 - .Ljtbl_01e3e3ae) / 2
    .byte (.L_01e3e3b6 - .Ljtbl_01e3e3ae) / 2
    .byte 0x00 /* tbb align pad */
.L_01e3e3b6:
    r0 = h[r4 + 16] (u)
    r1 = r2 & 15
    r0 = r0 & 4294967232
    r0 |= r1
    h[r4 + 16] = r0
    r1 = r6 + 6
    b[r4 + 18] = r1
    r1 = b[r5 ++= 1] (u)
    r2 = 65423
    r0 &= r2
    r7 = [sp+20]
    r1 = r1 << 6
    r1 = r1 & 64
    r0 |= r1
    h[r4 + 16] = r0
    r0 = r4 + 20
    r2 = 6
    r1 = r5
    call rom_memcpy
    r0 = r4 + 26
    r1 = r7
    r2 = r6
    goto .L_01e3e434
.L_01e3e3f2:
    r0 = h[r4 + 16] (u)
    r0 = r0 & 4294967232
    r0 |= 1
    h[r4 + 16] = r0
    r1 = 12
    b[r4 + 18] = r1
    r1 = b[r5 + 0] (u)
    r0 = r0 & 4294967169
    r1 = r1 << 6
    r1 = r1 & 64
    r6 = r1 | r0
    h[r4 + 16] = r6
    r0 = r4 + 20
    r1 = r5 + 1
    r2 = 6
    call rom_memcpy
    r0 = b[r5 + 7] (u)
    r1 = 65345
    r1 &= r6
    r0 = r0 << 7
    r0 = r0.b0 (u)
    r0 |= r1
    h[r4 + 16] = r0
    r0 = r4 + 26
    r1 = r5 + 8
    r2 = 6
.L_01e3e434:
    call rom_memcpy
.L_01e3e438:
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e3e39e */
#ifndef REPLACE_fn_01e3e43a

/* sub_01e3e43a (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3e43a */
.globl fn_01e3e43a
.type fn_01e3e43a, @function
fn_01e3e43a:
    [--sp] = {rets, r4}
    r4 = r0
    r0 = 16
    call fn_01e32b3a
    if (r0 == 0) goto fn_01e3e464
    r1 = emb_01e3cd9c
    [r0 + 12] = r1
    [r0 + 8] = r4
    r1 = g_ram_7020
    r2 = [r1 + 4]
    [r1 + 4] = r0
    [r0 + 0] = r1
    [r0 + 4] = r2
    [r2 + 0] = r0
    [r4 + 20] = r0
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e3e43a */
#ifndef REPLACE_fn_01e3e464

/* sub_01e3e464 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3e464 */
.globl fn_01e3e464
.type fn_01e3e464, @function
fn_01e3e464:
    call fn_0200587e
    [r4 + 20] = 0
    {rets, r4} = [sp++]
    goto fn_0200587e
#endif /* REPLACE_fn_01e3e464 */
#ifndef REPLACE_fn_01e3e472

/* sub_01e3e472 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3e472 */
.globl fn_01e3e472
.type fn_01e3e472, @function
fn_01e3e472:
    [--sp] = {rets, r11-r4}
    sp += -4
    r11 = r0
    r4 = [r0 + 0]
    r7 = r4 + 272
    r2 = h[r7 + 54] (u)
    r6 = r1
    r0 = r2 & 4294959359
    r0 = r0 | 6656
    h[r7 + 54] = r0
    r0 = r4 + 68
    if ((r2 & 8192) != 0) goto .L_01e3e49a
    r1 = 26
    h[r0 + 28] = r1
    h[r0 + 26] = r1
.L_01e3e49a:
    r1 = 21845
    h[r0 + 0] = r1
    r1 = 85
    h[r0 + 2] = r1
    r0 = 50
    h[r4 + 34] = r0
    r5 = 0
    h[r4 + 36] = r5
    h[r7 + 2] = r0
    [r7 + 64] = r0
    r0 = h[r6 + 0] (u)
    r1 = 625
    r1 = r0 * r1
    r2 = 1
    r0 = r11
    call fn_01e3cef8
    r1 = b[r6 + 6] (u)
    r0 = [r11 + 0]
    if (r1 == 3) goto .L_01e3e4d4
    if (r1 == 2) goto .L_01e3e4da
    if (r1 == 1) goto .L_01e3e4d6
    goto .L_01e3e4dc
.L_01e3e4d4:
    r5 = 16
.L_01e3e4d6:
    r1 = 8
    goto .L_01e3e4de
.L_01e3e4da:
    r5 = 16
.L_01e3e4dc:
    r1 = 0
.L_01e3e4de:
    r2 = h[r0 + 60] (u)
    r2 = r2 & 247
    r1 |= r2
    h[r0 + 60] = r1
    r1 = h[r0 + 60] (u)
    r1 = r1 & 239
    r1 |= r5
    h[r0 + 60] = r1
    r0 = h[r6 + 2] (u)
    r1 = b[r6 + 4] (u)
    r2 = 625
    r0 = r0 * r2
    r1 = r1 << 14
    r0 |= r1
    h[r4 + 4] = r0
    r0 = b[r6 + 7] (u)
    r10 = g_ram_5204
    r9 = 1867804
    if (r0 == 2) goto .L_01e3e54a
    r0 = h[r6 + 0] (u)
    if (r0 < 11) goto .L_01e3e54a
    call fn_02005860
    csync
    [r9 + 4] = 49152
    csync
    r0 = [r10 + 0]
    r0 = [r0 + 16]
    r0 = r11 - r0
    r1 = 28
    r0 = r0 / r1 (s)
    r0 = r0 << 4
    r0 = r0 & 4080
    r1 = 8197
    r0 |= r1
    [r9 + 0] = r0
    call fn_02005864
.L_01e3e54a:
    r1 = b[r6 + 5] (u)
    r0 = r11
    call fn_01e3e2f4
    r0 = 255
    call fn_01e3d420
    [r7 + 112] = r0
    r0 = 255
    call fn_01e3d420
    [r7 + 116] = r0
    r8 = -2
    if (r0 == 0) goto .L_01e3e67a
    r0 = [r7 + 112]
    if (r0 == 0) goto .L_01e3e67a
    r3 = [r11 + 0]
    r0 += 20
    call fn_01e3d43c
    h[r3 + 30] = r0
    r3 = [r11 + 0]
    r0 = [r7 + 116]
    r0 += 20
    call fn_01e3d43c
    h[r3 + 32] = r0
    r0 = 37
    call fn_01e3e384
    [r7 + 120] = r0
    r0 = 37
    call fn_01e3e384
    [r7 + 124] = r0
    if (r0 == 0) goto .L_01e3e67a
    r1 = [r7 + 120]
    if (r1 == 0) goto .L_01e3e67a
    r5 = r4 + 532
    r3 = b[r5 + 2] (u)
    r2 = b[r6 + 7] (u)
    r8 = r5 + 3
    [sp] = r8
    r0 = r4
    call fn_01e3e39e
    r0 = b[r6 + 7] (u)
    r6 = [r7 + 124]
    if (r0 != 1) goto .L_01e3e5be
    r3 = b[r5 + 2] (u)
    r2 = 1
    [sp] = r8
    r0 = r4
    r1 = r6
    call fn_01e3e39e
    goto .L_01e3e600
.L_01e3e5be:
    r0 = h[r6 + 16] (u)
    r8 = b[r4 + 566] (u)
    r0 = r0 & 4294967232
    r0 |= 4
    h[r6 + 16] = r0
    r1 = r8 + 6
    b[r6 + 18] = r1
    r1 = b[r4 + 368] (u)
    r2 = 65412
    r0 &= r2
    r1 = r1 << 6
    r1 = r1 & 64
    r0 |= r1
    h[r6 + 16] = r0
    r0 = r6 + 20
    r1 = r7 + 97
    r2 = 6
    call rom_memcpy
    r0 = r6 + 26
    r1 = r5 + 35
    r2 = r8
    call rom_memcpy
.L_01e3e600:
    r1 = [r7 + 120]
    r2 = 0
    r8 = 0
    r0 = r11
    call fn_01e3d45a
    r1 = [r7 + 124]
    r2 = 1
    r0 = r11
    call fn_01e3d45a
    b[r4 + 598] = r8
    r0 = h[r4 + 8] (u)
    r0 &= 4294967279
    h[r4 + 8] = r0
    r0 = r11
    call fn_01e3e43a
    r0 = [r11 + 0]
    r1 = 2
    r0 = r0 + 342
    b[r0 + 1] = r1
    h[r0 + 8] = r8
    b[r0 + 5] = r8
    b[r0 + 6] = r8
    call fn_02005860
    csync
    [r9 + 4] = 8192
    csync
    r0 = [r10 + 0]
    r0 = [r0 + 16]
    r0 = r11 - r0
    r1 = 28
    r0 = r0 / r1 (s)
    r0 = r0 << 4
    r1 = 2032
    r0 &= r1
    r1 += 21
    r0 |= r1
    [r9 + 0] = r0
    call fn_02005864
    r1 = 1
    r0 = r11
    call fn_01e3d090
    r0 = h[r4 + 6] (u)
    r0 |= 4
    h[r4 + 6] = r0
.L_01e3e67a:
    r0 = r8
    sp += 4
    {pc, r11-r4} = [sp++]
#endif /* REPLACE_fn_01e3e472 */
#ifndef REPLACE_fn_01e3e680

/* sub_01e3e680 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3e680 */
.globl fn_01e3e680
.type fn_01e3e680, @function
fn_01e3e680:
    [--sp] = {rets, r9-r4}
    r4 = r0
    r6 = [r4 + 0]
    r0 = h[r6 + 498] (u)
    r7 = [sp+28]
    r5 = r3
    r8 = r2
    r9 = r1
    ifs (r0 >= r5) goto .L_01e3e69a
    call fn_0200587e
.L_01e3e69a:
    r0 = r7
    call fn_01e3e384
    r7 = r0
    if (r7 != 0) goto .L_01e3e6a8
    call fn_0200587e
    r7 = 0
.L_01e3e6a8:
    r1 = 0
    r2 = 20
    r0 = r7
    call rom_memset
    r0 = r9 << 4
    r0 = r0 & 48
    h[r7 + 16] = r0
    b[r7 + 18] = r5
    ifs (r5 < 256) goto .L_01e3e6c8
    call fn_0200587e
.L_01e3e6c8:
    r0 = r7 + 20
    r1 = r8
    r2 = r5
    call rom_memcpy
    r5 = r6 + 326
    r0 = r5 + 90
    r1 = r7
    call fn_01e1576e
    r0 = h[r5 + 0] (u)
    r1 = r0 & 4294959359
    r1 = r1 | 7168
    h[r5 + 0] = r1
    if ((r0 & 8192) != 0) goto .L_01e3e6fa
    r0 = 28
    h[r6 + 96] = r0
    h[r6 + 94] = r0
.L_01e3e6fa:
    r0 = r4
    call fn_01e3d71e
    r0 = h[r5 + 26] (u)
    if (r0 > 2) goto .L_01e3e70a
    r0 = 3
    h[r5 + 26] = r0
.L_01e3e70a:
    r0 = r4
    {rets, r9-r4} = [sp++]
    goto fn_01e3d85e
#endif /* REPLACE_fn_01e3e680 */
#ifndef REPLACE_fn_01e3e712

/* sub_01e3e712 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3e712 */
.globl fn_01e3e712
.type fn_01e3e712, @function
fn_01e3e712:
    [--sp] = {rets, r12-r4}
    sp += -332
    r8 = r1
    r6 = r0
    r7 = r6 + 340
    r0 = r7 + 60
    call fn_01e15788
    r5 = r0
    if (r5 == 0) goto .L_01e3e83c
    r4 = r6 + 424
    r0 = b[r4 + 0] (u)
    if (r0 == 0) goto .L_01e3e81c
    r0 = b[r5 + 10] (u)
    if (r0 == 0) goto .L_01e3e81c
    r0 = 0
    [sp+328] = r0
    [sp+324] = r0
    [sp+320] = r0
    [sp+316] = r0
    r0 = sp + 28
    r1 = 0
    r2 = 275
    call rom_memset
    r0 = h[r5 + 8] (u)
    r0 = uextra(r0, p:4, l:2)
    b[sp+27] = r0
    r0 = [r7 + 92]
    b[sp+303] = r0
    r1 = r0 >> 8
    b[sp+304] = r1
    r1 = r0 >> 16
    b[sp+305] = r1
    r1 = r0 >> 24
    b[sp+306] = r1
    r1 = b[r4 + 3] (u)
    b[sp+307] = r1
    r2 = b[r7 + 3] (u)
    if (r2 != 7) goto .L_01e3e788
    r1 |= 128
    b[sp+307] = r1
.L_01e3e788:
    r11 = b[r4 + 14] (u)
    r2 = b[r4 + 18] (u)
    r3 = b[r4 + 12] (u)
    r9 = b[r4 + 13] (u)
    r6 = b[r4 + 19] (u)
    r10 = b[r4 + 17] (u)
    r1 = b[r4 + 16] (u)
    r12 = b[r4 + 15] (u)
    b[sp+315] = r6
    b[sp+313] = r10
    b[sp+312] = r1
    b[sp+311] = r12
    b[sp+309] = r9
    b[sp+308] = r3
    r2 <= insert(r6, p:8, l:8)
    r1 <= insert(r2, p:16, l:16)
    r1 = r1 >> 16
    b[sp+314] = r1
    r11 <= insert(r12, p:8, l:8)
    r3 <= insert(r11, p:16, l:16)
    r1 = r3 >> 16
    b[sp+310] = r1
    r0 += 1
    [r7 + 92] = r0
    if (r0 != -1) goto .L_01e3e7e0
    call fn_0200587e
.L_01e3e7e0:
    r0 = b[r5 + 10] (u)
    r0 += -4
    b[r5 + 10] = r0
    r1 = 1
    [sp+20] = r1
    r1 = 4
    [sp+16] = r1
    r1 = sp + 316
    [sp+12] = r1
    r9 = r5 + 20
    [sp+8] = r9
    r0 = r0.b0 (u)
    [sp+4] = r0
    r6 = sp + 28
    r0 = r7 + 104
    r1 = sp + 303
    r2 = sp + 27
    r3 = 1
    [sp] = r6
    call fn_01e158e2
    r2 = b[r5 + 10] (u)
    r0 = r9
    r1 = r6
    call rom_memcpy
.L_01e3e81c:
    r1 = h[r5 + 8] (u)
    r0 = [r4 + 56]
    r1 = uextra(r1, p:4, l:2)
    r1 += -1
    r1 = r1.l (u)
    if (r1 > 1) goto .L_01e3e832
    r1 = r5
    call r8
    goto .L_01e3e83c
.L_01e3e832:
    r1 = r5
    call r8
    r0 = r5
    call fn_01e03574
.L_01e3e83c:
    sp += 332
    {pc, r12-r4} = [sp++]
#endif /* REPLACE_fn_01e3e712 */
#ifndef REPLACE_fn_01e3e840

/* tk5_algo_obj_scale_e840 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3e840 */
.globl fn_01e3e840
.type fn_01e3e840, @function
fn_01e3e840:
.globl tk5_algo_obj_scale_e840
.set tk5_algo_obj_scale_e840, fn_01e3e840
    r1 = g_ram_1148
    r1 = h[r1 + 10] (u)
    r1 = 0 - r1
    r0 = [r0 + 0]
    r1 = r1 << 20
    r2 = 24000
    r1 = r1 / r2 (s)
    [r0 + 292] = r1
    rts
#endif /* REPLACE_fn_01e3e840 */
#ifndef REPLACE_fn_01e3e85e

/* sub_01e3e85e (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3e85e */
.globl fn_01e3e85e
.type fn_01e3e85e, @function
fn_01e3e85e:
    [--sp] = {rets, r5, r4}
    r1 = 0
    r2 = 1867816
    r0 = 1
.L_01e3e86a:
    r4 = [r2 + 0]
    r5 = [r2 + 8]
    r3 = r0 << r1
    r4 &= r3
    if ((r4 & r5) != 0) goto .L_01e3e88a
    r4 = [r2 + 36]
    r5 = [r2 + 40]
    r3 &= r4
    if ((r3 & r5) != 0) goto .L_01e3e88a
    r1 += 1
    if (r1 <= 7) goto .L_01e3e86a
    r0 = 0
.L_01e3e88a:
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e3e85e */
#ifndef REPLACE_fn_01e3e88c

/* sub_01e3e88c (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3e88c */
.globl fn_01e3e88c
.type fn_01e3e88c, @function
fn_01e3e88c:
    [--sp] = rets
    r1 = [r0 + 0]
    r2 = b[r1 + 344] (u)
    r2 |= 2
    if (r2 == 3) goto .L_01e3e8a4
    r2 = 1
    b[r1 + 344] = r2
    call fn_01e3ce4c
.L_01e3e8a4:
    pc = [sp++]
#endif /* REPLACE_fn_01e3e88c */
#ifndef REPLACE_fn_01e3e8a6

/* sub_01e3e8a6 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3e8a6 */
.globl fn_01e3e8a6
.type fn_01e3e8a6, @function
fn_01e3e8a6:
    [--sp] = {rets, r15-r4}
    call fn_02005860
    csync
    r8 = g_ram_5208
    r0 = [r8 + 0]
    if (r0 == 0) goto fn_01e3e8c0
    {rets, r15-r4} = [sp++]
    goto fn_02005864
#endif /* REPLACE_fn_01e3e8a6 */
#ifndef REPLACE_fn_01e3e8c0

/* sub_01e3e8c0 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3e8c0 */
.globl fn_01e3e8c0
.type fn_01e3e8c0, @function
fn_01e3e8c0:
    r9 = 1
    [r8 + 0] = r9
    call fn_02005864
    r14 = g_ram_5204
    r0 = [r14 + 0]
    r1 = b[r0 + 32] (u)
    if (r1 < 2) goto .L_01e3ea32
    r6 = -1
    r5 = 0
    r10 = 1867804
    r11 = 28
    r7 = 0
    r15 = 0
    r12 = -1
    goto .L_01e3e8f8
.L_01e3e8f0:
    r0 = [r14 + 0]
    r5 += 28
    r7 += 2
.L_01e3e8f8:
    r1 = h[r0+r7] (u)
    if (r1 == 0) goto .L_01e3e9c0
    r13 = [r0 + 16]
    r4 = r13 + r5
    r0 = [r4 + 0]
    if (r0 == 0) goto .L_01e3e9c6
    r0 = b[r0 + 343] (u)
    r1 = r9 << r0
    r2 = r15.b0 (u)
    r0 += -1
    r15 = r1 | r2
    if (r0 > 6) goto .L_01e3e9c0
    tbb [r0]
.Ljtbl_01e3e922:
    .byte (.L_01e3e9a8 - .Ljtbl_01e3e922) / 2
    .byte (.L_01e3e92a - .Ljtbl_01e3e922) / 2
    .byte (.L_01e3e9a8 - .Ljtbl_01e3e922) / 2
    .byte (.L_01e3e9c0 - .Ljtbl_01e3e922) / 2
    .byte (.L_01e3e9c0 - .Ljtbl_01e3e922) / 2
    .byte (.L_01e3e92a - .Ljtbl_01e3e922) / 2
    .byte (.L_01e3e92a - .Ljtbl_01e3e922) / 2
    .byte 0x00 /* tbb align pad */
.L_01e3e92a:
    r0 = [r10 + 28]
    r6 = 0
    if ((r0 & 2) != 0) goto .L_01e3e9c0
    call fn_01e3e85e
    if (r0 != 0) goto .L_01e3e9c0
    call fn_02005860
    csync
    r0 = [r14 + 0]
    r0 = [r0 + 16]
    r0 = r4 - r0
    r0 = r0 / r11 (s)
    r0 = r0 << 4
    r0 = r0 & 4080
    r0 |= 2
    [r10 + 0] = r0
    csync
    r6 = [r10 + 8]
    call fn_02005864
    call fn_02005860
    csync
    r0 = [r14 + 0]
    r0 = [r0 + 16]
    r0 = r4 - r0
    r0 = r0 / r11 (s)
    r0 = r0 << 4
    r1 = 2032
    r0 &= r1
    r1 = 14338
    r0 |= r1
    [r10 + 0] = r0
    csync
    r0 = [r10 + 8]
    r1 = r6.l (u)
    r0 = r0 << 16
    r0 = r0 & 16711680
    r1 |= r0
    r0 = r1 + -3
    r1 += 1
    r6 = 0
    if (r1 < 4) goto .L_01e3e9a2
    r6 = r0
.L_01e3e9a2:
    call fn_02005864
    goto .L_01e3e9c0
.L_01e3e9a8:
    r0 = [r10 + 28]
    if ((r0 & 2) != 0) goto .L_01e3e9be
    r0 = r4
    call fn_01e3e88c
    r0 = [r13+r5]
    r6 = h[r0 + 608] (u)
    goto .L_01e3e9c0
.L_01e3e9be:
    r6 = 0
.L_01e3e9c0:
    if (r12 < r6) goto .L_01e3e9c6
    r12 = r6
.L_01e3e9c6:
    if (r7 != 14) goto .L_01e3e8f0
    if (r12 < 4) goto .L_01e3ea32
    r0 = r15 & 10
    r1 = g_ram_16d0
    if (r0 == 2) goto .L_01e3e9ec
    if (r0 == 8) goto .L_01e3e9f0
    if (r0 != 10) goto .L_01e3e9f6
    r2 = b[r1 + 0] (u)
    r0 = 3
    if (r2 == 1) goto .L_01e3e9f2
.L_01e3e9ec:
    r0 = 1
    goto .L_01e3e9f2
.L_01e3e9f0:
    r0 = 3
.L_01e3e9f2:
    b[r1 + 0] = r0
    goto .L_01e3e9f8
.L_01e3e9f6:
    r0 = b[r1 + 0] (u)
.L_01e3e9f8:
    r1 = [r14 + 0]
    r2 = 0
    r3 = r1
    r4 = 0
.L_01e3ea02:
    r5 = h[r3 ++= 2] (u)
    if (r5 == 0) goto .L_01e3ea2a
    r5 = [r1 + 16]
    r6 = [r5+r2]
    if (r6 == 0) goto .L_01e3ea2a
    r7 = b[r6 + 343] (u)
    if (r7 != r0) goto .L_01e3ea2a
    r6 = r6 + 608
    r7 = h[r6 + 0] (u)
    if (r12 < r7) goto .L_01e3ea2a
    if (r0 == 3) goto fn_01e3ea38
    if (r0 == 1) goto fn_01e3ea38
.L_01e3ea2a:
    r4 += 1
    r2 += 28
    if (r4 < 8) goto .L_01e3ea02
.globl L_code_01e3ea32
L_code_01e3ea32:
.L_01e3ea32:
    [r8 + 0] = 0
    {pc, r15-r4} = [sp++]
#endif /* REPLACE_fn_01e3e8c0 */
#ifndef REPLACE_fn_01e3ea38

/* sub_01e3ea38 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3ea38 */
.globl fn_01e3ea38
.type fn_01e3ea38, @function
fn_01e3ea38:
    r1 = h[r6 + 2] (u)
    r0 = r5 + r2
    call fn_01e3d0b6
    goto L_code_01e3ea32
#endif /* REPLACE_fn_01e3ea38 */
#ifndef REPLACE_fn_01e3ea42

/* tk5_algo_obj_flag_helper (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3ea42 */
.globl fn_01e3ea42
.type fn_01e3ea42, @function
fn_01e3ea42:
.globl tk5_algo_obj_flag_helper
.set tk5_algo_obj_flag_helper, fn_01e3ea42
    [--sp] = {rets, r5, r4}
    r4 = r1
    r5 = r0
    call fn_02005860
    csync
    r0 = g_ram_5204
    r0 = [r0 + 0]
    r0 = [r0 + 16]
    r0 = r5 - r0
    r1 = 28
    r0 = r0 / r1 (s)
    r0 = r0 << 4
    r0 = r0 & 4080
    r1 = r4 << 10
    r0 |= r1
    r0 |= 2
    r1 = 1867804
    [r1 + 0] = r0
    csync
    r4 = [r1 + 8]
    call fn_02005864
    r0 = r4
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e3ea42 */
#ifndef REPLACE_fn_01e3ea80

/* sub_01e3ea80 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3ea80 */
.globl fn_01e3ea80
.type fn_01e3ea80, @function
fn_01e3ea80:
    [--sp] = {rets, r5, r4}
    r4 = r0
    r1 = 0
    call fn_01e3ea42
    r5 = r0.l (u)
    r1 = 14
    r0 = r4
    call fn_01e3ea42
    r0 = r0 << 16
    r0 = r0 & 16711680
    r0 |= r5
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e3ea80 */
#ifndef REPLACE_fn_01e3ea9a

/* sub_01e3ea9a (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3ea9a */
.globl fn_01e3ea9a
.type fn_01e3ea9a, @function
fn_01e3ea9a:
    [--sp] = {rets, r9-r4}
    r5 = r1
    r4 = r0
    call fn_02005860
    csync
    r8 = g_ram_5204
    r0 = [r8 + 0]
    r0 = [r0 + 16]
    r0 = r4 - r0
    r9 = 28
    r0 = r0 / r9 (s)
    r0 = r0 << 4
    r6 = 1008
    r0 &= r6
    r1 = 7170
    r0 |= r1
    r7 = r9 + 1867776
    [r7 + 0] = r0
    csync
    r0 = [r7 + 8]
    r1 = 32767
    r0 &= r1
    r1 = r5 << 15
    r1 = r1.l (u)
    r5 = r0 | r1
    call fn_02005864
    call fn_02005860
    csync
    [r7 + 4] = r5
    csync
    r0 = [r8 + 0]
    r0 = [r0 + 16]
    r0 = r4 - r0
    r0 = r0 / r9 (s)
    r0 = r0 << 4
    r0 &= r6
    r1 = 7173
    r0 |= r1
    [r7 + 0] = r0
    {rets, r9-r4} = [sp++]
    goto fn_02005864
#endif /* REPLACE_fn_01e3ea9a */
#ifndef REPLACE_fn_01e3eb0c

/* sub_01e3eb0c (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3eb0c */
.globl fn_01e3eb0c
.type fn_01e3eb0c, @function
fn_01e3eb0c:
    [--sp] = {rets, r14-r4}
    r14 = r0
    r10 = [r0 + 0]
    r8 = r2
    r7 = r1
    call fn_01e3ea80
    r12 = 1867788
    r4 = [r12 + 0]
    r6 = [r12 + 8]
    r13 = r0
    call fn_02005860
    csync
    r9 = g_ram_5204
    r0 = [r9 + 0]
    r0 = [r0 + 16]
    r0 = r14 - r0
    r1 = 28
    r0 = r0 / r1 (s)
    r0 = r0 << 4
    r1 = 1008
    r0 &= r1
    r1 = 7170
    r0 |= r1
    [r12 + 16] = r0
    csync
    r1 = [r12 + 24]
    r0 = -2048
    r0 |= r1
    r2 = 4095
    r5 = r1 & r2
    if ((r1 & 2048) == 0) goto .L_01e3eb72
    r5 = r0
.L_01e3eb72:
    r0 = 1023
    r0 &= r4
    r1 = 625
    r0 = r1 - r0
    r2 = r6.b0 (u)
    r0 = r0 - r2
    r0 = r0.l (u)
    r6 = r0 + r5
    r4 = r7 % r1 (u)
    r11 = r6 - r4
    r7 = r7 / r1 (u)
    call fn_02005864
    ifs (r6 < 625) goto .L_01e3eba0
    ifs (r11 <= 624) goto .L_01e3eba4
.L_01e3eba0:
    if (r6 >= r4) goto .L_01e3ec00
.L_01e3eba4:
    r11 = r5 - r4
.L_01e3eba6:
    r0 = r7.l (u)
    r7 = r0 + 1
.globl L_code_01e3ebaa
L_code_01e3ebaa:
    r4 = r7.l (u)
    r7 = 0
    if (r4 > r13) goto .L_01e3ec76
    h[r10 + 34] = r8
    r0 = r8 >> 16
    h[r10 + 36] = r0
    call fn_02005860
    csync
    if (r4 != r13) goto .L_01e3ec14
    if (r4 != 0) goto .L_01e3ec14
    [r12 + 20] = r11
    csync
    r0 = [r9 + 0]
    r0 = [r0 + 16]
    r0 = r14 - r0
    r1 = 28
    r0 = r0 / r1 (s)
    r0 = r0 << 4
    r1 = 1008
    r0 &= r1
    r1 = 7173
    r0 |= r1
    [r12 + 16] = r0
    call fn_02005864
    r1 = 0
    r0 = r14
    call fn_01e3ea9a
    r7 = 1
    goto .L_01e3ec76
.L_01e3ec00:
    ifs (r6 > -1) goto fn_01e3ec7a
    ifs (r11 > -626) goto fn_01e3ec7a
    r0 = 625
    r0 = r0 - r4
    r11 = r0 + r5
    goto .L_01e3eba6
.L_01e3ec14:
    [r12 + 20] = r4
    csync
    r0 = [r9 + 0]
    r0 = [r0 + 16]
    r0 = r14 - r0
    r4 = 28
    r0 = r0 / r4 (s)
    r0 = r0 << 4
    r0 = r0 & 4080
    r1 = 16389
    r0 |= r1
    [r12 + 16] = r0
    call fn_02005864
    call fn_02005860
    csync
    [r12 + 20] = r11
    csync
    r0 = [r9 + 0]
    r0 = [r0 + 16]
    r0 = r14 - r0
    r0 = r0 / r4 (s)
    r0 = r0 << 4
    r1 = 1008
    r0 &= r1
    r1 = 7173
    r0 |= r1
    [r12 + 16] = r0
    call fn_02005864
    r1 = 1
    r7 = 1
    r0 = r14
    call fn_01e3ea9a
.L_01e3ec76:
    r0 = r7
    {pc, r14-r4} = [sp++]
#endif /* REPLACE_fn_01e3eb0c */
#ifndef REPLACE_fn_01e3ec7a

/* sub_01e3ec7a (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3ec7a */
.globl fn_01e3ec7a
.type fn_01e3ec7a, @function
fn_01e3ec7a:
    r11 = r5 - r4
    goto L_code_01e3ebaa
#endif /* REPLACE_fn_01e3ec7a */
#ifndef REPLACE_fn_01e3ec7e

/* sub_01e3ec7e (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3ec7e */
.globl fn_01e3ec7e
.type fn_01e3ec7e, @function
fn_01e3ec7e:
    [--sp] = {psr, rets, reti}
    [--sp] = {r12-r0}
    r8 = g_ram_5204
    r0 = [r8 + 0]
    r4 = [r0 + 16]
    r11 = 1867804
    r0 = [r11 + 12]
    r1 = [r11 + 20]
    r0 &= r1
    if ((r0 & 1) == 0) goto .L_01e3efd2
    [r11 + 16] |= 1
    r0 = [r4 + 4]
    if (r0 != 0) goto .L_01e3edde
    r6 = [r4 + 0]
    if (r6 == 0) goto .L_01e3edde
    r5 = r6 + 480
    r0 = b[r5 + 30] (u)
    if (r0 == 0) goto .L_01e3ecbc
    r0 += -1
    b[r5 + 30] = r0
.L_01e3ecbc:
    r7 = r6 + 324
    r0 = b[r7 + 19] (u)
    r9 = r6 + 92
    if (r0 == 7) goto .L_01e3ed94
    if (r0 == 6) goto .L_01e3ed84
    if (r0 != 2) goto .L_01e3edde
    r10 = h[r6 + 14] (u)
    r12 = r6 + 596
    r0 = b[r12 + 2] (u)
    if ((r0 & 1) == 0) goto .L_01e3ed16
    r1 = [r7 + 68]
    r2 = h[r1 + 16] (u)
    r2 = r2 & 15
    if (r2 > 6) goto .L_01e3ed10
    r3 = 1
    r2 = r3 << r2
    if ((r2 & 69) == 0) goto .L_01e3ed10
    r2 = b[r6 + 534] (u)
    r0 = r2 + 6
    b[r1 + 18] = r0
    r0 = r1 + 26
    r1 = r5 + 55
    call rom_memcpy
    r0 = b[r12 + 2] (u)
.L_01e3ed10:
    r0 &= 4294967294
    b[r12 + 2] = r0
.L_01e3ed16:
    r10 = r10 & 1
    if ((r0 & 2) == 0) goto .L_01e3ed52
    r1 = [r7 + 72]
    r2 = h[r1 + 16] (u)
    r2 = r2 & 15
    if (r2 > 6) goto .L_01e3ed4c
    r3 = 1
    r2 = r3 << r2
    if ((r2 & 69) == 0) goto .L_01e3ed4c
    r2 = b[r6 + 566] (u)
    r0 = r2 + 6
    b[r1 + 18] = r0
    r0 = r1 + 26
    r1 = r5 + 87
    call rom_memcpy
    r0 = b[r12 + 2] (u)
.L_01e3ed4c:
    r0 &= 4294967293
    b[r12 + 2] = r0
.L_01e3ed52:
    r1 = [r7 + 68]
    r0 = r4
    r2 = r10
    call fn_01e3d45a
    r1 = [r7 + 72]
    r2 = r10 ^ 1
    r0 = r4
    call fn_01e3d45a
    r0 = h[r7 + 2] (u)
    r1 = r0 & 4294959359
    r1 = r1 | 6656
    h[r7 + 2] = r1
    if ((r0 & 8192) != 0) goto .L_01e3edde
    r0 = 26
    h[r9 + 4] = r0
    h[r9 + 2] = r0
    goto .L_01e3edde
.L_01e3ed84:
    r0 = [r5 + 4]
    if (r0 == 0) goto .L_01e3ed94
    r3 = [r0 + 12]
    if (r3 == 0) goto .L_01e3ed94
    r0 = [r5 + 0]
    r2 = h[r6 + 52] (u)
    r1 = 1
    call r3
.L_01e3ed94:
    r0 = r4
    call fn_01e3f594
    r1 = b[r7 + 31] (u)
    if (r1 == 0) goto .L_01e3edcc
    r1 = h[r7 + 32] (u)
    r1 = r1 - r0
    r1 = r1.l (u)
    r1 += -1
    r2 = 32766
    if (r1 < r2) goto .L_01e3edcc
    r1 = 0
    b[r7 + 31] = r1
    h[r7 + 32] = r1
    r1 = h[r7 + 2] (u)
    r2 = r1 & 4294959359
    r2 = r2 | 7168
    h[r7 + 2] = r2
    if ((r1 & 8192) != 0) goto .L_01e3edcc
    r1 = 28
    h[r9 + 4] = r1
    h[r9 + 2] = r1
.L_01e3edcc:
    r1 = [r5 + 4]
    if (r1 == 0) goto .L_01e3edde
    r6 = [r1 + 12]
    if (r6 == 0) goto .L_01e3edde
    r3 = [r5 + 0]
    r2 = r0.l (u)
    r1 = 0
    r0 = r3
    call r6
.L_01e3edde:
    call fn_01e3e8a6
    r0 = [r4 + 0]
    if (r0 == 0) goto .L_01e3efca
    r2 = b[r0 + 616] (u)
    r1 = r0 + 324
    r3 = b[r1 + 19] (u)
    r5 = r2 + 1
    b[r0 + 616] = r5
    r2 = r3 & 4294967294
    r0 += 92
    if (r2 != 6) goto .L_01e3ee1c
    r2 = h[r1 + 2] (u)
    r3 = uextra(r2, p:8, l:5)
    if ((r2 & 2) != 0) goto .L_01e3ee46
    r5 = r2 & 4294967043
    r2 += 4
    r2 = r2 & 252
    r2 |= r5
    h[r1 + 2] = r2
    if (r3 != 30) goto .L_01e3ee4c
    goto .L_01e3eec8
.L_01e3ee1c:
    r2 = r3 | 2
    if (r2 != 3) goto .L_01e3eec8
    r2 = h[r1 + 2] (u)
    r5 = r5.b0 (u)
    r6 = 6
    r6 = r5 % r6 (u)
    r5 = r2 & 4294959359
    if (r6 == 0) goto .L_01e3ee96
    if (r3 == 3) goto .L_01e3eea0
    r3 = r5 | 4352
    h[r1 + 2] = r3
    if ((r2 & 8192) != 0) goto .L_01e3eec8
    r1 = 17
    goto .L_01e3eec4
.L_01e3ee46:
    r2 = r2 & 4294967043
    h[r1 + 2] = r2
.L_01e3ee4c:
    r5 = b[r1 + 23] (u)
    if (r5 == 0) goto .L_01e3ee54
    r5 = b[r1 + 24] (u)
    if (r5 == 0) goto .L_01e3eeae
.L_01e3ee54:
    r5 = [r1 + 84]
    r6 = r1 + 84
    if (r5 != r6) goto .L_01e3eeb4
    if ((r2 & 240) != 0) goto .L_01e3eeb4
    r5 = [r1 + 92]
    r6 = r1 + 92
    if (r5 == r6) goto .L_01e3f0f2
    r3 = r2 & 4294959359
    r3 = r3 | 7168
    h[r1 + 2] = r3
    if ((r2 & 8192) != 0) goto .L_01e3ee82
    r5 = 28
    h[r0 + 4] = r5
    h[r0 + 2] = r5
.L_01e3ee82:
    r0 = 64515
    r0 &= r3
    r2 += 4
    r2 = r2 & 252
    r0 |= r2
    h[r1 + 2] = r0
    goto .L_01e3eec8
.L_01e3ee96:
    if (r3 != 3) goto .L_01e3eea0
    r3 = r5 | 7680
    goto .L_01e3eebc
.L_01e3eea0:
    r3 = r5 | 6656
    h[r1 + 2] = r3
    if ((r2 & 8192) != 0) goto .L_01e3eec8
    r1 = 26
    goto .L_01e3eec4
.L_01e3eeae:
    if ((r2 & 252) == 0) goto .L_01e3eec8
.L_01e3eeb4:
    r3 = r2 & 4294959359
    r3 = r3 | 7680
.L_01e3eebc:
    h[r1 + 2] = r3
    if ((r2 & 8192) != 0) goto .L_01e3eec8
    r1 = 30
.L_01e3eec4:
    h[r0 + 4] = r1
    h[r0 + 2] = r1
.L_01e3eec8:
    r0 = [r4 + 0]
    if (r0 == 0) goto .L_01e3efca
    r1 = r0 + 324
    r2 = b[r1 + 19] (u)
    r2 &= 4294967294
    if (r2 != 6) goto .L_01e3eefa
    r2 = b[r1 + 23] (u)
    if (r2 == 0) goto .L_01e3eefa
    r2 = [r1 + 68]
    if (r2 != 0) goto .L_01e3eee4
    r2 = [r1 + 72]
    if (r2 == 0) goto .L_01e3effa
.L_01e3eee4:
    r2 = h[r1 + 28] (u)
    r3 = r1 + 28
    if (r2 != 0) goto .L_01e3eeee
.L_01e3eeea:
    r2 = 1
    h[r1 + 28] = r2
.L_01e3eeee:
    r0 = r2 + -1
    h[r3 + 0] = r0
    r0 = r4
    call fn_01e3d7ee
.L_01e3eefa:
    r0 = [r4 + 0]
    if (r0 == 0) goto .L_01e3efca
    r5 = r0 + 324
    r1 = b[r5 + 23] (u)
    r7 = r0 + 32
    if (r1 == 0) goto .L_01e3ef6a
    r0 = b[r5 + 19] (u)
    if (r0 != 7) goto .L_01e3ef6a
    r1 = b[r5 + 24] (u)
    r0 = b[r5 + 16] (u)
    if (r1 == 0) goto .L_01e3ef3e
    if (r0 != 0) goto .L_01e3ef6a
    r0 = h[r5 + 28] (u)
    if (r0 < 2) goto .L_01e3ef6a
    r0 = [r5 + 40]
    r1 = 15000
    if (r0 > r1) goto .L_01e3ef6a
    r1 = 1
    b[r5 + 16] = r1
    r1 = 0
    r0 = r0 >> 6
    h[r7 + 40] = r1
    if (r0 > 124) goto fn_01e3f12a
    r0 = 20496
    h[r7 + 42] = r0
    goto .L_01e3efca
.L_01e3ef3e:
    if (r0 == 0) goto .L_01e3ef6a
    r0 = 0
    b[r5 + 16] = r0
    r0 = [r5 + 4]
    r1 = 625
    r2 = r0 / r1 (s)
    h[r7 + 40] = r2
    r1 = r0 % r1 (s)
    r1 = r1 | 20480
    h[r7 + 42] = r1
    [r5 + 4] = r0
    r2 = [r5 + 12]
    r1 = r0 >> 1
    r0 = r1 << 1
    r2 += r0
    r0 = r4
    call fn_01e3eb0c
    goto .L_01e3efca
.L_01e3ef6a:
    r0 = b[r5 + 1] (u)
    if (r0 == 0) goto .L_01e3efa6
.L_01e3ef6e:
    r0 = b[r5 + 19] (u)
    if (r0 != 7) goto .L_01e3efc2
    r0 = b[r5 + 2] (u)
    if ((r0 & 1) != 0) goto .L_01e3efb0
    r0 = [r5 + 8]
    r1 = [r5 + 4]
    r1 += r0
    r1 += 100
    if (r1 > 1999) goto .L_01e3efc2
    r1 = [r5 + 12]
    r0 = r0 << 1
    r0 += r1
    r2 = r0 + 200
    r1 = 100
    r0 = r4
    call fn_01e3eb0c
    if (r0 == 0) goto .L_01e3efa0
    r0 = [r5 + 8]
    r0 += 100
    [r5 + 8] = r0
.L_01e3efa0:
    r0 = h[r7 + 4] (u)
    r0 = h[r7 + 2] (u)
    goto .L_01e3efc2
.L_01e3efa6:
    r0 = h[r7 + 56] (u)
    if (r0 == 0) goto .L_01e3ef6e
    r0 = 1
    b[r5 + 1] = r0
    goto .L_01e3efca
.L_01e3efb0:
    r0 = [r5 + 8]
    if (r0 < 100) goto .L_01e3efc2
    [r5 + 8] = 0
    r0 = [r5 + 12]
    h[r7 + 2] = r0
    r0 = r0 >> 16
    h[r7 + 4] = r0
.L_01e3efc2:
    r0 = h[r5 + 2] (u)
    r0 = r0 & 4294967292
    h[r5 + 2] = r0
.globl L_code_01e3efca
L_code_01e3efca:
.L_01e3efca:
    r0 = [r4 + 20]
    if (r0 == 0) goto .L_01e3efd2
    call fn_01e158ce
.L_01e3efd2:
    r0 = [r11 + 52]
    r1 = [r11 + 48]
    r0 &= r1
    if ((r0 & 1) == 0) goto .L_01e3efe4
    [r11 + 48] |= 256
.L_01e3efe4:
    r0 = [r11 + 28]
    r0 = r0.b0 (s)
    ifs (r0 > -1) goto .L_01e3eff2
    [r11 + 28] |= 64
.L_01e3eff2:
    {r12-r0} = [sp++]
    {psr, rets, reti} = [sp++]
    rti
.L_01e3effa:
    r3 = h[r1 + 2] (u)
    r2 = h[r1 + 28] (u)
    r3 = r3 & 2
    r5 = r3 | r2
    r3 = r1 + 28
    if (r5 == 0) goto .L_01e3eeea
    if (r2 != 0) goto .L_01e3eeee
    r2 = 0
    b[r1 + 24] = r2
    r2 = h[r1 + 2] (u)
    r3 = r2 & 4294959359
    r3 = r3 | 7680
    h[r1 + 2] = r3
    if ((r2 & 8192) != 0) goto .L_01e3f02a
    r1 = 30
    h[r0 + 96] = r1
    h[r0 + 94] = r1
.L_01e3f02a:
    call fn_02005860
    csync
    r0 = [r8 + 0]
    r0 = [r0 + 16]
    r0 = r4 - r0
    r5 = 28
    r0 = r0 / r5 (s)
    r0 = r0 << 4
    r6 = 2032
    r0 &= r6
    r1 = r6 + 18
    r0 |= r1
    [r11 + 0] = r0
    csync
    r0 = [r11 + 8]
    r1 = g_ram_f7ff
    r0 &= r1
    r7 = r0 | 2048
    call fn_02005864
    call fn_02005860
    csync
    [r11 + 4] = r7
    csync
    r0 = [r8 + 0]
    r0 = [r0 + 16]
    r0 = r4 - r0
    r0 = r0 / r5 (s)
    r0 = r0 << 4
    r0 &= r6
    r1 = r6 + 21
    r0 |= r1
    [r11 + 0] = r0
    call fn_02005864
    call fn_02005860
    csync
    r0 = [r8 + 0]
    r0 = [r0 + 16]
    r0 = r4 - r0
    r0 = r0 / r5 (s)
    r0 = r0 << 4
    r0 = r0 & 3056
    r1 = 9218
    r0 |= r1
    [r11 + 0] = r0
    csync
    r0 = [r11 + 8]
    r1 = 65471
    r0 &= r1
    r6 = r0 | 64
    call fn_02005864
    call fn_02005860
    csync
    [r11 + 4] = r6
    csync
    r0 = [r8 + 0]
    r0 = [r0 + 16]
    r0 = r4 - r0
    r0 = r0 / r5 (s)
    r0 = r0 << 4
    r0 = r0 & 3056
    r1 = 9221
    r0 |= r1
    [r11 + 0] = r0
    call fn_02005864
    goto .L_01e3eefa
.L_01e3f0f2:
    r5 = r3 + -1
    r6 = r5.b0 (u)
    r3 = 27
    if (r6 > 27) goto .L_01e3f114
    r3 = 19
    if (r6 == 25) goto .L_01e3f114
    r3 = r5
    if (r6 > 19) goto .L_01e3f114
    r3 = 19
    if ((r2 & 252) == 0) goto .L_01e3f114
    r3 = 28
.L_01e3f114:
    r5 = r3 & 31
    r6 = r2 & 4294959359
    r6 <= insert(r5, p:8, l:5)
    h[r1 + 2] = r6
    if ((r2 & 8192) != 0) goto .L_01e3eec8
    r1 = r3.b0 (u)
    goto .L_01e3eec4
#endif /* REPLACE_fn_01e3ec7e */
#ifndef REPLACE_fn_01e3f12a

/* sub_01e3f12a (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3f12a */
.globl fn_01e3f12a
.type fn_01e3f12a, @function
fn_01e3f12a:
    r0 = 20512
    h[r7 + 42] = r0
    goto L_code_01e3efca
#endif /* REPLACE_fn_01e3f12a */
#ifndef REPLACE_fn_01e3f132

/* sub_01e3f132 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3f132 */
.globl fn_01e3f132
.type fn_01e3f132, @function
fn_01e3f132:
    [--sp] = {rets, r7-r4}
    r4 = r2
    r5 = r1
    r6 = r0
    if (r4 == 0) goto .L_01e3f170
    r0 = r5 << 2
    r7 = r6 + r0
    r0 = 255
    call fn_01e3d420
    [r7 + 384] = r0
    if (r0 == 0) goto fn_01e3f178
    r1 = r6 + 30
    r3 = r6 + 32
    if (r5 != 0) goto .L_01e3f156
    r3 = r1
.L_01e3f156:
    r0 += 20
    call fn_01e3d43c
    r2 = r6 + 102
    r1 = r6 + 103
    h[r3 + 0] = r0
    if (r5 != 0) goto .L_01e3f16a
    r1 = r2
.L_01e3f16a:
    r0 = b[r1 + 0] (u)
    r0 &= 4294967294
    b[r1 + 0] = r0
.L_01e3f170:
    r0 = 1
    if (r4 != 0) goto .L_01e3f176
    r0 = 0
.L_01e3f176:
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e3f132 */
#ifndef REPLACE_fn_01e3f178

/* sub_01e3f178 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3f178 */
.globl fn_01e3f178
.type fn_01e3f178, @function
fn_01e3f178:
    r0 = 1
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e3f178 */
#ifndef REPLACE_fn_01e3f17c

/* sub_01e3f17c (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3f17c */
.globl fn_01e3f17c
.type fn_01e3f17c, @function
fn_01e3f17c:
    [--sp] = {rets, r11-r4}
    r10 = r0
    r0 = [r0 + 0]
    r4 = r0 + 56
    r3 = r0 + 58
    r9 = r1
    if (r2 != 0) goto .L_01e3f190
    r3 = r4
.L_01e3f190:
    r11 = h[r3 + 0] (u)
    r4 = r0 + 38
    r3 = r0 + 40
    if (r2 != 0) goto .L_01e3f1a0
    r3 = r4
.L_01e3f1a0:
    r3 = h[r3 + 0] (u)
    r6 = r0 + 42
    r4 = r0 + 44
    if (r2 != 0) goto .L_01e3f1ae
    r4 = r6
.L_01e3f1ae:
    r2 = h[r4 + 0] (u)
    r4 = r2 >> 8
    r7 = r1 + -8
    r6 = h[r7 + 16] (u)
    b[r7 + 18] = r4
    r4 = r2 << 4
    r4 = r4 & 48
    r2 = r2 << 6
    r5 = r2 & 512
    r4 |= r5
    r5 = r2 & 256
    r4 |= r5
    r5 = r3 & 15
    r1 = r3 >> 1
    r1 = r1 & 64
    r1 |= r5
    r3 = r3 << 1
    r3 = r3 & 128
    r1 |= r3
    r2 = r2 & 1024
    r1 |= r2
    r2 = r6 & 63488
    r1 |= r2
    r1 |= r4
    h[r7 + 16] = r1
    r1 = r11 >> 8
    r2 = r1 & 1
    r6 = r0 + 300
    b[r6 + 24] = r2
    if ((r1 & 1) == 0) goto .L_01e3f20a
    r1 = h[r6 + 26] (u)
    r1 |= 2
    h[r6 + 26] = r1
.L_01e3f20a:
    r1 = h[r0 + 88] (u)
    h[r7 + 22] = r1
    r1 = h[r0 + 52] (u)
    b[r7 + 19] = r1
    r1 = [r6 + 0]
    r2 = r1 >> 16
    r1 = r1 >> 8
    r1 = r1 | 192
    r1 = r1 ^ 63
    r1 = r1 - r2
    b[r7 + 20] = r1
    r1 = h[r7 + 16] (u)
    r1 &= 4294965247
    h[r7 + 16] = r1
    r2 = r0 + 340
    r3 = b[r2 + 3] (u)
    r4 = r11 & 15
    if (r3 != 1) goto .L_01e3f250
    r1 = b[r0 + 460] (u)
    if (r1 != 0) goto .L_01e3f250
    r1 = h[r0 + 608] (u)
    if (r1 != 2) goto .L_01e3f250
    r1 = 1867776
    [r1 + 0] |= 64
.L_01e3f250:
    r8 = r0 + 372
    if (r4 != 1) goto .L_01e3f290
    if (r3 == 1) goto .L_01e3f2c2
    if (r3 == 3) goto .L_01e3f2dc
    if (r3 != 2) goto .L_01e3f31e
    r1 = h[r7 + 16] (u)
    r2 = r1 & 15
    if (r2 > 6) goto .L_01e3f31e
    r3 = 1
    r3 <<= r2
    if ((r3 & 87) != 0) goto .L_01e3f314
    if (r2 != 5) goto .L_01e3f31e
    r0 = b[r0 + 496] (u)
    if (r0 != 0) goto .L_01e3f31e
    r0 = [r6 + 92]
    r0 = h[r0 + 16] (u)
    r0 = r0 & 15
    if (r0 == 1) goto .L_01e3f2f2
    goto .L_01e3f31e
.L_01e3f290:
    if ((r11 & 4) != 0) goto .L_01e3f2aa
    if ((r11 & 8) == 0) goto .L_01e3f314
    r0 = 0
    b[r7 + 18] = r0
    r0 = h[r7 + 16] (u)
    r0 = r0 & 4294965199
    r0 = r0 | 2064
    h[r7 + 16] = r0
    goto .L_01e3f386
.L_01e3f2aa:
    r0 = 0
    b[r7 + 18] = r0
    r0 = h[r7 + 16] (u)
    r0 = r0 & 4294965199
    r0 = r0 | 2064
    h[r7 + 16] = r0
    r0 = h[r6 + 26] (u)
    r0 &= 4294967293
    h[r6 + 26] = r0
    goto .L_01e3f386
.L_01e3f2c2:
    r0 = h[r7 + 16] (u)
    r0 = r0 & 15
    if (r0 == 3) goto .L_01e3f314
    if (r0 == 5) goto .L_01e3f314
    r0 = b[r2 + 14] (u)
    if (r0 > 2) goto .L_01e3f314
    r0 += 1
    b[r2 + 14] = r0
    goto .L_01e3f31e
.L_01e3f2dc:
    r1 = h[r7 + 16] (u)
    r3 = r1 & 15
    if (r3 > 6) goto .L_01e3f31e
    r4 = 1
    r3 = r4 << r3
    if ((r3 & 85) == 0) goto .L_01e3f30e
.L_01e3f2f2:
    r0 = b[r8 + 3] (u)
    r1 = uextra(r1, p:7, l:1)
    if (r0 != r1) goto .L_01e3f314
    r0 = r6 + 76
    r1 = r7 + 28
.globl L_code_01e3f304
L_code_01e3f304:
    r2 = 6
    call rom_memcmp
    if (r0 != 0) goto .L_01e3f314
    goto .L_01e3f31e
.L_01e3f30e:
    if ((r3 & 40) == 0) goto .L_01e3f318
.globl L_code_01e3f314
L_code_01e3f314:
.L_01e3f314:
    r0 = r9
    goto .L_01e3f460
.L_01e3f318:
    r0 = b[r0 + 496] (u)
    if (r0 == 0) goto fn_01e3f466
.L_01e3f31e:
    r0 = [r10 + 0]
    r4 = r0 + 340
    r1 = b[r4 + 3] (u)
    if (r1 != 2) goto .L_01e3f386
    r1 = h[r7 + 16] (u)
    r2 = r1 & 15
    if (r2 == 5) goto .L_01e3f346
    if (r2 != 3) goto .L_01e3f382
    r1 = uextra(r1, p:7, l:1)
    r2 = r7 + 28
    call fn_01e3d950
    goto .L_01e3f386
.L_01e3f346:
    r2 = h[r0 + 14] (u)
    r1 = r1 >> 2
    r1 = r1 & 16
    h[r0 + 22] = r1
    r1 = r2 << 2
    r1 = r1 & 4
    r2 = r1 | 1
    h[r0 + 26] = r2
    r2 = h[r7 + 16] (u)
    r2 = r2 >> 2
    r2 = r2 & 16
    h[r0 + 24] = r2
    r1 = r1 ^ 5
    h[r0 + 28] = r1
    r5 = 0
    b[r4 + 1] = r5
    r0 = [r4 + 52]
    call fn_01e03574
    r0 = [r4 + 56]
    call fn_01e03574
    [r4 + 52] = r5
    [r4 + 56] = r5
    goto .L_01e3f386
.L_01e3f382:
    call fn_0200587e
.L_01e3f386:
    r0 = [r8 + 112]
    if (r0 == 0) goto .L_01e3f398
    r2 = [r0 + 4]
    if (r2 == 0) goto .L_01e3f398
    r0 = [r8 + 108]
    r1 = r9
    call r2
.L_01e3f398:
    r1 = h[r7 + 16] (u)
    r0 = b[r7 + 18] (u)
    r1 = r1 & 48
    if (r1 != 16) goto .L_01e3f3aa
    if (r0 != 0) goto .L_01e3f3aa
    r5 = r9
    goto .L_01e3f43e
.L_01e3f3aa:
    r0 += 20
    r1 = r0 & 3
    r1 = 4 - r1
    r2 = 0
    if ((r0 & 3) == 0) goto .L_01e3f3be
    r2 = r1
.L_01e3f3be:
    r1 = h[r7 + 4] (u)
    r4 = r2 + r0
    if (r4 < r1) goto .L_01e3f3cc
    call fn_0200587e
    r1 = h[r7 + 4] (u)
.L_01e3f3cc:
    r0 = r1 + -16
    r5 = 0
    if (r4 > r0) goto .L_01e3f410
    call fn_02005860
    r0 = h[r7 + 4] (u)
    r1 = r4 + 32
    if (r1 >= r0) goto .L_01e3f40a
    r1 = [r7 + 0]
    r2 = r9 + r4
    [r2 + 8] = r1
    r1 = 65520
    r1 = r1 - r4
    r0 += r1
    h[r2 + 12] = r0
    r0 = 0
    b[r2 + 15] = r0
    [r2 + 0] = r2
    [r2 + 4] = r2
    r0 = r4 + 16
    h[r7 + 4] = r0
    r0 = r2 + 16
    call fn_01e034fa
.L_01e3f40a:
    call fn_02005864
    r5 = r9
.L_01e3f410:
    if ((r5 & 3) == 0) goto .L_01e3f41a
    call fn_0200587e
.L_01e3f41a:
    if (r5 != 0) goto .L_01e3f420
    call fn_0200587e
.L_01e3f420:
    r0 = r6 + 100
    r1 = r5
    call fn_01e1576e
    r0 = h[r5 + 8] (u)
    r0 = r0 & 48
    if (r0 == 48) goto .L_01e3f43e
    r0 = h[r6 + 52] (u)
    if (r0 > 2) goto .L_01e3f43e
    r0 = 3
    h[r6 + 52] = r0
.L_01e3f43e:
    r0 = [r8 + 112]
    if (r0 == 0) goto .L_01e3f450
    r2 = [r0 + 0]
    if (r2 == 0) goto .L_01e3f450
    r0 = [r8 + 108]
    r1 = r5
    call r2
.L_01e3f450:
    r0 = h[r5 + 8] (u)
    r0 = r0 & 48
    if (r0 != 16) goto .L_01e3f464
    r0 = b[r5 + 10] (u)
    if (r0 != 0) goto .L_01e3f464
    r0 = r5
.L_01e3f460:
    call fn_01e03574
.L_01e3f464:
    {pc, r11-r4} = [sp++]
#endif /* REPLACE_fn_01e3f17c */
#ifndef REPLACE_fn_01e3f466

/* sub_01e3f466 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3f466 */
.globl fn_01e3f466
.type fn_01e3f466, @function
fn_01e3f466:
    r0 = b[r2 + 28] (u)
    r1 = uextra(r1, p:6, l:1)
    if (r0 != r1) goto L_code_01e3f314
    r0 = r6 + 69
    r1 = r7 + 34
    goto L_code_01e3f304
#endif /* REPLACE_fn_01e3f466 */
#ifndef REPLACE_fn_01e3f47a

/* sub_01e3f47a (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3f47a */
.globl fn_01e3f47a
.type fn_01e3f47a, @function
fn_01e3f47a:
    [--sp] = {psr, rets, reti}
    [--sp] = {r10-r0}
    sp += -8
    r0 = g_ram_5204
    r0 = [r0 + 0]
    r10 = [r0 + 16]
    r0 = 1867816
    r1 = [r0 + 0]
    r2 = [r0 + 8]
    r1 &= r2
    if ((r1 & 256) == 0) goto .L_01e3f58a
    [r0 + 4] |= 256
    r0 = [r10 + 4]
    if (r0 != 0) goto .L_01e3f58a
    r5 = [r10 + 0]
    r8 = r5 + 324
    r0 = [r8 + 60]
    [sp] = r0
    r0 = [r8 + 64]
    [sp+4] = r0
    r0 = b[r8 + 19] (u)
    r9 = r0 & 4294967294
    if (r9 != 6) goto .L_01e3f516
    r0 = r5 + 103
    r1 = r5 + 102
.L_01e3f4d0:
    r2 = h[r5 + 16] (u)
    r3 = r0
    if ((r2 & 1) != 0) goto .L_01e3f4da
    r3 = r1
.L_01e3f4da:
    r3 = b[r3 + 0] (u)
    r4 = r1
    if ((r2 & 1) != 0) goto .L_01e3f4e4
    r4 = r0
.L_01e3f4e4:
    r4 = b[r4 + 0] (u)
    r7 = h[r5 + 16] (u)
    r6 = r2 & 1
    r2 = r7 & 1
    if (r2 != r6) goto .L_01e3f4d0
    r2 = r3 & 1
    r0 = r5
    r1 = r6
    call fn_01e3f132
    r1 = h[r8 + 2] (u)
    r1 |= 1
    h[r8 + 2] = r1
    r1 = 1
    if (r0 == 1) goto .L_01e3f510
    r1 = 0
.L_01e3f510:
    r8 = r4 & 1
    goto .L_01e3f54c
.L_01e3f516:
    r4 = h[r5 + 16] (u)
    r0 = r4 & 1
    r6 = r0 ^ 1
    r0 = r6 << 2
    r7 = r5 + r0
    r0 = 255
    call fn_01e3d420
    r1 = r5 + 30
    r3 = r5 + 32
    [r7 + 384] = r0
    if ((r4 & 1) == 0) goto .L_01e3f53a
    r3 = r1
.L_01e3f53a:
    r8 = 0
    r1 = 0
    if (r0 == 0) goto .L_01e3f548
    r0 += 20
    call fn_01e3d43c
    r1 = r0
.L_01e3f548:
    h[r3 + 0] = r1
    r1 = 1
.L_01e3f54c:
    r0 = sp + 0
    if (r1 == 0) goto .L_01e3f55c
    r1 = [r0+r6<<2]
    if (r1 == 0) goto .L_01e3f55c
    r0 = r10
    r2 = r6
    call fn_01e3f17c
.L_01e3f55c:
    if (r9 != 6) goto .L_01e3f584
    r1 = 1
    if (r6 == 0) goto .L_01e3f566
    r1 = 0
.L_01e3f566:
    r0 = sp + 0
    r7 = [r0+r1<<2]
    r0 = r5
    r2 = r8
    call fn_01e3f132
    if (r7 == 0) goto .L_01e3f584
    if (r0 != 1) goto .L_01e3f584
    r2 = 1
    if (r6 == 0) goto .L_01e3f57e
    r2 = 0
.L_01e3f57e:
    r0 = r10
    r1 = r7
    call fn_01e3f17c
.L_01e3f584:
    r0 = r10
    call fn_01e3d71e
.L_01e3f58a:
    sp += 8
    {r10-r0} = [sp++]
    {psr, rets, reti} = [sp++]
    rti
#endif /* REPLACE_fn_01e3f47a */
#ifndef REPLACE_fn_01e3f594

/* sub_01e3f594 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3f594 */
.globl fn_01e3f594
.type fn_01e3f594, @function
fn_01e3f594:
    [--sp] = rets
    r1 = 3
    call fn_01e3ea42
    r1 = 65535
    r0 += r1
    r0 = r0.l (u)
    pc = [sp++]
#endif /* REPLACE_fn_01e3f594 */
#ifndef REPLACE_fn_01e3f5a8

/* sub_01e3f5a8 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3f5a8 */
.globl fn_01e3f5a8
.type fn_01e3f5a8, @function
fn_01e3f5a8:
    [--sp] = rets
    r2 = r0
    r1 = [r2 + 0]
    r3 = b[r1 + 347] (u)
    r0 = 0
    if (r3 == 0) goto .L_01e3f5d6
    r1 = b[r1 + 348] (u)
    if (r1 == 1) goto .L_01e3f5d6
    r1 = 9
    r0 = r2
    call fn_01e3ea42
    r1 = r0
    r2 = 65408
    r0 = 1
    if ((r1 & r2) != 0) goto .L_01e3f5d6
    r0 = 0
.L_01e3f5d6:
    pc = [sp++]
#endif /* REPLACE_fn_01e3f5a8 */
#ifndef REPLACE_fn_01e3f5d8

/* sub_01e3f5d8 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3f5d8 */
.globl fn_01e3f5d8
.type fn_01e3f5d8, @function
fn_01e3f5d8:
    [--sp] = {rets, r5, r4}
    r4 = r0
    r1 = 1
    call fn_01e3ea42
    r1 = 32767
    r5 = r0 & r1
    r1 = 15
    r0 = r4
    call fn_01e3ea42
    r0 = r0 << 16
    r0 = r0 & 16711680
    r0 |= r5
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e3f5d8 */
#ifndef REPLACE_fn_01e3f5fc

/* sub_01e3f5fc (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3f5fc */
.globl fn_01e3f5fc
.type fn_01e3f5fc, @function
fn_01e3f5fc:
    [--sp] = {rets, r12-r4}
    r5 = r0
    r11 = [r5 + 0]
    r10 = 1867832
    r12 = 65535
    r8 = 0
.L_01e3f612:
    r0 = [r10 + 0]
    if ((r0 & 2) != 0) goto .L_01e3f6cc
    call fn_01e3e85e
    if (r0 != 0) goto .L_01e3f6cc
    r0 = b[r11 + 355] (u)
    if (r0 != 1) goto .L_01e3f644
    r1 = 3
    r0 = r5
    call fn_01e3ea42
    r0 += r12
    r4 = r0.l (u)
    r1 = 5
    r0 = r5
    call fn_01e3ea42
    r0 = r0.l (u)
    r0 += -1
    if (r4 == r0) goto .L_01e3f6cc
.L_01e3f644:
    r0 = r5
    call fn_01e3ea80
    r6 = r0
    r0 = r5
    call fn_01e3f5a8
    r7 = r6
    if (r0 == 0) goto .L_01e3f69e
    r1 = 9
    r0 = r5
    call fn_01e3ea42
    r7 = r0
    r0 = r5
    call fn_01e3f5d8
    r9 = r0
    r1 = 5
    r0 = r5
    call fn_01e3ea42
    r4 = r0
    r1 = 3
    r0 = r5
    call fn_01e3ea42
    r2 = b[r11 + 355] (u)
    r1 = uextra(r7, p:7, l:9)
    r7 = r6
    r7 += r1 * r9
    if (r2 == 0) goto .L_01e3f69e
    r0 += r12
    r0 = r4 - r0
    r0 = r0.l (u)
    if (r0 < 2) goto .L_01e3f69e
    r1 += 1
    if (r1 < r0) goto .L_01e3f69e
    r0 += -2
    r7 = r6
    r7 += r0 * r9
.L_01e3f69e:
    r0 = r5
    call fn_01e3ea80
    if (r6 != 0) goto .L_01e3f6aa
    if (r0 > r6) goto .L_01e3f612
.L_01e3f6aa:
    if (r0 < 5) goto .L_01e3f6cc
    r0 = [r10 + 0]
    if ((r0 & 2) != 0) goto .L_01e3f6cc
    call fn_01e3e85e
    if (r0 != 0) goto .L_01e3f6cc
    r0 = 625
    r0 = r7 * r0
    r0 = r0 + -2500
    if (r7 < 4) goto .L_01e3f6cc
    r8 = r0
.L_01e3f6cc:
    r0 = r8
    {pc, r12-r4} = [sp++]
#endif /* REPLACE_fn_01e3f5fc */
#ifndef REPLACE_fn_01e3f6d0

/* sub_01e3f6d0 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3f6d0 */
.globl fn_01e3f6d0
.type fn_01e3f6d0, @function
fn_01e3f6d0:
    [--sp] = rets
    r0 = 1899632
    [r0 + 0] |= 2
    r0 = r0 + -31800
    r1 = [r0 + 0]
    r1 &= 4294967291
    [r0 + 0] = r1
    [r0 + 0] |= 32
    [r0 + 0] |= 1
    r1 = [r0 + 0]
    if ((r1 & 256) == 0) goto .L_01e3f706
    r0 = [r0 + 0]
    r1 = -1024
    r0 &= r1
    if (r0 == 6144) goto .L_01e3f706
    call fn_0200587e
.L_01e3f706:
    pc = [sp++]
#endif /* REPLACE_fn_01e3f6d0 */
#ifndef REPLACE_fn_01e3f708

/* sub_01e3f708 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3f708 */
.globl fn_01e3f708
.type fn_01e3f708, @function
fn_01e3f708:
    [--sp] = {rets, r10-r4}
    r4 = r0
    r10 = [r4 + 0]
    r0 = 1867832
.L_01e3f716:
    r2 = [r0 + 0]
    if ((r2 & 8) == 0) goto .L_01e3f716
    r0 = r0 + 31796
.L_01e3f720:
    r2 = [r0 + 0]
    if ((r2 & 2048) != 0) goto .L_01e3f720
    r0 = [r0 + 0]
    r2 = 2047
    r0 &= r2
    r2 = 12
    r0 = r0 / r2 (u)
    r0 += r1
    r1 = 625
    r0 = r0 / r1 (u)
    r9 = r0 + 1
    r0 = r4
    call fn_01e3ea80
    r5 = r0
    r0 = r4
    call fn_01e3f5a8
    if (r0 == 0) goto .L_01e3f79c
    r1 = 9
    r0 = r4
    call fn_01e3ea42
    r6 = r0
    r0 = r4
    call fn_01e3f5d8
    r8 = r0
    r1 = 5
    r0 = r4
    call fn_01e3ea42
    r7 = r0
    r1 = 3
    r0 = r4
    call fn_01e3ea42
    r3 = b[r10 + 355] (u)
    r2 = uextra(r6, p:7, l:9)
    r1 = r5
    r1 += r2 * r8
    if (r3 == 0) goto .L_01e3f79e
    r3 = 65535
    r0 += r3
    r0 = r7 - r0
    r0 = r0.l (u)
    if (r0 < 2) goto .L_01e3f79e
    r2 += 1
    if (r2 < r0) goto .L_01e3f79e
    r0 += -2
    r5 += r0 * r8
.L_01e3f79c:
    r1 = r5
.L_01e3f79e:
    if (r1 > r9) goto .L_01e3f7a6
    call fn_0200587e
.L_01e3f7a6:
    {pc, r10-r4} = [sp++]
#endif /* REPLACE_fn_01e3f708 */
#ifndef REPLACE_fn_01e3f7a8

/* sub_01e3f7a8 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3f7a8 */
.globl fn_01e3f7a8
.type fn_01e3f7a8, @function
fn_01e3f7a8:
    [--sp] = {rets, r6-r4}
    r4 = r2
    r5 = r1
    r6 = r0
    call fn_02005860
    csync
    r0 = 1867804
    [r0 + 4] = r4
    csync
    r1 = g_ram_5204
    r1 = [r1 + 0]
    r1 = [r1 + 16]
    r1 = r6 - r1
    r2 = 28
    r1 = r1 / r2 (s)
    r1 = r1 << 4
    r1 = r1 & 4080
    r2 = r5 << 10
    r1 |= r2
    r1 = r1 | 5
    [r0 + 0] = r1
    {rets, r6-r4} = [sp++]
    goto fn_02005864
#endif /* REPLACE_fn_01e3f7a8 */
#ifndef REPLACE_fn_01e3f7e8

/* sub_01e3f7e8 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3f7e8 */
.globl fn_01e3f7e8
.type fn_01e3f7e8, @function
fn_01e3f7e8:
    [--sp] = {rets, r10-r4}
    r4 = r0
    r7 = [r4 + 0]
    r0 = r1
    call fn_01e3c95a
    r1 = g_ram_16d4
    r1 = [r1 + 0]
    r9 = r1 + r0
    r0 = r4
    call fn_01e3ea80
    r5 = r0
    if (r5 != 0) goto .L_01e3f80c
    call fn_0200587e
.L_01e3f80c:
    r0 = 625
    r6 = r9 / r0 (u)
    r0 = r4
    call fn_01e3f5d8
    r1 = b[r7 + 343] (u)
    if (r1 != 7) goto .L_01e3f824
    r6 = r6 % r0 (u)
.L_01e3f824:
    r2 = r6 + 1
    if (r5 < r2) goto .L_01e3f82c
    r0 = 0
.L_01e3f82c:
    r7 = r2 - r0
    r8 = 1867832
    [r8 + 8] = r7
    r0 = r7 >>> 16
    [r8 + 12] = r0
    r6 = 625
    r0 = r9 % r6 (u)
    r1 &= 4294967294
    [r8 + 4] = r0
    if (r1 != 6) goto .L_01e3f946
    r0 = r4
    call fn_01e3f5d8
    r1 = [r8 + 16]
    r1 = r6 - r1
    r2 = r5.l (u)
    r1 += r2 * r6
    r2 = r5 - r7
    r2 = r2.l (u)
    r3 = r0 + -1
    r5 = 0
    if (r2 != r3) goto .L_01e3f882
    r2 = [r8 + 16]
    r3 = [r8 + 4]
    r2 += r3
    r5 = 1
    if (r2 < 625) goto .L_01e3f882
    r5 = 0
.L_01e3f882:
    if (r9 < r1) goto .L_01e3f898
    r1 = r9 - r1
    r2 = r6
    r1 = r1 / r2 (u)
    r0 = r1 / r0 (u)
    r0 += r5
    r5 = r0 + 1
.L_01e3f898:
    r0 = r4
    call fn_01e3f5a8
    if (r0 == 0) goto .L_01e3f8ce
    r1 = 6
    r0 = r4
    call fn_01e3ea42
    r1 = uextra(r0, p:8, l:5)
    r2 = r0 & 63
    r10 = r5.l (u)
    r2 += r1 * r10
    r1 = 37
    r1 = r2 % r1 (u)
    r2 = 65472
    r0 &= r2
    r2 = r1 | r0
    r1 = 6
    r0 = r4
    call fn_01e3f7a8
    goto .L_01e3f8d0
.L_01e3f8ce:
    r10 = r5.l (u)
.L_01e3f8d0:
    r9 = [r4 + 0]
    r1 = 9
    r0 = r4
    call fn_01e3ea42
    r5 = r0
    r0 = uextra(r5, p:7, l:9)
    if (r0 >= r10) goto .L_01e3f8ec
    r1 = h[r9 + 350] (u)
    r0 += r1
.L_01e3f8ec:
    r7 = r0 - r10
    r1 = 2
    r0 = r4
    call fn_01e3ea42
    r6 = r0
    r0 = 511
    r0 &= r7
    r1 = r6 & 65024
    r2 = r1 | r0
    r1 = 2
    r0 = r4
    call fn_01e3f7a8
    r0 = r7 << 7
    r0 = r0.l (u)
    r1 = r5 & 63
    r0 |= r1
    r2 = r0 | 64
    r1 = 9
    r0 = r4
    call fn_01e3f7a8
    r0 = h[r9 + 350] (u)
    r6 <= insert(r0, p:0, l:9)
    r2 = r6.l (u)
    r1 = 2
    r0 = r4
    call fn_01e3f7a8
    r1 = 3
    r0 = r4
    call fn_01e3ea42
    r0 = r0.l (u)
    r2 = r0 + r10
    r1 = 3
    r0 = r4
    call fn_01e3f7a8
.L_01e3f946:
    [r8 + 0] |= 4
    {pc, r10-r4} = [sp++]
#endif /* REPLACE_fn_01e3f7e8 */
#ifndef REPLACE_fn_01e3f94c

/* sub_01e3f94c (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3f94c */
.globl fn_01e3f94c
.type fn_01e3f94c, @function
fn_01e3f94c:
    [--sp] = {rets, r4}
    r4 = 1867832
.L_01e3f954:
    r1 = [r4 + 0]
    if ((r1 & 8) != 0) goto .L_01e3f954
    call fn_01e3ea80
    r0 = [r4 + 0]
    r0 = r0.b0 (s)
    ifs (r0 > -1) goto .L_01e3f96e
    r0 = r4 + 31800
    [r0 + 0] |= 2
.L_01e3f96e:
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e3f94c */
/* embedded_rodata: rodata_btctrler_chan_tbl (0x01e3f970..0x01e3fa00) */
.globl emb_01e3f970
emb_01e3f970:
    .byte 0xf4, 0x01, 0xfa, 0x00, 0x96, 0x00, 0x64, 0x00, 0x4b, 0x00, 0x32, 0x00, 0x1e, 0x00, 0x14, 0x00
.globl emb_01e3f980
emb_01e3f980:
    .long fn_01e40c1a
    .byte 0x00, 0x00, 0x00, 0x00
    .long fn_01e40cda
    .long fn_01e40d1c
    .byte 0x00, 0x00, 0x00, 0x00
    .long fn_01e40dd4
.globl emb_01e3f998
emb_01e3f998:
    .byte 0x08, 0x00, 0x09, 0x40, 0xff, 0x06
.globl emb_01e3f99e
emb_01e3f99e:
    .byte 0x02, 0x00, 0x00, 0x80, 0xff, 0x0e
.globl emb_01e3f9a4
emb_01e3f9a4:
    .byte 0x00, 0x00, 0x00, 0x80, 0xff, 0x02
.globl emb_01e3f9aa
emb_01e3f9aa:
    .byte 0x0c, 0x00, 0x0c, 0x40, 0xff, 0x08
.globl emb_01e3f9b0
emb_01e3f9b0:
    .byte 0x0a, 0x00, 0x0b, 0x40, 0x0b, 0x00, 0x00, 0x80, 0x03, 0x00, 0x04, 0x40, 0x05, 0x40, 0x06, 0x00
    .byte 0x06, 0x40, 0xff, 0x0a
.globl emb_01e3f9c4
emb_01e3f9c4:
    .byte 0x03, 0x00, 0x04, 0x40, 0x05, 0x40, 0x06, 0x00, 0x06, 0x40, 0xff, 0x09
.globl emb_01e3f9d0
emb_01e3f9d0:
    .byte 0x05, 0x00, 0x06, 0x40, 0x06, 0x00, 0xff, 0x0c
.globl emb_01e3f9d8
emb_01e3f9d8:
    .byte 0x05, 0x00, 0x06, 0x40, 0x06, 0x00, 0xff, 0x0b
.globl emb_01e3f9e0
emb_01e3f9e0:
    .byte 0xff, 0xff, 0xff, 0xff, 0x1f, 0x00, 0x00, 0x00
.globl emb_01e3f9e8
emb_01e3f9e8:
    .long fn_01e418b6
    .byte 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    .byte 0x00, 0x00, 0x00, 0x00
#ifndef REPLACE_fn_01e3fa00

/* sub_01e3fa00 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3fa00 */
.globl fn_01e3fa00
.type fn_01e3fa00, @function
fn_01e3fa00:
    [--sp] = {rets, r5, r4}
    r5 = g_ram_160c
    r0 = [r5 + 0]
    if (r0 == 0) goto .L_01e3fa3a
    r4 = [r0 + 4]
    if (r4 == 0) goto .L_01e3fa3a
    r0 = [r4 + 0]
    if (r0 == 0) goto .L_01e3fa18
    call fn_01e3d0ce
.L_01e3fa18:
    r0 = [r4 + 20]
    if (r0 == 0) goto .L_01e3fa24
    call fn_01e035a0
    [r4 + 20] = 0
.L_01e3fa24:
    r0 = r4
    call fn_01e035a6
    r0 = [r5 + 0]
    r4 = 0
    [r0 + 4] = r4
    b[r0 + 0] = r4
    if (r0 == 0) goto .L_01e3fa3a
    call fn_01e035a6
    [r5 + 0] = r4
.L_01e3fa3a:
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e3fa00 */
#ifndef REPLACE_fn_01e3fa3c

/* sub_01e3fa3c (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3fa3c */
.globl fn_01e3fa3c
.type fn_01e3fa3c, @function
fn_01e3fa3c:
    [--sp] = {rets, r4}
    r4 = r0
    r0 = [r4 + 252]
    if (r0 == 0) goto .L_01e3fa50
    call fn_01e035a0
    r0 = 0
    [r4 + 252] = r0
.L_01e3fa50:
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e3fa3c */
#ifndef REPLACE_fn_01e3fa52

/* sub_01e3fa52 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3fa52 */
.globl fn_01e3fa52
.type fn_01e3fa52, @function
fn_01e3fa52:
    [--sp] = {rets, r4}
    r4 = r0
    r0 = [r4 + 256]
    if (r0 == 0) goto .L_01e3fa66
    call fn_01e035a0
    r0 = 0
    [r4 + 256] = r0
.L_01e3fa66:
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e3fa52 */
#ifndef REPLACE_fn_01e3fa68

/* sub_01e3fa68 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3fa68 */
.globl fn_01e3fa68
.type fn_01e3fa68, @function
fn_01e3fa68:
    [--sp] = {rets, r7-r4}
    r4 = r0
    call fn_02005860
    r5 = r4 + 168
    r0 = [r5 + 60]
    r6 = r5 + 60
    if (r0 == r6) goto .L_01e3fa96
.L_01e3fa7e:
    r1 = [r0 + 0]
    r2 = [r0 + 4]
    r7 = [r0 + 0]
    [r1 + 4] = r2
    [r2 + 0] = r1
    [r0 + 0] = r0
    [r0 + 4] = r0
    call fn_01e035a6
    r0 = r7
    if (r7 != r6) goto .L_01e3fa7e
.L_01e3fa96:
    call fn_02005864
    call fn_02005860
    r0 = [r5 + 68]
    r6 = r5 + 68
    if (r0 == r6) goto .L_01e3fac0
.L_01e3faa8:
    r1 = [r0 + 0]
    r2 = [r0 + 4]
    r7 = [r0 + 0]
    [r1 + 4] = r2
    [r2 + 0] = r1
    [r0 + 0] = r0
    [r0 + 4] = r0
    call fn_01e035a6
    r0 = r7
    if (r7 != r6) goto .L_01e3faa8
.L_01e3fac0:
    call fn_02005864
    call fn_02005860
    r0 = [r5 + 76]
    r6 = r5 + 76
    if (r0 == r6) goto .L_01e3faea
.L_01e3fad2:
    r1 = [r0 + 0]
    r2 = [r0 + 4]
    r7 = [r0 + 0]
    [r1 + 4] = r2
    [r2 + 0] = r1
    [r0 + 0] = r0
    [r0 + 4] = r0
    call fn_01e035a6
    r0 = r7
    if (r7 != r6) goto .L_01e3fad2
.L_01e3faea:
    call fn_02005864
    r0 = [r5 + 12]
    r6 = r5 + 12
    if (r0 == r6) goto .L_01e3fb0e
.L_01e3faf6:
    r1 = [r0 + 0]
    r2 = [r0 + 4]
    r7 = [r0 + 0]
    [r1 + 4] = r2
    [r2 + 0] = r1
    [r0 + 0] = r0
    [r0 + 4] = r0
    call fn_01e035a6
    r0 = r7
    if (r7 != r6) goto .L_01e3faf6
.L_01e3fb0e:
    r0 = [r4 + 0]
    if (r0 == 0) goto .L_01e3fb16
    call fn_01e3d0ce
.L_01e3fb16:
    r0 = [r4 + 52]
    r1 = [r4 + 56]
    [r0 + 4] = r1
    [r1 + 0] = r0
    r0 = r4 + 52
    [r4 + 52] = r0
    [r4 + 56] = r0
    r0 = h[r5 + 0] (u)
    r1 = g_ram_4f98
    r2 = h[r1 + 0] (u)
    r0 = r0 & 15
    r3 = 1
    r0 = r3 << r0
    r0 = r2 & ~r0
    h[r1 + 0] = r0
    r0 = b[r1 + 2] (u)
    r0 += -1
    b[r1 + 2] = r0
    r0 = r4
    {rets, r7-r4} = [sp++]
    goto fn_01e035a6
#endif /* REPLACE_fn_01e3fa68 */
#ifndef REPLACE_fn_01e3fb4e

/* sub_01e3fb4e (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3fb4e */
.globl fn_01e3fb4e
.type fn_01e3fb4e, @function
fn_01e3fb4e:
    [--sp] = {rets, r6-r4}
    r4 = r0
    r5 = h[r4 + 168] (u)
    call fn_01e410ba
    if (r5 != r0) goto .L_01e3fb76
    r0 = g_ram_1608
    r1 = 0
    h[r0 + 0] = r1
    [r4 + 328] = r1
    r1 = [r4 + 332]
    if (r1 == 0) goto .L_01e3fb76
    r0 = 0
    call r1
.L_01e3fb76:
    r5 = g_ram_4f48
    r1 = 0
    r6 = 0
    r0 = r5
    call rom_os_mutex_pend
    r0 = r4
    call fn_01e3fa3c
    r0 = r4
    call fn_01e3fa52
    r0 = r4 + 72
    h[r0 + 40] = r6
    b[r0 + 4] = r6
    [r0 + 0] = r6
    r0 = r4
    call fn_01e3fa68
    r0 = r5
    {rets, r6-r4} = [sp++]
    goto rom_os_mutex_post
#endif /* REPLACE_fn_01e3fb4e */
#ifndef REPLACE_fn_01e3fba4

/* sub_01e3fba4 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3fba4 */
.globl fn_01e3fba4
.type fn_01e3fba4, @function
fn_01e3fba4:
    [--sp] = {rets, r6-r4}
    call fn_01e3fa00
    r4 = g_ram_4f28
    r0 = b[r4 + 114] (u)
    if (r0 == 0) goto .L_01e3fbca
    r0 = [r4 + 116]
    r5 = r4 + 116
    if (r0 == r5) goto .L_01e3fbca
.L_01e3fbbe:
    r6 = [r0 ++= -52]
    call fn_01e3fb4e
    r0 = r6
    if (r6 != r5) goto .L_01e3fbbe
.L_01e3fbca:
    r0 = [r4 + 24]
    if (r0 == 0) goto .L_01e3fbd4
    r0 = r4 + 8
    call fn_01e035b0
.L_01e3fbd4:
    call fn_01e3d1b2
    r0 = [r4 + 4]
    if (r0 == 0) goto .L_01e3fbe0
    call fn_01e035d4
.L_01e3fbe0:
    r0 = r4 + 32
    r1 = 0
    {rets, r6-r4} = [sp++]
    goto rom_os_mutex_del
#endif /* REPLACE_fn_01e3fba4 */
#ifndef REPLACE_fn_01e3fbec

/* sub_01e3fbec (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3fbec */
.globl fn_01e3fbec
.type fn_01e3fbec, @function
fn_01e3fbec:
    [--sp] = {rets, r7-r4}
    sp += -32
    r4 = r2
    r5 = r1
    r6 = r0
    r7 = sp + 16
    r0 = r7 + 3
    r1 = 0
    r2 = 13
    call rom_memset
    r0 = b[r5 + 2] (u)
    b[sp+18] = r0
    r0 = b[r5 + 1] (u)
    r1 = b[r5 + 0] (u)
    r1 <= insert(r0, p:8, l:24)
    h[sp+16] = r1
    r5 = sp + 0
    r0 = r6
    r1 = r7
    r2 = r5
    call fn_01e145ac
    r2 = 3
    r0 = r4
    r1 = r5
    call rom_memcpy
    sp += 32
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e3fbec */
#ifndef REPLACE_fn_01e3fc2e

/* sub_01e3fc2e (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3fc2e */
.globl fn_01e3fc2e
.type fn_01e3fc2e, @function
fn_01e3fc2e:
    [--sp] = {rets, r7-r4}
    sp += -40
    r5 = r1
    r4 = r0
    r0 = 0
    r1 = 1981184
.L_01e3fc3e:
    r2 = [r1 + 0]
    r3 = sp + 2
    r3 += r0
    b[r3 + 0] = r2
    r2 = [r1 + 4]
    r0 += 2
    b[r3 + 1] = r2
    if (r0 < 6) goto .L_01e3fc3e
    r0 = b[sp+4] (u)
    r0 = r0 & 63
    r0 |= 64
    b[sp+4] = r0
    r6 = sp + 24
    r0 = r6 + 3
    r1 = 0
    r2 = 13
    call rom_memset
    r0 = b[sp+4] (u)
    r1 = b[sp+3] (u)
    r2 = b[sp+2] (u)
    b[sp+26] = r0
    r2 <= insert(r1, p:8, l:24)
    h[sp+24] = r2
    r7 = sp + 8
    r0 = r5
    r1 = r6
    r2 = r7
    call fn_01e145ac
    r2 = 3
    r0 = r4
    r1 = r7
    call rom_memcpy
    r0 = r4 + 3
    r1 = sp + 2
    r2 = 3
    call rom_memcpy
    sp += 40
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e3fc2e */
#ifndef REPLACE_fn_01e3fca6

/* sub_01e3fca6 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3fca6 */
.globl fn_01e3fca6
.type fn_01e3fca6, @function
fn_01e3fca6:
    [--sp] = {rets, r6-r4}
    r5 = g_ram_4f28
    r0 = g_ram_4fb0
    [r5 + 0] = r0
    r0 = r5 + 128
    r1 = emb_01e3f9e0
    r2 = 5
    call rom_memcpy
    r0 = r5 + 32
    call rom_os_mutex_create
    r0 = r5 + 116
    [r5 + 116] = r0
    [r5 + 120] = r0
    r4 = g_ram_163e
    r0 = r4 + 118
    [r0 + 0] = r0
    [r0 + 4] = r0
    r1 = r0 + 12
    [r0 + 12] = r1
    [r0 + 16] = r1
    r0 = g_ram_1610
    r6 = 1
    b[r0 + 0] = r6
    r1 = g_ram_1614
    r0 = [r5 + 0]
    b[r1 + 0] = r6
    r1 = g_ram_1618
    b[r1 + 0] = r6
    r1 = 512
    call fn_01e15360
    [r5 + 4] = r0
    if (r0 != 0) goto .L_01e3fd16
    call fn_0200587e
.L_01e3fd16:
    call fn_01e3d31c
    r0 = r5 + 8
    r1 = ro_01e378cb
    r2 = fn_01e40e16
    r3 = g_ram_154c
    call fn_01e153f8
    r0 = 0
    h[r4 + 6] = r0
    h[r4 + 4] = r0
    r1 = g_ram_1564
    r2 = h[r1 + 16] (u)
    r1 = b[r1 + 8] (u)
    h[r4 + 2] = r0
    h[r4 + 0] = r6
    h[r4 + 18] = r2
    b[r4 + 16] = r1
    r0 = 7
    b[r4 + 30] = r0
    r0 = 27
    h[r4 + 32] = r0
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e3fca6 */
#ifndef REPLACE_fn_01e3fd54

/* tk5_algo_list_find_by_half (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3fd54 */
.globl fn_01e3fd54
.type fn_01e3fd54, @function
fn_01e3fd54:
.globl tk5_algo_list_find_by_half
.set tk5_algo_list_find_by_half, fn_01e3fd54
    [--sp] = {rets, r4}
    r3 = g_ram_4f28
    r2 = b[r3 + 114] (u)
    r1 = r0
    r0 = 0
    if (r2 == 0) goto .L_01e3fd82
    r2 = [r3 + 116]
    r3 += 116
    if (r2 == r3) goto .L_01e3fd82
.L_01e3fd6e:
    r4 = h[r2 + 116] (u)
    if (r4 == r1) goto .L_01e3fd7e
    r2 = [r2 + 0]
    if (r2 != r3) goto .L_01e3fd6e
    {pc, r4} = [sp++]
.L_01e3fd7e:
    r0 = r2 + -52
.L_01e3fd82:
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e3fd54 */
#ifndef REPLACE_fn_01e3fd84

/* sub_01e3fd84 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3fd84 */
.globl fn_01e3fd84
.type fn_01e3fd84, @function
fn_01e3fd84:
    r1 = r0
    r2 = [r1 + 116]
    r0 = 0
    if (r2 != 0) goto .L_01e3fd90
    r0 = 1
    [r1 + 116] = r0
.L_01e3fd90:
    rts
#endif /* REPLACE_fn_01e3fd84 */
#ifndef REPLACE_fn_01e3fd92

/* sub_01e3fd92 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3fd92 */
.globl fn_01e3fd92
.type fn_01e3fd92, @function
fn_01e3fd92:
    [--sp] = {r3}
    [--sp] = {rets, r6-r4}
    sp += -12
    r5 = r2
    r6 = r1
    r4 = r0
    r1 = sp + 28
    [sp+8] = r1
    r0 = r5
    call fn_01e15452
    if (r0 < 48) goto .L_01e3fdb0
    call fn_0200587e
.L_01e3fdb0:
    b[r4 + 120] = r6
    if (r5 == 0) goto .L_01e3fdc8
    r2 = sp + 28
    [sp+8] = r2
    r0 = r4 + 121
    r1 = r5
    call fn_01e15546
    r1 = r0 + 1
    goto .L_01e3fdca
.L_01e3fdc8:
    r1 = 1
.L_01e3fdca:
    r0 = [r4 ++= 120]
    [sp+4] = r1
    r1 = 0
    r2 = 0
    r3 = 3
    [sp] = r4
    call fn_01e3d87a
    sp += 12
    {rets, r6-r4} = [sp++]
    sp += 4
    rts
#endif /* REPLACE_fn_01e3fd92 */
#ifndef REPLACE_fn_01e3fde4

/* sub_01e3fde4 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3fde4 */
.globl fn_01e3fde4
.type fn_01e3fde4, @function
fn_01e3fde4:
    [--sp] = {rets, r4}
    sp += -12
    r1 = sp + 24
    [sp+8] = r1
    r1 = 5
    b[r0 + 120] = r1
    r4 = [r0 ++= 120]
    r1 = 1
    [sp+4] = r1
    r2 = fn_01e40c0a
    r1 = 0
    r3 = 3
    [sp] = r0
    r0 = r4
    call fn_01e3d87a
    sp += 12
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e3fde4 */
#ifndef REPLACE_fn_01e3fe10

/* sub_01e3fe10 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3fe10 */
.globl fn_01e3fe10
.type fn_01e3fe10, @function
fn_01e3fe10:
    [--sp] = {rets, r7-r4}
    sp += -12
    r6 = r3
    r7 = r2
    r4 = r1
    r5 = r0
    r1 = sp + 32
    [sp+8] = r1
    r0 = r6
    call fn_01e15452
    if (r0 < 48) goto .L_01e3fe2e
    call fn_0200587e
.L_01e3fe2e:
    b[r5 + 120] = r7
    if (r6 == 0) goto .L_01e3fe46
    r2 = sp + 32
    [sp+8] = r2
    r0 = r5 + 121
    r1 = r6
    call fn_01e15546
    r1 = r0 + 1
    goto .L_01e3fe48
.L_01e3fe46:
    r1 = 1
.L_01e3fe48:
    r0 = [r5 ++= 120]
    [sp+4] = r1
    r2 = 0
    r3 = 3
    [sp] = r5
    r1 = r4
    call fn_01e3d87a
    sp += 12
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e3fe10 */
#ifndef REPLACE_fn_01e3fe5e

/* sub_01e3fe5e (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3fe5e */
.globl fn_01e3fe5e
.type fn_01e3fe5e, @function
fn_01e3fe5e:
    [--sp] = {r3, r2}
    [--sp] = {rets, r8-r4}
    sp += -4
    r4 = r1
    r5 = r0
    if (r5 > 239) goto .L_01e3fe9c
    r0 = g_ram_1564
    r1 = b[r0 + 7] (u)
    r0 = 0
    if ((r1 & 32) == 0) goto .L_01e3fef0
    r1 = r5 + -1
    r2 = 8
    r2 = r1 / r2 (s)
    r3 = g_ram_161c
    r2 = b[r2+r3] (u)
    r1 = r1 & 7
    r3 = 1
    r1 = r3 << r1
    if ((r2 & r1) == 0) goto .L_01e3fef0
.L_01e3fe9c:
    r1 = sp + 28
    [sp] = r1
    r0 = r4
    call fn_01e15452
    r8 = g_ram_4f28
    r2 = [r8 + 4]
    r7 = r0
    r1 = r7 + 3
    r0 = r2
    call fn_01e156d8
    r6 = r0
    if (r6 == 0) goto .L_01e3fec4
    r0 = r7 + 1
    b[r6 + 1] = r0
    goto .L_01e3fece
.L_01e3fec4:
    call fn_0200587e
    call fn_0200587e
    r6 = 0
.L_01e3fece:
    r0 = 62
    b[r6 + 0] = r0
    b[r6 + 2] = r5
    r2 = sp + 28
    [sp] = r2
    r0 = r6 + 3
    r1 = r4
    call fn_01e15546
    r0 = r6
    call fn_01e157ba
    r0 = r8 + 8
    call fn_01e157e4
    r0 = 1
.L_01e3fef0:
    sp += 4
    {rets, r8-r4} = [sp++]
    sp += 8
    rts
#endif /* REPLACE_fn_01e3fe5e */
#ifndef REPLACE_fn_01e3fef8

/* sub_01e3fef8 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3fef8 */
.globl fn_01e3fef8
.type fn_01e3fef8, @function
fn_01e3fef8:
    [--sp] = {rets, r5, r4}
    sp += -12
    r4 = r1
    r5 = r0
    if (r2 > 3) goto .L_01e3ff18
    r0 = r2
    r2 = 0
    tbb [r0]
.Ljtbl_01e3ff0a:
    .byte (.L_01e3ff2a - .Ljtbl_01e3ff0a) / 2
    .byte (.L_01e3ff0e - .Ljtbl_01e3ff0a) / 2
    .byte (.L_01e3ff1e - .Ljtbl_01e3ff0a) / 2
    .byte (.L_01e3ff28 - .Ljtbl_01e3ff0a) / 2
.L_01e3ff0e:
    if (r4 != 0) goto .L_01e3ff14
    call fn_0200587e
.L_01e3ff14:
    r2 = b[r4 + 21] (u)
    goto .L_01e3ff2a
.L_01e3ff18:
    call fn_0200587e
    goto .L_01e3ff2a
.L_01e3ff1e:
    if (r4 != 0) goto .L_01e3ff24
    call fn_0200587e
.L_01e3ff24:
    r2 = b[r4 + 22] (u)
    goto .L_01e3ff2a
.L_01e3ff28:
    r2 = 26
.L_01e3ff2a:
    r3 = h[r5 + 168] (u)
    r4 = h[r5 + 30] (u)
    r0 = h[r5 + 32] (u)
    r1 = h[r5 + 34] (u)
    [sp+8] = r1
    [sp+4] = r0
    r1 = ro_01e378d6
    r0 = 3
    [sp] = r4
    call fn_01e3fe5e
    sp += 12
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e3fef8 */
#ifndef REPLACE_fn_01e3ff48

/* sub_01e3ff48 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3ff48 */
.globl fn_01e3ff48
.type fn_01e3ff48, @function
fn_01e3ff48:
    [--sp] = {rets, r7-r4}
    r4 = r2
    r7 = r1
    r5 = r0
    r0 = 16
    call fn_01e1582e
    r6 = r0
    if (r6 == 0) goto .L_01e3ff72
    call fn_02005860
    [r6 + 8] = r7
    [r6 + 12] = r4
    r0 = r5 + 236
    r1 = [r0 + 4]
    [r0 + 4] = r6
    [r6 + 0] = r0
    [r6 + 4] = r1
    [r1 + 0] = r6
    goto .L_01e3ff7a
.L_01e3ff72:
    call fn_0200587e
    call fn_02005860
.L_01e3ff7a:
    {rets, r7-r4} = [sp++]
    goto fn_02005864
#endif /* REPLACE_fn_01e3ff48 */
#ifndef REPLACE_fn_01e3ff80

/* sub_01e3ff80 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3ff80 */
.globl fn_01e3ff80
.type fn_01e3ff80, @function
fn_01e3ff80:
    [--sp] = {rets, r7-r4}
    r4 = r2
    r7 = r1
    r5 = r0
    r0 = 16
    call fn_01e1582e
    r6 = r0
    if (r6 == 0) goto .L_01e3ffaa
    call fn_02005860
    [r6 + 8] = r7
    [r6 + 12] = r4
    r0 = r5 + 244
    r1 = [r0 + 4]
    [r0 + 4] = r6
    [r6 + 0] = r0
    [r6 + 4] = r1
    [r1 + 0] = r6
    goto .L_01e3ffb2
.L_01e3ffaa:
    call fn_0200587e
    call fn_02005860
.L_01e3ffb2:
    {rets, r7-r4} = [sp++]
    goto fn_02005864
#endif /* REPLACE_fn_01e3ff80 */
#ifndef REPLACE_fn_01e3ffb8

/* sub_01e3ffb8 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3ffb8 */
.globl fn_01e3ffb8
.type fn_01e3ffb8, @function
fn_01e3ffb8:
    [--sp] = {rets, r4}
    sp += -4
    r4 = r1
    r3 = r0
    if (r2 == 0) goto .L_01e3ffca
    if (r2 != 3) goto .L_01e3ffce
    r2 = 26
    goto .L_01e3ffd2
.L_01e3ffca:
    r2 = 0
    goto .L_01e3ffd2
.L_01e3ffce:
    call fn_0200587e
.L_01e3ffd2:
    r3 = h[r3 + 168] (u)
    r1 = ro_01e378dc
    if (r4 == 0) goto .L_01e3ffe2
    r4 += 21
    goto .L_01e3ffe4
.L_01e3ffe2:
    r4 = 0
.L_01e3ffe4:
    r0 = 4
    [sp] = r4
    call fn_01e3fe5e
    sp += 4
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e3ffb8 */
#ifndef REPLACE_fn_01e3ffee

/* sub_01e3ffee (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3ffee */
.globl fn_01e3ffee
.type fn_01e3ffee, @function
fn_01e3ffee:
    [--sp] = {rets, r5, r4}
    sp += -4
    r3 = g_ram_1564
    r3 = b[r3 + 145] (u)
    r5 = r1
    r4 = r0
    if (r3 != 0) goto .L_01e40052
    if (r2 > 4) goto .L_01e4001e
    r0 = r2
    r2 = 0
    tbb [r0]
.Ljtbl_01e4000c:
    .byte (.L_01e40036 - .Ljtbl_01e4000c) / 2
    .byte (.L_01e40012 - .Ljtbl_01e4000c) / 2
    .byte (.L_01e40024 - .Ljtbl_01e4000c) / 2
    .byte (.L_01e40030 - .Ljtbl_01e4000c) / 2
    .byte (.L_01e40034 - .Ljtbl_01e4000c) / 2
    .byte 0x00 /* tbb align pad */
.L_01e40012:
    r0 = [r4 + 0]
    r1 = 17
    call fn_01e3daea
    r2 = b[r5 + 21] (u)
    goto .L_01e40036
.L_01e4001e:
    call fn_0200587e
    goto .L_01e40036
.L_01e40024:
    r0 = [r4 + 0]
    r1 = 17
    call fn_01e3daea
    r2 = b[r5 + 22] (u)
    goto .L_01e40036
.L_01e40030:
    r2 = 26
    goto .L_01e40036
.L_01e40034:
    r2 = 34
.L_01e40036:
    r0 = b[r4 + 67] (u)
    r5 = 1
    if (r0 != 0) goto .L_01e40040
    r5 = 0
.L_01e40040:
    r3 = h[r4 + 168] (u)
    r1 = ro_01e378f4
    r0 = 8
    [sp] = r5
    call fn_01e3cbc6
.L_01e40052:
    sp += 4
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e3ffee */
#ifndef REPLACE_fn_01e40056

/* sub_01e40056 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e40056 */
.globl fn_01e40056
.type fn_01e40056, @function
fn_01e40056:
    [--sp] = {rets, r5, r4}
    r5 = r2
    r3 = r1
    r4 = r0
    if (r5 > 4) goto .L_01e40076
    r2 = 0
    tbb [r5]
.Ljtbl_01e40066:
    .byte (.L_01e4008c - .Ljtbl_01e40066) / 2
    .byte (.L_01e4006c - .Ljtbl_01e40066) / 2
    .byte (.L_01e4007c - .Ljtbl_01e40066) / 2
    .byte (.L_01e40086 - .Ljtbl_01e40066) / 2
    .byte (.L_01e4008a - .Ljtbl_01e40066) / 2
    .byte 0x00 /* tbb align pad */
.L_01e4006c:
    if (r3 != 0) goto .L_01e40072
    call fn_0200587e
.L_01e40072:
    r2 = b[r3 + 21] (u)
    goto .L_01e4008c
.L_01e40076:
    call fn_0200587e
    goto .L_01e4008c
.L_01e4007c:
    if (r3 != 0) goto .L_01e40082
    call fn_0200587e
.L_01e40082:
    r2 = b[r3 + 22] (u)
    goto .L_01e4008c
.L_01e40086:
    r2 = 26
    goto .L_01e4008c
.L_01e4008a:
    r2 = 34
.L_01e4008c:
    r3 = h[r4 + 168] (u)
    r1 = ro_01e378f8
    r0 = 48
    {rets, r5, r4} = [sp++]
    goto fn_01e3cbc6
#endif /* REPLACE_fn_01e40056 */
#ifndef REPLACE_fn_01e4009e

/* sub_01e4009e (jieli_sdk_btctrler, jieli_sdk) @ 0x01e4009e */
.globl fn_01e4009e
.type fn_01e4009e, @function
fn_01e4009e:
    [--sp] = {rets, r5, r4}
    sp += -4
    r2 = b[r0 + 60] (u)
    r4 = r1
    if (r2 == 8) goto .L_01e400d6
    r5 = b[r0 + 168] (u)
    r1 = 8
    b[r0 + 60] = r1
    b[r0 + 313] = r4
    r0 = g_ram_4f30
    call fn_01e157e4
    r1 = ro_01e378f4
    r0 = 5
    r2 = 0
    [sp] = r4
    r3 = r5
    call fn_01e3cbc6
.L_01e400d6:
    sp += 4
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e4009e */
#ifndef REPLACE_fn_01e400da

/* sub_01e400da (jieli_sdk_btctrler, jieli_sdk) @ 0x01e400da */
.globl fn_01e400da
.type fn_01e400da, @function
fn_01e400da:
    [--sp] = {rets, r10-r4}
    sp += -12
    r4 = r0
    r7 = r4 + 112
    r0 = b[r7 + 0] (u)
    r0 = r0 << 3
    r10 = r4 + r0
    r3 = b[r10 + 76] (u)
    r0 = [r10 + 72]
    r6 = h[r0+r3<<1] (u)
    r5 = r6.b0 (u)
    r8 = r2
    r9 = r1
    if (r5 == 255) goto .L_01e40128
    r1 = r3 + 1
.L_01e40104:
    r2 = r1.b0 (u)
    r6 = h[r0+r2<<1] (u)
    r2 = r6.b0 (u)
    r1 += 1
    if (r2 != 255) goto .L_01e40104
    r0 = [r4 + 0]
    r1 = 17
    r2 = 0
    call fn_01e3daea
    r0 = [r4 + 0]
    r1 = 18
    r2 = 0
    call fn_01e3daea
.L_01e40128:
    r0 = r6 >> 8
    if (r0 > 14) goto .L_01e4022a
    tbb [r0]
.Ljtbl_01e40130:
    .byte (.L_01e40140 - .Ljtbl_01e40130) / 2
    .byte (.L_01e40140 - .Ljtbl_01e40130) / 2
    .byte (.L_01e40180 - .Ljtbl_01e40130) / 2
    .byte (.L_01e4022a - .Ljtbl_01e40130) / 2
    .byte (.L_01e4022a - .Ljtbl_01e40130) / 2
    .byte (.L_01e401aa - .Ljtbl_01e40130) / 2
    .byte (.L_01e4014a - .Ljtbl_01e40130) / 2
    .byte (.L_01e4014a - .Ljtbl_01e40130) / 2
    .byte (.L_01e401c8 - .Ljtbl_01e40130) / 2
    .byte (.L_01e40154 - .Ljtbl_01e40130) / 2
    .byte (.L_01e4016a - .Ljtbl_01e40130) / 2
    .byte (.L_01e40154 - .Ljtbl_01e40130) / 2
    .byte (.L_01e4016a - .Ljtbl_01e40130) / 2
    .byte (.L_01e4022a - .Ljtbl_01e40130) / 2
    .byte (.L_01e401d4 - .Ljtbl_01e40130) / 2
    .byte 0x00 /* tbb align pad */
.L_01e40140:
    r0 = r4
    r1 = r9
    r2 = r8
    call fn_01e3fef8
    goto .L_01e4022a
.L_01e4014a:
    r0 = r4
    r1 = r9
    r2 = r8
    call fn_01e3ffb8
    goto .L_01e4022a
.L_01e40154:
    r0 = [r4 + 0]
    r1 = 17
    r2 = 0
    call fn_01e3daea
    r2 = r8.b0 (u)
    r0 = r4
    r1 = r9
    call fn_01e3ffee
    goto .L_01e4022a
.L_01e4016a:
    r0 = [r4 + 0]
    r1 = 17
    r2 = 0
    call fn_01e3daea
    r2 = r8.b0 (u)
    r0 = r4
    r1 = r9
    call fn_01e40056
    goto .L_01e4022a
.L_01e40180:
    r6 = h[r7 + 58] (u)
    r0 = [r4 + 0]
    r1 = 4
    r3 = 0
    r2 = r6
    call fn_01e3daea
    r2 = r6 + -1
    r1 = fn_01e40b80
    r0 = r4
    call fn_01e3ff48
    r1 = fn_01e40bb4
    r0 = r4
    r2 = r6
    call fn_01e3ff80
    goto .L_01e4022a
.L_01e401aa:
    r6 = h[r7 + 58] (u)
    r0 = [r4 + 0]
    r1 = 4
    r3 = 1
    r2 = r6
    call fn_01e3daea
    r2 = r6 + -1
    r1 = fn_01e40bbc
    r0 = r4
    call fn_01e3ff48
    goto .L_01e4022a
.L_01e401c8:
    if (r8 == 0) goto .L_01e401e0
    if (r8 != 4) goto .L_01e401e4
    r8 = 34
    goto .L_01e401e8
.L_01e401d4:
    if (r8 == 0) goto .L_01e4021a
    if (r8 != 4) goto .L_01e4021e
    r8 = 34
    goto .L_01e40222
.L_01e401e0:
    r8 = 0
    goto .L_01e401e8
.L_01e401e4:
    call fn_0200587e
.L_01e401e8:
    r3 = h[r7 + 56] (u)
    r5 = b[r9 + 21] (u)
    r2 = r9 + 21
    r1 = 1
    r0 = r2
    call fn_01e157ac
    r4 = r0
    r1 = 3
    r0 = r2
    call fn_01e157ac
    [sp+8] = r0
    [sp+4] = r4
    r1 = ro_01e378ff
    r0 = 12
    [sp] = r5
    r2 = r8
    call fn_01e3cbc6
    goto .L_01e4022a
.L_01e4021a:
    r8 = 22
    goto .L_01e40222
.L_01e4021e:
    call fn_0200587e
.L_01e40222:
    r1 = r8.b0 (u)
    r0 = r4
    call fn_01e4009e
.L_01e4022a:
    r0 = 0
    [r10 + 72] = r0
    r2 = b[r7 + 0] (u)
    r1 = r2 + 1
    if (r2 == 4) goto .L_01e4023a
    r0 = r1
.L_01e4023a:
    b[r7 + 0] = r0
    sp += 12
    {pc, r10-r4} = [sp++]
#endif /* REPLACE_fn_01e400da */
#ifndef REPLACE_fn_01e40240

/* sub_01e40240 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e40240 */
.globl fn_01e40240
.type fn_01e40240, @function
fn_01e40240:
    [--sp] = {rets, r8-r4}
    r4 = r1
    r1 = b[r4 + 112] (u)
    r1 = r1 << 3
    r3 = r4 + r1
    r1 = [r3 + 72]
    r8 = r2
    r6 = r0
    if (r1 == 0) goto .L_01e402d6
    r0 = 16391
    if (r6 == r0) goto .L_01e40268
    r0 += 6
    if (r6 == r0) goto .L_01e4029e
    r0 += 4
    if (r6 != r0) goto .L_01e402a8
.L_01e40268:
    r0 = b[r3 + 76] (u)
    r0 += -1
    r7 = b[r2 + 21] (u)
    b[r3 + 76] = r0
    r2 = r0.b0 (u)
    r2 = h[r1+r2<<1] (u)
    r5 = r2.b0 (u)
    if (r7 != r5) goto .L_01e402b0
    r0 = r4
    call fn_01e3fa3c
    r1 = 16391
    r0 = 3
    if (r6 == r1) goto .L_01e40292
    r0 = 1
.L_01e40292:
    r1 += 10
    r2 = 2
    if (r6 == r1) goto .L_01e402d0
    r2 = r0
    goto .L_01e402d0
.L_01e4029e:
    r0 = r4
    call fn_01e3fa3c
    r2 = 1
    goto .L_01e402d0
.L_01e402a8:
    r0 = b[r3 + 76] (u)
    r2 = h[r1+r0<<1] (u)
.L_01e402b0:
    r3 += 76
    if (r2 != r6) goto .L_01e402d6
    r0 += 1
    b[r3 + 0] = r0
    r0 = r0.b0 (u)
    r0 = r0 << 1
    r0 = b[r1+r0] (u)
    if (r0 != 255) goto .L_01e402d6
    r0 = r4
    call fn_01e3fa3c
    r2 = 0
.L_01e402d0:
    r0 = r4
    r1 = r8
    call fn_01e400da
.L_01e402d6:
    {pc, r8-r4} = [sp++]
#endif /* REPLACE_fn_01e40240 */
#ifndef REPLACE_fn_01e402d8

/* sub_01e402d8 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e402d8 */
.globl fn_01e402d8
.type fn_01e402d8, @function
fn_01e402d8:
    [--sp] = {rets, r11-r4}
    sp += -52
    r4 = r0
    r0 = b[r4 + 112] (u)
    r0 = r0 << 3
    r2 = r4 + r0
    r0 = [r2 + 72]
    r9 = r1
    if (r0 == 0) goto .L_01e404d8
    r1 = b[r2 + 76] (u)
    r0 = h[r0+r1<<1] (u)
    r1 = r0 >> 14
    if (r1 != 0) goto .L_01e404d8
    r6 = r0.b0 (u)
    r7 = g_ram_1564
    r11 = g_ram_161c
    ifs (r6 > 11) goto .L_01e40334
    if (r6 == 2) goto .L_01e40358
    if (r6 == 5) goto .L_01e4036e
    if (r6 != 8) goto .L_01e404d0
    r0 = h[r11 + 92] (u)
    call fn_01e3fd54
    if (r0 == 0) goto .L_01e404d0
    r1 = b[r0 + 61] (u)
    r2 = ro_01e37923
    r3 = r11 + 34
    if (r1 != 1) goto .L_01e404cc
    r1 = 14
    goto .L_01e404ce
.L_01e40334:
    if (r6 == 12) goto .L_01e40450
    if (r6 == 24) goto .L_01e40472
    if (r6 != 72) goto .L_01e404d0
    r0 = 1
    r5 = 1
    call fn_01e3fd54
    if (r0 == 0) goto .L_01e404d0
    r1 = 0
    [sp+4] = r1
    r2 = ro_01e3790e
    r1 = 72
    r3 = 15
    goto .L_01e4046e
.L_01e40358:
    r0 = h[r7 + 158] (u)
    call fn_01e3fd54
    if (r0 == 0) goto .L_01e404d0
    r3 = b[r7 + 160] (u)
    r2 = ro_01e37ff3
    r1 = 2
    goto .L_01e404ce
.L_01e4036e:
    r0 = h[r11 + 122] (u)
    call fn_01e3fd54
    r8 = r0
    if (r0 == 0) goto .L_01e404d0
    r0 = r0 + 220
    r1 = b[r0 + 3] (u)
    r2 = b[r0 + 2] (u)
    r3 = b[r0 + 1] (u)
    r7 = b[r0 + 0] (u)
    r2 <= insert(r1, p:8, l:8)
    r7 <= insert(r3, p:8, l:8)
    r7 <= insert(r2, p:16, l:16)
    [sp+44] = r7
    r1 = b[r0 + 7] (u)
    r2 = b[r0 + 6] (u)
    r3 = b[r0 + 5] (u)
    r0 = b[r0 + 4] (u)
    r2 <= insert(r1, p:8, l:8)
    r0 <= insert(r3, p:8, l:8)
    r0 <= insert(r2, p:16, l:16)
    [sp+48] = r0
    r0 = [r8 + 0]
    r2 = sp + 44
    r1 = 0
    call fn_01e3daea
    r7 = r8 + 188
    r0 = b[r7 + 23] (u)
    r1 = b[r7 + 22] (u)
    r2 = b[r7 + 21] (u)
    r3 = b[r7 + 20] (u)
    r1 <= insert(r0, p:8, l:8)
    r3 <= insert(r2, p:8, l:8)
    r10 = b[r7 + 17] (u)
    r2 = b[r7 + 19] (u)
    r0 = b[r7 + 18] (u)
    r5 = b[r7 + 16] (u)
    r3 <= insert(r1, p:16, l:16)
    [sp+16] = r3
    r0 <= insert(r2, p:8, l:8)
    r5 <= insert(r10, p:8, l:8)
    r5 <= insert(r0, p:16, l:16)
    [sp+12] = r5
    r0 = b[r7 + 31] (u)
    r1 = b[r7 + 30] (u)
    r2 = b[r7 + 29] (u)
    r3 = b[r7 + 28] (u)
    r1 <= insert(r0, p:8, l:8)
    r3 <= insert(r2, p:8, l:8)
    r10 = b[r7 + 25] (u)
    r2 = b[r7 + 27] (u)
    r5 = b[r7 + 26] (u)
    r0 = b[r7 + 24] (u)
    r3 <= insert(r1, p:16, l:16)
    [sp+24] = r3
    r5 <= insert(r2, p:8, l:8)
    r0 <= insert(r10, p:8, l:8)
    r0 <= insert(r5, p:16, l:16)
    [sp+20] = r0
    r1 = r11 + 124
    r2 = 16
    r0 = r7
    call rom_memcpy
    r1 = sp + 12
    r5 = sp + 28
    r0 = r7
    r2 = r5
    call fn_01e145ac
    r0 = 15
.L_01e4042e:
    r1 = b[r5 ++= 1] (u)
    r2 = sp + 12
    b[r2+r0] = r1
    r0 += -1
    if (r0 != -1) goto .L_01e4042e
    r0 = [r8 + 0]
    r2 = sp + 12
    r1 = 1
    call fn_01e3daea
    r0 = r8
    call fn_01e3fde4
    goto .L_01e404d0
.L_01e40450:
    r0 = h[r7 + 156] (u)
    call fn_01e3fd54
    if (r0 == 0) goto .L_01e404d0
    r3 = b[r11 + 50] (u)
    r5 = h[r11 + 52] (u)
    r1 = h[r11 + 54] (u)
    [sp+4] = r1
    r2 = ro_01e37901
    r1 = 12
.L_01e4046e:
    [sp] = r5
    goto .L_01e404ce
.L_01e40472:
    r0 = h[r4 + 32] (u)
    r1 = h[r4 + 64] (u)
    if (r0 == 0) goto .L_01e40480
    r5 = r0 * 6
    goto .L_01e4048c
.L_01e40480:
    r0 = 1981184
    r0 = [r0 + 0]
    r5 = r0 & 3
.L_01e4048c:
    r3 = b[r4 + 311] (u)
    r2 = b[r4 + 310] (u)
    r0 = r2 | r3
    r1 += r5
    r7 = r1 + 6
    r1 = 0
    r5 = 0
    if (r0 == 0) goto .L_01e404a4
    r5 = r7
.L_01e404a4:
    r7 = r5.l (u)
    h[r4 + 170] = r5
    [sp+8] = r7
    r5 = 0
    if (r0 == 0) goto .L_01e404b2
    r5 = r3
.L_01e404b2:
    [sp+4] = r5
    [sp] = r2
    if (r0 == 0) goto .L_01e404be
    r1 = fn_01e410b0
.L_01e404be:
    r3 = ro_01e37919
    r2 = 24
    r0 = r4
    call fn_01e3fe10
    goto .L_01e404d0
.L_01e404cc:
    r1 = 8
.L_01e404ce:
    call fn_01e3fd92
.L_01e404d0:
    r0 = r6
    r1 = r4
    r2 = r9
    call fn_01e40240
.L_01e404d8:
    sp += 52
    {pc, r11-r4} = [sp++]
#endif /* REPLACE_fn_01e402d8 */
#ifndef REPLACE_fn_01e404dc

/* sub_01e404dc (jieli_sdk_btctrler, jieli_sdk) @ 0x01e404dc */
.globl fn_01e404dc
.type fn_01e404dc, @function
fn_01e404dc:
    [--sp] = {rets, r4}
    r2 = r0 + 113
    r3 = b[r2 + 0] (u)
    r3 = r3 << 3
    r3 += r0
    [r3 + 72] = r1
    r1 = 0
    b[r3 + 76] = r1
    r4 = b[r2 + 0] (u)
    r3 = r4 + 1
    if (r4 == 4) goto .L_01e404fa
    r1 = r3
.L_01e404fa:
    b[r2 + 0] = r1
    r1 = 0
    {rets, r4} = [sp++]
    goto fn_01e402d8
#endif /* REPLACE_fn_01e404dc */
#ifndef REPLACE_fn_01e40502

/* sub_01e40502 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e40502 */
.globl fn_01e40502
.type fn_01e40502, @function
fn_01e40502:
    [--sp] = {rets, r5, r4}
    r4 = r0
    r5 = r4 + 252
    r0 = [r5 + 0]
    if (r0 == 0) goto .L_01e40514
    r0 = r4
    call fn_01e3fa3c
.L_01e40514:
    r0 = g_ram_9c40
    r1 = fn_01e40df8
    call fn_01e1583e
    [r5 + 0] = r0
    if (r0 != 0) goto .L_01e4052e
    call fn_0200587e
    r0 = [r5 + 0]
.L_01e4052e:
    r1 = r4
    {rets, r5, r4} = [sp++]
    goto fn_01e15846
#endif /* REPLACE_fn_01e40502 */
#ifndef REPLACE_fn_01e40536

/* sub_01e40536 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e40536 */
.globl fn_01e40536
.type fn_01e40536, @function
fn_01e40536:
    [--sp] = {rets, r8-r4}
    r2 = r0 & 4294902783
    r3 = r0 & 64512
    r4 = r1
    r1 = r2
    if (r3 == 8192) goto .L_01e4054c
    r1 = r0
.L_01e4054c:
    r0 = r1 & 64512
    if (r0 == 63488) goto .L_01e40558
    r2 = r1
.L_01e40558:
    r5 = 1
    r6 = ro_01e37ff3
    ifs (r2 > 130) goto .L_01e405d6
    r0 = r2 + -19
    if (r0 > 8) goto .L_01e40774
    r1 = r0 << 1
    r8 = g_ram_161c
    tbh [r1]
.Ljtbl_01e40578:
    .short (.L_01e4058a - .Ljtbl_01e40578) / 2
    .short (.L_01e40774 - .Ljtbl_01e40578) / 2
    .short (.L_01e40774 - .Ljtbl_01e40578) / 2
    .short (.L_01e40634 - .Ljtbl_01e40578) / 2
    .short (.L_01e40774 - .Ljtbl_01e40578) / 2
    .short (.L_01e40774 - .Ljtbl_01e40578) / 2
    .short (.L_01e40656 - .Ljtbl_01e40578) / 2
    .short (.L_01e40690 - .Ljtbl_01e40578) / 2
    .short (.L_01e406c6 - .Ljtbl_01e40578) / 2
.L_01e4058a:
    r1 = b[r4 + 1] (u)
    r0 = b[r4 + 0] (u)
    r0 <= insert(r1, p:8, l:8)
    call fn_01e3fd54
    r6 = r0
    if (r6 == 0) goto .L_01e40754
    r7 = r6 + 60
    r0 = b[r7 + 0] (u)
    r0 &= 4294967294
    r5 = 12
    if (r0 != 6) goto .L_01e40774
    r0 = r8 + 73
    r2 = 14
    r1 = r4
    call rom_memcpy
    r0 = b[r7 + 1] (u)
    if (r0 == 1) goto .L_01e40650
    r0 = h[r7 + 56] (u)
    r1 = r5 + 32759
    r5 = 0
    if ((r0 & r1) != 0) goto .L_01e40774
    r0 = r6
    call fn_01e3fd84
    if (r0 == 0) goto .L_01e40774
    r1 = emb_01e3f9a4
    goto .L_01e4074e
.L_01e405d6:
    ifs (r2 > 1029) goto .L_01e405fc
    if (r2 == 131) goto .L_01e406fc
    if (r2 != 132) goto .L_01e40774
    r0 = h[r4 + 0] (u)
    call fn_01e3fd54
    if (r0 == 0) goto .L_01e40754
    r2 = h[r4 + 2] (u)
    r0 = [r0 + 0]
    r1 = 23
    call fn_01e3daea
    goto .L_01e40772
.L_01e405fc:
    r7 = g_ram_1564
    if (r2 == 1030) goto .L_01e4071c
    if (r2 != 1053) goto .L_01e40774
    r1 = b[r4 + 1] (u)
    r0 = b[r4 + 0] (u)
    r0 <= insert(r1, p:8, l:8)
    call fn_01e3fd54
    r5 = r0
    if (r5 == 0) goto .L_01e40754
    call fn_01e40502
    r0 = b[r4 + 1] (u)
    r1 = b[r4 + 0] (u)
    r1 <= insert(r0, p:8, l:24)
    h[r7 + 156] = r1
    r1 = emb_01e3f9aa
    goto .L_01e4076e
.L_01e40634:
    r0 = b[r4 + 1] (u)
    r4 = b[r4 + 0] (u)
    r4 <= insert(r0, p:8, l:8)
    r0 = r4
    call fn_01e3fd54
    if (r0 == 0) goto .L_01e40754
    h[r8 + 92] = r4
    r1 = b[r0 + 61] (u)
    if (r1 != 1) goto .L_01e40758
.L_01e40650:
    call fn_0200587e
    goto .L_01e40772
.L_01e40656:
    r1 = b[r4 + 1] (u)
    r0 = b[r4 + 0] (u)
    r0 <= insert(r1, p:8, l:8)
    call fn_01e3fd54
    r5 = r0
    if (r5 == 0) goto .L_01e40754
    r0 = b[r5 + 61] (u)
    if (r0 != 1) goto .L_01e40672
    call fn_0200587e
.L_01e40672:
    r0 = r8 + 94
    r2 = 28
    r1 = r4
    call rom_memcpy
    r0 = r5
    call fn_01e40502
    r0 = b[r5 + 67] (u)
    if (r0 == 0) goto .L_01e40760
    r1 = emb_01e3f9b0
    goto .L_01e4076e
.L_01e40690:
    r1 = b[r4 + 1] (u)
    r0 = b[r4 + 0] (u)
    r0 <= insert(r1, p:8, l:8)
    call fn_01e3fd54
    r5 = r0
    if (r5 == 0) goto .L_01e40754
    r0 = b[r5 + 61] (u)
    if (r0 == 1) goto .L_01e406ac
    call fn_0200587e
.L_01e406ac:
    r0 = r8 + 122
    r2 = 18
    r1 = r4
    call rom_memcpy
    r0 = b[r5 + 67] (u)
    if (r0 == 0) goto .L_01e40768
    r1 = emb_01e3f9d0
    goto .L_01e4076e
.L_01e406c6:
    r1 = b[r4 + 1] (u)
    r0 = b[r4 + 0] (u)
    r0 <= insert(r1, p:8, l:8)
    call fn_01e3fd54
    r4 = r0
    if (r4 == 0) goto .L_01e40754
    r0 = b[r4 + 61] (u)
    if (r0 == 1) goto .L_01e406e2
    call fn_0200587e
.L_01e406e2:
    r0 = [r4 + 0]
    r1 = 17
    r2 = 0
    r5 = 0
    call fn_01e3daea
    r1 = 13
    r3 = 6
    r0 = r4
    r2 = r6
    call fn_01e3fd92
    goto .L_01e40774
.L_01e406fc:
    if (r4 != 0) goto .L_01e40702
    call fn_0200587e
.L_01e40702:
    r1 = b[r4 + 1] (u)
    r0 = b[r4 + 0] (u)
    r0 <= insert(r1, p:8, l:8)
    call fn_01e3fd54
    if (r0 == 0) goto .L_01e40754
    r3 = b[r4 + 2] (u)
    r1 = 68
    r2 = r6
    call fn_01e3fd92
    goto .L_01e40772
.L_01e4071c:
    r1 = b[r4 + 1] (u)
    r0 = b[r4 + 0] (u)
    r0 <= insert(r1, p:8, l:8)
    call fn_01e3fd54
    r6 = r0
    if (r6 == 0) goto .L_01e40754
    r0 = b[r6 + 60] (u)
    r0 &= 4294967294
    r5 = 0
    if (r0 != 6) goto .L_01e40774
    r0 = r6
    call fn_01e40502
    r0 = r7 + 158
    r2 = 3
    r1 = r4
    call rom_memcpy
    r1 = emb_01e3f99e
.L_01e4074e:
    r0 = r6
    call fn_01e404dc
    goto .L_01e40774
.L_01e40754:
    r5 = 2
    goto .L_01e40774
.L_01e40758:
    r1 = emb_01e3f998
    goto .L_01e40770
.L_01e40760:
    r1 = emb_01e3f9c4
    goto .L_01e4076e
.L_01e40768:
    r1 = emb_01e3f9d8
.L_01e4076e:
    r0 = r5
.L_01e40770:
    call fn_01e404dc
.L_01e40772:
    r5 = 0
.L_01e40774:
    r0 = r5
    {pc, r8-r4} = [sp++]
#endif /* REPLACE_fn_01e40536 */
#ifndef REPLACE_fn_01e40778

/* sub_01e40778 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e40778 */
.globl fn_01e40778
.type fn_01e40778, @function
fn_01e40778:
    [--sp] = {rets, r4}
    r4 = g_ram_160c
    r0 = [r4 + 0]
    if (r0 != 0) goto .L_01e40792
    r0 = 40
    call fn_01e1582e
    [r4 + 0] = r0
    if (r0 != 0) goto .L_01e40792
    call fn_0200587e
.L_01e40792:
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e40778 */
#ifndef REPLACE_fn_01e40794

/* sub_01e40794 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e40794 */
.globl fn_01e40794
.type fn_01e40794, @function
fn_01e40794:
    [--sp] = {rets, r5, r4}
    r5 = g_ram_160c
    r1 = [r5 + 0]
    r4 = r0
    if (r1 != 0) goto .L_01e407a6
    call fn_01e40778
    r1 = [r5 + 0]
.L_01e407a6:
    r0 = b[r1 + 0] (u)
    if (r0 != 0) goto .L_01e407b8
    r0 = g_ram_51b4
    r2 = 15
    r1 = r4
    call rom_memcpy
.L_01e407b8:
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e40794 */
#ifndef REPLACE_fn_01e407ba

/* sub_01e407ba (jieli_sdk_btctrler, jieli_sdk) @ 0x01e407ba */
.globl fn_01e407ba
.type fn_01e407ba, @function
fn_01e407ba:
    [--sp] = {rets, r6-r4}
    r5 = g_ram_160c
    r1 = [r5 + 0]
    r4 = r0
    if (r1 != 0) goto .L_01e407cc
    call fn_01e40778
    r1 = [r5 + 0]
.L_01e407cc:
    r6 = [r1 + 4]
    r5 = g_ram_51c3
    r1 = 0
    r2 = 32
    r0 = r5
    call rom_memset
    r0 = b[r4 + 0] (u)
    b[r5 ++= 1] = r0
    r2 = b[r4 + 0] (u)
    r1 = r4 + 1
    r0 = r5
    call rom_memcpy
    if (r6 == 0) goto .L_01e407fc
    r0 = [r6 + 0]
    if (r0 == 0) goto .L_01e407fc
    r1 = 21
    r2 = r4
    call fn_01e3daea
.L_01e407fc:
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e407ba */
#ifndef REPLACE_fn_01e407fe

/* sub_01e407fe (jieli_sdk_btctrler, jieli_sdk) @ 0x01e407fe */
.globl fn_01e407fe
.type fn_01e407fe, @function
fn_01e407fe:
    [--sp] = {rets, r6-r4}
    r5 = g_ram_160c
    r1 = [r5 + 0]
    r4 = r0
    if (r1 != 0) goto .L_01e40810
    call fn_01e40778
    r1 = [r5 + 0]
.L_01e40810:
    r6 = [r1 + 4]
    r5 = g_ram_51e3
    r1 = 0
    r2 = 32
    r0 = r5
    call rom_memset
    r0 = b[r4 + 0] (u)
    b[r5 ++= 1] = r0
    r2 = b[r4 + 0] (u)
    r1 = r4 + 1
    r0 = r5
    call rom_memcpy
    if (r6 == 0) goto .L_01e40840
    r0 = [r6 + 0]
    if (r0 == 0) goto .L_01e40840
    r1 = 22
    r2 = r4
    call fn_01e3daea
.L_01e40840:
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e407fe */
#ifndef REPLACE_fn_01e40842

/* sub_01e40842 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e40842 */
.globl fn_01e40842
.type fn_01e40842, @function
fn_01e40842:
    [--sp] = {rets, r7-r4}
    r1 = g_ram_160c
    r6 = [r1 + 0]
    r4 = r0
    if (r6 != 0) goto .L_01e40854
    call fn_0200587e
.L_01e40854:
    r7 = g_ram_51b4
    r0 = b[r7 + 4] (u)
    if (r0 == 4) goto .L_01e40864
    if (r0 != 1) goto .L_01e408a0
.L_01e40864:
    r0 = b[r7 + 6] (u)
    b[r4 + 11] = r0
    r5 = r4 + 12
    r1 = r7 + 7
    r2 = 6
    r0 = r5
    call rom_memcpy
    if (r6 != 0) goto .L_01e4087a
    call fn_0200587e
.L_01e4087a:
    r2 = b[r7 + 5] (u)
    r0 = r2 & 4294967294
    if (r0 != 2) goto .L_01e40888
    b[r4 + 11] = r2
    goto .L_01e4088a
.L_01e40888:
    r2 = b[r4 + 11] (u)
.L_01e4088a:
    r0 = [r4 + 0]
    r1 = 3
    r3 = r5
    call fn_01e3daea
    r2 = b[r4 + 11] (u)
    r0 = [r4 + 0]
    r1 = 9
    r3 = r5
    call fn_01e3daea
.L_01e408a0:
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e40842 */
#ifndef REPLACE_fn_01e408a2

/* sub_01e408a2 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e408a2 */
.globl fn_01e408a2
.type fn_01e408a2, @function
fn_01e408a2:
    [--sp] = rets
    r2 = r1
    b[r0 + 0] = r2
    if (r2 > 3) goto .L_01e408c6
    r1 = g_ram_1624
    tbb [r2]
.Ljtbl_01e408b4:
    .byte (.L_01e408b8 - .Ljtbl_01e408b4) / 2
    .byte (.L_01e408bc - .Ljtbl_01e408b4) / 2
    .byte (.L_01e408b8 - .Ljtbl_01e408b4) / 2
    .byte (.L_01e408bc - .Ljtbl_01e408b4) / 2
.L_01e408b8:
    r0 += 1
    goto .L_01e408c0
.L_01e408bc:
    r0 += 1
    r1 += 6
.L_01e408c0:
    r2 = 6
    call rom_memcpy
.L_01e408c6:
    pc = [sp++]
#endif /* REPLACE_fn_01e408a2 */
#ifndef REPLACE_fn_01e408c8

/* sub_01e408c8 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e408c8 */
.globl fn_01e408c8
.type fn_01e408c8, @function
fn_01e408c8:
    [--sp] = {rets, r5, r4}
    r4 = r1
    r5 = r0
    r0 = r4
    r1 = r2
    call fn_01e408a2
    r2 = b[r4 ++= 1] (u)
    r1 = 2
    r0 = r5
    r3 = r4
    {rets, r5, r4} = [sp++]
    goto fn_01e3daea
#endif /* REPLACE_fn_01e408c8 */
#ifndef REPLACE_fn_01e408e4

/* sub_01e408e4 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e408e4 */
.globl fn_01e408e4
.type fn_01e408e4, @function
fn_01e408e4:
    [--sp] = {rets, r8-r4}
    sp += -8
    r8 = g_ram_51b4
    r1 = b[r8 + 13] (u)
    r4 = r0
    b[sp+5] = r1
    r0 = 0
    b[sp+4] = r0
    r2 = 1
    r6 = 0
    r3 = 0
.L_01e40904:
    r5 = r2 << r3
    r7 = r6 + 1
    if ((r1 & r5) == 0) goto .L_01e40910
    r6 = r7
.L_01e40910:
    if ((r1 & r5) == 0) goto .L_01e40916
    r0 = r7
.L_01e40916:
    r3 += 1
    if (r3 != 3) goto .L_01e40904
    r3 = b[r8 + 3] (u)
    r1 = b[r8 + 2] (u)
    r2 = b[r8 + 1] (u)
    r7 = b[r8 + 14] (u)
    r5 = b[r8 + 4] (u)
    r6 = b[r8 + 0] (u)
    b[sp+4] = r0
    b[sp+6] = r7
    if (r5 > 4) goto .L_01e409d8
    r1 <= insert(r3, p:8, l:8)
    tbb [r5]
.Ljtbl_01e40946:
    .byte (.L_01e4094c - .Ljtbl_01e40946) / 2
    .byte (.L_01e4095e - .Ljtbl_01e40946) / 2
    .byte (.L_01e40996 - .Ljtbl_01e40946) / 2
    .byte (.L_01e409a8 - .Ljtbl_01e40946) / 2
    .byte (.L_01e409ba - .Ljtbl_01e40946) / 2
    .byte 0x00 /* tbb align pad */
.L_01e4094c:
    h[sp] = r1
    r0 = 2
    h[sp+2] = r0
    r0 = 0
    b[sp+7] = r0
    goto .L_01e409d8
.L_01e4095e:
    r0 = 6
    h[sp] = r0
    r0 = 2
    h[sp+2] = r0
    r0 = 1
    b[sp+7] = r0
    r0 = 0
    b[sp+6] = r0
    r1 = fn_01e417fa
    r0 = 1280
    call fn_01e1583e
    [r4 + 20] = r0
    if (r0 != 0) goto .L_01e4098e
    call fn_0200587e
    r0 = [r4 + 20]
.L_01e4098e:
    r1 = r4
    call fn_01e15846
    goto .L_01e409d4
.L_01e40996:
    h[sp] = r1
    r0 = 2
    h[sp+2] = r0
    r0 = 6
    b[sp+7] = r0
    goto .L_01e409d8
.L_01e409a8:
    h[sp] = r1
    r0 = 1
    h[sp+2] = r0
    r0 = 2
    b[sp+7] = r0
    goto .L_01e409d8
.L_01e409ba:
    r6 <= insert(r2, p:8, l:8)
    h[sp] = r6
    r0 = 3
    h[sp+2] = r0
    r0 = 1
    b[sp+7] = r0
    r0 = 0
    b[sp+6] = r0
.L_01e409d4:
    r0 = r4
    call fn_01e40842
.L_01e409d8:
    r0 = g_ram_160c
    r0 = [r0 + 0]
    if (r0 != 0) goto .L_01e409e6
    call fn_0200587e
.L_01e409e6:
    r2 = b[r8 + 5] (u)
    r0 = [r4 + 0]
    r1 = r4 + 4
    call fn_01e408c8
    r2 = g_ram_51c3
    r0 = b[r2 + 0] (u)
    if (r0 == 0) goto .L_01e40a02
    r0 = [r4 + 0]
    r1 = 21
    call fn_01e3daea
.L_01e40a02:
    r2 = g_ram_51e3
    r0 = b[r2 + 0] (u)
    if (r0 == 0) goto .L_01e40a14
    r0 = [r4 + 0]
    r1 = 22
    call fn_01e3daea
.L_01e40a14:
    r0 = [r4 + 0]
    r1 = sp + 0
    call fn_01e3e472
    r1 = r0
    r0 = 3
    if (r1 != 0) goto .L_01e40a24
    r0 = 0
.L_01e40a24:
    sp += 8
    {pc, r8-r4} = [sp++]
#endif /* REPLACE_fn_01e408e4 */
#ifndef REPLACE_fn_01e40a28

/* sub_01e40a28 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e40a28 */
.globl fn_01e40a28
.type fn_01e40a28, @function
fn_01e40a28:
    [--sp] = {rets, r5, r4}
    r5 = g_ram_160c
    r0 = [r5 + 0]
    if (r0 != 0) goto .L_01e40a38
    call fn_01e40778
    r0 = [r5 + 0]
.L_01e40a38:
    r0 = [r0 + 4]
    if (r0 == 0) goto fn_01e40a3e
.globl L_code_01e40a3c
L_code_01e40a3c:
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e40a28 */
#ifndef REPLACE_fn_01e40a3e

/* sub_01e40a3e (jieli_sdk_btctrler, jieli_sdk) @ 0x01e40a3e */
.globl fn_01e40a3e
.type fn_01e40a3e, @function
fn_01e40a3e:
    r0 = 24
    call fn_01e1582e
    r4 = r0
    if (r4 == 0) goto L_code_01e40a3c
    r0 = [r5 + 0]
    [r0 + 4] = r4
    call fn_01e3e1b8
    [r4 + 0] = r0
    if (r0 == 0) goto L_code_01e40a3c
    r0 = [r0 + 0]
    r2 = emb_01e3f9e8
    r1 = r4
    call fn_01e3e2ea
    r0 = r4
    call fn_01e408e4
    if (r0 != 0) goto L_code_01e40a3c
    r0 = [r5 + 0]
    r1 = 1
    b[r0 + 0] = r1
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e40a3e */
#ifndef REPLACE_fn_01e40a70

/* sub_01e40a70 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e40a70 */
.globl fn_01e40a70
.type fn_01e40a70, @function
fn_01e40a70:
    [--sp] = {rets, r12-r4}
    sp += -4
    r5 = r2
    r4 = r1
    r6 = r0
    r8 = g_ram_4f48
    r1 = 0
    r0 = r8
    call rom_os_mutex_pend
    r0 = r6
    call fn_01e3fd54
    r9 = r0
    if (r0 == 0) goto .L_01e40b2a
    r10 = b[r4 + 1] (u)
    r0 = 12
    call fn_01e1582e
    r12 = r0
    if (r0 != 0) goto .L_01e40aa4
    call fn_0200587e
.L_01e40aa4:
    r0 = 0
    b[r12 + 8] = r0
    r6 = r9 + 292
    r7 = h[r6 + 0] (u)
    r0 = h[r6 + 16] (u)
    r11 = r9 + 180
    if (r7 != r0) goto .L_01e40ac2
    goto .L_01e40acc
.L_01e40abc:
    r0 = 1
    call rom_os_time_dly
.L_01e40ac2:
    r0 = [r11 + 0]
    if (r0 != r11) goto .L_01e40abc
    h[r6 + 16] = r7
.L_01e40acc:
    r4 += 4
    goto .L_01e40ada
.L_01e40ad0:
    r0 = [r9 + 0]
    r6 = r1.b0 (u)
    r1 = 2
    goto .L_01e40af4
.L_01e40ada:
    r1 = r7
    ifs (r5 > r7) goto .L_01e40ae2
    r1 = r5
.L_01e40ae2:
    if ((r10 & 16) != 0) goto .L_01e40aec
    r0 = b[r12 + 8] (u)
    if (r0 == 0) goto .L_01e40ad0
.L_01e40aec:
    r0 = [r9 + 0]
    r6 = r1.b0 (u)
    r1 = 1
.L_01e40af4:
    [sp] = r7
    r2 = r4
    r3 = r6
    call fn_01e3e680
    r0 = b[r12 + 8] (u)
    r0 += 1
    b[r12 + 8] = r0
    r5 = r5 - r6
    r4 += r6
    if (r5 != 0) goto .L_01e40ada
    call fn_02005860
    r0 = [r11 + 4]
    [r11 + 4] = r12
    [r12 + 0] = r11
    [r12 + 4] = r0
    [r0 + 0] = r12
    call fn_02005864
.L_01e40b2a:
    r0 = r8
    call rom_os_mutex_post
    sp += 4
    {pc, r12-r4} = [sp++]
#endif /* REPLACE_fn_01e40a70 */
#ifndef REPLACE_fn_01e40b34

/* tk5_algo_obj_method_mid (jieli_sdk_btctrler, jieli_sdk) @ 0x01e40b34 */
.globl fn_01e40b34
.type fn_01e40b34, @function
fn_01e40b34:
.globl tk5_algo_obj_method_mid
.set tk5_algo_obj_method_mid, fn_01e40b34
    r2 = [r0 + 116]
    r3 = 1
    r1 = r3 << r1
    if ((r2 & r1) == 0) goto .L_01e40b46
    r1 = r2 & ~r1
    [r0 + 116] = r1
.L_01e40b46:
    rts
#endif /* REPLACE_fn_01e40b34 */
#ifndef REPLACE_fn_01e40b48

/* sub_01e40b48 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e40b48 */
.globl fn_01e40b48
.type fn_01e40b48, @function
fn_01e40b48:
    [--sp] = {rets, r5, r4}
    r4 = r0
    r0 = 12
    call fn_01e1582e
    r5 = r0
    if (r5 == 0) goto .L_01e40b72
    call fn_02005860
    r0 = fn_01e40be6
    [r5 + 8] = r0
    r0 = r4 + 228
    r1 = [r0 + 4]
    [r0 + 4] = r5
    [r5 + 0] = r0
    [r5 + 4] = r1
    [r1 + 0] = r5
    goto .L_01e40b7a
.L_01e40b72:
    call fn_0200587e
    call fn_02005860
.L_01e40b7a:
    {rets, r5, r4} = [sp++]
    goto fn_02005864
#endif /* REPLACE_fn_01e40b48 */
#ifndef REPLACE_fn_01e40b80

/* sub_01e40b80 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e40b80 */
.globl fn_01e40b80
.type fn_01e40b80, @function
fn_01e40b80:
    [--sp] = {rets, r4}
    r4 = r0
    r0 = [r4 + 0]
    r2 = r4 + 20
    r1 = 7
    call fn_01e3daea
    r0 = [r4 + 0]
    r1 = 18
    r2 = 0
    call fn_01e3daea
    r1 = 0
    r0 = r4
    call fn_01e40b34
    call fn_01e40b48
    r0 = [r4 + 256]
    if (r0 == 0) goto .L_01e40bb2
    r1 = h[r4 + 34] (u)
    r0 = r0.l (u)
    r1 = r1 * 10
    call fn_01e32622
.L_01e40bb2:
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e40b80 */
#ifndef REPLACE_fn_01e40bb4

/* sub_01e40bb4 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e40bb4 */
.globl fn_01e40bb4
.type fn_01e40bb4, @function
fn_01e40bb4:
    r1 = 0
    r2 = 0
    goto fn_01e3fef8
#endif /* REPLACE_fn_01e40bb4 */
#ifndef REPLACE_fn_01e40bbc

/* sub_01e40bbc (jieli_sdk_btctrler, jieli_sdk) @ 0x01e40bbc */
.globl fn_01e40bbc
.type fn_01e40bbc, @function
fn_01e40bbc:
    [--sp] = {rets, r4}
    r4 = r0
    r0 = [r4 + 0]
    r2 = r4 + 36
    r1 = 8
    call fn_01e3daea
    r0 = b[r4 + 61] (u)
    if (r0 == 1) goto .L_01e40be4
    r1 = 1
    r0 = r4
    call fn_01e40b34
    r0 = [r4 + 0]
    r1 = 18
    r2 = 0
    call fn_01e3daea
.L_01e40be4:
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e40bbc */
#ifndef REPLACE_fn_01e40be6

/* sub_01e40be6 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e40be6 */
.globl fn_01e40be6
.type fn_01e40be6, @function
fn_01e40be6:
    r1 = r0
    r2 = b[r1 + 61] (u)
    r0 = [r1 + 0]
    if (r2 != 1) goto .L_01e40c00
    r1 = h[r1 + 42] (u)
    r1 = r1 << 1
    r3 = r1 + 50
    r1 = 5
    r2 = 50
    goto .L_01e40c06
.L_01e40c00:
    r1 = 5
    r2 = 30
    r3 = 0
.L_01e40c06:
    goto fn_01e3daea
#endif /* REPLACE_fn_01e40be6 */
#ifndef REPLACE_fn_01e40c0a

/* tk5_algo_tag5_dispatch_helper (jieli_sdk_btctrler, jieli_sdk) @ 0x01e40c0a */
.globl fn_01e40c0a
.type fn_01e40c0a, @function
fn_01e40c0a:
.globl tk5_algo_tag5_dispatch_helper
.set tk5_algo_tag5_dispatch_helper, fn_01e40c0a
    r0 = [r0 + 0]
    r1 = 11
    r2 = 1
    goto fn_01e3daea
#endif /* REPLACE_fn_01e40c0a */
#ifndef REPLACE_fn_01e40c14

/* sub_01e40c14 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e40c14 */
.globl fn_01e40c14
.type fn_01e40c14, @function
fn_01e40c14:
    r1 = 62
    goto fn_01e4009e
#endif /* REPLACE_fn_01e40c14 */
#ifndef REPLACE_fn_01e40c1a

/* sub_01e40c1a (jieli_sdk_btctrler, jieli_sdk) @ 0x01e40c1a */
.globl fn_01e40c1a
.type fn_01e40c1a, @function
fn_01e40c1a:
    [--sp] = {rets, r9-r4}
    r5 = r0
    r0 = b[r5 + 60] (u)
    r8 = r1
    r7 = r5 + 228
    if (r0 != 6) goto .L_01e40c74
    r0 = 7
    b[r5 + 60] = r0
    call fn_02005860
    r4 = [r7 + 16]
    r6 = r7 + 16
    if (r4 == r6) goto .L_01e40c6c
    r9 = fn_01e40c14
    r1 = r4
.L_01e40c46:
    r0 = r4
    r2 = [r0 + 8]
    r4 = [r0 + 0]
    if (r2 != r9) goto .L_01e40c66
    r2 = [r0 + 12]
    if (r2 != 6) goto .L_01e40c66
    r2 = [r1 + 0]
    r3 = [r1 + 4]
    [r2 + 4] = r3
    [r3 + 0] = r2
    [r1 + 0] = r1
    [r1 + 4] = r1
    call fn_01e035a6
.L_01e40c66:
    r1 = r4
    if (r4 != r6) goto .L_01e40c46
.L_01e40c6c:
    call fn_02005864
    r0 = r5
    call fn_01e40b48
.L_01e40c74:
    r0 = [r7 + 28]
    if (r0 == 0) goto .L_01e40c7e
    r0 = r0.l (u)
    call fn_01e32948
.L_01e40c7e:
    call fn_02005860
    r6 = [r7 + 0]
    if (r6 == r7) goto .L_01e40ca8
.L_01e40c88:
    r0 = [r6 + 0]
    r1 = [r6 + 4]
    r4 = [r6 + 0]
    [r0 + 4] = r1
    [r1 + 0] = r0
    [r6 + 0] = r6
    [r6 + 4] = r6
    r1 = [r6 + 8]
    r0 = r5
    call r1
    r0 = r6
    call fn_01e035a6
    r6 = r4
    if (r4 != r7) goto .L_01e40c88
.L_01e40ca8:
    call fn_02005864
    r0 = h[r8 + 8] (u)
    if ((r0 & 2048) != 0) goto .L_01e40cc0
    r0 = b[r8 + 12] (u)
    b[r5 + 312] = r0
    r0 = h[r8 + 8] (u)
.L_01e40cc0:
    r0 = r0 & 48
    if (r0 != 16) goto .L_01e40cce
    r0 = b[r8 + 10] (u)
    if (r0 == 0) goto .L_01e40cd8
.L_01e40cce:
    r0 = g_ram_4f30
    call fn_01e157e4
.L_01e40cd8:
    {pc, r9-r4} = [sp++]
#endif /* REPLACE_fn_01e40c1a */
#ifndef REPLACE_fn_01e40cda

/* sub_01e40cda (jieli_sdk_btctrler, jieli_sdk) @ 0x01e40cda */
.globl fn_01e40cda
.type fn_01e40cda, @function
fn_01e40cda:
    [--sp] = {rets, r4}
    r1 = h[r1 + 16] (u)
    r1 = uextra(r1, p:4, l:2)
    r2 = r1 + -1
    r4 = r0 + 172
    if (r2 >= 2) goto .L_01e40cfc
    call fn_02005860
    csync
    r0 = [r4 + 0]
    r0 += 1
    [r4 + 0] = r0
    goto .L_01e40d0c
.L_01e40cfc:
    if (r1 != 3) goto .L_01e40d10
    call fn_02005860
    csync
    r0 = [r4 + 4]
    r0 += 1
    [r4 + 4] = r0
.L_01e40d0c:
    call fn_02005864
.L_01e40d10:
    r0 = g_ram_4f30
    {rets, r4} = [sp++]
    goto fn_01e157e4
#endif /* REPLACE_fn_01e40cda */
#ifndef REPLACE_fn_01e40d1c

/* sub_01e40d1c (jieli_sdk_btctrler, jieli_sdk) @ 0x01e40d1c */
.globl fn_01e40d1c
.type fn_01e40d1c, @function
fn_01e40d1c:
    [--sp] = {rets, r9-r4}
    r5 = r2
    r9 = r0
    if (r1 != 0) goto .L_01e40d90
    if (r0 != 0) goto .L_01e40d2a
    call fn_0200587e
.L_01e40d2a:
    call fn_02005860
    h[r9 + 64] = r5
    r7 = r9 + 236
    r6 = [r7 + 0]
    if (r6 == r7) goto .L_01e40d6c
    r8 = 32765
.L_01e40d40:
    r0 = [r6 + 12]
    r0 = r0 - r5
    r4 = [r6 + 0]
    r0 = r0.l (u)
    r0 += -1
    if (r0 <= r8) goto .L_01e40d66
    r0 = [r6 + 0]
    r1 = [r6 + 4]
    [r0 + 4] = r1
    [r1 + 0] = r0
    [r6 + 0] = r6
    [r6 + 4] = r6
    r1 = [r6 + 8]
    r0 = r9
    call r1
    r0 = r6
    call fn_01e035a6
.L_01e40d66:
    r6 = r4
    if (r4 != r7) goto .L_01e40d40
.L_01e40d6c:
    call fn_02005864
    r6 = r9 + 316
    r0 = b[r6 + 0] (u)
    r8 = g_ram_4f30
    if ((r0 & 15) == 0) goto fn_01e40d92
    r0 = r0 & 15
    r0 |= 16
    b[r6 + 0] = r0
.globl L_code_01e40d8a
L_code_01e40d8a:
    r0 = r8
    call fn_01e157e4
.globl L_code_01e40d90
L_code_01e40d90:
.L_01e40d90:
    {pc, r9-r4} = [sp++]
#endif /* REPLACE_fn_01e40d1c */
#ifndef REPLACE_fn_01e40d92

/* sub_01e40d92 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e40d92 */
.globl fn_01e40d92
.type fn_01e40d92, @function
fn_01e40d92:
    call fn_02005860
    r0 = [r7 + 8]
    r1 = r7 + 8
    if (r0 == r1) goto .L_01e40db4
    r2 = 32765
.L_01e40da2:
    r3 = [r0 + 12]
    r3 = r3 - r5
    r3 = r3.l (u)
    r3 += -1
    if (r3 > r2) goto fn_01e40dce
    r0 = [r0 + 0]
    if (r0 != r1) goto .L_01e40da2
.L_01e40db4:
    call fn_02005864
    r0 = b[r6 + 1] (u)
    if (r0 != 1) goto L_code_01e40d90
    r0 = h[r9 + 116] (u)
    r1 = g_ram_8003
    if ((r0 & r1) != 0) goto L_code_01e40d90
    goto L_code_01e40d8a
#endif /* REPLACE_fn_01e40d92 */
#ifndef REPLACE_fn_01e40dce

/* sub_01e40dce (jieli_sdk_btctrler, jieli_sdk) @ 0x01e40dce */
.globl fn_01e40dce
.type fn_01e40dce, @function
fn_01e40dce:
    call fn_02005864
    goto L_code_01e40d8a
#endif /* REPLACE_fn_01e40dce */
#ifndef REPLACE_fn_01e40dd4

/* sub_01e40dd4 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e40dd4 */
.globl fn_01e40dd4
.type fn_01e40dd4, @function
fn_01e40dd4:
    rts
#endif /* REPLACE_fn_01e40dd4 */
#ifndef REPLACE_fn_01e40dd6

/* sub_01e40dd6 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e40dd6 */
.globl fn_01e40dd6
.type fn_01e40dd6, @function
fn_01e40dd6:
    [--sp] = {rets, r4}
    r4 = r0
    if (r4 == 0) goto .L_01e40df6
    call fn_01e3fa52
    r0 = b[r4 + 60] (u)
    r0 |= 1
    r0 = r0.b0 (u)
    r1 = 8
    if (r0 == 7) goto .L_01e40df0
    r1 = 62
.L_01e40df0:
    r0 = r4
    call fn_01e4009e
.L_01e40df6:
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e40dd6 */
#ifndef REPLACE_fn_01e40df8

/* sub_01e40df8 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e40df8 */
.globl fn_01e40df8
.type fn_01e40df8, @function
fn_01e40df8:
    [--sp] = {rets, r4}
    r4 = r0
    if (r4 == 0) goto .L_01e40e14
    call fn_01e3fa3c
    r1 = 0
    r2 = 4
    r0 = r4
    call fn_01e400da
    r1 = 34
    r0 = r4
    call fn_01e4009e
.L_01e40e14:
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e40df8 */
#ifndef REPLACE_fn_01e40e16

/* sub_01e40e16 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e40e16 */
.globl fn_01e40e16
.type fn_01e40e16, @function
fn_01e40e16:
    [--sp] = {rets, r15-r4}
    sp += -20
    r7 = g_ram_4f28
    r5 = [r7 + 4]
    r6 = r0
    call fn_02005860
    r4 = [r5 + 0]
    if (r4 == r5) goto .L_01e40e38
.L_01e40e2e:
    r0 = b[r4 + 14] (u)
    if (r0 == 0) goto .L_01e40e3e
    r4 = [r4 + 0]
    if (r4 != r5) goto .L_01e40e2e
.L_01e40e38:
    call fn_02005864
    goto .L_01e40e62
.L_01e40e3e:
    r0 = 1
    b[r4 + 14] = r0
    call fn_02005864
    r0 = g_ram_4e70
    r0 = [r0 + 0]
    r3 = [r0 + 24]
    r0 = b[r4 + 17] (u)
    r4 += 16
    r2 = r0 + 2
    r0 = 4
    r1 = r4
    call r3
    r0 = r4
    call fn_01e034fa
.L_01e40e62:
    r0 = g_ram_160c
    r1 = [r0 + 0]
    r0 = 1
    [sp+4] = r6
    if (r1 == 0) goto .L_01e40e90
    r1 = [r1 + 4]
    if (r1 == 0) goto .L_01e40e90
    r4 = [r1 + 0]
    if (r4 == 0) goto .L_01e40e90
    r0 = [r4 + 0]
    r1 = fn_01e416ce
    call fn_01e3e712
    r2 = sp + 16
    r1 = 19
    r0 = r4
    call fn_01e3daea
    r0 = [sp+16]
.L_01e40e90:
    r10 = [r7 + 116]
    r14 = r7 + 116
    r0 = r0 & 1
    if (r10 == r14) goto .L_01e4108c
    r12 = ro_01e3790f
    r9 = 32765
.L_01e40eaa:
    [sp+8] = r0
    r8 = r10
.L_01e40eae:
    r10 = [r8 + 0]
    csync
    r0 = [r8 + 120]
    r15 = r8 + -52
    r13 = r8 + 64
    if (r0 == 0) goto .L_01e40f32
    r11 = r13 + 64
    r5 = 0
.L_01e40ec8:
    r0 = [r13 + 64]
    if (r0 == r11) goto .L_01e40f66
    call fn_02005860
    csync
    r0 = [r8 + 120]
    r0 += -1
    [r8 + 120] = r0
    call fn_02005864
    r0 = [r13 + 64]
    r1 = 0
    if (r0 == r11) goto .L_01e40f0c
    r2 = b[r0 + 8] (u)
    r2 += -1
    b[r0 + 8] = r2
    if ((r2 & 255) != 0) goto .L_01e40f0c
    r1 = [r0 + 0]
    r2 = [r0 + 4]
    [r1 + 4] = r2
    [r2 + 0] = r1
    [r0 + 0] = r0
    [r0 + 4] = r0
    call fn_01e035a6
    r1 = 1
.L_01e40f0c:
    csync
    r0 = [r8 + 120]
    r5 += r1
    if (r0 != 0) goto .L_01e40ec8
    if ((r5 & 255) == 0) goto .L_01e40f32
    r3 = h[r13 + 52] (u)
    r1 = r5.b0 (u)
    r0 = 19
    r2 = 1
    [sp] = r1
    r1 = ro_01e378fb
    call fn_01e3cbc6
.L_01e40f32:
    csync
    goto .L_01e40f60
.L_01e40f36:
    call fn_02005860
    csync
    r0 = [r8 + 124]
    r0 += -1
    [r8 + 124] = r0
    call fn_02005864
    r0 = 32768
    r2 = 0
    r1 = r15
    call fn_01e40240
    r1 = 0
    r0 = r15
    call fn_01e402d8
    csync
.L_01e40f60:
    r0 = [r8 + 124]
    if (r0 != 0) goto .L_01e40f36
.L_01e40f66:
    r0 = [r8 + -52]
    r1 = b[r8 + 9] (u)
    r0 = [r0 + 0]
    if (r1 != 1) goto .L_01e40f7c
    r1 = fn_01e41140
    goto .L_01e40f82
.L_01e40f7c:
    r1 = fn_01e419ce
.L_01e40f82:
    call fn_01e3e712
    r6 = h[r8 + 12] (u)
    call fn_02005860
    r5 = [r8 + 192]
    r7 = r8 + 192
    if (r5 == r7) goto .L_01e40fc6
.L_01e40f9a:
    r0 = [r5 + 12]
    r0 = r0 - r6
    r4 = [r5 + 0]
    r0 = r0.l (u)
    r0 += -1
    if (r0 <= r9) goto .L_01e40fc0
    r0 = [r5 + 0]
    r1 = [r5 + 4]
    [r0 + 4] = r1
    [r1 + 0] = r0
    [r5 + 0] = r5
    [r5 + 4] = r5
    r1 = [r5 + 8]
    r0 = r15
    call r1
    r0 = r5
    call fn_01e035a6
.L_01e40fc0:
    r5 = r4
    if (r4 != r7) goto .L_01e40f9a
.L_01e40fc6:
    call fn_02005864
    r0 = b[r8 + 8] (u)
    if (r0 != 8) goto .L_01e40fec
    r0 = r15
    call fn_01e3fb4e
    r0 = 254
    r2 = 0
    r3 = 0
    r1 = r12
    call fn_01e3cbc6
    r8 = r10
    if (r8 != r14) goto .L_01e40eae
    goto .L_01e4108a
.L_01e40fec:
    r5 = r8 + 264
    r0 = b[r5 + 1] (u)
    if (r0 != 1) goto .L_01e4104c
    r0 = h[r13 + 0] (u)
    r1 = r9 + 6
    if ((r0 & r1) != 0) goto .L_01e4104c
    r0 = r15
    call fn_01e3fd84
    if (r0 == 0) goto .L_01e4104c
    r0 = h[r13 + 52] (u)
    r1 = g_ram_1665
    b[r1 + 0] = r0
    r0 = r0 >> 8
    b[r1 + 1] = r0
    r0 = h[r8 + -22] (u)
    b[r1 + 2] = r0
    r2 = r0 >> 8
    b[r1 + 3] = r2
    b[r1 + 5] = r2
    b[r1 + 4] = r0
    r0 = h[r8 + -20] (u)
    b[r1 + 6] = r0
    r0 = r0 >> 8
    b[r1 + 7] = r0
    r0 = h[r8 + -18] (u)
    b[r1 + 8] = r0
    r0 = r0 >> 8
    b[r1 + 9] = r0
    r0 = 2
    b[r5 + 1] = r0
    r0 = r15
    r1 = emb_01e3f9a4
    call fn_01e404dc
.L_01e4104c:
    r0 = [r8 + -52]
    r2 = sp + 12
    r1 = 19
    call fn_01e3daea
    r0 = b[r5 + 0] (u)
    r4 = [sp+12]
    if (r0 < 16) goto .L_01e41080
    r0 = r0 & 15
    if (r0 == 0) goto .L_01e41080
    b[r5 + 0] = r0
    r3 = h[r13 + 52] (u)
    r1 = h[r8 + 12] (u)
    r0 = 240
    r2 = 0
    [sp] = r1
    r1 = ro_01e37905
    call fn_01e3fe5e
.L_01e41080:
    r0 = [sp+8]
    r0 &= r4
    if (r10 != r14) goto .L_01e40eaa
    goto .L_01e4108c
.L_01e4108a:
    r0 = [sp+8]
.L_01e4108c:
    if (r0 == 0) goto .L_01e410ac
    r0 = g_ram_4f28
    r4 = [r0 + 4]
    call fn_02005860
    r5 = [r4 + 0]
    call fn_02005864
    if (r5 != r4) goto .L_01e410ac
    r1 = 0
    r0 = [sp+4]
    call fn_01e158ac
.L_01e410ac:
    sp += 20
    {pc, r15-r4} = [sp++]
#endif /* REPLACE_fn_01e40e16 */
#ifndef REPLACE_fn_01e410b0

/* sub_01e410b0 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e410b0 */
.globl fn_01e410b0
.type fn_01e410b0, @function
fn_01e410b0:
    r0 = [r0 + 0]
    r1 = 18
    r2 = 1
    goto fn_01e3daea
#endif /* REPLACE_fn_01e410b0 */
#ifndef REPLACE_fn_01e410ba

/* sub_01e410ba (jieli_sdk_btctrler, jieli_sdk) @ 0x01e410ba */
.globl fn_01e410ba
.type fn_01e410ba, @function
fn_01e410ba:
    r0 = g_ram_1608
    r0 = h[r0 + 0] (u)
    rts
#endif /* REPLACE_fn_01e410ba */
#ifndef REPLACE_fn_01e410c4

/* sub_01e410c4 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e410c4 */
.globl fn_01e410c4
.type fn_01e410c4, @function
fn_01e410c4:
    [--sp] = {rets, r4}
    r2 = b[r1 + 10] (u)
    if (r2 == 0) goto .L_01e41106
    r3 = b[r0 + 168] (u)
    b[r1 + 16] = r3
    r3 = h[r1 + 8] (u)
    r4 = uextra(r3, p:4, l:2)
    r3 = r1 + 16
    if (r4 == 2) goto .L_01e410e4
    if (r4 != 1) goto .L_01e410ee
    r4 = 16
    goto .L_01e410e6
.L_01e410e4:
    r4 = 32
.L_01e410e6:
    r0 = b[r0 + 169] (u)
    r0 |= r4
    b[r1 + 17] = r0
.L_01e410ee:
    b[r1 + 18] = r2
    r0 = 0
    b[r1 + 19] = r0
    r0 = g_ram_4e70
    r0 = [r0 + 0]
    r4 = [r0 + 24]
    r2 += 4
    r0 = 2
    r1 = r3
    call r4
.L_01e41106:
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e410c4 */
#ifndef REPLACE_fn_01e41108

/* sub_01e41108 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e41108 */
.globl fn_01e41108
.type fn_01e41108, @function
fn_01e41108:
    r1 = b[r0 + 21] (u)
    r1 = r1 >> 4
    r1 = r1 & 14
    r2 = emb_01e3f970
    r1 = h[r1+r2] (u)
    r2 = h[r0 + 10] (u)
    r3 = h[r0 + 12] (u)
    r1 = r1 + 500
    r1 = r2 * r1
    r2 = r3 + 1
    r1 = r1 * r2
    r2 = 1250
    r1 = r1 * r2
    r2 = 1000000
    r1 = r1 / r2 (u)
    r1 = r1 << 1
    r1 += 2
    h[r0 + 22] = r1
    rts
#endif /* REPLACE_fn_01e41108 */
#ifndef REPLACE_fn_01e41140

/* sub_01e41140 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e41140 */
.globl fn_01e41140
.type fn_01e41140, @function
fn_01e41140:
    [--sp] = {rets, r15-r4}
    sp += -20
    r5 = r0
    r6 = r5 + 204
    r3 = [r6 + 124]
    r4 = r1
    r7 = r4 + 8
    if (r3 == 0) goto .L_01e4116e
    r2 = b[r7 + 2] (u)
    r1 = r7 + 12
    call r3
    r0 = h[r7 + 0] (u)
    r1 = uextra(r0, p:4, l:2)
    r1 += -1
    r1 = r1.l (u)
    if (r1 > 1) goto .L_01e41170
    r0 = r4
    call fn_01e03574
    goto .L_01e41262
.L_01e4116e:
    r0 = h[r7 + 0] (u)
.L_01e41170:
    r0 = r0 >> 4
    if ((r0 & 3) == 0) goto .L_01e41262
    r0 = r0 & 3
    if (r0 == 3) goto .L_01e41188
    r0 = r5
    r1 = r4
    call fn_01e410c4
    goto .L_01e41262
.L_01e41188:
    r3 = b[r7 + 12] (u)
    r8 = ro_01e37ff3
    if (r3 > 69) goto .L_01e41240
    r10 = r7 + 13
    r0 = r3 << 1
    r2 = g_ram_161c
    r9 = ro_01e3790e
    r12 = r5 + 40
    r11 = r5 + 112
    tbh [r0]
.Ljtbl_01e411ae:
    .short (.L_01e41266 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41330 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41370 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41388 - .Ljtbl_01e411ae) / 2
    .short (.L_01e4123a - .Ljtbl_01e411ae) / 2
    .short (.L_01e4123a - .Ljtbl_01e411ae) / 2
    .short (.L_01e41488 - .Ljtbl_01e411ae) / 2
    .short (.L_01e4124e - .Ljtbl_01e411ae) / 2
    .short (.L_01e4149c - .Ljtbl_01e411ae) / 2
    .short (.L_01e414f2 - .Ljtbl_01e411ae) / 2
    .short (.L_01e4153c - .Ljtbl_01e411ae) / 2
    .short (.L_01e4154a - .Ljtbl_01e411ae) / 2
    .short (.L_01e4155c - .Ljtbl_01e411ae) / 2
    .short (.L_01e4124e - .Ljtbl_01e411ae) / 2
    .short (.L_01e4124e - .Ljtbl_01e411ae) / 2
    .short (.L_01e4159a - .Ljtbl_01e411ae) / 2
    .short (.L_01e4124e - .Ljtbl_01e411ae) / 2
    .short (.L_01e4124e - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e4124e - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e4124e - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e4124e - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e4124e - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e415a0 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e41244 - .Ljtbl_01e411ae) / 2
    .short (.L_01e415d4 - .Ljtbl_01e411ae) / 2
.L_01e4123a:
    call fn_0200587e
    goto .L_01e4124e
.L_01e41240:
    if (r3 == 73) goto .L_01e41602
.L_01e41244:
    r1 = 7
.L_01e41246:
    r0 = r5
    r2 = r8
.L_01e4124a:
    call fn_01e3fd92
.globl L_code_01e4124e
L_code_01e4124e:
.L_01e4124e:
    r0 = b[r7 + 12] (u)
    r0 |= 16384
    r1 = r5
    r2 = r4
    call fn_01e40240
    r0 = r5
    r1 = r4
    call fn_01e402d8
.L_01e41262:
    sp += 20
    {pc, r15-r4} = [sp++]
.L_01e41266:
    r1 = 9
    r0 = r10
    call fn_01e157ac
    r1 = b[r7 + 13] (u)
    r11 = h[r5 + 30] (u)
    r8 = r0
    b[r5 + 27] = r1
    r1 = 1
    r0 = r10
    call fn_01e157ac
    r9 = r0
    h[r5 + 28] = r0
    r1 = 3
    r0 = r10
    call fn_01e157ac
    h[r5 + 30] = r0
    r1 = 5
    r0 = r10
    call fn_01e157ac
    h[r5 + 32] = r0
    r1 = 7
    r0 = r10
    call fn_01e157ac
    h[r5 + 34] = r0
    r10 = h[r5 + 42] (u)
    r6 = b[r12 + 1] (u)
    r0 = r5 + 20
    call fn_01e41108
    r0 = r6 >> 4
    r0 = r0 & 14
    r1 = emb_01e3f970
    r0 = h[r0+r1] (u)
    r1 = 1250
    r2 = 625000
    r2 += r0 * r1
    r0 = r9 + r11
    r0 = r2 * r0
    r2 = h[r5 + 42] (u)
    r1 = 1000000
    r0 = r0 / r1 (u)
    r1 = r0 << 1
    r0 = r1 + 2
    if (r2 < 1001) goto .L_01e412ee
    r2 = 1000
    h[r5 + 42] = r2
.L_01e412ee:
    r2 = 0
    if (r10 <= r0) goto .L_01e41302
    r2 = 65534
    r2 += r10
    r1 = r2 - r1
    r0 = r0 << 1
    r2 = r1 + r0
.L_01e41302:
    h[r5 + 44] = r2
    r0 = [r5 + 0]
    r1 = 4
    r3 = 0
    r2 = r8
    call fn_01e3daea
    r2 = r8 + -1
    r1 = fn_01e40b80
    r0 = r5
    call fn_01e3ff48
    r1 = fn_01e41656
    r0 = r5
    r2 = r8
    call fn_01e3ff80
    goto .L_01e4124e
.L_01e41330:
    r0 = r5 + 36
    r2 = 5
    r1 = r10
    call rom_memcpy
    r1 = 5
    r0 = r10
    call fn_01e157ac
    r1 = h[r7 + 6] (u)
    r6 = r0
    if (r6 == r1) goto fn_01e4164e
    r0 = r6 - r1
    r0 = r0.l (u)
    r1 = 32767
    if (r0 >= r1) goto fn_01e4164e
    r0 = [r5 + 0]
    r1 = 4
    r3 = 1
    r2 = r6
    call fn_01e3daea
    r2 = r6 + -1
    r1 = fn_01e40bbc
    goto .L_01e41380
.L_01e41370:
    r2 = h[r12 + 24] (u)
    r0 = b[r7 + 13] (u)
    b[r5 + 313] = r0
    r1 = fn_01e4165e
.L_01e41380:
    r0 = r5
    call fn_01e3ff48
    goto .L_01e4124e
.L_01e41388:
    r1 = b[r12 + 21] (u)
    r9 = 1
    if (r1 == 1) goto .L_01e413a0
    call fn_0200587e
    r1 = b[r12 + 21] (u)
    if (r1 == 1) goto .L_01e413a0
    r9 = 0
.L_01e413a0:
    r14 = b[r7 + 25] (u)
    r2 = b[r7 + 29] (u)
    r3 = b[r7 + 23] (u)
    r12 = b[r7 + 24] (u)
    r0 = b[r7 + 30] (u)
    r13 = b[r7 + 28] (u)
    r1 = b[r7 + 27] (u)
    r15 = b[r7 + 26] (u)
    b[r6 + 7] = r0
    b[r6 + 5] = r13
    b[r6 + 4] = r1
    b[r6 + 3] = r15
    b[r6 + 1] = r12
    b[r6 + 0] = r3
    r2 <= insert(r0, p:8, l:8)
    r1 <= insert(r2, p:16, l:16)
    r0 = r1 >> 16
    b[r6 + 6] = r0
    r14 <= insert(r15, p:8, l:8)
    r3 <= insert(r14, p:16, l:16)
    r0 = r3 >> 16
    b[r6 + 2] = r0
    r0 = r4 + 40
    r1 = b[r0 + 2] (u)
    r2 = b[r0 + 0] (u)
    r3 = b[r7 + 31] (u)
    r0 = b[r0 + 1] (u)
    b[r6 + 19] = r1
    b[r6 + 17] = r2
    b[r6 + 16] = r3
    r0 <= insert(r1, p:8, l:8)
    r3 <= insert(r0, p:16, l:16)
    r0 = r3 >> 16
    b[r6 + 18] = r0
    if (r9 != 0) goto .L_01e41408
    call fn_0200587e
.L_01e41408:
    r0 = sp + 16
    r1 = 4
    call fn_01e1584c
    r0 = [sp+16]
    b[r6 + 20] = r0
    r1 = r0 >> 24
    b[r6 + 23] = r1
    r1 = r0 >> 16
    b[r6 + 22] = r1
    r0 = r0 >> 8
    b[r6 + 21] = r0
    r0 = sp + 8
    r1 = 8
    call fn_01e1584c
    r0 = [sp+12]
    r1 = [sp+8]
    b[r6 + 12] = r0
    b[r6 + 8] = r1
    r2 = r0 >> 24
    b[r6 + 15] = r2
    r2 = r0 >> 16
    b[r6 + 14] = r2
    r0 = r0 >> 8
    b[r6 + 13] = r0
    r0 = r1 >> 24
    b[r6 + 11] = r0
    r0 = r1 >> 16
    b[r6 + 10] = r0
    r0 = r1 >> 8
    b[r6 + 9] = r0
    r0 = r11 + 112
    [sp+4] = r0
    r0 = r11 + 100
    r1 = fn_01e41666
    r3 = ro_01e37912
    r2 = 4
    [sp] = r0
    r0 = r5
    call fn_01e3fe10
    r2 = h[r11 + 56] (u)
    r3 = r7 + 21
    r1 = ro_01e378e2
    r0 = 5
    [sp] = r3
    r3 = r10
    call fn_01e3fe5e
    if (r0 != 0) goto .L_01e4124e
    r1 = 13
    r3 = 6
    goto .L_01e41246
.L_01e41488:
    r0 = [r5 + 0]
    r1 = 10
    r2 = 1
    r6 = 1
    call fn_01e3daea
    b[r12 + 27] = r6
    r1 = 6
    goto .L_01e41644
.L_01e4149c:
    r11 = b[r10 + 2] (u)
    r1 = b[r10 + 6] (u)
    r3 = b[r7 + 13] (u)
    r8 = b[r10 + 1] (u)
    r6 = b[r10 + 7] (u)
    r9 = b[r10 + 5] (u)
    r0 = b[r10 + 4] (u)
    r10 = b[r10 + 3] (u)
    b[r2 + 28] = r6
    b[r2 + 26] = r9
    b[r2 + 25] = r0
    b[r2 + 24] = r10
    b[r2 + 22] = r8
    b[r2 + 21] = r3
    r1 <= insert(r6, p:8, l:8)
    r0 <= insert(r1, p:16, l:16)
    r0 = r0 >> 16
    b[r2 + 27] = r0
    r11 <= insert(r10, p:8, l:8)
    r3 <= insert(r11, p:16, l:16)
    r0 = r3 >> 16
    b[r2 + 23] = r0
    r3 = r2 + 34
    r2 = ro_01e37923
    r1 = 9
    goto .L_01e41596
.L_01e414f2:
    r11 = b[r10 + 2] (u)
    r1 = b[r10 + 6] (u)
    r3 = b[r7 + 13] (u)
    r8 = b[r10 + 1] (u)
    r6 = b[r10 + 7] (u)
    r9 = b[r10 + 5] (u)
    r0 = b[r10 + 4] (u)
    r10 = b[r10 + 3] (u)
    b[r2 + 28] = r6
    b[r2 + 26] = r9
    b[r2 + 25] = r0
    b[r2 + 24] = r10
    b[r2 + 22] = r8
    b[r2 + 21] = r3
    r1 <= insert(r6, p:8, l:8)
    r0 <= insert(r1, p:16, l:16)
    r0 = r0 >> 16
    b[r2 + 27] = r0
    r11 <= insert(r10, p:8, l:8)
    r3 <= insert(r11, p:16, l:16)
    r0 = r3 >> 16
    b[r2 + 23] = r0
    goto .L_01e4124e
.L_01e4153c:
    r0 = [r5 + 0]
    r1 = 11
    r2 = 0
    call fn_01e3daea
    r1 = 11
    goto .L_01e41644
.L_01e4154a:
    r0 = [r5 + 0]
    r1 = 10
    r2 = 0
    r6 = 0
    call fn_01e3daea
    b[r12 + 27] = r6
    goto .L_01e4124e
.L_01e4155c:
    r0 = b[r7 + 13] (u)
    b[r2 + 29] = r0
    r1 = 1
    r0 = r10
    call fn_01e157ac
    h[r2 + 30] = r0
    r1 = 3
    r0 = r10
    call fn_01e157ac
    h[r2 + 32] = r0
    r0 = b[r11 + 0] (u)
    r0 = r0 << 3
    r0 += r5
    r0 = [r0 + 72]
    if (r0 != 0) goto .L_01e4124e
    r3 = b[r2 + 50] (u)
    r0 = h[r2 + 52] (u)
    r1 = h[r2 + 54] (u)
    [sp+4] = r1
    r2 = ro_01e37901
    r1 = 12
    [sp] = r0
.L_01e41596:
    r0 = r5
    goto .L_01e4124a
.L_01e4159a:
    r1 = 7
    r3 = 15
    goto .L_01e41246
.L_01e415a0:
    call fn_01e3c8ec
    r6 = r0
    call fn_01e3ab52
    r0 = [r5 + 0]
    call fn_01e3e840
    r1 = ro_01e3790f
    r0 = 254
    r2 = 2
    r3 = 1
    call fn_01e3cbc6
    r0 = 15
    [sp+4] = r0
    r3 = 0
    if (r6 == 0) goto .L_01e415ca
    r3 = 255
.L_01e415ca:
    r1 = 65
    [sp] = r3
    r0 = r5
    r2 = r9
    goto .L_01e4124a
.L_01e415d4:
    r0 = h[r11 + 56] (u)
    r1 = g_ram_1608
    h[r1 + 0] = r0
    r0 = 0
    [sp+4] = r0
    r0 = 1
    r1 = 72
    r3 = 15
    [sp] = r0
    r0 = r5
    r2 = r9
    call fn_01e3fd92
    r0 = 4194315
    r1 = 0
    call fn_01e3cb0a
    goto .L_01e4124e
.L_01e41602:
    call fn_01e3c8ec
    if (r0 != 0) goto .L_01e4124e
    r0 = b[r7 + 16] (u)
    r1 = b[r7 + 15] (u)
    r2 = b[r7 + 14] (u)
    r3 = b[r7 + 13] (u)
    r0 = r0 << 24
    r0 <= insert(r1, p:16, l:8)
    r0 <= insert(r2, p:8, l:8)
    r0 |= r3
    call fn_01e3c904
    r0 = b[r7 + 17] (u)
    if (r0 == 0) goto .L_01e4163c
    call fn_01e3c916
    call fn_01e3c94e
    r2 = r0
    r1 = ro_01e37959
    r0 = 246
    call fn_01e3cbc6
.L_01e4163c:
    r0 = [r5 + 0]
    call fn_01e3e840
    r1 = 80
.L_01e41644:
    r2 = 0
    r0 = r5
    call fn_01e3fd92
    goto .L_01e4124e
#endif /* REPLACE_fn_01e41140 */
#ifndef REPLACE_fn_01e4164e

/* sub_01e4164e (jieli_sdk_btctrler, jieli_sdk) @ 0x01e4164e */
.globl fn_01e4164e
.type fn_01e4164e, @function
fn_01e4164e:
    r0 = r5
    call fn_01e40bbc
    goto L_code_01e4124e
#endif /* REPLACE_fn_01e4164e */
#ifndef REPLACE_fn_01e41656

/* sub_01e41656 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e41656 */
.globl fn_01e41656
.type fn_01e41656, @function
fn_01e41656:
    r1 = 0
    r2 = 0
    goto fn_01e3fef8
#endif /* REPLACE_fn_01e41656 */
#ifndef REPLACE_fn_01e4165e

/* sub_01e4165e (jieli_sdk_btctrler, jieli_sdk) @ 0x01e4165e */
.globl fn_01e4165e
.type fn_01e4165e, @function
fn_01e4165e:
    r1 = b[r0 + 313] (u)
    goto fn_01e4009e
#endif /* REPLACE_fn_01e4165e */
#ifndef REPLACE_fn_01e41666

/* sub_01e41666 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e41666 */
.globl fn_01e41666
.type fn_01e41666, @function
fn_01e41666:
    r0 = [r0 + 0]
    r1 = 17
    r2 = 1
    goto fn_01e3daea
#endif /* REPLACE_fn_01e41666 */
#ifndef REPLACE_fn_01e41670

/* sub_01e41670 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e41670 */
.globl fn_01e41670
.type fn_01e41670, @function
fn_01e41670:
    [--sp] = {rets, r9-r4}
    sp += -64
    r8 = r1
    r1 = ro_01e378ea
    if (r0 == 0) goto .L_01e416a8
    r3 = h[r0 + 168] (u)
    r9 = b[r0 + 61] (u)
    r5 = b[r0 + 11] (u)
    r6 = h[r0 + 30] (u)
    r7 = h[r0 + 32] (u)
    r2 = h[r0 + 34] (u)
    r4 = b[r0 + 62] (u)
    [sp+24] = r4
    [sp+20] = r2
    [sp+16] = r7
    [sp+12] = r6
    r0 += 12
    [sp+8] = r0
    [sp+4] = r5
    r0 = 1
    [sp] = r9
    goto .L_01e416c4
.L_01e416a8:
    r2 = 0
    h[sp+32] = r2
    [sp+28] = r2
    [sp+24] = r2
    [sp+20] = r2
    [sp+16] = r2
    [sp+12] = r2
    r0 = sp + 28
    [sp+8] = r0
    [sp+4] = r2
    r0 = 1
    r3 = 0
    [sp] = r2
.L_01e416c4:
    r2 = r8
    call fn_01e3fe5e
    sp += 64
    {pc, r9-r4} = [sp++]
#endif /* REPLACE_fn_01e41670 */
#ifndef REPLACE_fn_01e416ce

/* sub_01e416ce (jieli_sdk_btctrler, jieli_sdk) @ 0x01e416ce */
.globl fn_01e416ce
.type fn_01e416ce, @function
fn_01e416ce:
    [--sp] = {rets, r9-r4}
    r4 = r1
    r1 = h[r4 + 8] (u)
    r1 = r1 & 15
    r5 = r0
    if (r1 != 5) goto .L_01e417f8
    r0 = g_ram_160c
    r0 = [r0 + 0]
    r0 = [r0 + 4]
    r6 = 0
    [r0 + 0] = r6
    call fn_01e3fa00
    r9 = g_ram_4f28
    r0 = h[r9 + 112] (u)
    r1 = 1
.L_01e416fc:
    r2 = r1 << r6
    if ((r0 & r2) == 0) goto .L_01e41710
    r6 += 1
    if (r6 < 16) goto .L_01e416fc
    call fn_0200587e
    goto .L_01e41716
.L_01e41710:
    r0 |= r2
    h[r9 + 112] = r0
.L_01e41716:
    r0 = r6 | 80
    r8 = r5 + 168
    h[r8 + 0] = r0
    r0 = g_ram_1614
    r1 = b[r0 + 0] (u)
    r0 = 27
    r2 = 27
    if (r1 != 0) goto .L_01e41732
    r2 = 0
.L_01e41732:
    r6 = r5 + 284
    h[r6 + 0] = r2
    r1 = g_ram_1610
    r3 = b[r1 + 0] (u)
    r1 = 27
    if (r3 != 0) goto .L_01e41746
    r1 = 251
.L_01e41746:
    h[r6 + 2] = r1
    r1 = g_ram_1618
    r7 = b[r1 + 0] (u)
    r1 = 2120
    r3 = r1
    if (r7 != 0) goto .L_01e4175a
    r3 = 0
.L_01e4175a:
    h[r6 + 12] = r3
    h[r6 + 14] = r1
    h[r6 + 4] = r0
    h[r6 + 6] = r0
    r0 = 328
    h[r6 + 16] = r0
    h[r6 + 18] = r0
    h[r6 + 8] = r2
    r0 = [r5 + 0]
    r1 = 15
    call fn_01e3daea
    r0 = h[r6 + 4] (u)
    r2 = h[r6 + 2] (u)
    if (r2 < r0) goto .L_01e4177e
    r2 = r0
.L_01e4177e:
    h[r6 + 10] = r2
    r0 = [r5 + 0]
    r1 = 16
    call fn_01e3daea
    r1 = h[r6 + 18] (u)
    r0 = h[r6 + 12] (u)
    if (r0 < r1) goto .L_01e41792
    r0 = r1
.L_01e41792:
    h[r6 + 20] = r0
    r1 = h[r6 + 16] (u)
    r0 = h[r6 + 14] (u)
    if (r0 < r1) goto .L_01e4179e
    r0 = r1
.L_01e4179e:
    h[r6 + 22] = r0
    r0 = b[r9 + 114] (u)
    r0 += 1
    b[r9 + 114] = r0
    r0 = [r9 + 120]
    r1 = r5 + 52
    [r9 + 120] = r1
    r2 = r9 + 116
    [r5 + 52] = r2
    [r5 + 56] = r0
    [r0 + 0] = r1
    r0 = h[r4 + 8] (u)
    r0 = r0 & 15
    if (r0 == 3) goto .L_01e417f4
    r0 = h[r5 + 34] (u)
    r0 = r0 * 10
    r1 = fn_01e40dd6
    call fn_01e1583e
    [r8 + 88] = r0
    if (r0 != 0) goto .L_01e417e8
    call fn_0200587e
    r0 = [r8 + 88]
.L_01e417e8:
    r1 = r5
    call fn_01e15846
    r1 = 0
    r0 = r5
    call fn_01e41670
.L_01e417f4:
    r0 = b[r4 + 12] (u)
    b[r6 + 28] = r0
.L_01e417f8:
    {pc, r9-r4} = [sp++]
#endif /* REPLACE_fn_01e416ce */
#ifndef REPLACE_fn_01e417fa

/* sub_01e417fa (jieli_sdk_btctrler, jieli_sdk) @ 0x01e417fa */
.globl fn_01e417fa
.type fn_01e417fa, @function
fn_01e417fa:
    [--sp] = rets
    if (r0 == 0) goto .L_01e41808
    call fn_01e3fa00
    r0 = 0
    r1 = 60
    call fn_01e41670
.L_01e41808:
    pc = [sp++]
#endif /* REPLACE_fn_01e417fa */
#ifndef REPLACE_fn_01e4180a

/* sub_01e4180a (jieli_sdk_btctrler, jieli_sdk) @ 0x01e4180a */
.globl fn_01e4180a
.type fn_01e4180a, @function
fn_01e4180a:
    [--sp] = {rets, r8-r4}
    r2 = g_ram_161c
    r7 = [r2 + 152]
    r5 = r1
    r6 = r0
    r4 = r2 + 152
    r8 = 0
    if (r7 == r4) goto .L_01e41846
.L_01e41824:
    r1 = r7 + -7
    r2 = 6
    r0 = r5
    call rom_memcmp
    if (r0 != 0) goto .L_01e4183c
    r0 = r7 + -8
    r1 = b[r0 + 0] (u)
    if (r1 == r6) goto .L_01e41844
.L_01e4183c:
    r7 = [r7 + 0]
    if (r7 != r4) goto .L_01e41824
    goto .L_01e41846
.L_01e41844:
    r8 = r0
.L_01e41846:
    r0 = r8
    {pc, r8-r4} = [sp++]
#endif /* REPLACE_fn_01e4180a */
#ifndef REPLACE_fn_01e4184a

/* sub_01e4184a (jieli_sdk_btctrler, jieli_sdk) @ 0x01e4184a */
.globl fn_01e4184a
.type fn_01e4184a, @function
fn_01e4184a:
    [--sp] = {rets, r6-r4}
    r4 = r0
    r0 = h[r4 + 8] (u)
    r0 = r0 & 15
    if (r0 == 3) goto .L_01e41860
    if (r0 == 5) goto .L_01e41860
    call fn_0200587e
.L_01e41860:
    r0 = g_ram_51b4
    r6 = b[r0 + 14] (u)
    r5 = g_ram_51b0
    r0 = 0
    b[r5 + 0] = r0
    if ((r6 & 1) == 0) goto .L_01e4188e
    r0 = h[r4 + 8] (u)
    r1 = r0 & 15
    if (r1 != 3) goto .L_01e4188e
    r0 = uextra(r0, p:7, l:1)
    r1 = r4 + 20
    call fn_01e4180a
    if (r0 != 0) goto .L_01e4188e
    r0 = 1
    b[r5 + 0] = r0
.L_01e4188e:
    if ((r6 & 2) == 0) goto .L_01e418aa
    r0 = h[r4 + 8] (u)
    r1 = r0 & 15
    if (r1 != 5) goto .L_01e418aa
    r0 = uextra(r0, p:7, l:1)
    r1 = r4 + 20
    call fn_01e4180a
    if (r0 != 0) goto .L_01e418aa
    r0 = 1
    b[r5 + 0] = r0
.L_01e418aa:
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e4184a */
#ifndef REPLACE_fn_01e418ac

/* sub_01e418ac (jieli_sdk_btctrler, jieli_sdk) @ 0x01e418ac */
.globl fn_01e418ac
.type fn_01e418ac, @function
fn_01e418ac:
    r0 = g_ram_4f30
    goto fn_01e157e4
#endif /* REPLACE_fn_01e418ac */
#ifndef REPLACE_fn_01e418b6

/* sub_01e418b6 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e418b6 */
.globl fn_01e418b6
.type fn_01e418b6, @function
fn_01e418b6:
    [--sp] = {rets, r10-r4}
    r4 = r1
    r5 = h[r4 + 8] (u)
    r10 = r0
    r0 = r5 & 15
    r8 = g_ram_51b0
    if (r0 == 5) goto .L_01e418dc
    if (r0 != 3) goto .L_01e419bc
    r0 = r4
    call fn_01e4184a
    r0 = b[r8 + 0] (u)
    if (r0 == 0) goto .L_01e419ae
    goto .L_01e419bc
.L_01e418dc:
    r7 = [r10 + 0]
    r0 = 336
    call fn_01e1582e
    r6 = r0
    [r6 + 0] = r7
    r1 = r10 + 4
    r0 = r6 + 4
    r2 = 7
    call rom_memcpy
    r0 = uextra(r5, p:7, l:1)
    b[r6 + 11] = r0
    r1 = r4 + 20
    r0 = r6 + 12
    r2 = 6
    r9 = 6
    call rom_memcpy
    r0 = 1
    r5 = r6 + 60
    b[r5 + 1] = r0
    r1 = r4 + 32
    r7 = r6 + 20
    r2 = 22
    r0 = r7
    call rom_memcpy
    r0 = r7
    call fn_01e41108
    r0 = [r6 + 0]
    r1 = 6
    r2 = r7
    call fn_01e3daea
    r0 = r6 + 228
    [r0 + 0] = r0
    [r0 + 4] = r0
    r1 = r0 + 8
    [r0 + 8] = r1
    [r0 + 12] = r1
    r1 = r5 + 120
    [r5 + 120] = r1
    [r5 + 124] = r1
    r1 = r0 + 16
    [r0 + 16] = r1
    [r0 + 20] = r1
    b[r5 + 0] = r9
    r0 = [r6 + 0]
    r0 = [r0 + 0]
    r2 = emb_01e3f980
    r1 = r6
    call fn_01e3e2ea
    r1 = fn_01e40c14
    r2 = 6
    r0 = r6
    call fn_01e3ff80
    r0 = r4
    call fn_01e4184a
    r0 = b[r8 + 0] (u)
    if (r0 == 0) goto .L_01e419ae
    r0 = r6
    call fn_01e3fa68
    r6 = g_ram_160c
    r0 = [r6 + 0]
    r5 = [r0 + 4]
    call fn_01e3e1b8
    [r5 + 0] = r0
    if (r0 == 0) goto .L_01e419bc
    r0 = [r0 + 0]
    r2 = emb_01e3f9e8
    r1 = r5
    call fn_01e3e2ea
    r0 = r5
    call fn_01e408e4
    if (r0 != 0) goto .L_01e419bc
    r0 = [r6 + 0]
    r1 = 1
    b[r0 + 0] = r1
    goto .L_01e419bc
.L_01e419ae:
    r0 = [r10 + 0]
    r1 = 14
    r3 = 0
    r2 = r4
    call fn_01e3daea
.L_01e419bc:
    r0 = h[r4 + 8] (u)
    r0 = r0 & 48
    if (r0 != 16) goto .L_01e419ca
    r0 = b[r4 + 10] (u)
    if (r0 == 0) goto .L_01e419cc
.L_01e419ca:
    call fn_01e418ac
.L_01e419cc:
    {pc, r10-r4} = [sp++]
#endif /* REPLACE_fn_01e418b6 */
#ifndef REPLACE_fn_01e419ce

/* sub_01e419ce (jieli_sdk_btctrler, jieli_sdk) @ 0x01e419ce */
.globl fn_01e419ce
.type fn_01e419ce, @function
fn_01e419ce:
    [--sp] = rets
    r2 = h[r1 + 8] (u)
    r2 = r2 << 26
    r2 = r2 & 3221225472
    r2 = r2 + 3221225472
    r2 = r2 >>> 30
    ifs (r2 < 0) goto .L_01e419e6
    call fn_01e410c4
.L_01e419e6:
    pc = [sp++]
#endif /* REPLACE_fn_01e419ce */
#ifndef REPLACE_fn_01e419e8

/* tk5_algo_call_3fd92 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e419e8 */
.globl fn_01e419e8
.type fn_01e419e8, @function
fn_01e419e8:
.globl tk5_algo_call_3fd92
.set tk5_algo_call_3fd92, fn_01e419e8
    [--sp] = {rets, r8-r4}
    sp += -12
    r4 = g_ram_1608
    r4 = h[r4 + 0] (u)
    r7 = r3
    r6 = r2
    r5 = r1
    r8 = r0
    r0 = r4
    call fn_01e3fd54
    if (r0 == 0) goto .L_01e41a1c
    [sp+8] = r7
    [sp+4] = r6
    r2 = ro_01e37909
    r1 = 70
    [sp] = r5
    r3 = r8
    call fn_01e3fd92
    r0 = 0
    goto .L_01e41a1e
.L_01e41a1c:
    r0 = -1
.L_01e41a1e:
    sp += 12
    {pc, r8-r4} = [sp++]
#endif /* REPLACE_fn_01e419e8 */
#ifndef REPLACE_fn_01e41a22

/* sub_01e41a22 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e41a22 */
.globl fn_01e41a22
.type fn_01e41a22, @function
fn_01e41a22:
    [--sp] = rets
    r0 = g_ram_1608
    r0 = h[r0 + 0] (u)
    call fn_01e3fd54
    if (r0 == 0) goto .L_01e41a3c
    r1 = 0
    [r0 + 328] = r1
    [r0 + 332] = r1
.L_01e41a3c:
    pc = [sp++]
#endif /* REPLACE_fn_01e41a22 */
#ifndef REPLACE_fn_01e41a3e

/* sub_01e41a3e (jieli_sdk_btctrler, jieli_sdk) @ 0x01e41a3e */
.globl fn_01e41a3e
.type fn_01e41a3e, @function
fn_01e41a3e:
    [--sp] = {rets, r4}
    r1 = g_ram_1608
    r1 = h[r1 + 0] (u)
    r4 = r0
    r0 = r1
    call fn_01e3fd54
    if (r0 == 0) goto .L_01e41a60
    r1 = fn_01e44246
    [r0 + 328] = r1
    [r0 + 332] = r4
.L_01e41a60:
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e41a3e */
/* embedded_rodata: rodata_btctrler_cfg_tbl (0x01e41a62..0x01e41a7c) */
    .byte 0x18, 0x00, 0x08, 0x00, 0x00
.globl emb_01e41a67
emb_01e41a67:
    .byte 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x00, 0x20, 0x00, 0x00, 0x00, 0x80, 0x01
    .byte 0x01, 0x00, 0x01, 0x00, 0x00
#ifndef REPLACE_fn_01e41a7c

/* sub_01e41a7c (jieli_sdk_btctrler, jieli_sdk) @ 0x01e41a7c */
.globl fn_01e41a7c
.type fn_01e41a7c, @function
fn_01e41a7c:
    r1 = r0
    r0 = g_ram_1624
    r2 = 6
    goto rom_memcpy
#endif /* REPLACE_fn_01e41a7c */
#ifndef REPLACE_fn_01e41a8a

/* sub_01e41a8a (jieli_sdk_btctrler, jieli_sdk) @ 0x01e41a8a */
.globl fn_01e41a8a
.type fn_01e41a8a, @function
fn_01e41a8a:
    r1 = g_ram_1624
    r2 = 6
    goto rom_memcpy
#endif /* REPLACE_fn_01e41a8a */
#ifndef REPLACE_fn_01e41a96

/* sub_01e41a96 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e41a96 */
.globl fn_01e41a96
.type fn_01e41a96, @function
fn_01e41a96:
    goto fn_01e3fba4
#endif /* REPLACE_fn_01e41a96 */
#ifndef REPLACE_fn_01e41a9a

/* sub_01e41a9a (jieli_sdk_btctrler, jieli_sdk) @ 0x01e41a9a */
.globl fn_01e41a9a
.type fn_01e41a9a, @function
fn_01e41a9a:
    r0 = g_ram_161c
    r1 = 1035991047
    [r0 + 4] = r1
    r1 = 4294705151
    [r0 + 0] = r1
    rts
#endif /* REPLACE_fn_01e41a9a */
#ifndef REPLACE_fn_01e41ab2

/* sub_01e41ab2 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e41ab2 */
.globl fn_01e41ab2
.type fn_01e41ab2, @function
fn_01e41ab2:
    r0 = g_ram_161c
    r0 = h[r0 + 66] (u)
    rts
#endif /* REPLACE_fn_01e41ab2 */
#ifndef REPLACE_fn_01e41abe

/* sub_01e41abe (jieli_sdk_btctrler, jieli_sdk) @ 0x01e41abe */
.globl fn_01e41abe
.type fn_01e41abe, @function
fn_01e41abe:
    r0 = g_ram_161c
    r0 = b[r0 + 64] (u)
    rts
#endif /* REPLACE_fn_01e41abe */
#ifndef REPLACE_fn_01e41aca

/* sub_01e41aca (jieli_sdk_btctrler, jieli_sdk) @ 0x01e41aca */
.globl fn_01e41aca
.type fn_01e41aca, @function
fn_01e41aca:
    [--sp] = {rets, r5, r4}
    r2 = g_ram_16c8
    r2 = b[r2 + 0] (u)
    r4 = r0
    r5 = r2 & 3
    r3 = g_ram_1624
    if ((r2 & 3) == 0) goto .L_01e41ae8
    r3 += 6
.L_01e41ae8:
    r2 = 6
    r0 = r1
    r1 = r3
    call rom_memcpy
    b[r4 + 0] = r5
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e41aca */
#ifndef REPLACE_fn_01e41af6

/* sub_01e41af6 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e41af6 */
.globl fn_01e41af6
.type fn_01e41af6, @function
fn_01e41af6:
    [--sp] = {rets, r6-r4}
    sp += -24
    r4 = r1
    r5 = r0
    r0 = [sp+48]
    r1 = [sp+44]
    r6 = [sp+40]
    [sp+20] = r0
    [sp+16] = r1
    [sp+12] = r6
    [sp+8] = r3
    [sp+4] = r2
    r0 = 4194310
    r1 = 8
    r2 = 8211
    [sp] = r4
    r3 = r5
    call fn_01e3cb0a
    sp += 24
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e41af6 */
#ifndef REPLACE_fn_01e41b26

/* sub_01e41b26 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e41b26 */
.globl fn_01e41b26
.type fn_01e41b26, @function
fn_01e41b26:
    r0 += -16
    goto fn_01e03574
#endif /* REPLACE_fn_01e41b26 */
#ifndef REPLACE_fn_01e41b2c

/* sub_01e41b2c (jieli_sdk_btctrler, jieli_sdk) @ 0x01e41b2c */
.globl fn_01e41b2c
.type fn_01e41b2c, @function
fn_01e41b2c:
    r3 = r0
    r0 = 4194310
    r1 = 2
    r2 = 8202
    goto fn_01e3cb0a
#endif /* REPLACE_fn_01e41b2c */
#ifndef REPLACE_fn_01e41b3e

/* sub_01e41b3e (jieli_sdk_btctrler, jieli_sdk) @ 0x01e41b3e */
.globl fn_01e41b3e
.type fn_01e41b3e, @function
fn_01e41b3e:
    [--sp] = {rets, r12-r4}
    sp += -12
    r6 = [sp+52]
    r5 = r2
    r11 = r0
    r0 = b[r6 + 5] (u)
    r9 = [sp+56]
    r7 = g_ram_16c8
    r12 = b[r7 + 0] (u)
    r8 = b[r6 + 0] (u)
    r10 = b[r6 + 2] (u)
    r2 = b[r6 + 1] (u)
    r4 = b[r6 + 4] (u)
    r6 = b[r6 + 3] (u)
    r0 <= insert(r9, p:8, l:8)
    r7 = uextra(r12, p:2, l:2)
    r0 <= insert(r7, p:16, l:2)
    [sp+8] = r0
    r6 <= insert(r4, p:8, l:8)
    r2 <= insert(r10, p:8, l:8)
    r2 <= insert(r6, p:16, l:16)
    [sp+4] = r2
    r5 <= insert(r3, p:16, l:8)
    r5 <= insert(r8, p:24, l:8)
    r0 = r12 & 3
    r5 <= insert(r0, p:8, l:2)
    r11 <= insert(r1, p:16, l:16)
    r0 = 4194310
    r1 = 6
    r2 = 8198
    [sp] = r5
    r3 = r11
    call fn_01e3cb0a
    sp += 12
    {pc, r12-r4} = [sp++]
#endif /* REPLACE_fn_01e41b3e */
#ifndef REPLACE_fn_01e41bae

/* sub_01e41bae (jieli_sdk_btctrler, jieli_sdk) @ 0x01e41bae */
.globl fn_01e41bae
.type fn_01e41bae, @function
fn_01e41bae:
    [--sp] = {rets, r7-r4}
    sp += -60
    r4 = r1
    r5 = r0
    r6 = sp + 28
    r1 = 0
    r2 = 32
    r0 = r6
    call rom_memset
    b[sp+28] = r5
    r0 = r6 | 1
    r1 = r4
    r2 = r5
    call rom_memcpy
    r3 = [sp+28]
    r4 = [sp+32]
    r0 = [sp+36]
    r1 = [sp+40]
    r2 = [sp+44]
    r5 = [sp+48]
    r6 = [sp+52]
    r7 = [sp+56]
    [sp+24] = r7
    [sp+20] = r6
    [sp+16] = r5
    [sp+12] = r2
    [sp+8] = r1
    [sp+4] = r0
    r0 = 4194310
    r1 = 10
    r2 = 8200
    [sp] = r4
    call fn_01e3cb0a
    sp += 60
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e41bae */
#ifndef REPLACE_fn_01e41c04

/* sub_01e41c04 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e41c04 */
.globl fn_01e41c04
.type fn_01e41c04, @function
fn_01e41c04:
    [--sp] = {rets, r15-r4}
    sp += -128
    r2 = r0
    [sp+92] = r2
    r0 = sp + 96
    call rom_memcpy
    r0 = b[sp+126] (u)
    [sp+52] = r0
    r11 = b[sp+125] (u)
    r0 = b[sp+124] (u)
    [sp+48] = r0
    r3 = b[sp+123] (u)
    r0 = b[sp+98] (u)
    [sp+88] = r0
    r0 = h[sp+96] (u)
    [sp+84] = r0
    r0 = b[sp+100] (u)
    [sp+80] = r0
    r13 = b[sp+99] (u)
    r0 = b[sp+102] (u)
    [sp+76] = r0
    r0 = b[sp+101] (u)
    [sp+72] = r0
    r0 = b[sp+104] (u)
    [sp+68] = r0
    r8 = b[sp+103] (u)
    r0 = b[sp+106] (u)
    [sp+64] = r0
    r0 = b[sp+105] (u)
    [sp+44] = r0
    r0 = b[sp+108] (u)
    [sp+60] = r0
    r6 = b[sp+107] (u)
    r0 = b[sp+110] (u)
    [sp+56] = r0
    r12 = b[sp+109] (u)
    r0 = b[sp+112] (u)
    [sp+40] = r0
    r4 = b[sp+111] (u)
    r0 = b[sp+114] (u)
    [sp+36] = r0
    r9 = b[sp+113] (u)
    r0 = b[sp+116] (u)
    [sp+32] = r0
    r1 = b[sp+115] (u)
    r0 = b[sp+118] (u)
    [sp+28] = r0
    r5 = b[sp+117] (u)
    r14 = b[sp+120] (u)
    r0 = b[sp+119] (u)
    r10 = b[sp+122] (u)
    r2 = b[sp+121] (u)
    r15 = [sp+52]
    r11 <= insert(r15, p:8, l:8)
    r7 = [sp+48]
    r3 <= insert(r7, p:8, l:8)
    r3 <= insert(r11, p:16, l:16)
    [sp+24] = r3
    r2 <= insert(r10, p:8, l:8)
    r0 <= insert(r14, p:8, l:8)
    r0 <= insert(r2, p:16, l:16)
    [sp+20] = r0
    r0 = [sp+28]
    r5 <= insert(r0, p:8, l:8)
    r0 = [sp+32]
    r1 <= insert(r0, p:8, l:8)
    r1 <= insert(r5, p:16, l:16)
    [sp+16] = r1
    r0 = [sp+36]
    r9 <= insert(r0, p:8, l:8)
    r0 = [sp+40]
    r4 <= insert(r0, p:8, l:8)
    r4 <= insert(r9, p:16, l:16)
    [sp+12] = r4
    r0 = [sp+56]
    r12 <= insert(r0, p:8, l:8)
    r0 = [sp+60]
    r6 <= insert(r0, p:8, l:8)
    r6 <= insert(r12, p:16, l:16)
    [sp+8] = r6
    r0 = [sp+64]
    r1 = [sp+44]
    r1 <= insert(r0, p:8, l:8)
    r0 = [sp+68]
    r8 <= insert(r0, p:8, l:8)
    r8 <= insert(r1, p:16, l:16)
    [sp+4] = r8
    r1 = [sp+72]
    r0 = [sp+76]
    r1 <= insert(r0, p:8, l:8)
    r0 = [sp+80]
    r13 <= insert(r0, p:8, l:8)
    r13 <= insert(r1, p:16, l:16)
    r0 = [sp+84]
    r1 = [sp+88]
    r0 <= insert(r1, p:16, l:16)
    r3 = [sp+92]
    r3 <= insert(r0, p:8, l:24)
    r0 = 4194310
    r1 = 10
    r2 = 8201
    [sp] = r13
    call fn_01e3cb0a
    sp += 128
    {pc, r15-r4} = [sp++]
#endif /* REPLACE_fn_01e41c04 */
#ifndef REPLACE_fn_01e41d50

/* sub_01e41d50 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e41d50 */
.globl fn_01e41d50
.type fn_01e41d50, @function
fn_01e41d50:
    [--sp] = {rets, r4}
    sp += -4
    r3 = r1
    r4 = r0
    r0 = 4194310
    r1 = 3
    r2 = 8204
    [sp] = r3
    r3 = r4
    call fn_01e3cb0a
    sp += 4
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e41d50 */
#ifndef REPLACE_fn_01e41d70

/* sub_01e41d70 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e41d70 */
.globl fn_01e41d70
.type fn_01e41d70, @function
fn_01e41d70:
    [--sp] = {rets, r4}
    sp += -4
    r3 = r1
    r4 = r0
    r0 = 4194310
    r1 = 3
    r2 = 1030
    [sp] = r3
    r3 = r4
    call fn_01e3cb0a
    sp += 4
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e41d70 */
#ifndef REPLACE_fn_01e41d90

/* sub_01e41d90 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e41d90 */
.globl fn_01e41d90
.type fn_01e41d90, @function
fn_01e41d90:
    [--sp] = {rets, r12-r4}
    sp += -8
    r4 = r1
    r5 = r0
    r1 = emb_01e41a67
    r6 = sp + 0
    r2 = 7
    r0 = r6
    call rom_memcpy
    r9 = b[r5 + 5] (u)
    r8 = b[r5 + 4] (u)
    r10 = b[r5 + 1] (u)
    r7 = b[r5 + 0] (u)
    r11 = b[r5 + 3] (u)
    r5 = b[r5 + 2] (u)
    r0 = g_ram_16c8
    r12 = b[r0 + 0] (u)
    r2 = 7
    r0 = r6
    r1 = r4
    call rom_memcpy
    r4 = g_ram_4ea8
    r0 = 24
    h[r4 + 0] = r0
    r0 = 8
    h[r4 + 2] = r0
    r0 = r12 >> 6
    b[r4 + 4] = r0
    r0 = r4 + 5
    r2 = 7
    r1 = r6
    call rom_memcpy
    r0 = r12 & 3
    b[r4 + 12] = r0
    r5 <= insert(r11, p:8, l:8)
    r7 <= insert(r10, p:8, l:8)
    r7 <= insert(r5, p:16, l:16)
    r0 = r7 >> 16
    r8 <= insert(r9, p:8, l:24)
    r0 <= insert(r8, p:16, l:16)
    r1 = r0 >> 24
    b[r4 + 20] = r1
    r1 = r0 >> 16
    b[r4 + 19] = r1
    r1 = r0 >> 8
    b[r4 + 18] = r1
    b[r4 + 17] = r0
    r0 = 6
    r0 <= insert(r7, p:16, l:16)
    r1 = r0 >> 24
    b[r4 + 16] = r1
    r1 = r0 >> 16
    b[r4 + 15] = r1
    r1 = 0
    b[r4 + 14] = r1
    b[r4 + 13] = r0
    b[r4 + 24] = r1
    r0 = 1
    b[r4 + 23] = r0
    b[r4 + 22] = r1
    b[r4 + 21] = r0
    r0 = 4194310
    r1 = 2
    r2 = 8205
    r3 = r4
    call fn_01e3cb0a
    sp += 8
    {pc, r12-r4} = [sp++]
#endif /* REPLACE_fn_01e41d90 */
#ifndef REPLACE_fn_01e41e4c

/* sub_01e41e4c (jieli_sdk_btctrler, jieli_sdk) @ 0x01e41e4c */
.globl fn_01e41e4c
.type fn_01e41e4c, @function
fn_01e41e4c:
    [--sp] = {rets, r4}
    r1 = r0
    r4 = g_ram_4ea8
    r2 = 25
    r0 = r4
    call rom_memcpy
    r0 = 4194310
    r1 = 2
    r2 = 8205
    r3 = r4
    {rets, r4} = [sp++]
    goto fn_01e3cb0a
#endif /* REPLACE_fn_01e41e4c */
#ifndef REPLACE_fn_01e41e72

/* sub_01e41e72 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e41e72 */
.globl fn_01e41e72
.type fn_01e41e72, @function
fn_01e41e72:
    r0 = 4194310
    r1 = 1
    r2 = 8206
    goto fn_01e3cb0a
#endif /* REPLACE_fn_01e41e72 */
#ifndef REPLACE_fn_01e41e82

/* sub_01e41e82 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e41e82 */
.globl fn_01e41e82
.type fn_01e41e82, @function
fn_01e41e82:
    [--sp] = {rets, r4}
    sp += -4
    r4 = r1
    r3 = r0
    r0 = 4194310
    r2 = g_ram_f883
    r1 = 3
    [sp] = r4
    call fn_01e3cb0a
    sp += 4
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e41e82 */
#ifndef REPLACE_fn_01e41ea2

/* sub_01e41ea2 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e41ea2 */
.globl fn_01e41ea2
.type fn_01e41ea2, @function
fn_01e41ea2:
    [--sp] = {rets, r4}
    sp += -4
    r4 = r1
    r3 = r0
    r0 = 4194310
    r2 = g_ram_f884
    r1 = 3
    [sp] = r4
    call fn_01e3cb0a
    sp += 4
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e41ea2 */
#ifndef REPLACE_fn_01e41ec2

/* sub_01e41ec2 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e41ec2 */
.globl fn_01e41ec2
.type fn_01e41ec2, @function
fn_01e41ec2:
    [--sp] = {rets, r15-r4}
    sp += -100
    r2 = b[r0 + 1] (u)
    [sp+96] = r2
    r2 = b[r0 + 0] (u)
    [sp+28] = r2
    r2 = b[r0 + 3] (u)
    [sp+92] = r2
    r2 = b[r0 + 2] (u)
    [sp+88] = r2
    r2 = b[r0 + 5] (u)
    [sp+84] = r2
    r14 = b[r0 + 4] (u)
    r2 = b[r0 + 7] (u)
    [sp+80] = r2
    r2 = b[r0 + 6] (u)
    [sp+76] = r2
    r2 = b[r0 + 9] (u)
    [sp+72] = r2
    r9 = b[r0 + 8] (u)
    r2 = b[r0 + 11] (u)
    [sp+68] = r2
    r2 = b[r0 + 10] (u)
    [sp+64] = r2
    r2 = b[r0 + 13] (u)
    [sp+60] = r2
    r8 = b[r0 + 12] (u)
    r2 = b[r0 + 15] (u)
    [sp+56] = r2
    r12 = b[r0 + 14] (u)
    r0 = b[r1 + 15] (u)
    [sp+36] = r0
    r4 = b[r1 + 14] (u)
    r0 = b[r1 + 13] (u)
    [sp+32] = r0
    r2 = b[r1 + 12] (u)
    r0 = b[r1 + 1] (u)
    [sp+52] = r0
    r5 = b[r1 + 0] (u)
    r0 = b[r1 + 3] (u)
    [sp+48] = r0
    r10 = b[r1 + 2] (u)
    r0 = b[r1 + 5] (u)
    [sp+44] = r0
    r3 = b[r1 + 4] (u)
    r0 = b[r1 + 7] (u)
    [sp+40] = r0
    r6 = b[r1 + 6] (u)
    r13 = b[r1 + 9] (u)
    r0 = b[r1 + 8] (u)
    r11 = b[r1 + 11] (u)
    r1 = b[r1 + 10] (u)
    r15 = [sp+36]
    r4 <= insert(r15, p:8, l:8)
    r7 = [sp+32]
    r2 <= insert(r7, p:8, l:8)
    r2 <= insert(r4, p:16, l:16)
    [sp+24] = r2
    r1 <= insert(r11, p:8, l:8)
    r0 <= insert(r13, p:8, l:8)
    r0 <= insert(r1, p:16, l:16)
    [sp+20] = r0
    r0 = [sp+40]
    r6 <= insert(r0, p:8, l:8)
    r0 = [sp+44]
    r3 <= insert(r0, p:8, l:8)
    r3 <= insert(r6, p:16, l:16)
    [sp+16] = r3
    r0 = [sp+48]
    r10 <= insert(r0, p:8, l:8)
    r0 = [sp+52]
    r5 <= insert(r0, p:8, l:8)
    r5 <= insert(r10, p:16, l:16)
    [sp+12] = r5
    r0 = [sp+56]
    r12 <= insert(r0, p:8, l:8)
    r0 = [sp+60]
    r8 <= insert(r0, p:8, l:8)
    r8 <= insert(r12, p:16, l:16)
    [sp+8] = r8
    r1 = [sp+64]
    r0 = [sp+68]
    r1 <= insert(r0, p:8, l:8)
    r0 = [sp+72]
    r9 <= insert(r0, p:8, l:8)
    r9 <= insert(r1, p:16, l:16)
    [sp+4] = r9
    r1 = [sp+76]
    r0 = [sp+80]
    r1 <= insert(r0, p:8, l:8)
    r0 = [sp+84]
    r14 <= insert(r0, p:8, l:8)
    r14 <= insert(r1, p:16, l:16)
    r1 = [sp+88]
    r0 = [sp+92]
    r1 <= insert(r0, p:8, l:8)
    r0 = [sp+96]
    r2 = [sp+28]
    r2 <= insert(r0, p:8, l:8)
    r2 <= insert(r1, p:16, l:16)
    r3 = r2
    r0 = 4194310
    r1 = 9
    r2 = 8215
    [sp] = r14
    call fn_01e3cb0a
    sp += 100
    {pc, r15-r4} = [sp++]
#endif /* REPLACE_fn_01e41ec2 */
#ifndef REPLACE_fn_01e41fe8

/* sub_01e41fe8 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e41fe8 */
.globl fn_01e41fe8
.type fn_01e41fe8, @function
fn_01e41fe8:
    r0 = 4194310
    r1 = 1
    r2 = 8216
    goto fn_01e3cb0a
#endif /* REPLACE_fn_01e41fe8 */
#ifndef REPLACE_fn_01e41ff8

/* sub_01e41ff8 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e41ff8 */
.globl fn_01e41ff8
.type fn_01e41ff8, @function
fn_01e41ff8:
    r1 = r0
    r0 = g_ram_162a
    r2 = 6
    goto rom_memcpy
#endif /* REPLACE_fn_01e41ff8 */
#ifndef REPLACE_fn_01e42006

/* sub_01e42006 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e42006 */
.globl fn_01e42006
.type fn_01e42006, @function
fn_01e42006:
    r3 = r0
    r0 = 4194310
    r1 = 2
    r2 = 8219
    goto fn_01e3cb0a
#endif /* REPLACE_fn_01e42006 */
#ifndef REPLACE_fn_01e42018

/* sub_01e42018 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e42018 */
.globl fn_01e42018
.type fn_01e42018, @function
fn_01e42018:
    [--sp] = {rets, r4}
    r4 = g_ram_4ea8
    h[r4 + 0] = r0
    r0 = r1 >> 16
    h[r4 + 4] = r0
    h[r4 + 2] = r1
    r0 = r2 >> 16
    h[r4 + 8] = r0
    h[r4 + 6] = r2
    h[r4 + 10] = r3
    r1 = [sp+8]
    r0 = r4 + 12
    r2 = 16
    call rom_memcpy
    r0 = 4194310
    r1 = 2
    r2 = 8217
    r3 = r4
    {rets, r4} = [sp++]
    goto fn_01e3cb0a
#endif /* REPLACE_fn_01e42018 */
#ifndef REPLACE_fn_01e4204e

/* sub_01e4204e (jieli_sdk_btctrler, jieli_sdk) @ 0x01e4204e */
.globl fn_01e4204e
.type fn_01e4204e, @function
fn_01e4204e:
    [--sp] = {rets, r15-r4}
    sp += -20
    [sp+16] = r0
    r11 = b[r1 + 15] (u)
    r2 = b[r1 + 14] (u)
    r13 = b[r1 + 13] (u)
    r6 = b[r1 + 12] (u)
    r9 = b[r1 + 1] (u)
    r4 = b[r1 + 0] (u)
    r10 = b[r1 + 3] (u)
    r7 = b[r1 + 2] (u)
    r12 = b[r1 + 5] (u)
    r0 = b[r1 + 4] (u)
    r14 = b[r1 + 7] (u)
    r5 = b[r1 + 6] (u)
    r15 = b[r1 + 9] (u)
    r3 = b[r1 + 8] (u)
    r8 = b[r1 + 11] (u)
    r1 = b[r1 + 10] (u)
    r2 <= insert(r11, p:8, l:8)
    r6 <= insert(r13, p:8, l:8)
    r6 <= insert(r2, p:16, l:16)
    [sp+12] = r6
    r1 <= insert(r8, p:8, l:8)
    r3 <= insert(r15, p:8, l:8)
    r3 <= insert(r1, p:16, l:16)
    [sp+8] = r3
    r5 <= insert(r14, p:8, l:8)
    r0 <= insert(r12, p:8, l:8)
    r0 <= insert(r5, p:16, l:16)
    [sp+4] = r0
    r7 <= insert(r10, p:8, l:8)
    r4 <= insert(r9, p:8, l:8)
    r4 <= insert(r7, p:16, l:16)
    r0 = 4194310
    r1 = 6
    r2 = 8218
    [sp] = r4
    r3 = [sp+16]
    call fn_01e3cb0a
    sp += 20
    {pc, r15-r4} = [sp++]
#endif /* REPLACE_fn_01e4204e */
#ifndef REPLACE_fn_01e420d2

/* sub_01e420d2 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e420d2 */
.globl fn_01e420d2
.type fn_01e420d2, @function
fn_01e420d2:
    r1 = r0
    r0 = g_ram_162a
    r2 = 6
    goto rom_memcpy
#endif /* REPLACE_fn_01e420d2 */
#ifndef REPLACE_fn_01e420e0

/* sub_01e420e0 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e420e0 */
.globl fn_01e420e0
.type fn_01e420e0, @function
fn_01e420e0:
    [--sp] = {rets, r7-r4}
    sp += -192
    r6 = r0
    r4 = h[r6 + 0] (u)
    r5 = ro_01e37919
    if (r4 != 1030) goto .L_01e42116
    r0 = [r6 + 4]
    h[sp+188] = r0
    r0 = [r6 + 8]
    b[sp+190] = r0
    r1 = sp + 188
    r0 = r4
    call fn_01e40536
    r2 = r0
    r1 = 1030
    r0 = 15
    r3 = 1
    [sp] = r1
    goto .L_01e422b0
.L_01e42116:
    r0 = r4 & 4294902783
    ifs (r0 > 36) goto .L_01e4215e
    r0 += -6
    if (r0 > 21) goto .L_01e422b6
    r1 = r0 << 1
    r7 = ro_01e3791a
    tbh [r1]
.Ljtbl_01e4212e:
    .short (.L_01e4218e - .Ljtbl_01e4212e) / 2
    .short (.L_01e422b6 - .Ljtbl_01e4212e) / 2
    .short (.L_01e421a2 - .Ljtbl_01e4212e) / 2
    .short (.L_01e421b6 - .Ljtbl_01e4212e) / 2
    .short (.L_01e421ca - .Ljtbl_01e4212e) / 2
    .short (.L_01e422b6 - .Ljtbl_01e4212e) / 2
    .short (.L_01e422b6 - .Ljtbl_01e4212e) / 2
    .short (.L_01e422b6 - .Ljtbl_01e4212e) / 2
    .short (.L_01e422b6 - .Ljtbl_01e4212e) / 2
    .short (.L_01e422b6 - .Ljtbl_01e4212e) / 2
    .short (.L_01e422b6 - .Ljtbl_01e4212e) / 2
    .short (.L_01e422b6 - .Ljtbl_01e4212e) / 2
    .short (.L_01e422b6 - .Ljtbl_01e4212e) / 2
    .short (.L_01e421d4 - .Ljtbl_01e4212e) / 2
    .short (.L_01e4215a - .Ljtbl_01e4212e) / 2
    .short (.L_01e422b6 - .Ljtbl_01e4212e) / 2
    .short (.L_01e422b6 - .Ljtbl_01e4212e) / 2
    .short (.L_01e42202 - .Ljtbl_01e4212e) / 2
    .short (.L_01e4223a - .Ljtbl_01e4212e) / 2
    .short (.L_01e4215a - .Ljtbl_01e4212e) / 2
    .short (.L_01e42256 - .Ljtbl_01e4212e) / 2
    .short (.L_01e4226c - .Ljtbl_01e4212e) / 2
.L_01e4215a:
    r1 = [r6 + 4]
    goto .L_01e422a2
.L_01e4215e:
    ifs (r0 > 130) goto .L_01e42172
    if (r0 == 37) goto .L_01e4216c
    if (r0 != 38) goto .L_01e422b6
.L_01e4216c:
    r0 = 15
    r2 = 0
    goto .L_01e422ac
.L_01e42172:
    if (r0 == 131) goto .L_01e42294
    if (r0 != 132) goto .L_01e422b6
    r0 = [r6 + 4]
    h[sp+4] = r0
    r0 = [r6 + 8]
    h[sp+6] = r0
    r1 = sp + 4
    goto .L_01e422a2
.L_01e4218e:
    r1 = r6 + 4
    r4 = sp + 173
    r2 = 15
    r0 = r4
    call rom_memcpy
    r0 = r4
    call fn_01e40794
    goto .L_01e422b6
.L_01e421a2:
    r1 = r6 + 4
    r4 = sp + 141
    r2 = 32
    r0 = r4
    call rom_memcpy
    r0 = r4
    call fn_01e407ba
    goto .L_01e422b6
.L_01e421b6:
    r1 = r6 + 4
    r4 = sp + 109
    r2 = 32
    r0 = r4
    call rom_memcpy
    r0 = r4
    call fn_01e407fe
    goto .L_01e422b6
.L_01e421ca:
    r0 = [r6 + 4]
    if (r0 == 0) goto fn_01e422ba
    call fn_01e40a28
    goto .L_01e422b6
.L_01e421d4:
    r0 = [r6 + 4]
    h[sp+12] = r0
    r0 = [r6 + 8]
    h[sp+14] = r0
    r0 = [r6 + 12]
    h[sp+16] = r0
    r0 = [r6 + 16]
    h[sp+18] = r0
    r0 = [r6 + 20]
    h[sp+20] = r0
    r0 = [r6 + 24]
    h[sp+22] = r0
    r0 = [r6 + 28]
    h[sp+24] = r0
    r1 = sp + 12
    goto .L_01e422a2
.L_01e42202:
    r1 = r6 + 4
    r4 = sp + 93
    r2 = 16
    r0 = r4
    call rom_memcpy
    r1 = r6 + 20
    r5 = sp + 77
    r2 = 16
    r0 = r5
    call rom_memcpy
    r6 = sp + 61
    r0 = r4
    r1 = r5
    r2 = r6
    call fn_01e145ac
    r1 = ro_01e3791d
    r0 = 8215
    r2 = 0
    r3 = r6
    call fn_01e3cc14
    goto .L_01e422b6
.L_01e4223a:
    r5 = sp + 53
    r1 = 8
    r0 = r5
    call fn_01e1584c
    r1 = ro_01e37922
    r2 = 0
    r0 = r4
    r3 = r5
    call fn_01e3cc14
    goto .L_01e422b6
.L_01e42256:
    r0 = [r6 + 4]
    h[sp+32] = r0
    r5 = sp + 32
    r0 = r5 | 2
    r1 = r6 + 8
    r2 = 16
    call rom_memcpy
    goto .L_01e42274
.L_01e4226c:
    r0 = [r6 + 4]
    h[sp+28] = r0
    r5 = sp + 28
.L_01e42274:
    r0 = r4
    r1 = r5
    call fn_01e40536
    r2 = r0
    r1 = 0
    r0 = r5
    call fn_01e157ac
    r3 = r0 & 4294905855
    r0 = r4
    r1 = r7
    call fn_01e3cc14
    goto .L_01e422b6
.L_01e42294:
    r0 = [r6 + 4]
    h[sp+8] = r0
    r0 = [r6 + 8]
    b[sp+10] = r0
    r1 = sp + 8
.L_01e422a2:
    r0 = r4
    call fn_01e40536
    r2 = r0
    r0 = 15
.L_01e422ac:
    r3 = 1
    [sp] = r4
.L_01e422b0:
    r1 = r5
    call fn_01e3cbc6
.globl L_code_01e422b6
L_code_01e422b6:
.L_01e422b6:
    sp += 192
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e420e0 */
#ifndef REPLACE_fn_01e422ba

/* sub_01e422ba (jieli_sdk_btctrler, jieli_sdk) @ 0x01e422ba */
.globl fn_01e422ba
.type fn_01e422ba, @function
fn_01e422ba:
    call fn_01e3fa00
    goto L_code_01e422b6
#endif /* REPLACE_fn_01e422ba */
#ifndef REPLACE_fn_01e422c0

/* sub_01e422c0 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e422c0 */
.globl fn_01e422c0
.type fn_01e422c0, @function
fn_01e422c0:
    [--sp] = {rets, r4}
    r2 = r0
    r1 = 0
    call fn_01e157ac
    r3 = r0
    r1 = 2
    r0 = r2
    call fn_01e157ac
    r4 = r0
    r0 = r3 & 4294905855
    r1 = r2
    r2 = r4
    {rets, r4} = [sp++]
    goto fn_01e40a70
#endif /* REPLACE_fn_01e422c0 */
/* embedded_rodata: rodata_crypto_sbox_tbl (0x01e422e4..0x01e425f4) */
.globl emb_01e422e4
emb_01e422e4:
    .byte 0x01, 0x2d, 0xe2, 0x93, 0xbe, 0x45, 0x15, 0xae, 0x78, 0x03, 0x87, 0xa4, 0xb8, 0x38, 0xcf, 0x3f
    .byte 0x08, 0x67, 0x09, 0x94, 0xeb, 0x26, 0xa8, 0x6b, 0xbd, 0x18, 0x34, 0x1b, 0xbb, 0xbf, 0x72, 0xf7
    .byte 0x40, 0x35, 0x48, 0x9c, 0x51, 0x2f, 0x3b, 0x55, 0xe3, 0xc0, 0x9f, 0xd8, 0xd3, 0xf3, 0x8d, 0xb1
    .byte 0xff, 0xa7, 0x3e, 0xdc, 0x86, 0x77, 0xd7, 0xa6, 0x11, 0xfb, 0xf4, 0xba, 0x92, 0x91, 0x64, 0x83
    .byte 0xf1, 0x33, 0xef, 0xda, 0x2c, 0xb5, 0xb2, 0x2b, 0x88, 0xd1, 0x99, 0xcb, 0x8c, 0x84, 0x1d, 0x14
    .byte 0x81, 0x97, 0x71, 0xca, 0x5f, 0xa3, 0x8b, 0x57, 0x3c, 0x82, 0xc4, 0x52, 0x5c, 0x1c, 0xe8, 0xa0
    .byte 0x04, 0xb4, 0x85, 0x4a, 0xf6, 0x13, 0x54, 0xb6, 0xdf, 0x0c, 0x1a, 0x8e, 0xde, 0xe0, 0x39, 0xfc
    .byte 0x20, 0x9b, 0x24, 0x4e, 0xa9, 0x98, 0x9e, 0xab, 0xf2, 0x60, 0xd0, 0x6c, 0xea, 0xfa, 0xc7, 0xd9
    .byte 0x00, 0xd4, 0x1f, 0x6e, 0x43, 0xbc, 0xec, 0x53, 0x89, 0xfe, 0x7a, 0x5d, 0x49, 0xc9, 0x32, 0xc2
    .byte 0xf9, 0x9a, 0xf8, 0x6d, 0x16, 0xdb, 0x59, 0x96, 0x44, 0xe9, 0xcd, 0xe6, 0x46, 0x42, 0x8f, 0x0a
    .byte 0xc1, 0xcc, 0xb9, 0x65, 0xb0, 0xd2, 0xc6, 0xac, 0x1e, 0x41, 0x62, 0x29, 0x2e, 0x0e, 0x74, 0x50
    .byte 0x02, 0x5a, 0xc3, 0x25, 0x7b, 0x8a, 0x2a, 0x5b, 0xf0, 0x06, 0x0d, 0x47, 0x6f, 0x70, 0x9d, 0x7e
    .byte 0x10, 0xce, 0x12, 0x27, 0xd5, 0x4c, 0x4f, 0xd6, 0x79, 0x30, 0x68, 0x36, 0x75, 0x7d, 0xe4, 0xed
    .byte 0x80, 0x6a, 0x90, 0x37, 0xa2, 0x5e, 0x76, 0xaa, 0xc5, 0x7f, 0x3d, 0xaf, 0xa5, 0xe5, 0x19, 0x61
    .byte 0xfd, 0x4d, 0x7c, 0xb7, 0x0b, 0xee, 0xad, 0x4b, 0x22, 0xf5, 0xe7, 0x73, 0x23, 0x21, 0xc8, 0x05
    .byte 0xe1, 0x66, 0xdd, 0xb3, 0x58, 0x69, 0x63, 0x56, 0x0f, 0xa1, 0x31, 0x95, 0x17, 0x07, 0x3a, 0x28
.globl emb_01e423e4
emb_01e423e4:
    .byte 0x80, 0x00, 0xb0, 0x09, 0x60, 0xef, 0xb9, 0xfd, 0x10, 0x12, 0x9f, 0xe4, 0x69, 0xba, 0xad, 0xf8
    .byte 0xc0, 0x38, 0xc2, 0x65, 0x4f, 0x06, 0x94, 0xfc, 0x19, 0xde, 0x6a, 0x1b, 0x5d, 0x4e, 0xa8, 0x82
    .byte 0x70, 0xed, 0xe8, 0xec, 0x72, 0xb3, 0x15, 0xc3, 0xff, 0xab, 0xb6, 0x47, 0x44, 0x01, 0xac, 0x25
    .byte 0xc9, 0xfa, 0x8e, 0x41, 0x1a, 0x21, 0xcb, 0xd3, 0x0d, 0x6e, 0xfe, 0x26, 0x58, 0xda, 0x32, 0x0f
    .byte 0x20, 0xa9, 0x9d, 0x84, 0x98, 0x05, 0x9c, 0xbb, 0x22, 0x8c, 0x63, 0xe7, 0xc5, 0xe1, 0x73, 0xc6
    .byte 0xaf, 0x24, 0x5b, 0x87, 0x66, 0x27, 0xf7, 0x57, 0xf4, 0x96, 0xb1, 0xb7, 0x5c, 0x8b, 0xd5, 0x54
    .byte 0x79, 0xdf, 0xaa, 0xf6, 0x3e, 0xa3, 0xf1, 0x11, 0xca, 0xf5, 0xd1, 0x17, 0x7b, 0x93, 0x83, 0xbc
    .byte 0xbd, 0x52, 0x1e, 0xeb, 0xae, 0xcc, 0xd6, 0x35, 0x08, 0xc8, 0x8a, 0xb4, 0xe2, 0xcd, 0xbf, 0xd9
    .byte 0xd0, 0x50, 0x59, 0x3f, 0x4d, 0x62, 0x34, 0x0a, 0x48, 0x88, 0xb5, 0x56, 0x4c, 0x2e, 0x6b, 0x9e
    .byte 0xd2, 0x3d, 0x3c, 0x03, 0x13, 0xfb, 0x97, 0x51, 0x75, 0x4a, 0x91, 0x71, 0x23, 0xbe, 0x76, 0x2a
    .byte 0x5f, 0xf9, 0xd4, 0x55, 0x0b, 0xdc, 0x37, 0x31, 0x16, 0x74, 0xd7, 0x77, 0xa7, 0xe6, 0x07, 0xdb
    .byte 0xa4, 0x2f, 0x46, 0xf3, 0x61, 0x45, 0x67, 0xe3, 0x0c, 0xa2, 0x3b, 0x1c, 0x85, 0x18, 0x04, 0x1d
    .byte 0x29, 0xa0, 0x8f, 0xb2, 0x5a, 0xd8, 0xa6, 0x7e, 0xee, 0x8d, 0x53, 0x4b, 0xa1, 0x9a, 0xc1, 0x0e
    .byte 0x7a, 0x49, 0xa5, 0x2c, 0x81, 0xc4, 0xc7, 0x36, 0x2b, 0x7f, 0x43, 0x95, 0x33, 0xf2, 0x6c, 0x68
    .byte 0x6d, 0xf0, 0x02, 0x28, 0xce, 0xdd, 0x9b, 0xea, 0x5e, 0x99, 0x7c, 0x14, 0x86, 0xcf, 0xe5, 0x42
    .byte 0xb8, 0x40, 0x78, 0x2d, 0x3a, 0xe9, 0x64, 0x1f, 0x92, 0x90, 0x7d, 0x39, 0x6f, 0xe0, 0x89, 0x30
    .byte 0x77, 0xf1, 0x56, 0x24, 0x7e, 0x47, 0x1b, 0x86, 0xbd, 0x70, 0x8e, 0x1e, 0x3b, 0x73, 0x16, 0x03
    .byte 0x64, 0xac, 0x28, 0x5a, 0xc9, 0xb3, 0x37, 0xc5, 0x0a, 0x10, 0xb7, 0xa3, 0xba, 0xb1, 0x97
.globl emb_01e42503
emb_01e42503:
    .byte 0x46, 0x3d, 0x05, 0xdc, 0x66, 0x6e, 0xf6, 0x9a, 0xf8, 0x0d, 0x58, 0x95, 0x67, 0xc6, 0xaa, 0xab
    .byte 0xec, 0xa0, 0x68, 0x9b, 0x96, 0xd4, 0xeb, 0xbf, 0x43, 0x49, 0x36, 0xe9, 0x6a, 0x89, 0xd8, 0xc3
    .byte 0x8a, 0x94, 0x63, 0x99, 0xbc, 0x7b, 0xbe, 0xc1, 0x22, 0xbb, 0x5c, 0x71, 0xd5, 0x1f, 0x92, 0x57
    .byte 0x5d, 0x8f, 0x44, 0x41, 0x1d, 0x51, 0xe6, 0x40, 0x17, 0xfb, 0xfd, 0x19, 0x32, 0x34, 0xb8, 0x61
    .byte 0x2a, 0xca, 0x23, 0x6f, 0xda, 0x39, 0xf7, 0xa2, 0x01, 0x7f, 0xd6, 0x31, 0xe7, 0xde, 0x80, 0x04
    .byte 0xdd, 0x2c, 0x59, 0x82, 0xaf, 0xa8, 0xe0, 0x0f, 0xcd, 0xa1, 0x12, 0x3e, 0x30, 0xd1, 0x1c, 0xd0
    .byte 0x3a, 0x33, 0x72, 0x2e, 0x4f, 0x90, 0x02, 0x13, 0x06, 0x75, 0xce, 0x87, 0xc2, 0xef, 0xb2, 0xad
    .byte 0x7d, 0x38, 0x15, 0xe1, 0x52, 0x9f, 0x7a, 0x6c, 0x2f, 0x27, 0xc4, 0xe2, 0x81, 0xa9, 0xcf, 0x8d
    .byte 0xc0, 0xd7, 0xdf, 0xff, 0x60, 0x76, 0x14, 0x8c, 0x5e, 0x55, 0x09, 0xe4, 0x08, 0xc7, 0x42, 0x20
    .byte 0xfc, 0xd2, 0x50, 0x91, 0xd9, 0x4c, 0x62, 0x9e, 0xe8, 0xb9, 0xa6, 0xf9, 0x1a, 0x00, 0x21, 0x0b
    .byte 0xfa, 0x35, 0x9c, 0x4e, 0x4b, 0x69, 0x48, 0xcb, 0x0e, 0xc8, 0xa4, 0x5b, 0xea, 0x84, 0x07, 0xb4
    .byte 0x18, 0xf4, 0xae, 0x6b, 0xdb, 0xa7, 0xcc, 0x3f, 0x8b, 0x4a, 0x0c, 0x3c, 0x25, 0xe5, 0x54, 0x4d
    .byte 0x45, 0x83, 0xed, 0x11, 0xf0, 0xb0, 0x53, 0x93, 0xf2, 0x74, 0x26, 0xb5, 0x9d, 0x6d, 0x7c, 0xf3
    .byte 0x2d, 0xf1, 0x56, 0x24, 0x7e, 0x47, 0x1b, 0x86, 0xbd, 0x70, 0x8e, 0x1e, 0x3b, 0x73, 0x16, 0x03
    .byte 0xb6, 0xac, 0x28, 0x5a, 0xc9, 0xb3, 0x37, 0xc5, 0x0a, 0x10, 0xb7, 0xa3, 0xba, 0xb1, 0x97, 0x46
    .byte 0x88
#ifndef REPLACE_fn_01e425f4

/* sub_01e425f4 (jieli_sdk_crypto, jieli_sdk) @ 0x01e425f4 */
.globl fn_01e425f4
.type fn_01e425f4, @function
fn_01e425f4:
    [--sp] = {rets, r8-r4}
    sp += -4
    r4 = r1
    r5 = r0
    if (r4 == 0) goto .L_01e42630
    r8 = 1981184
.L_01e42604:
    r0 = [r8 + 0]
    r1 = r4.b0 (u)
    [sp] = r0
    r7 = r4
    if (r1 < 4) goto .L_01e42614
    r7 = 4
.L_01e42614:
    r6 = r7.b0 (u)
    r1 = sp + 0
    r0 = r5
    r2 = r6
    call rom_memcpy
    r0 = 10
    call fn_020058a2
    r4 = r4 - r7
    r5 += r6
    if ((r4 & 255) != 0) goto .L_01e42604
.L_01e42630:
    sp += 4
    {pc, r8-r4} = [sp++]
#endif /* REPLACE_fn_01e425f4 */
#ifndef REPLACE_fn_01e42634

/* sub_01e42634 (jieli_sdk_crypto, jieli_sdk) @ 0x01e42634 */
.globl fn_01e42634
.type fn_01e42634, @function
fn_01e42634:
    r1 = 16
    goto fn_01e425f4
#endif /* REPLACE_fn_01e42634 */
#ifndef REPLACE_fn_01e42638

/* sub_01e42638 (jieli_sdk_crypto, jieli_sdk) @ 0x01e42638 */
.globl fn_01e42638
.type fn_01e42638, @function
fn_01e42638:
    [--sp] = {rets, r4}
    sp += -20
    r0 = g_ram_16d8
    r4 = [r0 + 0]
    if (r4 == 0) goto .L_01e42662
    call fn_02005860
    r0 = 3
    b[sp+2] = r0
    r0 = [r4 + 220]
    r1 = sp + 0
    call fn_01e42baa
    call fn_02005864
    r0 = 0
    goto .L_01e42664
.L_01e42662:
    r0 = -1
.L_01e42664:
    sp += 20
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e42638 */
#ifndef REPLACE_fn_01e42668

/* sub_01e42668 (jieli_sdk_crypto, jieli_sdk) @ 0x01e42668 */
.globl fn_01e42668
.type fn_01e42668, @function
fn_01e42668:
    [--sp] = {rets, r8-r4}
    sp += -20
    r8 = b[r0 + 1] (u)
    r3 = b[r0 + 0] (u)
    r5 = b[r0 + 3] (u)
    r6 = b[r0 + 2] (u)
    r7 = b[r0 + 5] (u)
    r4 = b[r0 + 4] (u)
    [sp+16] = r2
    r0 = 0
    [sp+12] = r0
    [sp+8] = r0
    [sp+4] = r1
    r4 <= insert(r7, p:8, l:8)
    r6 <= insert(r5, p:8, l:8)
    r3 <= insert(r8, p:8, l:8)
    r3 <= insert(r6, p:16, l:16)
    r0 = 4194306
    r1 = 7
    r2 = 1029
    [sp] = r4
    call fn_01e3cb0a
    sp += 20
    {pc, r8-r4} = [sp++]
#endif /* REPLACE_fn_01e42668 */
#ifndef REPLACE_fn_01e426aa

/* sub_01e426aa (jieli_sdk_crypto, jieli_sdk) @ 0x01e426aa */
.globl fn_01e426aa
.type fn_01e426aa, @function
fn_01e426aa:
    [--sp] = {rets, r4}
    r2 = g_ram_536d
    r1 = r0
    r0 = r2
.L_01e426b6:
    r3 = h[r0 + 31] (u)
    if (r3 == 0) goto .L_01e426c8
    r3 = [r0 + 47]
    if (r3 == 0) goto .L_01e426c8
    r3 = b[r3 + 0] (u)
    if (r3 == r1) goto .L_01e426da
.L_01e426c8:
    r3 = r0 + 99
    r0 = r0 + 280
    r4 = r2 + 99
    if (r3 < r4) goto .L_01e426b6
    r0 = 0
.L_01e426da:
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e426aa */
#ifndef REPLACE_fn_01e426dc

/* sub_01e426dc (jieli_sdk_crypto, jieli_sdk) @ 0x01e426dc */
.globl fn_01e426dc
.type fn_01e426dc, @function
fn_01e426dc:
    [--sp] = {rets, r5, r4}
    r4 = r1
    r5 = r0
    call fn_02005860
    r0 = r5
    call fn_02006fb4
    if (r0 == 0) goto .L_01e426f0
    h[r0 + 20] = r4
.L_01e426f0:
    {rets, r5, r4} = [sp++]
    goto fn_02005864
#endif /* REPLACE_fn_01e426dc */
#ifndef REPLACE_fn_01e426f6

/* sub_01e426f6 (jieli_sdk_crypto, jieli_sdk) @ 0x01e426f6 */
.globl fn_01e426f6
.type fn_01e426f6, @function
fn_01e426f6:
    rts
#endif /* REPLACE_fn_01e426f6 */
#ifndef REPLACE_fn_01e426f8

/* sub_01e426f8 (jieli_sdk_crypto, jieli_sdk) @ 0x01e426f8 */
.globl fn_01e426f8
.type fn_01e426f8, @function
fn_01e426f8:
    r0 = g_ram_16dc
    r1 = [r0 + 0]
    r1 &= 4294967293
    [r0 + 0] = r1
    rts
#endif /* REPLACE_fn_01e426f8 */
#ifndef REPLACE_fn_01e42706

/* sub_01e42706 (jieli_sdk_crypto, jieli_sdk) @ 0x01e42706 */
.globl fn_01e42706
.type fn_01e42706, @function
fn_01e42706:
    r0 = g_ram_16dc
    r0 = [r0 + 0]
    rts
#endif /* REPLACE_fn_01e42706 */
#ifndef REPLACE_fn_01e42710

/* sub_01e42710 (jieli_sdk_crypto, jieli_sdk) @ 0x01e42710 */
.globl fn_01e42710
.type fn_01e42710, @function
fn_01e42710:
    r0 = g_ram_16e0
    r1 = fn_01e440fe
    [r0 + 0] = r1
    rts
#endif /* REPLACE_fn_01e42710 */
#ifndef REPLACE_fn_01e42720

/* sub_01e42720 (jieli_sdk_crypto, jieli_sdk) @ 0x01e42720 */
.globl fn_01e42720
.type fn_01e42720, @function
fn_01e42720:
    r0 = g_ram_16d8
    r0 = [r0 + 0]
    if (r0 == 0) goto .L_01e42734
    r0 = g_ram_16e4
    r1 = 1
    b[r0 + 0] = r1
.L_01e42734:
    rts
#endif /* REPLACE_fn_01e42720 */
#ifndef REPLACE_fn_01e42736

/* sub_01e42736 (jieli_sdk_crypto, jieli_sdk) @ 0x01e42736 */
.globl fn_01e42736
.type fn_01e42736, @function
fn_01e42736:
    r0 = g_ram_16d8
    r0 = [r0 + 0]
    if (r0 == 0) goto .L_01e4274a
    r0 = g_ram_16e4
    r1 = 0
    b[r0 + 0] = r1
.L_01e4274a:
    rts
#endif /* REPLACE_fn_01e42736 */
#ifndef REPLACE_fn_01e4274c

/* sub_01e4274c (jieli_sdk_crypto, jieli_sdk) @ 0x01e4274c */
.globl fn_01e4274c
.type fn_01e4274c, @function
fn_01e4274c:
    [--sp] = {rets, r9-r4}
    sp += -36
    r4 = r1
    r5 = r0
    r1 = 0
    r2 = 272
    r7 = 0
    r0 = r4
    call rom_memset
    r0 = sp + 20
    r2 = 16
    r1 = r5
    call rom_memcpy
    r0 = 0
.L_01e4276e:
    r1 = b[r5+r0] (u)
    r0 += 1
    r7 ^= r1
    if (r0 != 16) goto .L_01e4276e
    r5 = sp + 20
    r2 = 16
    r0 = r4
    r1 = r5
    call rom_memcpy
    r6 = sp + 3
    r2 = 16
    r0 = r6
    r1 = r5
    call rom_memcpy
    b[sp+19] = r7
    r9 = emb_01e42503
    r1 = r4 + 16
    r2 = r6 + 16
    r8 = 0
.L_01e427a2:
    r4 = 17
    r5 = sp + 3
.L_01e427a6:
    r3 = b[r5 + 0] (u)
    r6 = r3 >> 5
    r6 <= insert(r3, p:3, l:8)
    b[r5 + 0] = r6
    r4 += -1
    r5 += 1
    if ((r4 & 255) != 0) goto .L_01e427a6
    r3 = sp + 3
    r3 += r8
    r7 = r3 + 1
    r8 += 1
    r4 = 16
    r5 = r9
    r6 = r1
.L_01e427c8:
    r3 = b[r7 ++= 1] (u)
    r0 = b[r5 ++= -1] (u)
    r0 += r3
    b[r6 ++= 1] = r0
    r3 = sp + 3
    if (r7 > r2) goto .L_01e427de
    r3 = r7
.L_01e427de:
    r7 = r3
    if (--r4 != 0) goto .L_01e427c8
    r9 += 16
    r1 += 16
    if (r8 != 16) goto .L_01e427a2
    sp += 36
    {pc, r9-r4} = [sp++]
#endif /* REPLACE_fn_01e4274c */
#ifndef REPLACE_fn_01e427f0

/* tk5_delay_obj_nibble_shuffle_27f0 (jieli_sdk_crypto, jieli_sdk) @ 0x01e427f0 */
.globl fn_01e427f0
.type fn_01e427f0, @function
fn_01e427f0:
.globl tk5_delay_obj_nibble_shuffle_27f0
.set tk5_delay_obj_nibble_shuffle_27f0, fn_01e427f0
    [--sp] = {rets, r14-r4}
    r8 = b[r0 + 3] (u)
    r9 = b[r0 + 4] (u)
    r10 = b[r0 + 7] (u)
    r11 = b[r0 + 0] (u)
    r12 = b[r0 + 13] (u)
    r13 = b[r0 + 14] (u)
    r14 = b[r0 + 10] (u)
    r1 = b[r0 + 5] (u)
    r2 = b[r0 + 1] (u)
    r3 = b[r0 + 2] (u)
    r4 = b[r0 + 8] (u)
    r5 = b[r0 + 11] (u)
    r6 = b[r0 + 12] (u)
    r7 = b[r0 + 15] (u)
    b[r0 + 0] = r4
    b[r0 + 1] = r5
    b[r0 + 2] = r6
    b[r0 + 3] = r7
    b[r0 + 4] = r3
    b[r0 + 5] = r2
    b[r0 + 7] = r1
    b[r0 + 8] = r14
    b[r0 + 10] = r13
    b[r0 + 11] = r12
    b[r0 + 12] = r11
    b[r0 + 13] = r10
    b[r0 + 14] = r9
    b[r0 + 15] = r8
    {pc, r14-r4} = [sp++]
#endif /* REPLACE_fn_01e427f0 */
#ifndef REPLACE_fn_01e42848

/* sub_01e42848 (jieli_sdk_crypto, jieli_sdk) @ 0x01e42848 */
.globl fn_01e42848
.type fn_01e42848, @function
fn_01e42848:
    [--sp] = {rets, r13-r4}
    sp += -16
    r9 = r2
    r8 = r1
    r4 = r0
    r0 = sp + 0
    r2 = 16
    r1 = r4
    call rom_memcpy
    r12 = 0
    r10 = emb_01e422e4
    r11 = emb_01e423e4
    r6 = 1
    r13 = g_ram_9999
    r5 = r8
.L_01e42874:
    if (r9 == 0) goto .L_01e428b4
    if (r12 != 2) goto .L_01e428b4
    r0 = 0
    r1 = 0
    goto .L_01e42890
.L_01e42882:
    r2 = sp + 0
    r3 = b[r2+r1] (u)
    r2 = r4 + r1
    r7 = b[r2 + 0] (u)
    r3 += r7
    goto .L_01e428aa
.L_01e42890:
    r2 = r0.b0 (u)
    if (r2 > 15) goto .L_01e42882
    r2 = r6 << r2
    if ((r2 & r13) == 0) goto .L_01e42882
    r2 = sp + 0
    r3 = b[r2+r1] (u)
    r2 = r4 + r1
    r7 = b[r2 + 0] (u)
    r3 ^= r7
.L_01e428aa:
    b[r2 + 0] = r3
    r1 += 1
    r0 += 1
    if (r1 != 16) goto .L_01e42890
.L_01e428b4:
    r0 = 0
    r1 = r5
    goto .L_01e428c4
.L_01e428ba:
    r2 = b[r4+r0] (u)
    r3 = b[r1 + 0] (u)
    r2 += r3
    goto .L_01e428d8
.L_01e428c4:
    if (r0 > 15) goto .L_01e428ba
    r2 = r6 << r0
    if ((r2 & r13) == 0) goto .L_01e428ba
    r2 = b[r4+r0] (u)
    r3 = b[r1 + 0] (u)
    r2 ^= r3
.L_01e428d8:
    b[r4+r0] = r2
    r0 += 1
    r1 += 1
    if (r0 != 16) goto .L_01e428c4
    r0 = b[r4 + 0] (u)
    r0 = b[r0+r10] (u)
    b[r4 + 0] = r0
    r0 = b[r4 + 3] (u)
    r0 = b[r0+r10] (u)
    b[r4 + 3] = r0
    r0 = b[r4 + 4] (u)
    r0 = b[r0+r10] (u)
    b[r4 + 4] = r0
    r0 = b[r4 + 7] (u)
    r0 = b[r0+r10] (u)
    b[r4 + 7] = r0
    r0 = b[r4 + 8] (u)
    r0 = b[r0+r10] (u)
    b[r4 + 8] = r0
    r0 = b[r4 + 11] (u)
    r0 = b[r0+r10] (u)
    b[r4 + 11] = r0
    r0 = b[r4 + 12] (u)
    r0 = b[r0+r10] (u)
    b[r4 + 12] = r0
    r0 = b[r4 + 15] (u)
    r0 = b[r0+r10] (u)
    b[r4 + 15] = r0
    r0 = b[r4 + 1] (u)
    r0 = b[r0+r11] (u)
    b[r4 + 1] = r0
    r0 = b[r4 + 2] (u)
    r0 = b[r0+r11] (u)
    b[r4 + 2] = r0
    r0 = b[r4 + 5] (u)
    r0 = b[r0+r11] (u)
    b[r4 + 5] = r0
    r0 = b[r4 + 6] (u)
    r0 = b[r0+r11] (u)
    b[r4 + 6] = r0
    r0 = b[r4 + 9] (u)
    r0 = b[r0+r11] (u)
    b[r4 + 9] = r0
    r0 = b[r4 + 10] (u)
    r0 = b[r0+r11] (u)
    b[r4 + 10] = r0
    r0 = b[r4 + 13] (u)
    r0 = b[r0+r11] (u)
    b[r4 + 13] = r0
    r0 = b[r4 + 14] (u)
    r0 = b[r0+r11] (u)
    b[r4 + 14] = r0
    r0 = 0
    goto .L_01e42974
.L_01e42968:
    r1 = b[r4+r0] (u)
    r2 = r5 + r0
    r2 = b[r2 + 16] (u)
    r1 ^= r2
    goto .L_01e4298a
.L_01e42974:
    if (r0 > 15) goto .L_01e42968
    r1 = r6 << r0
    if ((r1 & r13) == 0) goto .L_01e42968
    r1 = b[r4+r0] (u)
    r2 = r5 + r0
    r2 = b[r2 + 16] (u)
    r1 += r2
.L_01e4298a:
    b[r4+r0] = r1
    r0 += 1
    if (r0 != 16) goto .L_01e42974
    r0 = 8
    r1 = r4
.L_01e42998:
    r2 = b[r1 + 0] (u)
    r3 = b[r1 + 1] (u)
    r7 = r3 + r2
    b[r1 + 1] = r7
    r2 = r2 << 1
    r2 += r3
    r0 += -1
    b[r1 ++= 2] = r2
    if ((r0 & 255) != 0) goto .L_01e42998
    r0 = r4
    call fn_01e427f0
    r0 = 8
    r1 = r4
.L_01e429b8:
    r2 = b[r1 + 0] (u)
    r3 = b[r1 + 1] (u)
    r7 = r3 + r2
    b[r1 + 1] = r7
    r2 = r2 << 1
    r2 += r3
    r0 += -1
    b[r1 ++= 2] = r2
    if ((r0 & 255) != 0) goto .L_01e429b8
    r0 = r4
    call fn_01e427f0
    r0 = 8
    r1 = r4
.L_01e429d8:
    r2 = b[r1 + 0] (u)
    r3 = b[r1 + 1] (u)
    r7 = r3 + r2
    b[r1 + 1] = r7
    r2 = r2 << 1
    r2 += r3
    r0 += -1
    b[r1 ++= 2] = r2
    if ((r0 & 255) != 0) goto .L_01e429d8
    r0 = r4
    call fn_01e427f0
    r0 = 8
    r1 = r4
.L_01e429f8:
    r2 = b[r1 + 0] (u)
    r3 = b[r1 + 1] (u)
    r7 = r3 + r2
    b[r1 + 1] = r7
    r2 = r2 << 1
    r2 += r3
    r0 += -1
    b[r1 ++= 2] = r2
    if ((r0 & 255) != 0) goto .L_01e429f8
    r12 += 1
    r5 += 32
    if (r12 != 8) goto .L_01e42874
    r0 = r8 + 256
    r1 = 0
    r2 = 1
    r3 = 0
    goto .L_01e42a30
.L_01e42a24:
    r6 = b[r0+r3] (u)
    r5 = r4 + r3
    r7 = b[r5 + 0] (u)
    r6 += r7
    goto .L_01e42a48
.L_01e42a30:
    r5 = r1.b0 (u)
    if (r5 > 15) goto .L_01e42a24
    r5 = r2 << r5
    if ((r5 & r13) == 0) goto .L_01e42a24
    r6 = b[r0+r3] (u)
    r5 = r4 + r3
    r7 = b[r5 + 0] (u)
    r6 ^= r7
.L_01e42a48:
    b[r5 + 0] = r6
    r3 += 1
    r1 += 1
    if (r3 != 16) goto .L_01e42a30
    sp += 16
    {pc, r13-r4} = [sp++]
#endif /* REPLACE_fn_01e42848 */
#ifndef REPLACE_fn_01e42a56

/* sub_01e42a56 (jieli_sdk_crypto, jieli_sdk) @ 0x01e42a56 */
.globl fn_01e42a56
.type fn_01e42a56, @function
fn_01e42a56:
    [--sp] = {rets, r10-r4}
    sp += -32
    r10 = r2
    r7 = r1
    r4 = r0
    r9 = r4 + r3
    r0 = 272
    call fn_01e32b3a
    r8 = r0
    if (r0 != 0) goto .L_01e42a72
    call fn_0200587e
.L_01e42a72:
    r6 = [sp+64]
    r0 = r9 + -1
    r1 = 0
    r2 = r4
.L_01e42a7c:
    r3 = b[r2 ++= 1] (u)
    r5 = sp + 16
    b[r5+r1] = r3
    r3 = r4
    if (r2 > r0) goto .L_01e42a8e
    r3 = r2
.L_01e42a8e:
    r1 += 1
    r2 = r3
    if (r1 != 16) goto .L_01e42a7c
    r0 = 0
.L_01e42a98:
    r1 = b[r7+r0] (u)
    b[r6+r0] = r1
    r0 += 1
    if (r0 != 16) goto .L_01e42a98
    r0 = r10
    r1 = r8
    call fn_01e4274c
    r2 = 0
    r4 = 0
    r0 = r6
    r1 = r8
    call fn_01e42848
.L_01e42ab6:
    r0 = b[r7+r4] (u)
    r1 = b[r6+r4] (u)
    r2 = sp + 16
    r2 = b[r2+r4] (u)
    r0 ^= r1
    r0 += r2
    b[r6+r4] = r0
    r4 += 1
    if (r4 != 16) goto .L_01e42ab6
    r0 = b[r10 + 0] (u)
    r0 += -23
    b[sp] = r0
    r0 = b[r10 + 1] (u)
    r0 = r0 ^ 229
    b[sp+1] = r0
    r0 = b[r10 + 2] (u)
    r0 += -33
    b[sp+2] = r0
    r0 = b[r10 + 3] (u)
    r0 = r0 ^ 193
    b[sp+3] = r0
    r0 = b[r10 + 4] (u)
    r0 += -77
    b[sp+4] = r0
    r0 = b[r10 + 5] (u)
    r0 = r0 ^ 167
    b[sp+5] = r0
    r0 = b[r10 + 6] (u)
    r0 += -107
    b[sp+6] = r0
    r0 = b[r10 + 7] (u)
    r0 = r0 ^ 131
    b[sp+7] = r0
    r0 = b[r10 + 8] (u)
    r0 = r0 ^ 233
    b[sp+8] = r0
    r0 = b[r10 + 9] (u)
    r0 += -27
    b[sp+9] = r0
    r0 = b[r10 + 10] (u)
    r0 = r0 ^ 223
    b[sp+10] = r0
    r0 = b[r10 + 11] (u)
    r0 += -63
    b[sp+11] = r0
    r0 = b[r10 + 12] (u)
    r0 = r0 ^ 179
    b[sp+12] = r0
    r0 = b[r10 + 13] (u)
    r0 += -89
    b[sp+13] = r0
    r0 = b[r10 + 14] (u)
    r0 = r0 ^ 149
    b[sp+14] = r0
    r0 = b[r10 + 15] (u)
    r0 += -125
    b[sp+15] = r0
    r0 = sp + 0
    r1 = r8
    call fn_01e4274c
    r2 = 1
    r0 = r6
    r1 = r8
    call fn_01e42848
    r0 = r8
    call fn_01e32b90
    sp += 32
    {pc, r10-r4} = [sp++]
#endif /* REPLACE_fn_01e42a56 */
#ifndef REPLACE_fn_01e42b9a

/* sub_01e42b9a (jieli_sdk_crypto, jieli_sdk) @ 0x01e42b9a */
.globl fn_01e42b9a
.type fn_01e42b9a, @function
fn_01e42b9a:
    [--sp] = {rets, r4}
    sp += -4
    r4 = r3
    r3 = 6
    [sp] = r4
    call fn_01e42a56
    sp += 4
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e42b9a */
