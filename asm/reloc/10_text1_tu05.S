/* Phase 1 relocatable text1 TU 05 */
.section .text1.tu_05, "ax", @progbits
#ifndef REPLACE_fn_01e2b094

/* sub_01e2b094 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2b094 */
.globl fn_01e2b094
.type fn_01e2b094, @function
fn_01e2b094:
    [--sp] = {rets, r15-r4}
    sp += -28
    r11 = r2
    [sp+20] = r0
    r4 = 1048575
    r2 = r1 & r4
    [sp+24] = r2
    r14 = r3 & r4
    [sp+16] = r14
    [sp+12] = r11
    r2 = r3 ^ r1
    r9 = r2 & 2147483648
    r4 = uextra(r3, p:20, l:11)
    r15 = uextra(r1, p:20, l:11)
    r2 = r15 + -1
    if (r2 > 2045) goto .L_01e2b25a
    r2 = r4 + -1
    if (r2 >= 2046) goto .L_01e2b25a
    r0 = 0
    [sp+4] = r0
    [sp+8] = r4
    [sp] = r9
.globl L_code_01e2b0e2
L_code_01e2b0e2:
    r13 = [sp+20]
    r0 = [sp+24]
    [sp+20] = r13
    r12 = r0 | 1048576
    [sp+24] = r12
    r10 = r14 | 1048576
    [sp+16] = r10
    [sp+12] = r11
    r4 = r11 >> 21
    r4 <= insert(r10, p:11, l:21)
    r0 = 1963258675
    r7 = r0 - r4
    r1 = 0
    r3 = 0
    r8 = 0
    r0 = r7
    r2 = r4
    call fn_01e2b926
    r0 = 0 - r1
    r1 = 0
    r3 = 0
    r2 = r7
    call fn_01e2b926
    r7 = r0 >> 31
    r7 <= insert(r1, p:1, l:31)
    r1 = 0
    r3 = 0
    r0 = r7
    r2 = r4
    call fn_01e2b926
    r0 = 0 - r1
    r1 = 0
    r3 = 0
    r2 = r7
    call fn_01e2b926
    r7 = r0 >> 31
    r7 <= insert(r1, p:1, l:31)
    r1 = 0
    r3 = 0
    r0 = r7
    r2 = r4
    call fn_01e2b926
    r0 = 0 - r1
    r1 = 0
    r3 = 0
    r2 = r7
    call fn_01e2b926
    r0 = r0 >> 31
    r0 <= insert(r1, p:1, l:31)
    r7 = r0 + -1
    r1 = 0
    r3 = 0
    r0 = r7
    r2 = r4
    call fn_01e2b926
    r4 = r0
    r6 = r1
    r2 = r11 << 11
    r1 = 0
    r3 = 0
    r0 = r7
    call fn_01e2b926
    r0 = r4 + r1
    r1 = r6 + r8 + c
    r4 = r8 - r0
    r0 = r8 - r1 - !c
    r1 = 0
    r3 = 0
    r2 = r7
    call fn_01e2b926
    r6 = r0
    r5 = r1
    r1 = 0
    r3 = 0
    r0 = r4
    r2 = r7
    call fn_01e2b926
    r0 = r6 + r1
    r1 = r5 + r8 + c
    r2 = -1
    r14 = r0 - 2
    r5 = r1 + r2 + c
    r6 = r13 >> 30
    r6 <= insert(r12, p:2, l:30)
    r1 = 0
    r3 = 0
    r0 = r14
    r2 = r6
    call fn_01e2b926
    r12 = r0
    r7 = r1
    r1 = 0
    r3 = 0
    r0 = r5
    r2 = r6
    call fn_01e2b926
    .short 0xbe07 /* exact-enc: r7 = r7 + r0 */
    r9 = r1 + r8 + c
    r6 = r13 << 2
    r1 = 0
    r3 = 0
    r0 = r5
    r2 = r6
    call fn_01e2b926
    r5 = r0
    .short 0xbe47 /* exact-enc: r7 = r7 + r1 */
    r4 = r9 + r8 + c
    r1 = 0
    r3 = 0
    r0 = r14
    r2 = r6
    call fn_01e2b926
    r0 = r5 & 4294967292
    .short 0xb040 /* exact-enc: r0 = r0 + r1 */
    r1 = r8 + r8 + c
    r0 += r12
    r0 = r1 + r8 + c
    .short 0xbe07 /* exact-enc: r7 = r7 + r0 */
    r4 = r4 + r8 + c
    r0 = r4 >> 21
    r1 = [sp+8]
    r1 = r15 - r1
    r2 = [sp+4]
    r5 = r2 + r1
    if (r0 != 0) goto .L_01e2b286
    r0 = r7
    r1 = r4
    r2 = r11
    r3 = r10
    call fn_01e2b926
    r2 = r13 << 21
    r0 = r8 - r0
    r1 = r2 - r1 - !c
    r5 += -1
    goto .L_01e2b2a6
.L_01e2b25a:
    r5 = 1
    r7 = 1
    if (r0 == 0) goto .L_01e2b262
    r7 = 0
.L_01e2b262:
    r6 = r1 & 2147483647
    r12 = r6 >> 20
    if (r12 < 2047) goto .L_01e2b272
    r5 = 0
.L_01e2b272:
    r10 = 2146435072
    if (r6 == r10) goto .L_01e2b27e
    r7 = r5
.L_01e2b27e:
    if (r7 != 0) goto .L_01e2b2f8
    r9 = r1 | 524288
    goto .L_01e2b346
.L_01e2b286:
    r7 = r7 >> 1
    r7 <= insert(r4, p:31, l:1)
    r4 = r4 >> 1
    r0 = r7
    r1 = r4
    r2 = r11
    r3 = r10
    call fn_01e2b926
    r2 = r13 << 20
    r0 = r8 - r0
    r1 = r2 - r1 - !c
.L_01e2b2a6:
    r9 = [sp]
    r2 = r5 + 1023
    ifs (r2 < 2047) goto .L_01e2b2be
    r0 = 2146435072
    r9 |= r0
    goto .L_01e2b344
.L_01e2b2be:
    ifs (r2 <= 0) goto .L_01e2b344
    r3 = r0 << 1
    r6 = 1
    r5 = 1
    if (r3 > r11) goto .L_01e2b2ce
    r5 = 0
.L_01e2b2ce:
    r0 = r0 >> 31
    r0 <= insert(r1, p:1, l:31)
    if (r0 > r10) goto .L_01e2b2da
    r6 = 0
.L_01e2b2da:
    if (r0 == r10) goto .L_01e2b2e0
    r5 = r6
.L_01e2b2e0:
    r0 = 1048575
    r1 = r4 & r0
    r1 <= insert(r2, p:20, l:12)
    r0 = r7 + r5
    r1 = r1 + r8 + c
    r9 |= r1
    goto .L_01e2b346
.L_01e2b2f8:
    r7 = r3 & 2147483647
    r2 = 1
    r5 = 1
    if (r11 == 0) goto .L_01e2b306
    r5 = 0
.L_01e2b306:
    r8 = r7 >> 20
    if (r8 < 2047) goto .L_01e2b312
    r2 = 0
.L_01e2b312:
    if (r7 == r10) goto .L_01e2b318
    r5 = r2
.L_01e2b318:
    if (r5 != 0) goto .L_01e2b322
    r9 = r3 | 524288
    r0 = r11
    goto .L_01e2b346
.L_01e2b322:
    r2 = r6 ^ r10
    r2 |= r0
    if (r2 != 0) goto .L_01e2b33a
    r2 = r7 ^ r10
    r2 = r2 | r11
    if (r2 != 0) goto .L_01e2b34c
.globl L_code_01e2b334
L_code_01e2b334:
    r9 = r10 + 524288
    goto .L_01e2b344
.L_01e2b33a:
    r1 = r7 ^ r10
    r1 = r1 | r11
    if (r1 != 0) goto fn_01e2b356
.globl L_code_01e2b344
L_code_01e2b344:
.L_01e2b344:
    r0 = 0
.L_01e2b346:
    r1 = r9
    sp += 28
    {pc, r15-r4} = [sp++]
.L_01e2b34c:
    r2 = r3 & 2147483648
    r9 = r2 ^ r1
    goto .L_01e2b346
#endif /* REPLACE_fn_01e2b094 */
#ifndef REPLACE_fn_01e2b356

/* sub_01e2b356 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2b356 */
.globl fn_01e2b356
.type fn_01e2b356, @function
fn_01e2b356:
    r0 |= r6
    if (r0 == 0) goto .L_01e2b388
    r0 = r11 | r7
    if (r0 == 0) goto fn_01e2b390
    r5 = 0
    if (r12 != 0) goto .L_01e2b36c
    r0 = sp + 20
    call fn_01e2b396
    r5 = r0
.L_01e2b36c:
    [sp+8] = r4
    [sp] = r9
    if (r8 != 0) goto .L_01e2b384
    r0 = sp + 12
    call fn_01e2b396
    r14 = [sp+16]
    r11 = [sp+12]
    r5 = r5 - r0
.L_01e2b384:
    [sp+4] = r5
    goto L_code_01e2b0e2
.L_01e2b388:
    r0 = r11 | r7
    if (r0 == 0) goto L_code_01e2b334
    goto L_code_01e2b344
#endif /* REPLACE_fn_01e2b356 */
#ifndef REPLACE_fn_01e2b390

/* sub_01e2b390 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2b390 */
.globl fn_01e2b390
.type fn_01e2b390, @function
fn_01e2b390:
    r9 = r9 | r10
    goto L_code_01e2b344
#endif /* REPLACE_fn_01e2b390 */
#ifndef REPLACE_fn_01e2b396

/* sub_01e2b396 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2b396 */
.globl fn_01e2b396
.type fn_01e2b396, @function
fn_01e2b396:
    [--sp] = {rets, r5, r4}
    r4 = r0
    r1 = [r4 + 4]
    r0 = [r4 + 0]
    if (r1 == 0) goto .L_01e2b3a6
    r5 = clz(r1)
    goto .L_01e2b3ae
.L_01e2b3a6:
    r2 = clz(r0)
    r5 = r2 | 32
.L_01e2b3ae:
    r2 = r5 + -11
    call fn_01e2ae76
    [r4 + 4] = r1
    r1 = 12 - r5
    [r4 + 0] = r0
    r0 = r1
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e2b396 */
#ifndef REPLACE_fn_01e2b3c2

/* tk5_algo_f60_cmp (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2b3c2 */
.globl fn_01e2b3c2
.type fn_01e2b3c2, @function
fn_01e2b3c2:
.globl tk5_algo_f60_cmp
.set tk5_algo_f60_cmp, fn_01e2b3c2
    [--sp] = {rets, r12-r4}
    r8 = 8388607
    r2 = r1 & r8
    r9 = r0 & r8
    r3 = r1 ^ r0
    r10 = r3 & 2147483648
    r7 = uextra(r0, p:23, l:8)
    r3 = r7 + -1
    r4 = uextra(r1, p:23, l:8)
    if (r3 > 253) goto .L_01e2b48a
    r3 = r4 + -1
    r11 = 0
    if (r3 >= 254) goto .L_01e2b48a
.L_01e2b3f4:
    r12 = r2 | 8388608
    r5 = r12 << 8
    r0 = 1963258675
    r6 = r0 - r5
    r1 = 0
    r3 = 0
    r0 = r6
    r2 = r5
    call fn_01e2b926
    r0 = 0 - r1
    r1 = 0
    r3 = 0
    r2 = r6
    call fn_01e2b926
    r6 = r0 >> 31
    r6 <= insert(r1, p:1, l:31)
    r1 = 0
    r3 = 0
    r0 = r6
    r2 = r5
    call fn_01e2b926
    r0 = 0 - r1
    r1 = 0
    r3 = 0
    r2 = r6
    call fn_01e2b926
    r6 = r0 >> 31
    r6 <= insert(r1, p:1, l:31)
    r1 = 0
    r3 = 0
    r0 = r6
    r2 = r5
    call fn_01e2b926
    r0 = 0 - r1
    r1 = 0
    r3 = 0
    r2 = r6
    call fn_01e2b926
    r0 = r0 >> 31
    r0 <= insert(r1, p:1, l:31)
    r0 += -2
    r1 = r9 << 1
    r2 = r1 | 16777216
    r1 = 0
    r3 = 0
    call fn_01e2b926
    r0 = r1 >> 24
    r2 = r7 - r4
    r2 += r11
    if (r0 != 0) goto .L_01e2b49e
    r0 = r9 << 24
    r0 -= r1 * r12
    r2 += -1
    goto .L_01e2b4a8
.L_01e2b48a:
    r5 = r0 & 2147483647
    r6 = 2139095041
    if (r5 < r6) goto .L_01e2b4d2
    r10 = r0 | 4194304
    goto .L_01e2b530
.L_01e2b49e:
    r0 = r9 << 23
    r1 = r1 >> 1
    r0 -= r1 * r12
.L_01e2b4a8:
    r2 += 127
    ifs (r2 < 255) goto .L_01e2b4b6
.L_01e2b4b0:
    r10 = r10 | 2139095040
    goto .L_01e2b530
.L_01e2b4b6:
    ifs (r2 <= 0) goto .L_01e2b530
    r3 = r0 << 1
    r0 = 1
    if (r3 > r12) goto .L_01e2b4c4
    r0 = 0
.L_01e2b4c4:
    r1 = r1 & r8
    r1 <= insert(r2, p:23, l:9)
    .short 0xb040 /* exact-enc: r0 = r0 + r1 */
    r10 |= r0
    goto .L_01e2b530
.L_01e2b4d2:
    r3 = r1 & 2147483647
    if (r3 < r6) goto .L_01e2b4e0
    r10 = r1 | 4194304
    goto .L_01e2b530
.L_01e2b4e0:
    if (r5 != 2139095040) goto .L_01e2b4f4
    if (r3 != 2139095040) goto .L_01e2b528
.globl L_code_01e2b4ec
L_code_01e2b4ec:
    r10 = 2143289344
    goto .L_01e2b530
.L_01e2b4f4:
    if (r3 == 2139095040) goto .L_01e2b530
    if (r5 == 0) goto fn_01e2b534
    if (r3 == 0) goto .L_01e2b4b0
    r0 = r5 >> 23
    r11 = 0
    if (r0 != 0) goto .L_01e2b512
    r0 = clz(r9)
    r1 = r0 + -8
    r9 <<= r1
    r11 = 9 - r0
.L_01e2b512:
    r0 = r3 >> 23
    if (r0 != 0) goto .L_01e2b3f4
    r0 = clz(r2)
    r1 = r0 + -8
    r2 <<= r1
    r0 += r11
    r11 = r0 + -9
    goto .L_01e2b3f4
.L_01e2b528:
    r1 = r1 & 2147483648
    r10 = r1 ^ r0
.globl L_code_01e2b530
L_code_01e2b530:
.L_01e2b530:
    r0 = r10
    {pc, r12-r4} = [sp++]
#endif /* REPLACE_fn_01e2b3c2 */
#ifndef REPLACE_fn_01e2b534

/* sub_01e2b534 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2b534 */
.globl fn_01e2b534
.type fn_01e2b534, @function
fn_01e2b534:
    if (r3 == 0) goto L_code_01e2b4ec
    goto L_code_01e2b530
#endif /* REPLACE_fn_01e2b534 */
#ifndef REPLACE_fn_01e2b538

/* sub_01e2b538 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2b538 */
.globl fn_01e2b538
.type fn_01e2b538, @function
fn_01e2b538:
    [--sp] = {rets, r4}
    r4 = r1
    r1 = uextra(r4, p:20, l:11)
    r2 = r1 + -1023
    ifs (r2 < 0) goto .L_01e2b55a
    if (r2 < 32) goto .L_01e2b55e
    r0 = 2147483648
    ifs (r4 < 0) goto .L_01e2b57a
    .short 0xfb40, 0x0fff /* exact-enc: r0 = r0 + 4294967295 */
    {pc, r4} = [sp++]
.L_01e2b55a:
    r0 = 0
    {pc, r4} = [sp++]
.L_01e2b55e:
    r1 = 1048575
    r1 &= r4
    r1 |= 1048576
    r2 = 52 - r2
    call fn_01e2b662
    r3 = r4 >>> 31
    r2 = r3 | 1
    call fn_01e2b926
.L_01e2b57a:
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e2b538 */
#ifndef REPLACE_fn_01e2b57c

/* sub_01e2b57c (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2b57c */
.globl fn_01e2b57c
.type fn_01e2b57c, @function
fn_01e2b57c:
    [--sp] = {rets, r4}
    r1 = r0
    r2 = uextra(r1, p:23, l:8)
    r0 = 0
    if (r2 < 127) goto .L_01e2b5c6
    r3 = r2 + -127
    r0 = r1 >>> 31
    r0 |= 1
    if (r3 < 32) goto .L_01e2b5a0
    if (r0 == 1) goto .L_01e2b5b6
    r0 = 2147483648
    {pc, r4} = [sp++]
.L_01e2b5a0:
    r4 = 8388607
    r1 &= r4
    r1 |= 8388608
    ifs (r3 > 22) goto .L_01e2b5be
    r2 = 150 - r2
    r1 >>= r2
    goto .L_01e2b5c4
.L_01e2b5b6:
    r0 = 2147483647
    {pc, r4} = [sp++]
.L_01e2b5be:
    r2 = r2 + -150
    r1 <<= r2
.L_01e2b5c4:
    r0 = r1 * r0
.L_01e2b5c6:
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e2b57c */
#ifndef REPLACE_fn_01e2b5c8

/* sub_01e2b5c8 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2b5c8 */
.globl fn_01e2b5c8
.type fn_01e2b5c8, @function
fn_01e2b5c8:
    [--sp] = {rets, r5, r4}
    r4 = r0
    if (r4 == 0) goto fn_01e2b5fc
    r0 = r4 >>> 31
    r1 = r4 + r0
    r0 ^= r1
    r1 = clz(r0)
    r5 = r1 ^ 31
    r2 = 52 - r5
    r1 = 0
    call fn_01e2ae76
    r1 ^= 1048576
    r2 = r5 << 20
    .short 0xb281 /* exact-enc: r1 = r1 + r2 */
    r2 = 1072693248
    .short 0xb281 /* exact-enc: r1 = r1 + r2 */
    r2 = r4 & 2147483648
    r1 |= r2
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e2b5c8 */
#ifndef REPLACE_fn_01e2b5fc

/* sub_01e2b5fc (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2b5fc */
.globl fn_01e2b5fc
.type fn_01e2b5fc, @function
fn_01e2b5fc:
    r0 = 0
    r1 = 0
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e2b5fc */
#ifndef REPLACE_fn_01e2b602

/* sub_01e2b602 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2b602 */
.globl fn_01e2b602
.type fn_01e2b602, @function
fn_01e2b602:
    [--sp] = {rets, r5, r4}
    if (r0 == 0) goto .L_01e2b626
    r1 = r0 >>> 31
    r2 = r0 + r1
    r2 ^= r1
    r1 = clz(r2)
    r1 = r1 ^ 31
    r0 = r0 & 2147483648
    if (r1 > 23) goto .L_01e2b62a
    r3 = 23 - r1
    r2 <<= r3
    r2 ^= 8388608
    goto .L_01e2b656
.L_01e2b626:
    r0 = 0
    {pc, r5, r4} = [sp++]
.L_01e2b62a:
    r3 = 55 - r1
    r4 = r2 << r3
    r3 = 1
    if (r4 > 2147483648) goto .L_01e2b63c
    r3 = 0
.L_01e2b63c:
    r5 = r1 + -23
    r2 >>= r5
    r5 = r3 + r2
    r5 = r5 & 1
    if (r4 == 2147483648) goto .L_01e2b650
    r5 = 0
.L_01e2b650:
    r2 ^= 8388608
    .short 0xb4c2 /* exact-enc: r2 = r2 + r3 */
    .short 0xb542 /* exact-enc: r2 = r2 + r5 */
.L_01e2b656:
    r1 = r1 << 23
    .short 0xb281 /* exact-enc: r1 = r1 + r2 */
    r1 = r1 + 1065353216
    r0 |= r1
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e2b602 */
