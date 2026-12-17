/* Phase 1 relocatable text1 TU 07 */
.section .text1.tu_07, "ax", @progbits
#ifndef REPLACE_fn_01e2b68a

/* sub_01e2b68a (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2b68a */
.globl fn_01e2b68a
.type fn_01e2b68a, @function
fn_01e2b68a:
    [--sp] = {rets, r15-r4}
    sp += -20
    r6 = r2
    r5 = r0
    [sp+12] = r5
    r2 = 1048575
    r0 = r1 & r2
    [sp+16] = r0
    r13 = r3 & r2
    [sp+8] = r13
    [sp+4] = r6
    r0 = r3 ^ r1
    r12 = r0 & 2147483648
    r14 = uextra(r3, p:20, l:11)
    r15 = uextra(r1, p:20, l:11)
    r0 = r15 + -1
    r9 = 0
    if (r0 > 2045) goto .L_01e2b782
    r0 = r14 + -1
    if (r0 >= 2046) goto .L_01e2b782
    [sp] = r12
.globl L_code_01e2b6d4
L_code_01e2b6d4:
    r7 = [sp+12]
    r0 = [sp+16]
    [sp+12] = r7
    r5 = r0 | 1048576
    [sp+16] = r5
    [sp+4] = r6
    r4 = r6 << 11
    r1 = 0
    r3 = 0
    r8 = 0
    r0 = r7
    r2 = r4
    call fn_01e2b926
    r10 = r0
    r11 = r1
    r1 = 0
    r3 = 0
    r0 = r5
    r2 = r4
    call fn_01e2b926
    r4 = r0
    r12 = r1
    r6 = r6 >> 21
    r0 = r13 | 1048576
    [sp+8] = r0
    r6 <= insert(r0, p:11, l:21)
    r1 = 0
    r3 = 0
    r0 = r6
    r2 = r7
    call fn_01e2b926
    r7 = r1
    r0 += r11
    r1 = r8 + r8 + c
    r11 = -2048
    r2 = r4 & r11
    r13 = r0 + r2
    r4 = r1 + r8 + c
    r1 = 0
    r3 = 0
    r0 = r5
    r2 = r6
    call fn_01e2b926
    .short 0xb1c0 /* exact-enc: r0 = r0 + r7 */
    r1 = r1 + r8 + c
    r0 += r12
    r1 = r1 + r8 + c
    r5 = r0 + r4
    r7 = r1 + r8 + c
    r6 = r10 & r11
    r0 = r15 + r14
    r0 += r9
    r0 = r0 + -1023
    if ((r7 & 1048576) != 0) goto .L_01e2b7ae
    r1 = r6 >> 31
    r1 <= insert(r13, p:1, l:31)
    r2 = r5 >> 31
    r2 <= insert(r7, p:1, l:31)
    r3 = r13 >> 31
    r3 <= insert(r5, p:1, l:31)
    r6 = r6 << 1
    r5 = r3
    r7 = r2
    r13 = r1
    goto .L_01e2b7b0
.L_01e2b782:
    r7 = 1
    r4 = 1
    if (r5 == 0) goto .L_01e2b78a
    r4 = 0
.L_01e2b78a:
    r2 = r1 & 2147483647
    r10 = r2 >> 20
    if (r10 < 2047) goto .L_01e2b79a
    r7 = 0
.L_01e2b79a:
    r9 = 2146435072
    if (r2 == r9) goto .L_01e2b7a6
    r4 = r7
.L_01e2b7a6:
    if (r4 != 0) goto .L_01e2b7da
    r12 = r1 | 524288
    goto .L_01e2b8a6
.L_01e2b7ae:
    .short 0x9010 /* exact-enc: r0 = r0 + 1 */
.L_01e2b7b0:
    r12 = [sp]
    r1 = 1048575
    ifs (r0 < 2047) goto .L_01e2b7cc
    r0 = 2146435072
    r12 |= r0
.globl L_code_01e2b7c8
L_code_01e2b7c8:
.L_01e2b7c8:
    r5 = 0
    goto .L_01e2b8a6
.L_01e2b7cc:
    ifs (r0 <= 0) goto .L_01e2b81a
    r1 &= r7
    r1 <= insert(r0, p:20, l:12)
    r11 = r13
    goto .L_01e2b86c
.L_01e2b7da:
    r4 = r3 & 2147483647
    r0 = 1
    r7 = 1
    if (r6 == 0) goto .L_01e2b7e6
    r7 = 0
.L_01e2b7e6:
    r8 = r4 >> 20
    if (r8 < 2047) goto .L_01e2b7f2
    r0 = 0
.L_01e2b7f2:
    if (r4 == r9) goto .L_01e2b7f8
    r7 = r0
.L_01e2b7f8:
    if (r7 != 0) goto .L_01e2b802
    r12 = r3 | 524288
.L_01e2b7fe:
    r5 = r6
    goto .L_01e2b8a6
.L_01e2b802:
    r0 = r2 ^ r9
    r0 |= r5
    if (r0 != 0) goto .L_01e2b8ae
    r0 = r6 | r4
    if (r0 == 0) goto .L_01e2b8c6
    r0 = r3 & 2147483648
    r12 = r0 ^ r1
    goto .L_01e2b8a6
.L_01e2b81a:
    r9 = 1 - r0
    if (r9 > 63) goto .L_01e2b7c8
    r4 = r12
    r10 = 64 - r9
    r0 = r5
    r1 = r7
    r2 = r10
    call fn_01e2ae76
    r11 = r0
    r12 = r1
    r0 = r6
    r1 = r13
    r2 = r9
    call fn_01e2b662
    r8 = r11 | r0
    r11 = r12 | r1
    r0 = r6
    r1 = r13
    r2 = r10
    call fn_01e2ae76
    r1 |= r0
    r0 = 1
    if (r1 != 0) goto .L_01e2b85a
    r0 = 0
.L_01e2b85a:
    r6 = r8 | r0
    r0 = r5
    r1 = r7
    r2 = r9
    call fn_01e2b662
    r5 = r0
    r12 = r4
.L_01e2b86c:
    r2 = 1
    r0 = 1
    if (r6 == 0) goto .L_01e2b874
    r0 = 0
.L_01e2b874:
    ifs (r11 > -1) goto .L_01e2b87a
    r2 = 0
.L_01e2b87a:
    if (r11 == 2147483648) goto .L_01e2b882
    r0 = r2
.L_01e2b882:
    r12 |= r1
    if (r0 != 0) goto .L_01e2b892
    r0 = 0
    r5 = r5 - 4294967295
    r12 = r12 + r0 + c
    goto .L_01e2b8a6
.L_01e2b892:
    r0 = r11 ^ 2147483648
    r0 |= r6
    if (r0 != 0) goto .L_01e2b8a6
    r0 = r5 & 1
    r1 = 0
    .short 0xba05 /* exact-enc: r5 = r5 + r0 */
    r12 = r12 + r1 + c
.L_01e2b8a6:
    r0 = r5
    r1 = r12
    sp += 20
    {pc, r15-r4} = [sp++]
.L_01e2b8ae:
    r0 = r4 ^ r9
    r0 |= r6
    if (r0 != 0) goto fn_01e2b8cc
    r0 = r5 | r2
    if (r0 == 0) goto .L_01e2b8c6
    r0 = r1 & 2147483648
    r12 = r0 ^ r3
    goto .L_01e2b7fe
.L_01e2b8c6:
    r12 = r9 + 524288
    goto .L_01e2b7c8
#endif /* REPLACE_fn_01e2b68a */
#ifndef REPLACE_fn_01e2b8cc

/* sub_01e2b8cc (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2b8cc */
.globl fn_01e2b8cc
.type fn_01e2b8cc, @function
fn_01e2b8cc:
    r0 = r5 | r2
    if (r0 == 0) goto L_code_01e2b7c8
    r0 = r6 | r4
    if (r0 == 0) goto L_code_01e2b7c8
    r9 = 0
    if (r10 != 0) goto .L_01e2b8e4
    r0 = sp + 12
    call fn_01e2b8fa
    r9 = r0
.L_01e2b8e4:
    [sp] = r12
    if (r8 != 0) goto L_code_01e2b6d4
    r0 = sp + 4
    call fn_01e2b8fa
    r13 = [sp+8]
    r6 = [sp+4]
    r9 += r0
    goto L_code_01e2b6d4
#endif /* REPLACE_fn_01e2b8cc */
#ifndef REPLACE_fn_01e2b8fa

/* tk5_fatfs_clz_normalize_b (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2b8fa */
.globl fn_01e2b8fa
.type fn_01e2b8fa, @function
fn_01e2b8fa:
.globl tk5_fatfs_clz_normalize_b
.set tk5_fatfs_clz_normalize_b, fn_01e2b8fa
    [--sp] = {rets, r5, r4}
    r4 = r0
    r1 = [r4 + 4]
    r0 = [r4 + 0]
    if (r1 == 0) goto .L_01e2b90a
    r5 = clz(r1)
    goto .L_01e2b912
.L_01e2b90a:
    r2 = clz(r0)
    r5 = r2 | 32
.L_01e2b912:
    r2 = r5 + -11
    call fn_01e2ae76
    [r4 + 4] = r1
    r1 = 12 - r5
    [r4 + 0] = r0
    r0 = r1
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e2b8fa */
