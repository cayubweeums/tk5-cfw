/* Phase 1 relocatable text1 TU 09 */
.section .text1.tu_09, "ax", @progbits
#ifndef REPLACE_fn_01e2b95c

/* tk5_algo_f60_op_7226 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2b95c */
.globl fn_01e2b95c
.type fn_01e2b95c, @function
fn_01e2b95c:
.globl tk5_algo_f60_op_7226
.set tk5_algo_f60_op_7226, fn_01e2b95c
    [--sp] = {rets, r10-r4}
    r8 = 8388607
    r10 = r1 & r8
    r2 = r0 & r8
    r3 = r1 ^ r0
    r4 = r3 & 2147483648
    r6 = uextra(r0, p:23, l:8)
    r3 = r6 + -1
    r7 = uextra(r1, p:23, l:8)
    if (r3 > 253) goto .L_01e2b9bc
    r3 = r7 + -1
    r5 = 0
    if (r3 >= 254) goto .L_01e2b9bc
.L_01e2b98e:
    r2 |= 8388608
    r0 = r10 << 8
    .short 0xfd00, 0x0c80 /* exact-enc: r0 = r0 | 2147483648 */
    r1 = 0
    r3 = 0
    call fn_01e2b926
    r2 = r6 + r7
    .short 0xb542 /* exact-enc: r2 = r2 + r5 */
    r2 += -127
    if ((r1 & 8388608) != 0) goto .L_01e2b9d0
    r3 = r0 >> 31
    r3 <= insert(r1, p:1, l:31)
    r0 = r0 << 1
    r1 = r3
    ifs (r2 >= 255) goto .L_01e2b9d8
    goto .L_01e2b9de
.L_01e2b9bc:
    r5 = r0 & 2147483647
    r3 = 2139095041
    if (r5 < r3) goto .L_01e2b9ec
    r4 = r0 | 4194304
    goto fn_01e2ba9a
.L_01e2b9d0:
    .short 0x9412 /* exact-enc: r2 = r2 + 1 */
    ifs (r2 < 255) goto .L_01e2b9de
.L_01e2b9d8:
    r4 = r4 | 2139095040
    goto fn_01e2ba9a
.L_01e2b9de:
    ifs (r2 <= 0) goto .L_01e2ba0e
    r1 = r1 & r8
    r1 <= insert(r2, p:23, l:9)
    goto .L_01e2ba32
.L_01e2b9ec:
    r9 = r1 & 2147483647
    if (r9 < r3) goto .L_01e2b9fa
    r4 = r1 | 4194304
    goto fn_01e2ba9a
.L_01e2b9fa:
    if (r5 != 2139095040) goto .L_01e2ba50
    if (r9 == 0) goto .L_01e2ba62
    r1 = r1 & 2147483648
    r4 = r1 ^ r0
    goto fn_01e2ba9a
.L_01e2ba0e:
    r2 = 1 - r2
    if (r2 > 31) goto fn_01e2ba9a
    r3 = r0 >> r2
    r5 = 32 - r2
    r6 = r1 << r5
    r3 |= r6
    r5 = r0 << r5
    r0 = 1
    if (r5 != 0) goto .L_01e2ba2e
    r0 = 0
.L_01e2ba2e:
    r0 |= r3
    r1 >>= r2
.L_01e2ba32:
    r2 = 2147483649
    r4 |= r1
    if (r0 < r2) goto .L_01e2ba42
    .short 0x9814 /* exact-enc: r4 = r4 + 1 */
    goto fn_01e2ba9a
.L_01e2ba42:
    if (r0 != 2147483648) goto fn_01e2ba9a
    r0 = r1 & 1
    .short 0xb804 /* exact-enc: r4 = r4 + r0 */
    goto fn_01e2ba9a
.L_01e2ba50:
    if (r9 != 2139095040) goto .L_01e2ba6a
    if (r5 == 0) goto .L_01e2ba62
    r0 = r0 & 2147483648
    r4 = r0 ^ r1
    goto fn_01e2ba9a
.L_01e2ba62:
    r4 = 2143289344
    goto fn_01e2ba9a
.L_01e2ba6a:
    if (r5 == 0) goto fn_01e2ba9a
    if (r9 == 0) goto fn_01e2ba9a
    r0 = r5 >> 23
    r5 = 0
    if (r0 != 0) goto .L_01e2ba84
    r0 = clz(r2)
    r1 = r0 + -8
    r2 <<= r1
    r5 = 9 - r0
.L_01e2ba84:
    r0 = r9 >> 23
    if (r0 != 0) goto .L_01e2b98e
    r0 = clz(r10)
    r1 = 9 - r0
    .short 0xba45 /* exact-enc: r5 = r5 + r1 */
    r0 += -8
    r10 <<= r0
    goto .L_01e2b98e
#endif /* REPLACE_fn_01e2b95c */
#ifndef REPLACE_fn_01e2ba9a

/* sub_01e2ba9a (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2ba9a */
.globl fn_01e2ba9a
.type fn_01e2ba9a, @function
fn_01e2ba9a:
    r0 = r4
    {pc, r10-r4} = [sp++]
#endif /* REPLACE_fn_01e2ba9a */
#ifndef REPLACE_fn_01e2ba9e

/* sub_01e2ba9e (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2ba9e */
.globl fn_01e2ba9e
.type fn_01e2ba9e, @function
fn_01e2ba9e:
    .short 0xfd13, 0x3c80 /* exact-enc: r3 = r3 ^ 2147483648 */
    goto fn_01e2a9fe
#endif /* REPLACE_fn_01e2ba9e */
#ifndef REPLACE_fn_01e2baa6

/* tk5_algo_f60_op_b95c (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2baa6 */
.globl fn_01e2baa6
.type fn_01e2baa6, @function
fn_01e2baa6:
    .short 0xfd11, 0x1c80 /* exact-enc: r1 = r1 ^ 2147483648 */
    goto fn_01e2ad0c
#endif /* REPLACE_fn_01e2baa6 */
#ifndef REPLACE_fn_01e2baae

/* sub_01e2baae (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2baae */
.globl fn_01e2baae
.type fn_01e2baae, @function
fn_01e2baae:
    [--sp] = {rets, r4}
    sp += -4
    r4 = 0
    [sp] = r4
    call fn_01e2babe
    sp += 4
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e2baae */
