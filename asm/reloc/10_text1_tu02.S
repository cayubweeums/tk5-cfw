/* Phase 1 relocatable text1 TU 02 */
.section .text1.tu_02, "ax", @progbits
#ifndef REPLACE_fn_01e2741c

/* sub_01e2741c (tk5_imu_sleep_spo2, tk5_oem) @ 0x01e2741c */
.globl fn_01e2741c
.type fn_01e2741c, @function
fn_01e2741c:
    [--sp] = {rets, r11-r4}
    r1 = 2147483647
    r4 = r0
    if ((r4 & r1) == 0) goto .L_01e274bc
    ifs (r4 <= -1) goto .L_01e274c4
    ifs (r4 >= 2139095040) goto .L_01e274d2
    r5 = 8388607
    r0 = -127
    ifs (r4 > r5) goto .L_01e27452
    r1 = 1275068416
    r0 = r4
    call fn_01e2b95c
    r4 = r0
    r0 = -152
.L_01e27452:
    r1 = r4 >>> 23
    r0 += r1
    r5 &= r4
    r1 = 4913952
    r1 += r5
    r2 = r1 >> 23
    r10 = r0 + r2
    r0 = r1 & 8388608
    r0 |= r5
    r0 = r0 ^ 1065353216
    r1 = 3212836864
    call fn_01e2ad0c
    r1 = r4 + 15
    r2 = 8388592
    r1 &= r2
    r11 = r0
    if (r1 > 15) goto .L_01e274da
    r1 = 0
    r6 = 0
    call fn_01e2b090
    if (r0 != 0) goto .L_01e275f6
    if (r10 == 0) goto .L_01e276d0
    r0 = r10
    call fn_01e2b602
    r4 = r0
    r1 = 1060204928
    call fn_01e2b95c
    r5 = r0
    r1 = 924317649
    r0 = r4
    call fn_01e2b95c
    r1 = r0
    r0 = r5
    goto .L_01e274d4
.L_01e274bc:
    r6 = 4286578688
    goto .L_01e276d0
.L_01e274c4:
    r1 = r4
    call fn_01e2baa6
    r1 = 0
    call fn_01e2b3c2
    goto .L_01e276ce
.L_01e274d2:
    r1 = r4
.L_01e274d4:
    call fn_01e2ad0c
    goto .L_01e276ce
.L_01e274da:
    r1 = 1073741824
    call fn_01e2ad0c
    r1 = r0
    r0 = r11
    call fn_01e2b3c2
    r8 = r0
    r1 = r8
    call fn_01e2b95c
    r7 = r0
    r1 = r7
    call fn_01e2b95c
    r6 = r0
    r1 = 1042075727
    call fn_01e2b95c
    r1 = 1046711849
    call fn_01e2ad0c
    r1 = r0
    r0 = r6
    call fn_01e2b95c
    r1 = 1053609165
    call fn_01e2ad0c
    r1 = r0
    r0 = r6
    call fn_01e2b95c
    r4 = r0
    r1 = 1041729687
    r0 = r6
    call fn_01e2b95c
    r1 = 1044001573
    call fn_01e2ad0c
    r1 = r0
    r0 = r6
    call fn_01e2b95c
    r1 = 1049774373
    call fn_01e2ad0c
    r1 = r0
    r0 = r6
    call fn_01e2b95c
    r1 = 1059760811
    call fn_01e2ad0c
    r1 = r0
    r0 = r7
    call fn_01e2b95c
    r1 = r0
    r0 = r4
    call fn_01e2ad0c
    r9 = r0
    r0 = 3523208
    r0 = r0 - r5
    r1 = 4291779632
    r1 += r5
    r4 = r1 | r0
    r0 = r10
    call fn_01e2b602
    r7 = r0
    ifs (r4 < 1) goto .L_01e27656
    r1 = 1056964608
    r0 = r11
    call fn_01e2b95c
    r1 = r0
    r0 = r11
    call fn_01e2b95c
    r6 = r0
    if (r10 == 0) goto .L_01e27698
    r1 = 1060204928
    r0 = r7
    call fn_01e2b95c
    r10 = r0
    r0 = r6
    r1 = r9
    call fn_01e2ad0c
    r1 = r0
    r0 = r8
    call fn_01e2b95c
    r5 = r0
    r1 = 924317649
    r0 = r7
    call fn_01e2b95c
    r1 = r5
    call fn_01e2ad0c
    r1 = r0
    r0 = r6
    call fn_01e2baa6
    r1 = r11
    call fn_01e2baa6
    r1 = r0
    r0 = r10
    goto .L_01e276ca
.L_01e275f6:
    r0 = r11
    r1 = r11
    call fn_01e2b95c
    r5 = r0
    r1 = 3198855851
    r0 = r11
    call fn_01e2b95c
    r1 = 1056964608
    call fn_01e2ad0c
    r1 = r0
    r0 = r5
    call fn_01e2b95c
    r5 = r0
    if (r10 == 0) goto .L_01e276b0
    r0 = r10
    call fn_01e2b602
    r6 = r0
    r1 = 1060204928
    call fn_01e2b95c
    r7 = r0
    r1 = 3071801297
    r0 = r6
    call fn_01e2b95c
    r1 = r0
    r0 = r5
    call fn_01e2ad0c
    r1 = r11
    call fn_01e2baa6
    r1 = r0
    r0 = r7
    goto .L_01e276ca
.L_01e27656:
    if (r10 == 0) goto .L_01e276b6
    r1 = 1060204928
    call fn_01e2b95c
    r5 = r0
    r0 = r11
    r1 = r9
    call fn_01e2baa6
    r1 = r0
    r0 = r8
    call fn_01e2b95c
    r6 = r0
    r1 = 3071801297
    r0 = r7
    call fn_01e2b95c
    r1 = r0
    r0 = r6
    call fn_01e2ad0c
    r1 = r11
    call fn_01e2baa6
    r1 = r0
    r0 = r5
    goto .L_01e276ca
.L_01e27698:
    r1 = r9
    call fn_01e2ad0c
    r1 = r0
    r0 = r8
    call fn_01e2b95c
    r1 = r0
    r0 = r6
    call fn_01e2baa6
    goto .L_01e276c6
.L_01e276b0:
    r0 = r11
    r1 = r5
    goto .L_01e276ca
.L_01e276b6:
    r0 = r11
    r1 = r9
    call fn_01e2baa6
    r1 = r0
    r0 = r8
    call fn_01e2b95c
.L_01e276c6:
    r1 = r0
    r0 = r11
.L_01e276ca:
    call fn_01e2baa6
.L_01e276ce:
    r6 = r0
.L_01e276d0:
    r0 = r6
    {pc, r11-r4} = [sp++]
#endif /* REPLACE_fn_01e2741c */
#ifndef REPLACE_fn_01e276d4

/* sub_01e276d4 (tk5_imu_sleep_spo2, tk5_oem) @ 0x01e276d4 */
.globl fn_01e276d4
.type fn_01e276d4, @function
fn_01e276d4:
    [--sp] = {rets, r15-r4}
    sp += -4
    r14 = r1
    r7 = r0
    r0 = 2147483647
    r5 = 1065353216
    if ((r1 & r0) == 0) goto .L_01e2779c
    r6 = r7 & 2147483647
    if (r6 > 2139095040) goto .L_01e2770a
    r4 = r1 & 2147483647
    r0 = 2139095041
    if (r4 >= r0) goto .L_01e2770a
    ifs (r7 <= -1) goto .L_01e2771c
.L_01e27706:
    r13 = 0
    goto .L_01e27724
.L_01e2770a:
    if (r6 == 1065353216) goto .L_01e2779c
    r0 = ro_01e376f7
    call fn_01e2a7dc
    goto .L_01e2779a
.L_01e2771c:
    r0 = r4 >> 23
    r13 = 2
    if (r0 <= 150) goto .L_01e2775e
.L_01e27724:
    if (r4 == 1065353216) goto .L_01e27746
    if (r4 != 2139095040) goto .L_01e2774e
    if (r6 == 1065353216) goto .L_01e2779c
    r0 = r5 + 1
    if (r6 < r0) goto .L_01e277a2
    ifs (r14 > -1) goto .L_01e27742
    r14 = 0
.L_01e27742:
    r5 = r14
    goto .L_01e2779c
.L_01e27746:
    ifs (r14 <= -1) goto .L_01e27792
    r5 = r7
    goto .L_01e2779c
.L_01e2774e:
    if (r14 != 1073741824) goto .L_01e27780
    r0 = r7
    r1 = r7
.globl L_code_01e27758
L_code_01e27758:
    call fn_01e2b95c
    goto .L_01e2779a
.L_01e2775e:
    if (r4 < 1065353216) goto .L_01e27706
    r1 = 150 - r0
    r0 = r4 >> r1
    r1 = r0 << r1
    r13 = 0
    if (r1 != r4) goto .L_01e27724
    r0 = r0 & 1
    r13 = 2 - r0
    goto .L_01e27724
.L_01e27780:
    ifs (r7 < 0) goto fn_01e277b0
    if (r14 != 1056964608) goto fn_01e277b0
    r0 = r7
    call fn_01e2803e
    goto .L_01e2779a
.L_01e27792:
    r0 = r5
    r1 = r7
.globl L_code_01e27796
L_code_01e27796:
    call fn_01e2b3c2
.L_01e2779a:
    r5 = r0
.globl L_code_01e2779c
L_code_01e2779c:
.L_01e2779c:
    r0 = r5
.globl L_code_01e2779e
L_code_01e2779e:
    sp += 4
    {pc, r15-r4} = [sp++]
.L_01e277a2:
    r0 = r14 ^ 2147483648
    r1 = r14 >>> 31
    r5 = r1 & r0
    goto .L_01e2779c
#endif /* REPLACE_fn_01e276d4 */
#ifndef REPLACE_fn_01e277b0

/* sub_01e277b0 (tk5_imu_sleep_spo2, tk5_oem) @ 0x01e277b0 */
.globl fn_01e277b0
.type fn_01e277b0, @function
fn_01e277b0:
    r0 = r7
    call fn_01e2703a
    r8 = r0
    if (r6 == 0) goto .L_01e277ec
    r0 = r6 | 1073741824
    if (r0 == 2139095040) goto .L_01e277ec
    r0 = r7 >> 31
    r10 = r0 + -1
    r0 = r13 | r10
    if (r0 == 0) goto .L_01e2781a
    r0 = 1291845633
    if (r4 < r0) goto .L_01e27820
    r0 = r5 + -9
    if (r6 > r0) goto .L_01e27866
    r0 = r14 >>> 31
    r5 = r0 & 2139095040
    goto L_code_01e2779c
.L_01e277ec:
    r0 = r5
    r1 = r8
    call fn_01e2b3c2
    r5 = r0
    ifs (r14 < 0) goto .L_01e277fc
    r5 = r8
.L_01e277fc:
    ifs (r7 > -1) goto L_code_01e2779c
    r0 = r6 - 1065353216
    r0 = r0 | r13
    if (r0 == 0) goto .L_01e27878
    r0 = 2147483648
    r1 = r5
    call fn_01e2baa6
    if (r13 != 1) goto L_code_01e2779c
    goto L_code_01e2779e
.L_01e2781a:
    r0 = r7
    r1 = r7
    goto .L_01e2787c
.L_01e27820:
    r1 = r6 >> 23
    r15 = 0
    r0 = 0
    if (r1 != 0) goto .L_01e27836
    r1 = 1266679808
    r0 = r8
    call fn_01e2b95c
    r6 = r0
    r0 = -24
.L_01e27836:
    r1 = 8388607
    r1 &= r6
    r5 = r1 | 1065353216
    r2 = r6 >>> 23
    r0 += r2
    r2 = 1885298
    r4 = r0 + -127
    [sp] = r10
    if (r1 < r2) goto .L_01e2788a
    r0 = 6140887
    if (r1 >= r0) goto .L_01e27884
    r15 = 1
    goto .L_01e2788a
.L_01e27866:
    r0 += 17
    if (r6 < r0) goto fn_01e27ce6
    r5 = 2139095040
    ifs (r14 > 0) goto L_code_01e2779c
    r5 = 0
    goto L_code_01e2779c
.L_01e27878:
    r0 = r5
    r1 = r5
.L_01e2787c:
    call fn_01e2baa6
    r1 = r0
    goto L_code_01e27796
.L_01e27884:
    r5 = r5 - 8388608
    r4 += 1
.L_01e2788a:
    r0 = ro_01e39b90
    r6 = [r0+r15<<2]
    r0 = r5
    r1 = r6
    call fn_01e2baa6
    r9 = r0
    r0 = r5
    r1 = r6
    call fn_01e2ad0c
    r1 = r0
    r0 = 1065353216
    call fn_01e2b3c2
    r10 = r0
    r0 = r9
    r1 = r10
    call fn_01e2b95c
    r11 = r0
    r0 = r15 << 21
    r1 = r5 >>> 1
    r1 |= 536870912
    r0 += r1
    r7 = r0 + 262144
    r0 = r7
    r1 = r6
    call fn_01e2baa6
    r1 = r0
    r0 = r5
    call fn_01e2baa6
    r8 = -4096
    r12 = r11 & r8
    r1 = r12
    call fn_01e2b95c
    r5 = r0
    r0 = r7
    r1 = r12
    call fn_01e2b95c
    r1 = r0
    r0 = r9
    call fn_01e2baa6
    r1 = r5
    call fn_01e2baa6
    r1 = r0
    r0 = r10
    call fn_01e2b95c
    r9 = r0
    r0 = r11
    r1 = r12
    call fn_01e2ad0c
    r1 = r9
    call fn_01e2b95c
    r10 = r0
    r0 = r11
    r1 = r11
    call fn_01e2b95c
    r5 = r0
    r1 = 1045688642
    call fn_01e2b95c
    r1 = 1047278165
    call fn_01e2ad0c
    r1 = r0
    r0 = r5
    call fn_01e2b95c
    r1 = 1049338629
    call fn_01e2ad0c
    r1 = r0
    r0 = r5
    call fn_01e2b95c
    r1 = 1051372203
    call fn_01e2ad0c
    r1 = r0
    r0 = r5
    call fn_01e2b95c
    r1 = 1054567863
    call fn_01e2ad0c
    r1 = r0
    r0 = r5
    call fn_01e2b95c
    r1 = 1058642330
    call fn_01e2ad0c
    r6 = r0
    r0 = r5
    r1 = r5
    call fn_01e2b95c
    r1 = r6
    call fn_01e2b95c
    r1 = r0
    r0 = r10
    call fn_01e2ad0c
    r6 = r0
    r0 = r12
    r1 = r12
    call fn_01e2b95c
    r7 = r0
    r1 = 1077936128
    call fn_01e2ad0c
    r1 = r6
    call fn_01e2ad0c
    r5 = r0 & r8
    r1 = 3225419776
    r0 = r5
    call fn_01e2ad0c
    r1 = r7
    call fn_01e2baa6
    r1 = r0
    r0 = r6
    call fn_01e2baa6
    r1 = r0
    r0 = r11
    call fn_01e2b95c
    r6 = r0
    r0 = r9
    r1 = r5
    call fn_01e2b95c
    r1 = r6
    call fn_01e2ad0c
    r7 = r0
    r0 = r12
    r1 = r5
    call fn_01e2b95c
    r5 = r0
    r1 = r7
    call fn_01e2ad0c
    r6 = r0 & r8
    r0 = r6
    r1 = r5
    call fn_01e2baa6
    r1 = r0
    r0 = r7
    call fn_01e2baa6
    r1 = 1064712271
    call fn_01e2b95c
    r5 = r0
    r1 = 916308896
    r0 = r6
    call fn_01e2b95c
    r1 = r5
    call fn_01e2ad0c
    r1 = ro_01e39b98
    r1 = [r1+r15<<2]
    r2 = r0
    r0 = r1
    r1 = r2
    call fn_01e2ad0c
    r9 = r0
    r1 = 1064712192
    r0 = r6
    call fn_01e2b95c
    r10 = r0
    r1 = r9
    call fn_01e2ad0c
    r1 = ro_01e39ba0
    r5 = [r1+r15<<2]
    r1 = r0
    r0 = r5
    call fn_01e2ad0c
    r7 = r0
    r0 = r4
    call fn_01e2b602
    r6 = r0
    r1 = r7
    call fn_01e2ad0c
    r8 &= r0
    r0 = r8
    r1 = r6
    call fn_01e2baa6
    r1 = r5
    call fn_01e2baa6
    r1 = r10
    call fn_01e2baa6
    r1 = r0
    r10 = [sp]
.globl L_code_01e27a96
L_code_01e27a96:
    r0 = r9
    call fn_01e2baa6
    r1 = -4096
    r5 = r14 & r1
    r6 = r0
    r0 = r14
    r1 = r5
    call fn_01e2baa6
    r1 = r8
    call fn_01e2b95c
    r7 = r0
    r0 = r6
    r1 = r14
    call fn_01e2b95c
    r1 = r0
    r0 = r7
    call fn_01e2ad0c
    r6 = r0
    r0 = r5
    r1 = r8
    call fn_01e2b95c
    r7 = r0
    r1 = r6
    call fn_01e2ad0c
    r5 = r0
    r4 = r5 & 2147483647
    r0 = r13 + -1
    r0 = r0 | r10
    if (r0 == 0) goto .L_01e27aee
    r9 = 1065353216
    goto .L_01e27af4
.L_01e27aee:
    r9 = 3212836864
.L_01e27af4:
    ifs (r5 < 1) goto .L_01e27b32
    r0 = 1124073473
    if (r4 >= r0) goto .L_01e27b2a
    if (r4 != 1124073472) goto .L_01e27b6c
    r1 = 859351612
    r0 = r6
    call fn_01e2ad0c
    r8 = r0
    r0 = r5
    r1 = r7
    call fn_01e2baa6
    r1 = r0
    r0 = r8
    call fn_01e2b092
    ifs (r0 < 1) goto .L_01e27b78
.L_01e27b2a:
    r4 = 1900671690
    goto .L_01e27b60
.L_01e27b32:
    r0 = 1125515265
    if (r4 >= r0) goto .L_01e27b5a
    r0 = r5
    r1 = r7
    call fn_01e2baa6
    r1 = r0
    r0 = r6
    call fn_01e2aff2
    ifs (r0 > 0) goto .L_01e27b6c
    r0 = 1125515264
    if (r4 != r0) goto .L_01e27b6c
.L_01e27b5a:
    r4 = 228737632
.L_01e27b60:
    r0 = r9
    r1 = r4
    call fn_01e2b95c
    r1 = r4
    goto L_code_01e27758
.L_01e27b6c:
    r0 = 1056964609
    r8 = 0
    if (r4 < r0) goto .L_01e27bba
.L_01e27b78:
    r0 = r4 >> 23
    r0 += -126
    r1 = 8388608
    r0 = r1 >> r0
    r0 += r5
    r1 = uextra(r0, p:23, l:8)
    r3 = 150 - r1
    r2 = 8388607
    r4 = r0 & r2
    r4 |= 8388608
    r3 = r4 >> r3
    r8 = 0 - r3
    ifs (r5 < 0) goto .L_01e27ba8
    r8 = r3
.L_01e27ba8:
    r1 += -127
    r1 = r2 >> r1
    r1 = r0 & ~r1
    r0 = r7
    call fn_01e2baa6
    r7 = r0
.L_01e27bba:
    r0 = r6
    r1 = r7
    call fn_01e2ad0c
    r1 = -4096
    r4 = r0 & r1
    r1 = 1060205056
    r0 = r4
    call fn_01e2b95c
    r10 = r0
    r0 = r4
    r1 = r7
    call fn_01e2baa6
    r1 = r0
    r0 = r6
    call fn_01e2baa6
    r1 = 1060205080
    call fn_01e2b95c
    r6 = r0
    r1 = 901758604
    r0 = r4
    call fn_01e2b95c
    r1 = r6
    call fn_01e2ad0c
    r7 = r0
    r0 = r10
    r1 = r7
    call fn_01e2ad0c
    r6 = r0
    r1 = r6
    call fn_01e2b95c
    r4 = r0
    r1 = 858897228
    call fn_01e2b95c
    r1 = 3051219470
    call fn_01e2ad0c
    r1 = r0
    r0 = r4
    call fn_01e2b95c
    r1 = 948613973
    call fn_01e2ad0c
    r1 = r0
    r0 = r4
    call fn_01e2b95c
    r1 = 3140881249
    call fn_01e2ad0c
    r1 = r0
    r0 = r4
    call fn_01e2b95c
    r1 = 1042983595
    call fn_01e2ad0c
    r1 = r0
    r0 = r4
    call fn_01e2b95c
    r1 = r0
    r0 = r6
    call fn_01e2baa6
    r4 = r0
    r0 = r6
    r1 = r4
    call fn_01e2b95c
    r5 = r0
    r1 = 3221225472
    r0 = r4
    call fn_01e2ad0c
    r1 = r0
    r0 = r5
    call fn_01e2b3c2
    r4 = r0
    r0 = r6
    r1 = r10
    call fn_01e2baa6
    r1 = r0
    r0 = r7
    call fn_01e2baa6
    r5 = r0
    r0 = r6
    r1 = r5
    call fn_01e2b95c
    r1 = r0
    r0 = r5
    call fn_01e2ad0c
    r1 = r0
    r0 = r4
    call fn_01e2baa6
    r1 = r6
    call fn_01e2baa6
    r1 = r0
    r0 = 1065353216
    call fn_01e2baa6
    r1 = r8 << 23
    r1 += r0
    r2 = r1 >>> 23
    ifs (r2 > 0) goto .L_01e27ce2
    r1 = r8
    call fn_01e2a7e4
    r1 = r0
.L_01e27ce2:
    r0 = r9
    goto L_code_01e27758
#endif /* REPLACE_fn_01e277b0 */
#ifndef REPLACE_fn_01e27ce6

/* sub_01e27ce6 (tk5_imu_sleep_spo2, tk5_oem) @ 0x01e27ce6 */
.globl fn_01e27ce6
.type fn_01e27ce6, @function
fn_01e27ce6:
    r1 = r5 + 2147483648
    r0 = r8
    call fn_01e2ad0c
    r5 = r0
    r1 = r5
    call fn_01e2b95c
    r6 = r0
    r1 = 3196059648
    r0 = r5
    call fn_01e2b95c
    r1 = 1051372203
    call fn_01e2ad0c
    r1 = r0
    r0 = r5
    call fn_01e2b95c
    r1 = r0
    r0 = 1056964608
    call fn_01e2baa6
    r1 = r0
    r0 = r6
    call fn_01e2b95c
    r7 = r0
    r1 = 1069066752
    r0 = r5
    call fn_01e2b95c
    r6 = r0
    r1 = 921478512
    r0 = r5
    call fn_01e2b95c
    r5 = r0
    r1 = 3216550459
    r0 = r7
    call fn_01e2b95c
    r1 = r0
    r0 = r5
    call fn_01e2ad0c
    r9 = r0
    r0 = r6
    r1 = r9
    call fn_01e2ad0c
    r1 = -4096
    r8 = r0 & r1
    r0 = r8
    r1 = r6
    call fn_01e2baa6
    r1 = r0
    goto L_code_01e27a96
#endif /* REPLACE_fn_01e27ce6 */
#ifndef REPLACE_fn_01e27d7a

/* sub_01e27d7a (tk5_imu_sleep_spo2, tk5_oem) @ 0x01e27d7a */
.globl fn_01e27d7a
.type fn_01e27d7a, @function
fn_01e27d7a:
    [--sp] = {rets, r12-r4}
    sp += -20
    r5 = r0
    r7 = r5 & 2147483647
    r0 = 1061752792
    r4 = r1
    if (r7 > r0) goto .L_01e27d98
    [r4 + 0] = r5
    r6 = 0
    [r4 + 4] = r6
    goto .L_01e28038
.L_01e27d98:
    r0 = 1075235811
    if (r7 > r0) goto .L_01e27dda
    ifs (r5 < 1) goto .L_01e27f72
    r1 = 3217624960
    r0 = r5
    call fn_01e2ad0c
    r1 = 2147483632
    r1 &= r5
    r2 = 1070141392
    r6 = r0
    if (r1 != r2) goto .L_01e27fa6
    r1 = 3073721344
    call fn_01e2ad0c
    r6 = r0
    r5 = 2927993608
    goto .L_01e27fac
.L_01e27dda:
    r0 = 1128861568
    if (r7 > r0) goto .L_01e27f00
    r0 = r5
    call fn_01e2703a
    r9 = r0
    r1 = 1059256708
    call fn_01e2b95c
    r1 = 1056964608
    call fn_01e2ad0c
    call fn_01e2b57c
    r6 = r0
    call fn_01e2b602
    r8 = r0
    r1 = 3217624960
    call fn_01e2b95c
    r1 = r0
    r0 = r9
    call fn_01e2ad0c
    r9 = r0
    r1 = 926237763
    r0 = r8
    call fn_01e2b95c
    r11 = r0
    ifs (r6 > 31) goto .L_01e27e4a
    r0 = r6 << 2
    r1 = ro_01e39ba8
    r0 += r1
    r0 = [r0 + -4]
    r1 = 2147483392
    r1 &= r5
    if (r1 != r0) goto .L_01e27ffe
.L_01e27e4a:
    r0 = r9
    r1 = r11
    call fn_01e2baa6
    r1 = uextra(r0, p:23, l:8)
    r7 = r7 >> 23
    r1 = r7 - r1
    [r4 + 0] = r0
    ifs (r1 < 9) goto .L_01e28008
    r1 = 926237696
    r0 = r8
    call fn_01e2b95c
    r12 = r0
    r0 = r9
    r1 = r12
    call fn_01e2baa6
    r10 = r0
    r1 = 780509960
    r0 = r8
    call fn_01e2b95c
    r11 = r0
    r0 = r9
    r1 = r10
    call fn_01e2baa6
    r1 = r12
    call fn_01e2baa6
    r1 = r0
    r0 = r11
    call fn_01e2baa6
    r11 = r0
    r0 = r10
    r1 = r11
    call fn_01e2baa6
    r1 = uextra(r0, p:23, l:8)
    r1 = r7 - r1
    [r4 + 0] = r0
    r9 = r10
    ifs (r1 < 26) goto .L_01e28008
    r1 = 780509952
    r0 = r8
    call fn_01e2b95c
    r7 = r0
    r0 = r9
    r1 = r7
    call fn_01e2baa6
    r10 = r0
    r1 = 613232946
    r0 = r8
    call fn_01e2b95c
    r8 = r0
    r0 = r9
    r1 = r10
    call fn_01e2baa6
    r1 = r7
    call fn_01e2baa6
    r1 = r0
    r0 = r8
    call fn_01e2baa6
    r11 = r0
    r0 = r10
    r1 = r11
    call fn_01e2baa6
    [r4 + 0] = r0
    r9 = r10
    goto .L_01e28008
.L_01e27f00:
    if (r7 >= 2139095040) goto .L_01e27fca
    r0 = r7 >> 23
    r8 = r0 + -134
    r0 = r8 << 23
    r7 = r7 - r0
    r6 = 0
.L_01e27f14:
    r0 = r7
    call fn_01e2b57c
    call fn_01e2b602
    r1 = r0
    r0 = sp + 8
    [r0+r6] = r1
    r0 = r7
    call fn_01e2baa6
    r1 = 1132462080
    call fn_01e2b95c
    r6 += 4
    r7 = r0
    if (r6 != 8) goto .L_01e27f14
    [sp+16] = r7
    r0 = sp + 8
    r6 = r0 + 8
    r7 = 4
.L_01e27f44:
    r0 = [r6 ++= -4]
    r1 = 0
    call fn_01e2b08c
    r7 += -1
    if (r0 == 0) goto .L_01e27f44
    r0 = ro_01e39c28
    [sp+4] = r0
    r1 = 2
    r0 = sp + 8
    [sp] = r1
    r1 = r4
    r2 = r8
    r3 = r7
    call fn_01e2927c
    r6 = r0
    ifs (r5 > -1) goto .L_01e28038
    goto .L_01e2801c
.L_01e27f72:
    r1 = 1070141312
    r0 = r5
    call fn_01e2ad0c
    r1 = 2147483632
    r1 &= r5
    r2 = 1070141392
    r6 = r0
    if (r1 != r2) goto .L_01e27fda
    r1 = 926237696
    call fn_01e2ad0c
    r6 = r0
    r5 = 780509960
    goto .L_01e27fe0
.L_01e27fa6:
    r5 = 3073721411
.L_01e27fac:
    r1 = r5
    call fn_01e2ad0c
    r1 = r0
    [r4 + 0] = r1
    r0 = r6
    call fn_01e2baa6
    r1 = r0
    r0 = r5
    call fn_01e2ad0c
    [r4 + 4] = r0
    r6 = 1
    goto .L_01e28038
.L_01e27fca:
    r0 = r5
    r1 = r5
    call fn_01e2baa6
    [r4 + 4] = r0
    [r4 + 0] = r0
    r6 = 0
    goto .L_01e28038
.L_01e27fda:
    r5 = 926237763
.L_01e27fe0:
    r1 = r5
    call fn_01e2ad0c
    r1 = r0
    [r4 + 0] = r1
    r0 = r6
    call fn_01e2baa6
    r1 = r0
    r0 = r5
    call fn_01e2ad0c
    [r4 + 4] = r0
    r6 = -1
    goto .L_01e28038
.L_01e27ffe:
    r0 = r9
    r1 = r11
    call fn_01e2baa6
    [r4 + 0] = r0
.L_01e28008:
    r1 = [r4 + 0]
    r0 = r9
    call fn_01e2baa6
    r1 = r11
    call fn_01e2baa6
    [r4 + 4] = r0
    ifs (r5 > -1) goto .L_01e28038
.L_01e2801c:
    r1 = [r4 + 0]
    r0 = 2147483648
    call fn_01e2baa6
    [r4 + 0] = r0
    r1 = [r4 + 4]
    r0 = 2147483648
    call fn_01e2baa6
    [r4 + 4] = r0
    r6 = 0 - r6
.L_01e28038:
    r0 = r6
    sp += 20
    {pc, r12-r4} = [sp++]
#endif /* REPLACE_fn_01e27d7a */
#ifndef REPLACE_fn_01e2803e

/* sub_01e2803e (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2803e */
.globl fn_01e2803e
.type fn_01e2803e, @function
fn_01e2803e:
    [--sp] = {rets, r5, r4}
    r4 = r0
    r0 = r4 & 2147483647
    if (r0 >= 2139095040) goto .L_01e280b4
    if (r0 == 0) goto .L_01e280c4
    ifs (r4 <= -1) goto fn_01e280c8
    r1 = r0 >> 23
    r0 = r4 >> 23
    if (r1 != 0) goto .L_01e28064
    r0 += 1
    goto .L_01e28060
.L_01e2805c:
    r0 += -1
    r4 = r4 << 1
.L_01e28060:
    if ((r4 & 8388608) == 0) goto .L_01e2805c
.L_01e28064:
    r1 = 8388607
    r1 &= r4
    r1 |= 8388608
    r0 += -127
    r2 = r0 & 1
    r2 = r1 << r2
    r3 = 16777216
    r4 = 0
    r1 = 0
    goto .L_01e28092
.L_01e28082:
    r2 = r2 << 1
    r5 = r3 + r4
    ifs (r2 < r5) goto .L_01e28090
    r1 += r3
    r2 = r2 - r5
    r4 = r5 + r3
.L_01e28090:
    r3 = r3 >> 1
.L_01e28092:
    if (r3 != 0) goto .L_01e28082
    r4 = r1 & 1
    r3 = 0
    if (r2 == 0) goto .L_01e2809e
    r3 = r4
.L_01e2809e:
    r1 += r3
    r1 = r1 >>> 1
    r0 = r0 << 22
    r2 = 4286578688
    r0 &= r2
    r0 += r1
    r4 = r0 + 1056964608
    goto .L_01e280c4
.L_01e280b4:
    r0 = r4
    r1 = r4
    call fn_01e2b95c
    r1 = r4
    call fn_01e2ad0c
.globl L_code_01e280c2
L_code_01e280c2:
    r4 = r0
.L_01e280c4:
    r0 = r4
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e2803e */
#ifndef REPLACE_fn_01e280c8

/* sub_01e280c8 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e280c8 */
.globl fn_01e280c8
.type fn_01e280c8, @function
fn_01e280c8:
    r0 = r4
    r1 = r4
    call fn_01e2baa6
    r1 = r0
    call fn_01e2b3c2
    goto L_code_01e280c2
#endif /* REPLACE_fn_01e280c8 */
#ifndef REPLACE_fn_01e280d8

/* sub_01e280d8 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e280d8 */
.globl fn_01e280d8
.type fn_01e280d8, @function
fn_01e280d8:
    [--sp] = {rets, r15-r4}
    sp += -20
    r12 = r3
    r13 = r2
    r8 = r1
    r4 = r0
    r6 = r3 & 2147483647
    r0 = r6 | r2
    r11 = 1072693248
    r7 = 0
    if (r0 == 0) goto .L_01e2811e
    r5 = r1 & 2147483647
    r15 = r11 + 1073741824
    r0 = 3222274048
    r14 = r5 + r0
    if (r5 <= r15) goto fn_01e28126
.globl L_code_01e2810a
L_code_01e2810a:
    r0 = r14 | r4
    if (r0 == 0) goto .L_01e2811e
    r0 = ro_01e376f7
    call fn_01e2a88e
.globl L_code_01e2811a
L_code_01e2811a:
    r7 = r0
    r11 = r1
.globl L_code_01e2811e
L_code_01e2811e:
.L_01e2811e:
    r0 = r7
    r1 = r11
.globl L_code_01e28122
L_code_01e28122:
    sp += 20
    {pc, r15-r4} = [sp++]
#endif /* REPLACE_fn_01e280d8 */
#ifndef REPLACE_fn_01e28126

/* sub_01e28126 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e28126 */
.globl fn_01e28126
.type fn_01e28126, @function
fn_01e28126:
    r0 = 1
    r1 = 1
    if (r5 == r15) goto .L_01e28130
    r1 = 0
.L_01e28130:
    if (r4 != 0) goto .L_01e28134
    r0 = 0
.L_01e28134:
    if ((r0 & r1) != 0) goto L_code_01e2810a
    if (r6 > r15) goto L_code_01e2810a
    if (r2 == 0) goto .L_01e28144
    r0 = r15
    if (r6 == r0) goto L_code_01e2810a
.L_01e28144:
    ifs (r8 <= -1) goto .L_01e2814c
.L_01e28148:
    r7 = 0
    goto .L_01e28156
.L_01e2814c:
    r0 = r6 >> 22
    r7 = 2
    if (r0 <= 268) goto .L_01e281ba
.L_01e28156:
    if (r2 == 0) goto .L_01e282b8
.L_01e28158:
    r0 = r4
    r1 = r8
    call fn_01e26f3a
    r10 = r0
    r9 = r1
    if (r4 != 0) goto .L_01e28172
    if (r5 == 0) goto .L_01e28206
    r0 = r5 | 1073741824
    r1 = r15
    if (r0 == r1) goto .L_01e28206
.L_01e28172:
    r0 = r8 >> 31
    r14 = r0 + -1
    r0 = r7 | r14
    if (r0 == 0) goto .L_01e281a4
    r0 = 1105199105
    if (r6 < r0) goto .L_01e281e8
    r0 = r0 + 34603008
    if (r6 < r0) goto .L_01e2824e
    r0 = r5 >> 20
    if (r0 <= 1022) goto .L_01e28256
    r7 = 0
    ifs (r12 > 0) goto .L_01e28338
    r11 = 0
    goto L_code_01e2811e
.L_01e281a4:
    r0 = r4
    r1 = r8
    r2 = r4
    r3 = r8
.globl L_code_01e281ac
L_code_01e281ac:
    call fn_01e2ba9e
    r2 = r0
    r3 = r1
.L_01e281b4:
    call fn_01e2b094
    goto L_code_01e2811a
.L_01e281ba:
    r0 = r6 >> 20
    if (r0 < 1023) goto .L_01e28148
    r1 = r0 + -1023
    ifs (r1 < 21) goto .L_01e2829a
    r1 = 1075
    r1 = r1 - r0
    r0 = r2 >> r1
    r1 = r0 << r1
    r7 = 0
    if (r1 != r2) goto .L_01e28156
    r0 = r0 & 1
    r7 = 2 - r0
    goto .L_01e28156
.L_01e281e8:
    r0 = r5 >> 20
    r6 = 0
    if (r0 != 0) goto .L_01e28262
    r3 = r11 + 55574528
    r2 = 0
    r0 = r10
    r1 = r9
    call fn_01e2b68a
    r10 = r0
    r5 = r1
    r0 = -53
    goto .L_01e28264
.L_01e28206:
    r4 = r7
    r1 = r11
    r0 = 0
    r2 = r10
    r3 = r9
    call fn_01e2b094
    r7 = r0
    r11 = r1
    ifs (r12 < 0) goto .L_01e2821e
    r11 = r9
.L_01e2821e:
    ifs (r12 < 0) goto .L_01e28224
    r7 = r10
.L_01e28224:
    ifs (r8 > -1) goto L_code_01e2811e
    r5 = r4
    r0 = r5 | r14
    if (r0 == 0) goto fn_01e28a5a
    r0 = 0
    r1 = 2147483648
    r2 = r7
    r3 = r11
    call fn_01e2ba9e
    if (r5 == 1) goto .L_01e28246
    r1 = r11
.L_01e28246:
    if (r4 == 1) goto L_code_01e28122
    r0 = r7
    goto L_code_01e28122
.L_01e2824e:
    r0 = r11 + -2
    if (r5 > r0) goto .L_01e2832a
.L_01e28256:
    r0 = r12 >>> 31
    r1 = r15
    r11 = r0 & r1
    goto .L_01e282ee
.L_01e28262:
    r0 = 0
.L_01e28264:
    r1 = 1048575
    r1 &= r5
    r2 = r11
    r4 = r1 | r2
    r2 = r5 >>> 20
    r0 += r2
    r2 = 235663
    r3 = r0 + -1023
    [sp+16] = r7
    [sp+12] = r14
    if (r1 < r2) goto .L_01e28342
    r0 = 767610
    if (r1 >= r0) goto .L_01e2833c
    [sp] = r3
    r6 = 1
    goto .L_01e28344
.L_01e2829a:
    r7 = 0
    if (r2 != 0) goto .L_01e28158
    r1 = 1043
    r1 = r1 - r0
    r0 = r6 >> r1
    r1 = r0 << r1
    if (r1 != r6) goto .L_01e282b8
    r0 = r0 & 1
    r7 = 2 - r0
.L_01e282b8:
    r0 = r15
    if (r6 != r0) goto .L_01e282de
    r0 = r14 | r4
    if (r0 == 0) goto .L_01e282ee
    r0 = r5 >> 20
    if (r0 < 1023) goto .L_01e28302
    ifs (r3 > -1) goto .L_01e282d2
    r13 = 0
.L_01e282d2:
    ifs (r3 > -1) goto .L_01e282d8
    r12 = 0
.L_01e282d8:
    r7 = r13
    r11 = r12
    goto L_code_01e2811e
.L_01e282de:
    r0 = r11
    if (r6 != r0) goto .L_01e282f2
    ifs (r3 <= -1) goto .L_01e28988
    r7 = r4
    r11 = r8
    goto L_code_01e2811e
.L_01e282ee:
    r7 = 0
    goto L_code_01e2811e
.L_01e282f2:
    if (r3 != 1073741824) goto .L_01e28312
    r0 = r4
    r1 = r8
    r2 = r4
    r3 = r8
    goto .L_01e28980
.L_01e28302:
    r0 = r3 >>> 31
    r7 = r0 & r2
    r1 = r3 ^ 2147483648
    r11 = r0 & r1
    goto L_code_01e2811e
.L_01e28312:
    ifs (r8 < 0) goto .L_01e28158
    r0 = 1071644672
    if (r3 != r0) goto .L_01e28158
    r0 = r4
    r1 = r8
    call fn_01e28e5e
    goto L_code_01e2811a
.L_01e2832a:
    r0 += 3
    if (r5 < r0) goto .L_01e28992
    r7 = 0
    ifs (r12 > 0) goto .L_01e28338
    r15 = 0
.L_01e28338:
    r11 = r15
    goto L_code_01e2811e
.L_01e2833c:
    r4 = r4 - 1048576
    r3 += 1
.L_01e28342:
    [sp] = r3
.L_01e28344:
    r1 = r6 << 3
    [sp+8] = r1
    r0 = ro_01e39f40
    r0 += r1
    r8 = [r0 + 0]
    r9 = [r0 + 4]
    r0 = r10
    r1 = r4
    r2 = r8
    r3 = r9
    call fn_01e2ba9e
    r11 = r0
    r15 = r1
    r0 = r8
    r1 = r9
    r2 = r10
    r3 = r4
    call fn_01e2a9fe
    r2 = r0
    r3 = r1
    r1 = 1072693248
    r0 = 0
    call fn_01e2b094
    r5 = r0
    r7 = r1
    r0 = r11
    r1 = r15
    r2 = r5
    r3 = r7
    call fn_01e2b68a
    [sp+4] = r0
    r14 = r1
    r0 = r6 << 18
    r1 = r4 >>> 1
    r1 |= 536870912
    r0 += r1
    r6 = r0 + 524288
    r0 = 0
    r1 = r6
    r2 = r8
    r3 = r9
    call fn_01e2ba9e
    r2 = r0
    r3 = r1
    r0 = r10
    r1 = r4
    call fn_01e2ba9e
    r2 = 0
    r3 = r14
    call fn_01e2b68a
    r4 = r0
    r8 = r1
    r0 = 0
    r2 = 0
    r1 = r6
    r3 = r14
    call fn_01e2b68a
    r2 = r0
    r3 = r1
    r0 = r11
    r1 = r15
    call fn_01e2ba9e
    r2 = r4
    r3 = r8
    call fn_01e2ba9e
    r2 = r0
    r3 = r1
    r0 = r5
    r1 = r7
    call fn_01e2b68a
    r10 = r0
    r11 = r1
    r9 = [sp+4]
    r0 = r9
    r1 = r14
    r2 = r9
    r3 = r14
    call fn_01e2b68a
    r4 = r0
    r5 = r1
    r2 = 1246056175
    r3 = 1070235176
    call fn_01e2b68a
    r2 = 2479479653
    r3 = 1070433866
    call fn_01e2a9fe
    r2 = r0
    r3 = r1
    r0 = r4
    r1 = r5
    call fn_01e2b68a
    r2 = 2837266689
    r3 = 1070691424
    call fn_01e2a9fe
    r2 = r0
    r3 = r1
    r0 = r4
    r1 = r5
    call fn_01e2b68a
    r2 = 1368335949
    r3 = 1070945621
    call fn_01e2a9fe
    r2 = r0
    r3 = r1
    r0 = r4
    r1 = r5
    call fn_01e2b68a
    r2 = 3681528831
    r3 = 1071345078
    call fn_01e2a9fe
    r2 = r0
    r3 = r1
    r0 = r4
    r1 = r5
    call fn_01e2b68a
    r2 = 858993411
    r3 = 1071854387
    call fn_01e2a9fe
    r6 = r0
    r7 = r1
    r0 = r4
    r1 = r5
    r2 = r4
    r3 = r5
    call fn_01e2b68a
    r2 = r6
    r3 = r7
    call fn_01e2b68a
    r4 = r0
    r5 = r1
    r2 = 0
    r0 = r9
    r1 = r14
    r3 = r14
    call fn_01e2a9fe
    r2 = r10
    r3 = r11
    call fn_01e2b68a
    r2 = r4
    r3 = r5
    call fn_01e2a9fe
    r8 = r0
    r7 = r1
    r0 = 0
    r2 = 0
    r1 = r14
    r3 = r14
    call fn_01e2b68a
    r6 = r0
    r5 = r1
    r3 = 1074266112
    r2 = 0
    call fn_01e2a9fe
    r2 = r8
    r3 = r7
    call fn_01e2a9fe
    r4 = r1
    r3 = 3221749760
    r0 = 0
    r2 = 0
    call fn_01e2a9fe
    r2 = r6
    r3 = r5
    call fn_01e2ba9e
    r2 = r0
    r3 = r1
    r0 = r8
    r1 = r7
    call fn_01e2ba9e
    r2 = r0
    r3 = r1
    r0 = r9
    r1 = r14
    call fn_01e2b68a
    r5 = r0
    r6 = r1
    r2 = 0
    r0 = r10
    r1 = r11
    r3 = r4
    call fn_01e2b68a
    r2 = r5
    r3 = r6
    call fn_01e2a9fe
    r5 = r0
    r7 = r1
    r0 = 0
    r2 = 0
    r1 = r14
    r3 = r4
    call fn_01e2b68a
    r4 = r0
    r6 = r1
    r2 = r5
    r3 = r7
    call fn_01e2a9fe
    r9 = r1
    r0 = 0
    r2 = r4
    r3 = r6
    call fn_01e2ba9e
    r2 = r0
    r3 = r1
    r0 = r5
    r1 = r7
    call fn_01e2ba9e
    r2 = 3694789629
    r4 = 1072613129
    r3 = r4
    call fn_01e2b68a
    r5 = r0
    r6 = r1
    r2 = 341508597
    r3 = 3191746528
    r0 = 0
    r1 = r9
    call fn_01e2b68a
    r2 = r0
    r3 = r1
    r0 = r5
    r1 = r6
    call fn_01e2a9fe
    r2 = ro_01e39f50
    r7 = [sp+8]
    r3 = r7 + r2
    r2 = [r3 + 0]
    r3 = [r3 + 4]
    r5 = r0
    r6 = r1
    r0 = r2
    r1 = r3
    r2 = r5
    r3 = r6
    call fn_01e2a9fe
    r11 = r0
    r8 = r1
    r0 = 0
    r2 = 3758096384
    r1 = r9
    r3 = r4
    call fn_01e2b68a
    r14 = r0
    r9 = r1
    r2 = r11
    r3 = r8
    call fn_01e2a9fe
    r2 = ro_01e39f60
    r2 += r7
    r15 = [r2 + 0]
    r6 = [r2 + 4]
    r2 = r0
    r3 = r1
    r0 = r15
    r1 = r6
    call fn_01e2a9fe
    r4 = r0
    r7 = r1
    r0 = [sp]
    call fn_01e2b5c8
    r5 = r0
    r10 = r1
    r2 = r4
    r3 = r7
    call fn_01e2a9fe
    r0 = 0
    r2 = r5
    r3 = r10
    r4 = r8
    r8 = r1
    call fn_01e2ba9e
    r2 = r15
    r15 = 0
    r3 = r6
    call fn_01e2ba9e
    r2 = r14
    r3 = r9
    call fn_01e2ba9e
    r2 = r0
    r3 = r1
    r14 = [sp+12]
.L_01e28642:
    r0 = r11
    r1 = r4
    call fn_01e2ba9e
    r4 = r0
    r5 = r1
    r2 = 0
    r0 = r13
    r1 = r12
    r3 = r12
    call fn_01e2ba9e
    r2 = r15
    r3 = r8
    call fn_01e2b68a
    r6 = r0
    r7 = r1
    r0 = r4
    r1 = r5
    r2 = r13
    r3 = r12
    call fn_01e2b68a
    r2 = r0
    r3 = r1
    r0 = r6
    r1 = r7
    call fn_01e2a9fe
    r10 = r0
    r11 = r1
    r0 = 0
    r1 = r12
    r2 = r15
    r3 = r8
    call fn_01e2b68a
    r4 = r0
    r5 = r1
    r2 = r10
    r3 = r11
    call fn_01e2a9fe
    r2 = [sp+16]
    r2 += -1
    r2 = r2 | r14
    r7 = r0
    r6 = r1
    if (r2 == 0) goto .L_01e286b0
    r9 = 1072693248
    goto .L_01e286b6
.L_01e286b0:
    r9 = 3220176896
.L_01e286b6:
    r0 = 1083179008
    ifs (r6 < r0) goto .L_01e2870e
    r0 = 3211788288
    r0 += r6
    r0 |= r7
    if (r0 != 0) goto .L_01e28700
    r2 = 1697350398
    r3 = 1016534343
    r0 = r10
    r1 = r11
    call fn_01e2a9fe
    r8 = r0
    r12 = r1
    r0 = r7
    r1 = r6
    r2 = r4
    r3 = r5
    call fn_01e2ba9e
    r2 = r0
    r3 = r1
    r0 = r8
    r1 = r12
    call fn_01e2aff0
    ifs (r0 < 1) goto .L_01e2874a
.L_01e28700:
    r4 = 2281731484
    r5 = 2117592124
    goto .L_01e28970
.L_01e2870e:
    r0 = 2147482624
    r0 &= r6
    r1 = 1083231232
    if (r0 < r1) goto .L_01e2874a
    r0 = 1064252416
    r0 += r6
    r0 |= r7
    if (r0 != 0) goto .L_01e28964
    r0 = r7
    r1 = r6
    r2 = r4
    r3 = r5
    call fn_01e2ba9e
    r2 = r0
    r3 = r1
    r0 = r10
    r1 = r11
    call fn_01e2ae9c
    ifs (r0 <= 0) goto .L_01e28964
.L_01e2874a:
    r0 = r6 & 2147483647
    r1 = 1071644673
    r8 = 0
    if (r0 < r1) goto .L_01e287a8
    r0 = r0 >> 20
    r0 = r0 + -1022
    r1 = 1048576
    r0 = r1 >> r0
    r0 += r6
    r1 = uextra(r0, p:20, l:11)
    r2 = 1043
    r3 = r2 - r1
    r2 = 1048575
    r7 = r0 & r2
    r7 |= 1048576
    r3 = r7 >> r3
    r8 = 0 - r3
    ifs (r6 < 0) goto .L_01e2878e
    r8 = r3
.L_01e2878e:
    r1 = r1 + -1023
    r1 = r2 >> r1
    r3 = r0 & ~r1
    r2 = 0
    r0 = r4
    r1 = r5
    call fn_01e2ba9e
    r4 = r0
    r5 = r1
.L_01e287a8:
    r0 = r10
    r1 = r11
    r2 = r4
    r3 = r5
    call fn_01e2a9fe
    r6 = r1
    r0 = 0
    r2 = r4
    r3 = r5
    call fn_01e2ba9e
    r2 = r0
    r3 = r1
    r0 = r10
    r1 = r11
    call fn_01e2ba9e
    r2 = 4277811695
    r3 = 1072049730
    call fn_01e2b68a
    r4 = r0
    r5 = r1
    r2 = 212364345
    r3 = 3189791841
    r0 = 0
    r1 = r6
    call fn_01e2b68a
    r2 = r0
    r3 = r1
    r0 = r4
    r1 = r5
    call fn_01e2a9fe
    r11 = r0
    r10 = r1
    r3 = 1072049731
    r0 = 0
    r2 = 0
    r1 = r6
    call fn_01e2b68a
    r12 = r0
    r13 = r1
    r2 = r11
    r3 = r10
    call fn_01e2a9fe
    r14 = r0
    r15 = r1
    r2 = r14
    r3 = r15
    call fn_01e2b68a
    r4 = r0
    r5 = r1
    r2 = 1925096656
    r3 = 1046886249
    call fn_01e2b68a
    r2 = 3318901745
    r3 = 3199974721
    call fn_01e2a9fe
    r2 = r0
    r3 = r1
    r0 = r4
    r1 = r5
    call fn_01e2b68a
    r2 = 2938494508
    r3 = 1058100842
    call fn_01e2a9fe
    r2 = r0
    r3 = r1
    r0 = r4
    r1 = r5
    call fn_01e2b68a
    r2 = 381599123
    r3 = 3211182444
    call fn_01e2a9fe
    r2 = r0
    r3 = r1
    r0 = r4
    r1 = r5
    call fn_01e2b68a
    r2 = 1431655742
    r3 = 1069897045
    call fn_01e2a9fe
    r2 = r0
    r3 = r1
    r0 = r4
    r1 = r5
    call fn_01e2b68a
    r2 = r0
    r3 = r1
    r0 = r14
    r1 = r15
    call fn_01e2ba9e
    r4 = r0
    r5 = r1
    r0 = r14
    r1 = r15
    r2 = r4
    r3 = r5
    call fn_01e2b68a
    r6 = r0
    r7 = r1
    r2 = 0
    r3 = 3221225472
    r0 = r4
    r1 = r5
    call fn_01e2a9fe
    r2 = r0
    r3 = r1
    r0 = r6
    r1 = r7
    call fn_01e2b094
    r4 = r0
    r5 = r1
    r0 = r14
    r1 = r15
    r2 = r12
    r3 = r13
    call fn_01e2ba9e
    r2 = r0
    r3 = r1
    r0 = r11
    r1 = r10
    call fn_01e2ba9e
    r6 = r0
    r7 = r1
    r0 = r14
    r1 = r15
    r2 = r6
    r3 = r7
    call fn_01e2b68a
    r2 = r0
    r3 = r1
    r0 = r6
    r1 = r7
    call fn_01e2a9fe
    r2 = r0
    r3 = r1
    r0 = r4
    r1 = r5
    call fn_01e2ba9e
    r2 = r14
    r3 = r15
    call fn_01e2ba9e
    r2 = r0
    r3 = r1
    r1 = 1072693248
    r0 = 0
    call fn_01e2ba9e
    r2 = r8 << 20
    r3 = r1 + r2
    r4 = r3 >>> 20
    r2 = r0
    ifs (r4 > 0) goto .L_01e2895e
    r2 = r8
    call fn_01e2a898
    r2 = r0
    r3 = r1
.L_01e2895e:
    r0 = 0
    r1 = r9
    goto .L_01e28980
.L_01e28964:
    r4 = 3271095129
    r5 = 27618847
.L_01e28970:
    r0 = 0
    r1 = r9
    r2 = r4
    r3 = r5
    call fn_01e2b68a
    r2 = r4
    r3 = r5
.L_01e28980:
    call fn_01e2b68a
    goto L_code_01e2811a
.L_01e28988:
    r1 = r0
    r0 = 0
    r2 = r4
    r3 = r8
    goto .L_01e281b4
.L_01e28992:
    [sp+16] = r7
    r3 = r11 + 2147483648
    r2 = 0
    r15 = 0
    r0 = r10
    r1 = r9
    call fn_01e2a9fe
    r6 = r0
    r5 = r1
    r3 = 3218079744
    r2 = 0
    call fn_01e2b68a
    r3 = 1070945621
    r2 = 1431655765
    call fn_01e2a9fe
    r2 = r0
    r3 = r1
    r0 = r6
    r1 = r5
    call fn_01e2b68a
    r2 = r0
    r3 = r1
    r1 = 1071644672
    r0 = 0
    call fn_01e2ba9e
    r7 = r0
    r4 = r1
    r0 = r6
    r1 = r5
    r2 = r6
    r3 = r5
    call fn_01e2b68a
    r2 = r7
    r3 = r4
    call fn_01e2b68a
    r2 = 1697350398
    r3 = 3220641095
    call fn_01e2b68a
    r7 = r0
    r4 = r1
    r2 = 4166901572
    r3 = 1045736971
    r0 = r6
    r1 = r5
    call fn_01e2b68a
    r2 = r7
    r3 = r4
    call fn_01e2a9fe
    r11 = r0
    r4 = r1
    r3 = 1073157447
    r2 = 1610612736
    r0 = r6
    r1 = r5
    call fn_01e2b68a
    r6 = r0
    r5 = r1
    r2 = r11
    r3 = r4
    call fn_01e2a9fe
    r8 = r1
    r0 = 0
    r2 = r6
    r3 = r5
    call fn_01e2ba9e
    r2 = r0
    r3 = r1
    goto .L_01e28642
#endif /* REPLACE_fn_01e28126 */
#ifndef REPLACE_fn_01e28a5a

/* sub_01e28a5a (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e28a5a */
.globl fn_01e28a5a
.type fn_01e28a5a, @function
fn_01e28a5a:
    r0 = r7
    r1 = r11
    r2 = r7
    r3 = r11
    goto L_code_01e281ac
#endif /* REPLACE_fn_01e28a5a */
#ifndef REPLACE_fn_01e28a66

/* sub_01e28a66 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e28a66 */
.globl fn_01e28a66
.type fn_01e28a66, @function
fn_01e28a66:
    [--sp] = {rets, r15-r4}
    sp += -36
    r15 = r1
    r4 = r1 & 2147483647
    r1 = 1072243195
    r13 = r2
    r7 = r0
    if (r4 > r1) goto .L_01e28a8c
    [r2 + 0] = r7
    [r2 + 4] = r15
    r6 = 0
    [r2 + 12] = r6
    [r2 + 8] = r6
    goto .L_01e28e58
.L_01e28a8c:
    r0 = 1073928571
    if (r4 > r0) goto .L_01e28adc
    ifs (r15 < 1) goto .L_01e28cac
    r2 = 1413480448
    r3 = 3220775419
    r0 = r7
    r1 = r15
    call fn_01e2a9fe
    r2 = 1073291771
    r5 = r0
    r7 = r1
    if (r4 != r2) goto .L_01e28ce8
    r3 = 3184571489
    r2 = 442499072
    call fn_01e2a9fe
    r5 = r0
    r7 = r1
    r8 = 771977331
    r6 = 3148028298
    goto .L_01e28cf4
.L_01e28adc:
    r0 = r1 + 22020096
    if (r4 > r0) goto .L_01e28c84
    r0 = r7
    r1 = r15
    call fn_01e26f3a
    r7 = r0
    r10 = r1
    r2 = 1841940611
    r3 = 1071931184
    call fn_01e2b68a
    r3 = 1071644672
    r2 = 0
    call fn_01e2a9fe
    call fn_01e2b538
    r6 = r0
    call fn_01e2b5c8
    r9 = r0
    r8 = r1
    r2 = 1413480448
    r3 = 3220775419
    call fn_01e2b68a
    r2 = r0
    r3 = r1
    r0 = r7
    r1 = r10
    call fn_01e2a9fe
    r7 = r0
    r10 = r1
    r2 = 442655537
    r3 = 1037087841
    r0 = r9
    r1 = r8
    call fn_01e2b68a
    r11 = r0
    r12 = r1
    ifs (r6 > 31) goto .L_01e28b68
    r0 = r6 << 2
    r1 = ro_01e39f70
    r0 += r1
    r0 = [r0 + -4]
    if (r4 != r0) goto .L_01e28de8
.L_01e28b68:
    r0 = r7
    r1 = r10
    r2 = r11
    r3 = r12
    call fn_01e2ba9e
    [r13 + 4] = r1
    r1 = uextra(r1, p:20, l:11)
    r2 = r4 >> 20
    r1 = r2 - r1
    [r13 + 0] = r0
    ifs (r1 < 17) goto .L_01e28dfc
    r3 = 1037087841
    [sp+8] = r2
    r2 = 442499072
    r0 = r9
    r1 = r8
    call fn_01e2b68a
    r5 = r0
    r11 = r1
    r0 = r7
    r1 = r10
    r2 = r5
    r3 = r11
    call fn_01e2ba9e
    r4 = r0
    r14 = r1
    r0 = r7
    r1 = r10
    r2 = r4
    r3 = r14
    call fn_01e2ba9e
    r2 = r5
    r3 = r11
    call fn_01e2ba9e
    r5 = r0
    r7 = r1
    r2 = 771977331
    r3 = 1000544650
    r0 = r9
    r1 = r8
    call fn_01e2b68a
    r2 = r5
    r3 = r7
    call fn_01e2ba9e
    r11 = r0
    r12 = r1
    r0 = r4
    r1 = r14
    r2 = r11
    r3 = r12
    call fn_01e2ba9e
    [r13 + 4] = r1
    r1 = uextra(r1, p:20, l:11)
    r2 = [sp+8]
    r1 = r2 - r1
    [r13 + 0] = r0
    r10 = r14
    r7 = r4
    ifs (r1 < 50) goto .L_01e28dfc
    r3 = 1000544650
    r2 = 771751936
    r0 = r9
    r1 = r8
    call fn_01e2b68a
    r5 = r0
    r11 = r1
    r0 = r7
    r1 = r10
    r2 = r5
    r3 = r11
    call fn_01e2ba9e
    r4 = r0
    r14 = r1
    r0 = r7
    r1 = r10
    r2 = r4
    r3 = r14
    call fn_01e2ba9e
    r2 = r5
    r3 = r11
    call fn_01e2ba9e
    r5 = r0
    r7 = r1
    r2 = 622873025
    r3 = 964395930
    r0 = r9
    r1 = r8
    call fn_01e2b68a
    r2 = r5
    r3 = r7
    call fn_01e2ba9e
    r11 = r0
    r12 = r1
    r0 = r4
    r1 = r14
    r2 = r11
    r3 = r12
    call fn_01e2ba9e
    [r13 + 4] = r1
    [r13 + 0] = r0
    r7 = r4
    r10 = r14
    goto .L_01e28dfc
.L_01e28c84:
    r0 = r4 >> 20
    if (r0 < 2047) goto .L_01e28d28
    r0 = r7
    r1 = r15
    r2 = r7
    r3 = r15
    call fn_01e2ba9e
    [r13 + 12] = r1
    [r13 + 8] = r0
    [r13 + 4] = r1
    [r13 + 0] = r0
    r6 = 0
    goto .L_01e28e58
.L_01e28cac:
    r2 = 1413480448
    r6 = r1 + 1048576
    r0 = r7
    r1 = r15
    r3 = r6
    call fn_01e2a9fe
    r5 = r0
    r7 = r1
    if (r4 != r6) goto .L_01e28da8
    r3 = 1037087841
    r2 = 442499072
    call fn_01e2a9fe
    r5 = r0
    r7 = r1
    r8 = 771977331
    r6 = 1000544650
    goto .L_01e28db4
.L_01e28ce8:
    r8 = 442655537
    r6 = 3184571489
.L_01e28cf4:
    r2 = r8
    r3 = r6
    call fn_01e2a9fe
    r2 = r0
    r3 = r1
    [r13 + 4] = r3
    [r13 + 0] = r2
    r0 = r5
    r1 = r7
    call fn_01e2ba9e
    r2 = r0
    r3 = r1
    r0 = r8
    r1 = r6
    call fn_01e2a9fe
    [r13 + 12] = r1
    [r13 + 8] = r0
    r6 = 1
    goto .L_01e28e58
.L_01e28d28:
    r8 = r0 + -1046
    r0 = r8 << 20
    r5 = r4 - r0
    r4 = 0
    r6 = 1097859072
.L_01e28d3a:
    r0 = r7
    r1 = r5
    call fn_01e2b538
    call fn_01e2b5c8
    r2 = r0
    r3 = r1
    r0 = sp + 12
    r0 += r4
    [r0 + 4] = r3
    [r0 + 0] = r2
    r0 = r7
    r1 = r5
    call fn_01e2ba9e
    r2 = 0
    r3 = r6
    call fn_01e2b68a
    r4 += 8
    r7 = r0
    r5 = r1
    if (r4 != 16) goto .L_01e28d3a
    [sp+28] = r7
    [sp+32] = r5
    r0 = sp + 12
    r4 = r0 + 16
    r5 = 4
.L_01e28d76:
    r0 = [r4 + 0]
    r1 = [r4 + 4]
    r2 = 0
    r3 = 0
    call fn_01e2afea
    r4 += -8
    r5 += -1
    if (r0 == 0) goto .L_01e28d76
    r0 = ro_01e39ff0
    [sp+4] = r0
    r1 = 2
    r0 = sp + 12
    [sp] = r1
    r1 = r13
    r2 = r8
    r3 = r5
    call fn_01e29b40
    r6 = r0
    ifs (r15 > -1) goto .L_01e28e58
    goto .L_01e28e20
.L_01e28da8:
    r8 = 442655537
    r6 = 1037087841
.L_01e28db4:
    r2 = r8
    r3 = r6
    call fn_01e2a9fe
    r2 = r0
    r3 = r1
    [r13 + 4] = r3
    [r13 + 0] = r2
    r0 = r5
    r1 = r7
    call fn_01e2ba9e
    r2 = r0
    r3 = r1
    r0 = r8
    r1 = r6
    call fn_01e2a9fe
    [r13 + 12] = r1
    [r13 + 8] = r0
    r6 = -1
    goto .L_01e28e58
.L_01e28de8:
    r0 = r7
    r1 = r10
    r2 = r11
    r3 = r12
    call fn_01e2ba9e
    [r13 + 4] = r1
    [r13 + 0] = r0
.L_01e28dfc:
    r2 = [r13 + 0]
    r3 = [r13 + 4]
    r0 = r7
    r1 = r10
    call fn_01e2ba9e
    r2 = r11
    r3 = r12
    call fn_01e2ba9e
    [r13 + 12] = r1
    [r13 + 8] = r0
    ifs (r15 > -1) goto .L_01e28e58
.L_01e28e20:
    r2 = [r13 + 0]
    r3 = [r13 + 4]
    r0 = 0
    r1 = 2147483648
    call fn_01e2ba9e
    [r13 + 4] = r1
    [r13 + 0] = r0
    r2 = [r13 + 8]
    r3 = [r13 + 12]
    r0 = 0
    r1 = 2147483648
    call fn_01e2ba9e
    [r13 + 12] = r1
    [r13 + 8] = r0
    r6 = 0 - r6
.L_01e28e58:
    r0 = r6
    sp += 36
    {pc, r15-r4} = [sp++]
#endif /* REPLACE_fn_01e28a66 */
#ifndef REPLACE_fn_01e28e5e

/* sub_01e28e5e (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e28e5e */
.globl fn_01e28e5e
.type fn_01e28e5e, @function
fn_01e28e5e:
    [--sp] = {rets, r9-r4}
    r5 = r1
    r1 = 2146435072
    r2 = r5 & r1
    r4 = r0
    if (r2 != r1) goto .L_01e28e8a
    r1 = r5
    r2 = r4
    r3 = r5
    call fn_01e2b68a
    r2 = r4
    r3 = r5
    call fn_01e2a9fe
.globl L_code_01e28e84
L_code_01e28e84:
    r4 = r0
    r5 = r1
    goto .L_01e28f8e
.L_01e28e8a:
    ifs (r5 <= 0) goto .L_01e28e96
    r1 = r5 >> 20
    r0 = r5
    if (r1 != 0) goto .L_01e28ece
    goto .L_01e28ea4
.L_01e28e96:
    r0 = r5 & 2147483647
    r0 |= r4
    if (r0 == 0) goto .L_01e28f8e
    r0 = 0
    ifs (r5 <= -1) goto fn_01e28f94
.L_01e28ea4:
    r1 = 0
    goto .L_01e28eae
.L_01e28ea8:
    r0 = r4 >> 11
    r4 = r4 << 21
    r1 += -21
.L_01e28eae:
    if (r0 == 0) goto .L_01e28ea8
    r2 = 0
    goto .L_01e28eb8
.L_01e28eb4:
    r2 += 1
    r0 = r0 << 1
.L_01e28eb8:
    if ((r0 & 1048576) == 0) goto .L_01e28eb4
    r3 = 32 - r2
    r3 = r4 >> r3
    r4 <<= r2
    r5 = r3 | r0
    r0 = r1 - r2
    r1 = r0 + 1
.L_01e28ece:
    r0 = 1048575
    r0 &= r5
    r5 = r1 + -1023
    r0 |= 1048576
    if ((r5 & 1) == 0) goto .L_01e28eea
    r1 = r4 >> 31
    r1 <= insert(r0, p:1, l:31)
    r4 = r4 << 1
    r0 = r1
.L_01e28eea:
    r2 = r4 >> 31
    r2 <= insert(r0, p:1, l:31)
    r1 = 0
    r6 = 2097152
    r9 = 0
    goto .L_01e28f14
.L_01e28efa:
    r0 = r1 + r6
    ifs (r2 < r0) goto .L_01e28f06
    r9 += r6
    r2 = r2 - r0
    r1 = r0 + r6
.L_01e28f06:
    r0 = uextra(r4, p:30, l:1)
    r0 <= insert(r2, p:1, l:31)
    r6 = r6 >> 1
    r4 = r3
    r2 = r0
.L_01e28f14:
    r3 = r4 << 1
    if (r6 != 0) goto .L_01e28efa
    r8 = r5 >> 1
    r6 = 2147483648
    r4 = 0
    r7 = 0
.L_01e28f24:
    r5 = r7 + r6
    ifs (r2 > r1) goto .L_01e28f32
    if (r3 < r5) goto .L_01e28f52
    if (r2 != r1) goto .L_01e28f52
.L_01e28f32:
    r0 = 1
    r7 = 1
    if (r3 < r5) goto .L_01e28f3c
    r7 = 0
.L_01e28f3c:
    r2 = r2 - r7
    r2 = r2 - r1
    r4 += r6
    r3 = r3 - r5
    r7 = r5 + r6
    ifs (r7 > -1) goto .L_01e28f4c
    r0 = 0
.L_01e28f4c:
    r5 = r5 >> 31
    r0 &= r5
    r1 += r0
.L_01e28f52:
    r0 = r2
    r2 = r3 >> 31
    r2 <= insert(r0, p:1, l:31)
    r6 = r6 >> 1
    r3 = r3 << 1
    if (r6 != 0) goto .L_01e28f24
    r0 = r2 | r3
    if (r0 == 0) goto .L_01e28f76
    if (r4 == -1) goto .L_01e28f72
    r0 = r4 & 1
    r4 += r0
    goto .L_01e28f76
.L_01e28f72:
    r9 += 1
    r4 = 0
.L_01e28f76:
    r4 = r4 >> 1
    r4 <= insert(r9, p:31, l:1)
    r0 = r9 >>> 1
    r1 = r8 << 20
    r0 += r1
    r1 = 1071644672
    r5 = r0 + r1
.L_01e28f8e:
    r0 = r4
    r1 = r5
    {pc, r9-r4} = [sp++]
#endif /* REPLACE_fn_01e28e5e */
#ifndef REPLACE_fn_01e28f94

/* sub_01e28f94 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e28f94 */
.globl fn_01e28f94
.type fn_01e28f94, @function
fn_01e28f94:
    r0 = r4
    r1 = r5
    r2 = r4
    r3 = r5
    call fn_01e2ba9e
    r2 = r0
    r3 = r1
    call fn_01e2b094
    goto L_code_01e28e84
#endif /* REPLACE_fn_01e28f94 */
#ifndef REPLACE_fn_01e28faa

/* sub_01e28faa (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e28faa */
.globl fn_01e28faa
.type fn_01e28faa, @function
fn_01e28faa:
    [--sp] = {rets, r14-r4}
    r8 = r3
    r9 = r2
    r6 = r1
    r14 = r0
    call fn_01e2b538
    r11 = r6 & 2147483647
    if (r0 != 0) goto fn_01e28fce
    if (r11 >= 1044381696) goto fn_01e28fce
    r1 = 1072693248
    r0 = 0
    {pc, r14-r4} = [sp++]
#endif /* REPLACE_fn_01e28faa */
#ifndef REPLACE_fn_01e28fce

/* sub_01e28fce (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e28fce */
.globl fn_01e28fce
.type fn_01e28fce, @function
fn_01e28fce:
    r0 = r14
    r1 = r6
    r2 = r14
    r3 = r6
    call fn_01e2b68a
    r4 = r0
    r5 = r1
    r2 = 3196598484
    r3 = 3181968105
    call fn_01e2b68a
    r2 = 3182735812
    r3 = 1042411166
    call fn_01e2a9fe
    r2 = r0
    r3 = r1
    r0 = r4
    r1 = r5
    call fn_01e2b68a
    r2 = 2157728429
    r3 = 3197271631
    call fn_01e2a9fe
    r2 = r0
    r3 = r1
    r0 = r4
    r1 = r5
    call fn_01e2b68a
    r2 = 432739728
    r3 = 1056571808
    call fn_01e2a9fe
    r2 = r0
    r3 = r1
    r0 = r4
    r1 = r5
    call fn_01e2b68a
    r2 = 381768055
    r3 = 3210133868
    call fn_01e2a9fe
    r2 = r0
    r3 = r1
    r0 = r4
    r1 = r5
    call fn_01e2b68a
    r2 = 1431655756
    r3 = 1067799893
    call fn_01e2a9fe
    r2 = r0
    r3 = r1
    r0 = r4
    r1 = r5
    call fn_01e2b68a
    r7 = 1070805810
    r2 = r0
    r3 = r1
    if (r11 > r7) goto .L_01e290d6
    r0 = r4
    r1 = r5
    call fn_01e2b68a
    r10 = r0
    r11 = r1
    r0 = r14
    r1 = r6
    r2 = r9
    r3 = r8
    call fn_01e2b68a
    r2 = r0
    r3 = r1
    r0 = r10
    r1 = r11
    call fn_01e2ba9e
    r6 = r0
    r7 = r1
    r3 = 1071644672
    r2 = 0
    r0 = r4
    r1 = r5
    call fn_01e2b68a
    r2 = r6
    r3 = r7
    call fn_01e2ba9e
    r2 = r0
    r3 = r1
    r1 = 1072693248
    r0 = 0
    goto .L_01e2914e
.L_01e290d6:
    r0 = 1072234496
    r10 = 0
    if (r11 <= r0) goto .L_01e290ea
    r11 = 1070727168
    goto .L_01e290ee
.L_01e290ea:
    r11 = r11 - 2097152
.L_01e290ee:
    r0 = r4
    r1 = r5
    call fn_01e2b68a
    r12 = r0
    r13 = r1
    r0 = r14
    r1 = r6
    r2 = r9
    r3 = r8
    call fn_01e2b68a
    r2 = r0
    r3 = r1
    r0 = r12
    r1 = r13
    call fn_01e2ba9e
    r6 = r0
    r7 = r1
    r3 = 1071644672
    r2 = 0
    r0 = r4
    r1 = r5
    call fn_01e2b68a
    r2 = r10
    r3 = r11
    call fn_01e2ba9e
    r2 = r6
    r3 = r7
    call fn_01e2ba9e
    r4 = r0
    r5 = r1
    r1 = 1072693248
    r0 = 0
    r2 = r10
    r3 = r11
    call fn_01e2ba9e
    r2 = r4
    r3 = r5
.L_01e2914e:
    {rets, r14-r4} = [sp++]
    goto fn_01e2ba9e
#endif /* REPLACE_fn_01e28fce */
#ifndef REPLACE_fn_01e29154

/* sub_01e29154 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e29154 */
.globl fn_01e29154
.type fn_01e29154, @function
fn_01e29154:
    [--sp] = {rets, r10-r4}
    r8 = r1
    r5 = r0
    r7 = r5 & 2147483647
    call fn_01e2b57c
    if (r0 != 0) goto .L_01e2916e
    r0 = 1065353216
    if (r7 < 838860800) goto .L_01e2927a
.L_01e2916e:
    r0 = r5
    r1 = r5
    call fn_01e2b95c
    r6 = r0
    r1 = 2907166542
    call fn_01e2b95c
    r1 = 823096566
    call fn_01e2ad0c
    r1 = r0
    r0 = r6
    call fn_01e2b95c
    r1 = 3029594748
    call fn_01e2ad0c
    r1 = r0
    r0 = r6
    call fn_01e2b95c
    r1 = 936381697
    call fn_01e2ad0c
    r1 = r0
    r0 = r6
    call fn_01e2b95c
    r1 = 3132492641
    call fn_01e2ad0c
    r1 = r0
    r0 = r6
    call fn_01e2b95c
    r1 = 1026206379
    call fn_01e2ad0c
    r1 = r0
    r0 = r6
    call fn_01e2b95c
    r1 = 1050253721
    r10 = r0
    if (r7 > r1) goto .L_01e2921e
    r1 = 1056964608
    r0 = r6
    call fn_01e2b95c
    r4 = r0
    r0 = r6
    r1 = r10
    call fn_01e2b95c
    r6 = r0
    r0 = r5
    r1 = r8
    call fn_01e2b95c
    r1 = r0
    r0 = r6
    call fn_01e2baa6
    r1 = r0
    r0 = r4
    call fn_01e2baa6
    r1 = r0
    r0 = 1065353216
    goto .L_01e29276
.L_01e2921e:
    r4 = r7 + 4278190080
    r0 = 1061683200
    if (r7 <= r0) goto .L_01e29232
    r4 = 1049624576
.L_01e29232:
    r1 = 1056964608
    r0 = r6
    call fn_01e2b95c
    r1 = r4
    call fn_01e2baa6
    r9 = r0
    r0 = 1065353216
    r1 = r4
    call fn_01e2baa6
    r4 = r0
    r0 = r6
    r1 = r10
    call fn_01e2b95c
    r6 = r0
    r0 = r5
    r1 = r8
    call fn_01e2b95c
    r1 = r0
    r0 = r6
    call fn_01e2baa6
    r1 = r0
    r0 = r9
    call fn_01e2baa6
    r1 = r0
    r0 = r4
.L_01e29276:
    call fn_01e2baa6
.L_01e2927a:
    {pc, r10-r4} = [sp++]
#endif /* REPLACE_fn_01e29154 */
#ifndef REPLACE_fn_01e2927c

/* sub_01e2927c (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2927c */
.globl fn_01e2927c
.type fn_01e2927c, @function
fn_01e2927c:
    [--sp] = {rets, r15-r4}
    sp += -372
    r5 = [sp+424]
    r4 = ro_01e3a0f8
    [sp+12] = r5
    r8 = [r4+r5<<2]
    [sp+8] = r1
    r11 = r0
    [sp+48] = r3
    r9 = r3 + -1
    r13 = r8 + r9
    r0 = r2 + -3
    r1 = 8
    r14 = r0 / r1 (s)
    r5 = 0
    ifs (r14 > 0) goto .L_01e292b0
    r14 = 0
.L_01e292b0:
    r1 = [sp+428]
    r7 = r14 - r9
    r0 = r7 << 2
    [sp+44] = r1
    r6 = r1 + r0
    [sp+4] = r2
    r12 = r2 + -8
    r4 = sp + 212
    goto .L_01e292e0
.L_01e292c8:
    r0 = r7 + r5
    ifs (r0 < 0) goto .L_01e292d6
    r0 = [r6 + 0]
    call fn_01e2b602
    goto .L_01e292d8
.L_01e292d6:
    r0 = 0
.L_01e292d8:
    [r4 ++= 4] = r0
    r6 += 4
    r5 += 1
.L_01e292e0:
    ifs (r5 <= r13) goto .L_01e292c8
    r0 = r9 << 2
    r1 = sp + 212
    r13 = r1 + r0
    r0 = r14 << 3
    r1 = r12 - r0
    [sp+36] = r1
    r0 = 0 - r0
    [sp] = r0
    r12 = 0
    goto .L_01e29330
.L_01e29300:
    r7 = 0
    r4 = r11
    r6 = r13
    r5 = 0
    goto .L_01e29322
.L_01e2930a:
    r0 = [r4 ++= 4]
    r1 = [r6 ++= -4]
    call fn_01e2b95c
    r1 = r0
    r0 = r5
    call fn_01e2ad0c
    r5 = r0
    r7 += 1
.L_01e29322:
    ifs (r7 <= r9) goto .L_01e2930a
    r0 = sp + 52
    [r0+r12<<2] = r5
    r13 += 4
    r12 += 1
.L_01e29330:
    ifs (r12 <= r8) goto .L_01e29300
    r0 = r8 << 2
    r1 = sp + 292
    r0 += r1
    r0 += -4
    [sp+24] = r0
    r0 = r1 + -4
    [sp+28] = r0
    r0 = sp + 52
    r0 += -4
    [sp+32] = r0
    r13 = [sp+36]
    r0 = 7 - r13
    [sp+20] = r0
    r0 = 8 - r13
    [sp+16] = r0
    r15 = 3279945728
    r10 = r8
    goto .L_01e293f8
.L_01e29368:
    r0 = [sp+28]
    r0 += r6
    r2 = r10 + -1
    r1 = 0
    goto .L_01e2937c
.L_01e29374:
    r3 = [r0 ++= -4]
    r1 |= r3
    r2 += -1
.L_01e2937c:
    ifs (r2 >= r8) goto .L_01e29374
    if (r1 != 0) goto .L_01e295be
    r0 = [sp+24]
    r13 = r10
.L_01e29388:
    r1 = [r0 ++= -4]
    r13 += 1
    if (r1 == 0) goto .L_01e29388
    r0 = [sp+48]
    r0 += r10
    r0 = r0 << 2
    r1 = sp + 212
    r12 = r1 + r0
    goto .L_01e293e4
.L_01e2939c:
    r0 = r15 + r14
    r1 = [sp+44]
    r0 = [r1+r0<<2]
    call fn_01e2b602
    r1 = [sp+48]
    r1 += r10
    r2 = sp + 212
    [r2+r1<<2] = r0
    r4 = 0
    r5 = r11
    r6 = r12
    r7 = 0
    goto .L_01e293d6
.L_01e293be:
    r0 = [r5 ++= 4]
    r1 = [r6 ++= -4]
    call fn_01e2b95c
    r1 = r0
    r0 = r7
    call fn_01e2ad0c
    r7 = r0
    r4 += 1
.L_01e293d6:
    ifs (r4 <= r9) goto .L_01e293be
    r0 = sp + 52
    [r0+r15<<2] = r7
    r12 += 4
    r10 = r15
.L_01e293e4:
    r15 = r10 + 1
    ifs (r15 <= r13) goto .L_01e2939c
    r10 = r13
    r13 = [sp+36]
    r15 = 3279945728
.L_01e293f8:
    r0 = sp + 52
    r7 = [r0+r10<<2]
    r1 = r10 << 2
    r0 = [sp+32]
    [sp+40] = r1
    r4 = r0 + r1
    r12 = sp + 292
    r6 = r10
    goto .L_01e29448
.L_01e29410:
    r1 = 998244352
    r0 = r7
    call fn_01e2b95c
    call fn_01e2b57c
    call fn_01e2b602
    r5 = r0
    r1 = r15
    call fn_01e2b95c
    r1 = r0
    r0 = r7
    call fn_01e2ad0c
    call fn_01e2b57c
    [r12 ++= 4] = r0
    r1 = [r4 ++= -4]
    r0 = r5
    call fn_01e2ad0c
    r7 = r0
    r6 += -1
.L_01e29448:
    ifs (r6 >= 1) goto .L_01e29410
    r0 = r7
    r1 = r13
    call fn_01e2a7e4
    r5 = r0
    r1 = 1040187392
    call fn_01e2b95c
    call fn_01e2a750
    r1 = 3238002688
    call fn_01e2b95c
    r1 = r0
    r0 = r5
    call fn_01e2ad0c
    r5 = r0
    call fn_01e2b57c
    r15 = r0
    call fn_01e2b602
    r1 = r0
    r0 = r5
    call fn_01e2baa6
    r4 = r0
    ifs (r13 < 1) goto .L_01e294ec
    r0 = sp + 292
    r6 = [sp+40]
    r0 += r6
    r1 = [r0 + -4]
    r3 = [sp+16]
    r2 = r1 >>> r3
    r3 = r2 << r3
    r1 = r1 - r3
    [r0 + -4] = r1
    r0 = [sp+20]
    r12 = r1 >>> r0
    r15 += r2
.L_01e294b0:
    ifs (r12 < 1) goto .L_01e29550
.L_01e294b4:
    r5 = 0
    r0 = sp + 292
    r1 = 0
    goto .L_01e294d8
.L_01e294be:
    r2 = [r0 + 0]
    r3 = 255
    if (r5 != 0) goto .L_01e294ca
    if (r2 == 0) goto .L_01e294d4
    r3 += 1
    r5 = 1
.L_01e294ca:
    r2 = r3 - r2
    [r0 + 0] = r2
.L_01e294ce:
    r0 += 4
    r1 += 1
    goto .L_01e294d8
.L_01e294d4:
    r5 = 0
    goto .L_01e294ce
.L_01e294d8:
    ifs (r1 < r10) goto .L_01e294be
    ifs (r13 < 1) goto .L_01e29526
    if (r13 == 1) goto .L_01e29514
    if (r13 != 2) goto .L_01e29526
    r0 = 63
    goto .L_01e29516
.L_01e294ec:
    r6 = [sp+40]
    if (r13 == 0) goto .L_01e29504
    r1 = 1056964608
    call fn_01e2b032
    r12 = 2
    ifs (r0 >= 0) goto .L_01e294b4
    r12 = 0
    goto .L_01e29550
.L_01e29504:
    r0 = sp + 292
    r0 += r6
    r0 = [r0 + -4]
    r12 = r0 >>> 8
    goto .L_01e294b0
.L_01e29514:
    r0 = 127
.L_01e29516:
    r1 = sp + 292
    r1 += r6
    r2 = [r1 + -4]
    r0 &= r2
    [r1 + -4] = r0
.L_01e29526:
    r15 += 1
    if (r12 != 2) goto .L_01e29550
    r0 = 1065353216
    r1 = r4
    call fn_01e2baa6
    r4 = r0
    r12 = 2
    if (r5 == 0) goto .L_01e29550
    r0 = 1065353216
    r1 = r13
    call fn_01e2a7e4
    r1 = r0
    r0 = r4
    call fn_01e2baa6
    r4 = r0
.L_01e29550:
    r1 = 0
    r0 = r4
    call fn_01e2b090
    if (r0 == 0) goto .L_01e29368
    r1 = 0 - r13
    r0 = r4
    call fn_01e2a7e4
    r4 = r0
    r1 = 1132462080
    call fn_01e2b032
    ifs (r0 < 0) goto .L_01e295ae
    r1 = 998244352
    r0 = r4
    call fn_01e2b95c
    call fn_01e2b57c
    call fn_01e2b602
    r5 = r0
    r1 = 3279945728
    call fn_01e2b95c
    r1 = r0
    r0 = r4
    call fn_01e2ad0c
    call fn_01e2b57c
    r1 = sp + 292
    [r1+r10<<2] = r0
    r0 = [sp+4]
    r1 = [sp]
    r13 = r1 + r0
    r10 += 1
    r4 = r5
.L_01e295ae:
    r0 = r4
    call fn_01e2b57c
    r1 = sp + 292
    [r1+r10<<2] = r0
    goto .L_01e295d0
.L_01e295be:
    r0 = sp + 292
    r0 += r6
    r0 += -4
.L_01e295c6:
    r1 = [r0 ++= -4]
    r10 += -1
    r13 += -8
    if (r1 == 0) goto .L_01e295c6
.L_01e295d0:
    r0 = 1065353216
    r1 = r13
    call fn_01e2a7e4
    r4 = r0
    r9 = r10 << 2
    r0 = sp + 292
    r5 = r0 + r9
    r0 = sp + 52
    r6 = r0 + r9
    r7 = r10
    goto .L_01e29614
.L_01e295f2:
    r0 = [r5 ++= -4]
    call fn_01e2b602
    r1 = r0
    r0 = r4
    call fn_01e2b95c
    [r6 ++= -4] = r0
    r1 = 998244352
    r0 = r4
    call fn_01e2b95c
    r4 = r0
    r7 += -1
.L_01e29614:
    ifs (r7 > -1) goto .L_01e295f2
    [sp+48] = r12
    r0 = sp + 52
    r11 = r0 + r9
    r13 = ro_01e3a104
    r12 = r10
    goto .L_01e29664
.L_01e2962c:
    r14 = r10 - r12
    r5 = 0
    r7 = r13
    r6 = r11
    r4 = 0
    goto .L_01e29652
.L_01e2963a:
    r0 = [r7 ++= 4]
    r1 = [r6 ++= 4]
    call fn_01e2b95c
    r1 = r0
    r0 = r4
    call fn_01e2ad0c
    r4 = r0
    r5 += 1
.L_01e29652:
    ifs (r5 > r8) goto .L_01e2965a
    ifs (r5 <= r14) goto .L_01e2963a
.L_01e2965a:
    r0 = sp + 132
    [r0+r14<<2] = r4
    r11 += -4
    r12 += -1
.L_01e29664:
    ifs (r12 >= 0) goto .L_01e2962c
    r1 = [sp+12]
    r0 = r1 + -1
    if (r0 < 2) goto .L_01e2972c
    if (r1 == 0) goto .L_01e2979c
    r11 = [sp+48]
    if (r1 != 3) goto .L_01e297d8
    r0 = sp + 132
    r6 = r0 + r9
    r8 = r10
    goto .L_01e296b0
.L_01e29686:
    r4 = [r6 + -4]
    r5 = [r6 + 0]
    r0 = r4
    r1 = r5
    call fn_01e2ad0c
    r7 = r0
    r0 = r4
    r1 = r7
    call fn_01e2baa6
    r1 = r0
    r0 = r5
    call fn_01e2ad0c
    [r6 + 0] = r0
    [r6 + -4] = r7
    r6 += -4
    r8 += -1
.L_01e296b0:
    ifs (r8 > 0) goto .L_01e29686
    r0 = sp + 132
    r6 = r0 + r9
    r8 = r10
    goto .L_01e296e8
.L_01e296be:
    r4 = [r6 + -4]
    r5 = [r6 + 0]
    r0 = r4
    r1 = r5
    call fn_01e2ad0c
    r7 = r0
    r0 = r4
    r1 = r7
    call fn_01e2baa6
    r1 = r0
    r0 = r5
    call fn_01e2ad0c
    [r6 + 0] = r0
    [r6 + -4] = r7
    r6 += -4
    r8 += -1
.L_01e296e8:
    ifs (r8 > 1) goto .L_01e296be
    r0 = sp + 132
    r5 = r0 + r9
    r4 = 0
    r7 = [sp+8]
    goto .L_01e29706
.L_01e296f8:
    r1 = [r5 ++= -4]
    r0 = r4
    call fn_01e2ad0c
    r4 = r0
    r10 += -1
.L_01e29706:
    ifs (r10 >= 2) goto .L_01e296f8
    r0 = [sp+132]
    if (r11 == 0) goto .L_01e297cc
    .short 0xfd10, 0x0c80 /* exact-enc: r0 = r0 ^ 2147483648 */
    [r7 + 0] = r0
    r1 = [sp+136]
    r0 = 2147483648
    call fn_01e2baa6
    [r7 + 4] = r0
    .short 0xfd14, 0x4c80 /* exact-enc: r4 = r4 ^ 2147483648 */
    goto .L_01e297d4
.L_01e2972c:
    r0 = sp + 132
    r5 = r0 + r9
    r4 = 0
    r6 = r10
    r7 = [sp+8]
    r8 = [sp+48]
    goto .L_01e2974c
.L_01e2973e:
    r1 = [r5 ++= -4]
    r0 = r4
    call fn_01e2ad0c
    r4 = r0
    r6 += -1
.L_01e2974c:
    ifs (r6 >= 0) goto .L_01e2973e
    r0 = 2147483648
    r1 = r4
    call fn_01e2baa6
    r1 = r4
    if (r8 == 0) goto .L_01e29762
    r1 = r0
.L_01e29762:
    [r7 ++= 4] = r1
    r0 = [sp+132]
    r1 = r4
    call fn_01e2baa6
    r4 = r0
    r0 = sp + 132
    r5 = r0 + 4
    r6 = 1
    goto .L_01e29788
.L_01e2977a:
    r1 = [r5 ++= 4]
    r0 = r4
    call fn_01e2ad0c
    r4 = r0
    r6 += 1
.L_01e29788:
    ifs (r6 <= r10) goto .L_01e2977a
    r0 = 2147483648
    r1 = r4
    call fn_01e2baa6
    if (r8 != 0) goto .L_01e297c8
    goto .L_01e297d6
.L_01e2979c:
    r0 = sp + 132
    r5 = r0 + r9
    r4 = 0
    r7 = [sp+8]
    r6 = [sp+48]
    goto .L_01e297b8
.L_01e297aa:
    r1 = [r5 ++= -4]
    r0 = r4
    call fn_01e2ad0c
    r4 = r0
    r10 += -1
.L_01e297b8:
    ifs (r10 >= 0) goto .L_01e297aa
    r0 = 2147483648
    r1 = r4
    call fn_01e2baa6
    if (r6 == 0) goto .L_01e297d6
.L_01e297c8:
    r4 = r0
    goto .L_01e297d6
.L_01e297cc:
    [r7 + 0] = r0
    r0 = [sp+136]
    [r7 + 4] = r0
.L_01e297d4:
    r7 += 8
.L_01e297d6:
    [r7 + 0] = r4
.L_01e297d8:
    r0 = r15 & 7
    sp += 372
    {pc, r15-r4} = [sp++]
#endif /* REPLACE_fn_01e2927c */
#ifndef REPLACE_fn_01e297e0

/* sub_01e297e0 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e297e0 */
.globl fn_01e297e0
.type fn_01e297e0, @function
fn_01e297e0:
    [--sp] = {rets, r9-r4}
    r6 = r2
    r9 = r1
    r4 = r0
    call fn_01e2b57c
    if (r0 != 0) goto .L_01e297f8
    r0 = r4 & 2113929216
    if (r0 < 838860800) goto .L_01e298c4
.L_01e297f8:
    r0 = r4
    r1 = r4
    call fn_01e2b95c
    r7 = r0
    r1 = r4
    call fn_01e2b95c
    r8 = r0
    r1 = 791595475
    r0 = r7
    call fn_01e2b95c
    r1 = 3000446772
    call fn_01e2ad0c
    r1 = r0
    r0 = r7
    call fn_01e2b95c
    r1 = 909700891
    call fn_01e2ad0c
    r1 = r0
    r0 = r7
    call fn_01e2b95c
    r1 = 3109031169
    call fn_01e2ad0c
    r1 = r0
    r0 = r7
    call fn_01e2b95c
    r1 = 1007192201
    call fn_01e2ad0c
    r5 = r0
    if (r6 == 0) goto .L_01e298a2
    r1 = 1056964608
    r0 = r9
    call fn_01e2b95c
    r6 = r0
    r0 = r8
    r1 = r5
    call fn_01e2b95c
    r1 = r0
    r0 = r6
    call fn_01e2baa6
    r1 = r0
    r0 = r7
    call fn_01e2b95c
    r1 = r9
    call fn_01e2baa6
    r5 = r0
    r1 = 1042983595
    r0 = r8
    call fn_01e2b95c
    r1 = r5
    call fn_01e2ad0c
    r1 = r0
    r0 = r4
    call fn_01e2baa6
    goto .L_01e298c2
.L_01e298a2:
    r0 = r7
    r1 = r5
    call fn_01e2b95c
    r1 = 3190467243
    call fn_01e2ad0c
    r1 = r0
    r0 = r8
    call fn_01e2b95c
    r1 = r4
    call fn_01e2ad0c
.L_01e298c2:
    r4 = r0
.L_01e298c4:
    r0 = r4
    {pc, r9-r4} = [sp++]
#endif /* REPLACE_fn_01e297e0 */
#ifndef REPLACE_fn_01e298c8

/* sub_01e298c8 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e298c8 */
.globl fn_01e298c8
.type fn_01e298c8, @function
fn_01e298c8:
    [--sp] = {rets, r13-r4}
    r8 = r2
    r9 = r1
    r6 = r0
    r12 = r6 & 2147483647
    call fn_01e2b57c
    r11 = r6
    if (r0 != 0) goto .L_01e29906
    r0 = r12 >> 23
    if (r0 > 98) goto .L_01e29906
    r0 = r8 + 1
    r0 = r0 | r12
    if (r0 == 0) goto .L_01e29b2a
    r0 = 3212836864
    r1 = r11
    call fn_01e2b3c2
    if (r8 == 1) goto .L_01e29902
    r11 = r0
.L_01e29902:
    r5 = r11
    goto .L_01e29b3c
.L_01e29906:
    r13 = 1059889472
    if (r12 < r13) goto .L_01e29940
    ifs (r6 > -1) goto .L_01e2991c
    .short 0xfd19, 0x9c80 /* exact-enc: r9 = r9 ^ 2147483648 */
    r11 = r6 ^ 2147483648
.L_01e2991c:
    r0 = 1061752794
    r1 = r11
    call fn_01e2baa6
    r4 = r0
    r0 = 857874792
    r1 = r9
    call fn_01e2baa6
    r1 = r4
    call fn_01e2ad0c
    r11 = r0
    r9 = 0
.L_01e29940:
    r0 = r11
    r1 = r11
    call fn_01e2b95c
    r5 = r0
    r1 = r5
    call fn_01e2b95c
    r7 = r0
    r1 = 3080433247
    call fn_01e2b95c
    r1 = 950268997
    call fn_01e2ad0c
    r1 = r0
    r0 = r7
    call fn_01e2b95c
    r1 = 974792392
    call fn_01e2ad0c
    r1 = r0
    r0 = r7
    call fn_01e2b95c
    r1 = 996894998
    call fn_01e2ad0c
    r1 = r0
    r0 = r7
    call fn_01e2b95c
    r1 = 1018374052
    call fn_01e2ad0c
    r1 = r0
    r0 = r7
    call fn_01e2b95c
    r1 = 1040746633
    call fn_01e2ad0c
    r10 = r0
    r1 = 936989572
    r0 = r7
    call fn_01e2b95c
    r1 = 949338234
    call fn_01e2ad0c
    r1 = r0
    r0 = r7
    call fn_01e2b95c
    r1 = 964769721
    call fn_01e2ad0c
    r1 = r0
    r0 = r7
    call fn_01e2b95c
    r1 = 985587272
    call fn_01e2ad0c
    r1 = r0
    r0 = r7
    call fn_01e2b95c
    r1 = 1007761183
    call fn_01e2ad0c
    r1 = r0
    r0 = r7
    call fn_01e2b95c
    r1 = 1029508561
    call fn_01e2ad0c
    r1 = r0
    r0 = r5
    call fn_01e2b95c
    r4 = r0
    r0 = r11
    r1 = r5
    call fn_01e2b95c
    r7 = r0
    r0 = r10
    r1 = r4
    call fn_01e2ad0c
    r1 = r0
    r0 = r7
    call fn_01e2b95c
    r1 = r0
    r0 = r9
    call fn_01e2ad0c
    r1 = r0
    r0 = r5
    call fn_01e2b95c
    r1 = r0
    r0 = r9
    call fn_01e2ad0c
    r4 = r0
    r1 = 1051372203
    r0 = r7
    call fn_01e2b95c
    r1 = r4
    call fn_01e2ad0c
    r7 = r0
    r0 = r11
    r1 = r7
    call fn_01e2ad0c
    r5 = r0
    if (r12 < r13) goto .L_01e29ac8
    r0 = r8
    call fn_01e2b602
    r8 = r0
    r0 = r6 >> 30
    r0 = r0 & 2
    r0 = 1 - r0
    call fn_01e2b602
    r6 = r0
    r0 = r5
    r1 = r5
    call fn_01e2b95c
    r4 = r0
    r0 = r8
    r1 = r5
    call fn_01e2ad0c
    r1 = r0
    r0 = r4
    call fn_01e2b3c2
    r1 = r7
    call fn_01e2baa6
    r1 = r0
    r0 = r11
    call fn_01e2baa6
    r1 = 3221225472
    call fn_01e2b95c
    r1 = r0
    r0 = r8
    call fn_01e2ad0c
    r1 = r0
    r0 = r6
    call fn_01e2b95c
    goto .L_01e29b3a
.L_01e29ac8:
    if (r8 == 1) goto .L_01e29b3c
    r4 = -4096
    r6 = r5 & r4
    r0 = r6
    r1 = r11
    call fn_01e2baa6
    r1 = r0
    r0 = r7
    call fn_01e2baa6
    r7 = r0
    r0 = 3212836864
    r1 = r5
    call fn_01e2b3c2
    r5 = r0
    r4 &= r5
    r0 = r6
    r1 = r4
    call fn_01e2b95c
    r1 = 1065353216
    call fn_01e2ad0c
    r6 = r0
    r0 = r4
    r1 = r7
    call fn_01e2b95c
    r1 = r0
    r0 = r6
    call fn_01e2ad0c
    r1 = r0
    r0 = r5
    call fn_01e2b95c
    r1 = r0
    r0 = r4
    call fn_01e2ad0c
    goto .L_01e29b3a
.L_01e29b2a:
    r0 = r11
    call fn_01e2703a
    r1 = r0
    r0 = 1065353216
    call fn_01e2b3c2
.L_01e29b3a:
    r5 = r0
.L_01e29b3c:
    r0 = r5
    {pc, r13-r4} = [sp++]
#endif /* REPLACE_fn_01e298c8 */
#ifndef REPLACE_fn_01e29b40

/* sub_01e29b40 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e29b40 */
.globl fn_01e29b40
.type fn_01e29b40, @function
fn_01e29b40:
    [--sp] = {rets, r15-r4}
    sp += -612
    r5 = [sp+664]
    r4 = ro_01e3a130
    [sp+16] = r5
    r11 = [r4+r5<<2]
    [sp+8] = r1
    r12 = r0
    [sp+48] = r3
    r8 = r3 + -1
    r9 = r11 + r8
    r0 = r2 + -3
    r1 = 24
    r10 = r0 / r1 (s)
    r5 = 0
    ifs (r10 > 0) goto .L_01e29b76
    r10 = 0
.L_01e29b76:
    r1 = [sp+668]
    r6 = r10 - r8
    r0 = r6 << 2
    [sp+44] = r1
    r7 = r1 + r0
    [sp+4] = r2
    r15 = r2 + -24
    r4 = sp + 372
    goto .L_01e29bac
.L_01e29b90:
    r0 = r6 + r5
    ifs (r0 < 0) goto .L_01e29b9e
    r0 = [r7 + 0]
    call fn_01e2b5c8
    goto .L_01e29ba2
.L_01e29b9e:
    r0 = 0
    r1 = 0
.L_01e29ba2:
    [r4 + 0] = r0
    [r4 + 4] = r1
    r7 += 4
    r4 += 8
    r5 += 1
.L_01e29bac:
    ifs (r5 <= r9) goto .L_01e29b90
    r0 = -24
    r15 += r10 * r0
    r13 = r10
    r0 = r10 * r0
    [sp] = r0
    r0 = r8 << 3
    r1 = sp + 372
    r9 = r1 + r0
    r10 = 0
    goto .L_01e29c10
.L_01e29bcc:
    r4 = 0
    r6 = r12
    r5 = r9
    r14 = 0
    r7 = 0
    goto .L_01e29bfa
.L_01e29bd8:
    r0 = [r6 + 0]
    r1 = [r6 + 4]
    r2 = [r5 + 0]
    r3 = [r5 + 4]
    call fn_01e2b68a
    r2 = r0
    r3 = r1
    r0 = r14
    r1 = r7
    call fn_01e2a9fe
    r14 = r0
    r7 = r1
    r6 += 8
    r5 += -8
    r4 += 1
.L_01e29bfa:
    ifs (r4 <= r8) goto .L_01e29bd8
    r0 = r10 << 3
    r1 = sp + 52
    r0 += r1
    [r0 + 4] = r7
    [r0 + 0] = r14
    r9 += 8
    r10 += 1
.L_01e29c10:
    ifs (r10 <= r11) goto .L_01e29bcc
    r0 = r11 << 2
    r1 = sp + 532
    r0 += r1
    r0 += -4
    [sp+28] = r0
    r0 = r1 + -4
    [sp+32] = r0
    r0 = sp + 52
    r0 += -8
    [sp+36] = r0
    r0 = 23 - r15
    [sp+24] = r0
    [sp+40] = r15
    r0 = 24 - r15
    [sp+20] = r0
    r9 = r11
    goto .L_01e29cfe
.L_01e29c42:
    r0 = r9 << 2
    r1 = [sp+32]
    r1 += r0
    r3 = r9 + -1
    r2 = 0
    goto .L_01e29c5a
.L_01e29c52:
    r4 = [r1 ++= -4]
    r2 |= r4
    r3 += -1
.L_01e29c5a:
    ifs (r3 >= r11) goto .L_01e29c52
    if (r2 != 0) goto .L_01e29f3e
    r0 = [sp+28]
    r14 = r9
.L_01e29c66:
    r1 = [r0 ++= -4]
    r14 += 1
    if (r1 == 0) goto .L_01e29c66
    r0 = [sp+48]
    r0 += r9
    r0 = r0 << 3
    r1 = sp + 372
    r10 = r1 + r0
    goto .L_01e29cde
.L_01e29c7c:
    r0 = r15 + r13
    r1 = [sp+44]
    r0 = [r1+r0<<2]
    call fn_01e2b5c8
    r2 = [sp+48]
    r2 += r9
    r2 = r2 << 3
    r3 = sp + 372
    r2 += r3
    [r2 + 4] = r1
    [r2 + 0] = r0
    r4 = 0
    r6 = r12
    r5 = r10
    r9 = 0
    r7 = 0
    goto .L_01e29cc8
.L_01e29ca6:
    r0 = [r6 + 0]
    r1 = [r6 + 4]
    r2 = [r5 + 0]
    r3 = [r5 + 4]
    call fn_01e2b68a
    r2 = r0
    r3 = r1
    r0 = r9
    r1 = r7
    call fn_01e2a9fe
    r9 = r0
    r7 = r1
    r6 += 8
    r5 += -8
    r4 += 1
.L_01e29cc8:
    ifs (r4 <= r8) goto .L_01e29ca6
    r0 = r15 << 3
    r1 = sp + 52
    r0 += r1
    [r0 + 4] = r7
    [r0 + 0] = r9
    r10 += 8
    r9 = r15
.L_01e29cde:
    r15 = r9 + 1
    ifs (r15 <= r14) goto .L_01e29c7c
    r9 = r14
    goto .L_01e29cfe
.L_01e29cea:
    r0 = r9 << 2
    r1 = sp + 532
    r0 += r1
    r0 = [r0 + -4]
    r10 = r0 >>> 23
    goto .L_01e29df2
.L_01e29cfe:
    r0 = r9 << 3
    r1 = sp + 52
    r1 += r0
    r5 = [r1 + 4]
    r7 = [r1 + 0]
    r1 = [sp+36]
    r14 = r1 + r0
    r15 = sp + 532
    r10 = r9
    goto .L_01e29d6a
.L_01e29d16:
    r2 = 0
    r0 = r7
    r1 = r5
    r3 = 1047527424
    call fn_01e2b68a
    call fn_01e2b538
    call fn_01e2b5c8
    r4 = r0
    r6 = r1
    r2 = 0
    r3 = 3245342720
    call fn_01e2b68a
    r2 = r0
    r3 = r1
    r0 = r7
    r1 = r5
    call fn_01e2a9fe
    call fn_01e2b538
    [r15 ++= 4] = r0
    r2 = [r14 + 0]
    r3 = [r14 + 4]
    r0 = r4
    r1 = r6
    call fn_01e2a9fe
    r7 = r0
    r5 = r1
    r14 += -8
    r10 += -1
.L_01e29d6a:
    ifs (r10 >= 1) goto .L_01e29d16
    r0 = r7
    r1 = r5
    r7 = [sp+40]
    r2 = r7
    call fn_01e2a898
    r4 = r0
    r5 = r1
    r2 = 0
    r3 = 1069547520
    call fn_01e2b68a
    call fn_01e27050
    r2 = 0
    r3 = 3223322624
    call fn_01e2b68a
    r2 = r0
    r3 = r1
    r0 = r4
    r1 = r5
    call fn_01e2a9fe
    r4 = r0
    r5 = r1
    call fn_01e2b538
    r14 = r0
    call fn_01e2b5c8
    r2 = r0
    r3 = r1
    r0 = r4
    r1 = r5
    call fn_01e2ba9e
    r5 = r0
    r15 = r1
    ifs (r7 < 1) goto .L_01e29e8c
    r0 = r9 << 2
    r1 = sp + 532
    r0 += r1
    r1 = [r0 + -4]
    r3 = [sp+20]
    r2 = r1 >>> r3
    r3 = r2 << r3
    r1 = r1 - r3
    [r0 + -4] = r1
    r0 = [sp+24]
    r10 = r1 >>> r0
    r14 += r2
    r4 = 16777215
.L_01e29df2:
    ifs (r10 < 1) goto .L_01e29ea8
.L_01e29df6:
    r6 = 0
    r0 = sp + 532
    r1 = 0
    goto .L_01e29e1a
.L_01e29e00:
    r2 = [r0 + 0]
    r3 = r4
    if (r6 != 0) goto .L_01e29e0c
    if (r2 == 0) goto .L_01e29e16
    r3 = r4 + 1
    r6 = 1
.L_01e29e0c:
    r2 = r3 - r2
    [r0 + 0] = r2
.L_01e29e10:
    r0 += 4
    r1 += 1
    goto .L_01e29e1a
.L_01e29e16:
    r6 = 0
    goto .L_01e29e10
.L_01e29e1a:
    ifs (r1 < r9) goto .L_01e29e00
    r1 = 1072693248
    ifs (r7 < 1) goto .L_01e29e56
    r0 = 8388607
    if (r7 == 1) goto .L_01e29e3c
    if (r7 != 2) goto .L_01e29e56
    r0 = 4194303
.L_01e29e3c:
    r1 = r9 << 2
    r2 = sp + 532
    r1 += r2
    r2 = [r1 + -4]
    r0 &= r2
    [r1 + -4] = r0
    r1 = 1072693248
.L_01e29e56:
    r14 += 1
    if (r10 != 2) goto .L_01e29ea8
    r0 = 0
    r4 = r1
    r2 = r5
    r3 = r15
    call fn_01e2ba9e
    r5 = r0
    r15 = r1
    r10 = 2
    if (r6 == 0) goto .L_01e29ea8
    r0 = 0
    r1 = r4
    r2 = r7
    call fn_01e2a898
    r2 = r0
    r3 = r1
    r0 = r5
    r1 = r15
    call fn_01e2ba9e
    r5 = r0
    r15 = r1
    goto .L_01e29ea8
.L_01e29e8c:
    r4 = 16777215
    if (r7 == 0) goto .L_01e29cea
    r2 = 0
    r3 = 1071644672
    call fn_01e2af24
    r10 = 2
    ifs (r0 >= 0) goto .L_01e29df6
    r10 = 0
.L_01e29ea8:
    r2 = 0
    r3 = 0
    r0 = r5
    r1 = r15
    call fn_01e2afee
    if (r0 == 0) goto .L_01e29c42
    r2 = 0 - r7
    r0 = r5
    r1 = r15
    call fn_01e2a898
    r4 = r0
    r5 = r1
    r3 = 1097859072
    r2 = 0
    call fn_01e2af24
    [sp+12] = r14
    ifs (r0 < 0) goto .L_01e29f28
    r3 = 1047527424
    r2 = 0
    r0 = r4
    r1 = r5
    call fn_01e2b68a
    call fn_01e2b538
    call fn_01e2b5c8
    r6 = r0
    r8 = r1
    r3 = 3245342720
    r2 = 0
    call fn_01e2b68a
    r2 = r0
    r3 = r1
    r0 = r4
    r1 = r5
    call fn_01e2a9fe
    call fn_01e2b538
    r1 = sp + 532
    [r1+r9<<2] = r0
    r0 = [sp+4]
    r1 = [sp]
    r7 = r1 + r0
    r9 += 1
    r4 = r6
    r5 = r8
.L_01e29f28:
    [sp+48] = r10
    r0 = r4
    r1 = r5
    call fn_01e2b538
    r1 = sp + 532
    [r1+r9<<2] = r0
    goto .L_01e29f58
.L_01e29f3e:
    [sp+48] = r10
    [sp+12] = r14
    r1 = sp + 532
    r0 += r1
    r0 += -4
.L_01e29f4e:
    r1 = [r0 ++= -4]
    r9 += -1
    r7 += -24
    if (r1 == 0) goto .L_01e29f4e
.L_01e29f58:
    r1 = 1072693248
    r0 = 0
    r2 = r7
    call fn_01e2a898
    r4 = r0
    r5 = r1
    r0 = r9 << 2
    r1 = sp + 532
    r10 = r1 + r0
    r12 = r9 << 3
    r0 = sp + 52
    r6 = r0 + r12
    r8 = 1047527424
    r7 = r9
    goto .L_01e29fb4
.L_01e29f88:
    r0 = [r10 ++= -4]
    call fn_01e2b5c8
    r2 = r0
    r3 = r1
    r0 = r4
    r1 = r5
    call fn_01e2b68a
    [r6 + 4] = r1
    [r6 ++= -8] = r0
    r2 = 0
    r0 = r4
    r1 = r5
    r3 = r8
    call fn_01e2b68a
    r4 = r0
    r5 = r1
    r7 += -1
.L_01e29fb4:
    ifs (r7 > -1) goto .L_01e29f88
    r0 = sp + 52
    r10 = r0 + r12
    r8 = ro_01e3a140
    r13 = r9
    goto .L_01e2a014
.L_01e29fc8:
    r14 = r9 - r13
    r7 = 0
    r6 = r8
    r4 = r10
    r15 = 0
    r5 = 0
    goto .L_01e29ffa
.L_01e29fd8:
    r0 = [r6 + 0]
    r1 = [r6 + 4]
    r2 = [r4 + 0]
    r3 = [r4 + 4]
    call fn_01e2b68a
    r2 = r0
    r3 = r1
    r0 = r15
    r1 = r5
    call fn_01e2a9fe
    r15 = r0
    r5 = r1
    r6 += 8
    r4 += 8
    r7 += 1
.L_01e29ffa:
    ifs (r7 > r11) goto .L_01e2a002
    ifs (r7 <= r14) goto .L_01e29fd8
.L_01e2a002:
    r0 = r14 << 3
    r1 = sp + 212
    r0 += r1
    [r0 + 4] = r5
    [r0 + 0] = r15
    r10 += -8
    r13 += -1
.L_01e2a014:
    ifs (r13 >= 0) goto .L_01e29fc8
    r1 = [sp+16]
    r0 = r1 + -1
    if (r0 < 2) goto .L_01e2a130
    if (r1 == 0) goto .L_01e2a1d4
    r7 = [sp+12]
    r10 = [sp+48]
    if (r1 != 3) goto .L_01e2a232
    r0 = sp + 212
    r6 = r0 + r12
    r13 = r9
    goto .L_01e2a082
.L_01e2a038:
    r6 += -8
    r4 = [r6 + 0]
    r5 = [r6 + 4]
    r11 = [r6 + 8]
    r14 = r7
    r7 = [r6 + 12]
    r0 = r4
    r1 = r5
    r2 = r11
    r3 = r7
    call fn_01e2a9fe
    r8 = r0
    r15 = r10
    r10 = r1
    r0 = r4
    r1 = r5
    r2 = r8
    r3 = r10
    call fn_01e2ba9e
    r2 = r0
    r3 = r1
    r0 = r11
    r1 = r7
    r7 = r14
    call fn_01e2a9fe
    [r6 + 12] = r1
    [r6 + 8] = r0
    [r6 + 4] = r10
    r10 = r15
    [r6 + 0] = r8
    r13 += -1
.L_01e2a082:
    ifs (r13 > 0) goto .L_01e2a038
    r0 = sp + 212
    r6 = r0 + r12
    r13 = r9
    goto .L_01e2a0da
.L_01e2a090:
    r6 += -8
    r4 = [r6 + 0]
    r5 = [r6 + 4]
    r11 = [r6 + 8]
    r14 = r7
    r7 = [r6 + 12]
    r0 = r4
    r1 = r5
    r2 = r11
    r3 = r7
    call fn_01e2a9fe
    r8 = r0
    r15 = r10
    r10 = r1
    r0 = r4
    r1 = r5
    r2 = r8
    r3 = r10
    call fn_01e2ba9e
    r2 = r0
    r3 = r1
    r0 = r11
    r1 = r7
    r7 = r14
    call fn_01e2a9fe
    [r6 + 12] = r1
    [r6 + 8] = r0
    [r6 + 4] = r10
    r10 = r15
    [r6 + 0] = r8
    r13 += -1
.L_01e2a0da:
    ifs (r13 > 1) goto .L_01e2a090
    r0 = sp + 212
    r6 = r0 + r12
    r4 = 0
    r5 = 0
    r8 = [sp+8]
    goto .L_01e2a102
.L_01e2a0ee:
    r2 = [r6 + 0]
    r3 = [r6 + 4]
    r0 = r4
    r1 = r5
    call fn_01e2a9fe
    r4 = r0
    r5 = r1
    r6 += -8
    r9 += -1
.L_01e2a102:
    ifs (r9 >= 2) goto .L_01e2a0ee
    r0 = [sp+224]
    r1 = [sp+220]
    r2 = [sp+216]
    r3 = [sp+212]
    if (r10 == 0) goto .L_01e2a218
    [r8 + 0] = r3
    .short 0xfd12, 0x2c80 /* exact-enc: r2 = r2 ^ 2147483648 */
    [r8 + 4] = r2
    .short 0xfd15, 0x5c80 /* exact-enc: r5 = r5 ^ 2147483648 */
    .short 0xfd10, 0x0c80 /* exact-enc: r0 = r0 ^ 2147483648 */
    goto .L_01e2a220
.L_01e2a130:
    r0 = sp + 212
    r6 = r0 + r12
    r4 = 0
    r7 = r9
    r5 = 0
    r8 = [sp+8]
    r10 = [sp+48]
    goto .L_01e2a15a
.L_01e2a146:
    r2 = [r6 + 0]
    r3 = [r6 + 4]
    r0 = r4
    r1 = r5
    call fn_01e2a9fe
    r4 = r0
    r5 = r1
    r6 += -8
    r7 += -1
.L_01e2a15a:
    ifs (r7 >= 0) goto .L_01e2a146
    r0 = 0
    r1 = 2147483648
    r2 = r4
    r3 = r5
    call fn_01e2ba9e
    r2 = r5
    if (r10 == 0) goto .L_01e2a174
    r2 = r1
.L_01e2a174:
    [r8 + 4] = r2
    r1 = r4
    if (r10 == 0) goto .L_01e2a180
    r1 = r0
.L_01e2a180:
    [r8 ++= 8] = r1
    r0 = [sp+212]
    r1 = [sp+216]
    r2 = r4
    r3 = r5
    call fn_01e2ba9e
    r4 = r0
    r5 = r1
    r0 = sp + 212
    r6 = r0 + 8
    r7 = 1
    goto .L_01e2a1b2
.L_01e2a1a0:
    r2 = [r6 + 0]
    r3 = [r6 + 4]
    r0 = r4
    call fn_01e2a9fe
    r4 = r0
    r5 = r1
    r6 += 8
    r7 += 1
.L_01e2a1b2:
    ifs (r7 <= r9) goto .L_01e2a1a0
    r0 = 0
    r1 = 2147483648
    r2 = r4
    r3 = r5
    call fn_01e2ba9e
    if (r10 == 0) goto .L_01e2a1ca
    r5 = r1
.L_01e2a1ca:
    r7 = [sp+12]
.L_01e2a1cc:
    if (r10 == 0) goto .L_01e2a22a
    r4 = r0
    goto .L_01e2a22a
.L_01e2a1d4:
    r0 = sp + 212
    r6 = r0 + r12
    r4 = 0
    r5 = 0
    r8 = [sp+8]
    r7 = [sp+12]
    r10 = [sp+48]
    goto .L_01e2a1fe
.L_01e2a1ea:
    r2 = [r6 + 0]
    r3 = [r6 + 4]
    r0 = r4
    r1 = r5
    call fn_01e2a9fe
    r4 = r0
    r5 = r1
    r6 += -8
    r9 += -1
.L_01e2a1fe:
    ifs (r9 >= 0) goto .L_01e2a1ea
    r0 = 0
    r1 = 2147483648
    r2 = r4
    r3 = r5
    call fn_01e2ba9e
    if (r10 == 0) goto .L_01e2a1cc
    r5 = r1
    goto .L_01e2a1cc
.L_01e2a218:
    [r8 + 0] = r3
    [r8 + 4] = r2
.L_01e2a220:
    [r8 + 8] = r1
    [r8 + 12] = r0
    r8 += 16
.L_01e2a22a:
    [r8 + 0] = r4
    [r8 + 4] = r5
.L_01e2a232:
    r0 = r7 & 7
    sp += 612
    {pc, r15-r4} = [sp++]
#endif /* REPLACE_fn_01e29b40 */
#ifndef REPLACE_fn_01e2a23c

/* sub_01e2a23c (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2a23c */
.globl fn_01e2a23c
.type fn_01e2a23c, @function
fn_01e2a23c:
    [--sp] = {rets, r15-r4}
    r8 = r3
    r9 = r2
    r4 = r1
    r5 = r0
    call fn_01e2b538
    if (r0 != 0) goto .L_01e2a25a
    r0 = 2143289344
    r0 &= r4
    if (r0 < 1044381696) goto .L_01e2a39c
.L_01e2a25a:
    r14 = [sp+52]
    r0 = r5
    r1 = r4
    r2 = r5
    r3 = r4
    call fn_01e2b68a
    r7 = r0
    r6 = r1
    r2 = 1523570044
    r3 = 1038473530
    call fn_01e2b68a
    r2 = 2318114027
    r3 = 3193628134
    call fn_01e2a9fe
    r2 = r0
    r3 = r1
    r0 = r7
    r1 = r6
    call fn_01e2b68a
    r2 = 1471282813
    r3 = 1053236707
    call fn_01e2a9fe
    r2 = r0
    r3 = r1
    r0 = r7
    r1 = r6
    call fn_01e2b68a
    r2 = 432103893
    r3 = 3207201184
    call fn_01e2a9fe
    r2 = r0
    r3 = r1
    r0 = r7
    r1 = r6
    call fn_01e2b68a
    r2 = 286324902
    r3 = 1065423121
    call fn_01e2a9fe
    r13 = r0
    r12 = r1
    r0 = r7
    r1 = r6
    r2 = r5
    r3 = r4
    call fn_01e2b68a
    r11 = r0
    r10 = r1
    if (r14 == 0) goto .L_01e2a368
    r3 = 1071644672
    r2 = 0
    r0 = r9
    r1 = r8
    call fn_01e2b68a
    r14 = r0
    r15 = r1
    r0 = r11
    r1 = r10
    r2 = r13
    r3 = r12
    call fn_01e2b68a
    r2 = r0
    r3 = r1
    r0 = r14
    r1 = r15
    call fn_01e2ba9e
    r2 = r0
    r3 = r1
    r0 = r7
    r1 = r6
    call fn_01e2b68a
    r2 = r9
    r3 = r8
    call fn_01e2ba9e
    r6 = r0
    r7 = r1
    r2 = 1431655753
    r3 = 1069897045
    r0 = r11
    r1 = r10
    call fn_01e2b68a
    r2 = r6
    r3 = r7
    call fn_01e2a9fe
    r2 = r0
    r3 = r1
    r0 = r5
    r1 = r4
    call fn_01e2ba9e
    goto .L_01e2a398
.L_01e2a368:
    r0 = r7
    r1 = r6
    r2 = r13
    r3 = r12
    call fn_01e2b68a
    r2 = 1431655753
    r3 = 3217380693
    call fn_01e2a9fe
    r2 = r0
    r3 = r1
    r0 = r11
    r1 = r10
    call fn_01e2b68a
    r2 = r5
    r3 = r4
    call fn_01e2a9fe
.L_01e2a398:
    r5 = r0
    r4 = r1
.L_01e2a39c:
    r0 = r5
    r1 = r4
    {pc, r15-r4} = [sp++]
#endif /* REPLACE_fn_01e2a23c */
#ifndef REPLACE_fn_01e2a3a2

/* sub_01e2a3a2 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2a3a2 */
.globl fn_01e2a3a2
.type fn_01e2a3a2, @function
fn_01e2a3a2:
    [--sp] = {rets, r15-r4}
    sp += -12
    r5 = r3
    r7 = r2
    r9 = r1
    r8 = r0
    call fn_01e2b538
    r4 = [sp+64]
    r11 = r9 & 2147483647
    if (r0 != 0) goto .L_01e2a3f0
    r0 = r11 >> 20
    if (r0 > 994) goto .L_01e2a3f0
    r0 = r4 + 1
    r0 = r0 | r8
    r0 = r0 | r11
    if (r0 == 0) goto .L_01e2a40c
    r1 = 3220176896
    r0 = 0
    r2 = r8
    r3 = r9
    call fn_01e2b094
    if (r4 == 1) goto .L_01e2a3e6
    r9 = r1
.L_01e2a3e6:
    if (r4 == 1) goto .L_01e2a3ec
    r8 = r0
.L_01e2a3ec:
    r6 = r8
    goto .L_01e2a748
.L_01e2a3f0:
    r0 = 1072010280
    [sp+8] = r4
    if (r11 < r0) goto .L_01e2a404
    ifs (r9 <= -1) goto .L_01e2a426
    r3 = r9
    goto .L_01e2a42e
.L_01e2a404:
    r10 = r9
    [sp+4] = r7
    [sp] = r5
    goto .L_01e2a46a
.L_01e2a40c:
    r0 = r8
    r1 = r9
    call fn_01e26f3a
    r2 = r0
    r3 = r1
    r1 = 1072693248
    r0 = 0
    call fn_01e2b094
    goto .L_01e2a744
.L_01e2a426:
    .short 0xfd15, 0x5c80 /* exact-enc: r5 = r5 ^ 2147483648 */
    r3 = r9 ^ 2147483648
.L_01e2a42e:
    r0 = 1413754136
    r1 = 1072243195
    r2 = r8
    call fn_01e2ba9e
    r4 = r0
    r6 = r1
    r0 = 856972295
    r1 = 1015129638
    r2 = r7
    r3 = r5
    call fn_01e2ba9e
    r2 = r4
    r3 = r6
    call fn_01e2a9fe
    r8 = r0
    r10 = r1
    r0 = 0
    [sp+4] = r0
    [sp] = r0
.L_01e2a46a:
    r0 = r8
    r1 = r10
    r2 = r8
    r3 = r10
    call fn_01e2b68a
    r13 = r0
    r12 = r1
    r2 = r13
    r3 = r12
    call fn_01e2b68a
    r6 = r0
    r7 = r1
    r2 = 3680523123
    r3 = 3203626443
    call fn_01e2b68a
    r2 = 2687996582
    r3 = 1058307720
    call fn_01e2a9fe
    r2 = r0
    r3 = r1
    r0 = r6
    r1 = r7
    call fn_01e2b68a
    r2 = 4075971841
    r3 = 1061373144
    call fn_01e2a9fe
    r2 = r0
    r3 = r1
    r0 = r6
    r1 = r7
    call fn_01e2b68a
    r2 = 3377857320
    r3 = 1064135970
    call fn_01e2a9fe
    r2 = r0
    r3 = r1
    r0 = r6
    r1 = r7
    call fn_01e2b68a
    r2 = 2215040567
    r3 = 1066820852
    call fn_01e2a9fe
    r2 = r0
    r3 = r1
    r0 = r6
    r1 = r7
    call fn_01e2b68a
    r2 = 286326394
    r3 = 1069617425
    call fn_01e2a9fe
    r14 = r0
    r15 = r1
    r2 = 1958705876
    r3 = 1056647792
    r0 = r6
    r1 = r7
    call fn_01e2b68a
    r2 = 854632425
    r3 = 1058191375
    call fn_01e2a9fe
    r2 = r0
    r3 = r1
    r0 = r6
    r1 = r7
    call fn_01e2b68a
    r2 = 445452392
    r3 = 1060120311
    call fn_01e2a9fe
    r2 = r0
    r3 = r1
    r0 = r6
    r1 = r7
    call fn_01e2b68a
    r2 = 4276126485
    r3 = 1062722504
    call fn_01e2a9fe
    r2 = r0
    r3 = r1
    r0 = r6
    r1 = r7
    call fn_01e2b68a
    r2 = 3916334227
    r3 = 1065494243
    call fn_01e2a9fe
    r2 = r0
    r3 = r1
    r0 = r6
    r1 = r7
    call fn_01e2b68a
    r2 = 464732670
    r3 = 1068212666
    call fn_01e2a9fe
    r2 = r0
    r3 = r1
    r0 = r13
    r1 = r12
    call fn_01e2b68a
    r2 = r0
    r3 = r1
    r0 = r14
    r1 = r15
    call fn_01e2a9fe
    r7 = r0
    r4 = r1
    r0 = r8
    r1 = r10
    r2 = r13
    r3 = r12
    call fn_01e2b68a
    r5 = r0
    r6 = r1
    r2 = r7
    r3 = r4
    call fn_01e2b68a
    r2 = r0
    r3 = r1
    r4 = [sp+4]
    r0 = r4
    r7 = [sp]
    r1 = r7
    call fn_01e2a9fe
    r2 = r0
    r3 = r1
    r0 = r13
    r1 = r12
    call fn_01e2b68a
    r2 = r0
    r3 = r1
    r0 = r4
    r1 = r7
    call fn_01e2a9fe
    r4 = r0
    r7 = r1
    r2 = 1431655779
    r3 = 1070945621
    r0 = r5
    r1 = r6
    call fn_01e2b68a
    r2 = r4
    r3 = r7
    call fn_01e2a9fe
    r15 = r0
    r14 = r1
    r0 = r8
    r1 = r10
    r2 = r15
    r3 = r14
    call fn_01e2a9fe
    r6 = r0
    r7 = r1
    r0 = 1072010280
    if (r11 < r0) goto .L_01e2a6c6
    r0 = [sp+8]
    call fn_01e2b5c8
    r11 = r0
    r12 = r1
    r0 = r9 >> 30
    r0 = r0 & 2
    r0 = 1 - r0
    call fn_01e2b5c8
    r9 = r0
    r13 = r1
    r0 = r6
    r1 = r7
    r2 = r6
    r3 = r7
    call fn_01e2b68a
    r4 = r0
    r5 = r1
    r0 = r11
    r1 = r12
    r2 = r6
    r3 = r7
    call fn_01e2a9fe
    r2 = r0
    r3 = r1
    r0 = r4
    r1 = r5
    call fn_01e2b094
    r2 = r15
    r3 = r14
    call fn_01e2ba9e
    r2 = r0
    r3 = r1
    r0 = r8
    r1 = r10
    call fn_01e2ba9e
    r2 = 0
    r3 = 3221225472
    call fn_01e2b68a
    r2 = r0
    r3 = r1
    r0 = r11
    r1 = r12
    call fn_01e2a9fe
    r2 = r0
    r3 = r1
    r0 = r9
    r1 = r13
    call fn_01e2b68a
    goto .L_01e2a744
.L_01e2a6c6:
    r0 = [sp+8]
    if (r0 != 1) goto .L_01e2a6d0
    r9 = r7
    goto .L_01e2a748
.L_01e2a6d0:
    r0 = 0
    r2 = r8
    r3 = r10
    call fn_01e2ba9e
    r2 = r0
    r3 = r1
    r0 = r15
    r1 = r14
    call fn_01e2ba9e
    r5 = r0
    r8 = r1
    r1 = 3220176896
    r0 = 0
    r2 = r6
    r3 = r7
    call fn_01e2b094
    r9 = r0
    r4 = r1
    r0 = 0
    r2 = r5
    r3 = r8
    call fn_01e2b68a
    r5 = r0
    r6 = r1
    r0 = 0
    r2 = 0
    r1 = r7
    r3 = r4
    call fn_01e2b68a
    r3 = 1072693248
    r2 = 0
    call fn_01e2a9fe
    r2 = r5
    r3 = r6
    call fn_01e2a9fe
    r2 = r0
    r3 = r1
    r0 = r9
    r1 = r4
    call fn_01e2b68a
    r2 = r0
    r3 = r1
    r0 = 0
    r1 = r4
    call fn_01e2a9fe
.L_01e2a744:
    r6 = r0
    r9 = r1
.L_01e2a748:
    r0 = r6
    r1 = r9
    sp += 12
    {pc, r15-r4} = [sp++]
#endif /* REPLACE_fn_01e2a3a2 */
#ifndef REPLACE_fn_01e2a750

/* sub_01e2a750 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2a750 */
.globl fn_01e2a750
.type fn_01e2a750, @function
fn_01e2a750:
    [--sp] = {rets, r7-r4}
    r4 = r0
    r5 = r4 & 2147483647
    r0 = r5 >> 23
    r6 = r0 + -127
    ifs (r6 > 22) goto .L_01e2a79e
    ifs (r6 <= -1) goto .L_01e2a7b0
    r0 = 8388607
    r5 = r0 >> r6
    if ((r5 & r4) == 0) goto .L_01e2a7d8
    r1 = 1900671690
    r0 = r4
    call fn_01e2ad0c
    r1 = 0
    call fn_01e2b092
    r7 = r4
    ifs (r0 < 1) goto .L_01e2a7d6
    r0 = 8388608
    r0 >>= r6
    r1 = r4 >>> 31
    r0 &= r1
    r0 += r4
    r7 = r0 & ~r5
    goto .L_01e2a7d6
.L_01e2a79e:
    r0 = r4
    r1 = r4
    call fn_01e2ad0c
    if (r5 < 2139095040) goto .L_01e2a7d8
    r4 = r0
    goto .L_01e2a7d8
.L_01e2a7b0:
    r1 = 1900671690
    r0 = r4
    call fn_01e2ad0c
    r1 = 0
    r7 = 0
    call fn_01e2b092
    ifs (r0 < 1) goto .L_01e2a7d4
    ifs (r4 > -1) goto .L_01e2a7d6
    if (r5 == 0) goto .L_01e2a7d4
    r4 = 3212836864
.L_01e2a7d4:
    r7 = r4
.L_01e2a7d6:
    r4 = r7
.L_01e2a7d8:
    r0 = r4
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e2a750 */
#ifndef REPLACE_fn_01e2a7dc

/* sub_01e2a7dc (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2a7dc */
.globl fn_01e2a7dc
.type fn_01e2a7dc, @function
fn_01e2a7dc:
    r0 = 2143289344
    rts
#endif /* REPLACE_fn_01e2a7dc */
#ifndef REPLACE_fn_01e2a7e4

/* sub_01e2a7e4 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2a7e4 */
.globl fn_01e2a7e4
.type fn_01e2a7e4, @function
fn_01e2a7e4:
    [--sp] = {rets, r4}
    r3 = 2147483647
    r4 = r1
    r2 = r0
    if ((r2 & r3) == 0) goto .L_01e2a852
    r0 = r2 & 2147483647
    if (r0 >= 2139095040) goto .L_01e2a820
    r1 = r0 >> 23
    if (r1 != 0) goto .L_01e2a82a
    r1 = 1275068416
    r0 = r2
    call fn_01e2b95c
    r1 = 4294917295
    r2 = r0
    ifs (r4 > r1) goto .L_01e2a82e
    r1 = 228737632
    goto .L_01e2a84c
.L_01e2a820:
    r0 = r2
    r1 = r2
    call fn_01e2ad0c
    goto .L_01e2a850
.L_01e2a82a:
    r0 = r0 >> 23
    goto .L_01e2a834
.L_01e2a82e:
    r0 = uextra(r2, p:23, l:8)
    r0 += -25
.L_01e2a834:
    r0 += r4
    ifs (r0 < 255) goto fn_01e2a856
.globl L_code_01e2a83c
L_code_01e2a83c:
    r4 = 1900671690
.globl L_code_01e2a842
L_code_01e2a842:
    r0 = r4
    r1 = r2
    call fn_01e2a97a
    r1 = r4
.globl L_code_01e2a84c
L_code_01e2a84c:
.L_01e2a84c:
    call fn_01e2b95c
.L_01e2a850:
    r2 = r0
.globl L_code_01e2a852
L_code_01e2a852:
.L_01e2a852:
    r0 = r2
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e2a7e4 */
#ifndef REPLACE_fn_01e2a856

/* sub_01e2a856 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2a856 */
.globl fn_01e2a856
.type fn_01e2a856, @function
fn_01e2a856:
    ifs (r0 < 1) goto fn_01e2a866
    r1 = r2 & 2155872255
    r0 = r0 << 23
    r2 = r0 | r1
    goto L_code_01e2a852
#endif /* REPLACE_fn_01e2a856 */
#ifndef REPLACE_fn_01e2a866

/* sub_01e2a866 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2a866 */
.globl fn_01e2a866
.type fn_01e2a866, @function
fn_01e2a866:
    ifs (r0 > -23) goto fn_01e2a87c
    r0 = g_ram_c351
    ifs (r4 >= r0) goto L_code_01e2a83c
    r4 = 228737632
    goto L_code_01e2a842
#endif /* REPLACE_fn_01e2a866 */
#ifndef REPLACE_fn_01e2a87c

/* sub_01e2a87c (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2a87c */
.globl fn_01e2a87c
.type fn_01e2a87c, @function
fn_01e2a87c:
    r1 = r2 & 2155872255
    r0 = r0 << 23
    r0 = r0 + 209715200
    r0 |= r1
    r1 = 855638016
    goto L_code_01e2a84c
#endif /* REPLACE_fn_01e2a87c */
#ifndef REPLACE_fn_01e2a88e

/* sub_01e2a88e (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2a88e */
.globl fn_01e2a88e
.type fn_01e2a88e, @function
fn_01e2a88e:
    r0 = 0
    r1 = 2146959360
    rts
#endif /* REPLACE_fn_01e2a88e */
#ifndef REPLACE_fn_01e2a898

/* sub_01e2a898 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2a898 */
.globl fn_01e2a898
.type fn_01e2a898, @function
fn_01e2a898:
    [--sp] = {rets, r7-r4}
    r4 = r1
    r1 = uextra(r4, p:20, l:11)
    r5 = r2
    r6 = r0
    if (r1 == 2047) goto .L_01e2a8e0
    if (r1 != 0) goto .L_01e2a8f4
    r0 = r4 & 2147483647
    r0 |= r6
    if (r0 == 0) goto .L_01e2a920
    r3 = 1129316352
    r2 = 0
    r0 = r6
    r1 = r4
    call fn_01e2b68a
    r2 = 4294917295
    r6 = r0
    r4 = r1
    ifs (r5 > r2) goto .L_01e2a8ec
    r2 = 3271095129
    r3 = 27618847
    goto .L_01e2a918
.L_01e2a8e0:
    r1 = r4
    r2 = r6
    r3 = r4
    call fn_01e2a9fe
    goto .L_01e2a91c
.L_01e2a8ec:
    r0 = uextra(r4, p:20, l:11)
    r1 = r0 + -54
.L_01e2a8f4:
    r0 = r1 + r5
    ifs (r0 < 2047) goto fn_01e2a926
.globl L_code_01e2a8fc
L_code_01e2a8fc:
    r5 = 2281731484
    r7 = 2117592124
.globl L_code_01e2a908
L_code_01e2a908:
    r0 = r5
    r1 = r7
    r2 = r6
    r3 = r4
    call fn_01e2a972
    r2 = r5
    r3 = r7
.globl L_code_01e2a918
L_code_01e2a918:
.L_01e2a918:
    call fn_01e2b68a
.L_01e2a91c:
    r6 = r0
    r4 = r1
.globl L_code_01e2a920
L_code_01e2a920:
.L_01e2a920:
    r0 = r6
    r1 = r4
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e2a898 */
#ifndef REPLACE_fn_01e2a926

/* sub_01e2a926 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2a926 */
.globl fn_01e2a926
.type fn_01e2a926, @function
fn_01e2a926:
    ifs (r0 < 1) goto fn_01e2a93a
    r1 = 2148532223
    r1 &= r4
    r0 = r0 << 20
    r4 = r1 | r0
    goto L_code_01e2a920
#endif /* REPLACE_fn_01e2a926 */
#ifndef REPLACE_fn_01e2a93a

/* sub_01e2a93a (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2a93a */
.globl fn_01e2a93a
.type fn_01e2a93a, @function
fn_01e2a93a:
    ifs (r0 > -54) goto fn_01e2a956
    r0 = g_ram_c351
    ifs (r5 >= r0) goto L_code_01e2a8fc
    r5 = 3271095129
    r7 = 27618847
    goto L_code_01e2a908
#endif /* REPLACE_fn_01e2a93a */
#ifndef REPLACE_fn_01e2a956

/* sub_01e2a956 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2a956 */
.globl fn_01e2a956
.type fn_01e2a956, @function
fn_01e2a956:
    r1 = 2148532223
    r1 &= r4
    r0 = r0 << 20
    r0 = r0 + 56623104
    r1 |= r0
    r3 = 1016070144
    r2 = 0
    r0 = r6
    goto L_code_01e2a918
#endif /* REPLACE_fn_01e2a956 */
