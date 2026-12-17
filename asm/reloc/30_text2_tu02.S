/* Phase 1 relocatable text2 TU 02 */
.section .text2.tu_02, "ax", @progbits
#ifndef REPLACE_fn_01e42baa

/* sub_01e42baa (jieli_sdk_crypto, jieli_sdk) @ 0x01e42baa */
.globl fn_01e42baa
.type fn_01e42baa, @function
fn_01e42baa:
    [--sp] = {rets, r6-r4}
    r0 += 92
    r2 = b[r0 + 0] (u)
    r3 = b[r1 + 8] (u)
    r2 = r2 >> 1
    r3 <= insert(r2, p:1, l:1)
    b[r1 + 8] = r3
    r2 = b[r0 + 0] (u)
    r3 = r3 >> 1
    r2 <= insert(r3, p:1, l:31)
    b[r1 + 8] = r2
    r3 = b[r0 + 0] (u)
    r3 = r3 >> 2
    r2 <= insert(r3, p:2, l:1)
    b[r1 + 8] = r2
    r3 = b[r0 + 0] (u)
    r2 = r2 & 135
    r3 = r3 & 120
    r2 |= r3
    b[r1 + 8] = r2
    r2 = b[r0 + 1] (u)
    b[r1 + 9] = r2
    r2 = b[r0 + 2] (u)
    b[r1 + 10] = r2
    r2 = h[r0 + 4] (u)
    h[r1 + 12] = r2
    r2 = [r0 + 20]
    [r1 + 16] = r2
    r0 = [r0 + 116]
    r4 = g_ram_4ce0
    r5 = 0
    r2 = r4
    r3 = 0
.L_01e42bfa:
    r6 = [r2 ++= 4]
    if (r6 == r0) goto fn_01e42c0c
    r3 += 1
    r5 += 1
    ifs (r3 < 8) goto .L_01e42bfa
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e42baa */
#ifndef REPLACE_fn_01e42c0c

/* sub_01e42c0c (jieli_sdk_crypto, jieli_sdk) @ 0x01e42c0c */
.globl fn_01e42c0c
.type fn_01e42c0c, @function
fn_01e42c0c:
    r0 = r4 + 64
    r2 = 20
    call rom_memcpy
    b[r4 + 65] = r5
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e42c0c */
#ifndef REPLACE_fn_01e42c1c

/* sub_01e42c1c (jieli_sdk_crypto, jieli_sdk) @ 0x01e42c1c */
.globl fn_01e42c1c
.type fn_01e42c1c, @function
fn_01e42c1c:
    r0 = 1835008
    r1 = [r0 + 4]
    r1 &= 4294967294
    [r0 + 4] = r1
    [r0 + 0] |= 132
.L_01e42c2a:
    r1 = [r0 + 0]
    if ((r1 & 256) != 0) goto .L_01e42c2a
    rts
#endif /* REPLACE_fn_01e42c1c */
#ifndef REPLACE_fn_01e42c32

/* sub_01e42c32 (jieli_sdk_crypto, jieli_sdk) @ 0x01e42c32 */
.globl fn_01e42c32
.type fn_01e42c32, @function
fn_01e42c32:
    [--sp] = {rets, r4}
    r4 = r0
    call fn_02005860
    r0 = 1835012
    r0 = [r0 + 0]
    r1 = b[r4 + 564] (u)
    r0 = uextra(r0, p:12, l:4)
    if (r0 != r1) goto .L_01e42c50
    call fn_01e42c1c
.L_01e42c50:
    {rets, r4} = [sp++]
    goto fn_02005864
#endif /* REPLACE_fn_01e42c32 */
#ifndef REPLACE_fn_01e42c56

/* sub_01e42c56 (jieli_sdk_crypto, jieli_sdk) @ 0x01e42c56 */
.globl fn_01e42c56
.type fn_01e42c56, @function
fn_01e42c56:
    [--sp] = {rets, r4}
    r4 = r0
    call fn_02005860
    r0 = b[r4 + 564] (u)
    r1 = h[r4 + 566] (u)
    r0 = r0 << 12
    r1 = r1 << 1
    r0 |= r1
    r1 = 1835012
    [r1 + 0] = r0
    [r1 + 0] |= 1
    {rets, r4} = [sp++]
    goto fn_02005864
#endif /* REPLACE_fn_01e42c56 */
#ifndef REPLACE_fn_01e42c7e

/* sub_01e42c7e (jieli_sdk_crypto, jieli_sdk) @ 0x01e42c7e */
.globl fn_01e42c7e
.type fn_01e42c7e, @function
fn_01e42c7e:
    r0 = g_ram_0b6c
    r1 = g_ram_520c
    [r1 + 8] = r0
    rts
#endif /* REPLACE_fn_01e42c7e */
    .byte 0x00, 0x00
#ifndef REPLACE_fn_01e42c90

/* sub_01e42c90 (jieli_sdk_crypto, jieli_sdk) @ 0x01e42c90 */
.globl fn_01e42c90
.type fn_01e42c90, @function
fn_01e42c90:
    r0 = 0
    rts
#endif /* REPLACE_fn_01e42c90 */
