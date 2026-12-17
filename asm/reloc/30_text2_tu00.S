/* Phase 1 relocatable text2 TU 00 */
.section .text2.tu_00, "ax", @progbits
#ifndef REPLACE_fn_01e3a5f8

/* tk5_algo_half1148_add_c904 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3a5f8 */
.globl fn_01e3a5f8
.type fn_01e3a5f8, @function
fn_01e3a5f8:
.globl tk5_algo_half1148_add_c904
.set tk5_algo_half1148_add_c904, fn_01e3a5f8
    r1 = g_ram_1148
    r2 = 0
    b[r1 + 15] = r2
    r2 = 1000000
    r0 = r0 / r2 (u)
    b[r1 + 6] = r0
    r0 = 10
    b[r1 + 7] = r0
    rts
#endif /* REPLACE_fn_01e3a5f8 */
#ifndef REPLACE_fn_01e3a614

/* sub_01e3a614 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3a614 */
.globl fn_01e3a614
.type fn_01e3a614, @function
fn_01e3a614:
    r1 = g_ram_1148
    if (r0 == 255) goto .L_01e3a632
    if (r0 < 10) goto .L_01e3a626
    r0 = 10
.L_01e3a626:
    r2 = h[r1 + 0] (u)
    r2 = r2 >> 4
    r0 <= insert(r2, p:4, l:28)
    h[r1 + 0] = r0
    goto .L_01e3a634
.L_01e3a632:
    r0 = h[r1 + 0] (u)
.L_01e3a634:
    r0 = r0 & 15
    r2 = g_ram_8850
    r0 |= r2
    h[r1 + 0] = r0
    rts
#endif /* REPLACE_fn_01e3a614 */
#ifndef REPLACE_fn_01e3a644

/* sub_01e3a644 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3a644 */
.globl fn_01e3a644
.type fn_01e3a644, @function
fn_01e3a644:
    [--sp] = {rets, r9-r4}
    r8 = 1899904
    [r8 + 0] |= 4096
    [r8 + 0] |= 8192
    [r8 + 0] |= 32768
    r2 = ro_01e3a3f8
    r3 = 0
    r4 = ro_01e3a4d8
    r5 = ro_01e3a3f8
.L_01e3a66c:
    [r8 + 24] = r3
    r6 = [r8 + 0]
    r6 &= 4294950911
    [r8 + 0] = r6
    ifs (r3 > 55) goto .L_01e3a68c
    r6 = [r5 + 0]
    [r8 + 28] = r6
    [r8 + 0] |= 16384
    r6 = [r4 + 0]
    goto .L_01e3a6c0
.L_01e3a68c:
    r9 = b[r2 + 1] (u)
    r7 = b[r2 + 0] (u)
    r1 = b[r2 + 2] (u)
    r6 = b[r2 + 3] (u)
    r7 <= insert(r9, p:8, l:8)
    r7 <= insert(r1, p:16, l:8)
    r7 <= insert(r6, p:24, l:8)
    [r8 + 28] = r7
    [r8 + 0] |= 16384
    r9 = b[r2 + 5] (u)
    r6 = b[r2 + 4] (u)
    r7 = b[r2 + 6] (u)
    r1 = b[r2 + 7] (u)
    r6 <= insert(r9, p:8, l:8)
    r6 <= insert(r7, p:16, l:8)
    r6 <= insert(r1, p:24, l:8)
.L_01e3a6c0:
    [r8 + 28] = r6
    r2 += 8
    r5 += 4
    r3 += 1
    r4 += 4
    if (r3 != 64) goto .L_01e3a66c
    r1 = [r8 + 0]
    r1 &= 4294959103
    [r8 + 0] = r1
    r1 = [r8 + 0]
    r1 &= 4294950911
    [r8 + 0] = r1
    r1 = [r8 + 0]
    r1 &= 4294963199
    [r8 + 0] = r1
    [r8 + 0] |= 32768
    r1 = [r8 + 0]
    r1 = r1 & 4294049791
    r1 = r1 | 655360
    [r8 + 0] = r1
    [r8 + 0] |= 1
    r1 = [r8 + 0]
    r1 = r1 & 4294967265
    r1 = r1 | 6
    [r8 + 0] = r1
    r1 = [r8 + 0]
    r2 = -961
    r1 &= r2
    r1 |= 64
    [r8 + 0] = r1
    r1 = [r8 + 0]
    r0 = r0 & 1
    r1 &= 4294966271
    r1 <= insert(r0, p:10, l:1)
    [r8 + 0] = r1
    r1 = [r8 + 0]
    r1 &= 4294965247
    [r8 + 0] = r1
    r1 = [r8 + 0]
    r1 &= 4294963199
    [r8 + 0] = r1
    r1 = [r8 + 0]
    r1 &= 4294959103
    [r8 + 0] = r1
    r1 = [r8 + 0]
    r1 &= 4294950911
    [r8 + 0] = r1
    [r8 + 0] |= 32768
    r1 = [r8 + 0]
    r1 &= 4294901759
    [r8 + 0] = r1
    r1 = [r8 + 0]
    r1 &= 4293918719
    r1 <= insert(r0, p:20, l:1)
    [r8 + 0] = r1
    r0 = [r8 + 0]
    r0 = r0 & 4162846719
    r0 = r0 | 62914560
    [r8 + 0] = r0
    r0 = [r8 + 0]
    r0 &= 4160749567
    [r8 + 0] = r0
    r0 = [r8 + 0]
    r0 &= 4026531839
    [r8 + 0] = r0
    r0 = [r8 + 4]
    r0 = r0 & 4294967232
    r0 = r0 | 55
    [r8 + 4] = r0
    r0 = [r8 + 4]
    r0 = r0 & 4294951167
    r0 = r0 | 9984
    [r8 + 4] = r0
    r0 = [r8 + 4]
    r0 = r0 & 4294852607
    r0 = r0 | 81920
    [r8 + 4] = r0
    r0 = [r8 + 4]
    r0 = r0 & 4294049791
    r0 = r0 | 655360
    [r8 + 4] = r0
    r0 = [r8 + 4]
    r0 &= 4293918719
    [r8 + 4] = r0
    r0 = [r8 + 4]
    r0 = r0 & 4232052735
    r0 = r0 | 12582912
    [r8 + 4] = r0
    r0 = [r8 + 4]
    r0 = r0 & 3288334335
    r0 |= 67108864
    [r8 + 4] = r0
    [r8 + 4] |= 1073741824
    r0 = [r8 + 8]
    r0 = r0 & 4294967232
    r0 = r0 | 41
    [r8 + 8] = r0
    r0 = [r8 + 8]
    r0 = r0 & 4294963263
    r0 = r0 | 2624
    [r8 + 8] = r0
    r0 = [r8 + 8]
    r0 = r0 & 4294709247
    r0 = r0 | 167936
    [r8 + 8] = r0
    r0 = [r8 + 8]
    r0 = r0 & 4278452223
    r0 = r0 | 11272192
    [r8 + 8] = r0
    r0 = [r8 + 8]
    r0 = r0 & 3238002687
    r0 = r0 | 754974720
    [r8 + 8] = r0
    r0 = [r8 + 8]
    r0 = r0 & 1073741823
    [r8 + 8] = r0
    r0 = [r8 + 12]
    r0 = r0 & 4294967232
    r0 = r0 | 47
    [r8 + 12] = r0
    r0 = [r8 + 12]
    r0 = r0 & 4294963263
    r0 = r0 | 3520
    [r8 + 12] = r0
    r0 = [r8 + 12]
    r0 = r0 & 4294709247
    [r8 + 12] = r0
    r0 = [r8 + 12]
    r0 = r0 & 4278452223
    [r8 + 12] = r0
    r0 = [r8 + 12]
    r0 = r0 & 4244635647
    [r8 + 12] = r0
    r0 = [r8 + 12]
    r0 = r0 & 67108863
    [r8 + 12] = r0
    r0 = [r8 + 0]
    r0 &= 4294934527
    [r8 + 0] = r0
    [r8 + 0] |= 32768
    {pc, r9-r4} = [sp++]
#endif /* REPLACE_fn_01e3a644 */
#ifndef REPLACE_fn_01e3a8c8

/* sub_01e3a8c8 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3a8c8 */
.globl fn_01e3a8c8
.type fn_01e3a8c8, @function
fn_01e3a8c8:
    [--sp] = {rets, r4}
    r0 = g_ram_1148
    r0 = b[r0 + 9] (u)
    if (r0 == 0) goto .L_01e3a950
    r0 = 1020
    call fn_01e32b3a
    r4 = r0
    r0 = g_ram_4e64
    [r0 + 0] = r4
    if (r4 != 0) goto .L_01e3a8ec
    call fn_0200587e
.L_01e3a8ec:
    r1 = 1972480
    r2 = 160
    r0 = r4
    call rom_memcpy
    r0 = r4 + 160
    r1 = 1835008
    r2 = 320
    call rom_memcpy
    r0 = r4 + 480
    r1 = 1899520
    r2 = 528
    call rom_memcpy
    r0 = 1835188
    r1 = [r0 + 8]
    r2 = r4 + 1008
    [r2 + 0] = r1
    r1 = [r0 + 0]
    [r2 + 4] = r1
    r0 = [r0 + 4]
    [r2 + 8] = r0
    r0 = 352
    call fn_01e32b3a
    r2 = r0
    r0 = g_ram_4e68
    [r0 + 0] = r2
    if (r2 != 0) goto .L_01e3a94a
    call fn_0200587e
.L_01e3a94a:
    r0 = r2
    call fn_01e3d204
.L_01e3a950:
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e3a8c8 */
#ifndef REPLACE_fn_01e3a952

/* sub_01e3a952 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3a952 */
.globl fn_01e3a952
.type fn_01e3a952, @function
fn_01e3a952:
    [--sp] = {rets, r6-r4}
    r1 = g_ram_1148
    r0 = b[r1 + 9] (u)
    if (r0 == 0) goto .L_01e3aa58
    r0 = 1
    r2 = 2040064
    [r2 + 256] = r0
    r0 = 1966096
    r3 = [r0 + 0]
    r3 = r3 & 4294918143
    r3 |= 16384
    [r0 + 0] = r3
    r0 = b[r1 + 6] (u)
    r0 = r0 * 10
    call fn_020058a2
    [r2 + 0] |= 128
    r0 = [r2 + 0]
    r0 = r0 & 4292935679
    r0 = r0 | 786432
    [r2 + 0] = r0
    r0 = b[r1 + 6] (u)
    r0 = r0 * 10
    call fn_020058a2
    r0 = [r2 + 0]
    r0 &= 4294967294
    [r2 + 0] = r0
    r0 = b[r1 + 6] (u)
    r0 = r0 * 10
    call fn_020058a2
    [r2 + 0] |= 1
    r0 = b[r1 + 6] (u)
    r0 = r0 * 10
    call fn_020058a2
    r0 = 1899644
    [r0 + 0] |= 64
    r4 = 1835296
    [r4 + 12] |= 1
    r5 = g_ram_4e64
    r0 = [r5 + 0]
    r1 = 0
    r2 = 1972480
.L_01e3a9e0:
    r3 = r1 & 4294967294
    if (r3 == 8) goto .L_01e3a9ec
    r3 = [r0 + 0]
    [r2 + 0] = r3
.L_01e3a9ec:
    r0 += 4
    r1 += 1
    r2 += 4
    if (r1 != 40) goto .L_01e3a9e0
    r6 = [r5 + 0]
    r1 = r6 + 160
    r0 = 1835008
    r2 = 320
    call rom_memcpy
    r0 = r6 + 480
    r1 = -43
    r2 = 1899520
.L_01e3aa16:
    if (r1 < 2) goto .L_01e3aa1e
    r3 = [r0 + 0]
    [r2 + 0] = r3
.L_01e3aa1e:
    r0 += 4
    r1 += 1
    r2 += 4
    if (r1 != 89) goto .L_01e3aa16
    r0 = [r5 + 0]
    r1 = r0 + 1008
    r2 = [r1 + 4]
    [r4 + 0] = r2
    r2 = [r1 + 8]
    [r4 + 4] = r2
    r1 = [r1 + 0]
    [r4 + 8] = r1
    [r4 + 4] |= 32768
    [r4 + 8] |= 32768
    call fn_01e32b90
    r4 = g_ram_4e68
    r0 = [r4 + 0]
    call fn_01e3d246
    r0 = [r4 + 0]
    call fn_01e32b90
.L_01e3aa58:
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e3a952 */
#ifndef REPLACE_fn_01e3aa5a

/* sub_01e3aa5a (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3aa5a */
.globl fn_01e3aa5a
.type fn_01e3aa5a, @function
fn_01e3aa5a:
    r1 = g_ram_1148
    b[r1 + 3] = r0
    goto fn_01e3d304
#endif /* REPLACE_fn_01e3aa5a */
#ifndef REPLACE_fn_01e3aa66

/* sub_01e3aa66 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3aa66 */
.globl fn_01e3aa66
.type fn_01e3aa66, @function
fn_01e3aa66:
    r0 = 1972480
    [r0 + 84] |= 4096
    r1 = [r0 + 84]
    r1 &= 4294965247
    [r0 + 84] = r1
    r1 = [r0 + 84]
    r1 &= 4294959103
    [r0 + 84] = r1
    [r0 + 84] |= 16384
    [r0 + 84] |= 128
    r1 = 1216381925
    [r0 + 0] = r1
    r1 = 68976662
    [r0 + 4] = r1
    r1 = g_ram_85d8
    [r0 + 8] = r1
    r1 = 8928768
    [r0 + 12] = r1
    r1 = 20983394
    [r0 + 16] = r1
    r1 = [r0 + 0]
    r2 = -1985
    r1 &= r2
    [r0 + 0] = r1
    r1 = [r0 + 4]
    r2 = 4291235839
    r1 &= r2
    [r0 + 4] = r1
    r1 = [r0 + 0]
    r2 = 832
    r1 |= r2
    [r0 + 0] = r1
    [r0 + 4] |= 1605632
    r1 = 13632792
    [r0 + 20] = r1
    r1 = 4293317466
    [r0 + 24] = r1
    [r0 + 28] = 15
    r1 = [r0 + 32]
    r1 = r1 & 4294445055
    [r0 + 32] = r1
    [r0 + 32] |= 348160
    r1 = 44631775
    [r0 + 40] = r1
    r1 = 1107735553
    [r0 + 44] = r1
    r1 = r0 + 11788
    [r1 + 0] |= 32
    r2 = [r1 + 0]
    r3 = -449
    r2 &= r3
    r2 |= 256
    [r1 + 0] = r2
    [r0 + 16] |= 256
    [r0 + 16] |= 33554432
    r1 = [r0 + 16]
    r1 &= 4294966783
    [r0 + 16] = r1
    rts
#endif /* REPLACE_fn_01e3aa66 */
#ifndef REPLACE_fn_01e3ab24

/* sub_01e3ab24 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3ab24 */
.globl fn_01e3ab24
.type fn_01e3ab24, @function
fn_01e3ab24:
    [--sp] = {rets, r4}
    r1 = 0
    r3 = 20
    r2 = g_ram_1148
.L_01e3ab30:
    r4 = b[r3+r2] (u)
    if (r4 > r0) goto .L_01e3ab48
    r4 = r3 + -18
    r3 += 1
    r1 += 1
    if (r4 < 31) goto .L_01e3ab30
    r0 = 0
    goto .L_01e3ab4e
.L_01e3ab48:
    r0 = b[r2 + 50] (u)
    r0 = r0 - r1
.L_01e3ab4e:
    r0 = r0.b0 (u)
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e3ab24 */
#ifndef REPLACE_fn_01e3ab52

/* sub_01e3ab52 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3ab52 */
.globl fn_01e3ab52
.type fn_01e3ab52, @function
fn_01e3ab52:
    [--sp] = {rets, r5, r4}
    sp += -8
    r4 = g_ram_1148
    r0 = 0
    h[r4 + 10] = r0
    b[r4 + 12] = r0
    r1 = sp + 0
    r0 = 110
    r2 = 6
    call fn_01e353b8
    r0 = r0.b0 (u)
    if (r0 != 6) goto .L_01e3aba8
    r5 = h[sp] (u)
    r0 = sp + 0
    r0 |= 2
    r1 = 4
    call fn_01e01e62
    if (r5 != r0) goto .L_01e3aba8
    r0 = h[sp+4] (u)
    r1 = h[sp+2] (u)
    r1 <= insert(r0, p:16, l:16)
    h[r4 + 10] = r1
    r0 = 1
    r1 = r1 << 16
    r1 = r1 + 13107200
    r2 = r0 + 26214400
    b[r4 + 12] = r0
    if (r1 < r2) goto .L_01e3aba8
    r0 = 0
    h[r4 + 10] = r0
.L_01e3aba8:
    sp += 8
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e3ab52 */
#ifndef REPLACE_fn_01e3abac

/* sub_01e3abac (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3abac */
.globl fn_01e3abac
.type fn_01e3abac, @function
fn_01e3abac:
    [--sp] = {rets, r5, r4}
    r0 = 1899528
    r1 = [r0 + 0]
    r2 = -1024
    r1 &= r2
    [r0 + 0] = r1
    r1 = g_ram_4e3c
    r2 = b[r1 + 3] (u)
    r3 = b[r1 + 2] (u)
    r4 = [r0 + 0]
    r3 <= insert(r2, p:8, l:8)
    r2 = 1023
    r3 &= r2
    r3 |= r4
    [r0 + 0] = r3
    r3 = [r0 + 0]
    r4 = 4293919743
    r3 &= r4
    [r0 + 0] = r3
    r3 = b[r1 + 5] (u)
    r4 = b[r1 + 4] (u)
    r5 = [r0 + 0]
    r4 <= insert(r3, p:8, l:8)
    r2 &= r4
    r2 = r2 << 10
    r2 |= r5
    [r0 + 0] = r2
    r2 = [r0 + 8]
    r2 = r2 & 4294967040
    [r0 + 8] = r2
    r2 = b[r1 + 6] (u)
    r3 = [r0 + 8]
    r2 |= r3
    [r0 + 8] = r2
    r2 = [r0 + 8]
    r2 = r2 & 4294902015
    [r0 + 8] = r2
    r2 = b[r1 + 9] (u)
    r3 = b[r1 + 8] (u)
    r4 = [r0 + 8]
    r3 <= insert(r2, p:8, l:24)
    r2 = r3 << 8
    r2 = r2.l (u)
    r2 |= r4
    [r0 + 8] = r2
    r2 = [r0 + 8]
    r2 = r2 & 4278255615
    [r0 + 8] = r2
    r2 = b[r1 + 14] (u)
    r3 = [r0 + 8]
    r2 = r2 << 16
    r2 |= r3
    [r0 + 8] = r2
    r2 = 1972488
    r3 = [r2 + 0]
    r3 = r3 & 4261543935
    [r2 + 0] = r3
    r3 = b[r1 + 16] (u)
    r4 = [r2 + 0]
    r3 = r3 << 17
    r3 |= r4
    [r2 + 0] = r3
    r3 = [r2 + 4]
    r3 = r3 & 4294967040
    [r2 + 4] = r3
    r3 = b[r1 + 18] (u)
    r4 = [r2 + 4]
    r3 |= r4
    [r2 + 4] = r3
    r2 = [r0 + 12]
    r3 = -512
    r2 &= r3
    [r0 + 12] = r2
    r2 = b[r1 + 21] (u)
    r3 = b[r1 + 20] (u)
    r4 = [r0 + 12]
    r3 <= insert(r2, p:8, l:8)
    r2 = 511
    r3 &= r2
    r3 |= r4
    [r0 + 12] = r3
    r3 = [r0 + 12]
    r4 = 4294705663
    r3 &= r4
    [r0 + 12] = r3
    r3 = b[r1 + 23] (u)
    r1 = b[r1 + 22] (u)
    r4 = [r0 + 12]
    r1 <= insert(r3, p:8, l:8)
    r1 &= r2
    r1 = r1 << 9
    r1 |= r4
    [r0 + 12] = r1
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e3abac */
#ifndef REPLACE_fn_01e3ac98

/* sub_01e3ac98 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3ac98 */
.globl fn_01e3ac98
.type fn_01e3ac98, @function
fn_01e3ac98:
    [--sp] = rets
    call fn_01e3aa66
    r0 = 1972480
    [r0 + 0] |= 786432
    r1 = [r0 + 4]
    r1 &= 4294965247
    [r0 + 4] = r1
    r1 = [r0 + 8]
    r1 &= 4294967294
    [r0 + 8] = r1
    r1 = [r0 + 8]
    r2 = -449
    r1 &= r2
    [r0 + 8] = r1
    r1 = [r0 + 8]
    r1 &= 4294967294
    [r0 + 8] = r1
    r1 = [r0 + 12]
    r1 = r1 & 4293001215
    [r0 + 12] = r1
    r1 = [r0 + 12]
    r1 = r1 & 4294935551
    [r0 + 12] = r1
    r1 = [r0 + 16]
    r1 &= 4294967291
    [r0 + 16] = r1
    r1 = [r0 + 16]
    r1 &= 4294901759
    [r0 + 16] = r1
    r1 = [r0 + 12]
    r2 = 1442816
    r1 |= r2
    [r0 + 12] = r1
    [r0 + 16] |= 5
    [r0 + 16] |= 65536
    [r0 + 12] |= 65536
    [r0 + 20] |= 15
    r1 = [r0 + 20]
    r2 = g_ram_c080
    r1 |= r2
    [r0 + 20] = r1
    r1 = [r0 + 24]
    [r0 + 24] = r1
    r1 = [r0 + 28]
    r2 = 1572880
    r1 |= r2
    [r0 + 28] = r1
    pc = [sp++]
#endif /* REPLACE_fn_01e3ac98 */
#ifndef REPLACE_fn_01e3ad18

/* sub_01e3ad18 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3ad18 */
.globl fn_01e3ad18
.type fn_01e3ad18, @function
fn_01e3ad18:
    [--sp] = {rets, r15-r4}
    sp += -4
    r4 = 1972480
    r14 = [r4 + 0]
    r15 = [r4 + 4]
    r13 = [r4 + 8]
    r9 = [r4 + 12]
    r10 = [r4 + 16]
    r11 = [r4 + 20]
    r12 = [r4 + 24]
    r0 = [r4 + 28]
    [sp] = r0
    call fn_01e3ac98
    r5 = 0
    r1 = 1899968
    [r1 + 0] = r5
    [r1 + 4] = r5
    [r1 + 8] = r5
    r3 = r1 + -288
    [r3 + 0] |= 65536
    r0 = 2
    call fn_020058a2
    r2 = r1 + -432
    [r2 + 108] |= 2
    r0 = 2
    call fn_020058a2
    [r2 + 108] |= 4
    r0 = 2
    call fn_020058a2
    [r1 + 8] |= 21
    r0 = 2
    call fn_020058a2
    [r1 + 8] |= 33554432
    r0 = 2
    call fn_020058a2
    r0 = [r1 + 8]
    [r1 + 8] = r0
    r0 = 2
    call fn_020058a2
    r0 = [r1 + 8]
    [r1 + 8] = r0
    r0 = 2
    call fn_020058a2
    [r1 + 0] |= 42
    r0 = 2
    call fn_020058a2
    [r1 + 0] |= 256
    r0 = 2
    call fn_020058a2
    r0 = [r1 + 0]
    r0 &= 4294966783
    [r1 + 0] = r0
    r0 = 2
    call fn_020058a2
    [r1 + 0] |= 3072
    r0 = 2
    call fn_020058a2
    [r1 + 0] |= 65536
    r0 = 2
    call fn_020058a2
    [r1 + 0] |= 131072
    r0 = 2
    call fn_020058a2
    [r1 + 0] |= 2097152
    r0 = 2
    call fn_020058a2
    [r1 + 4] |= 128
    r0 = 2
    call fn_020058a2
    [r1 + 4] |= 64
    r0 = 2
    call fn_020058a2
    [r2 + 20] |= 2048
    r0 = [r2 + 0]
    r0 = r0 & 4294902015
    [r2 + 0] = r0
    r0 = [r2 + 0]
    [r2 + 0] = r0
    r0 = [r2 + 0]
    r0 = r0 & 4294967040
    [r2 + 0] = r0
    [r2 + 0] |= 120
    r0 = 10
    call fn_020058a2
.L_01e3ae1e:
    r0 = [r1 + 0]
    r0 &= 4294836223
    [r1 + 0] = r0
    r0 = 2
    call fn_020058a2
    [r1 + 0] |= 131072
.L_01e3ae2e:
    r0 = [r1 + 12]
    if ((r0 & 67108864) != 0) goto .L_01e3ae2e
    r5 += 1
    r0 = r5.b0 (u)
    if (r0 != 3) goto .L_01e3ae1e
    r5 = 0
    r6 = 0
.L_01e3ae40:
    r0 = [r1 + 0]
    r0 &= 4294836223
    [r1 + 0] = r0
    r0 = 2
    call fn_020058a2
    [r1 + 0] |= 131072
.L_01e3ae50:
    r0 = [r1 + 12]
    if ((r0 & 67108864) != 0) goto .L_01e3ae50
    r0 = [r1 + 16]
    r7 = [r1 + 20]
    r0 = sextra(r0, p:8, l:16)
    r5 += r0 * r0
    r0 = sextra(r7, p:8, l:16)
    r6 += 1
    r7 = r6.b0 (u)
    r5 += r0 * r0
    if (r7 != 25) goto .L_01e3ae40
    r0 = [r2 + 0]
    r0 = r0 & 4278255615
    [r2 + 0] = r0
    r0 = g_ram_4e3c
    r6 = b[r0 + 14] (u)
    r7 = [r2 + 0]
    r6 = r6 << 16
    r6 |= r7
    [r2 + 0] = r6
    r6 = [r2 + 0]
    r6 = r6 & 4294902015
    [r2 + 0] = r6
    r6 = b[r0 + 9] (u)
    r7 = b[r0 + 8] (u)
    r8 = [r2 + 0]
    r7 <= insert(r6, p:8, l:24)
    r6 = r7 << 8
    r6 = r6.l (u)
    r6 = r6 | r8
    [r2 + 0] = r6
    r6 = [r2 + 0]
    r6 = r6 & 4294967040
    [r2 + 0] = r6
    r0 = b[r0 + 6] (u)
    r6 = [r2 + 0]
    r0 |= r6
    [r2 + 0] = r0
    r0 = [r3 + 0]
    r0 &= 4294901759
    [r3 + 0] = r0
    r0 = 2
    call fn_020058a2
    r0 = [r2 + 108]
    r0 &= 4294967293
    [r2 + 108] = r0
    r0 = 2
    call fn_020058a2
    r0 = [r2 + 108]
    r0 &= 4294967291
    [r2 + 108] = r0
    r0 = 2
    call fn_020058a2
    r0 = 0
    [r1 + 0] = r0
    [r1 + 4] = r0
    [r1 + 8] = r0
    r0 = 2
    call fn_020058a2
    r0 = [r2 + 20]
    r0 &= 4294965247
    [r2 + 20] = r0
    [r4 + 0] = r14
    [r4 + 4] = r15
    [r4 + 8] = r13
    [r4 + 12] = r9
    [r4 + 16] = r10
    [r4 + 20] = r11
    [r4 + 24] = r12
    r0 = 25
    r0 = r5 / r0 (u)
    r1 = [sp]
    [r4 + 28] = r1
    sp += 4
    {pc, r15-r4} = [sp++]
#endif /* REPLACE_fn_01e3ad18 */
#ifndef REPLACE_fn_01e3af1a

/* sub_01e3af1a (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3af1a */
.globl fn_01e3af1a
.type fn_01e3af1a, @function
fn_01e3af1a:
    [--sp] = {rets, r12-r4}
    r12 = g_ram_4e55
    r9 = b[r12 + 9] (u)
    r10 = b[r12 + 7] (u)
    r11 = b[r12 + 6] (u)
    r5 = b[r12 + 4] (u)
    r7 = b[r12 + 3] (u)
    r4 = b[r12 + 2] (u)
    r1 = b[r12 + 1] (u)
    r3 = b[r12 + 0] (u)
    r8 = r0
    r0 = 20
    call fn_020058a2
    r0 = 1
    r6 = 1
    if (r3 == 0) goto .L_01e3af52
    r6 = 0
.L_01e3af52:
    r2 = 2
    if (r3 == 0) goto .L_01e3af58
    r2 = 1
.L_01e3af58:
    if (r1 == 0) goto .L_01e3af5c
    r2 = r6
.L_01e3af5c:
    r1 = 1
    if (r4 == 0) goto .L_01e3af62
    r1 = 0
.L_01e3af62:
    r1 += r2
    r2 = 1
    if (r7 == 0) goto .L_01e3af6a
    r2 = 0
.L_01e3af6a:
    r1 += r2
    r2 = 1
    if (r5 == 0) goto .L_01e3af72
    r2 = 0
.L_01e3af72:
    r1 += r2
    r2 = 1
    if (r11 == 0) goto .L_01e3af7c
    r2 = 0
.L_01e3af7c:
    r1 += r2
    r2 = 1
    if (r10 == 0) goto .L_01e3af86
    r2 = 0
.L_01e3af86:
    r1 += r2
    if (r9 == 0) goto .L_01e3af8e
    r0 = 0
.L_01e3af8e:
    r0 += r1
    if (r0 > 2) goto .L_01e3b154
    if (r8 == 0) goto .L_01e3af9e
    call fn_01e3ad18
    r5 = r0
    goto .L_01e3afa0
.L_01e3af9e:
    r5 = 0
.L_01e3afa0:
    r1 = b[r12 + 12] (u)
    r0 = b[r12 + 11] (u)
    r0 <= insert(r1, p:8, l:8)
    r7 = 1972480
    if ((r0 & 1) == 0) goto .L_01e3afda
    r0 = [r7 + 44]
    r0 = r0 & 4294960127
    [r7 + 44] = r0
    r0 = b[r12 + 0] (u)
    r1 = [r7 + 44]
    r0 = r0 & 7
    r0 = r0 << 10
    r0 |= r1
    [r7 + 44] = r0
    r1 = b[r12 + 12] (u)
    r0 = b[r12 + 11] (u)
    r0 <= insert(r1, p:8, l:8)
.L_01e3afda:
    if ((r0 & 2) == 0) goto .L_01e3b002
    r0 = [r7 + 44]
    r0 = r0 & 4294909951
    [r7 + 44] = r0
    r0 = b[r12 + 1] (u)
    r1 = [r7 + 44]
    r0 = r0 & 7
    r0 = r0 << 13
    r0 |= r1
    [r7 + 44] = r0
    r1 = b[r12 + 12] (u)
    r0 = b[r12 + 11] (u)
    r0 <= insert(r1, p:8, l:8)
.L_01e3b002:
    if ((r0 & 4) == 0) goto .L_01e3b02a
    r0 = [r7 + 44]
    r0 = r0 & 4294508543
    [r7 + 44] = r0
    r0 = b[r12 + 2] (u)
    r1 = [r7 + 44]
    r0 = r0 & 7
    r0 = r0 << 16
    r0 |= r1
    [r7 + 44] = r0
    r1 = b[r12 + 12] (u)
    r0 = b[r12 + 11] (u)
    r0 <= insert(r1, p:8, l:8)
.L_01e3b02a:
    if ((r0 & 8) == 0) goto .L_01e3b052
    r0 = [r7 + 40]
    r0 = r0 & 4177526783
    [r7 + 40] = r0
    r0 = b[r12 + 3] (u)
    r1 = [r7 + 40]
    r0 = r0 & 7
    r0 = r0 << 24
    r0 |= r1
    [r7 + 40] = r0
    r1 = b[r12 + 12] (u)
    r0 = b[r12 + 11] (u)
    r0 <= insert(r1, p:8, l:8)
.L_01e3b052:
    if ((r0 & 16) == 0) goto .L_01e3b07a
    r0 = [r7 + 32]
    r0 = r0 & 4294967267
    [r7 + 32] = r0
    r0 = b[r12 + 4] (u)
    r1 = [r7 + 32]
    r0 = r0 << 2
    r0 = r0 & 28
    r0 |= r1
    [r7 + 32] = r0
    r1 = b[r12 + 12] (u)
    r0 = b[r12 + 11] (u)
    r0 <= insert(r1, p:8, l:8)
.L_01e3b07a:
    if ((r0 & 64) == 0) goto .L_01e3b0a2
    r0 = [r7 + 16]
    r0 = r0 & 4282384383
    [r7 + 16] = r0
    r0 = b[r12 + 6] (u)
    r1 = [r7 + 16]
    r0 = r0 & 3
    r0 = r0 << 22
    r0 |= r1
    [r7 + 16] = r0
    r1 = b[r12 + 12] (u)
    r0 = b[r12 + 11] (u)
    r0 <= insert(r1, p:8, l:8)
.L_01e3b0a2:
    r1 = r0.b0 (s)
    ifs (r1 > -1) goto .L_01e3b0cc
    r0 = [r7 + 24]
    r0 = r0 & 4294852607
    [r7 + 24] = r0
    r0 = b[r12 + 7] (u)
    r1 = [r7 + 24]
    r0 = r0 & 7
    r0 = r0 << 14
    r0 |= r1
    [r7 + 24] = r0
    r1 = b[r12 + 12] (u)
    r0 = b[r12 + 11] (u)
    r0 <= insert(r1, p:8, l:8)
.L_01e3b0cc:
    if ((r0 & 512) == 0) goto .L_01e3b0e8
    r0 = [r7 + 0]
    r0 = r0 & 4280287231
    [r7 + 0] = r0
    r0 = b[r12 + 9] (u)
    r1 = [r7 + 0]
    r0 = r0 & 7
    r0 = r0 << 21
    r0 |= r1
    [r7 + 0] = r0
.L_01e3b0e8:
    if (r8 == 0) goto .L_01e3b154
    r0 = 50
    call fn_020058a2
    call fn_01e3ad18
    r0 = r5 - r0
    r1 = 4801
    ifs (r0 < r1) goto .L_01e3b132
    r0 = b[r12 + 11] (u)
    if ((r0 & 4) == 0) goto .L_01e3b132
    r0 = b[r12 + 2] (u)
.L_01e3b10a:
    r1 = r0.b0 (u)
    if (r1 > 5) goto .L_01e3b154
    r0 += 1
    b[r12 + 2] = r0
    r1 = [r7 + 44]
    r1 = r1 & 4294508543
    [r7 + 44] = r1
    r1 = [r7 + 44]
    r2 = r0 & 7
    r2 = r2 << 16
    r1 |= r2
    [r7 + 44] = r1
    r1 = b[r12 + 11] (u)
    if ((r1 & 4) != 0) goto .L_01e3b10a
.L_01e3b132:
    r0 = b[r12 + 2] (u)
    if (r0 > 5) goto .L_01e3b154
    r1 = [r7 + 44]
    r1 = r1 & 4294508543
    [r7 + 44] = r1
    r0 += 1
    b[r12 + 2] = r0
    r1 = [r7 + 44]
    r0 = r0 & 7
    r0 = r0 << 16
    r0 |= r1
    [r7 + 44] = r0
.L_01e3b154:
    {pc, r12-r4} = [sp++]
#endif /* REPLACE_fn_01e3af1a */
#ifndef REPLACE_fn_01e3b156

/* sub_01e3b156 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3b156 */
.globl fn_01e3b156
.type fn_01e3b156, @function
fn_01e3b156:
    [--sp] = rets
    call fn_01e3aa66
    r0 = 1972480
    r1 = [r0 + 0]
    r2 = -1985
    r1 &= r2
    [r0 + 0] = r1
    r1 = [r0 + 0]
    r2 = 960
    r1 |= r2
    [r0 + 0] = r1
    r1 = [r0 + 24]
    r2 = 2097151
    r1 &= r2
    [r0 + 24] = r1
    [r0 + 24] |= 132120576
    r1 = [r0 + 8]
    r2 = -449
    r1 &= r2
    [r0 + 8] = r1
    r1 = [r0 + 4]
    r1 = r1 & 4294905855
    [r0 + 4] = r1
    r1 = [r0 + 12]
    r2 = 4292969471
    r1 &= r2
    [r0 + 12] = r1
    r1 = [r0 + 8]
    r2 = 448
    r1 |= r2
    [r0 + 8] = r1
    [r0 + 4] |= 20480
    r1 = [r0 + 12]
    r2 = 1408000
    r1 |= r2
    [r0 + 12] = r1
    [r0 + 16] |= 5
    [r0 + 16] |= 65536
    [r0 + 4] |= 2048
    [r0 + 8] |= 1
    [r0 + 0] |= 786432
    [r0 + 4] |= 1
    [r0 + 20] |= 13
    r1 = [r0 + 20]
    r2 = g_ram_c080
    r1 |= r2
    [r0 + 20] = r1
    [r0 + 24] |= 1048576
    pc = [sp++]
#endif /* REPLACE_fn_01e3b156 */
#ifndef REPLACE_fn_01e3b1ea

/* sub_01e3b1ea (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3b1ea */
.globl fn_01e3b1ea
.type fn_01e3b1ea, @function
fn_01e3b1ea:
    [--sp] = {rets, r7-r4}
    r7 = 1972480
    r1 = [r7 + 0]
    r4 = r0
    r0 = r1 & 4294952959
    [r7 + 0] = r0
    call fn_01e13d80
    r0 = 13
    call fn_01e0028e
    r5 = 0
    r6 = r7 + 6144
    r0 = 0
.L_01e3b20e:
    r1 = [r6 + 0]
    r1 = r1.b0 (s)
    ifs (r1 > -1) goto .L_01e3b20e
    r1 = [r6 + 4]
    [r6 + 0] |= 64
    r0 += 1
    r5 += r1
    if (r0 != 10) goto .L_01e3b20e
    r0 = [r7 + 0]
    r1 = r4 & 7
    r0 = r0 & 4294952959
    r0 <= insert(r1, p:11, l:3)
    [r7 + 0] = r0
    r0 = 200
    call fn_020058a2
    r0 = 15
    call fn_01e0028e
    r0 = 0
    r1 = 0
.L_01e3b244:
    r2 = [r6 + 0]
    r2 = r2.b0 (s)
    ifs (r2 > -1) goto .L_01e3b244
    r2 = [r6 + 4]
    [r6 + 0] |= 64
    r1 += 1
    r0 += r2
    if (r1 != 10) goto .L_01e3b244
    .byte 0xc1, 0xff, 0x00, 0x08, 0x00, 0x00 /* exact-enc: r1 = 2048 */
    r1 = h[r1 + 30] (u)
    r2 = 10
    r3 = r5 / r2 (u)
    r0 = r0 / r2 (u)
    r1 = uextra(r1, p:4, l:5)
    r1 = r1 * 3
    r1 = r1 + 801
    r0 = r1 * r0
    r0 = r0 / r3 (u)
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e3b1ea */
#ifndef REPLACE_fn_01e3b280

/* sub_01e3b280 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3b280 */
.globl fn_01e3b280
.type fn_01e3b280, @function
fn_01e3b280:
    [--sp] = {rets, r12-r4}
    r4 = 0
    r12 = 1899692
    [r12 + 0] = r4
    r6 = ro_01e3a200
    r7 = 79
    r8 = ro_01e3a34c
    r9 = 524580
    r10 = r9 + 1048576
    r11 = 8388607
.L_01e3b2ac:
    r5 = b[r4+r8] (u)
    r0 = r7.b0 (u)
    call fn_01e3ab24
    r1 = [r6 ++= 4]
    r2 = r1 - 4194304
    r0 = r0 << 12
    if (r2 < 8388608) goto .L_01e3b2ce
    r0 = r0 | r9
    [r12 + 4] = r0
    goto .L_01e3b2e6
.L_01e3b2ce:
    r0 = r0 | r10
    [r12 + 4] = r0
    ifs (r1 > r11) goto .L_01e3b2e2
    r1 = r1 + 8388608
    r5 += -1
    goto .L_01e3b2e6
.L_01e3b2e2:
    r1 = r1 - 8388608
.L_01e3b2e6:
    r0 = r1 >>> 4
    r1 = r5 << 20
    r0 |= r1
    [r12 + 4] = r0
    r4 += 1
    r7 += 1
    if (r4 != 81) goto .L_01e3b2ac
    {pc, r12-r4} = [sp++]
#endif /* REPLACE_fn_01e3b280 */
#ifndef REPLACE_fn_01e3b2fa

/* sub_01e3b2fa (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3b2fa */
.globl fn_01e3b2fa
.type fn_01e3b2fa, @function
fn_01e3b2fa:
    [--sp] = {rets, r15-r4}
    sp += -316
    call fn_01e3cb7a
    r0 = 1
    r13 = 2040064
    [r13 + 256] = r0
    r12 = g_ram_1148
    r8 = 0
    b[r12 + 15] = r8
    r0 = 24
    b[r12 + 6] = r0
    r0 = 10
    b[r12 + 7] = r0
    r0 = 1966096
    r1 = [r0 + 0]
    r1 = r1 & 4294918143
    r1 |= 16384
    [r0 + 0] = r1
    r0 = 240
    call fn_020058a2
    [r13 + 0] |= 128
    r0 = [r13 + 0]
    r0 = r0 & 4292935679
    r0 = r0 | 786432
    [r13 + 0] = r0
    r0 = b[r12 + 6] (u)
    r0 = r0 * 10
    call fn_020058a2
    [r13 + 0] |= 1
    r0 = b[r12 + 6] (u)
    r0 = r0 * 10
    call fn_020058a2
    r5 = 1899520
    [r5 + 64] |= 1024
    r15 = 1972480
    [r15 + 80] = r8
    [r15 + 84] = 128
    [r5 + 80] |= 64
    r6 = r5 + 152
    r0 = [r6 + 4]
    r0 = r0 & 4294967264
    [r6 + 4] = r0
    [r6 + 4] |= 8
    r0 = [r6 + 0]
    r0 = r0 & 4294967040
    [r6 + 0] = r0
    [r6 + 0] |= 50
    r0 = [r6 + 0]
    r0 = r0 & 4278255615
    [r6 + 0] = r0
    [r6 + 0] |= 3276800
    r0 = [r6 + 0]
    r0 = r0 & 4294902015
    [r6 + 0] = r0
    [r6 + 0] |= 2048
    r0 = [r6 + 0]
    r0 = r0 & 16777215
    [r6 + 0] = r0
    r0 = [r6 + 0]
    [r6 + 0] = r0
    r0 = [r6 + 4]
    r0 = r0 & 4278255615
    [r6 + 4] = r0
    [r6 + 4] |= 3276800
    r0 = [r6 + 4]
    r0 = r0 & 16777215
    [r6 + 4] = r0
    [r6 + 4] |= 838860800
    r0 = 10
    call fn_020058a2
    r0 = [r6 + 8]
    r0 = r0 & 4294967040
    [r6 + 8] = r0
    [r6 + 8] |= 10
    r0 = [r6 + 8]
    r0 = r0 & 4294902015
    [r6 + 8] = r0
    [r6 + 8] |= 2560
    [r5 + 72] = 185
    r0 = 218091844
    [r5 + 0] = r0
    r0 = 1845509342
    [r5 + 4] = r0
    r0 = 839909376
    [r5 + 8] = r0
    [r5 + 12] = 2155905152
    r0 = 30840
    [r5 + 16] = r0
    r0 = 603717887
    [r5 + 20] = r0
    [r5 + 24] = r8
    [r5 + 28] = r8
    r0 = 911562039
    [r5 + 32] = r0
    r0 = 2087551040
    [r5 + 36] = r0
    r0 = 101042208
    [r5 + 40] = r0
    r0 = 52428984
    [r5 + 44] = r0
    r0 = 1369564
    r14 = r5 + 448
    [r14 + 36] = r0
    r0 = 524352
    [r14 + 40] = r0
    r0 = r13 + 57344
    [r14 + 44] = r0
    r0 = 8389632
    [r14 + 48] = r0
    r0 = 1327136
    [r14 + 52] = r0
    r0 = 4141055
    [r14 + 56] = r0
    r0 = [r5 + 40]
    r0 &= 4026531839
    [r5 + 40] = r0
    r0 = [r5 + 40]
    r0 &= 3758096383
    [r5 + 40] = r0
    call fn_01e3aa66
    r0 = [r15 + 44]
    r0 = r0 & 268435455
    [r15 + 44] = r0
    [r15 + 44] |= 1073741824
    r0 = 14504530
    [r15 + 48] = r0
    r0 = 106615
    [r15 + 52] = r0
    [r15 + 40] |= 134217728
    r0 = [r15 + 84]
    r1 = -1921
    r0 &= r1
    [r15 + 84] = r0
    [r15 + 84] |= 128
    r0 = [r15 + 52]
    r0 = r0 & 4294967040
    [r15 + 52] = r0
    [r15 + 52] |= 74
    r10 = 7
    r11 = 65535
.globl L_code_01e3b4f4
L_code_01e3b4f4:
    r3 = 0
    r9 = r8
    r4 = r8
.L_01e3b4fa:
    r7 = r3 + -1
.L_01e3b4fe:
    r0 = [r15 + 48]
    r0 = r0 & 4261675007
    r3 = r7.l (u)
    [r15 + 48] = r0
    r0 = r10
    if (r3 == r11) goto .L_01e3b51c
    r0 = -7
    if ((r7 & r11) == 0) goto .L_01e3b51a
    r0 = 8
.L_01e3b51a:
    r0 += r10
.L_01e3b51c:
    r1 = [r15 + 48]
    r0 = r0 << 18
    r0 = r0 & 33292288
    r0 |= r1
    [r15 + 48] = r0
    r0 = [r15 + 40]
    r0 &= 4294967291
    [r15 + 40] = r0
    r0 = b[r12 + 6] (u)
    r0 = r0 * 5
    call fn_020058a2
    [r15 + 40] |= 4
    r0 = b[r12 + 6] (u)
    r0 = r0 * 60
    call fn_020058a2
    r0 = [r15 + 120]
    r1 = [r15 + 120]
    r2 = [r15 + 120]
    r0 |= r1
    r0 |= r2
    r0 = uextra(r0, p:1, l:2)
    if (r3 == r11) goto .L_01e3b582
    if ((r7 & r11) == 0) goto .L_01e3b570
    r9 = r0
.L_01e3b570:
    if ((r7 & r11) == 0) goto .L_01e3b576
    r0 = r4
.L_01e3b576:
    r7 += 1
    r1 = r7.l (u)
    r4 = r0
    if (r1 != 2) goto .L_01e3b4fe
    goto fn_01e3b588
.L_01e3b582:
    r3 = 1
    r8 = r0
    goto .L_01e3b4fa
#endif /* REPLACE_fn_01e3b2fa */
#ifndef REPLACE_fn_01e3b588

/* sub_01e3b588 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3b588 */
.globl fn_01e3b588
.type fn_01e3b588, @function
fn_01e3b588:
    r3 = r8.l (u)
    r1 = r9.l (u)
    if (r1 != r3) goto .L_01e3b5a6
    r1 = r0.l (u)
    r0 = r10
    if (r1 != r3) goto .L_01e3b5a8
    r10 = r0 + 16
    r0 = r8
    if (r10 < 120) goto L_code_01e3b4f4
    goto .L_01e3b5a8
.L_01e3b5a6:
    r0 = r10
.L_01e3b5a8:
    r0 = r0 | 15
    b[r12 + 50] = r0
    r8 = 74
    r1 = 0
    r2 = 74
    goto .L_01e3b5be
.L_01e3b5b8:
    r0 = b[r12 + 50] (u)
    r8 = r4
.L_01e3b5be:
    r4 = [r15 + 48]
    r4 = r4 & 4261675007
    [r15 + 48] = r4
    r4 = [r15 + 48]
    r0 = r0 - r1
    r0 = r0 << 18
    r0 = r0 & 33292288
    r0 |= r4
    [r15 + 48] = r0
    r4 = r2
.L_01e3b5de:
    r0 = [r15 + 52]
    r0 = r0 & 4294967040
    [r15 + 52] = r0
    r0 = [r15 + 52]
    r7 = r4.b0 (u)
    r0 |= r7
    [r15 + 52] = r0
    r0 = [r15 + 40]
    r0 &= 4294967291
    [r15 + 40] = r0
    r0 = b[r12 + 6] (u)
    r0 = r0 * 5
    call fn_020058a2
    [r15 + 40] |= 4
    r0 = b[r12 + 6] (u)
    r0 = r0 * 60
    call fn_020058a2
    r0 = [r15 + 120]
    r7 = [r15 + 120]
    r3 = [r15 + 120]
    r0 |= r7
    r0 |= r3
    r0 = uextra(r0, p:1, l:2)
    if (r0 == 1) goto .L_01e3b652
    if (r0 == 2) goto .L_01e3b642
    r4 += 1
    r0 = r4.b0 (u)
    if (r0 <= 167) goto .L_01e3b5de
    goto .L_01e3b650
.L_01e3b642:
    r0 = r4 + 1
    r3 = r0.b0 (u)
    r2 = r4
    r4 = r0
    if (r3 <= 167) goto .L_01e3b5de
    r2 = 167
.L_01e3b650:
    r4 = 167
.L_01e3b652:
    r0 = r1 + r12
    r3 = r2.b0 (u)
    r7 = r8.b0 (u)
    r3 += r7
    r3 += 3
    r3 = r3 >> 1
    r1 += 1
    b[r0 + 19] = r3
    if (r1 != 31) goto .L_01e3b5b8
    r0 = [r15 + 52]
    r0 = r0 & 4294967040
    [r15 + 52] = r0
    [r15 + 52] |= 155
    r0 = 155
    call fn_01e3ab24
    r1 = [r15 + 48]
    r1 = r1 & 4261675007
    [r15 + 48] = r1
    r1 = [r15 + 48]
    r2 = r0 << 18
    r2 = r2 & 33292288
    r1 |= r2
    [r15 + 48] = r1
    r1 = [r15 + 40]
    r1 &= 4160749567
    [r15 + 40] = r1
    r0 &= 4294967167
    r1 = r11 + 18003
    r1 <= insert(r0, p:18, l:7)
    [r15 + 48] = r1
    r0 = 54124663
    [r15 + 52] = r0
    [r15 + 56] &= 4278190080
    r0 = [r15 + 56]
    r1 = 2446677
    r0 |= r1
    [r15 + 56] = r0
    [r15 + 40] |= 1
    r0 = b[r12 + 6] (u)
    r0 = r0 * 150
    call fn_020058a2
    [r15 + 52] |= 2147483648
    r0 = b[r12 + 6] (u)
    r0 = r0 * 10
    call fn_020058a2
    [r15 + 40] |= 4
    call fn_01e3ab52
    r1 = sp + 19
    r0 = 93
    r2 = 37
    call fn_01e353b8
    r0 = r0.b0 (u)
    r7 = g_ram_4e3c
    r8 = g_ram_4e55
    if (r0 != 37) goto fn_01e3b74a
    r4 = sp + 19
    r2 = 24
    r0 = r7
    r1 = r4
    call rom_memcpy
    r1 = r4 + 24
    r2 = 13
    r0 = r8
    call rom_memcpy
    r0 = b[r7 + 1] (u)
    r1 = b[r7 + 0] (u)
    r1 <= insert(r0, p:8, l:8)
    r0 = 4098
    if (r1 != r0) goto fn_01e3b74a
    call fn_01e3abac
    r0 = 0
    call fn_01e3af1a
    goto L_code_01e3c738
#endif /* REPLACE_fn_01e3b588 */
#ifndef REPLACE_fn_01e3b74a

/* sub_01e3b74a (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3b74a */
.globl fn_01e3b74a
.type fn_01e3b74a, @function
fn_01e3b74a:
    r0 = 16
    b[r7 + 1] = r0
    r0 = 2
    b[r7 + 0] = r0
    call fn_01e3ac98
    r1 = 0
    [r14 + 8] = r1
    r0 = 2
    call fn_020058a2
    [r14 + 4] = r1
    r0 = 2
    call fn_020058a2
    [r14 + 0] = r1
    r0 = 2
    call fn_020058a2
    [r6 + 8] |= 65536
    r0 = 2
    call fn_020058a2
    [r5 + 124] |= 2
    r0 = 2
    call fn_020058a2
    [r5 + 124] |= 4
    r0 = 2
    call fn_020058a2
    [r14 + 8] |= 32
    r0 = 2
    call fn_020058a2
    [r14 + 8] |= 33554432
    r0 = 2
    call fn_020058a2
    r0 = 2
    call fn_020058a2
    r0 = 2
    call fn_020058a2
    [r14 + 0] |= 32
    r0 = 2
    call fn_020058a2
    [r14 + 0] |= 256
    r0 = 2
    call fn_020058a2
    r0 = [r14 + 0]
    r0 &= 4294966783
    [r14 + 0] = r0
    r0 = 2
    call fn_020058a2
    [r14 + 0] |= 3072
    r0 = 2
    call fn_020058a2
    [r14 + 0] |= 65536
    r0 = 2
    call fn_020058a2
    [r14 + 0] |= 131072
    r0 = 2
    call fn_020058a2
    [r14 + 0] |= 2097152
    r0 = 2
    call fn_020058a2
    [r14 + 4] |= 128
    r0 = 2
    call fn_020058a2
    [r14 + 4] |= 64
    r0 = 2
    call fn_020058a2
    [r5 + 36] |= 2048
    r0 = [r14 + 0]
    r0 &= 4294836223
    [r14 + 0] = r0
    r0 = 5
    call fn_020058a2
    [r14 + 0] |= 131072
.L_01e3b82c:
    r0 = [r14 + 12]
    if ((r0 & 67108864) != 0) goto .L_01e3b82c
    r0 = 0
    [sp+12] = r0
    r3 = -1
    r15 = 3
    r13 = -1024
    r9 = 1023
    r11 = 4293919743
    r12 = r13 + 1048576
    r10 = 0
.L_01e3b850:
    r1 = -100
    r2 = r3
    r7 = r0
.L_01e3b858:
    r4 = r15.b0 (u)
    if (r4 > 3) goto .L_01e3b8a8
    tbb [r4]
.Ljtbl_01e3b862:
    .byte (.L_01e3b866 - .Ljtbl_01e3b862) / 2
    .byte (.L_01e3b878 - .Ljtbl_01e3b862) / 2
    .byte (.L_01e3b866 - .Ljtbl_01e3b862) / 2
    .byte (.L_01e3b88c - .Ljtbl_01e3b862) / 2
.L_01e3b866:
    r0 = [r5 + 8]
    r0 = r0 & r13
    [r5 + 8] = r0
    r0 = [r5 + 8]
    r3 = r1 & r9
    r0 |= r3
    goto .L_01e3b8a6
.L_01e3b878:
    r0 = [r5 + 8]
    r0 = r0 & r11
    [r5 + 8] = r0
    r0 = [r5 + 8]
    r3 = r1 << 10
    r3 = r3 & r12
    r0 |= r3
    goto .L_01e3b8a6
.L_01e3b88c:
    r0 = [r5 + 8]
    r0 = r0 & r11
    [r5 + 8] = r0
    r0 = [r5 + 8]
    r3 = r1 << 10
    r3 = r3 & r12
    r0 |= r3
    [r5 + 8] = r0
    r0 = [r5 + 8]
    r0 = r0 & r13
.L_01e3b8a6:
    [r5 + 8] = r0
.L_01e3b8a8:
    r0 = [r14 + 0]
    r0 &= 4294836223
    [r14 + 0] = r0
    r0 = 5
    call fn_020058a2
    [r14 + 0] |= 131072
.L_01e3b8bc:
    r0 = [r14 + 12]
    if ((r0 & 67108864) != 0) goto .L_01e3b8bc
    r0 = [r14 + 16]
    r3 = [r14 + 20]
    r8 = sextra(r3, p:8, l:16)
    r0 = sextra(r0, p:8, l:16)
    r3 = r0 * r0
    r3 += r8 * r8
    r0 = r1
    if (r3 < r2) goto .L_01e3b8e2
    r0 = r7
.L_01e3b8e2:
    if (r3 < r2) goto .L_01e3b8e8
    r3 = r2
.L_01e3b8e8:
    r1 += 1
    r2 = r3
    r7 = r0
    if (r1 != 100) goto .L_01e3b858
    if (r4 > 3) goto .L_01e3b924
    tbb [r4]
.Ljtbl_01e3b8f8:
    .byte (.L_01e3b8fc - .Ljtbl_01e3b8f8) / 2
    .byte (.L_01e3b90c - .Ljtbl_01e3b8f8) / 2
    .byte (.L_01e3b8fc - .Ljtbl_01e3b8f8) / 2
    .byte (.L_01e3b90c - .Ljtbl_01e3b8f8) / 2
.L_01e3b8fc:
    r1 = [r5 + 8]
    r1 = r1 & r13
    [r5 + 8] = r1
    r1 = r0 & r9
    r10 = r0
    goto .L_01e3b91c
.L_01e3b90c:
    r1 = [r5 + 8]
    r1 = r1 & r11
    [r5 + 8] = r1
    r1 = r0 << 10
    r1 = r1 & r12
    [sp+12] = r0
.L_01e3b91c:
    r2 = [r5 + 8]
    r1 |= r2
    [r5 + 8] = r1
    r3 = -1
.L_01e3b924:
    r1 = r15 + -1
    r15 = r1.b0 (s)
    ifs (r15 > -1) goto .L_01e3b850
    r11 = g_ram_4e3c
    b[r11 + 2] = r10
    r0 = r10 >> 8
    b[r11 + 3] = r0
    r1 = [sp+12]
    r0 = r1 >> 8
    b[r11 + 5] = r0
    b[r11 + 4] = r1
    r0 = [r6 + 8]
    r0 &= 4294901759
    [r6 + 8] = r0
    r0 = 2
    call fn_020058a2
    r0 = [r5 + 124]
    r0 &= 4294967293
    [r5 + 124] = r0
    r0 = 2
    call fn_020058a2
    r0 = [r5 + 124]
    r0 &= 4294967291
    [r5 + 124] = r0
    r0 = 2
    call fn_020058a2
    r4 = 0
    [r14 + 0] = r4
    [r14 + 4] = r4
    [r14 + 8] = r4
    r0 = 2
    call fn_020058a2
    r0 = [r5 + 36]
    r0 &= 4294965247
    [r5 + 36] = r0
    call fn_01e3ac98
    [r14 + 0] = r4
    [r14 + 4] = r4
    [r14 + 8] = r4
    [r6 + 8] |= 65536
    r0 = 2
    call fn_020058a2
    [r5 + 124] |= 2
    r0 = 2
    call fn_020058a2
    [r5 + 124] |= 4
    r0 = 2
    call fn_020058a2
    [r14 + 8] |= 21
    r0 = 2
    call fn_020058a2
    [r14 + 8] |= 33554432
    r0 = 2
    call fn_020058a2
    r0 = [r14 + 8]
    [r14 + 8] = r0
    r0 = 2
    call fn_020058a2
    r0 = [r14 + 8]
    [r14 + 8] = r0
    r0 = 2
    call fn_020058a2
    [r14 + 0] |= 42
    r0 = 2
    call fn_020058a2
    [r14 + 0] |= 256
    r0 = 2
    call fn_020058a2
    r0 = [r14 + 0]
    r0 &= 4294966783
    [r14 + 0] = r0
    r0 = 2
    call fn_020058a2
    [r14 + 0] |= 3072
    r0 = 2
    call fn_020058a2
    [r14 + 0] |= 65536
    r0 = 2
    call fn_020058a2
    [r14 + 0] |= 131072
    r0 = 2
    call fn_020058a2
    [r14 + 0] |= 2097152
    r0 = 2
    call fn_020058a2
    [r14 + 4] |= 128
    r0 = 2
    call fn_020058a2
    [r14 + 4] |= 64
    r0 = 2
    call fn_020058a2
    [r5 + 36] |= 2048
    r0 = [r5 + 16]
    r0 = r0 & 4294902015
    [r5 + 16] = r0
    [r5 + 16] |= 16384
    r0 = [r14 + 0]
    r0 &= 4294836223
    [r14 + 0] = r0
    r0 = 2
    call fn_020058a2
    [r14 + 0] |= 131072
.L_01e3ba6c:
    r0 = [r14 + 12]
    if ((r0 & 67108864) != 0) goto .L_01e3ba6c
    r0 = [r5 + 16]
    r0 = r0 & 4294967040
    [r5 + 16] = r0
    r8 = 0
    r3 = -1
    r2 = 30
    r10 = 1972480
.L_01e3ba88:
    r0 = [r5 + 16]
    r0 |= r2
    [r5 + 16] = r0
    r0 = [r14 + 0]
    r4 = r8
    r0 &= 4294836223
    [r14 + 0] = r0
    r0 = 2
    call fn_020058a2
    [r14 + 0] |= 131072
.L_01e3baa4:
    r0 = [r14 + 12]
    if ((r0 & 67108864) != 0) goto .L_01e3baa4
    r0 = [r14 + 16]
    r1 = [r14 + 20]
    r7 = [r5 + 16]
    r7 = r7 & 4294967040
    r1 = sextra(r1, p:8, l:16)
    r0 = sextra(r0, p:8, l:16)
    r0 = r0 * r0
    r0 += r1 * r1
    [r5 + 16] = r7
    r8 = r2
    if (r0 < r3) goto .L_01e3bad2
    r8 = r4
.L_01e3bad2:
    if (r0 < r3) goto .L_01e3bad8
    r0 = r3
.L_01e3bad8:
    r2 += 1
    r3 = r0
    if (r2 != 90) goto .L_01e3ba88
    r0 = [r5 + 16]
    r2 = r8.b0 (u)
    r0 |= r2
    [r5 + 16] = r0
    r0 = r8 >> 8
    b[r11 + 7] = r0
    b[r11 + 6] = r8
    r0 = [r5 + 16]
    r0 = r0 & 4278255615
    [r5 + 16] = r0
    r0 = [r5 + 16]
    [r5 + 16] = r0
    r0 = [r5 + 16]
    r0 = r0 & 4278255615
    [r5 + 16] = r0
    r3 = -1
    r2 = 65506
    r0 = r8
.L_01e3bb14:
    r4 = [r5 + 16]
    r7 = r2.b0 (u)
    r7 = r7 << 16
    r4 |= r7
    [r5 + 16] = r4
    r7 = [r14 + 0]
    r9 = r0
    r0 = r7 & 4294836223
    [r14 + 0] = r0
    r0 = 2
    call fn_020058a2
    [r14 + 0] |= 131072
.L_01e3bb36:
    r0 = [r14 + 12]
    if ((r0 & 67108864) != 0) goto .L_01e3bb36
    r0 = [r14 + 16]
    r7 = [r14 + 20]
    r1 = [r5 + 16]
    r1 = r1 & 4278255615
    r4 = sextra(r7, p:8, l:16)
    r0 = sextra(r0, p:8, l:16)
    r7 = r0 * r0
    r7 += r4 * r4
    [r5 + 16] = r1
    r0 = r2
    if (r7 < r3) goto .L_01e3bb64
    r0 = r9
.L_01e3bb64:
    if (r7 < r3) goto .L_01e3bb6a
    r7 = r3
.L_01e3bb6a:
    r2 += 1
    r1 = r2.l (u)
    r3 = r7
    if (r1 != 30) goto .L_01e3bb14
    r1 = [r5 + 16]
    r2 = r0 << 16
    r2 = r2 + 16711680
    r2 = r2 & 16711680
    r1 |= r2
    r2 = r8.l (u)
    [r5 + 16] = r1
    if (r2 > 63) goto .L_01e3bb94
    r1 = 64
    r1 = r1 / r2 (u)
    goto .L_01e3bb98
.L_01e3bb94:
    r1 = uextra(r8, p:6, l:10)
.L_01e3bb98:
    r1 = r1 * 10
    r2 = r1.l (u)
    r1 = 1200
    r1 = r1 / r2 (u)
    r3 = -10
    r7 = r1 * r3
    r4 = 10
    r7 += r1 * r4
    ifs (r7 < 5) goto .L_01e3bbc0
    r1 = r1 * 10
    r1 += 10
    r1 = r1.l (u)
    r1 = r1 / r4 (u)
.L_01e3bbc0:
    r7 = 1500
    r2 = r7 / r2 (u)
    r3 = r2 * r3
    r3 += r2 * r4
    ifs (r3 < 5) goto .L_01e3bbe0
    r2 = r2 * 10
    r2 += 10
    r2 = r2.l (u)
    r3 = 10
    r2 = r2 / r3 (u)
.L_01e3bbe0:
    b[r11 + 14] = r0
    r0 = r0 >> 8
    b[r11 + 15] = r0
    r0 = [r5 + 16]
    r0 = r0 & 4294902015
    [r5 + 16] = r0
    [r5 + 16] |= 30720
    r0 = [r5 + 16]
    r0 = r0 & 4294967040
    [r5 + 16] = r0
    r0 = [r5 + 16]
    r3 = r1.b0 (u)
    r0 |= r3
    [r5 + 16] = r0
    r4 = 0
    b[r11 + 9] = r4
    r0 = 120
    b[r11 + 8] = r0
    r0 = r1 >> 8
    b[r11 + 7] = r0
    b[r11 + 6] = r1
    b[r11 + 13] = r4
    r0 = 150
    b[r11 + 12] = r0
    r0 = r2 >> 8
    b[r11 + 11] = r0
    b[r11 + 10] = r2
    r0 = [r6 + 8]
    r0 &= 4294901759
    [r6 + 8] = r0
    r0 = 2
    call fn_020058a2
    r0 = [r5 + 124]
    r0 &= 4294967293
    [r5 + 124] = r0
    r0 = 2
    call fn_020058a2
    r0 = [r5 + 124]
    r0 &= 4294967291
    [r5 + 124] = r0
    r0 = 2
    call fn_020058a2
    [r14 + 0] = r4
    [r14 + 4] = r4
    [r14 + 8] = r4
    r0 = 2
    call fn_020058a2
    r0 = [r5 + 36]
    r0 &= 4294965247
    [r5 + 36] = r0
    call fn_01e3b156
    r0 = [r10 + 8]
    r1 = -449
    r0 &= r1
    [r10 + 8] = r0
    r0 = [r10 + 8]
    r1 = 448
    r0 |= r1
    [r10 + 8] = r0
    r0 = [r10 + 12]
    r0 = r0 & 4293001215
    [r10 + 12] = r0
    [r10 + 12] |= 1376256
    r0 = [r10 + 4]
    r0 &= 4294965247
    [r10 + 4] = r0
    [r10 + 8] |= 1
    r0 = [r10 + 4]
    r0 &= 4294967294
    [r10 + 4] = r0
    [r5 + 124] |= 2
    [r6 + 8] |= 65536
    [r5 + 124] |= 16
    r0 = [r5 + 36]
    [r5 + 36] = r0
    r0 = [r5 + 0]
    r0 = r0 & 4093640703
    [r5 + 0] = r0
    r0 = sp + 56
    [r6 + 36] = r0
    r1 = 0
    r2 = 256
    call rom_memset
    r0 = [r10 + 8]
    r0 = r0 & 4261543935
    [r10 + 8] = r0
    r0 = [r10 + 8]
    [r10 + 8] = r0
    r0 = [r10 + 12]
    r0 = r0 & 4294967040
    [r10 + 12] = r0
    r0 = [r10 + 12]
    [r10 + 12] = r0
    r0 = [r10 + 12]
    r0 &= 4294966783
    [r10 + 12] = r0
    [r10 + 12] |= 512
.L_01e3bd10:
    [r6 + 32] = 4194304
.L_01e3bd14:
    r0 = [r6 + 32]
    r0 = r0 >> 16
    if (r0 != 0) goto .L_01e3bd14
    r4 += 1
    r0 = r4.l (u)
    if (r0 != 20) goto .L_01e3bd10
    r0 = sp + 56
    r0 = r0 + 252
    [sp+4] = r0
    r0 = 0
    r2 = 4088
    r3 = r2 + 8
    r1 = 0
    [sp+12] = r1
    [sp] = r1
.L_01e3bd38:
    [sp+8] = r0
    r11 = r0 | 4194304
    r9 = r10
    r0 = 0
    r12 = 0
.L_01e3bd44:
    r8 = r0
    r0 = 0
.L_01e3bd48:
    [r6 + 32] = r11
.L_01e3bd4c:
    r1 = [r6 + 32]
    r1 = r1 >> 16
    if (r1 != 0) goto .L_01e3bd4c
    r0 += 1
    r1 = r0.l (u)
    if (r1 != 2) goto .L_01e3bd48
    r1 = 0
    r0 = 63
    r7 = [sp+4]
.L_01e3bd60:
    r4 = [r7 ++= -4]
    r5 = r4 << 16
    r5 = r5 >>> 3
    r5 += r1 * r2
    r1 = r5 / r3 (s)
    r4 = r4 >>> 16
    r15 = r4 << 13
    r15 += r1 * r2
    r0 += -1
    r1 = r15 / r3 (s)
    ifs (r0 > 0) goto .L_01e3bd60
    r0 = 524288
    r10 = r15 / r0 (s)
    r13 = 0 - r10
    r1 = r13
    r0 = 4294443009
    ifs (r15 < r0) goto .L_01e3bd9e
    r1 = r10
.L_01e3bd9e:
    r7 = 2
    ifs (r1 > 60) goto .L_01e3bda6
    r7 = 1
.L_01e3bda6:
    r0 = 4
    ifs (r1 > 120) goto .L_01e3bdae
    r0 = r7
.L_01e3bdae:
    r1 = [sp+8]
    if (r1 == 0) goto .L_01e3bde4
    r4 = 1972480
    r1 = [r4 + 12]
    r7 = r1 & 4294967039
    r1 |= 256
    r5 = 4294443009
    ifs (r15 < r5) goto .L_01e3bdcc
    r1 = r7
.L_01e3bdcc:
    [r4 + 12] = r1
    r1 = [r4 + 12]
    r1 = r1 & 4294967040
    [r4 + 12] = r1
    r1 = [sp+12]
    r1 = r1.l (u)
    r1 += r0
    r0 = 0
    [sp+12] = r1
    r7 = r4 + 12
    goto .L_01e3be14
.L_01e3bde4:
    r4 = 1972480
    r1 = [r4 + 8]
    r7 = r1 & 4261412863
    r1 |= 33554432
    r5 = 4294443009
    ifs (r15 < r5) goto .L_01e3bdfe
    r1 = r7
.L_01e3bdfe:
    [r4 + 8] = r1
    r1 = [r4 + 8]
    r1 = r1 & 4261543935
    [r4 + 8] = r1
    r1 = [sp]
    r1 = r1.l (u)
    r1 += r0
    r0 = 17
    [sp] = r1
    r7 = r4 + 8
.L_01e3be14:
    r4 = [r7 + 0]
    r1 = r1.b0 (u)
    r0 = r1 << r0
    r0 |= r4
    [r7 + 0] = r0
    r1 = r10
    r0 = r5 + -1
    ifs (r15 > r0) goto .L_01e3be2c
    r1 = r13
.L_01e3be2c:
    r0 = 1
    ifs (r1 < 26) goto .L_01e3be34
    r0 = 0
.L_01e3be34:
    r1 = r10 * r9
    r1 = r1 >> 31
    r1 = r1 & r12
    r0 |= r1
    r15 = 1972480
    if (r0 != 0) goto .L_01e3be80
    r0 = r8 + 1
    r12 = 1
    r9 = r10
    r1 = 3001
    ifs (r8 < r1) goto .L_01e3bd44
    r0 = [r15 + 8]
    r0 = r0 & 4261543935
    [r15 + 8] = r0
    r0 = [r15 + 8]
    [r15 + 8] = r0
    r0 = [r15 + 12]
    r0 = r0 & 4294967040
    [r15 + 12] = r0
    r0 = [r15 + 12]
    [r15 + 12] = r0
.L_01e3be80:
    r0 = [sp+8]
    r0 += 1
    if (r0 != 2) goto .L_01e3bd38
    r11 = g_ram_4e3c
    r0 = [sp]
    b[r11 + 16] = r0
    r0 = r0 >> 8
    b[r11 + 17] = r0
    r1 = [sp+12]
    r0 = r1 >> 8
    b[r11 + 19] = r0
    b[r11 + 18] = r1
    r5 = r6 + -152
    r0 = [r5 + 124]
    r0 &= 4294967293
    [r5 + 124] = r0
    r0 = [r6 + 8]
    r0 &= 4294901759
    [r6 + 8] = r0
    r0 = [r5 + 124]
    r0 &= 4294967279
    [r5 + 124] = r0
    [r5 + 0] |= 201326592
    call fn_01e3b156
    r2 = 0
    [r14 + 8] = r2
    r0 = 2
    call fn_020058a2
    [r14 + 4] = r2
    r0 = 2
    call fn_020058a2
    [r14 + 0] = r2
    r0 = 2
    call fn_020058a2
    [r6 + 8] |= 65536
    r0 = 2
    call fn_020058a2
    [r5 + 124] |= 2
    r0 = 2
    call fn_020058a2
    [r5 + 124] |= 4
    r0 = 2
    call fn_020058a2
    [r14 + 8] |= 32
    r0 = 2
    call fn_020058a2
    [r14 + 8] |= 33554432
    r0 = 2
    call fn_020058a2
    [r14 + 8] |= 65536
    r0 = 2
    call fn_020058a2
    [r14 + 8] |= 1048576
    r0 = 2
    call fn_020058a2
    [r14 + 0] |= 32
    r0 = 2
    call fn_020058a2
    [r14 + 0] |= 256
    r0 = 2
    call fn_020058a2
    r0 = [r14 + 0]
    r0 &= 4294966783
    [r14 + 0] = r0
    r0 = 2
    call fn_020058a2
    r0 = [r14 + 0]
    [r14 + 0] = r0
    r0 = 2
    call fn_020058a2
    [r14 + 0] |= 65536
    r0 = 2
    call fn_020058a2
    [r14 + 0] |= 131072
    r0 = 2
    call fn_020058a2
    [r14 + 0] |= 2097152
    r0 = 2
    call fn_020058a2
    r0 = 2
    call fn_020058a2
    [r14 + 0] |= 16777216
    r0 = 2
    call fn_020058a2
    [r14 + 0] |= 33554432
    r0 = 2
    call fn_020058a2
    [r14 + 0] |= 536870912
    r0 = 2
    call fn_020058a2
    [r14 + 4] |= 128
    r0 = 2
    call fn_020058a2
    [r14 + 4] |= 64
    r0 = 2
    call fn_020058a2
    [r5 + 36] |= 2048
    r0 = [r5 + 20]
    r1 = 4161011711
    r0 &= r1
    [r5 + 20] = r0
    r0 = 5
    call fn_020058a2
    [r5 + 20] |= 66846720
    r0 = 5
    call fn_020058a2
    r0 = [r5 + 20]
    r8 = 4294705663
    r0 = r0 & r8
    [r5 + 20] = r0
    r0 = 20
    r9 = 20
    call fn_020058a2
    r0 = [r5 + 20]
    r10 = -512
    r0 = r0 & r10
    [r5 + 20] = r0
    r0 = 5
    call fn_020058a2
    r7 = -1
    r4 = 220
.L_01e3bffe:
    r0 = [r5 + 20]
    r1 = r2
    r0 |= r4
    [r5 + 20] = r0
    r0 = 20
    call fn_020058a2
    r2 = 0
    r3 = 0
.L_01e3c010:
    r0 = [r14 + 0]
    r0 &= 4261412863
    [r14 + 0] = r0
    r0 = 5
    call fn_020058a2
    [r14 + 0] |= 33554432
.L_01e3c024:
    r0 = [r14 + 24]
    if ((r0 & 67108864) != 0) goto .L_01e3c024
    r0 = [r14 + 28]
    r5 = [r14 + 32]
    r0 = sextra(r0, p:8, l:16)
    r2 += r0 * r0
    r0 = sextra(r5, p:8, l:16)
    r3 += 1
    r5 = r3.l (u)
    r2 += r0 * r0
    if (r5 != 20) goto .L_01e3c010
    r5 = r6 + -152
    r0 = [r5 + 20]
    r0 = r0 & r10
    [r5 + 20] = r0
    r0 = 5
    call fn_020058a2
    r0 = r2 / r9 (s)
    r2 = r4
    if (r0 < r7) goto .L_01e3c06a
    r2 = r1
.L_01e3c06a:
    if (r0 < r7) goto .L_01e3c070
    r0 = r7
.L_01e3c070:
    r4 += 1
    r7 = r0
    if (r4 != 280) goto .L_01e3bffe
    r0 = [r5 + 20]
    r9 = 511
    r1 = r2 & r9
    r0 |= r1
    [r5 + 20] = r0
    r0 = 20
    r10 = 20
    call fn_020058a2
    r0 = r2 >> 8
    b[r11 + 21] = r0
    b[r11 + 20] = r2
    r0 = [r5 + 20]
    r0 = r0 & r8
    [r5 + 20] = r0
    r0 = [r5 + 20]
    [r5 + 20] = r0
    r0 = [r5 + 20]
    r0 = r0 & r8
    [r5 + 20] = r0
    r1 = 65496
    r3 = -1
.L_01e3c0b6:
    r11 = r2
    r0 = 5
    call fn_020058a2
    r0 = [r5 + 20]
    r2 = r1 & r9
    r2 = r2 << 9
    r0 |= r2
    [r5 + 20] = r0
    r0 = 20
    call fn_020058a2
    r2 = 0
    r4 = 0
.L_01e3c0d4:
    r0 = [r14 + 0]
    r0 &= 4261412863
    [r14 + 0] = r0
    r0 = 5
    call fn_020058a2
    [r14 + 0] |= 33554432
.L_01e3c0e8:
    r0 = [r14 + 24]
    if ((r0 & 67108864) != 0) goto .L_01e3c0e8
    r5 = [r14 + 28]
    r0 = 5
    call fn_020058a2
    r7 = [r14 + 32]
    r0 = 5
    call fn_020058a2
    r0 = sextra(r5, p:8, l:16)
    r2 += r0 * r0
    r0 = sextra(r7, p:8, l:16)
    r4 += 1
    r5 = r4.l (u)
    r2 += r0 * r0
    if (r5 != 20) goto .L_01e3c0d4
    r5 = r6 + -152
    r0 = [r5 + 20]
    r4 = r0 & r8
    r0 = r2 / r10 (s)
    [r5 + 20] = r4
    r2 = r1
    if (r0 < r3) goto .L_01e3c134
    r2 = r11
.L_01e3c134:
    if (r0 < r3) goto .L_01e3c13a
    r0 = r3
.L_01e3c13a:
    r1 += 1
    r4 = r1.l (u)
    r3 = r0
    if (r4 != 40) goto .L_01e3c0b6
    r0 = [r5 + 20]
    r1 = r2 << 9
    r3 = 261632
    r1 &= r3
    r0 |= r1
    [r5 + 20] = r0
    r0 = r2 >> 8
    r1 = g_ram_4e3c
    b[r1 + 23] = r0
    b[r1 + 22] = r2
    r0 = [r6 + 8]
    r0 &= 4294901759
    [r6 + 8] = r0
    r0 = 2
    call fn_020058a2
    r0 = [r5 + 124]
    r0 &= 4294967293
    [r5 + 124] = r0
    r0 = 2
    call fn_020058a2
    r0 = [r5 + 124]
    r0 &= 4294967291
    [r5 + 124] = r0
    r0 = 2
    call fn_020058a2
    r0 = [r14 + 8]
    r0 = r0 & 4244635647
    [r14 + 8] = r0
    r0 = 2
    call fn_020058a2
    r0 = [r5 + 36]
    r0 &= 4294965247
    [r5 + 36] = r0
    call fn_01e3aa66
    call fn_01e3abac
    r10 = [r15 + 0]
    r0 = 20
    call fn_020058a2
    r14 = [r15 + 4]
    r0 = 20
    call fn_020058a2
    r0 = [r15 + 8]
    [sp+12] = r0
    r0 = 20
    call fn_020058a2
    r9 = [r15 + 12]
    r0 = 20
    call fn_020058a2
    r13 = [r15 + 16]
    r0 = 20
    call fn_020058a2
    r0 = [r15 + 20]
    [sp+8] = r0
    r0 = 20
    call fn_020058a2
    r8 = [r15 + 24]
    r0 = 20
    call fn_020058a2
    r11 = [r15 + 32]
    r0 = 20
    call fn_020058a2
    r0 = [r15 + 36]
    r0 = 20
    call fn_020058a2
    r0 = [r15 + 40]
    r0 = 20
    call fn_020058a2
    r0 = 0
    r7 = g_ram_4e55
    b[r7 + 9] = r0
    b[r7 + 7] = r0
    b[r7 + 6] = r0
    b[r7 + 5] = r0
    b[r7 + 4] = r0
    b[r7 + 3] = r0
    b[r7 + 2] = r0
    b[r7 + 1] = r0
    b[r7 + 0] = r0
    r0 = b[r7 + 12] (u)
    r1 = b[r7 + 11] (u)
    r1 <= insert(r0, p:8, l:8)
    r0 = r1 & 64768
    b[r7 + 11] = r0
    r0 = r0 >> 8
    b[r7 + 12] = r0
    call fn_02005860
    r0 = [r15 + 44]
    r0 = r0 & 4287102975
    [r15 + 44] = r0
    [r15 + 44] |= 2621440
    r0 = 20
    call fn_020058a2
    r0 = b[r7 + 0] (u)
    r15 = 4294444031
.L_01e3c25a:
    r1 = 1972480
    r2 = r1
    r1 = [r2 + 40]
    r1 = r1 & 4177526783
    [r2 + 40] = r1
    r1 = [r2 + 44]
    r1 = r1 & r15
    [r2 + 44] = r1
    [r2 + 40] |= 50331648
    r1 = [r2 + 44]
    r0 = r0 & 7
    r0 = r0 << 10
    r0 |= r1
    r0 = r0 | 434176
    [r2 + 44] = r0
    r0 = 2000
    call fn_020058a2
    r0 = 2
    call fn_01e3b1ea
    r1 = b[r7 + 0] (u)
    if (r0 > 1050) goto .L_01e3c2a8
    r0 = r1 + 1
    r1 = r0.b0 (u)
    b[r7 + 0] = r0
    if (r1 < 8) goto .L_01e3c25a
    goto .L_01e3c2ac
.L_01e3c2a8:
    if (r1 < 8) goto .L_01e3c2b0
.L_01e3c2ac:
    r1 = 7
    b[r7 + 0] = r1
.L_01e3c2b0:
    r0 = b[r7 + 12] (u)
    r2 = b[r7 + 11] (u)
    r2 <= insert(r0, p:8, l:24)
    r3 = r2 | 1
    r0 = r2 & 4294967294
    r4 = 3 - r1
    r2 = r0
    ifs (r4 > 1) goto .L_01e3c2cc
    r2 = r3
.L_01e3c2cc:
    r1 += -3
    ifs (r1 > 2) goto .L_01e3c2d4
    r0 = r2
.L_01e3c2d4:
    b[r7 + 11] = r0
    r0 = r0 >> 8
    b[r7 + 12] = r0
    r0 = 1972480
    r1 = r0
    r0 = [r1 + 44]
    r0 = r0 & 4287102975
    [r1 + 44] = r0
    [r1 + 44] |= 3670016
    r0 = 20
    call fn_020058a2
    r0 = b[r7 + 1] (u)
    r5 = 398336
.L_01e3c2fc:
    r1 = 1972480
    r2 = r1
    r1 = [r2 + 40]
    r1 = r1 & 4177526783
    [r2 + 40] = r1
    r1 = [r2 + 44]
    r1 = r1 & r15
    [r2 + 44] = r1
    [r2 + 40] |= 50331648
    r1 = [r2 + 44]
    r0 = r0 & 7
    r0 = r0 << 13
    r0 |= r1
    r0 |= r5
    [r2 + 44] = r0
    r0 = 2000
    call fn_020058a2
    r0 = 2
    call fn_01e3b1ea
    r1 = b[r7 + 1] (u)
    if (r0 > 1050) goto .L_01e3c348
    r0 = r1 + 1
    r1 = r0.b0 (u)
    b[r7 + 1] = r0
    if (r1 < 8) goto .L_01e3c2fc
    goto .L_01e3c34c
.L_01e3c348:
    if (r1 < 8) goto .L_01e3c350
.L_01e3c34c:
    r1 = 7
    b[r7 + 1] = r1
.L_01e3c350:
    r0 = b[r7 + 12] (u)
    r2 = b[r7 + 11] (u)
    r2 <= insert(r0, p:8, l:24)
    r3 = r2 | 2
    r0 = r2 & 4294967293
    r4 = 3 - r1
    r2 = r0
    ifs (r4 > 1) goto .L_01e3c36c
    r2 = r3
.L_01e3c36c:
    r1 += -3
    ifs (r1 > 2) goto .L_01e3c374
    r0 = r2
.L_01e3c374:
    b[r7 + 11] = r0
    r0 = r0 >> 8
    b[r7 + 12] = r0
    r0 = 1972480
    r1 = r0
    r0 = [r1 + 44]
    r0 = r0 & 4287102975
    [r1 + 44] = r0
    [r1 + 44] |= 4718592
    r0 = 20
    call fn_020058a2
    r0 = b[r7 + 2] (u)
.L_01e3c396:
    r1 = 1972480
    r2 = r1
    r1 = [r2 + 40]
    r1 = r1 & 4177526783
    [r2 + 40] = r1
    r1 = [r2 + 44]
    r1 = r1 & r15
    [r2 + 44] = r1
    [r2 + 40] |= 50331648
    r1 = [r2 + 44]
    r0 = r0 & 7
    r0 = r0 << 16
    r0 |= r1
    r0 = r0 | 46080
    [r2 + 44] = r0
    r0 = 2000
    call fn_020058a2
    r0 = 2
    call fn_01e3b1ea
    r1 = b[r7 + 2] (u)
    if (r0 > 1050) goto .L_01e3c3e4
    r0 = r1 + 1
    r1 = r0.b0 (u)
    b[r7 + 2] = r0
    if (r1 < 8) goto .L_01e3c396
    goto .L_01e3c3e8
.L_01e3c3e4:
    if (r1 < 8) goto .L_01e3c3ec
.L_01e3c3e8:
    r1 = 7
    b[r7 + 2] = r1
.L_01e3c3ec:
    r0 = b[r7 + 12] (u)
    r2 = b[r7 + 11] (u)
    r2 <= insert(r0, p:8, l:24)
    r3 = r2 | 4
    r0 = r2 & 4294967291
    r4 = 3 - r1
    r2 = r0
    ifs (r4 > 1) goto .L_01e3c408
    r2 = r3
.L_01e3c408:
    r1 += -3
    ifs (r1 > 2) goto .L_01e3c410
    r0 = r2
.L_01e3c410:
    b[r7 + 11] = r0
    r0 = r0 >> 8
    b[r7 + 12] = r0
    r0 = 1972480
    r1 = r0
    r0 = [r1 + 44]
    r0 = r0 & 4287102975
    [r1 + 44] = r0
    [r1 + 44] |= 5767168
    r0 = 20
    call fn_020058a2
    r0 = b[r7 + 3] (u)
    r5 = r5 + 40960
.L_01e3c436:
    r1 = 1972480
    r2 = r1
    r1 = [r2 + 40]
    r1 = r1 & 4177526783
    [r2 + 40] = r1
    r1 = [r2 + 44]
    r1 = r1 & r15
    [r2 + 44] = r1
    r1 = [r2 + 40]
    r0 = r0 & 7
    r0 = r0 << 24
    r0 |= r1
    [r2 + 40] = r0
    r0 = [r2 + 44]
    r0 |= r5
    [r2 + 44] = r0
    r0 = 2000
    call fn_020058a2
    r0 = 2
    call fn_01e3b1ea
    r1 = b[r7 + 3] (u)
    if (r0 > 900) goto .L_01e3c482
    r0 = r1 + 1
    r1 = r0.b0 (u)
    b[r7 + 3] = r0
    if (r1 < 8) goto .L_01e3c436
    goto .L_01e3c486
.L_01e3c482:
    if (r1 < 8) goto .L_01e3c48a
.L_01e3c486:
    r1 = 7
    b[r7 + 3] = r1
.L_01e3c48a:
    r0 = b[r7 + 12] (u)
    r2 = b[r7 + 11] (u)
    r2 <= insert(r0, p:8, l:24)
    r3 = r2 | 8
    r0 = r2 & 4294967287
    r4 = 2 - r1
    r2 = r0
    ifs (r4 > 1) goto .L_01e3c4a6
    r2 = r3
.L_01e3c4a6:
    r1 += -2
    r15 = 1972480
    ifs (r1 > 2) goto .L_01e3c4b4
    r0 = r2
.L_01e3c4b4:
    b[r7 + 11] = r0
    r0 = r0 >> 8
    b[r7 + 12] = r0
    r0 = [r15 + 44]
    r0 = r0 & 4287102975
    [r15 + 44] = r0
    r0 = [r15 + 44]
    [r15 + 44] = r0
    r0 = 20
    call fn_020058a2
    r0 = b[r7 + 4] (u)
    r5 = 4280287201
.L_01e3c4dc:
    r1 = [r15 + 32]
    r1 &= r5
    [r15 + 32] = r1
    r1 = [r15 + 32]
    r0 = r0 << 2
    r0 = r0 & 28
    r0 |= r1
    r0 = r0 | 6291456
    [r15 + 32] = r0
    r0 = 2000
    call fn_020058a2
    r0 = 1
    call fn_01e3b1ea
    r1 = b[r7 + 4] (u)
    if (r0 > 1050) goto .L_01e3c51c
    r0 = r1 + 1
    r1 = r0.b0 (u)
    b[r7 + 4] = r0
    if (r1 < 8) goto .L_01e3c4dc
    goto .L_01e3c520
.L_01e3c51c:
    if (r1 < 8) goto .L_01e3c524
.L_01e3c520:
    r1 = 7
    b[r7 + 4] = r1
.L_01e3c524:
    r0 = b[r7 + 12] (u)
    r2 = b[r7 + 11] (u)
    r2 <= insert(r0, p:8, l:24)
    r3 = r2 | 16
    r0 = r2 & 4294967279
    r4 = 3 - r1
    r2 = r0
    ifs (r4 > 1) goto .L_01e3c540
    r2 = r3
.L_01e3c540:
    r1 += -3
    ifs (r1 > 2) goto .L_01e3c548
    r0 = r2
.L_01e3c548:
    b[r7 + 11] = r0
    r0 = r0 >> 8
    b[r7 + 12] = r0
    [r15 + 32] = r11
    r0 = 20
    call fn_020058a2
    r0 = b[r7 + 6] (u)
    r11 = 1151816677
    r5 = 34422272
    r4 = 17634981
.L_01e3c56c:
    [r15 + 0] = r11
    [r15 + 12] = r5
    r0 = r0 << 22
    r0 = r0 & 12582912
    r0 |= r4
    [r15 + 16] = r0
    r0 = 2000
    call fn_020058a2
    r0 = 2
    call fn_01e3b1ea
    r1 = b[r7 + 6] (u)
    if (r0 > 850) goto .L_01e3c5a2
    r0 = r1 + 1
    r1 = r0.b0 (u)
    b[r7 + 6] = r0
    if (r1 < 4) goto .L_01e3c56c
    goto .L_01e3c5a6
.L_01e3c5a2:
    if (r1 < 4) goto .L_01e3c5aa
.L_01e3c5a6:
    r1 = 3
    b[r7 + 6] = r1
.L_01e3c5aa:
    r0 = b[r7 + 12] (u)
    r2 = b[r7 + 11] (u)
    r2 <= insert(r0, p:8, l:8)
    r0 = 65471
    r0 &= r2
    r2 |= 64
    r1 += -1
    ifs (r1 > 2) goto .L_01e3c5c4
    r0 = r2
.L_01e3c5c4:
    b[r7 + 11] = r0
    r0 = r0 >> 8
    b[r7 + 12] = r0
    [r15 + 0] = r10
    [r15 + 12] = r9
    [r15 + 16] = r13
    r0 = 20
    call fn_020058a2
    r0 = b[r7 + 7] (u)
    r9 = r11 + -32768
    r5 = 147899803
    r4 = 4293268314
    r12 = g_ram_1148
    r13 = r15 + 67584
    r11 = g_ram_4e3c
.L_01e3c5fe:
    [r15 + 0] = r9
    [r15 + 20] = r5
    r0 = r0 << 14
    r0 = r0 & 114688
    r0 |= r4
    [r15 + 24] = r0
    r0 = 2000
    call fn_020058a2
    r0 = 2
    call fn_01e3b1ea
    r1 = b[r7 + 7] (u)
    if (r0 > 1050) goto .L_01e3c634
    r0 = r1 + 1
    r1 = r0.b0 (u)
    b[r7 + 7] = r0
    if (r1 < 8) goto .L_01e3c5fe
    goto .L_01e3c638
.L_01e3c634:
    if (r1 < 8) goto .L_01e3c63c
.L_01e3c638:
    r1 = 7
    b[r7 + 7] = r1
.L_01e3c63c:
    r0 = b[r7 + 12] (u)
    r2 = b[r7 + 11] (u)
    r2 <= insert(r0, p:8, l:24)
    r3 = r2 | 128
    r0 = r2 & 4294967167
    r4 = 3 - r1
    r2 = r0
    ifs (r4 > 1) goto .L_01e3c658
    r2 = r3
.L_01e3c658:
    r1 += -3
    ifs (r1 > 2) goto .L_01e3c660
    r0 = r2
.L_01e3c660:
    b[r7 + 11] = r0
    r0 = r0 >> 8
    b[r7 + 12] = r0
    [r15 + 0] = r10
    r0 = [sp+8]
    [r15 + 20] = r0
    [r15 + 24] = r8
    r0 = 20
    call fn_020058a2
    r0 = b[r7 + 9] (u)
    r4 = 1225773797
.L_01e3c682:
    r0 = r0 & 7
    r1 = r4
    r1 <= insert(r0, p:21, l:3)
    [r15 + 0] = r1
    [r15 + 4] |= 4194304
    [r15 + 8] |= 1
    r0 = 2000
    call fn_020058a2
    r0 = 2
    call fn_01e3b1ea
    r1 = b[r7 + 9] (u)
    if (r0 > 1100) goto .L_01e3c6ba
    r0 = r1 + 1
    r1 = r0.b0 (u)
    b[r7 + 9] = r0
    if (r1 < 8) goto .L_01e3c682
    goto .L_01e3c6be
.L_01e3c6ba:
    if (r1 < 8) goto .L_01e3c6c2
.L_01e3c6be:
    r1 = 7
    b[r7 + 9] = r1
.L_01e3c6c2:
    r0 = b[r7 + 12] (u)
    r2 = b[r7 + 11] (u)
    r2 <= insert(r0, p:8, l:24)
    r3 = r2 | 512
    r0 = r2 & 4294966783
    r4 = 4 - r1
    r2 = r0
    ifs (r4 > 1) goto .L_01e3c6de
    r2 = r3
.L_01e3c6de:
    r1 += -4
    ifs (r1 > 2) goto .L_01e3c6e6
    r0 = r2
.L_01e3c6e6:
    b[r7 + 11] = r0
    r0 = r0 >> 8
    b[r7 + 12] = r0
    [r15 + 0] = r10
    [r15 + 4] = r14
    r0 = [sp+12]
    [r15 + 8] = r0
    r0 = [r15 + 0]
    r0 = r0 & 4294952959
    [r15 + 0] = r0
    call fn_02005864
    call fn_01e3aa66
    call fn_01e3abac
    r0 = 1
    call fn_01e3af1a
    r4 = sp + 19
    r2 = 24
    r0 = r4
    r1 = r11
    call rom_memcpy
    r0 = r4 + 24
    r2 = 13
    r1 = r7
    call rom_memcpy
    r0 = 93
    r2 = 37
    r1 = r4
    call fn_01e35320
.globl L_code_01e3c738
L_code_01e3c738:
    [r15 + 84] |= 128
    r0 = [r15 + 0]
    r1 = 786465
    r0 |= r1
    [r15 + 0] = r0
    [r15 + 4] |= 4194304
    r0 = [r15 + 4]
    r0 &= 4294965247
    [r15 + 4] = r0
    r1 = 0
    r2 = 134217728
    r0 = 0
.L_01e3c762:
    r3 = [r15 + 4]
    r3 = r3 & 3791650815
    [r15 + 4] = r3
    r3 = [r15 + 4]
    r4 = r0
    r0 = r2 + 4160749568
    r0 |= r3
    [r15 + 4] = r0
    r0 = 600
    call fn_020058a2
    r0 = [r15 + 120]
    r0 = 600
    call fn_020058a2
    r0 = [r15 + 120]
    r0 = 600
    call fn_020058a2
    r0 = [r15 + 120]
    r0 = uextra(r0, p:3, l:1)
    if ((r4 & 255) == 0) goto .L_01e3c7ae
    if (r0 == 0) goto .L_01e3c7ba
.L_01e3c7ae:
    r1 += 1
    r2 = r2 + 33554432
    if (r1 < 16) goto .L_01e3c762
    goto .L_01e3c7d8
.L_01e3c7ba:
    r0 = [r15 + 4]
    r0 = r0 & 3791650815
    [r15 + 4] = r0
    r0 = [r15 + 4]
    r2 = r2 & 503316480
    r0 |= r2
    [r15 + 4] = r0
    [r15 + 4] |= 2048
.L_01e3c7d8:
    r4 = 0
    r0 = 1
    r2 = 1
    if ((r1 & 255) != 0) goto .L_01e3c7e6
    r2 = 0
.L_01e3c7e6:
    r1 += 4
    if (r1 < 10) goto .L_01e3c7ee
    r0 = 0
.L_01e3c7ee:
    r0 &= r2
    r5 = g_ram_4e54
    b[r5 + 0] = r0
    r0 = [r15 + 84]
    r0 &= 4294950911
    [r15 + 84] = r0
    r0 = 4273340398
    [r15 + 80] = r0
    r0 = 33525857
    [r15 + 84] = r0
    call fn_01e3b280
    [r6 + 20] = 180
    r1 = ro_01e3a3a0
    r2 = ro_01e3a3cc
.L_01e3c82a:
    [r6 + 24] = 0
    r0 = 10
    call fn_020058a2
    r0 = [r4+r1]
    [r6 + 24] = r0
    r0 = 10
    call fn_020058a2
    r0 = [r4+r2]
    [r6 + 24] = r0
    r0 = 10
    call fn_020058a2
    r4 += 4
    if (r4 != 44) goto .L_01e3c82a
    r0 = b[r5 + 0] (u)
    r1 = 0
    call fn_01e3a644
    [r15 + 84] |= 4096
    r0 = [r15 + 84]
    r0 &= 4294965247
    [r15 + 84] = r0
    r0 = [r15 + 84]
    r0 &= 4294959103
    [r15 + 84] = r0
    r0 = r6 + -152
    r1 = r0
    r0 = [r1 + 80]
    r0 &= 4294967231
    [r1 + 80] = r0
    [r1 + 124] |= 64
    r0 = b[r12 + 13] (u)
    if (r0 == 0) goto .L_01e3c89e
    [r13 + 0] |= 8
    [r13 + 0] |= 16
    r0 = r15 + 14088
    r1 = [r0 + 0]
    r2 = -385
    r1 &= r2
    [r0 + 0] = r1
.L_01e3c89e:
    r0 = 1
    b[r12 + 9] = r0
    sp += 316
    {pc, r15-r4} = [sp++]
#endif /* REPLACE_fn_01e3b74a */
#ifndef REPLACE_fn_01e3c8a8

/* sub_01e3c8a8 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3c8a8 */
.globl fn_01e3c8a8
.type fn_01e3c8a8, @function
fn_01e3c8a8:
    [--sp] = rets
    r0 = g_ram_1148
    r1 = b[r0 + 9] (u)
    if (r1 == 0) goto .L_01e3c8ea
    r1 = 0
    b[r0 + 9] = r1
    r2 = 2040064
    r0 = [r2 + 0]
    r0 = r0 & 4294967264
    [r2 + 0] = r0
    r0 = 1000
    call fn_020058a2
    [r2 + 0] = r1
    r0 = 1000
    call fn_020058a2
    r0 = 1966096
    [r0 + 0] |= 49152
    r0 = 1000
    call fn_020058a2
.L_01e3c8ea:
    pc = [sp++]
#endif /* REPLACE_fn_01e3c8a8 */
#ifndef REPLACE_fn_01e3c8ec

/* sub_01e3c8ec (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3c8ec */
.globl fn_01e3c8ec
.type fn_01e3c8ec, @function
fn_01e3c8ec:
    [--sp] = rets
    r0 = 110
    call fn_01e35848
    r1 = 0
    if (r0 == 0) goto .L_01e3c900
    r0 = g_ram_1148
    r1 = b[r0 + 12] (u)
.L_01e3c900:
    r0 = r1.b0 (u)
    pc = [sp++]
#endif /* REPLACE_fn_01e3c8ec */
#ifndef REPLACE_fn_01e3c904

/* tk5_algo_table1148_half_pack_emit (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3c904 */
.globl fn_01e3c904
.type fn_01e3c904, @function
fn_01e3c904:
.globl tk5_algo_table1148_half_pack_emit
.set tk5_algo_table1148_half_pack_emit, fn_01e3c904
    r1 = g_ram_1148
    r2 = b[r1 + 12] (u)
    if (r2 != 0) goto .L_01e3c914
    r2 = h[r1 + 10] (u)
    r0 += r2
    h[r1 + 10] = r0
.L_01e3c914:
    rts
#endif /* REPLACE_fn_01e3c904 */
#ifndef REPLACE_fn_01e3c916

/* tk5_pwr_rom_locked_byte_feed (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3c916 */
.globl fn_01e3c916
.type fn_01e3c916, @function
fn_01e3c916:
.globl tk5_pwr_rom_locked_byte_feed
.set tk5_pwr_rom_locked_byte_feed, fn_01e3c916
    [--sp] = {rets, r4}
    sp += -8
    r0 = g_ram_1148
    r1 = b[r0 + 12] (u)
    if (r1 != 0) goto .L_01e3c94a
    r1 = h[r0 + 10] (s)
    r4 = sp + 0
    r0 = r4 | 2
    r2 = r1 >> 16
    h[r0 + 2] = r2
    h[sp+2] = r1
    r1 = 4
    call fn_01e01e62
    h[sp] = r0
    r0 = 110
    r2 = 6
    r1 = r4
    call fn_01e35320
.L_01e3c94a:
    sp += 8
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e3c916 */
#ifndef REPLACE_fn_01e3c94e

/* sub_01e3c94e (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3c94e */
.globl fn_01e3c94e
.type fn_01e3c94e, @function
fn_01e3c94e:
    r0 = g_ram_1148
    r0 = h[r0 + 10] (s)
    rts
#endif /* REPLACE_fn_01e3c94e */
#ifndef REPLACE_fn_01e3c95a

/* sub_01e3c95a (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3c95a */
.globl fn_01e3c95a
.type fn_01e3c95a, @function
fn_01e3c95a:
    [--sp] = {rets, r6-r4}
    r1 = g_ram_7020
    r1 = b[r1 + 71] (u)
    r4 = r0
    r0 = 0
    if (r1 != 0) goto .L_01e3c9d4
    r6 = g_ram_3ab0
    r1 = b[r6 + 20] (u)
    if (r1 == 0) goto .L_01e3c9d4
    r5 = [r6 + 24]
    r1 = 0
    r3 = 0
    r0 = r5
    r2 = r4
    call fn_01e2b926
    r2 = 32000000
    r3 = 0
    call fn_01e2baae
    r1 = [r6 + 32]
    r2 = 1000000000
    r3 = r2 / r5 (u)
    r1 = r2 / r1 (u)
    r1 = r1 - r3
    r0 = r0 * r1
    r1 = 1000
    r0 = r0 / r1 (s)
    call fn_01e2b602
    r5 = r0
    r0 = 12500
    r0 = r4 / r0 (u)
    call fn_01e2bd84
    r1 = 3223322624
    call fn_01e2ad0c
    r1 = r0
    r0 = r5
    call fn_01e2baa6
    call fn_01e2b57c
.L_01e3c9d4:
    r1 = 1899628
    r1 = [r1 + 0]
    r0 += r4
    r2 = 2047
    r1 &= r2
    r2 = 12
    r1 = r1 / r2 (u)
    r0 += r1
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e3c95a */
    .byte 0x00, 0x00
/* embedded_rodata: rodata_btctrler_ptr_tbl_1 (0x01e3c9f0..0x01e3ca18) */
.globl emb_01e3c9f0
emb_01e3c9f0:
    .long ro_01e378bd
    .long fn_01e3cd18
    .long fn_01e3cd1a
    .long fn_01e3cd1e
    .long fn_01e3cd22
    .long fn_01e3cd2c
    .long fn_01e3cd30
    .byte 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
#ifndef REPLACE_fn_01e3ca18

/* tk5_algo_slot_cb_3ca18 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3ca18 */
.globl fn_01e3ca18
.type fn_01e3ca18, @function
fn_01e3ca18:
.globl tk5_algo_slot_cb_3ca18
.set tk5_algo_slot_cb_3ca18, fn_01e3ca18
    r0 = g_ram_1548
    r1 = fn_01e033e6
    [r0 + 0] = r1
    rts
#endif /* REPLACE_fn_01e3ca18 */
#ifndef REPLACE_fn_01e3ca28

/* sub_01e3ca28 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3ca28 */
.globl fn_01e3ca28
.type fn_01e3ca28, @function
fn_01e3ca28:
    r0 = g_ram_4e70
    r1 = emb_01e3c9f0
    [r0 + 0] = r1
    r0 = fn_01e3cc78
    r2 = ro_01e378b4
    r1 = 0
    goto fn_01e34224
#endif /* REPLACE_fn_01e3ca28 */
#ifndef REPLACE_fn_01e3ca48

/* sub_01e3ca48 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3ca48 */
.globl fn_01e3ca48
.type fn_01e3ca48, @function
fn_01e3ca48:
    [--sp] = {rets, r4}
    sp += -4
    r0 = 80
    call fn_01e32b3a
    r2 = r0
    [sp] = r2
    if (r2 != 0) goto .L_01e3ca5c
    call fn_0200587e
.L_01e3ca5c:
    r1 = 0
    r0 = r2
    call rom_os_sem_create
    r0 = ro_01e378b4
    r1 = 4194316
    r3 = sp + 0
    r2 = 1
    r4 = 1
    call rom_os_taskq_post_type
    r2 = [sp]
    if (r0 == 0) goto .L_01e3ca88
    r0 = r2
    call fn_01e32b90
    r4 = 0
    goto .L_01e3ca96
.L_01e3ca88:
    r1 = 0
    r0 = r2
    call rom_os_sem_pend
    r0 = [sp]
    call fn_01e32b90
.L_01e3ca96:
    r0 = r4
    sp += 4
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e3ca48 */
#ifndef REPLACE_fn_01e3ca9c

/* sub_01e3ca9c (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3ca9c */
.globl fn_01e3ca9c
.type fn_01e3ca9c, @function
fn_01e3ca9c:
    [--sp] = {rets, r4}
    sp += -4
    r0 = 80
    call fn_01e32b3a
    r2 = r0
    [sp] = r2
    if (r2 != 0) goto .L_01e3cab0
    call fn_0200587e
.L_01e3cab0:
    r1 = 0
    r0 = r2
    call rom_os_sem_create
    r4 = ro_01e378b4
    r1 = 4194317
    r3 = sp + 0
    r2 = 1
    r0 = r4
    call rom_os_taskq_post_type
    r0 = [sp]
    r1 = 0
    call rom_os_sem_pend
    r0 = [sp]
    call fn_01e32b90
    r0 = r4
    call fn_01e3426a
    sp += 4
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e3ca9c */
#ifndef REPLACE_fn_01e3cae6

/* sub_01e3cae6 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3cae6 */
.globl fn_01e3cae6
.type fn_01e3cae6, @function
fn_01e3cae6:
    r2 = g_ram_4e74
    r3 = [r2 + 0]
    r2 = r1
    r1 = r0
    r0 = 2
    goto r3
#endif /* REPLACE_fn_01e3cae6 */
#ifndef REPLACE_fn_01e3caf6

/* tk5_algo_byte_bump_caf6 (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3caf6 */
.globl fn_01e3caf6
.type fn_01e3caf6, @function
fn_01e3caf6:
.globl tk5_algo_byte_bump_caf6
.set tk5_algo_byte_bump_caf6, fn_01e3caf6
    r0 = g_ram_4e6c
    r1 = b[r0 + 0] (u)
    if (r1 == 255) goto .L_01e3cb08
    r1 += 1
    b[r0 + 0] = r1
.L_01e3cb08:
    rts
#endif /* REPLACE_fn_01e3caf6 */
#ifndef REPLACE_fn_01e3cb0a

/* tk5_algo_pack_cb0a (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3cb0a */
.globl fn_01e3cb0a
.type fn_01e3cb0a, @function
fn_01e3cb0a:
.globl tk5_algo_pack_cb0a
.set tk5_algo_pack_cb0a, fn_01e3cb0a
    [--sp] = {r3, r2}
    [--sp] = {rets, r6-r4}
    sp += -68
    r4 = r1
    r5 = r0
    if (r4 < 16) goto .L_01e3cb1c
    call fn_0200587e
.L_01e3cb1c:
    r0 = sp + 84
    [sp] = r0
    ifs (r4 < 1) goto .L_01e3cb38
    r0 = sp + 4
    r1 = r4
.L_01e3cb28:
    r2 = [sp]
    r3 = r2 + 4
    [sp] = r3
    r2 = [r2 + 0]
    [r0 ++= 4] = r2
    if (--r1 != 0) goto .L_01e3cb28
.L_01e3cb38:
    r6 = ro_01e378b4
    goto .L_01e3cb58
.L_01e3cb40:
    call fn_01e3caf6
    r0 = icfg
    if ((r0 & 255) != 0) goto .L_01e3cb72
    call fn_0200588e
    if (r0 != 0) goto .L_01e3cb72
    r0 = 2
    call rom_os_time_dly
.L_01e3cb58:
    r3 = sp + 4
    r0 = r6
    r1 = r5
    r2 = r4
    call rom_os_taskq_post_type
    if (r0 == 21) goto .L_01e3cb40
    r0 = g_ram_4e6c
    r1 = 0
    b[r0 + 0] = r1
.L_01e3cb72:
    sp += 68
    {rets, r6-r4} = [sp++]
    sp += 8
    rts
#endif /* REPLACE_fn_01e3cb0a */
#ifndef REPLACE_fn_01e3cb7a

/* sub_01e3cb7a (jieli_sdk_btctrler, jieli_sdk) @ 0x01e3cb7a */
.globl fn_01e3cb7a
.type fn_01e3cb7a, @function
fn_01e3cb7a:
    r0 = g_ram_1564
    r1 = 12
    b[r0 + 8] = r1
    b[r0 + 12] = r1
    rts
#endif /* REPLACE_fn_01e3cb7a */
