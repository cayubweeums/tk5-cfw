/* Phase 1 relocatable text1 TU 04 */
.section .text1.tu_04, "ax", @progbits
#ifndef REPLACE_fn_01e2ae76

/* tk5_fatfs_pair_ieee76 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2ae76 */
.globl fn_01e2ae76
.type fn_01e2ae76, @function
fn_01e2ae76:
.globl tk5_fatfs_pair_ieee76
.set tk5_fatfs_pair_ieee76, fn_01e2ae76
    if ((r2 & 32) != 0) goto .L_01e2ae8c
    if (r2 == 0) goto .L_01e2ae9a
    r1 <<= r2
    r3 = 32 - r2
    r3 = r0 >> r3
    r1 |= r3
    r0 <<= r2
    goto .L_01e2ae96
.L_01e2ae8c:
    r1 = r2 + -32
    r1 = r0 << r1
    r0 = 0
.L_01e2ae96:
    r2 = 0
    r1 |= r2
.L_01e2ae9a:
    rts
#endif /* REPLACE_fn_01e2ae76 */
#ifndef REPLACE_fn_01e2ae9c

/* sub_01e2ae9c (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2ae9c */
.globl fn_01e2ae9c
.type fn_01e2ae9c, @function
fn_01e2ae9c:
    [--sp] = {rets, r9-r4}
    r5 = r1 & 2147483647
    r8 = 1
    r9 = 2146435072
    r4 = 1
    if (r5 > r9) goto .L_01e2aeb2
    r4 = 0
.L_01e2aeb2:
    r6 = 1
    if (r0 != 0) goto .L_01e2aeb8
    r6 = 0
.L_01e2aeb8:
    if (r5 == r9) goto .L_01e2aebe
    r6 = r4
.L_01e2aebe:
    if (r6 != 0) goto .L_01e2af20
    r7 = r3 & 2147483647
    r4 = 1
    r6 = 1
    if (r7 > r9) goto .L_01e2aece
    r6 = 0
.L_01e2aece:
    if (r2 != 0) goto .L_01e2aed2
    r4 = 0
.L_01e2aed2:
    if (r7 == r9) goto .L_01e2aed8
    r4 = r6
.L_01e2aed8:
    if (r4 != 0) goto .L_01e2af20
    r4 = r2 | r0
    r5 |= r7
    r4 |= r5
    if (r4 == 0) goto .L_01e2af1e
    r5 = 1
    r4 = r3 & r1
    ifs (r4 < 0) goto .L_01e2aefc
    r4 = 1
    if (r0 < r2) goto .L_01e2aef6
    r4 = 0
.L_01e2aef6:
    ifs (r1 >= r3) goto .L_01e2af08
    goto .L_01e2af0a
.L_01e2aefc:
    r4 = 1
    if (r0 > r2) goto .L_01e2af04
    r4 = 0
.L_01e2af04:
    ifs (r1 > r3) goto .L_01e2af0a
.L_01e2af08:
    r5 = 0
.L_01e2af0a:
    if (r1 == r3) goto .L_01e2af10
    r4 = r5
.L_01e2af10:
    r8 = -1
    if (r4 != 0) goto .L_01e2af20
    r0 ^= r2
    r1 ^= r3
    r0 |= r1
    r8 = 1
    if (r0 != 0) goto .L_01e2af20
.L_01e2af1e:
    r8 = 0
.L_01e2af20:
    r0 = r8
    {pc, r9-r4} = [sp++]
#endif /* REPLACE_fn_01e2ae9c */
#ifndef REPLACE_fn_01e2af24

/* sub_01e2af24 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2af24 */
.globl fn_01e2af24
.type fn_01e2af24, @function
fn_01e2af24:
    [--sp] = {rets, r9-r4}
    r8 = r0
    r5 = r1 & 2147483647
    r7 = 1
    r9 = 2146435072
    r0 = 1
    if (r5 > r9) goto .L_01e2af3c
    r0 = 0
.L_01e2af3c:
    if (r8 != 0) goto .L_01e2af42
    r7 = 0
.L_01e2af42:
    if (r5 == r9) goto .L_01e2af48
    r7 = r0
.L_01e2af48:
    r0 = -1
    if (r7 != 0) goto .L_01e2afac
    r7 = r3 & 2147483647
    r4 = 1
    r6 = 1
    if (r7 > r9) goto .L_01e2af5a
    r6 = 0
.L_01e2af5a:
    if (r2 != 0) goto .L_01e2af5e
    r4 = 0
.L_01e2af5e:
    if (r7 == r9) goto .L_01e2af64
    r4 = r6
.L_01e2af64:
    if (r4 != 0) goto .L_01e2afac
    r4 = r2 | r8
    r5 |= r7
    r4 |= r5
    if (r4 == 0) goto .L_01e2afaa
    r5 = 1
    r4 = r3 & r1
    ifs (r4 < 0) goto .L_01e2af88
    r4 = 1
    if (r8 < r2) goto .L_01e2af82
    r4 = 0
.L_01e2af82:
    ifs (r1 >= r3) goto .L_01e2af94
    goto .L_01e2af96
.L_01e2af88:
    r4 = 1
    if (r8 > r2) goto .L_01e2af90
    r4 = 0
.L_01e2af90:
    ifs (r1 > r3) goto .L_01e2af96
.L_01e2af94:
    r5 = 0
.L_01e2af96:
    if (r1 == r3) goto .L_01e2af9c
    r4 = r5
.L_01e2af9c:
    if (r4 != 0) goto .L_01e2afac
    r0 = r8 ^ r2
    r1 ^= r3
    r1 |= r0
    r0 = 1
    if (r1 != 0) goto .L_01e2afac
.L_01e2afaa:
    r0 = 0
.L_01e2afac:
    {pc, r9-r4} = [sp++]
#endif /* REPLACE_fn_01e2af24 */
#ifndef REPLACE_fn_01e2afae

/* sub_01e2afae (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2afae */
.globl fn_01e2afae
.type fn_01e2afae, @function
fn_01e2afae:
    [--sp] = {rets, r7-r4}
    r6 = r3 & 2147483647
    r3 = 1
    r4 = 2146435072
    r7 = 1
    if (r6 > r4) goto .L_01e2afc4
    r7 = 0
.L_01e2afc4:
    r5 = 1
    if (r2 != 0) goto .L_01e2afca
    r5 = 0
.L_01e2afca:
    if (r6 == r4) goto .L_01e2afd0
    r5 = r7
.L_01e2afd0:
    r1 &= 2147483647
    r2 = 1
    if (r1 > r4) goto .L_01e2afda
    r2 = 0
.L_01e2afda:
    if (r0 != 0) goto .L_01e2afde
    r3 = 0
.L_01e2afde:
    if (r1 == r4) goto .L_01e2afe4
    r3 = r2
.L_01e2afe4:
    r0 = r3 | r5
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e2afae */
#ifndef REPLACE_fn_01e2afea

/* sub_01e2afea (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2afea */
.globl fn_01e2afea
.type fn_01e2afea, @function
fn_01e2afea:
    goto fn_01e2ae9c
#endif /* REPLACE_fn_01e2afea */
#ifndef REPLACE_fn_01e2afec

/* sub_01e2afec (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2afec */
.globl fn_01e2afec
.type fn_01e2afec, @function
fn_01e2afec:
    goto fn_01e2ae9c
#endif /* REPLACE_fn_01e2afec */
#ifndef REPLACE_fn_01e2afee

/* sub_01e2afee (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2afee */
.globl fn_01e2afee
.type fn_01e2afee, @function
fn_01e2afee:
    goto fn_01e2ae9c
#endif /* REPLACE_fn_01e2afee */
#ifndef REPLACE_fn_01e2aff0

/* sub_01e2aff0 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2aff0 */
.globl fn_01e2aff0
.type fn_01e2aff0, @function
fn_01e2aff0:
    goto fn_01e2af24
#endif /* REPLACE_fn_01e2aff0 */
#ifndef REPLACE_fn_01e2aff2

/* sub_01e2aff2 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2aff2 */
.globl fn_01e2aff2
.type fn_01e2aff2, @function
fn_01e2aff2:
    [--sp] = {rets, r4}
    r2 = r0
    r3 = r2 & 2147483647
    r0 = 1
    if (r3 > 2139095040) goto .L_01e2b030
    r4 = r1 & 2147483647
    if (r4 > 2139095040) goto .L_01e2b030
    r0 = r4 | r3
    if (r0 == 0) goto .L_01e2b02e
    r0 = r1 & r2
    ifs (r0 < 0) goto .L_01e2b022
    r0 = -1
    ifs (r2 >= r1) goto .L_01e2b028
    {pc, r4} = [sp++]
.L_01e2b022:
    r0 = -1
    ifs (r2 > r1) goto .L_01e2b030
.L_01e2b028:
    r0 = 1
    if (r2 != r1) goto .L_01e2b030
.L_01e2b02e:
    r0 = 0
.L_01e2b030:
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e2aff2 */
#ifndef REPLACE_fn_01e2b032

/* tk5_fatfs_ieee_cmp (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2b032 */
.globl fn_01e2b032
.type fn_01e2b032, @function
fn_01e2b032:
.globl tk5_fatfs_ieee_cmp
.set tk5_fatfs_ieee_cmp, fn_01e2b032
    [--sp] = {rets, r4}
    r2 = r0
    r3 = r2 & 2147483647
    r0 = -1
    if (r3 > 2139095040) goto .L_01e2b06a
    r4 = r1 & 2147483647
    if (r4 > 2139095040) goto .L_01e2b06a
    r3 |= r4
    if (r3 == 0) goto .L_01e2b068
    r3 = r1 & r2
    ifs (r3 < 0) goto .L_01e2b05e
    ifs (r2 >= r1) goto .L_01e2b062
    {pc, r4} = [sp++]
.L_01e2b05e:
    ifs (r2 > r1) goto .L_01e2b06a
.L_01e2b062:
    r0 = 1
    if (r2 != r1) goto .L_01e2b06a
.L_01e2b068:
    r0 = 0
.L_01e2b06a:
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e2b032 */
#ifndef REPLACE_fn_01e2b06c

/* sub_01e2b06c (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2b06c */
.globl fn_01e2b06c
.type fn_01e2b06c, @function
fn_01e2b06c:
    r3 = r1 & 2147483647
    r1 = 1
    r2 = 1
    if (r3 > 2139095040) goto .L_01e2b07c
    r2 = 0
.L_01e2b07c:
    r0 &= 2147483647
    if (r0 > 2139095040) goto .L_01e2b086
    r1 = 0
.L_01e2b086:
    r0 = r1 | r2
    rts
#endif /* REPLACE_fn_01e2b06c */
#ifndef REPLACE_fn_01e2b08c

/* sub_01e2b08c (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2b08c */
.globl fn_01e2b08c
.type fn_01e2b08c, @function
fn_01e2b08c:
    goto fn_01e2aff2
#endif /* REPLACE_fn_01e2b08c */
#ifndef REPLACE_fn_01e2b08e

/* tk5_algo_float_cmp_lo (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2b08e */
.globl fn_01e2b08e
.type fn_01e2b08e, @function
fn_01e2b08e:
.globl tk5_algo_float_cmp_lo
.set tk5_algo_float_cmp_lo, fn_01e2b08e
    goto fn_01e2aff2
#endif /* REPLACE_fn_01e2b08e */
#ifndef REPLACE_fn_01e2b090

/* sub_01e2b090 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2b090 */
.globl fn_01e2b090
.type fn_01e2b090, @function
fn_01e2b090:
    goto fn_01e2aff2
#endif /* REPLACE_fn_01e2b090 */
#ifndef REPLACE_fn_01e2b092

/* tk5_algo_float_cmp_hi (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2b092 */
.globl fn_01e2b092
.type fn_01e2b092, @function
fn_01e2b092:
.globl tk5_algo_float_cmp_hi
.set tk5_algo_float_cmp_hi, fn_01e2b092
    goto fn_01e2b032
#endif /* REPLACE_fn_01e2b092 */
