/* Phase 1 relocatable text2 TU 03 */
.section .text2.tu_03, "ax", @progbits
#ifndef REPLACE_fn_01e42c94

/* sub_01e42c94 (jieli_sdk_crypto, jieli_sdk) @ 0x01e42c94 */
.globl fn_01e42c94
.type fn_01e42c94, @function
fn_01e42c94:
    [--sp] = {rets, r6-r4}
    r5 = g_ram_4ce0
    r6 = b[r5 + 65] (u)
    r0 = [r5+r6<<2]
    call fn_01e42c32
    r4 = g_ram_eb60
    r1 = 0
    r2 = 900
    r0 = r4
    call rom_memset
    r0 = r4 + 32
    r1 = r5 + 64
    r2 = 20
    call rom_memcpy
    r1 = [r5+r6<<2]
    r5 = r4 + 56
    r2 = 584
    r0 = r5
    call rom_memcpy
    [r4+r6<<2] = r5
    r0 = 1899588
    [r0 + 0] = r4
    r0 = 1835200
    [r0 + 0] = r4
    r1 = r4 >> 16
    [r0 + 4] = r1
    r0 = r5
    call fn_01e42c56
    r0 = 1982724
    r1 = 65535
    [r0 + 0] = r1
    r0 = 1
    {rets, r6-r4} = [sp++]
    goto _ota_reboot_trampoline
#endif /* REPLACE_fn_01e42c94 */
    .byte 0x00, 0x00
/* embedded_rodata: rodata_update_strings_tbl (0x01e42d10..0x01e42e7e) */
.globl emb_01e42d10
emb_01e42d10:
    .long fn_01e440e8
    .long fn_01e4401c
    .long fn_01e43fc0
    .long fn_01e43faa
    .long fn_01e44094
    .long fn_01e44054
    .long fn_01e44122
.globl emb_01e42d2c
emb_01e42d2c:
    .long fn_01e442a0
    .long fn_01e441be
    .long fn_01e4414c
    .long fn_01e44126
    .long fn_01e44202
    .long fn_01e441e8
    .long fn_01e44290
    .byte 0x05, 0x5a
.globl emb_01e42d4a
emb_01e42d4a:
    .byte 0x65, 0x64, 0x72, 0x5f, 0x6f, 0x74, 0x61, 0x32, 0x2e, 0x62, 0x69, 0x6e, 0x00, 0x00, 0x00, 0x00
    .byte 0x01, 0x5a, 0x73, 0x64, 0x5f, 0x75, 0x70, 0x64, 0x61, 0x74, 0x65, 0x32, 0x2e, 0x62, 0x69, 0x6e
    .byte 0x00, 0x00, 0x02, 0x5a, 0x73, 0x64, 0x5f, 0x75, 0x70, 0x64, 0x61, 0x74, 0x65, 0x32, 0x2e, 0x62
    .byte 0x69, 0x6e, 0x00, 0x00, 0x06, 0x5a, 0x62, 0x6c, 0x65, 0x5f, 0x61, 0x70, 0x70, 0x5f, 0x6f, 0x74
    .byte 0x61, 0x2e, 0x62, 0x69, 0x6e, 0x00, 0x07, 0x5a, 0x73, 0x70, 0x70, 0x5f, 0x61, 0x70, 0x70, 0x5f
    .byte 0x6f, 0x74, 0x61, 0x2e, 0x62, 0x69, 0x6e, 0x00, 0x00, 0x5a, 0x75, 0x73, 0x62, 0x5f, 0x75, 0x70
    .byte 0x64, 0x61, 0x74, 0x65, 0x32, 0x2e, 0x62, 0x69, 0x6e, 0x00, 0x09, 0x5a, 0x62, 0x6c, 0x65, 0x5f
    .byte 0x6f, 0x74, 0x61, 0x2e, 0x62, 0x69, 0x6e, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x5a, 0x75, 0x61
    .byte 0x72, 0x74, 0x5f, 0x75, 0x73, 0x65, 0x72, 0x2e, 0x62, 0x69, 0x6e, 0x00, 0x00, 0x00, 0x0d, 0x5a
    .byte 0x6e, 0x6f, 0x72, 0x5f, 0x6f, 0x74, 0x61, 0x2e, 0x62, 0x69, 0x6e, 0x00, 0x00, 0x00, 0x00, 0x00
    .byte 0x0c, 0x5a, 0x75, 0x73, 0x62, 0x5f, 0x68, 0x69, 0x64, 0x5f, 0x6f, 0x74, 0x61, 0x2e, 0x62, 0x69
    .byte 0x6e, 0x00
.globl emb_01e42dfc
emb_01e42dfc:
    .byte 0x56, 0x4d, 0x00
.globl emb_01e42dff
emb_01e42dff:
    .byte 0x61, 0x70, 0x70, 0x5f, 0x64, 0x69, 0x72, 0x5f, 0x68, 0x65, 0x61, 0x64, 0x00
.globl emb_01e42e0c
emb_01e42e0c:
    .byte 0x6f, 0x74, 0x61, 0x2e, 0x62, 0x69, 0x6e, 0x00
.globl emb_01e42e14
emb_01e42e14:
    .long emb_01e42e5c
    .byte 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    .long fn_01e44320
    .byte 0x0c, 0x00, 0x00, 0x00
    .long emb_01e42e69
    .byte 0xff, 0xff, 0xff, 0xff, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    .byte 0x00, 0x00, 0x00, 0x00
    .long emb_01e42e73
    .byte 0xff, 0xff, 0xff, 0xff, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    .byte 0x00, 0x00, 0x00, 0x00
.globl emb_01e42e5c
emb_01e42e5c:
    .byte 0x63, 0x66, 0x67, 0x5f, 0x74, 0x6f, 0x6f, 0x6c, 0x2e, 0x62, 0x69, 0x6e, 0x00
.globl emb_01e42e69
emb_01e42e69:
    .byte 0x66, 0x6c, 0x61, 0x73, 0x68, 0x2e, 0x62, 0x69, 0x6e, 0x00
.globl emb_01e42e73
emb_01e42e73:
    .byte 0x66, 0x6c, 0x61, 0x73, 0x68, 0x32, 0x2e, 0x62, 0x69, 0x6e, 0x00
#ifndef REPLACE_fn_01e42e7e

/* sub_01e42e7e (jieli_sdk_ota, jieli_sdk) @ 0x01e42e7e */
.globl fn_01e42e7e
.type fn_01e42e7e, @function
fn_01e42e7e:
    [--sp] = {rets, r4}
    r1 = g_ram_3ab0
    r1 = [r1 + 160]
    r4 = r0
    if (r1 == 0) goto .L_01e42e9e
    r1 = [r1 + 16]
    if (r1 == 0) goto .L_01e42e94
    call r1
.L_01e42e94:
    r0 = g_ram_38b0
    b[r0 + 38] = r4
.L_01e42e9e:
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e42e7e */
#ifndef REPLACE_fn_01e42ea0

/* tk5_algo_xor_chunk_xfer (jieli_sdk_ota, jieli_sdk) @ 0x01e42ea0 */
.globl fn_01e42ea0
.type fn_01e42ea0, @function
fn_01e42ea0:
.globl tk5_algo_xor_chunk_xfer
.set tk5_algo_xor_chunk_xfer, fn_01e42ea0
    [--sp] = {rets, r9-r4}
    r4 = r3
    r5 = r1
    r8 = r0
    if (r2 == 0) goto .L_01e42ed4
    r9 = [sp+28]
.L_01e42eae:
    r6 = r2.l (u)
    r7 = r9
    if (r6 > r7) goto .L_01e42eb8
    r7 = r6
.L_01e42eb8:
    r0 = r4 >> 2
    r0 = r0 ^ r8
    r0 = r0.l (u)
    r3 = 0
    r1 = r5
    r2 = r7
    call fn_01e01e18
    r4 += r7
    r2 = r6 - r7
    r0 = r2.l (u)
    r5 += r7
    if (r0 != 0) goto .L_01e42eae
.L_01e42ed4:
    {pc, r9-r4} = [sp++]
#endif /* REPLACE_fn_01e42ea0 */
#ifndef REPLACE_fn_01e42ed6

/* sub_01e42ed6 (jieli_sdk_ota, jieli_sdk) @ 0x01e42ed6 */
.globl fn_01e42ed6
.type fn_01e42ed6, @function
fn_01e42ed6:
    [--sp] = {rets, r12-r4}
    sp += -32
    r11 = r3
    r5 = r1
    r12 = r0
    r7 = 0
    if ((r2 & 31) == 0) goto .L_01e42f30
    r9 = r2 & 31
    r1 = r2 - r9
    r10 = sp + 0
    r0 = r10
    r2 = r9
    call fn_01e01e14
    r8 = r10 + r9
    r0 = 0 - r9
    r7 = 32 - r9
    if (r7 < 32) goto .L_01e42f0c
    r7 = r0
.L_01e42f0c:
    r0 = r8
    r1 = r5
    r2 = r7
    call rom_memcpy
    r3 = r11 - r9
    r2 = r7 + r9
    r0 = r12
    r1 = r10
    call fn_01e01e18
    r0 = r5
    r1 = r8
    r2 = r7
    call rom_memcpy
.L_01e42f30:
    r4 = 32 - r7
    if (r4 == 0) goto .L_01e42f52
.L_01e42f36:
    r1 = r5 + r7
    r6 = r4
    if (r4 < 32) goto .L_01e42f40
    r6 = 32
.L_01e42f40:
    r3 = r7 + r11
    r0 = r12
    r2 = r6
    call fn_01e01e18
    r4 = r4 - r6
    r7 += r6
    if (r4 != 0) goto .L_01e42f36
.L_01e42f52:
    sp += 32
    {pc, r12-r4} = [sp++]
#endif /* REPLACE_fn_01e42ed6 */
#ifndef REPLACE_fn_01e42f56

/* sub_01e42f56 (jieli_sdk_ota, jieli_sdk) @ 0x01e42f56 */
.globl fn_01e42f56
.type fn_01e42f56, @function
fn_01e42f56:
    [--sp] = rets
    r2 = g_ram_3ab0
    r2 = [r2 + 160]
    if (r2 == 0) goto .L_01e42f6a
    r2 = [r2 + 20]
    if (r2 == 0) goto .L_01e42f6a
    call r2
.L_01e42f6a:
    pc = [sp++]
#endif /* REPLACE_fn_01e42f56 */
#ifndef REPLACE_fn_01e42f6c

/* sub_01e42f6c (jieli_sdk_ota, jieli_sdk) @ 0x01e42f6c */
.globl fn_01e42f6c
.type fn_01e42f6c, @function
fn_01e42f6c:
    [--sp] = {rets, r4}
    r4 = g_ram_53d0
    r0 = [r4 + 0]
    if (r0 == 0) goto .L_01e42f88
    r1 = [r0 + 0]
    if (r1 == 0) goto .L_01e42f84
    r0 = r1
    call fn_01e32b90
    r0 = [r4 + 0]
.L_01e42f84:
    call fn_01e32b90
.L_01e42f88:
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e42f6c */
#ifndef REPLACE_fn_01e42f8a

/* sub_01e42f8a (jieli_sdk_ota, jieli_sdk) @ 0x01e42f8a */
.globl fn_01e42f8a
.type fn_01e42f8a, @function
fn_01e42f8a:
    [--sp] = {rets, r15-r4}
    sp += -500
    r14 = g_ram_3ab0
    r1 = [r14 + 156]
    r15 = r0
    r0 = 1
    b[r1 + 100] = r0
    r0 = 0
    [sp+32] = r0
    [sp+28] = r0
    r3 = [r15 + 96]
    r12 = r15 + 80
    if (r3 == 0) goto .L_01e42fb8
    r1 = 1
    r2 = 0
    r0 = r12
    call r3
.L_01e42fb8:
    r0 = [r15 + 88]
    if (r0 == 0) goto .L_01e42fd4
    [r14 + 160] = r0
    r2 = [r0 + 0]
    if (r2 == 0) goto .L_01e42fd4
    r0 = fn_01e442b2
    r1 = fn_01e442c0
    call r2
.L_01e42fd4:
    r8 = [r15 + 80]
    r0 = 23047
    if (r8 != r0) goto .L_01e42fe8
    r8 = 23046
    [r15 + 80] = r8
.L_01e42fe8:
    r13 = g_ram_38b0
    r0 = 0
    b[r13 + 38] = r0
    r0 = 580
    call fn_01e32b3a
    r5 = r0
    r0 = g_ram_53d0
    [r0 + 0] = r5
    if (r5 == 0) goto .L_01e4309e
    r1 = 0
    r2 = 580
    r4 = 0
    r0 = r5
    call rom_memset
    r0 = r5 + 504
    r1 = emb_01e42e14
    r2 = 72
    call rom_memcpy
    r0 = 1024
    h[r5 + 4] = r0
    call fn_01e32b3a
    [r5 + 0] = r0
    if (r0 == 0) goto .L_01e4309e
    r0 = 1
    r2 = 23049
    r1 = 1
    if (r8 == r2) goto .L_01e43042
    r1 = 0
.L_01e43042:
    r2 += -4
    if (r8 == r2) goto .L_01e4304a
    r0 = 0
.L_01e4304a:
    r0 |= r1
    b[r5 + 577] = r0
    [r14 + 164] = r4
    r0 = sp + 116
    r10 = r0 | 2
    r6 = ro_01e39168
    r11 = 32
    r9 = 65535
.L_01e43068:
    r7 = [r6 ++= 4]
    r5 = sp + 116
    r2 = 32
    r0 = r5
    r1 = r7
    call fn_01e01e14
    r2 = 32
    r3 = 0
    [sp] = r11
    r0 = r9
    r1 = r5
    call fn_01e42ea0
    r1 = 30
    r0 = r10
    call fn_01e01e62
    r1 = h[sp+116] (u)
    if (r1 == r0) goto .L_01e430d6
    r4 += 1
    if (r4 <= 2) goto .L_01e43068
    goto .L_01e430da
.L_01e4309e:
    r0 = 146
.L_01e430a0:
    call fn_01e42e7e
.L_01e430a2:
    r5 = -1
.L_01e430a4:
    call fn_01e42f6c
    if (r5 != 1) goto .L_01e430c6
    r4 = g_ram_fb60
    r0 = 23042
    h[r4 + 12] = r0
    r0 = r4 + 10
    r1 = 78
    call fn_01e01e62
    h[r4 + 8] = r0
    r0 = 1
    [sp+28] = r0
    goto .L_01e435ae
.L_01e430c6:
    r0 = b[r13 + 38] (u)
    [sp+28] = r5
    b[sp+32] = r0
    if (r5 != 0) goto .L_01e4359a
    goto .L_01e435a0
.L_01e430d6:
    [r14 + 164] = r7
.L_01e430da:
    r0 = [r14 + 160]
    r5 = -1
    if (r0 == 0) goto .L_01e430a4
    r0 = [r0 + 4]
    call r0
    if (r0 == 0) goto .L_01e430a4
    r0 = [r14 + 160]
    r7 = g_ram_53d0
    r1 = [r7 + 0]
    r3 = [r0 + 8]
    r10 = [r1 + 0]
    r0 = 0
    r2 = 512
    r1 = r10
    call r3
    if (r0 == r9) goto .L_01e43582
    r0 = [r14 + 160]
    r3 = [r0 + 8]
    r1 = r10 + 512
    r0 = 0
    r2 = 512
    call r3
    if (r0 == r9) goto .L_01e43582
    r0 = 64
    [sp] = r0
    r0 = r9
    r2 = 64
    r3 = 0
    r13 = 0
    r1 = r10
    call fn_01e42ea0
    r0 = r10 + 2
    r1 = 62
    call fn_01e01e62
    r1 = h[r10 + 0] (u)
    if (r1 != r0) goto .L_01e43582
    r0 = [r7 + 0]
    r9 = h[r10 + 8] (u)
    [sp+16] = r0
    r4 = h[r0 + 4] (u)
    r3 = r9 * 80
    r0 = r3 + 64
    r5 = r0.l (u)
    r1 = r9
    r2 = r10
    [sp+12] = r12
    if (r5 <= r4) goto .L_01e431cc
    r1 = r3 + 576
    r2 = -512
    r1 &= r2
    r2 = 496
    if ((r0 & r2) == 0) goto .L_01e43174
    r0 = r1
.L_01e43174:
    r6 = r0.l (u)
    r0 = r6
    call fn_01e32b44
    r13 = r0
    r5 = -1
    if (r0 == 0) goto .L_01e43582
    r0 = [r7 + 0]
    [sp+16] = r0
    r4 = h[r0 + 4] (u)
    if (r4 >= r6) goto .L_01e431bc
    r11 = 0
.L_01e43190:
    r0 = [r14 + 160]
    r3 = [r0 + 8]
    r0 = r4.l (u)
    r1 = r13 + r0
    r0 = 0
    r2 = 512
    call r3
    r1 = r5 + 65536
    if (r0 == r1) goto .L_01e43574
    r4 = r4 + 512
    r0 = r4.l (u)
    if (r0 < r6) goto .L_01e43190
    r0 = [r7 + 0]
    [sp+16] = r0
    r4 = h[r0 + 4] (u)
.L_01e431bc:
    r0 = r13
    r1 = r10
    r2 = r4
    call rom_memcpy
    r1 = h[r10 + 8] (u)
    r2 = r13
.L_01e431cc:
    [sp+8] = r8
    r8 = g_ram_38b0
    if (r1 == 0) goto .L_01e4320e
    r6 = r2 + 64
    r5 = 0
    r7 = 80
    r4 = 65535
.L_01e431e6:
    r0 = r5.l (u)
    r1 = r6
    r1 += r0 * r7
    r2 = 80
    r3 = 0
    [sp] = r7
    r0 = r4
    call fn_01e42ea0
    r0 = h[r10 + 8] (u)
    r5 += 1
    r1 = r5.l (u)
    if (r1 < r0) goto .L_01e431e6
    r7 = g_ram_53d0
    r0 = [r7 + 0]
    [sp+16] = r0
.L_01e4320e:
    r11 = 0
    r0 = [sp+16]
    r12 = r0 + 576
    b[r12 + 0] = r11
    [sp+160] = r11
    [sp+156] = r11
    [sp+152] = r11
    [sp+148] = r11
    r0 = g_ram_53f4
    r1 = 0
    r2 = 480
    call rom_memset
    b[r8 + 39] = r11
    if ((r9 & 255) == 0) goto .L_01e4338e
    r0 = r9.b0 (u)
    [sp+24] = r0
    if (r13 == 0) goto .L_01e43250
    r10 = r13
.L_01e43250:
    [sp+4] = r13
    r7 = r10 + 64
    r0 = [sp+16]
    r0 = r0 + 516
    [sp+20] = r0
    r6 = 0
    r13 = 0
    goto .L_01e43282
.L_01e43266:
    r1 = r6.b0 (u)
    if (r1 > 5) goto .L_01e43334
    r0 = g_ram_53f4
    r2 = 80
    r0 += r1 * r2
    r1 = r7
    call rom_memcpy
    r6 += 1
    goto .L_01e43334
.L_01e43282:
    r10 = [r7 + 12]
    r4 = r7 + 64
    r5 = 0
    if (r10 == 0) goto .L_01e432cc
    r14 = [r7 + 8]
    r9 = 0
    r0 = [sp+20]
.L_01e43298:
    r8 = r0 + -12
    r5 = [r8 + 0]
    r0 = r5
    call rom_strlen
    r2 = r0
    r0 = r4
    r1 = r5
    call rom_memcmp
    if (r0 == 0) goto .L_01e432c0
    r9 += 1
    r0 = r8 + 36
    if (r9 <= 2) goto .L_01e43298
    r5 = 0
    goto .L_01e432cc
.L_01e432c0:
    r5 = [r8 + 4]
    [r8 + 8] = r14
    [r8 + 12] = r10
.L_01e432cc:
    r2 = 5
    r0 = r4
    r1 = ro_01e3915d
    call rom_memcmp
    if (r0 != 0) goto .L_01e4330a
    r0 = r4
    call rom_strlen
    r0 = r0 + 252
    r0 = r0.b0 (u)
    r0 += r7
    r0 += 64
    r1 = b[r0 + 3] (u)
    r2 = b[r0 + 2] (u)
    r3 = b[r0 + 1] (u)
    r0 = b[r0 + 0] (u)
    r2 <= insert(r1, p:8, l:8)
    r0 <= insert(r3, p:8, l:8)
    r0 <= insert(r2, p:16, l:16)
    r1 = 1852400174
    if (r0 == r1) goto .L_01e43266
.L_01e4330a:
    r2 = 8
    r0 = r4
    r1 = emb_01e42e0c
    call rom_memcmp
    if (r0 == 0) goto .L_01e43328
    r0 = b[r12 + 0] (u)
    if (r0 != 0) goto .L_01e43334
    r0 = 0
    b[r12 + 0] = r0
    goto .L_01e43334
.L_01e43328:
    r0 = [sp+16]
    r0 += 24
    r2 = 80
    r1 = r7
    call rom_memcpy
.L_01e43334:
    r11 |= r5
    r13 += 1
    r0 = r13.l (u)
    r7 += 80
    r1 = [sp+24]
    if (r0 != r1) goto .L_01e43282
    r0 = b[r12 + 0] (u)
    r8 = g_ram_38b0
    b[r8 + 39] = r6
    r6 = 65535
    if (r0 == 0) goto .L_01e4339e
    r5 = 0
    r0 = [r5 + 0]
    r1 = ro_01e3792b
    r2 = 7
    call rom_memcmp
    r14 = g_ram_3ab0
    r12 = [sp+12]
    r7 = g_ram_53d0
    r13 = [sp+4]
    if (r0 == 0) goto .L_01e433b4
.L_01e43380:
    r2 = [r5 + 4]
    if (r2 == 0) goto .L_01e4340e
    r1 = [r14 + 160]
    r0 = sp + 148
    call r2
    goto .L_01e4340e
.L_01e4338e:
    b[r8 + 39] = r11
    r12 = [sp+12]
    r6 = 65535
    goto .L_01e4340e
.L_01e4339e:
    r14 = g_ram_3ab0
    r12 = [sp+12]
    r7 = g_ram_53d0
    r13 = [sp+4]
    goto .L_01e4340e
.L_01e433b4:
    r0 = 512
    call fn_01e32b3a
    r4 = r0
    if (r4 == 0) goto .L_01e43380
    r0 = [r14 + 160]
    if (r0 == 0) goto .L_01e433e6
    r3 = [r0 + 12]
    if (r3 == 0) goto .L_01e433e6
    r0 = [r0 + 8]
    if (r0 == 0) goto .L_01e433e6
    r0 = 0
    r1 = 0
    r2 = 0
    call r3
    r0 = [r14 + 160]
    r3 = [r0 + 8]
    r0 = 0
    r2 = 512
    r1 = r4
    call r3
.L_01e433e6:
    r0 = r4 + 34
    r1 = 30
    call fn_01e01e62
    r0 = [r4 + 36]
    [sp+148] = r0
    r0 = [r4 + 40]
    [sp+152] = r0
    r0 = h[r4 + 34] (u)
    h[sp+156] = r0
    r0 = [r4 + 60]
    [sp+160] = r0
    r0 = r4
    call fn_01e32b90
.L_01e4340e:
    r5 = [r7 + 0]
    r2 = [r14 + 164]
    r4 = sp + 164
    r1 = 32
    r0 = r4
    call fn_01e01e9a
    r0 = r4 | 2
    r1 = 30
    call fn_01e01e62
    r1 = h[sp+164] (u)
    if (r1 != r0) goto .L_01e43440
    r0 = b[sp+177] (u)
    b[r5 + 6] = r0
    r1 = b[sp+176] (u)
    b[r5 + 7] = r1
    b[r8 + 40] = r0
.L_01e43440:
    r4 = [r7 + 0]
    r0 = [r14 + 164]
    r2 = r0 + 96
    r0 = sp + 196
    r1 = 32
    call fn_01e01e9a
    r0 = [sp+200]
    [r4 + 8] = r0
    r4 = 0
    if (r11 == -1) goto .L_01e43466
.L_01e4345e:
    r8 = [sp+8]
    r5 = -1
    goto .L_01e43576
.L_01e43466:
    r12 = b[r8 + 39] (u)
    r4 = 11
    r11 = -1
    if (r12 == 0) goto .L_01e43558
    [sp+4] = r13
    r0 = [r7 + 0]
    r1 = [r0 + 0]
    r2 = [r14 + 164]
    r3 = b[r0 + 7] (u)
    [sp+24] = r3
    r0 = b[r0 + 6] (u)
    [sp+20] = r0
    r13 = r1 + 512
    r0 = r2 >> 12
    [sp+16] = r0
    r5 = 0
    r9 = 32
    r8 = [sp+8]
.L_01e43496:
    r0 = [r14 + 160]
    r1 = g_ram_53f4
    r2 = 80
    r1 += r5 * r2
    r2 = [r1 + 8]
    r3 = [r0 + 12]
    r0 = 0
    r1 = 0
    call r3
    r0 = [r14 + 160]
    r3 = [r0 + 8]
    r0 = 0
    r2 = 512
    r1 = r13
    call r3
    if (r0 == r6) goto .L_01e43550
    r10 = 0
    r7 = r13
    r14 = 0
    goto .L_01e434d2
.L_01e434cc:
    r10 = r7
    r7 += 32
    r14 = 1
.L_01e434d2:
    r2 = 32
    r3 = 0
    [sp] = r9
    r0 = r6
    r1 = r7
    call fn_01e42ea0
    if ((r14 & 255) == 0) goto .L_01e434cc
    r4 = r7 + 16
    r2 = 13
    r0 = r4
    r1 = emb_01e42dff
    call rom_memcmp
    if (r0 == 0) goto .L_01e43506
    r14 += 1
    r0 = r14.b0 (u)
    r7 = r4 + 16
    if (r0 < 16) goto .L_01e434d2
    r7 = 0
.L_01e43506:
    r0 = r10
    call fn_01e01ef2
    if (r0 != 0) goto .L_01e4355e
    r0 = r7
    call fn_01e01ef2
    r14 = g_ram_3ab0
    if (r0 != 0) goto .L_01e43564
    r0 = b[r10 + 12] (u)
    r1 = [sp+24]
    if (r0 != r1) goto .L_01e43544
    r0 = b[r10 + 13] (u)
    r1 = [sp+20]
    if (r0 != r1) goto .L_01e43544
    r0 = h[r7 + 2] (u)
    r1 = r0 >> 8
    r0 = r0 << 4
    r0 += r1
    r0 += 17
    r1 = [sp+16]
    r0 ^= r1
    if ((r0 & 255) == 0) goto .L_01e43c6a
.L_01e43544:
    r5 += 1
    r7 = g_ram_53d0
    if (r5 < r12) goto .L_01e43496
.L_01e43550:
    r12 = [sp+12]
    r5 = -1
    goto .L_01e43570
.L_01e43558:
    r12 = [sp+12]
    goto .L_01e4345e
.L_01e4355e:
    r14 = g_ram_3ab0
.L_01e43564:
    r12 = [sp+12]
    r5 = -1
    r7 = g_ram_53d0
.L_01e43570:
    r13 = [sp+4]
.L_01e43574:
    r4 = 11
.L_01e43576:
    if (r13 == 0) goto .L_01e43580
    r0 = r13
    call fn_01e32b90
.L_01e43580:
    if (r4 == 0) goto .L_01e435da
.L_01e43582:
    r0 = 134
    call fn_01e42e7e
.L_01e43586:
    call fn_01e42f6c
    r0 = g_ram_38b0
    r0 = b[r0 + 38] (u)
    r1 = -1
    [sp+28] = r1
    b[sp+32] = r0
.L_01e4359a:
    r0 = 1
    call fn_01e0259a
.L_01e435a0:
    r0 = [r15 + 88]
    if (r0 == 0) goto .L_01e435ae
    r1 = [r0 + 24]
    if (r1 == 0) goto .L_01e435ae
    r0 = r12
    call r1
.L_01e435ae:
    r3 = [r15 + 96]
    if (r3 == 0) goto .L_01e435bc
    r2 = sp + 28
    r1 = 3
    r0 = r12
    call r3
.L_01e435bc:
    r1 = [r14 + 156]
    r0 = 0
    r1 += 92
    b[r1 + 8] = r0
    r2 = b[r1 + 0] (u)
    if (r2 == 0) goto .L_01e435d6
    b[r1 + 0] = r0
    r0 = ro_01e36411
    call fn_01e3426a
.L_01e435d6:
    sp += 500
    {pc, r15-r4} = [sp++]
.L_01e435da:
    if (r11 == -1) goto .L_01e4368e
    r4 = 0
    r5 = 1
    r6 = 0
    r13 = g_ram_38b0
.L_01e435ea:
    r0 = r5 << r6
    if ((r0 & r11) == 0) goto .L_01e43604
    r0 = [r7 + 0]
    r0 += r4
    r1 = [r0 + 520]
    if (r1 == 0) goto .L_01e43604
    r0 = r0 + 504
    call r1
    if (r0 != 0) goto .L_01e4370c
.L_01e43604:
    r6 += 1
    r4 += 24
    if (r6 < 32) goto .L_01e435ea
    r10 = 0
    r11 = 0
.globl L_code_01e43610
L_code_01e43610:
.L_01e43610:
    r0 = [r7 + 0]
    r1 = [r14 + 160]
    r2 = [r0 + 32]
    r3 = [r1 + 12]
    r0 = 0
    r1 = 0
    r5 = 0
    call r3
    r0 = [r7 + 0]
    r2 = [r14 + 160]
    r1 = [r0 + 0]
    r3 = [r2 + 8]
    r0 = 0
    r2 = 512
    call r3
    r0 = [r7 + 0]
    r1 = r8
    r8 = [r0 + 0]
    r7 = emb_01e42d4a
    [sp+8] = r1
    r0 = r1.l (u)
.L_01e43646:
    r1 = h[r7 + -2] (u)
    if (r1 == r0) goto .L_01e43658
    r5 += 1
    r7 += 18
    if (r5 <= 9) goto .L_01e43646
    r7 = 0
.L_01e43658:
    r5 = 0
.L_01e4365a:
    r4 = h[r8 + 0] (u)
    r6 = r8 + 2
    r1 = 30
    r0 = r6
    call fn_01e01e62
    if (r4 != r0) goto .L_01e43734
    r0 = b[r6 + 14] (u)
    if (r0 == 0) goto .L_01e43734
    r9 = b[r6 + 10] (u)
    r6 += 14
    r2 = 16
    r0 = r6
    r1 = r7
    call rom_memcmp
    if (r0 == 0) goto .L_01e43720
    r5 += 1
    r8 = r6 + 16
    if (r5 < 10) goto .L_01e4365a
    goto .L_01e4372e
.L_01e4368e:
    r0 = [r7 + 0]
    r1 = [r14 + 160]
    r2 = [r0 + 432]
    r3 = [r1 + 12]
    r0 = 0
    r1 = 0
    r4 = 0
    call r3
    r0 = [r7 + 0]
    r2 = [r14 + 160]
    r1 = [r0 + 0]
    r3 = [r2 + 8]
    r0 = 0
    r2 = 512
    call r3
    r1 = r5 + 65536
    if (r0 == r1) goto .L_01e43c60
    r0 = [r7 + 0]
    r7 = [r0 + 0]
    .byte 0xc0, 0xff, 0x00, 0x08, 0x00, 0x00 /* exact-enc: r0 = 2048 */
    r9 = h[r0 + 28] (u)
    r0 = sp + 260
    r6 = r0 + 16
    r10 = 32
    r11 = r1
.L_01e436d4:
    r1 = r7 + r4
    r5 = sp + 260
    r2 = 32
    r0 = r5
    call rom_memcpy
    r2 = 32
    r3 = 0
    [sp] = r10
    r0 = r11
    r1 = r5
    call fn_01e42ea0
    r2 = 13
    r0 = r6
    r1 = emb_01e42dff
    call rom_memcmp
    if (r0 == 0) goto .L_01e43820
    r4 += 32
    if (r4 <= 511) goto .L_01e436d4
    goto .L_01e438d4
.L_01e4370c:
    r0 = [r7 + 0]
    r0 += r4
    r0 = b[r0 + 524] (u)
    r10 = 0
    r11 = 0
    if (r0 != 12) goto .L_01e43610
    r0 = 1
    goto .L_01e430a0
.L_01e43720:
    r2 = 32
    r0 = g_ram_53d4
    r1 = r8
    call rom_memcpy
.L_01e4372e:
    r0 = r5.b0 (u)
    if (r0 != 10) goto .L_01e43738
.L_01e43734:
    r0 = 134
    goto .L_01e430a0
.L_01e43738:
    r0 = g_ram_53d4
    r0 = [r0 + 8]
    [sp+24] = r0
    r0 = 0
    [sp+400] = r0
    [sp+396] = r0
    [sp+392] = r0
    [sp+388] = r0
    r0 = 1074025986
    r1 = sp + 388
    call fn_01e01f10
    call fn_01e02314
    r0 = g_ram_4b70
    r1 = [r0 + 0]
    [sp+16] = r1
    r7 = [r0 + 12]
    r8 = [r0 + 360]
    r5 = [sp+400]
    r4 = [sp+392]
    r1 = sp + 484
    r0 = 103
    call fn_01e01f10
    r14 = [sp+484]
    r0 = r10
    r10 = r5 + r4
    r13 = r0 + r11
    [sp+20] = r0
    call fn_01e02374
    r0 += r11
    r11 = 131071
    r0 += r11
    r12 = 4294836224
    r6 = r0 & r12
    r0 = r4
    call fn_01e02374
    r0 += r5
    r0 += r11
    r11 = r0 & r12
    if (r6 < r11) goto .L_01e437c2
    r10 = r13
.L_01e437c2:
    if (r8 > r7) goto .L_01e437c8
    r7 = [sp+16]
.L_01e437c8:
    r0 = r8 - r7
    r1 = [sp+24]
    r0 += r1
    r0 = r0 + 288
    call fn_01e02374
    r7 = r0
    r1 = r10 - r7
    r0 = 131072 - r7
    r3 = r0 + r6
    r2 = [sp+20]
    r0 = r2
    r12 = [sp+12]
    r13 = g_ram_38b0
    r5 = -1
    if (r4 < r2) goto .L_01e437fa
    r0 = r4
.L_01e437fa:
    r8 = [sp+8]
    r10 = r5 + 65536
    if (r1 < r0) goto .L_01e43808
    r3 = r1
.L_01e43808:
    if (r6 < r14) goto .L_01e4380e
    r3 = r1
.L_01e4380e:
    if (r11 < r14) goto .L_01e43814
    r3 = r1
.L_01e43814:
    if (r6 <= r14) goto .L_01e438e4
    r0 = 129
    call fn_01e42e7e
    goto .L_01e438ec
.L_01e43820:
    r0 = g_ram_53d0
    r0 = [r0 + 0]
    r1 = [r14 + 160]
    r2 = [r0 + 432]
    r3 = [sp+264]
    r4 = [r0 + 0]
    r5 = [r1 + 12]
    r2 += r3
    r0 = 0
    r1 = 0
    r6 = 0
    call r5
    r0 = [r14 + 160]
    r3 = [r0 + 8]
    r13 = r4 + 512
    r0 = 0
    r2 = 512
    r1 = r13
    call r3
    r5 = sp + 228
    r2 = 32
    r11 = 32
    r0 = r5
    r1 = r13
    call rom_memcpy
    r2 = 32
    r3 = 0
    [sp] = r11
    r0 = r9
    r1 = r5
    call fn_01e42ea0
    r0 = r5 | 2
    r1 = 30
    call fn_01e01e62
    r1 = h[sp+228] (u)
    if (r1 != r0) goto .L_01e438d4
    .byte 0xc0, 0xff, 0x00, 0x08, 0x00, 0x00 /* exact-enc: r0 = 2048 */
    r4 = h[r0 + 28] (u)
    r0 = sp + 292
    r7 = r0 + 16
    r9 = emb_01e42dfc
.L_01e4389a:
    r1 = r13 + r6
    r5 = sp + 292
    r2 = 32
    r0 = r5
    call rom_memcpy
    r2 = 32
    [sp] = r11
    r0 = r4
    r1 = r5
    r3 = r6
    call fn_01e42ea0
    r2 = 3
    r0 = r7
    r1 = r9
    call rom_memcmp
    if (r0 == 0) goto .L_01e43c94
    r6 += 32
    if (r6 < 512) goto .L_01e4389a
    r0 = 134
    goto .L_01e438d6
.L_01e438d4:
    r0 = 1
.L_01e438d6:
    call fn_01e42e7e
.L_01e438da:
    r13 = g_ram_38b0
    goto .L_01e430a2
.L_01e438e4:
    if (r3 >= r0) goto .L_01e438f6
    if (r3 >= r4) goto .L_01e43d74
.L_01e438ec:
    r14 = g_ram_3ab0
    goto .L_01e430a4
.L_01e438f6:
    r0 = [sp+24]
    r5 = r3 + r0
    r0 = r5 + -4063
    r4 = r3
    call fn_01e02374
    r13 = r0
    [sp+20] = r4
    r11 = r4 + r7
    r1 = r11 - r0
    call fn_01e023e4
    r0 = 512
    call fn_01e32b3a
    r6 = r0
    if (r6 == 0) goto .L_01e439a4
    r0 = g_ram_4b70
    r2 = r0
    r0 = b[r2 + 365] (u)
    r1 = uextra(r0, p:1, l:1)
    r1 = r1 * 12
    r1 = [r1+r2]
    r2 = [r2 + 360]
    r8 = r2 - r1
    if (r8 == 0) goto .L_01e4399a
    r14 = r5 + 32
    r5 = r8
    if (r5 < 512) goto .L_01e43950
    r5 = 512
.L_01e43950:
    r7 = r8
    r1 = g_ram_4b70
    goto .L_01e43970
.L_01e4395a:
    r5 = r7
    if (r7 < 512) goto .L_01e43966
    r5 = 512
.L_01e43966:
    r1 = g_ram_4b70
    r0 = b[r1 + 365] (u)
.L_01e43970:
    r0 = uextra(r0, p:1, l:1)
    r0 = r0 * 12
    r0 = [r0+r1]
    r4 = r8 - r7
    r2 = r0 + r4
    r0 = r6
    r1 = r5
    call fn_01e01e9a
    r2 = r4 + r14
    r0 = r6
    r1 = r5
    call fn_01e020d0
    r7 = r7 - r5
    if (r7 != 0) goto .L_01e4395a
.L_01e4399a:
    r0 = r6
    call fn_01e32b90
    r8 = [sp+8]
.L_01e439a4:
    r6 = [sp+392]
    r0 = r6
    call fn_01e024f2
    r0 += r6
    r1 = [sp+20]
    r6 = r1
    if (r1 > r0) goto .L_01e439ba
    r6 = r0
.L_01e439ba:
    r0 = r6
    call fn_01e024f2
    r5 = g_ram_53d0
    r1 = [r5 + 0]
    r0 += r6
    [r1 + 12] = r0
    r6 = [sp+20]
    [r1 + 16] = r6
    r0 = r13 - r6
    [r1 + 20] = r0
    h[sp+358] = r10
    [sp+360] = r6
    r0 = [sp+24]
    r0 += 32
    [sp+364] = r0
    b[sp+368] = r9
    r0 = 255
    b[sp+369] = r0
    h[sp+370] = r10
    r4 = sp + 356
    r0 = r4 + 16
    r1 = ro_01e37933
    r2 = 16
    call rom_memcpy
    r0 = r4 | 2
    r1 = 30
    call fn_01e01e62
    h[sp+356] = r0
    r2 = 32
    r0 = r4
    r1 = r6
    call fn_01e0251a
    r1 = 0
    r2 = 32
    r0 = r4
    call rom_memset
    r2 = 32
    r0 = r4
    r1 = r6
    call fn_01e02528
    r4 = sp + 404
    r1 = 255
    r2 = 80
    r0 = r4
    call rom_memset
    [sp+476] = r6
    h[sp+406] = r8
    r2 = r11 + -256
    r1 = 80
    r0 = r4
    [sp+24] = r2
    call fn_01e020d0
    r0 = [r5 + 0]
    r4 = [r0 + 32]
    r1 = 2
    b[sp+48] = r1
    r0 = b[r0 + 576] (u)
    r1 = g_ram_53d4
    r6 = [r1 + 4]
    r14 = g_ram_3ab0
    if (r0 == 0) goto .L_01e43a90
    r0 = 23049
    if (r8 == r0) goto .L_01e43a82
    r0 += -4
    if (r8 != r0) goto .L_01e43a90
.L_01e43a82:
    r0 = 2
    b[sp+48] = r0
    r0 = sp + 48
    r1 = 0
    call fn_01e42f56
.L_01e43a90:
    r0 = g_ram_53d4
    r5 = r0
    r1 = [r5 + 8]
    r0 = 0
    call fn_01e42f56
    r5 = [r5 + 8]
    r0 = 512
    call fn_01e32b3a
    r13 = r0
    if (r0 == 0) goto .L_01e43586
    r0 = [r14 + 160]
    r3 = [r0 + 12]
    r2 = r6 + r4
    r0 = [sp+20]
    r10 = r0 + 32
    r0 = 0
    r1 = 0
    r9 = 0
    call r3
    if (r5 == 0) goto .L_01e43b54
    r12 = -4096
    r7 = r10
.L_01e43ace:
    r4 = r5
    if (r5 < 512) goto .L_01e43ada
    r4 = 512
.L_01e43ada:
    r0 = [r14 + 160]
    r3 = [r0 + 8]
    r2 = r4.l (u)
    r0 = 0
    r1 = r13
    call r3
    r1 = 65535
    if (r0 == r1) goto .L_01e43d8a
    r0 = g_ram_53d0
    r1 = [r0 + 0]
    r0 = [r1 + 12]
    if (r0 == 0) goto .L_01e43b40
    r2 = r4 + r7
    if (r0 >= r2) goto .L_01e43b40
    r2 = [r1 + 16]
    r1 = [r1 + 20]
    r2 += r1
    r1 = r0 + 4095
    r8 = r1 & r12
    r3 = r4 + 4095
    r3 = r3 & 4096
    r1 = r3 - r0
    r1 += r8
    r11 = r2 - r0
    r3 += r0
    if (r3 > r2) goto .L_01e43b28
    r11 = r1
.L_01e43b28:
    if (r11 == 0) goto .L_01e43b40
    r1 = r11
    call fn_01e023e4
    r0 = g_ram_53d0
    r0 = [r0 + 0]
    r1 = [r0 + 12]
    r1 += r11
    [r0 + 12] = r1
.L_01e43b40:
    r0 = r13
    r1 = r7
    r2 = r4
    call fn_01e0251a
    if (r4 != r0) goto .L_01e43d8a
    r5 = r5 - r4
    r7 += r4
    if (r5 != 0) goto .L_01e43ace
.L_01e43b54:
    r0 = r13
    call fn_01e32b90
    r0 = g_ram_53d4
    r11 = h[r0 + 2] (u)
    r5 = [r0 + 8]
    r0 = 512
    call fn_01e32b3a
    r12 = r0
    if (r0 == 0) goto .L_01e43c0c
    if (r5 == 0) goto .L_01e43c06
    r13 = 0
    r4 = 1979648
    r8 = r14
    goto .L_01e43bb2
.L_01e43b80:
    r0 = g_ram_53d0
    r0 = [r0 + 0]
    if (r0 == 0) goto .L_01e43c02
    r0 = b[r0 + 577] (u)
    if (r0 == 0) goto .L_01e43c02
    r0 = [r8 + 160]
    r3 = [r0 + 12]
    r2 = r13 >> 16
    r0 = 0
    r1 = 0
    call r3
    r0 = [r8 + 160]
    r3 = [r0 + 8]
    r1 = sp + 490
    r0 = 0
    r2 = 10
    call r3
    goto .L_01e43c02
.L_01e43bb2:
    call fn_01e023ae
    r7 = r5
    if (r5 < 512) goto .L_01e43bc2
    r7 = 512
.L_01e43bc2:
    r0 = r12
    r1 = r10
    r2 = r7
    call fn_01e02528
    call fn_02005860
    csync
    r0 = r9.l (u)
    r1 = r7.l (u)
    [r4 + 4] = r0
    if (r1 == 0) goto .L_01e43bee
    r0 = 0 - r7
    r1 = r12
.L_01e43be2:
    r2 = b[r1 ++= 1] (u)
    r0 += 1
    r3 = r0.l (u)
    [r4 + 0] = r2
    if (r3 != 0) goto .L_01e43be2
.L_01e43bee:
    csync
    r9 = [r4 + 4]
    r5 = r5 - r7
    r13 += r7
    r6 = r13.l (u)
    call fn_02005864
    if (r6 == 0) goto .L_01e43b80
.L_01e43c02:
    r10 += r7
    if (r5 != 0) goto .L_01e43bb2
.L_01e43c06:
    r0 = r12
    call fn_01e32b90
.L_01e43c0c:
    r0 = r9.l (u)
    if (r0 != r11) goto .L_01e43d98
    r0 = r14
    r0 = [r0 + 156]
    r1 = [sp+20]
    [sp+36] = r1
    r1 = [sp+24]
    [sp+40] = r1
    r1 = fn_01e442d2
    [sp+44] = r1
    if (r0 == 0) goto .L_01e43c38
    r3 = [r0 + 96]
    if (r3 == 0) goto .L_01e43c38
    r0 += 80
    r2 = sp + 36
    r1 = 2
    call r3
.L_01e43c38:
    r0 = [sp+8]
    r0 = r0 + -23046
    if (r0 > 6) goto .L_01e43c54
    r1 = 1
    r0 = r1 << r0
    if ((r0 & 67) == 0) goto .L_01e43c54
    r0 = 0
    call fn_01e42e7e
.L_01e43c54:
    r5 = 0
.globl L_code_01e43c56
L_code_01e43c56:
    r14 = g_ram_3ab0
    r12 = [sp+12]
.L_01e43c60:
    r13 = g_ram_38b0
    goto .L_01e430a4
.L_01e43c6a:
    r7 = g_ram_53d0
    r0 = [r7 + 0]
    r2 = 80
    r1 = g_ram_53f4
    r1 += r5 * r2
    r0 = r0 + 424
    call rom_memcpy
    r4 = 0
    r12 = [sp+12]
    r5 = -1
    r13 = [sp+4]
    goto .L_01e43576
.L_01e43c94:
    r0 = g_ram_53d0
    r0 = [r0 + 0]
    r1 = [r0 + 0]
    r2 = [r0 + 432]
    r4 = r1 + 512
    r13 = g_ram_38b0
    if (r2 == 0) goto .L_01e43d6e
    r0 = [r0 + 436]
    if (r0 == 0) goto .L_01e43d6e
    r0 = [r14 + 160]
    r11 = [sp+300]
    r9 = [sp+296]
    r7 = [r14 + 164]
    r3 = [r0 + 12]
    r0 = 0
    r1 = 0
    r5 = 0
    call r3
    r0 = [r14 + 160]
    r3 = [r0 + 8]
    r0 = 0
    r2 = 32
    r10 = r8
    r8 = 32
    r1 = r4
    call r3
    r6 = sp + 324
    r1 = 32
    r0 = r6
    r2 = r7
    r7 = g_ram_53d0
    call fn_01e01e9a
    r0 = 65535
    r2 = 32
    r3 = 0
    [sp] = r8
    r8 = r0
    r1 = r6
    call fn_01e42ea0
    r0 = r4 + 4
    r1 = 4
.L_01e43d0e:
    r2 = b[r0+r5] (u)
    if (r2 != 255) goto .L_01e43d26
    r5 += 1
    r1 += -1
    if (r5 < 4) goto .L_01e43d0e
    if ((r1 & 255) == 0) goto .L_01e43d42
.L_01e43d26:
    r1 = b[r0 + 3] (u)
    r2 = b[r0 + 2] (u)
    r0 = b[r0 + 1] (u)
    r3 = b[r4 + 4] (u)
    r5 = [sp+328]
    r2 <= insert(r1, p:8, l:8)
    r3 <= insert(r0, p:8, l:8)
    r3 <= insert(r2, p:16, l:16)
    if (r5 != r3) goto .L_01e43d6e
.L_01e43d42:
    r1 = r4 + 16
    r2 = 0
    r0 = 16
.L_01e43d48:
    r3 = b[r1+r2] (u)
    if (r3 != 255) goto .L_01e43d60
    r2 += 1
    r0 += -1
    if (r2 < 16) goto .L_01e43d48
    if ((r0 & 255) == 0) goto fn_01e43da4
.L_01e43d60:
    r0 = sp + 324
    r0 += 16
    r2 = 16
    call rom_memcmp
    if (r0 == 0) goto fn_01e43da4
.L_01e43d6e:
    r0 = 138
    goto .L_01e430a0
.L_01e43d74:
    r14 = g_ram_3ab0
    r0 = [sp+20]
    if (r3 < r0) goto .L_01e430a4
    r0 = 130
    call fn_01e42e7e
    goto .L_01e430a4
.L_01e43d8a:
    r0 = r13
    call fn_01e32b90
    r12 = [sp+12]
    goto .L_01e43586
.L_01e43d98:
    r0 = 131
    call fn_01e42e7e
    r12 = [sp+12]
    goto .L_01e438da
#endif /* REPLACE_fn_01e42f8a */
#ifndef REPLACE_fn_01e43da4

/* sub_01e43da4 (jieli_sdk_ota, jieli_sdk) @ 0x01e43da4 */
.globl fn_01e43da4
.type fn_01e43da4, @function
fn_01e43da4:
    r0 = [r7 + 0]
    r1 = b[r0 + 576] (u)
    if (r1 == 0) goto fn_01e43dc8
.globl L_code_01e43dac
L_code_01e43dac:
    r14 = g_ram_3ab0
    r12 = [sp+12]
    r13 = g_ram_38b0
    r8 = r10
    r7 = g_ram_53d0
    r10 = r9
    goto L_code_01e43610
#endif /* REPLACE_fn_01e43da4 */
#ifndef REPLACE_fn_01e43dc8

/* sub_01e43dc8 (jieli_sdk_ota, jieli_sdk) @ 0x01e43dc8 */
.globl fn_01e43dc8
.type fn_01e43dc8, @function
fn_01e43dc8:
    r1 = r14
    r4 = r1 + 160
    r1 = [r4 + 0]
    r13 = [r0 + 0]
    r12 = [r4 + 4]
    r2 = [r0 + 432]
    r3 = [r1 + 12]
    r0 = 0
    r1 = 0
    [sp+16] = r2
    call r3
    r0 = [r4 + 0]
    r3 = [r0 + 8]
    r0 = 0
    r2 = 512
    r1 = r13
    call r3
    r14 = r0
    if (r0 == r8) goto L_code_01e43dac
    r4 = sp + 52
    r1 = 0
    r2 = 32
    r0 = 0
    [sp+24] = r0
    r0 = r4
    call rom_memset
    r6 = sp + 84
    r2 = 32
    r0 = r6
    r1 = r13
    call rom_memcpy
    r2 = 32
    r0 = r4
    r1 = r12
    call fn_01e01e14
    r2 = 32
    r0 = r6
    r1 = r4
    call rom_memcmp
    if (r0 != 0) goto L_code_01e43dac
    if (r14 < 33) goto .L_01e43e96
    r0 = sp + 52
    r0 += 16
    [sp+20] = r0
    r0 = 0
    [sp+24] = r0
    r5 = 32
.L_01e43e3c:
    r1 = r13 + r5
    r7 = sp + 84
    r2 = 32
    r0 = r7
    call rom_memcpy
    r4 = r5 + r12
    r6 = sp + 52
    r2 = 32
    r0 = r6
    r1 = r4
    call fn_01e01e14
    r2 = 32
    r0 = r7
    r1 = r6
    call rom_memcmp
    if (r0 != 0) goto L_code_01e43dac
    r1 = sp + 52
    r3 = 0
    r0 = r8
    r2 = r4
    call fn_01e42ed6
    r2 = 13
    r0 = [sp+20]
    r1 = emb_01e42dff
    call rom_memcmp
    if (r0 != 0) goto .L_01e43e86
    r0 = [sp+56]
    [sp+24] = r0
.L_01e43e86:
    r0 = h[sp+66] (u)
    if (r0 != 0) goto .L_01e43e96
    r0 = r5 + 32
    r5 = r0.l (u)
    if (r5 < r14) goto .L_01e43e3c
.L_01e43e96:
    r0 = g_ram_53d0
    r0 = [r0 + 0]
    r0 = [r0 + 436]
    r1 = [sp+24]
    if (r0 != r1) goto fn_01e43eb2
.globl L_code_01e43ea8
L_code_01e43ea8:
    r0 = 151
    call fn_01e42e7e
    r5 = 1
    goto L_code_01e43c56
#endif /* REPLACE_fn_01e43dc8 */
#ifndef REPLACE_fn_01e43eb2

/* sub_01e43eb2 (jieli_sdk_ota, jieli_sdk) @ 0x01e43eb2 */
.globl fn_01e43eb2
.type fn_01e43eb2, @function
fn_01e43eb2:
    .byte 0xc0, 0xff, 0x00, 0x08, 0x00, 0x00 /* exact-enc: r0 = 2048 */
    r13 = h[r0 + 28] (u)
    r1 = [sp+24]
    r12 += r1
    r0 = [sp+16]
    r5 = r1 + r0
    r7 = 0
.L_01e43ec6:
    r0 = g_ram_3ab0
    r4 = r0
    r0 = [r4 + 160]
    r3 = [r0 + 12]
    r2 = r5 + r7
    r0 = 0
    r1 = 0
    call r3
    r0 = [r4 + 160]
    r3 = [r0 + 8]
    r1 = sp + 84
    r0 = 0
    r2 = 32
    call r3
    if (r0 == r8) goto L_code_01e43dac
    r4 = r7 + r12
    r6 = sp + 52
    r2 = 32
    r0 = r6
    r1 = r4
    call fn_01e01e14
    r0 = sp + 84
    r2 = 32
    r1 = r6
    call rom_memcmp
    if (r0 != 0) goto L_code_01e43dac
    r1 = sp + 52
    r0 = r13
    r2 = r4
    r3 = r7
    call fn_01e42ed6
    r0 = h[sp+66] (u)
    if (r0 != 0) goto L_code_01e43ea8
    r0 = g_ram_53d0
    r0 = [r0 + 0]
    r1 = [sp+60]
    r0 = [r0 + 436]
    r7 += r1
    r1 = [sp+24]
    r0 = r0 - r1
    if (r7 < r0) goto .L_01e43ec6
    goto L_code_01e43ea8
#endif /* REPLACE_fn_01e43eb2 */
#ifndef REPLACE_fn_01e43f36

/* sub_01e43f36 (jieli_sdk_ota, jieli_sdk) @ 0x01e43f36 */
.globl fn_01e43f36
.type fn_01e43f36, @function
fn_01e43f36:
    [--sp] = {rets, r4}
    r1 = g_ram_3ab0
    r4 = [r1 + 156]
    r2 = b[r4 + 100] (u)
    r1 = r0
    if (r2 == 0) goto fn_01e43f4c
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e43f36 */
#ifndef REPLACE_fn_01e43f4c

/* sub_01e43f4c (jieli_sdk_ota, jieli_sdk) @ 0x01e43f4c */
.globl fn_01e43f4c
.type fn_01e43f4c, @function
fn_01e43f4c:
    r0 = r4 + 80
    r2 = 16
    call rom_memcpy
    r0 = b[r4 + 92] (u)
    if (r0 == 0) goto fn_01e43f78
    r1 = 0
    r0 = r4
    call rom_os_sem_create
    r0 = fn_01e42f8a
    r2 = ro_01e36411
    r1 = r4
    {rets, r4} = [sp++]
    goto fn_01e34224
#endif /* REPLACE_fn_01e43f4c */
#ifndef REPLACE_fn_01e43f78

/* sub_01e43f78 (jieli_sdk_ota, jieli_sdk) @ 0x01e43f78 */
.globl fn_01e43f78
.type fn_01e43f78, @function
fn_01e43f78:
    r0 = r4
    call fn_01e42f8a
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e43f78 */
#ifndef REPLACE_fn_01e43f80

/* sub_01e43f80 (jieli_sdk_ota, jieli_sdk) @ 0x01e43f80 */
.globl fn_01e43f80
.type fn_01e43f80, @function
fn_01e43f80:
    [--sp] = {rets, r4}
    r0 = 104
    call fn_01e32b3a
    r4 = r0
    r0 = g_ram_3ab0
    [r0 + 156] = r4
    if (r4 == 0) goto .L_01e43fa8
    r1 = 0
    r2 = 104
    r0 = r4
    call rom_memset
    r0 = fn_01e036f6
    [r4 + 96] = r0
.L_01e43fa8:
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e43f80 */
#ifndef REPLACE_fn_01e43faa

/* sub_01e43faa (jieli_sdk_ota, jieli_sdk) @ 0x01e43faa */
.globl fn_01e43faa
.type fn_01e43faa, @function
fn_01e43faa:
    r0 = g_ram_3ab0
    if (r1 == 0) goto .L_01e43fba
    if (r1 != 1) goto .L_01e43fbc
    r1 = [r0 + 108]
    r2 += r1
.L_01e43fba:
    [r0 + 108] = r2
.L_01e43fbc:
    r0 = 0
    rts
#endif /* REPLACE_fn_01e43faa */
#ifndef REPLACE_fn_01e43fc0

/* sub_01e43fc0 (jieli_sdk_ota, jieli_sdk) @ 0x01e43fc0 */
.globl fn_01e43fc0
.type fn_01e43fc0, @function
fn_01e43fc0:
    [--sp] = {rets, r6-r4}
    r4 = r2
    r6 = g_ram_38b0
    r0 = 0
    h[r6 + 84] = r0
    r5 = g_ram_3ab0
    [r5 + 112] = r1
    call fn_01e426f8
    call fn_01e42706
    if ((r0 & 2) != 0) goto .L_01e4400e
.L_01e43fe4:
    r1 = [r5 + 116]
    if (r1 == 0) goto .L_01e43ff4
    r0 = 0
    call r1
    call fn_01e42706
    if ((r0 & 2) == 0) goto .L_01e4400e
.L_01e43ff4:
    call fn_01e42706
    if ((r0 & 2) == 0) goto .L_01e43fe4
    r2 = h[r6 + 84] (u)
    call fn_01e426f8
    if (r2 == 0) goto .L_01e44012
    r0 = [r5 + 108]
    r0 += r4
    [r5 + 108] = r0
    goto .L_01e44018
.L_01e4400e:
    call fn_01e426f8
.L_01e44012:
    r4 = 65535
.L_01e44018:
    r0 = r4
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e43fc0 */
#ifndef REPLACE_fn_01e4401c

/* sub_01e4401c (jieli_sdk_ota, jieli_sdk) @ 0x01e4401c */
.globl fn_01e4401c
.type fn_01e4401c, @function
fn_01e4401c:
    [--sp] = {rets, r4}
    call fn_01e426f8
    r4 = g_ram_3ab0
    [r4 + 108] = 0
.L_01e4402c:
    call fn_01e42706
    if ((r0 & 2) != 0) goto fn_01e4404c
    r1 = [r4 + 116]
    if (r1 == 0) goto .L_01e4402c
    r0 = 0
    call r1
    call fn_01e42706
    if ((r0 & 2) != 0) goto .L_01e4402c
    call fn_01e426f8
    r0 = 0
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e4401c */
#ifndef REPLACE_fn_01e4404c

/* sub_01e4404c (jieli_sdk_ota, jieli_sdk) @ 0x01e4404c */
.globl fn_01e4404c
.type fn_01e4404c, @function
fn_01e4404c:
    call fn_01e426f8
    r0 = 1
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e4404c */
#ifndef REPLACE_fn_01e44054

/* sub_01e44054 (jieli_sdk_ota, jieli_sdk) @ 0x01e44054 */
.globl fn_01e44054
.type fn_01e44054, @function
fn_01e44054:
    [--sp] = {rets, r4}
    r2 = r0
    call fn_01e426f8
    if (r2 == 0) goto .L_01e44090
    call fn_01e42706
    if ((r0 & 2) != 0) goto .L_01e44084
    r4 = g_ram_3ab0
.L_01e4406c:
    r1 = [r4 + 116]
    if (r1 == 0) goto .L_01e4407c
    r0 = 0
    call r1
    call fn_01e42706
    if ((r0 & 2) == 0) goto .L_01e4408c
.L_01e4407c:
    call fn_01e42706
    if ((r0 & 2) == 0) goto .L_01e4406c
.L_01e44084:
    call fn_01e426f8
    r0 = 1
    {pc, r4} = [sp++]
.L_01e4408c:
    call fn_01e426f8
.L_01e44090:
    r0 = 0
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e44054 */
#ifndef REPLACE_fn_01e44094

/* sub_01e44094 (jieli_sdk_ota, jieli_sdk) @ 0x01e44094 */
.globl fn_01e44094
.type fn_01e44094, @function
fn_01e44094:
    [--sp] = {rets, r4}
    r3 = r0
    r4 = g_ram_3ab0
    r2 = 0
    [r4 + 112] = r2
    call fn_01e426f8
    if (r3 > 23) goto .L_01e440b8
    r0 = 1
    r0 <<= r3
    r1 = 8388611
    if ((r0 & r1) != 0) goto .L_01e440be
.L_01e440b8:
    if (r3 != 151) goto .L_01e440e4
.L_01e440be:
    call fn_01e42706
    if ((r0 & 2) != 0) goto .L_01e440de
    r1 = [r4 + 116]
    if (r1 == 0) goto .L_01e440be
    r0 = 0
    call r1
    call fn_01e42706
    if ((r0 & 2) != 0) goto .L_01e440be
    call fn_01e426f8
    r2 = 0
    goto .L_01e440e4
.L_01e440de:
    call fn_01e426f8
    r2 = 1
.L_01e440e4:
    r0 = r2
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e44094 */
#ifndef REPLACE_fn_01e440e8

/* sub_01e440e8 (jieli_sdk_ota, jieli_sdk) @ 0x01e440e8 */
.globl fn_01e440e8
.type fn_01e440e8, @function
fn_01e440e8:
    [--sp] = rets
    r2 = g_ram_3ab0
    [r2 + 120] = r0
    [r2 + 116] = r1
    call fn_01e42710
    {rets} = [sp++]
    goto fn_01e42720
#endif /* REPLACE_fn_01e440e8 */
#ifndef REPLACE_fn_01e440fe

/* sub_01e440fe (jieli_sdk_ota, jieli_sdk) @ 0x01e440fe */
.globl fn_01e440fe
.type fn_01e440fe, @function
fn_01e440fe:
    [--sp] = {rets, r4}
    r2 = g_ram_3ab0
    r2 = [r2 + 112]
    r4 = r1
    r1 = r0
    if (r2 == 0) goto .L_01e44120
    r0 = r2
    r2 = r4
    call rom_memcpy
    r0 = g_ram_38b0
    h[r0 + 84] = r4
.L_01e44120:
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e440fe */
#ifndef REPLACE_fn_01e44122

/* sub_01e44122 (jieli_sdk_ota, jieli_sdk) @ 0x01e44122 */
.globl fn_01e44122
.type fn_01e44122, @function
fn_01e44122:
    goto fn_01e42736
#endif /* REPLACE_fn_01e44122 */
#ifndef REPLACE_fn_01e44126

/* sub_01e44126 (jieli_sdk_ota, jieli_sdk) @ 0x01e44126 */
.globl fn_01e44126
.type fn_01e44126, @function
fn_01e44126:
    r0 = g_ram_3ab0
    if (r1 == 0) goto .L_01e4413a
    if (r1 != 1) goto .L_01e44148
    r1 = [r0 + 124]
    r2 += r1
    r1 = 2
    goto .L_01e4413c
.L_01e4413a:
    r1 = 1
.L_01e4413c:
    [r0 + 124] = r2
    r0 = g_ram_38b0
    b[r0 + 37] = r1
.L_01e44148:
    r0 = 0
    rts
#endif /* REPLACE_fn_01e44126 */
#ifndef REPLACE_fn_01e4414c

/* sub_01e4414c (jieli_sdk_ota, jieli_sdk) @ 0x01e4414c */
.globl fn_01e4414c
.type fn_01e4414c, @function
fn_01e4414c:
    [--sp] = {rets, r6-r4}
    r4 = r2
    r6 = g_ram_3ab0
    r0 = 1
    r2 = r6 + 124
    b[r2 + 4] = r0
    [r2 + 8] = r4
    [r2 + 12] = 0
    [r2 + 16] = r1
    r3 = [r2 + 0]
    r0 = g_ram_38b0
    r2 = b[r0 + 37] (u)
    r0 = 4
    r1 = r4
    call fn_01e419e8
    r5 = 65535
    if (r0 == 0) goto fn_01e44186
.globl L_code_01e44182
L_code_01e44182:
    r0 = r5
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e4414c */
#ifndef REPLACE_fn_01e44186

/* sub_01e44186 (jieli_sdk_ota, jieli_sdk) @ 0x01e44186 */
.globl fn_01e44186
.type fn_01e44186, @function
fn_01e44186:
    r0 = b[r6 + 128] (u)
.L_01e4418a:
    if ((r0 & 1) == 0) goto fn_01e441ac
    r1 = [r6 + 144]
    if (r1 == 0) goto L_code_01e44182
    r0 = 0
    call r1
    r0 = [r6 + 136]
    if (r4 != r0) goto L_code_01e44182
    r0 = b[r6 + 128] (u)
    r1 = r0 ^ 1
    if (r1 != 0) goto .L_01e4418a
    goto L_code_01e44182
#endif /* REPLACE_fn_01e44186 */
#ifndef REPLACE_fn_01e441ac

/* sub_01e441ac (jieli_sdk_ota, jieli_sdk) @ 0x01e441ac */
.globl fn_01e441ac
.type fn_01e441ac, @function
fn_01e441ac:
    r0 = [r6 + 136]
    if (r0 != r4) goto L_code_01e44182
    r0 = [r6 + 124]
    r0 += r4
    [r6 + 124] = r0
    r5 = r4
    goto L_code_01e44182
#endif /* REPLACE_fn_01e441ac */
#ifndef REPLACE_fn_01e441be

/* sub_01e441be (jieli_sdk_ota, jieli_sdk) @ 0x01e441be */
.globl fn_01e441be
.type fn_01e441be, @function
fn_01e441be:
    [--sp] = {rets, r4}
    r0 = g_ram_3ab0
    r1 = 0
    [r0 + 124] = r1
    r0 = g_ram_38b0
    r4 = 1
    b[r0 + 37] = r4
    r0 = 1
    r2 = 0
    r3 = 0
    call fn_01e419e8
    if (r0 == 0) goto .L_01e441e4
    r4 = -1
.L_01e441e4:
    r0 = r4.l (u)
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e441be */
#ifndef REPLACE_fn_01e441e8

/* sub_01e441e8 (jieli_sdk_ota, jieli_sdk) @ 0x01e441e8 */
.globl fn_01e441e8
.type fn_01e441e8, @function
fn_01e441e8:
    [--sp] = rets
    r3 = r1
    if (r0 == 0) goto .L_01e441fe
    r0 = 2
    r1 = 0
    r2 = 16
    call fn_01e419e8
    r1 = r0
    r0 = -1
    if (r1 != 0) goto .L_01e44200
.L_01e441fe:
    r0 = 1
.L_01e44200:
    pc = [sp++]
#endif /* REPLACE_fn_01e441e8 */
#ifndef REPLACE_fn_01e44202

/* sub_01e44202 (jieli_sdk_ota, jieli_sdk) @ 0x01e44202 */
.globl fn_01e44202
.type fn_01e44202, @function
fn_01e44202:
    [--sp] = {rets, r4}
    r1 = r0
    r0 = g_ram_3ab0
    r2 = 0
    [r0 + 140] = r2
    ifs (r1 > 22) goto .L_01e44220
    if (r1 == 0) goto .L_01e4422a
    if (r1 != 1) goto .L_01e44238
    r0 = 5
    goto .L_01e4422c
.L_01e44220:
    if (r1 == 151) goto .L_01e4422a
    if (r1 != 23) goto .L_01e44238
.L_01e4422a:
    r0 = 0
.L_01e4422c:
    r1 = 0
    r3 = 0
    call fn_01e419e8
    r4 = 1
    goto .L_01e44242
.L_01e44238:
    r0 = 0
    r3 = 0
    r4 = 0
    call fn_01e419e8
.L_01e44242:
    r0 = r4
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e44202 */
#ifndef REPLACE_fn_01e44246

/* sub_01e44246 (jieli_sdk_ota, jieli_sdk) @ 0x01e44246 */
.globl fn_01e44246
.type fn_01e44246, @function
fn_01e44246:
    [--sp] = {rets, r6-r4}
    r4 = g_ram_3ab0
    r0 = [r4 + 140]
    if (r0 == 0) goto .L_01e4428e
    r3 = b[r4 + 128] (u)
    if (r3 == 0) goto .L_01e4428e
    r3 = [r4 + 136]
    r5 = [r4 + 132]
    r6 = r3 + r2
    if (r5 >= r6) goto .L_01e4426c
    r6 = r3
    goto .L_01e44276
.L_01e4426c:
    r0 += r3
    call rom_memcpy
    [r4 + 136] = r6
.L_01e44276:
    if (r5 != r6) goto .L_01e4428e
    r0 = r4 + 128
    [r0 + 20] |= 2
    r1 = 0
    b[r0 + 0] = r1
    r1 = [r0 + 24]
    if (r1 == 0) goto .L_01e4428e
    r0 = 0
    call r1
.L_01e4428e:
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e44246 */
#ifndef REPLACE_fn_01e44290

/* sub_01e44290 (jieli_sdk_ota, jieli_sdk) @ 0x01e44290 */
.globl fn_01e44290
.type fn_01e44290, @function
fn_01e44290:
    r0 = g_ram_3ab0
    r1 = 0
    [r0 + 140] = r1
    goto fn_01e41a22
#endif /* REPLACE_fn_01e44290 */
#ifndef REPLACE_fn_01e442a0

/* sub_01e442a0 (jieli_sdk_ota, jieli_sdk) @ 0x01e442a0 */
.globl fn_01e442a0
.type fn_01e442a0, @function
fn_01e442a0:
    r2 = g_ram_3ab0
    [r2 + 152] = r0
    [r2 + 144] = r1
    goto fn_01e41a3e
#endif /* REPLACE_fn_01e442a0 */
#ifndef REPLACE_fn_01e442b2

/* sub_01e442b2 (jieli_sdk_ota, jieli_sdk) @ 0x01e442b2 */
.globl fn_01e442b2
.type fn_01e442b2, @function
fn_01e442b2:
    r0 = g_ram_3ab0
    r0 = [r0 + 156]
    goto rom_os_sem_post
#endif /* REPLACE_fn_01e442b2 */
#ifndef REPLACE_fn_01e442c0

/* sub_01e442c0 (jieli_sdk_ota, jieli_sdk) @ 0x01e442c0 */
.globl fn_01e442c0
.type fn_01e442c0, @function
fn_01e442c0:
    r0 = g_ram_3ab0
    r0 = [r0 + 156]
    r1 = 500
    goto rom_os_sem_pend
#endif /* REPLACE_fn_01e442c0 */
#ifndef REPLACE_fn_01e442d2

/* sub_01e442d2 (jieli_sdk_ota, jieli_sdk) @ 0x01e442d2 */
.globl fn_01e442d2
.type fn_01e442d2, @function
fn_01e442d2:
    [--sp] = {rets, r8-r4}
    r4 = r2
    r5 = r1
    r7 = r0
    r0 = r5
    r1 = r4
    r2 = r7
    call fn_01e020d0
    r6 = 253
    if (r4 != r0) goto .L_01e4431c
    r0 = r4
    call fn_01e32b3a
    r8 = r0
    if (r0 == 0) goto .L_01e4431a
    r1 = r4
    r2 = r7
    call fn_01e01e9a
    r6 = 252
    if (r4 != r0) goto .L_01e44312
    r0 = r5
    r1 = r8
    r2 = r4
    call rom_memcmp
    r6 = -1
    if (r0 != 0) goto .L_01e44312
    r6 = 0
.L_01e44312:
    r0 = r8
    call fn_01e32b90
    goto .L_01e4431c
.L_01e4431a:
    r6 = 254
.L_01e4431c:
    r0 = r6.b0 (u)
    {pc, r8-r4} = [sp++]
#endif /* REPLACE_fn_01e442d2 */
#ifndef REPLACE_fn_01e44320

/* sub_01e44320 (jieli_sdk_ota, jieli_sdk) @ 0x01e44320 */
.globl fn_01e44320
.type fn_01e44320, @function
fn_01e44320:
    [--sp] = {rets, r7-r4}
    sp += -4
    r4 = r0
    .byte 0xc0, 0xff, 0x00, 0x08, 0x00, 0x00 /* exact-enc: r0 = 2048 */
    r1 = g_ram_53d0
    r1 = [r1 + 0]
    r6 = g_ram_3ab0
    r3 = [r6 + 160]
    r5 = h[r0 + 28] (u)
    r7 = [r1 + 0]
    r2 = [r4 + 8]
    r3 = [r3 + 12]
    r0 = 0
    r1 = 0
    call r3
    r0 = [r6 + 160]
    r3 = [r0 + 8]
    r6 = r7 + 512
    r0 = 0
    r2 = 32
    r7 = 32
    r1 = r6
    call r3
    r3 = [r4 + 8]
    r2 = 32
    [sp] = r7
    r0 = r5
    r1 = r6
    call fn_01e42ea0
    r0 = r6 + 2
    r1 = 30
    call fn_01e01e62
    r2 = h[r6 + 0] (u)
    r1 = r0
    r0 = -1
    if (r1 != r2) goto .L_01e44382
    r0 = 0
.L_01e44382:
    sp += 4
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e44320 */
    .byte 0x00, 0x00
#ifndef REPLACE_fn_01e44388

/* sub_01e44388 (jieli_sdk_clock_power, jieli_sdk) @ 0x01e44388 */
.globl fn_01e44388
.type fn_01e44388, @function
fn_01e44388:
    [--sp] = {rets, r15-r4}
    sp += -28
    r5 = 0
    [sp+4] = r5
    r3 = 2000000
    r3 = r0 * r3
    r4 = 9
    r4 = r3 / r4 (u)
    [sp+8] = r4
    r4 = 7
    r4 = r3 / r4 (u)
    [sp+12] = r4
    r4 = 400000
    r4 = r0 * r4
    [sp+16] = r4
    r4 = 3
    r3 = r3 / r4 (u)
    [sp+20] = r3
    r3 = 1000000
    r3 = r0 * r3
    [sp+24] = r3
    r3 = ro_01e35f94
    r15 = ro_01e35f98
    r12 = g_ram_5618
    r13 = g_ram_561c
    r11 = g_ram_561e
    if (r2 == 0) goto .L_01e44408
    r0 = b[r13 + 0] (u)
    r1 = b[r12 + 0] (u)
    r2 = b[r11 + 0] (u)
    r0 = b[r0+r3] (u)
    r3 = sp + 4
    r1 = [r3+r1<<2]
    r2 = b[r2+r15] (u)
    r0 = r1 / r0 (u)
    r2 = r0 / r2 (u)
    goto .L_01e4448e
.L_01e44408:
    r4 = g_ram_5614
    r10 = g_ram_55dc
    r14 = 0
    goto .L_01e4441e
.L_01e44418:
    r2 = sp + 4
    r5 = [r2+r14<<2]
.L_01e4441e:
    r7 = 0
    [sp] = r5
.L_01e44422:
    r2 = b[r7+r3] (u)
    r3 = r5 / r2 (u)
    r6 = 0
    r5 = 0
.L_01e4442e:
    r2 = b[r5+r15] (u)
    r2 = r3 / r2 (u)
    r8 = r2 - r1
    ifs (r8 < 0) goto .L_01e4445c
    if (r8 == 0) goto .L_01e4447a
    r9 = [r4 + 0]
    if (r9 <= r8) goto .L_01e4445c
    [r4 + 0] = r8
    b[r12 + 0] = r14
    b[r13 + 0] = r7
    b[r11 + 0] = r6
    b[r10 + 0] = r0
.L_01e4445c:
    r5 += 1
    r6 += 1
    if (r5 < 4) goto .L_01e4442e
    r7 += 1
    r5 = [sp]
    r3 = ro_01e35f94
    if (r7 < 4) goto .L_01e44422
    r14 += 1
    if (r14 <= 5) goto .L_01e44418
    goto .L_01e4448e
.L_01e4447a:
    [r4 + 0] = 0
    b[r12 + 0] = r14
    b[r13 + 0] = r7
    b[r11 + 0] = r6
    b[r10 + 0] = r0
.L_01e4448e:
    r0 = r2
    sp += 28
    {pc, r15-r4} = [sp++]
#endif /* REPLACE_fn_01e44388 */
#ifndef REPLACE_fn_01e44494

/* sub_01e44494 (jieli_sdk_clock_power, jieli_sdk) @ 0x01e44494 */
.globl fn_01e44494
.type fn_01e44494, @function
fn_01e44494:
    [--sp] = rets
    r1 = g_ram_5614
    [r1 + 0] = 4294967295
    r1 = r0
    r0 = 192
    r2 = 0
    call fn_01e44388
    r0 = g_ram_55dc
    r0 = b[r0 + 0] (u)
    r1 = 0
    r2 = 1
    {rets} = [sp++]
    goto fn_01e44388
#endif /* REPLACE_fn_01e44494 */
#ifndef REPLACE_fn_01e444b8

/* sub_01e444b8 (jieli_sdk_clock_power, jieli_sdk) @ 0x01e444b8 */
.globl fn_01e444b8
.type fn_01e444b8, @function
fn_01e444b8:
    r2 = g_ram_1710
    r1 = 0
.L_01e444c0:
    r3 = [r2 ++= 20]
    if (r3 >= r0) goto .L_01e444ce
    r1 += 1
    ifs (r1 < 6) goto .L_01e444c0
.L_01e444ce:
    r0 = 5
    if (r1 == 6) goto .L_01e444d6
    r0 = r1
.L_01e444d6:
    r1 = g_ram_5604
    b[r1 + 0] = r0
    rts
#endif /* REPLACE_fn_01e444b8 */
#ifndef REPLACE_fn_01e444e0

/* sub_01e444e0 (jieli_sdk_clock_power, jieli_sdk) @ 0x01e444e0 */
.globl fn_01e444e0
.type fn_01e444e0, @function
fn_01e444e0:
    [--sp] = {rets, r6-r4}
    r1 = g_ram_5604
    r2 = b[r1 + 0] (u)
    r1 = r2 * 20
    r3 = g_ram_170c
    r1 = [r1+r3]
    r4 = r0
    r5 = -1
    if (r1 < r4) goto .L_01e44528
    r0 = 20
    r3 += r2 * r0
    r0 = [r3 + 4]
    if (r0 < r4) goto .L_01e44528
    r0 = r1 / r4 (u)
    r6 = r0.b0 (u)
    if (r6 < 2) goto .L_01e44526
.L_01e44516:
    r5 = r6 * r4
    r0 = r5
    call fn_01e44494
    if (r5 == r0) goto .L_01e44528
    r6 += -1
    ifs (r6 >= 2) goto .L_01e44516
.L_01e44526:
    r5 = r4
.L_01e44528:
    r0 = r5
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e444e0 */
#ifndef REPLACE_fn_01e4452c

/* sub_01e4452c (jieli_sdk_clock_power, jieli_sdk) @ 0x01e4452c */
.globl fn_01e4452c
.type fn_01e4452c, @function
fn_01e4452c:
    [--sp] = {rets, r6-r4}
    sp += -88
    r1 = g_ram_5614
    [r1 + 0] = 4294967295
    r1 = r0
    r0 = 192
    r2 = 0
    r6 = 0
    call fn_01e44388
    r0 = g_ram_5618
    r0 = b[r0 + 0] (u)
    r1 = g_ram_55f8
    r2 = g_ram_561c
    r2 = b[r2 + 0] (u)
    b[r1 + 0] = r0
    r0 = g_ram_561e
    r0 = b[r0 + 0] (u)
    r1 = r2 << 2
    r2 = g_ram_55dc
    r4 = b[r2 + 0] (u)
    r0 += r1
    r1 = g_ram_55fc
    b[r1 + 0] = r0
    r5 = sp + 0
    r1 = 0
    r2 = 68
    r0 = r5
    call rom_memset
    r0 = 2000000
    r0 = r4 * r0
    r1 = 9
    r1 = r0 / r1 (u)
    [sp+4] = r1
    r1 = 7
    r1 = r0 / r1 (u)
    [sp+8] = r1
    r1 = 400000
    r1 = r4 * r1
    [sp+12] = r1
    r1 = 3
    r1 = r0 / r1 (u)
    [sp+16] = r1
    r1 = 1000000
    r1 = r4 * r1
    [sp+20] = r1
    r1 = 18
    r1 = r0 / r1 (u)
    [sp+68] = r1
    r1 = 14
    r1 = r0 / r1 (u)
    [sp+72] = r1
    r1 = 200000
    r1 = r4 * r1
    [sp+76] = r1
    r1 = 6
    r0 = r0 / r1 (u)
    [sp+80] = r0
    r0 = 500000
    r0 = r4 * r0
    [sp+84] = r0
    r0 = 96000000
    r1 = 0
.L_01e445ec:
    r2 = [r5 ++= 4]
    if (r2 == r0) goto .L_01e445fe
    r1 += 1
    r6 += 1
    if (r1 < 23) goto .L_01e445ec
    r6 = 255
.L_01e445fe:
    r0 = g_ram_5620
    b[r0 + 0] = r6
    r1 = 0
    r2 = 1
    r0 = r4
    call fn_01e44388
    sp += 88
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e4452c */
#ifndef REPLACE_fn_01e44612

/* tk5_fuel_u8_quot_loop_4612 (jieli_sdk_clock_power, jieli_sdk) @ 0x01e44612 */
.globl fn_01e44612
.type fn_01e44612, @function
fn_01e44612:
.globl tk5_fuel_u8_quot_loop_4612
.set tk5_fuel_u8_quot_loop_4612, fn_01e44612
    [--sp] = {rets, r4}
    r3 = 0
.L_01e44616:
    r4 = r3.b0 (u)
    r4 += 1
    r4 = r0 / r4 (u)
    if (r4 <= r1) goto .L_01e4462a
    r3 += 1
    r4 = r3.b0 (u)
    if (r4 <= r2) goto .L_01e44616
.L_01e4462a:
    r0 = r3.b0 (u)
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e44612 */
#ifndef REPLACE_fn_01e4462e

/* sub_01e4462e (jieli_sdk_clock_power, jieli_sdk) @ 0x01e4462e */
.globl fn_01e4462e
.type fn_01e4462e, @function
fn_01e4462e:
    [--sp] = {rets, r7-r4}
    r5 = r1
    r4 = r0
    if (r5 != 0) goto .L_01e4463a
    call fn_0200587e
.L_01e4463a:
    r0 = g_ram_5604
    r0 = b[r0 + 0] (u)
    r1 = 20
    r6 = g_ram_170c
    r6 += r0 * r1
    r1 = [r6 + 0]
    r2 = 7
    r0 = r4
    call fn_01e44612
    r0 += 1
    r4 = r4 / r0 (u)
    r0 = 1000000
    r0 = r4 / r0 (u)
    r0 = r0 * 30
    r1 = 1000
    r0 = r0 / r1 (u)
    r2 = g_ram_55ec
    r1 = [r6 + 12]
    b[r2 + 0] = r0
    r0 = g_ram_5608
    [r0 + 0] = r4
    r2 = 255
    r0 = r4
    call fn_01e44612
    r1 = g_ram_55e8
    b[r1 + 0] = r0
    r1 = r4 / r5 (u)
    r0 = r1 + 255
    r5 = 0
    if ((r1 & 255) == 0) goto .L_01e446a4
    r5 = r0
.L_01e446a4:
    r1 = [r6 + 4]
    r7 = r5.b0 (u)
    r0 = r4
    call fn_01e44612
    if (r7 > r0) goto .L_01e446b2
    r5 = r0
.L_01e446b2:
    r0 = r5.b0 (u)
    r1 = g_ram_55f0
    h[r1 + 0] = r0
    r0 += 1
    r1 = [r6 + 8]
    r4 = r4 / r0 (u)
    r0 = g_ram_560c
    [r0 + 0] = r4
    r2 = 7
    r0 = r4
    call fn_01e44612
    r1 = g_ram_55f4
    b[r1 + 0] = r0
    r0 += 1
    r0 = r4 / r0 (u)
    r1 = g_ram_5610
    [r1 + 0] = r0
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e4462e */
#ifndef REPLACE_fn_01e446ea

/* sub_01e446ea (jieli_sdk_clock_power, jieli_sdk) @ 0x01e446ea */
.globl fn_01e446ea
.type fn_01e446ea, @function
fn_01e446ea:
    [--sp] = {rets, r6-r4}
    r0 = g_ram_5600
    r2 = b[r0 + 0] (u)
    r0 = 1710230
    r1 = b[r0 + 5] (u)
    r1 = r1 & 4294967280
    if (r2 == 0) goto .L_01e44744
    r2 = g_ram_5604
    r3 = b[r2 + 0] (u)
    r3 = r3 * 3
    r4 = g_ram_16e8
    r3 = b[r3+r4] (u)
    r3 = r3 & 15
    r1 |= r3
    b[r0 + 5] = r1
    r1 = b[r0 + 6] (u)
    r3 = b[r2 + 0] (u)
    r5 = 3
    r6 = r4
    r6 += r3 * r5
    r3 = b[r6 + 1] (u)
    r3 = r3 & 15
    r1 = r1 & 240
    r1 |= r3
    b[r0 + 6] = r1
    r1 = b[r2 + 0] (u)
    r4 += r1 * r5
    r1 = r4 + 2
    goto .L_01e44754
.L_01e44744:
    b[r0 + 5] = r1
    r1 = b[r0 + 6] (u)
    r1 = r1 & 240
    b[r0 + 6] = r1
    r1 = g_ram_16fa
.L_01e44754:
    r2 = b[r0 + 0] (u)
    r1 = b[r1 + 0] (u)
    r2 = r2 & 248
    r1 = r1 & 7
    r1 |= r2
    b[r0 + 0] = r1
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e446ea */
#ifndef REPLACE_fn_01e44766

/* sub_01e44766 (jieli_sdk_clock_power, jieli_sdk) @ 0x01e44766 */
.globl fn_01e44766
.type fn_01e44766, @function
fn_01e44766:
    [--sp] = {rets, r6-r4}
    r0 = 1984268
    [r0 + 0] |= 512
    [r0 + 0] |= 1
    r5 = r0 + -18176
    r1 = [r5 + 4]
    r1 = r1 & 7
    r2 = r1 + -1
    r1 = 0
    if (r2 > 3) goto .L_01e44792
    tbb [r2]
.Ljtbl_01e4478c:
    .byte (.L_01e44790 - .Ljtbl_01e4478c) / 2
    .byte (.L_01e44796 - .Ljtbl_01e4478c) / 2
    .byte (.L_01e4479e - .Ljtbl_01e4478c) / 2
    .byte (.L_01e447a4 - .Ljtbl_01e4478c) / 2
.L_01e44790:
    r1 = 1
.L_01e44792:
    r4 = 0
    goto .L_01e447a6
.L_01e44796:
    r2 = 1
    r4 = 0
    r3 = 0
    goto .L_01e447aa
.L_01e4479e:
    r3 = 1
    r4 = 0
    goto .L_01e447a8
.L_01e447a4:
    r4 = 1
.L_01e447a6:
    r3 = 0
.L_01e447a8:
    r2 = 0
.L_01e447aa:
    r5 = [r5 + 0]
    r5 = uextra(r5, p:4, l:5)
    r5 += -1
    if (r5 > 19) goto .L_01e447da
    tbb [r5]
.Ljtbl_01e447b8:
    .byte (.L_01e447cc - .Ljtbl_01e447b8) / 2
    .byte (.L_01e447d0 - .Ljtbl_01e447b8) / 2
    .byte (.L_01e447d4 - .Ljtbl_01e447b8) / 2
    .byte (.L_01e447d8 - .Ljtbl_01e447b8) / 2
    .byte (.L_01e447da - .Ljtbl_01e447b8) / 2
    .byte (.L_01e447da - .Ljtbl_01e447b8) / 2
    .byte (.L_01e447da - .Ljtbl_01e447b8) / 2
    .byte (.L_01e447da - .Ljtbl_01e447b8) / 2
    .byte (.L_01e447da - .Ljtbl_01e447b8) / 2
    .byte (.L_01e447da - .Ljtbl_01e447b8) / 2
    .byte (.L_01e447da - .Ljtbl_01e447b8) / 2
    .byte (.L_01e447da - .Ljtbl_01e447b8) / 2
    .byte (.L_01e447da - .Ljtbl_01e447b8) / 2
    .byte (.L_01e447da - .Ljtbl_01e447b8) / 2
    .byte (.L_01e447da - .Ljtbl_01e447b8) / 2
    .byte (.L_01e447da - .Ljtbl_01e447b8) / 2
    .byte (.L_01e447cc - .Ljtbl_01e447b8) / 2
    .byte (.L_01e447d0 - .Ljtbl_01e447b8) / 2
    .byte (.L_01e447d4 - .Ljtbl_01e447b8) / 2
    .byte (.L_01e447d8 - .Ljtbl_01e447b8) / 2
.L_01e447cc:
    r1 = 1
    goto .L_01e447da
.L_01e447d0:
    r2 = 1
    goto .L_01e447da
.L_01e447d4:
    r3 = 1
    goto .L_01e447da
.L_01e447d8:
    r4 = 1
.L_01e447da:
    r5 = [r0 + 0]
    r5 &= 4294967293
    r5 <= insert(r4, p:1, l:1)
    [r0 + 0] = r5
    r4 = [r0 + 0]
    r4 &= 4294967291
    r4 <= insert(r3, p:2, l:1)
    [r0 + 0] = r4
    r3 = [r0 + 0]
    r3 &= 4294967287
    r3 <= insert(r2, p:3, l:1)
    [r0 + 0] = r3
    r2 = [r0 + 0]
    r2 &= 4294967279
    r2 <= insert(r1, p:4, l:1)
    [r0 + 0] = r2
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e44766 */
#ifndef REPLACE_fn_01e44804

/* sub_01e44804 (jieli_sdk_clock_power, jieli_sdk) @ 0x01e44804 */
.globl fn_01e44804
.type fn_01e44804, @function
fn_01e44804:
    [--sp] = rets
    r0 = g_ram_55ec
    r1 = b[r0 + 0] (u)
    r0 = g_ram_55e8
    r0 = b[r0 + 0] (u)
    call fn_0200609c
    r0 = 1966088
    r1 = [r0 + 0]
    r2 = g_ram_55f0
    r2 = h[r2 + 0] (u)
    r1 <= insert(r2, p:0, l:8)
    [r0 + 0] = r1
    r1 = [r0 + 0]
    r2 = g_ram_55f4
    r2 = b[r2 + 0] (u)
    r1 = r1 & 4294965503
    r2 = r2 & 7
    r1 <= insert(r2, p:8, l:3)
    [r0 + 0] = r1
    pc = [sp++]
#endif /* REPLACE_fn_01e44804 */
#ifndef REPLACE_fn_01e4484a

/* sub_01e4484a (jieli_sdk_clock_power, jieli_sdk) @ 0x01e4484a */
.globl fn_01e4484a
.type fn_01e4484a, @function
fn_01e4484a:
    [--sp] = {rets, r8-r4}
    r1 = ro_01e377f2
    call rom_strcmp
    if (r0 != 0) goto .L_01e44924
    r8 = g_ram_5624
    r0 = b[r8 + 0] (u)
    if (r0 != 0) goto .L_01e44924
    r6 = ro_01e3a1b0
    r7 = ro_01e3a180
    if (r7 >= r6) goto .L_01e44880
    r4 = r7
.L_01e44876:
    r0 = [r4 ++= 8]
    call r0
    if (r4 < r6) goto .L_01e44876
.L_01e44880:
    r5 = g_ram_55e4
    r0 = [r5 + 0]
    if (r0 == 0) goto .L_01e44910
    r0 = 48000000
    call fn_01e44494
    r4 = r0
    if (r4 == -1) goto .L_01e44910
    call fn_01e444b8
    r0 = r4
    call fn_01e444e0
    [r5 + 0] = r0
    if (r0 == -1) goto .L_01e44910
    call fn_01e4452c
    [r5 + 0] = r0
    if (r0 == -1) goto .L_01e44910
    r1 = r4
    call fn_01e4462e
    call fn_02005860
    csync
    r4 = 1966092
    r0 = [r4 + 0]
    r0 = r0 & 4294967283
    [r4 + 0] = r0
    r0 = [r4 + 4]
    r0 = r0 & 4294965503
    r0 = r0 | 768
    [r4 + 4] = r0
    csync
    call fn_01e446ea
    r0 = [r5 + 0]
    if (r0 == -1) goto .L_01e448fc
    r0 = [r4 + 4]
    r1 = g_ram_55f8
    r1 = b[r1 + 0] (u)
    r0 <= insert(r1, p:0, l:3)
    [r4 + 4] = r0
    r0 = [r4 + 4]
    r1 = g_ram_55fc
    r1 = b[r1 + 0] (u)
    r0 <= insert(r1, p:4, l:4)
    [r4 + 4] = r0
    call fn_01e44766
.L_01e448fc:
    call fn_01e44804
    r0 = [r4 + 4]
    r0 = r0 & 4294965503
    r0 = r0 | 1536
    [r4 + 4] = r0
    csync
    call fn_02005864
.L_01e44910:
    if (r7 >= r6) goto .L_01e4491e
.L_01e44914:
    r0 = [r7 + 4]
    call r0
    r7 += 8
    if (r7 < r6) goto .L_01e44914
.L_01e4491e:
    r0 = 1
    b[r8 + 0] = r0
.L_01e44924:
    {pc, r8-r4} = [sp++]
#endif /* REPLACE_fn_01e4484a */
#ifndef REPLACE_fn_01e44926

/* sub_01e44926 (jieli_sdk_clock_power, jieli_sdk) @ 0x01e44926 */
.globl fn_01e44926
.type fn_01e44926, @function
fn_01e44926:
    r0 = g_ram_5600
    r1 = 1
    b[r0 + 0] = r1
    rts
#endif /* REPLACE_fn_01e44926 */
#ifndef REPLACE_fn_01e44932

/* sub_01e44932 (jieli_sdk_clock_power, jieli_sdk) @ 0x01e44932 */
.globl fn_01e44932
.type fn_01e44932, @function
fn_01e44932:
    [--sp] = {rets, r6-r4}
    r0 = 2032128
    r0 = [r0 + 0]
    r0 = r0 >> 8
    r1 = r0 + 7
    r0 = uextra(r1, p:1, l:3)
    r0 <= insert(r1, p:3, l:25)
    r1 = sextra(r0, p:0, l:4)
    ifs (r1 < 0) goto .L_01e44978
    r0 = r0 & 15
    r1 = 1
    r0 = r1 << r0
    if ((r0 & 225) == 0) goto .L_01e44978
    r0 = 0
    r1 = g_ram_170c
    r2 = 50000000
.L_01e4496e:
    r3 = r0 + r1
    r0 += 20
    [r3 + 12] = r2
    if (r0 != 120) goto .L_01e4496e
.L_01e44978:
    r0 = g_ram_55d8
    [r0 + 0] = 0
    r5 = 1966092
    r0 = [r5 + 0]
    r0 = r0 & 4294967281
    [r5 + 0] = r0
    r0 = g_ram_55e0
    r1 = 1
    b[r0 + 0] = r1
    r0 = 24000000
    call fn_01e44494
    r4 = r0
    r6 = g_ram_55e4
    if (r4 == -1) goto .L_01e449c6
    call fn_01e444b8
    r0 = r4
    call fn_01e444e0
    [r6 + 0] = r0
    if (r0 == -1) goto .L_01e449c6
    call fn_01e4452c
    [r6 + 0] = r0
    if (r0 == -1) goto .L_01e449c6
    r1 = r4
    call fn_01e4462e
.L_01e449c6:
    call fn_02005860
    csync
    r0 = [r5 + 0]
    r0 = r0 & 4294967283
    [r5 + 0] = r0
    [r5 + 0] |= 1
    r0 = 100
    call fn_020058a2
    r0 = [r5 + 4]
    r0 = r0 & 4294965503
    r0 = r0 | 768
    [r5 + 4] = r0
    csync
    call fn_01e446ea
    r4 = r5 + 18164
    r0 = [r4 + 16]
    r0 = r0 & 4294967199
    [r4 + 16] = r0
    r0 = [r4 + 0]
    r0 = r0 & 4294967271
    r0 |= 8
    [r4 + 0] = r0
    r0 = [r4 + 0]
    r0 = r0 & 4294967071
    r0 = r0 | 160
    [r4 + 0] = r0
    r0 = [r4 + 0]
    r0 = r0 & 4294965503
    r0 |= 512
    [r4 + 0] = r0
    r0 = [r4 + 0]
    r0 &= 4293918719
    [r4 + 0] = r0
    r0 = [r4 + 0]
    r0 = r0 & 4294852607
    r0 |= 65536
    [r4 + 0] = r0
    r0 = [r4 + 0]
    r0 = r0 & 4294049791
    r0 |= 524288
    [r4 + 0] = r0
    r0 = [r4 + 0]
    r0 = r0 & 4294952959
    r0 = r0 | 6144
    [r4 + 0] = r0
    r0 = [r4 + 0]
    r0 &= 4294967294
    [r4 + 0] = r0
    r0 = [r4 + 0]
    r0 &= 4294967293
    [r4 + 0] = r0
    r0 = [r4 + 4]
    r0 = r0 & 4294964223
    r0 |= 2048
    [r4 + 4] = r0
    r0 = [r4 + 4]
    r0 = r0 & 4294967168
    [r4 + 4] = r0
    r0 = [r4 + 8]
    r1 = g_ram_55dc
    r1 = b[r1 + 0] (u)
    r2 = 12
    r1 = r1 / r2 (u)
    r1 = r1 + 4094
    r0 <= insert(r1, p:0, l:12)
    [r4 + 8] = r0
    r0 = [r6 + 0]
    if (r0 == -1) goto .L_01e44ac4
    r0 = [r5 + 4]
    r1 = g_ram_55f8
    r1 = b[r1 + 0] (u)
    r0 <= insert(r1, p:0, l:3)
    [r5 + 4] = r0
    r0 = [r5 + 4]
    r1 = g_ram_55fc
    r1 = b[r1 + 0] (u)
    r0 <= insert(r1, p:4, l:4)
    [r5 + 4] = r0
    r0 = [r5 + 0]
    r0 &= 4294966271
    [r5 + 0] = r0
    r0 = [r5 + 0]
    r0 &= 4294966783
    [r5 + 0] = r0
    r0 = [r5 + 0]
    r1 = g_ram_5620
    r1 = b[r1 + 0] (u)
    r2 = -497
    r0 &= r2
    r1 = r1 & 31
    r0 <= insert(r1, p:4, l:5)
    [r5 + 0] = r0
.L_01e44ac4:
    call fn_01e44766
    [r4 + 0] |= 1
    r0 = 1
    call fn_020058a2
    [r4 + 0] |= 2
    r0 = 20
    call fn_020058a2
    call fn_01e44804
    r0 = [r5 + 4]
    r0 = r0 & 4294965503
    r0 = r0 | 1536
    [r5 + 4] = r0
    csync
    call fn_02005864
    r0 = [r5 + 8]
    r0 = r0 & 4294966527
    [r5 + 8] = r0
    r0 = [r5 + 8]
    r0 = r0 & 4294964223
    [r5 + 8] = r0
    r0 = [r5 + 4]
    r0 &= 4294965247
    [r5 + 4] = r0
    r0 = 1710103
    r1 = b[r0 + 0] (u)
    r1 &= 4294967294
    b[r0 + 0] = r1
    r0 = r4 + 3348
    [r0 + 0] |= 15
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e44932 */
    .byte 0x00, 0x00
