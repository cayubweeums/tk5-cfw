/* Phase 1 relocatable text1 TU 03 */
.section .text1.tu_03, "ax", @progbits
#ifndef REPLACE_fn_01e2a972

/* sub_01e2a972 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2a972 */
.globl fn_01e2a972
.type fn_01e2a972, @function
fn_01e2a972:
    r2 = r3 >> 31
    r1 <= insert(r2, p:31, l:1)
    rts
#endif /* REPLACE_fn_01e2a972 */
#ifndef REPLACE_fn_01e2a97a

/* sub_01e2a97a (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2a97a */
.globl fn_01e2a97a
.type fn_01e2a97a, @function
fn_01e2a97a:
    r1 = r1 >> 31
    r0 <= insert(r1, p:31, l:1)
    rts
#endif /* REPLACE_fn_01e2a97a */
#ifndef REPLACE_fn_01e2a982

/* sub_01e2a982 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2a982 */
.globl fn_01e2a982
.type fn_01e2a982, @function
fn_01e2a982:
    r1 = r0 >>> 31
    r0 += r1
    r0 ^= r1
    rts
#endif /* REPLACE_fn_01e2a982 */
#ifndef REPLACE_fn_01e2a98a

/* tk5_fatfs_c90_store_a98a (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2a98a */
.globl fn_01e2a98a
.type fn_01e2a98a, @function
fn_01e2a98a:
.globl tk5_fatfs_c90_store_a98a
.set tk5_fatfs_c90_store_a98a, fn_01e2a98a
    r1 = g_ram_0c90
    r1 = [r1 + 0]
    r2 = 0
    [r1 + 168] = r2
    [r1 + 164] = r0
    rts
#endif /* REPLACE_fn_01e2a98a */
#ifndef REPLACE_fn_01e2a99e

/* sub_01e2a99e (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2a99e */
.globl fn_01e2a99e
.type fn_01e2a99e, @function
fn_01e2a99e:
    [--sp] = {rets, r4}
    r0 = g_ram_0c90
    r0 = [r0 + 0]
    r4 = r0 + 164
    r0 = [r4 + 0]
    r1 = [r4 + 4]
    r2 = 1284865837
    r3 = 1481765933
    call fn_01e2b926
    r2 = 0
    r3 = r0 - 4294967295
    r0 = r1 + r2 + c
    [r4 + 4] = r0
    r0 &= 2147483647
    [r4 + 0] = r3
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e2a99e */
#ifndef REPLACE_fn_01e2a9d2

/* tk5_fatfs_strncpy_zeropad (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2a9d2 */
.globl fn_01e2a9d2
.type fn_01e2a9d2, @function
fn_01e2a9d2:
.globl tk5_fatfs_strncpy_zeropad
.set tk5_fatfs_strncpy_zeropad, fn_01e2a9d2
    [--sp] = {rets, r6-r4}
    r3 = 0
    r5 = 0
    r4 = r0
    if (r2 == 0) goto .L_01e2a9fa
    r5 = r2
.L_01e2a9de:
    r2 = b[r1 ++= 1] (u)
    r6 = r5
    b[r4 ++= 1] = r2
    r5 = r6 + -1
    if (r6 == 1) goto .L_01e2a9fa
    if (r2 != 0) goto .L_01e2a9de
    goto .L_01e2a9fa
.L_01e2a9f4:
    b[r4 ++= 1] = r3
    r5 += -1
.L_01e2a9fa:
    if (r5 != 0) goto .L_01e2a9f4
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e2a9d2 */
#ifndef REPLACE_fn_01e2a9fe

/* sub_01e2a9fe (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2a9fe */
.globl fn_01e2a9fe
.type fn_01e2a9fe, @function
fn_01e2a9fe:
    [--sp] = {rets, r13-r4}
    sp += -16
    r9 = r1
    r11 = r0
    r8 = r1 & 2147483647
    r1 = -1
    r0 = r0 - 1
    r7 = r8 + r1 + c
    r5 = 1
    r4 = 1
    if (r0 == -1) goto .L_01e2aa1e
    r4 = 0
.L_01e2aa1e:
    r0 = r7 >> 20
    if (r0 > 2046) goto .L_01e2aa28
    r5 = 0
.L_01e2aa28:
    r0 = 2146435071
    if (r7 == r0) goto .L_01e2aa34
    r4 = r5
.L_01e2aa34:
    r7 = r3 & 2147483647
    r5 = r2 - 1
    r1 = r1 + r7 + c
    if (r4 != 0) goto .L_01e2aab4
    r4 = 1
    r6 = 1
    if (r1 < r0) goto .L_01e2aa4c
    r6 = 0
.L_01e2aa4c:
    if (r5 != -1) goto .L_01e2aa52
    r4 = 0
.L_01e2aa52:
    if (r1 == r0) goto .L_01e2aa58
    r4 = r6
.L_01e2aa58:
    if (r4 == 0) goto .L_01e2aab4
.globl L_code_01e2aa5a
L_code_01e2aa5a:
    r1 = 1
    r0 = 1
    if (r2 > r11) goto .L_01e2aa64
    r0 = 0
.L_01e2aa64:
    if (r7 > r8) goto .L_01e2aa6a
    r1 = 0
.L_01e2aa6a:
    if (r7 == r8) goto .L_01e2aa70
    r0 = r1
.L_01e2aa70:
    r1 = r2
    if (r0 != 0) goto .L_01e2aa76
    r1 = r11
.L_01e2aa76:
    [sp+8] = r1
    r10 = r3
    if (r0 != 0) goto .L_01e2aa7e
    r10 = r9
.L_01e2aa7e:
    r1 = 1048575
    r4 = r10 & r1
    [sp+12] = r4
    if (r0 != 0) goto .L_01e2aa8e
    r9 = r3
.L_01e2aa8e:
    r6 = r9 & r1
    [sp+4] = r6
    if (r0 != 0) goto .L_01e2aa98
    r11 = r2
.L_01e2aa98:
    [sp] = r11
    r0 = r10 >> 20
    r1 = 2047
    r7 = uextra(r9, p:20, l:11)
    if ((r0 & r1) == 0) goto .L_01e2ab02
    r8 = r0 & r1
    if (r7 != 0) goto .L_01e2ab16
    goto .L_01e2ab0a
.L_01e2aab4:
    r4 = 1
    r1 = 1
    if (r11 == 0) goto .L_01e2aabe
    r1 = 0
.L_01e2aabe:
    r0 = r8 >> 20
    if (r0 < 2047) goto .L_01e2aaca
    r4 = 0
.L_01e2aaca:
    r0 = 2146435072
    if (r8 == r0) goto .L_01e2aad6
    r1 = r4
.L_01e2aad6:
    if (r1 != 0) goto .L_01e2aae0
    r1 = r9 | 524288
.L_01e2aadc:
    r0 = r11
    goto .L_01e2aca8
.L_01e2aae0:
    r4 = 1
    r1 = 1
    if (r2 == 0) goto .L_01e2aae8
    r1 = 0
.L_01e2aae8:
    r5 = r7 >> 20
    if (r5 < 2047) goto .L_01e2aaf2
    r4 = 0
.L_01e2aaf2:
    if (r7 == r0) goto .L_01e2aaf8
    r1 = r4
.L_01e2aaf8:
    if (r1 != 0) goto .L_01e2ac6c
    r1 = r3 | 524288
    r0 = r2
    goto .L_01e2aca8
.L_01e2ab02:
    r0 = sp + 8
    call fn_01e2acd4
    r8 = r0
    if (r7 != 0) goto .L_01e2ab16
.L_01e2ab0a:
    r0 = sp + 0
    call fn_01e2acd4
    r6 = [sp+4]
    r11 = [sp]
    r7 = r0
.L_01e2ab16:
    r0 = [sp+8]
    r1 = [sp+12]
    r4 = r0 << 3
    [sp+8] = r4
    r0 = r0 >> 29
    r0 <= insert(r1, p:3, l:29)
    r12 = r0 | 8388608
    [sp+12] = r12
    r0 = r11 >> 29
    r0 <= insert(r6, p:3, l:29)
    r6 = r0 | 8388608
    [sp+4] = r6
    r5 = r11 << 3
    [sp] = r5
    r7 = r8 - r7
    r13 = r10 ^ r9
    if (r7 == 0) goto .L_01e2ab88
    if (r7 > 63) goto .L_01e2ab80
    r0 = r5
    r1 = r6
    r2 = r7
    call fn_01e2b662
    r9 = r0
    r11 = r1
    [sp+4] = r1
    r2 = 64 - r7
    r0 = r5
    r1 = r6
    call fn_01e2ae76
    r1 |= r0
    r0 = 1
    if (r1 != 0) goto .L_01e2ab72
    r0 = 0
.L_01e2ab72:
    r5 = r0 | r9
    [sp] = r5
    r6 = r11
    ifs (r13 > -1) goto .L_01e2ab8c
    goto .L_01e2abb2
.L_01e2ab80:
    r6 = 0
    [sp+4] = r6
    r5 = 1
    [sp] = r5
.L_01e2ab88:
    ifs (r13 <= -1) goto .L_01e2abb2
.L_01e2ab8c:
    .short 0xb944 /* exact-enc: r4 = r4 + r5 */
    r5 = r6 + r12 + c
    [sp+12] = r5
    [sp+8] = r4
    if ((r5 & 16777216) == 0) goto .L_01e2abe6
    r0 = r4 >> 1
    r0 <= insert(r5, p:31, l:1)
    r5 = r5 >> 1
    [sp+12] = r5
    r1 = r4 & 1
    r4 = r0 | r1
    [sp+8] = r4
    r8 += 1
    goto .L_01e2abe6
.L_01e2abb2:
    r4 = r4 - r5
    r5 = r12 - r6 - !c
    [sp+12] = r5
    r0 = r4 | r5
    [sp+8] = r4
    if (r0 == 0) goto .L_01e2ac8c
    r0 = r5 >> 23
    if (r0 != 0) goto .L_01e2abe6
    r0 = r4
    r1 = r5
    call fn_01e2acfc
    r6 = r0 + -8
    r0 = r4
    r1 = r5
    r2 = r6
    call fn_01e2ae76
    r4 = r0
    r5 = r1
    [sp+12] = r5
    [sp+8] = r4
    r8 = r8 - r6
.L_01e2abe6:
    r6 = r10 & 2147483648
    ifs (r8 < 2047) goto .L_01e2abfe
    r0 = 2146435072
    r1 = r6 | r0
    r0 = 0
    goto .L_01e2aca8
.L_01e2abfe:
    ifs (r8 > 0) goto .L_01e2ac34
    r7 = 1 - r8
    r0 = r4
    r1 = r5
    r2 = r7
    call fn_01e2b662
    r9 = r0
    r10 = r1
    [sp+12] = r1
    r2 = 64 - r7
    r0 = r4
    r1 = r5
    call fn_01e2ae76
    r1 |= r0
    r8 = 0
    r0 = 1
    if (r1 != 0) goto .L_01e2ac2c
    r0 = 0
.L_01e2ac2c:
    r4 = r0 | r9
    [sp+8] = r4
    r5 = r10
.L_01e2ac34:
    r0 = r4 & 7
    r1 = 0
    r2 = 1
    if (r0 > 4) goto .L_01e2ac42
    r2 = 0
.L_01e2ac42:
    r3 = r4 >> 3
    r3 <= insert(r5, p:29, l:3)
    r4 = uextra(r5, p:3, l:20)
    r4 |= r6
    r5 = r8 << 20
    r4 |= r5
    .short 0xb4c2 /* exact-enc: r2 = r2 + r3 */
    r3 = r4 + r1 + c
    r4 = r2 & 1
    if (r0 == 4) goto .L_01e2ac64
    r4 = 0
.L_01e2ac64:
    r0 = r4 + r2
    r1 = r1 + r3 + c
    goto .L_01e2aca8
.L_01e2ac6c:
    r1 = r8 ^ r0
    r1 = r1 | r11
    if (r1 != 0) goto .L_01e2ac92
    r0 = r2 ^ r11
    r1 = r3 ^ r9
    .short 0xfd11, 0x1c80 /* exact-enc: r1 = r1 ^ 2147483648 */
    r2 = r0 | r1
    if (r2 == 0) goto .L_01e2ac9e
    r1 = r9
    goto .L_01e2aca4
.L_01e2ac8c:
    r0 = 0
    r1 = 0
    goto .L_01e2aca8
.L_01e2ac92:
    r0 ^= r7
    r0 |= r2
    if (r0 != 0) goto fn_01e2acac
    r0 = r2
    r1 = r3
    goto .L_01e2aca8
.L_01e2ac9e:
    r1 = 2146959360
.L_01e2aca4:
    r0 = 0
    if (r2 != 0) goto .L_01e2aadc
.globl L_code_01e2aca8
L_code_01e2aca8:
.L_01e2aca8:
    sp += 16
    {pc, r13-r4} = [sp++]
#endif /* REPLACE_fn_01e2a9fe */
#ifndef REPLACE_fn_01e2acac

/* sub_01e2acac (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2acac */
.globl fn_01e2acac
.type fn_01e2acac, @function
fn_01e2acac:
    r0 = r11 | r8
    if (r0 == 0) goto fn_01e2acc0
    r4 = r2 | r7
    r0 = r11
    r1 = r9
    if (r4 != 0) goto L_code_01e2aa5a
    goto L_code_01e2aca8
#endif /* REPLACE_fn_01e2acac */
#ifndef REPLACE_fn_01e2acc0

/* sub_01e2acc0 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2acc0 */
.globl fn_01e2acc0
.type fn_01e2acc0, @function
fn_01e2acc0:
    r4 = r2 | r7
    r0 = r2
    r1 = r3
    if (r4 != 0) goto L_code_01e2aca8
    r0 = r2 & r11
    r1 = r3 & r9
    goto L_code_01e2aca8
#endif /* REPLACE_fn_01e2acc0 */
#ifndef REPLACE_fn_01e2acd4

/* sub_01e2acd4 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2acd4 */
.globl fn_01e2acd4
.type fn_01e2acd4, @function
fn_01e2acd4:
    [--sp] = {rets, r7-r4}
    r4 = r0
    r5 = [r4 + 4]
    r6 = [r4 + 0]
    r0 = r6
    r1 = r5
    call fn_01e2acfc
    r7 = r0
    r2 = r7 + -11
    r0 = r6
    r1 = r5
    call fn_01e2ae76
    [r4 + 4] = r1
    r1 = 12 - r7
    [r4 + 0] = r0
    r0 = r1
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e2acd4 */
#ifndef REPLACE_fn_01e2acfc

/* tk5_fatfs_clz32 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2acfc */
.globl fn_01e2acfc
.type fn_01e2acfc, @function
fn_01e2acfc:
.globl tk5_fatfs_clz32
.set tk5_fatfs_clz32, fn_01e2acfc
    if (r1 == 0) goto fn_01e2ad04
    r0 = clz(r1)
    rts
#endif /* REPLACE_fn_01e2acfc */
#ifndef REPLACE_fn_01e2ad04

/* sub_01e2ad04 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2ad04 */
.globl fn_01e2ad04
.type fn_01e2ad04, @function
fn_01e2ad04:
    r0 = clz(r0)
    r0 |= 32
    rts
#endif /* REPLACE_fn_01e2ad04 */
#ifndef REPLACE_fn_01e2ad0c

/* tk5_algo_f60_op_baa6 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2ad0c */
.globl fn_01e2ad0c
.type fn_01e2ad0c, @function
fn_01e2ad0c:
.globl tk5_algo_f60_op_baa6
.set tk5_algo_f60_op_baa6, fn_01e2ad0c
    [--sp] = {rets, r7-r4}
    r3 = r0 & 2147483647
    r2 = r3 + -1
    r4 = 2139095038
    r5 = r1 & 2147483647
    if (r2 > r4) goto .L_01e2ad5c
    r2 = r5 + -1
    .short 0x9814 /* exact-enc: r4 = r4 + 1 */
    if (r2 >= r4) goto .L_01e2ad5c
.globl L_code_01e2ad2e
L_code_01e2ad2e:
    r2 = r0
    if (r5 > r3) goto .L_01e2ad36
    r2 = r1
.L_01e2ad36:
    r6 = 8388607
    r4 = r2 & r6
    if (r5 > r3) goto .L_01e2ad46
    r1 = r0
.L_01e2ad46:
    r3 = r1 & r6
    r0 = r1 >> 23
    r5 = uextra(r2, p:23, l:8)
    if ((r0 & 255) == 0) goto .L_01e2ad76
    r0 = r0.b0 (u)
    if (r5 != 0) goto .L_01e2ad94
    goto .L_01e2ad86
.L_01e2ad5c:
    r2 = 2139095041
    if (r3 < r2) goto .L_01e2ad6c
    r2 = r0 | 4194304
    goto .L_01e2ae60
.L_01e2ad6c:
    if (r5 < r2) goto .L_01e2ae3c
    r2 = r1 | 4194304
    goto .L_01e2ae60
.L_01e2ad76:
    r0 = clz(r3)
    r6 = r0 + -8
    r3 <<= r6
    r0 = 9 - r0
    if (r5 != 0) goto .L_01e2ad94
.L_01e2ad86:
    r5 = clz(r4)
    r6 = r5 + -8
    r4 <<= r6
    r5 = 9 - r5
.L_01e2ad94:
    r5 = r0 - r5
    r2 ^= r1
    r4 = r4 << 3
    r4 |= 67108864
    r3 = r3 << 3
    if (r5 == 0) goto .L_01e2adba
    r6 = 1
    if (r5 > 31) goto .L_01e2adbc
    r6 = 32 - r5
    r7 = r4 << r6
    r6 = 1
    if (r7 != 0) goto .L_01e2adb4
    r6 = 0
.L_01e2adb4:
    r4 >>= r5
    r6 |= r4
    goto .L_01e2adbc
.L_01e2adba:
    r6 = r4
.L_01e2adbc:
    r4 = r3 | 67108864
    ifs (r2 <= -1) goto .L_01e2add8
    r2 = r6 + r4
    if ((r2 & 134217728) == 0) goto .L_01e2adea
    .short 0xb783 /* exact-enc: r3 = r3 + r6 */
    r3 = r3 & 1
    r2 = r2 >> 1
    r2 |= r3
    .short 0x9010 /* exact-enc: r0 = r0 + 1 */
    goto .L_01e2adea
.L_01e2add8:
    r2 = r4 - r6
    if (r2 == 0) goto .L_01e2ae54
    r3 = r2 >> 26
    if (r3 != 0) goto .L_01e2adea
    r3 = clz(r2)
    r3 += -5
    r0 = r0 - r3
    r2 <<= r3
.L_01e2adea:
    r1 = r1 & 2147483648
    ifs (r0 < 255) goto .L_01e2adfa
    r2 = r1 | 2139095040
    goto .L_01e2ae60
.L_01e2adfa:
    ifs (r0 > 0) goto .L_01e2ae16
    r3 = 1 - r0
    r0 = 32 - r3
    r5 = r2 << r0
    r0 = 0
    r4 = 1
    if (r5 != 0) goto .L_01e2ae12
    r4 = 0
.L_01e2ae12:
    r2 >>= r3
    r2 |= r4
.L_01e2ae16:
    r3 = r2 & 7
    r4 = 1
    if (r3 > 4) goto .L_01e2ae22
    r4 = 0
.L_01e2ae22:
    r0 = r0 << 23
    r0 |= r1
    r1 = uextra(r2, p:3, l:23)
    r0 |= r1
    .short 0xb100 /* exact-enc: r0 = r0 + r4 */
    r1 = r0 & 1
    if (r3 == 4) goto .L_01e2ae38
    r1 = 0
.L_01e2ae38:
    r2 = r1 + r0
    goto .L_01e2ae60
.L_01e2ae3c:
    if (r3 != 2139095040) goto .L_01e2ae58
    r1 ^= r0
    if (r1 != 2147483648) goto .L_01e2ae50
    r0 = 2143289344
.L_01e2ae50:
    r2 = r0
    goto .L_01e2ae60
.L_01e2ae54:
    r2 = 0
    goto .L_01e2ae60
.L_01e2ae58:
    if (r5 != 2139095040) goto fn_01e2ae64
    r2 = r1
.globl L_code_01e2ae60
L_code_01e2ae60:
.L_01e2ae60:
    r0 = r2
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e2ad0c */
#ifndef REPLACE_fn_01e2ae64

/* sub_01e2ae64 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2ae64 */
.globl fn_01e2ae64
.type fn_01e2ae64, @function
fn_01e2ae64:
    if (r3 == 0) goto fn_01e2ae6c
    r2 = r0
    if (r5 != 0) goto L_code_01e2ad2e
    goto L_code_01e2ae60
#endif /* REPLACE_fn_01e2ae64 */
#ifndef REPLACE_fn_01e2ae6c

/* sub_01e2ae6c (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2ae6c */
.globl fn_01e2ae6c
.type fn_01e2ae6c, @function
fn_01e2ae6c:
    r2 = r1
    if (r5 != 0) goto L_code_01e2ae60
    r2 = r1 & r0
    goto L_code_01e2ae60
#endif /* REPLACE_fn_01e2ae6c */
