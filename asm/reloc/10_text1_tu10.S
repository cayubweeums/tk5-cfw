/* Phase 1 relocatable text1 TU 10 */
.section .text1.tu_10, "ax", @progbits
#ifndef REPLACE_fn_01e2babe

/* sub_01e2babe (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2babe */
.globl fn_01e2babe
.type fn_01e2babe, @function
fn_01e2babe:
    [--sp] = {rets, r14-r4}
    r8 = [sp+48]
    if (r1 == 0) goto .L_01e2bae6
    if (r2 == 0) goto .L_01e2bafa
    if (r3 == 0) goto .L_01e2bb30
    r4 = clz(r1)
    r5 = clz(r3)
    r4 = r5 - r4
    if (r4 < 32) goto .L_01e2bb68
.L_01e2bad8:
    if (r8 == 0) goto .L_01e2bb88
    [r8 + 0] = r0
    [r8 + 4] = r1
    goto .L_01e2bb88
.L_01e2bae6:
    if (r3 == 0) goto .L_01e2bb50
    if (r8 == 0) goto .L_01e2bb88
    r1 = 0
    [r8 + 4] = r1
    [r8 + 0] = r0
    r0 = 0
    {pc, r14-r4} = [sp++]
.L_01e2bafa:
    if (r3 == 0) goto .L_01e2bb76
    if (r0 == 0) goto .L_01e2bba6
    r4 = r3 + -1
    if ((r4 & r3) == 0) goto .L_01e2bc08
    r4 = clz(r1)
    r5 = clz(r3)
    r4 = r5 - r4
    if (r4 >= 31) goto .L_01e2bad8
    r12 = r4 + 1
    r9 = r0 >> r12
    r4 = 31 - r4
    r7 = r1 << r4
    r11 = r1 >> r12
    r1 = r7 | r9
    r0 <<= r4
    r13 = 0
    goto .L_01e2bc46
.L_01e2bb30:
    r4 = r2 + -1
    if ((r4 & r2) == 0) goto .L_01e2bbbe
    r4 = clz(r1)
    r5 = clz(r2)
    r5 += 33
    r12 = r5 - r4
    r11 = 0
    if (r12 != 32) goto .L_01e2bbea
    r13 = 0
    r12 = 32
    goto .L_01e2bc46
.L_01e2bb50:
    if (r8 == 0) goto .L_01e2bb60
    [r8 + 4] = 0
    r1 = r0 % r2 (u)
    [r8 + 0] = r1
.L_01e2bb60:
    r0 = r0 / r2 (u)
    r1 = 0
    {pc, r14-r4} = [sp++]
.L_01e2bb68:
    r12 = r4 + 1
    r13 = 0
    if (r12 != 32) goto .L_01e2bb8e
    r11 = 0
    r12 = 32
    goto .L_01e2bc46
.L_01e2bb76:
    if (r8 == 0) goto .L_01e2bb88
    r0 = 0
    [r8 + 4] = r0
    [r8 + 0] = r0
    r1 = 0
.globl L_code_01e2bb86
L_code_01e2bb86:
    {pc, r14-r4} = [sp++]
.L_01e2bb88:
    r0 = 0
    r1 = 0
    {pc, r14-r4} = [sp++]
.L_01e2bb8e:
    r9 = r0 >> r12
    r4 = 31 - r4
    r10 = r1 << r4
    r11 = r1 >> r12
    r1 = r10 | r9
    r0 <<= r4
    goto .L_01e2bc46
.L_01e2bba6:
    if (r8 == 0) goto .L_01e2bbb6
    [r8 + 0] = 0
    r0 = r1 % r3 (u)
    [r8 + 4] = r0
.L_01e2bbb6:
    r0 = r1 / r3 (u)
    r1 = 0
    {pc, r14-r4} = [sp++]
.L_01e2bbbe:
    if (r8 == 0) goto .L_01e2bbce
    [r8 + 4] = 0
    r3 = r4 & r0
    [r8 + 0] = r3
.L_01e2bbce:
    if (r2 == 1) goto .L_01e2bcb4
    r2 = r4 & ~r2
    r2 = clz(r2)
    r3 = r1 << r2
    r2 = 32 - r2
    r0 >>= r2
    r0 |= r3
    r1 >>= r2
    {pc, r14-r4} = [sp++]
.L_01e2bbea:
    if (r12 > 31) goto .L_01e2bc2c
    r9 = r0 >> r12
    r7 = 32 - r12
    r4 = r1 << r7
    r11 = r1 >> r12
    r1 = r4 | r9
    r0 <<= r7
    r13 = 0
    goto .L_01e2bc46
.L_01e2bc08:
    if (r8 == 0) goto .L_01e2bc18
    [r8 + 0] = r0
    r0 = r4 & r1
    [r8 + 4] = r0
.L_01e2bc18:
    r0 = r4 & ~r3
    r0 = clz(r0)
    r0 = 32 - r0
    r0 = r1 >> r0
    r1 = 0
    {pc, r14-r4} = [sp++]
.L_01e2bc2c:
    r4 = r12 + -32
    r9 = r0 >> r4
    r7 = 64 - r12
    r10 = r1 << r7
    r13 = r0 << r7
    r0 = r10 | r9
    r1 >>= r4
.L_01e2bc46:
    r4 = -1
    r9 = r2 - 1
    r10 = r3 + r4 + c
    r14 = 0
    goto .L_01e2bc90
.L_01e2bc54:
    r6 = r0 >> 31
    r6 <= insert(r1, p:1, l:31)
    r5 = r1 >> 31
    r5 <= insert(r11, p:1, l:31)
    r1 = r9 - r6
    r1 = r10 - r5 - !c
    r7 = r1 >>> 31
    r1 = r7 & r2
    r4 = r7 & r3
    r1 = r6 - r1
    r11 = r5 - r4 - !c
    r4 = r13 << 1
    r5 = r13 >> 31
    r13 = r14 | r4
    r14 = r7 & 1
    r5 <= insert(r0, p:1, l:31)
    r12 += -1
    r0 = r5
.L_01e2bc90:
    if (r12 != 0) goto .L_01e2bc54
    r2 = r13 >> 31
    r2 <= insert(r0, p:1, l:31)
    r0 = r13 << 1
    if (r8 == 0) goto .L_01e2bcac
    [r8 + 4] = r11
    [r8 + 0] = r1
.L_01e2bcac:
    r0 &= 4294967294
    r0 = r0 | r14
    r1 = r2
.L_01e2bcb4:
    {pc, r14-r4} = [sp++]
#endif /* REPLACE_fn_01e2babe */
