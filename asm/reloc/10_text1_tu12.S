/* Phase 1 relocatable text1 TU 12 */
.section .text1.tu_12, "ax", @progbits
#ifndef REPLACE_fn_01e2fbce

/* tk5_fatfs_pkt14_build_call (jieli_sdk_ble, jieli_sdk) @ 0x01e2fbce */
.globl fn_01e2fbce
.type fn_01e2fbce, @function
fn_01e2fbce:
.globl tk5_fatfs_pkt14_build_call
.set tk5_fatfs_pkt14_build_call, fn_01e2fbce
    [--sp] = {rets, r7-r4}
    sp += -12
    r2 = g_ram_1104
    r2 = [r2 + 0]
    r4 = r1
    r5 = r0
    r1 = r2 + 396
    r0 = sp + 0
    call fn_01e2d414
    goto .L_01e2fc00
.L_01e2fbea:
    r6 = sp + 0
    r0 = r6
    call fn_01e2bfee
    r7 = [r0 + 4]
    r0 = 4
    r1 = 0
    r2 = r5
    r3 = r4
    call r7
    r0 = r6
.L_01e2fc00:
    call fn_01e2bfd2
    if (r0 != 0) goto .L_01e2fbea
    sp += 12
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e2fbce */
#ifndef REPLACE_fn_01e2fc0a

/* sub_01e2fc0a (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2fc0a */
.globl fn_01e2fc0a
.type fn_01e2fc0a, @function
fn_01e2fc0a:
    [--sp] = {rets, r5, r4}
    sp += -16
    r4 = r2
    r2 = r1
    b[sp] = r0
    r0 = 14
    b[sp+1] = r0
    r5 = sp + 0
    r1 = 2
    r0 = r5
    call fn_01e2c5c6
    b[sp+4] = r4
    r1 = r5 + 5
    r0 = r3
    call fn_01e2e9bc
    r1 = 16
    r0 = r5
    call fn_01e2fbce
    sp += 16
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e2fc0a */
#ifndef REPLACE_fn_01e2fc3c

/* sub_01e2fc3c (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2fc3c */
.globl fn_01e2fc3c
.type fn_01e2fc3c, @function
fn_01e2fc3c:
    [--sp] = {rets, r9-r4}
    sp += -32
    r8 = r3
    r9 = r2
    r7 = r1
    r5 = r0
    r4 = [sp+60]
    r1 = sp + 20
    r6 = sp + 26
    r3 = 0
    r0 = r4
    r2 = r6
    call fn_01e2f6e2
    b[sp+1] = r5
    r0 = 17
    b[sp+2] = r0
    r5 = sp + 1
    r1 = 2
    r0 = r5
    r2 = r7
    call fn_01e2c5c6
    b[sp+5] = r9
    r1 = r5 + 5
    r0 = r8
    call fn_01e2e9bc
    r0 = [sp+20]
    b[sp+12] = r0
    r1 = r5 + 12
    r0 = r6
    call fn_01e2e9bc
    b[sp+19] = r4
    r1 = 19
    r0 = r5
    call fn_01e2fbce
    sp += 32
    {pc, r9-r4} = [sp++]
#endif /* REPLACE_fn_01e2fc3c */
#ifndef REPLACE_fn_01e2fc96

/* sub_01e2fc96 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2fc96 */
.globl fn_01e2fc96
.type fn_01e2fc96, @function
fn_01e2fc96:
    [--sp] = {rets, r9-r4}
    sp += -28
    r8 = g_ram_1104
    r1 = [r8 + 0]
    r2 = r1 + 340
    r7 = [r2 + 16]
    r3 = [r2 + 20]
    r9 = [r2 + 0]
    r4 = 0
    [r2 + 20] = r4
    [r2 + 16] = r4
    [r2 + 0] = 4294967295
    r6 = r0
    if (r3 != 2) goto .L_01e2fd3e
    r4 = h[r7 + 0] (u)
    if (r6 == 1) goto .L_01e2fce0
    if (r6 != 0) goto .L_01e2fd3e
    [r7 + 16] = 3
    [r7 + 48] = r9
    r0 = b[r7 + 2] (u)
    if (r0 == 0) goto .L_01e2fcf4
    r0 = [r7 + 12]
    if (r0 != 38) goto .L_01e2fd48
    [r7 + 12] = 37
    goto .L_01e2fd48
.L_01e2fce0:
    [r7 + 16] = 4
    r0 = b[r7 + 2] (u)
    if (r0 == 0) goto .L_01e2fd26
    r0 = [r7 + 12]
    if (r0 != 38) goto .L_01e2fd62
    [r7 + 12] = 39
    goto .L_01e2fd62
.L_01e2fcf4:
    r0 = b[r7 + 4] (u)
    if (r0 != 0) goto .L_01e2fcfc
    r0 = b[r7 + 3] (u)
    if (r0 == 0) goto .L_01e2fd48
.L_01e2fcfc:
    r5 = 0
    b[r7 + 3] = r5
    b[r7 + 4] = r5
    [sp+8] = r5
    [sp+4] = r5
    r3 = sp + 12
    r1 = 0
    r2 = 0
    [sp] = r5
    r0 = r9
    call fn_01e2f742
.L_01e2fd14:
    r0 = sp + 12
    r0 = b[r0+r5] (u)
    if (r0 != 0) goto .L_01e2fd3a
    r5 += 1
    ifs (r5 <= 15) goto .L_01e2fd14
    r0 = 56
    goto .L_01e2fd3c
.L_01e2fd26:
    r0 = b[r7 + 4] (u)
    if (r0 != 0) goto .L_01e2fd2e
    r0 = b[r7 + 3] (u)
    if (r0 == 0) goto .L_01e2fd62
.L_01e2fd2e:
    r0 = 0
    b[r7 + 3] = r0
    b[r7 + 4] = r0
    [r7 + 12] = 56
    goto .L_01e2fd62
.L_01e2fd3a:
    r0 = 53
.L_01e2fd3c:
    [r7 + 12] = r0
.L_01e2fd3e:
    if (r6 == 1) goto .L_01e2fd5e
    if (r6 != 0) goto .L_01e2fd70
    r1 = [r8 + 0]
.L_01e2fd48:
    r2 = b[r1 + 348] (u)
    r5 = r9.l (u)
    r3 = r1 + 349
    r0 = 218
    [sp] = r5
    r1 = r4
    call fn_01e2fc3c
    goto .L_01e2fd70
.L_01e2fd5e:
    r1 = [r8 + 0]
.L_01e2fd62:
    r2 = b[r1 + 348] (u)
    r3 = r1 + 349
    r0 = 217
    r1 = r4
    call fn_01e2fc0a
.L_01e2fd70:
    sp += 28
    {pc, r9-r4} = [sp++]
#endif /* REPLACE_fn_01e2fc96 */
#ifndef REPLACE_fn_01e2fd74

/* tk5_fatfs_pkt_sp_fill14 (jieli_sdk_ble, jieli_sdk) @ 0x01e2fd74 */
.globl fn_01e2fd74
.type fn_01e2fd74, @function
fn_01e2fd74:
.globl tk5_fatfs_pkt_sp_fill14
.set tk5_fatfs_pkt_sp_fill14, fn_01e2fd74
    [--sp] = {rets, r6-r4}
    sp += -16
    r4 = r3
    r3 = r2
    r5 = r1
    r2 = r0
    r0 = 3807
    h[sp] = r0
    r6 = sp + 0
    r1 = 2
    r0 = r6
    call fn_01e2c5c6
    b[sp+4] = r5
    r1 = r6 + 5
    r0 = r3
    call fn_01e2e9bc
    r1 = 11
    r0 = r6
    r2 = r4
    call fn_01e2c590
    r1 = 16
    call fn_01e2fbce
    sp += 16
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e2fd74 */
#ifndef REPLACE_fn_01e2fdb0

/* sub_01e2fdb0 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2fdb0 */
.globl fn_01e2fdb0
.type fn_01e2fdb0, @function
fn_01e2fdb0:
    [--sp] = {rets, r9-r4}
    r4 = r0
    r5 = g_ram_1104
    r6 = [r5 + 0]
    r0 = b[r4 + 5] (u)
    r7 = r6 + 296
    b[r7 + 2] = r0
    r9 = r4 + 6
    r0 = r7 + 3
    r2 = 6
    r1 = r9
    call rom_memcpy
    r3 = [r7 + 108]
    if (r3 == 0) goto .L_01e2fde4
    r0 = b[r4 + 5] (u)
    r2 = r6 + 32
    r1 = r9
    call r3
    r6 = [r5 + 0]
    r8 = r0
    goto .L_01e2fde6
.L_01e2fde4:
    r8 = 0
.L_01e2fde6:
    r1 = b[r4 + 2] (u)
    r0 = h[r4 + 0] (u)
    r5 = r6 + 64
    r7 = r6 + 310
    if (r1 == 0) goto .L_01e2fe18
    r1 = r5 + 80
    r2 = r5 + 87
    call fn_01e2ea66
    r0 = b[r4 + 5] (u)
    b[r6 + 143] = r0
    r0 = r5 + 81
    r2 = 6
    r1 = r9
    call rom_memcpy
    r0 = r7 + 2
    r1 = r5 + 8
    goto .L_01e2fe52
.L_01e2fe18:
    r1 = r5 + 79
    r2 = r5 + 81
    call fn_01e2ea66
    r0 = b[r4 + 5] (u)
    b[r6 + 144] = r0
    r0 = r5 + 87
    r2 = 6
    r1 = r9
    call rom_memcpy
    r3 = b[r4 + 2] (u)
    r2 = r7 + 2
    r0 = r7 + 3
    r1 = r0
    if (r3 == 0) goto .L_01e2fe42
    r1 = r2
.L_01e2fe42:
    r1 = b[r1 + 0] (u)
    r1 = r1 & 1
    r1 = r1 | 6
    b[r5 + 6] = r1
    b[r5 + 7] = r1
    r1 = r5 + 1
.L_01e2fe52:
    r3 = h[r7 + 4] (u)
    r4 = b[r4 + 2] (u)
    r2 = r3 >> 4
    if (r4 == 0) goto .L_01e2fe5c
    r2 = r3
.L_01e2fe5c:
    r0 = b[r0 + 0] (u)
    r2 = r2 & 15
    b[r1 + 1] = r2
    b[r1 + 2] = r8
    b[r1 + 3] = r0
    r0 = b[r7 + 0] (u)
    b[r1 + 4] = r0
    {pc, r9-r4} = [sp++]
#endif /* REPLACE_fn_01e2fdb0 */
#ifndef REPLACE_fn_01e2fe70

/* sub_01e2fe70 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2fe70 */
.globl fn_01e2fe70
.type fn_01e2fe70, @function
fn_01e2fe70:
    [--sp] = {rets, r8-r4}
    r4 = r0
    r0 = g_ram_1104
    r1 = b[r4 + 2] (u)
    r5 = [r0 + 0]
    if (r1 == 0) goto .L_01e2fe8a
    r0 = r5 + 71
    r1 = r5 + 65
    goto .L_01e2fe92
.L_01e2fe8a:
    r0 = r5 + 77
    r1 = r5 + 72
.L_01e2fe92:
    r1 = b[r1 + 4] (u)
    r7 = r5 + 308
    r2 = b[r7 + 3] (u)
    if (r2 <= r1) goto .L_01e2fea4
    r0 = 0
    b[r4 + 21] = r0
    goto .L_01e2fecc
.L_01e2fea4:
    r2 = b[r7 + 2] (u)
    r8 = b[r0 + 0] (u)
    if (r2 > r1) goto .L_01e2feb0
    r1 = r2
.L_01e2feb0:
    b[r4 + 21] = r1
    if (r1 == 0) goto .L_01e2fecc
    r0 = 0
    [r5 + 28] = r0
    r6 = r5 + 48
    b[r6 + 0] = r0
    r0 = b[r6 + 19] (u)
    if (r0 == 0) goto .L_01e2fed0
    r0 = b[r6 + 26] (u)
    if (r0 == 0) goto .L_01e2fed0
    [r5 + 28] = 5
    goto .L_01e2ff50
.L_01e2fecc:
    r0 = 6
    {pc, r8-r4} = [sp++]
.L_01e2fed0:
    r0 = b[r6 + 20] (u)
    if ((r0 & 4) != 0) goto .L_01e2fedc
    r0 = b[r6 + 27] (u)
    if ((r0 & 4) == 0) goto .L_01e2ff56
.L_01e2fedc:
    r0 = r5 + 32
    r1 = 0
    r2 = 16
    call rom_memset
    r0 = b[r6 + 18] (u)
    if (r0 > 4) goto .L_01e2ff56
    r1 = b[r6 + 25] (u)
    if (r1 <= 4) goto .L_01e2ff30
    goto .L_01e2ff56
.globl L_code_01e2fef6
L_code_01e2fef6:
.L_01e2fef6:
    r0 = 3
    if ((r1 & 1) == 0) goto .L_01e2ff2e
    r0 = 0
    r1 = r8 & 1
    r1 = 0 - r1
    r1 = r1 & 3
    r2 = r1 | 12
    b[r5 + 25] = r0
    if ((r8 & 2) == 0) goto .L_01e2ff16
    r1 = r2
.L_01e2ff16:
    r2 = r8 << 2
    r2 = r2 & 16
    r1 |= r2
    b[r5 + 23] = r1
    b[r5 + 24] = r1
    r1 = b[r4 + 20] (u)
    r1 = r1 & 15
    r1 |= 16
    b[r4 + 20] = r1
.L_01e2ff2e:
    {pc, r8-r4} = [sp++]
.L_01e2ff30:
    r0 = r0 << 2
    r2 = 20
    r0 += r1 * r2
    r1 = emb_01e2f888
    r0 = [r0+r1]
    [r5 + 28] = r0
    if (r0 > 5) goto .L_01e2ff60
    tbb [r0]
.Ljtbl_01e2ff4a:
    .byte (.L_01e2ff56 - .Ljtbl_01e2ff4a) / 2
    .byte (.L_01e2ff5a - .Ljtbl_01e2ff4a) / 2
    .byte (.L_01e2ff5a - .Ljtbl_01e2ff4a) / 2
    .byte (.L_01e2ff5a - .Ljtbl_01e2ff4a) / 2
    .byte (fn_01e2ff64 - .Ljtbl_01e2ff4a) / 2
    .byte (.L_01e2ff50 - .Ljtbl_01e2ff4a) / 2
.L_01e2ff50:
    r0 = b[r7 + 1] (u)
    r1 = r0 >> 1
    goto .L_01e2fef6
.L_01e2ff56:
    r1 = b[r7 + 1] (u)
    goto .L_01e2fef6
.L_01e2ff5a:
    r0 = b[r7 + 1] (u)
    r1 = r0 >> 2
    goto .L_01e2fef6
.L_01e2ff60:
    r0 = 3
    {pc, r8-r4} = [sp++]
#endif /* REPLACE_fn_01e2fe70 */
#ifndef REPLACE_fn_01e2ff64

/* sub_01e2ff64 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2ff64 */
.globl fn_01e2ff64
.type fn_01e2ff64, @function
fn_01e2ff64:
    r0 = b[r7 + 1] (u)
    r1 = r0 >> 3
    goto L_code_01e2fef6
#endif /* REPLACE_fn_01e2ff64 */
#ifndef REPLACE_fn_01e2ff6a

/* sub_01e2ff6a (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2ff6a */
.globl fn_01e2ff6a
.type fn_01e2ff6a, @function
fn_01e2ff6a:
    [--sp] = {rets, r4}
    r4 = g_ram_1104
    r0 = [r4 + 0]
    r0 = [r0 + 4]
    if (r0 == 0) goto .L_01e2ff82
    call fn_01e2e50c
    r0 = [r4 + 0]
    [r0 + 4] = 0
.L_01e2ff82:
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e2ff6a */
#ifndef REPLACE_fn_01e2ff84

/* sub_01e2ff84 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2ff84 */
.globl fn_01e2ff84
.type fn_01e2ff84, @function
fn_01e2ff84:
    [--sp] = {rets, r4}
    r4 = r0
    call fn_01e2ff6a
    r0 = g_ram_1104
    r0 = [r0 + 0]
    r1 = 0
    [r0 + 4] = r1
    [r0 + 0] = r1
    [r0 + 8] = 30
    r1 = fn_01e31062
    [r0 + 12] = r1
    [r0 + 16] = r4
    r1 = 131
    {rets, r4} = [sp++]
    goto fn_01e2eab4
#endif /* REPLACE_fn_01e2ff84 */
#ifndef REPLACE_fn_01e2ffae

/* sub_01e2ffae (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2ffae */
.globl fn_01e2ffae
.type fn_01e2ffae, @function
fn_01e2ffae:
    [--sp] = {rets, r4}
    r4 = g_ram_1104
    r1 = [r4 + 0]
    r1 = h[r1 + 400] (u)
    if (r1 != r0) goto .L_01e2ffce
    call fn_01e2ff6a
    r0 = [r4 + 0]
    r1 = 65535
    h[r0 + 400] = r1
.L_01e2ffce:
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e2ffae */
#ifndef REPLACE_fn_01e2ffd0

/* sub_01e2ffd0 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2ffd0 */
.globl fn_01e2ffd0
.type fn_01e2ffd0, @function
fn_01e2ffd0:
    [--sp] = {rets, r5, r4}
    sp += -16
    r4 = r2
    r2 = r1
    b[sp] = r0
    r0 = 14
    b[sp+1] = r0
    r5 = sp + 0
    r1 = 2
    r0 = r5
    call fn_01e2c5c6
    b[sp+4] = r4
    r1 = r5 + 5
    r0 = r3
    call fn_01e2e9bc
    r2 = [sp+28]
    r1 = 11
    r0 = r5
    call fn_01e2c590
    r1 = 16
    call fn_01e2fbce
    sp += 16
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e2ffd0 */
#ifndef REPLACE_fn_01e3000a

/* sub_01e3000a (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e3000a */
.globl fn_01e3000a
.type fn_01e3000a, @function
fn_01e3000a:
    [--sp] = {rets, r6-r4}
    sp += -4
    r1 = g_ram_1104
    r1 = [r1 + 0]
    r2 = 0
    b[r1 + 21] = r2
    r2 = [r1 + 28]
    r4 = r0
    if (r2 > 4) goto .L_01e300a6
    tbb [r2]
.Ljtbl_01e30024:
    .byte (.L_01e3002a - .Ljtbl_01e30024) / 2
    .byte (.L_01e30038 - .Ljtbl_01e30024) / 2
    .byte (.L_01e30042 - .Ljtbl_01e30024) / 2
    .byte (.L_01e30064 - .Ljtbl_01e30024) / 2
    .byte (.L_01e30074 - .Ljtbl_01e30024) / 2
    .byte 0x00 /* tbb align pad */
.L_01e3002a:
    r0 = 1
    b[r1 + 21] = r0
    r2 = b[r4 + 5] (u)
    r1 = h[r4 ++= 6] (u)
    r0 = 208
    goto .L_01e30070
.L_01e30038:
    r5 = b[r4 + 5] (u)
    r0 = b[r4 + 2] (u)
    r6 = h[r4 + 0] (u)
    if (r0 != 0) goto .L_01e30098
    goto .L_01e3004a
.L_01e30042:
    r5 = b[r4 + 5] (u)
    r0 = b[r4 + 2] (u)
    r6 = h[r4 + 0] (u)
    if (r0 == 0) goto .L_01e30098
.L_01e3004a:
    r0 = r1 + 32
    r1 = 12
    call fn_01e2eaf0
    r1 = r0
    r3 = r4 + 6
    r0 = 210
    [sp] = r1
    r1 = r6
    r2 = r5
    call fn_01e2ffd0
    goto .L_01e300a6
.L_01e30064:
    r0 = 1
    b[r1 + 21] = r0
    r2 = b[r4 + 5] (u)
    r1 = h[r4 ++= 6] (u)
    r0 = 212
.L_01e30070:
    r3 = r4
    goto .L_01e300a4
.L_01e30074:
    r0 = 1
    b[r1 + 21] = r0
    r5 = b[r4 + 5] (u)
    r6 = h[r4 ++= 6] (u)
    r0 = r1 + 32
    r1 = 12
    call fn_01e2eaf0
    r1 = r0
    r0 = 214
    [sp] = r1
    r1 = r6
    r2 = r5
    r3 = r4
    call fn_01e2ffd0
    goto .L_01e300a6
.L_01e30098:
    r0 = 1
    b[r1 + 21] = r0
    r3 = r4 + 6
    r0 = 212
    r1 = r6
    r2 = r5
.L_01e300a4:
    call fn_01e2fc0a
.L_01e300a6:
    sp += 4
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e3000a */
#ifndef REPLACE_fn_01e300aa

/* sub_01e300aa (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e300aa */
.globl fn_01e300aa
.type fn_01e300aa, @function
fn_01e300aa:
    [--sp] = {rets, r6-r4}
    sp += -16
    r5 = r3
    r6 = r1
    r4 = r0
    r1 = sp + 0
    r0 = r2
    call fn_01e2eb08
    r1 += 7
    r0 = r6
    call fn_01e2eb08
    r1 = [sp+32]
    r0 = [sp+36]
    b[sp+14] = r1
    b[sp+15] = r5
    r1 = 0
.L_01e300d2:
    r2 = b[r4+r1] (u)
    r3 = sp + 0
    r3 = b[r3+r1] (u)
    r2 ^= r3
    b[r0+r1] = r2
    r1 += 1
    if (r1 != 16) goto .L_01e300d2
    sp += 16
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e300aa */
#ifndef REPLACE_fn_01e300ec

/* sub_01e300ec (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e300ec */
.globl fn_01e300ec
.type fn_01e300ec, @function
fn_01e300ec:
    r1 = 6
    if ((r0 & 255) == 0) goto .L_01e300f6
    r1 = 5
.L_01e300f6:
    r0 = g_ram_1104
    r0 = [r0 + 0]
    r1 += r0
    r1 = b[r1 + 72] (u)
    r2 = r1 & 1
    r2 = 0 - r2
    r2 = r2 & 3
    r3 = r2 | 12
    if ((r1 & 2) == 0) goto .L_01e3011a
    r2 = r3
.L_01e3011a:
    r3 = b[r0 + 25] (u)
    r0 = r1 << 2
    r0 = r0 & 16
    r1 = r2 | r0
    r0 = 1
    if (r1 == r3) goto .L_01e3012e
    r0 = 0
.L_01e3012e:
    rts
#endif /* REPLACE_fn_01e300ec */
#ifndef REPLACE_fn_01e30130

/* sub_01e30130 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e30130 */
.globl fn_01e30130
.type fn_01e30130, @function
fn_01e30130:
    [--sp] = {rets, r8-r4}
    sp += -60
    r7 = g_ram_1104
    r4 = [r7 + 0]
    r1 = b[r4 + 25] (u)
    r8 = r0
    if ((r1 & 4) == 0) goto .L_01e30176
    call fn_01e2f6cc
    ifs (r0 < 1) goto .L_01e30176
    r5 = 0
.L_01e3014e:
    r1 = sp + 32
    r2 = sp + 38
    r6 = sp + 44
    r0 = r5
    r3 = r6
    call fn_01e2f6e2
    r4 = [r7 + 0]
    r1 = r4 + 266
    r2 = 16
    r0 = r6
    call rom_memcmp
    if (r0 == 0) goto .L_01e301c8
    r5 += 1
    call fn_01e2f6cc
    ifs (r5 < r0) goto .L_01e3014e
.L_01e30176:
    r5 = -1
.L_01e30178:
    r0 = b[r4 + 298] (u)
    if (r0 == 0) goto .L_01e30192
.globl L_code_01e3017e
L_code_01e3017e:
.L_01e3017e:
    r1 = r4 + 299
    r2 = r4 + 266
    call fn_01e2f7c2
    r5 = r0
    ifs (r5 >= 0) goto .L_01e301d8
    goto .L_01e30256
.L_01e30192:
    call fn_01e2f6cc
    ifs (r0 < 1) goto .L_01e301ce
    r6 = 0
.L_01e3019c:
    r1 = sp + 20
    r2 = sp + 26
    r3 = 0
    r0 = r6
    call fn_01e2f6e2
    r0 = [sp+20]
    if (r0 != 0) goto .L_01e301bc
    r0 = [r7 + 0]
    r1 = r0 + 299
    r0 = sp + 26
    r2 = 6
    call rom_memcmp
    if (r0 == 0) goto .L_01e301d2
.L_01e301bc:
    r6 += 1
    call fn_01e2f6cc
    ifs (r6 < r0) goto .L_01e3019c
    goto .L_01e301d4
.L_01e301c8:
    ifs (r5 > -1) goto .L_01e301d8
    goto .L_01e30178
.L_01e301ce:
    r0 = 0
    goto .L_01e3017e
.L_01e301d2:
    r5 = r6
.L_01e301d4:
    ifs (r5 <= -1) goto fn_01e3025e
.L_01e301d8:
    r0 = [r7 + 0]
    r1 = h[r8 + 0] (u)
    r2 = b[r0 + 298] (u)
    r4 = r5.l (u)
    r3 = r0 + 299
    r0 = 222
    [sp] = r4
    call fn_01e2fc3c
    r0 = [r7 + 0]
    r1 = b[r0 + 48] (u)
    if (r1 == 0) goto .L_01e30220
    r1 = 0
    [sp+16] = r1
    [sp+12] = r1
    r2 = [r8 + 32]
    r1 = 1
    if (r2 == 3) goto .L_01e30208
    r1 = 0
.L_01e30208:
    r4 = b[r8 + 21] (u)
    r2 = b[r8 + 20] (u)
    [sp+8] = r1
    r1 = r2 >> 4
    [sp+4] = r1
    r3 = r0 + 157
    r2 = sp + 12
    r1 = 0
    goto .L_01e3024e
.L_01e30220:
    r1 = b[r0 + 25] (u)
    r1 = r1 & 3
    if (r1 != 3) goto .L_01e30256
    r1 = [r8 + 32]
    r2 = 1
    if (r1 == 3) goto .L_01e30236
    r2 = 0
.L_01e30236:
    r0 = r0 + 240
    r1 = h[r0 + 0] (u)
    r4 = b[r8 + 21] (u)
    r3 = b[r8 + 20] (u)
    [sp+8] = r2
    r2 = r3 >> 4
    [sp+4] = r2
    r2 = r0 + 2
    r3 = r0 + 10
.L_01e3024e:
    [sp] = r4
    r0 = r5
    call fn_01e2f7f2
.L_01e30256:
    [r8 + 48] = r5
    sp += 60
    {pc, r8-r4} = [sp++]
#endif /* REPLACE_fn_01e30130 */
#ifndef REPLACE_fn_01e3025e

/* sub_01e3025e (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e3025e */
.globl fn_01e3025e
.type fn_01e3025e, @function
fn_01e3025e:
    r4 = [r7 + 0]
    r0 = b[r4 + 298] (u)
    goto L_code_01e3017e
#endif /* REPLACE_fn_01e3025e */
#ifndef REPLACE_fn_01e30266

/* sub_01e30266 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e30266 */
.globl fn_01e30266
.type fn_01e30266, @function
fn_01e30266:
    [--sp] = {rets, r11-r4}
    sp += -32
    r6 = g_ram_1104
    r5 = [r6 + 0]
    r1 = b[r5 + 320] (u)
    r4 = r0
    if (r1 != 0) goto .L_01e30340
    r0 = b[r5 + 312] (u)
    if ((r0 & 1) == 0) goto .L_01e30340
    r0 = b[r5 + 24] (u)
    b[sp+9] = r0
    r0 = b[r5 + 25] (u)
    b[sp+10] = r0
    r0 = h[r4 + 0] (u)
    call fn_01e31bfa
    b[sp+11] = r0
    r0 = b[r4 + 21] (u)
    b[sp+12] = r0
    r0 = b[r4 + 20] (u)
    r0 = r0 >> 4
    b[sp+13] = r0
    r0 = [r4 + 32]
    b[sp+14] = r0
    r2 = h[r5 + 178] (u)
    r10 = sp + 9
    r1 = 6
    r0 = r10
    call fn_01e2c5c6
    r9 = [r6 + 0]
    r6 = r9 + 157
    r0 = b[r6 + 25] (u)
    r1 = b[r6 + 29] (u)
    r2 = b[r6 + 23] (u)
    r8 = b[r6 + 24] (u)
    r3 = b[r6 + 30] (u)
    r11 = b[r6 + 28] (u)
    r5 = b[r6 + 27] (u)
    r7 = b[r6 + 26] (u)
    b[sp+24] = r3
    b[sp+22] = r11
    b[sp+21] = r5
    b[sp+20] = r7
    b[sp+18] = r8
    b[sp+17] = r2
    r1 <= insert(r3, p:8, l:8)
    r5 <= insert(r1, p:16, l:16)
    r1 = r5 >> 16
    b[sp+23] = r1
    r0 <= insert(r7, p:8, l:8)
    r2 <= insert(r0, p:16, l:16)
    r0 = r2 >> 16
    b[sp+19] = r0
    r0 = h[r4 + 0] (u)
    r1 = r10 + 16
    r2 = r10 + 17
    call fn_01e2ec64
    r2 = b[r9 + 298] (u)
    r0 = b[r4 + 2] (u)
    [sp+4] = r10
    r1 = r9 + 299
    r3 = r6 + 109
    [sp] = r6
    call fn_01e2ed04
    r3 = 17
    if (r0 == 0) goto .L_01e30336
    r3 = 16
.L_01e30336:
    r1 = b[r4 + 5] (u)
    r0 = h[r4 ++= 6] (u)
    r2 = r4
    call fn_01e2fd74
.L_01e30340:
    sp += 32
    {pc, r11-r4} = [sp++]
#endif /* REPLACE_fn_01e30266 */
#ifndef REPLACE_fn_01e30344

/* sub_01e30344 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e30344 */
.globl fn_01e30344
.type fn_01e30344, @function
fn_01e30344:
    [--sp] = {rets, r15-r4}
    sp += -396
    r9 = g_ram_1104
    r15 = [r9 + 0]
    r5 = r15 + 324
    r0 = [r5 + 0]
    if (r0 == 3) goto .L_01e3036c
    if (r0 != 1) goto .L_01e30370
    r0 = [r5 + 44]
    if (r0 != 0) goto .L_01e30370
    r4 = sp + 332
    r0 = 1
    goto .L_01e30458
.L_01e3036c:
    r0 = [r5 + 44]
    if (r0 == 0) goto .L_01e30452
.L_01e30370:
    r0 = [r5 + 4]
    if (r0 == 6) goto .L_01e3038e
    if (r0 == 4) goto .L_01e3039c
    if (r0 != 2) goto .L_01e303a0
    [r5 + 4] = 3
    [r5 + 52] = 0
    call fn_01e41fe8
    goto L_code_01e30e62
.L_01e3038e:
    [r5 + 4] = 1
    r0 = r5 + 8
    call fn_01e41ff8
    goto L_code_01e30e62
.L_01e3039c:
    r0 = [r5 + 44]
    if (r0 == 0) goto .L_01e304b6
.L_01e303a0:
    r0 = [r5 + 36]
    if (r0 != 0) goto .L_01e30400
    r0 = sp + 348
    call fn_01e2d420
.L_01e303ac:
    r0 = sp + 348
    call fn_01e2bfd2
    if (r0 == 0) goto .L_01e30400
    r0 = sp + 348
    call fn_01e2bfee
    r4 = r0
    r0 = [r4 + 76]
    if (r0 != 1) goto .L_01e303ac
    r8 = h[r4 + 60] (u)
    r6 = b[r4 + 65] (u)
    r0 = r5 + 25
    r7 = r4 + 66
    r2 = 6
    r1 = r7
    call rom_memcpy
    b[r5 + 24] = r6
    [r5 + 16] = 0
    r10 = 2
    [r5 + 36] = r10
    r0 = r4 + 60
    [r5 + 32] = r0
    r0 = 216
    r1 = r8
    r2 = r6
    r3 = r7
    call fn_01e2fc0a
    [r4 + 76] = r10
    r15 = [r9 + 0]
.L_01e30400:
    r6 = r15 + 340
    r0 = [r6 + 20]
    if (r0 == 0) goto .L_01e30472
.L_01e30408:
    r4 = [r15 + 340]
    goto .L_01e30448
.L_01e3040e:
    r1 = sp + 296
    r2 = sp + 290
    r3 = sp + 274
    r0 = r4
    call fn_01e2f6e2
    r15 = [r9 + 0]
    r5 = r15 + 340
    r4 = b[r5 + 8] (u)
    r0 = [sp+296]
    if (r4 != r0) goto .L_01e30440
    r1 = r5 + 9
    r0 = sp + 290
    r2 = 6
    call rom_memcmp
    if (r0 == 0) goto .L_01e3051c
.L_01e30440:
    if (r4 != 0) goto .L_01e304ea
    r0 = [r5 + 0]
    r4 = r0 + 1
    [r5 + 0] = r4
.L_01e30448:
    call fn_01e2f6cc
    ifs (r4 < r0) goto .L_01e3040e
    goto .L_01e3052a
.L_01e30452:
    r4 = sp + 316
    r0 = 3
.L_01e30458:
    r1 = 0
    r2 = r4
    call fn_01e2fb76
    r0 = [r9 + 0]
    r0 = r0 + 324
    r1 = [r0 + 0]
    r1 += 1
    [r0 ++= 108] = r1
    goto .L_01e304de
.L_01e30472:
    r3 = [r6 + 24]
    r0 = r3
    call fn_01e2e9ce
    if (r0 != 0) goto .L_01e3053c
    r0 = r6 + 24
    r1 = r3
    call fn_01e2c2ec
    r4 = b[r3 + 12] (u)
    r0 = r6 + 9
    r5 = r3 + 4
    r2 = 6
    r1 = r5
    call rom_memcpy
    b[r6 + 8] = r4
    r0 = 0
    [r6 + 0] = r0
    [r6 + 20] = 1
    [r6 + 16] = r0
    r0 = 216
    r1 = 0
    r2 = r4
    r3 = r5
    call fn_01e2fc0a
    r15 = [r9 + 0]
    r0 = [r15 + 360]
    if (r0 != 0) goto .L_01e30408
    goto .L_01e3053c
.L_01e304b6:
    r0 = 0
    b[sp+312] = r0
    [sp+308] = r0
    [sp+304] = r0
    [sp+300] = r0
    r4 = sp + 300
    r0 = r4 + 13
    r1 = r5 + 8
    r2 = 3
    call rom_memcpy
    [r5 + 4] = 5
    r0 = r15 + 464
.L_01e304de:
    r2 = 0
.L_01e304e0:
    r1 = r4
    call fn_01e2fb9c
    goto L_code_01e30e62
.L_01e304ea:
    r0 = [r5 + 28]
    if (r0 == 1) goto .L_01e30526
    r0 = 0
    b[sp+268] = r0
    [sp+264] = r0
    [sp+260] = r0
    [sp+256] = r0
    r4 = sp + 256
    r0 = r4 + 13
    r1 = r5 + 9
    r2 = 3
    call rom_memcpy
    [r5 + 4] = 1
    r2 = [r5 + 16]
    r0 = sp + 274
    goto .L_01e304e0
.L_01e3051c:
    r0 = 0
    call fn_01e2fc96
    r15 = [r9 + 0]
.L_01e30526:
    r4 = [r15 + 340]
.L_01e3052a:
    call fn_01e2f6cc
    ifs (r4 < r0) goto .L_01e3053c
    r0 = 1
    call fn_01e2fc96
    r15 = [r9 + 0]
.L_01e3053c:
    r0 = sp + 348
    call fn_01e2d420
    r10 = 65535
.L_01e3054a:
    r0 = h[r15 + 400] (u)
    if (r0 != r10) goto fn_01e3058a
    r0 = sp + 348
    call fn_01e2bfd2
    if (r0 == 0) goto fn_01e3058a
    r0 = sp + 348
    call fn_01e2bfee
    r4 = r0
    r0 = [r4 + 72]
    if (r0 != 39) goto .L_01e3054a
    [r4 + 72] = 35
    r0 = h[r4 + 60] (u)
    call fn_01e42006
    r1 = b[r4 + 65] (u)
    r0 = h[r4 + 60] (u)
    r2 = r4 + 66
    r3 = 2
    call fn_01e2fd74
    goto L_code_01e30e62
#endif /* REPLACE_fn_01e30344 */
#ifndef REPLACE_fn_01e3058a

/* sub_01e3058a (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e3058a */
.globl fn_01e3058a
.type fn_01e3058a, @function
fn_01e3058a:
    r0 = sp + 361
    r1 = r0 + 17
    [sp+16] = r1
    r0 += 16
    [sp+12] = r0
    r0 = sp + 201
    r11 = r0 + 1
    r12 = 11
    r13 = 0
    r14 = 255
.L_01e305a0:
    r0 = sp + 348
    call fn_01e2d420
    goto .L_01e3074e
.L_01e305aa:
    r0 = sp + 348
    call fn_01e2bfd2
    if (r0 == 0) goto .L_01e30e62
    r0 = sp + 348
    call fn_01e2bfee
    r5 = r0
    r0 = [r5 + 72]
    r4 = r5 + 60
    r7 = r15 + 172
    ifs (r0 > 40) goto .L_01e3062a
    if (r0 == 1) goto .L_01e30724
    if (r0 == 36) goto .L_01e3065c
    if (r0 != 37) goto .L_01e3072a
    b[r7 + 1] = r13
    b[r15 + 22] = r14
    r0 = r15 + 32
    r1 = 0
    r2 = 16
    call rom_memset
    r0 = h[r4 + 44] (u)
    r1 = h[r4 + 42] (u)
    r2 = h[r4 + 40] (u)
    r3 = h[r4 + 38] (u)
    r1 <= insert(r0, p:16, l:16)
    h[r7 + 12] = r1
    r3 <= insert(r2, p:16, l:16)
    h[r7 + 8] = r3
    r0 = r1 >> 16
    h[r7 + 14] = r0
    r0 = r3 >> 16
    h[r7 + 10] = r0
    r0 = h[r4 + 36] (u)
    h[r7 + 6] = r0
    r0 = uextra(r1, p:24, l:4)
    r0 += 1
    b[r4 + 21] = r0
    r0 = b[r7 + 15] (u)
    r1 = b[r4 + 20] (u)
    r0 = r0 & 16
    r1 = r1 & 15
    r0 |= r1
    b[r4 + 20] = r0
    r0 = 47
    goto .L_01e30722
.L_01e3062a:
    if (r0 == 41) goto .L_01e30680
    if (r0 == 53) goto .L_01e306c2
    if (r0 != 56) goto .L_01e3072a
    b[r7 + 1] = r13
    b[r15 + 22] = r14
    r0 = r15 + 32
    r1 = 0
    r2 = 16
    call rom_memset
    r0 = r4
    call fn_01e2fdb0
    r0 = r4
    call fn_01e2ff84
    r15 = [r9 + 0]
    r0 = 57
    goto .L_01e30722
.L_01e3065c:
    r0 = h[r5 + 60] (u)
    call fn_01e2e9d8
    if (r0 == 0) goto .L_01e30730
    b[sp+254] = r12
    r0 = b[r15 + 312] (u)
    b[sp+255] = r0
    [r4 + 12] = 40
    r0 = h[r4 + 0] (u)
    r1 = sp + 254
    r2 = 2
    call fn_01e2ea2a
    goto .L_01e3072a
.L_01e30680:
    r0 = b[r5 + 116] (u)
    if (r0 != 0) goto .L_01e30e62
    b[r7 + 1] = r13
    b[r15 + 22] = r14
    r0 = r15 + 32
    r1 = 0
    r2 = 16
    call rom_memset
    r0 = r4
    call fn_01e2fdb0
    r15 = [r9 + 0]
    r1 = r4 + 22
    r0 = r15 + 65
    r2 = 7
    call rom_memcpy
    r0 = r4
    call fn_01e2fe70
    if (r0 == 0) goto .L_01e30738
    b[r15 + 20] = r0
    r0 = 1
    goto .L_01e30722
.L_01e306c2:
    b[r7 + 1] = r13
    b[r15 + 22] = r14
    r0 = r15 + 32
    r1 = 0
    r2 = 16
    call rom_memset
    r0 = [r4 + 48]
    ifs (r0 < 0) goto .L_01e30720
    r1 = sp + 384
    [sp+8] = r1
    r1 = sp + 388
    [sp+4] = r1
    r6 = sp + 392
    r1 = r7 + 68
    r2 = r7 + 70
    r3 = r7 + 78
    [sp] = r6
    call fn_01e2f742
    r0 = [sp+392]
    b[r4 + 21] = r0
    r0 = b[r4 + 20] (u)
    r1 = b[sp+388] (u)
    r0 = r0 & 15
    r0 <= insert(r1, p:4, l:28)
    b[r4 + 20] = r0
    r1 = [sp+384]
    r0 = 3
    if (r1 != 0) goto .L_01e3071e
    r0 = 0
.L_01e3071e:
    [r4 + 32] = r0
.L_01e30720:
    r0 = 54
.L_01e30722:
    [r4 + 12] = r0
.L_01e30724:
    r0 = h[r5 + 60] (u)
    h[r15 + 400] = r0
.L_01e3072a:
    r15 = [r9 + 0]
    goto .L_01e3074e
.L_01e30730:
    r0 = 6
    call fn_01e2ca72
    goto .L_01e3072a
.L_01e30738:
    r0 = r4
    call fn_01e2ff84
    r15 = [r9 + 0]
    r1 = [r15 + 28]
    r0 = 4
    if (r1 == 2) goto .L_01e30722
    r0 = 42
    goto .L_01e30722
.L_01e3074e:
    r0 = h[r15 + 400] (u)
    if (r0 == r10) goto .L_01e305aa
    call fn_01e2c00e
    r1 = r0 + 60
    r8 = 0
    if (r0 == 0) goto .L_01e30764
    r8 = r1
.L_01e30764:
    if (r0 == 0) goto .L_01e30e62
    r5 = [r9 + 0]
    r4 = r5 + 400
    r0 = h[r4 + 0] (u)
    call fn_01e2e9d8
    if (r0 == 0) goto .L_01e30ace
    r0 = b[r5 + 22] (u)
    if (r0 != 255) goto .L_01e30ad6
    r2 = [r8 + 12]
    r3 = r2 + -1
    if (r3 > 60) goto .L_01e30ac0
    r7 = r3 << 1
    r0 = r5 + 48
    r6 = r5 + 140
    r15 = r5 + 180
    r1 = r5 + 308
    tbh [r7]
.Ljtbl_01e307a2:
    .short (.L_01e3082c - .Ljtbl_01e307a2) / 2
    .short (.L_01e30ac0 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30ac0 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30af2 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30ac0 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30af2 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30ac0 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30af2 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30ac0 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30876 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30ac0 - .Ljtbl_01e307a2) / 2
    .short (.L_01e3081c - .Ljtbl_01e307a2) / 2
    .short (.L_01e30ac0 - .Ljtbl_01e307a2) / 2
    .short (.L_01e3088c - .Ljtbl_01e307a2) / 2
    .short (.L_01e30ac0 - .Ljtbl_01e307a2) / 2
    .short (.L_01e3081c - .Ljtbl_01e307a2) / 2
    .short (.L_01e30ac0 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30b1a - .Ljtbl_01e307a2) / 2
    .short (.L_01e308c0 - .Ljtbl_01e307a2) / 2
    .short (.L_01e308e8 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30ac0 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30ac0 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30af2 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30ac0 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30af2 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30ac0 - .Ljtbl_01e307a2) / 2
    .short (.L_01e308fe - .Ljtbl_01e307a2) / 2
    .short (.L_01e30ac0 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30824 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30ac0 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30906 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30ac0 - .Ljtbl_01e307a2) / 2
    .short (.L_01e3090c - .Ljtbl_01e307a2) / 2
    .short (.L_01e30ac0 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30ac0 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30ac0 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30ac0 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30ac0 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30ac0 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30ac0 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30ac0 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30b3c - .Ljtbl_01e307a2) / 2
    .short (.L_01e30ac0 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30ac0 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30ac0 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30bc4 - .Ljtbl_01e307a2) / 2
    .short (.L_01e3093e - .Ljtbl_01e307a2) / 2
    .short (.L_01e30ac0 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30824 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30ac0 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30bd2 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30ac0 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30ac0 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30c2a - .Ljtbl_01e307a2) / 2
    .short (.L_01e30ac0 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30ac0 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30946 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30ac0 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30ac0 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30ac0 - .Ljtbl_01e307a2) / 2
    .short (.L_01e30c76 - .Ljtbl_01e307a2) / 2
.L_01e3081c:
    r0 = [r1 + 60]
    if (r0 == 1) goto .L_01e30ac0
    goto .L_01e30b02
.L_01e30824:
    r0 = [r1 + 60]
    if (r0 != 0) goto .L_01e30ac0
    goto .L_01e30b12
.L_01e3082c:
    r0 = 5
    b[sp+234] = r0
    r0 = b[r5 + 20] (u)
    b[sp+235] = r0
    r1 = b[r8 + 2] (u)
    r0 = 35
    if (r1 != 0) goto .L_01e30842
    r0 = 52
.L_01e30842:
    [r8 + 12] = r0
    r0 = h[r8 + 0] (u)
    r1 = sp + 234
    r2 = 2
    call fn_01e2ea2a
    r0 = h[r8 + 0] (u)
    call fn_01e2ffae
    r0 = [r9 + 0]
    r2 = b[r0 + 20] (u)
    r1 = b[r8 + 5] (u)
    r0 = h[r8 ++= 6] (u)
    r3 = 3
    r3 <= insert(r2, p:8, l:8)
    r2 = r8
    call fn_01e2fd74
    goto .L_01e30ac0
.L_01e30876:
    r0 = [r1 + 60]
    if (r0 == 1) goto .L_01e30ac0
    r3 = b[r6 + 3] (u)
    r4 = b[r6 + 4] (u)
    r15 = sp + 236
    [sp+4] = r15
    r0 = r5 + 79
    goto .L_01e308a0
.L_01e3088c:
    r0 = [r1 + 60]
    if (r0 == 1) goto .L_01e30ac0
    r3 = b[r6 + 3] (u)
    r4 = b[r6 + 4] (u)
    r15 = sp + 236
    [sp+4] = r15
    r0 = r5 + 111
.L_01e308a0:
    r1 = r5 + 65
    r2 = r5 + 72
    [sp] = r4
    call fn_01e300aa
    r0 = [r8 + 12]
    r0 += 1
    [r8 + 12] = r0
    r0 = r5 + 32
    r1 = r15
    goto .L_01e30aba
.L_01e308c0:
    r0 = 4
    b[sp+201] = r0
    r0 = r5 + 79
    r1 = r11
    call fn_01e2e9aa
    r1 = b[r8 + 2] (u)
    r0 = 45
    if (r1 != 0) goto .L_01e308da
    r0 = 60
.L_01e308da:
    [r8 + 12] = r0
    r0 = h[r8 + 0] (u)
    r1 = sp + 201
    r2 = 17
    goto .L_01e30958
.L_01e308e8:
    r0 = [r1 + 60]
    if (r0 == 1) goto .L_01e30ac0
    r0 = b[r8 + 2] (u)
    if (r0 == 0) goto .L_01e30a48
    r1 = r5 + 111
    r0 = r5 + 79
    goto .L_01e30a50
.L_01e308fe:
    r0 = [r1 + 60]
    if (r0 == 1) goto .L_01e30ac0
    goto .L_01e30c96
.L_01e30906:
    r0 = [r1 + 60]
    if (r0 != 0) goto .L_01e30ac0
    goto .L_01e30ce6
.L_01e3090c:
    r2 = b[r5 + 23] (u)
    if ((r2 & 1) != 0) goto .L_01e30d08
    if ((r2 & 2) != 0) goto .L_01e30d76
    if ((r2 & 4) != 0) goto .L_01e30de2
    if ((r2 & 8) != 0) goto .L_01e30df6
    if ((r2 & 16) != 0) goto .L_01e30e28
    r0 = b[r8 + 2] (u)
    if (r0 == 0) goto .L_01e30964
    call fn_01e300ec
    if (r0 == 0) goto .L_01e30a42
    r0 = r8
    call fn_01e30130
    r0 = r8
    call fn_01e30266
    [r8 + 12] = 35
    goto .L_01e30a38
.L_01e3093e:
    r0 = [r1 + 60]
    if (r0 == 1) goto .L_01e30ac0
    goto .L_01e30d1a
.L_01e30946:
    r1 = 1
    b[r0 + 17] = r1
    [r8 + 12] = 58
    r0 = h[r8 + 0] (u)
    r1 = r5 + 65
    r2 = 7
.L_01e30958:
    call fn_01e2ea2a
    r0 = r8
    call fn_01e2ff84
    goto .L_01e30ac0
.L_01e30964:
    r0 = b[r1 + 12] (u)
    if (r0 != 0) goto .L_01e30a34
    r0 = b[r1 + 5] (u)
    if ((r0 & 1) == 0) goto .L_01e30a34
    r0 = b[r5 + 24] (u)
    b[sp+361] = r0
    r0 = b[r5 + 25] (u)
    b[sp+362] = r0
    b[sp+363] = r13
    r0 = b[r8 + 21] (u)
    b[sp+364] = r0
    r0 = b[r8 + 20] (u)
    r0 = r0 >> 4
    b[sp+365] = r0
    r0 = [r8 + 32]
    b[sp+366] = r0
    r2 = h[r15 + 60] (u)
    r15 = sp + 361
    r1 = 6
    r0 = r15
    call fn_01e2c5c6
    r0 = [r9 + 0]
    r0 = r0 + 242
    r1 = b[r0 + 2] (u)
    r2 = b[r0 + 6] (u)
    r3 = b[r0 + 0] (u)
    r4 = b[r0 + 1] (u)
    r6 = b[r0 + 7] (u)
    r7 = b[r0 + 5] (u)
    r5 = b[r0 + 4] (u)
    r0 = b[r0 + 3] (u)
    b[sp+376] = r6
    b[sp+374] = r7
    b[sp+373] = r5
    b[sp+372] = r0
    b[sp+370] = r4
    b[sp+369] = r3
    r2 <= insert(r6, p:8, l:8)
    r5 <= insert(r2, p:16, l:16)
    r2 = r5 >> 16
    b[sp+375] = r2
    r1 <= insert(r0, p:8, l:8)
    r3 <= insert(r1, p:16, l:16)
    r0 = r3 >> 16
    b[sp+371] = r0
    r0 = h[r8 + 0] (u)
    r1 = [sp+12]
    r2 = [sp+16]
    call fn_01e2ea66
    r1 = [r9 + 0]
    r0 = b[r8 + 2] (u)
    r2 = b[r1 + 298] (u)
    [sp+4] = r15
    r4 = r1 + 250
    r1 = r4 + 49
    r3 = r4 + 16
    [sp] = r4
    call fn_01e2ed04
    r3 = 17
    if (r0 == 0) goto .L_01e30a26
    r3 = 16
.L_01e30a26:
    r1 = b[r8 + 5] (u)
    r2 = r8
    r0 = h[r2 ++= 6] (u)
    call fn_01e2fd74
.L_01e30a34:
    [r8 + 12] = 52
.L_01e30a38:
    r0 = h[r8 + 0] (u)
    call fn_01e2ffae
    goto .L_01e30ac0
.L_01e30a42:
    [r8 + 12] = 34
    goto .L_01e30ac0
.L_01e30a48:
    r1 = r5 + 79
    r0 = r5 + 111
.L_01e30a50:
    r2 = b[r1 + 15] (u)
    r3 = b[r1 + 14] (u)
    r4 = b[r1 + 13] (u)
    r6 = b[r1 + 12] (u)
    r3 <= insert(r2, p:8, l:8)
    r6 <= insert(r4, p:8, l:8)
    r2 = b[r1 + 9] (u)
    r4 = b[r1 + 11] (u)
    r7 = b[r1 + 10] (u)
    r1 = b[r1 + 8] (u)
    r6 <= insert(r3, p:16, l:16)
    [sp+248] = r6
    r7 <= insert(r4, p:8, l:8)
    r1 <= insert(r2, p:8, l:8)
    r1 <= insert(r7, p:16, l:16)
    [sp+244] = r1
    r1 = b[r0 + 15] (u)
    r2 = b[r0 + 14] (u)
    r3 = b[r0 + 13] (u)
    r4 = b[r0 + 12] (u)
    r2 <= insert(r1, p:8, l:8)
    r4 <= insert(r3, p:8, l:8)
    r1 = b[r0 + 9] (u)
    r3 = b[r0 + 11] (u)
    r6 = b[r0 + 10] (u)
    r0 = b[r0 + 8] (u)
    r4 <= insert(r2, p:16, l:16)
    [sp+240] = r4
    r6 <= insert(r3, p:8, l:8)
    r0 <= insert(r1, p:8, l:8)
    r0 <= insert(r6, p:16, l:16)
    [sp+236] = r0
    [r8 + 12] = 21
    r0 = r5 + 32
    r1 = sp + 236
.L_01e30aba:
    r2 = r8
    call fn_01e2fb9c
.L_01e30ac0:
    r15 = [r9 + 0]
    r0 = h[r15 + 400] (u)
    if (r0 == r10) goto .L_01e305a0
    goto .L_01e30e62
.L_01e30ace:
    r0 = 6
    call fn_01e2ca72
    goto .L_01e30e62
.L_01e30ad6:
    r1 = 14
    b[sp+252] = r1
    b[sp+253] = r0
    r0 = 255
    b[r5 + 22] = r0
    r0 = h[r8 + 0] (u)
    r1 = sp + 252
    r2 = 2
    call fn_01e2ea2a
    goto .L_01e30e62
.L_01e30af2:
    r0 = r2 + 1
    [r8 + 12] = r0
    [r1 + 68] = r8
    call fn_01e41fe8
    goto .L_01e30e62
.L_01e30b02:
    r0 = r2 + 1
    [r8 + 12] = r0
    r0 = r5 + 32
    r1 = r5 + 49
    goto .L_01e30d6e
.L_01e30b12:
    r0 = h[r6 + 36] (u)
    r5 = sp + 185
    r1 = 0
    goto .L_01e30cec
.L_01e30b1a:
    r0 = 3
    b[sp+152] = r0
    r0 = r5 + 95
    r5 = sp + 152
    r1 = r5 + 1
    call fn_01e2e9aa
    r1 = b[r8 + 2] (u)
    r0 = 44
    if (r1 != 0) goto .L_01e30b36
    r0 = 59
.L_01e30b36:
    [r8 + 12] = r0
    goto .L_01e30e50
.L_01e30b3c:
    r2 = 2
    b[r0 + 24] = r2
    r4 = b[r8 + 2] (u)
    r3 = r1 + 4
    r2 = r1 + 5
    if (r4 == 0) goto .L_01e30b4c
    r2 = r3
.L_01e30b4c:
    r1 = b[r0 + 0] (u)
    r2 = b[r2 + 0] (u)
    r3 = 43
    if (r1 == 0) goto .L_01e30b56
    r3 = 64
.L_01e30b56:
    r2 = r2 & 1
    r2 = r2 | 6
    [r8 + 12] = r3
    if (r1 == 0) goto .L_01e30b66
    r2 = 6
.L_01e30b66:
    r1 = b[r0 + 22] (u)
    r1 &= r2
    b[r0 + 29] = r1
    r1 = b[r0 + 23] (u)
    r2 &= r1
    b[r0 + 30] = r2
    r3 = 0
    r0 = r2 & 1
    r0 = 0 - r0
    r0 = r0 & 3
    r2 = r0 | 12
    b[r5 + 25] = r3
    if ((r1 & 2) == 0) goto .L_01e30b8c
    r0 = r2
.L_01e30b8c:
    r1 = r1 << 2
    r1 = r1 & 16
    r0 |= r1
    b[r5 + 23] = r0
    b[r5 + 24] = r0
    r0 = h[r8 + 0] (u)
    r1 = r5 + 72
    r2 = 7
    call fn_01e2ea2a
    r0 = r8
    call fn_01e2ff84
    r0 = [r9 + 0]
    r1 = b[r0 + 48] (u)
    if (r1 == 0) goto .L_01e30bbc
    r0 = [r0 + 28]
    if (r0 != 0) goto .L_01e30e62
.L_01e30bbc:
    r0 = r8
    call fn_01e3000a
    goto .L_01e30e62
.L_01e30bc4:
    r0 += 109
    r1 = sp + 136
    call fn_01e2e9aa
    [r8 + 12] = 22
    goto .L_01e30c20
.L_01e30bd2:
    r0 = h[r8 + 0] (u)
    r1 = sp + 113
    r6 = r1 + 1
    r2 = r6
    call fn_01e2ea66
    r0 = b[r8 + 2] (u)
    if (r0 == 0) goto .L_01e30c0e
    r0 = [r9 + 0]
    r1 = b[r0 + 320] (u)
    if (r1 != 0) goto .L_01e30c0e
    r3 = b[r8 + 5] (u)
    r1 = b[sp+113] (u)
    r0 = r0 + 157
    r5 = r8 + 6
    [sp] = r0
    r0 = r6
    r2 = r5
    call fn_01e2eb6c
    if (r0 == 0) goto fn_01e30e86
.L_01e30c0e:
    r0 = [r9 + 0]
    r0 = r0 + 157
    r1 = sp + 120
    call fn_01e2e9aa
    [r8 + 12] = 35
.L_01e30c20:
    r0 = h[r8 + 0] (u)
    call fn_01e4204e
    goto .L_01e30e62
.L_01e30c2a:
    r0 = r6 + 110
    r5 = sp + 218
    r1 = r5
    call fn_01e2e9aa
    [r8 + 12] = 55
    r6 += 102
    r1 = 0
    r0 = r6
    call fn_01e2eaf0
    r4 = r0
    r1 = 4
    r0 = r6
    call fn_01e2eaf0
    r3 = h[r15 + 60] (u)
    r1 = h[r8 + 0] (u)
    r2 = r0
    [sp] = r5
    r0 = r1
    r1 = r2
    r2 = r4
    call fn_01e42018
    r1 = b[r8 + 5] (u)
    r0 = h[r8 ++= 6] (u)
    r3 = 1
    r2 = r8
    call fn_01e2fd74
    goto .L_01e30e62
.L_01e30c76:
    r0 += 109
    r5 = sp + 97
    r1 = r5
    call fn_01e2e9aa
    [r8 + 12] = 22
    r0 = h[r8 + 0] (u)
    r1 = 0
    r2 = 0
    r3 = 0
    [sp] = r5
    call fn_01e42018
    goto .L_01e30e62
.L_01e30c96:
    r0 = 0
    [sp+240] = r0
    [sp+236] = r0
    r0 = b[r15 + 7] (u)
    r1 = b[r15 + 6] (u)
    r2 = b[r15 + 5] (u)
    r3 = b[r15 + 4] (u)
    r1 <= insert(r0, p:8, l:8)
    r3 <= insert(r2, p:8, l:8)
    r0 = b[r15 + 1] (u)
    r2 = b[r15 + 3] (u)
    r5 = b[r15 + 2] (u)
    r6 = b[r15 + 0] (u)
    r3 <= insert(r1, p:16, l:16)
    [sp+248] = r3
    r5 <= insert(r2, p:8, l:8)
    r6 <= insert(r0, p:8, l:8)
    r6 <= insert(r5, p:16, l:16)
    [sp+244] = r6
    [r8 + 12] = 28
    goto .L_01e30d68
.L_01e30ce6:
    r0 = h[r6 + 36] (u)
    r5 = sp + 169
    r1 = 1
.L_01e30cec:
    r2 = r5
    call fn_01e2fb76
    r0 = [r8 + 12]
    r0 += 1
    [r8 + 12] = r0
    r0 = [r9 + 0]
    r0 = r0 + 416
    r1 = r5
    goto .L_01e30d6e
.L_01e30d08:
    r1 = r2 & 4294967294
    b[r5 + 23] = r1
    r1 = 6
    b[sp+80] = r1
    r0 += 109
    r5 = sp + 80
    goto .L_01e30e4a
.L_01e30d1a:
    r0 = 0
    [sp+240] = r0
    [sp+236] = r0
    r0 = b[r15 + 7] (u)
    r1 = b[r15 + 6] (u)
    r2 = b[r15 + 5] (u)
    r3 = b[r15 + 4] (u)
    r1 <= insert(r0, p:8, l:8)
    r3 <= insert(r2, p:8, l:8)
    r0 = b[r15 + 1] (u)
    r2 = b[r15 + 3] (u)
    r5 = b[r15 + 2] (u)
    r6 = b[r15 + 0] (u)
    r3 <= insert(r1, p:16, l:16)
    [sp+248] = r3
    r5 <= insert(r2, p:8, l:8)
    r6 <= insert(r0, p:8, l:8)
    r6 <= insert(r5, p:16, l:16)
    [sp+244] = r6
    [r8 + 12] = 48
.L_01e30d68:
    r0 = r4 + 48
    r1 = sp + 236
.L_01e30d6e:
    r2 = r8
    call fn_01e2fb9c
    goto .L_01e30e62
.L_01e30d76:
    r0 = r2 & 4294967293
    b[r5 + 23] = r0
    r0 = 7
    b[sp+69] = r0
    r2 = h[r6 + 38] (u)
    r5 = sp + 69
    r1 = 1
    r0 = r5
    call fn_01e2c5c6
    r0 = [r9 + 0]
    r1 = r5 + 3
    r0 = r0 + 180
    call fn_01e2ec28
    r0 = h[r8 + 0] (u)
    r2 = 11
    r1 = r5
    call fn_01e2ea2a
    r0 = r8
    call fn_01e2ff84
    r0 = [r9 + 0]
    r0 = r0 + 178
    r1 = h[r0 + 0] (u)
    h[r8 + 36] = r1
    r1 = h[r0 + 8] (u)
    r2 = h[r0 + 6] (u)
    r3 = h[r0 + 4] (u)
    r0 = h[r0 + 2] (u)
    r2 <= insert(r1, p:16, l:16)
    h[r8 + 42] = r2
    r0 <= insert(r3, p:16, l:16)
    h[r8 + 38] = r0
    r1 = r2 >> 16
    h[r8 + 44] = r1
    r0 = r0 >> 16
    h[r8 + 40] = r0
    goto .L_01e30e62
.L_01e30de2:
    r0 = r2 & 4294967291
    b[r5 + 23] = r0
    r0 = 8
    b[sp+52] = r0
    r0 = r4 + 64
    r5 = sp + 52
    goto .L_01e30e4a
.L_01e30df6:
    r0 = r2 & 4294967287
    b[r5 + 23] = r0
    r0 = 9
    b[sp+38] = r0
    r0 = h[r8 + 0] (u)
    call fn_01e2ec3a
    r1 = r0 + -1
    if (r1 < 2) goto .L_01e30e66
    if (r0 == 0) goto .L_01e30e18
    if (r0 != 3) goto .L_01e30e74
.L_01e30e18:
    r0 = h[r8 + 0] (u)
    r1 = sp + 38
    r1 += 1
    r2 = sp + 46
    call fn_01e2ec64
    goto .L_01e30e74
.L_01e30e28:
    r0 = r2 & 4294967279
    b[r5 + 23] = r0
    r1 = b[r1 + 0] (u)
    r0 = r6 + 64
    if (r1 == 0) goto .L_01e30e42
    r1 = 3435973836
    [r0 + 12] = r1
    [r0 + 8] = r1
    [r0 + 4] = r1
    [r6 + 64] = r1
.L_01e30e42:
    r1 = 10
    b[sp+21] = r1
    r5 = sp + 21
.L_01e30e4a:
    r1 = r5 + 1
    call fn_01e2e9aa
.L_01e30e50:
    r0 = h[r8 + 0] (u)
    r2 = 17
.L_01e30e56:
    r1 = r5
    call fn_01e2ea2a
    r0 = r8
    call fn_01e2ff84
.globl L_code_01e30e62
L_code_01e30e62:
.L_01e30e62:
    sp += 396
    {pc, r15-r4} = [sp++]
.L_01e30e66:
    r0 = h[r8 + 0] (u)
    r1 = sp + 38
    r1 += 1
    r2 = sp + 46
    call fn_01e2ea66
.L_01e30e74:
    r5 = sp + 38
    r1 = r5 + 2
    r0 = sp + 46
    call fn_01e2e9bc
    r0 = h[r8 + 0] (u)
    r2 = 8
    goto .L_01e30e56
#endif /* REPLACE_fn_01e3058a */
#ifndef REPLACE_fn_01e30e86

/* sub_01e30e86 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e30e86 */
.globl fn_01e30e86
.type fn_01e30e86, @function
fn_01e30e86:
    [r8 + 12] = 35
    r0 = h[r8 + 0] (u)
    call fn_01e42006
    r1 = b[r8 + 5] (u)
    r0 = h[r8 + 0] (u)
    r3 = 2
    r2 = r5
    call fn_01e2fd74
    goto L_code_01e30e62
#endif /* REPLACE_fn_01e30e86 */
#ifndef REPLACE_fn_01e30ea4

/* sub_01e30ea4 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e30ea4 */
.globl fn_01e30ea4
.type fn_01e30ea4, @function
fn_01e30ea4:
    [--sp] = {rets, r6-r4}
    sp += -60
    r6 = g_ram_1104
    r1 = [r6 + 0]
    r1 = b[r1 + 320] (u)
    r4 = r0
    r5 = 0
    if (r1 != 0) goto .L_01e30f22
    r2 = b[r4 + 2] (u)
    r1 = b[r4 + 5] (u)
    r0 = r4 + 6
    r3 = sp + 0
    call fn_01e2efc0
    if (r0 == 0) goto .L_01e30f22
    r2 = sp + 0
    r0 = r2 + 48
    r1 = 0
    call fn_01e2bfc4
    r1 = [r6 + 0]
    r3 = r1 + 240
    h[r3 + 0] = r0
    r0 = [sp+44]
    r1 = [sp+40]
    b[r3 + 6] = r0
    b[r3 + 2] = r1
    r5 = r0 >> 24
    b[r3 + 9] = r5
    r5 = r0 >> 16
    b[r3 + 8] = r5
    r0 = r0 >> 8
    b[r3 + 7] = r0
    r0 = r1 >> 24
    b[r3 + 5] = r0
    r0 = r1 >> 16
    b[r3 + 4] = r0
    r0 = r1 >> 8
    b[r3 + 3] = r0
    r1 = r2 + 16
    r0 = r3 + 10
    r2 = 16
    call rom_memcpy
    r0 = b[sp+50] (u)
    b[r4 + 21] = r0
    r0 = b[r4 + 20] (u)
    r1 = b[sp+51] (u)
    r0 = r0 & 15
    r0 <= insert(r1, p:4, l:28)
    b[r4 + 20] = r0
    r0 = r1 >> 4
    [r4 + 32] = r0
    r5 = 1
.L_01e30f22:
    r0 = r5
    sp += 60
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e30ea4 */
#ifndef REPLACE_fn_01e30f28

/* sub_01e30f28 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e30f28 */
.globl fn_01e30f28
.type fn_01e30f28, @function
fn_01e30f28:
    [--sp] = {rets, r5, r4}
    sp += -32
    r1 = [r0 + 0]
    if (r1 == 2) goto .L_01e30f84
    if (r1 != 1) goto .L_01e30f88
    r0 = h[r0 + 4] (u)
    call fn_01e2c00e
    r1 = r0 + 60
    r4 = 0
    if (r0 == 0) goto .L_01e30f46
    r4 = r1
.L_01e30f46:
    if (r0 == 0) goto .L_01e30f88
    r1 = b[r4 + 2] (u)
    r0 = [r4 + 12]
    if (r1 == 0) goto .L_01e30f5e
    if (r0 == 35) goto .L_01e30f54
    if (r0 != 0) goto .L_01e30f84
.L_01e30f54:
    [r4 + 12] = 36
    call fn_01e30344
    goto .L_01e30f84
.L_01e30f5e:
    if (r0 == 0) goto .L_01e30f80
    if (r0 != 52) goto .L_01e30f84
    r0 = r4
    call fn_01e30ea4
    if (r0 == 0) goto .L_01e30f70
    [r4 + 12] = 53
    goto .L_01e30f84
.L_01e30f70:
    r0 = [r4 + 16]
    if (r0 == 3) goto fn_01e30f8c
    if (r0 != 4) goto .L_01e30f80
    [r4 + 12] = 56
    goto .L_01e30f84
.L_01e30f80:
    r0 = 1
    b[r4 + 4] = r0
.globl L_code_01e30f84
L_code_01e30f84:
.L_01e30f84:
    call fn_01e30344
.L_01e30f88:
    sp += 32
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e30f28 */
#ifndef REPLACE_fn_01e30f8c

/* sub_01e30f8c (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e30f8c */
.globl fn_01e30f8c
.type fn_01e30f8c, @function
fn_01e30f8c:
    r0 = [r4 + 48]
    r5 = 0
    [sp+8] = r5
    [sp+4] = r5
    r1 = sp + 30
    r3 = sp + 14
    r2 = 0
    [sp] = r5
    call fn_01e2f742
    r0 = 0
.L_01e30fa2:
    r1 = sp + 14
    r1 = b[r1+r0] (u)
    if (r1 != 0) goto .L_01e30fb2
    r0 += 1
    ifs (r0 <= 15) goto .L_01e30fa2
    r5 = 1
.L_01e30fb2:
    r1 = h[sp+30] (u)
    r0 = 56
    if (r1 == 0) goto .L_01e30fbc
    r0 = 53
.L_01e30fbc:
    if (r5 != 0) goto .L_01e30fc0
    r0 = 53
.L_01e30fc0:
    [r4 + 12] = r0
    goto L_code_01e30f84
#endif /* REPLACE_fn_01e30f8c */
#ifndef REPLACE_fn_01e30fc4

/* sub_01e30fc4 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e30fc4 */
.globl fn_01e30fc4
.type fn_01e30fc4, @function
fn_01e30fc4:
    [--sp] = {rets, r4}
    call fn_01e2f85e
    r4 = g_ram_1104
    r3 = [r4 + 0]
    if (r3 == 0) goto .L_01e30fe6
    r0 = r3 + 380
    call fn_01e2f0e4
    r0 = r3
    call fn_01e32b90
    [r4 + 0] = 0
.L_01e30fe6:
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e30fc4 */
#ifndef REPLACE_fn_01e30fe8

/* sub_01e30fe8 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e30fe8 */
.globl fn_01e30fe8
.type fn_01e30fe8, @function
fn_01e30fe8:
    [--sp] = rets
    call fn_01e2c00e
    r1 = r0
    r3 = r1 + 60
    r0 = 0
    r2 = 0
    if (r1 == 0) goto .L_01e30ffc
    r2 = r3
.L_01e30ffc:
    if (r1 == 0) goto .L_01e31008
    r1 = b[r2 + 20] (u)
    if ((r1 & 15) == 0) goto .L_01e31008
    r0 = b[r2 + 21] (u)
.L_01e31008:
    pc = [sp++]
#endif /* REPLACE_fn_01e30fe8 */
#ifndef REPLACE_fn_01e3100a

/* sub_01e3100a (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e3100a */
.globl fn_01e3100a
.type fn_01e3100a, @function
fn_01e3100a:
    [--sp] = rets
    call fn_01e2c00e
    r1 = r0
    r0 = 0
    if (r1 == 0) goto .L_01e31022
    r1 = b[r1 + 80] (u)
    if ((r1 & 15) == 0) goto .L_01e31022
    r0 = r1 >> 4
.L_01e31022:
    pc = [sp++]
#endif /* REPLACE_fn_01e3100a */
#ifndef REPLACE_fn_01e31024

/* sub_01e31024 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e31024 */
.globl fn_01e31024
.type fn_01e31024, @function
fn_01e31024:
    [--sp] = rets
    call fn_01e2c00e
    r1 = r0
    r3 = r1 + 60
    r0 = 0
    r2 = 0
    if (r1 == 0) goto .L_01e31038
    r2 = r3
.L_01e31038:
    if (r1 == 0) goto .L_01e31048
    r1 = b[r2 + 20] (u)
    if (r1 < 16) goto .L_01e31048
    if ((r1 & 15) == 0) goto .L_01e31048
    r0 = [r2 + 32]
.L_01e31048:
    pc = [sp++]
#endif /* REPLACE_fn_01e31024 */
#ifndef REPLACE_fn_01e3104a

/* sub_01e3104a (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e3104a */
.globl fn_01e3104a
.type fn_01e3104a, @function
fn_01e3104a:
    [--sp] = {rets, r4}
    r4 = r0
    call fn_01e2c00e
    if (r0 == 0) goto .L_01e31060
    r0 = 29
    r1 = 2
    r2 = 1
    r3 = r4
    call fn_01e2c338
.L_01e31060:
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e3104a */
#ifndef REPLACE_fn_01e31062

/* tk5_fatfs_slot_arm_tail (jieli_sdk_ble, jieli_sdk) @ 0x01e31062 */
.globl fn_01e31062
.type fn_01e31062, @function
fn_01e31062:
.globl tk5_fatfs_slot_arm_tail
.set tk5_fatfs_slot_arm_tail, fn_01e31062
    [--sp] = {rets, r4}
    r4 = [r0 + 16]
    [r4 + 12] = 2
    r0 = h[r4 + 0] (u)
    call fn_01e2ffae
    call fn_01e30344
    r1 = b[r4 + 5] (u)
    r0 = h[r4 ++= 6] (u)
    r3 = 4
    r2 = r4
    {rets, r4} = [sp++]
    goto fn_01e2fd74
#endif /* REPLACE_fn_01e31062 */
#ifndef REPLACE_fn_01e31084

/* sub_01e31084 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e31084 */
.globl fn_01e31084
.type fn_01e31084, @function
fn_01e31084:
    [--sp] = {rets, r12-r4}
    sp += -96
    r7 = g_ram_1104
    r6 = [r7 + 0]
    r4 = r2
    if (r6 == 0) goto .L_01e316b0
    if (r0 != 4) goto .L_01e316ac
    r0 = b[r4 + 0] (u)
    r11 = r6 + 20
    r5 = r6 + 316
    ifs (r0 <= 13) goto .L_01e3111e
    if (r0 == 14) goto .L_01e31174
    if (r0 == 48) goto .L_01e311b8
    if (r0 != 62) goto .L_01e316ac
    r0 = b[r4 + 2] (u)
    if (r0 == 5) goto .L_01e31228
    if (r0 != 1) goto .L_01e316ac
    r0 = b[r4 + 3] (u)
    if (r0 != 0) goto .L_01e316b0
    r1 = 4
    r0 = r4
    call fn_01e2bfc4
    r6 = r0
    call fn_01e2c00e
    r1 = r0 + 60
    r5 = 0
    if (r0 == 0) goto .L_01e310da
    r5 = r1
.L_01e310da:
    if (r0 == 0) goto .L_01e316ac
    h[r5 + 0] = r6
    r0 = b[r4 + 6] (u)
    b[r5 + 2] = r0
    r0 = b[r4 + 7] (u)
    b[r5 + 5] = r0
    r0 = r4 + 8
    r1 = r5 + 6
    call fn_01e2e9bc
    r0 = 0
    [r5 + 52] = r0
    b[r5 + 20] = r0
    [r5 + 32] = r0
    [r5 + 48] = 4294967295
    [r5 + 16] = 1
    r0 = b[r5 + 2] (u)
    if (r0 == 0) goto .L_01e314b8
    r0 = [r5 + 12]
    if (r0 != 0) goto .L_01e316ac
    r0 = [r7 + 0]
    r1 = h[r0 + 314] (u)
    r0 = 36
    if ((r1 & 3840) != 0) goto .L_01e31608
    r0 = 35
    goto .L_01e31608
.L_01e3111e:
    if (r0 == 5) goto .L_01e311e8
    if (r0 != 8) goto .L_01e316ac
    r1 = 3
    r0 = r4
    call fn_01e2bfc4
    call fn_01e2c00e
    r1 = r0 + 60
    r8 = 0
    if (r0 == 0) goto .L_01e3113c
    r8 = r1
.L_01e3113c:
    if (r0 == 0) goto .L_01e316ac
    r0 = b[r4 + 5] (u)
    r1 = b[r8 + 20] (u)
    r2 = r0 & 15
    r1 = r1 & 240
    r1 |= r2
    b[r8 + 20] = r1
    if ((r0 & 15) == 0) goto .L_01e31272
    r0 = [r8 + 12]
    if (r0 == 22) goto .L_01e312d8
    if (r0 != 55) goto .L_01e316ac
    [r8 + 12] = 52
    r0 = h[r8 + 0] (u)
    call fn_01e2ffae
    goto .L_01e316ac
.L_01e31174:
    r1 = 3
    r0 = r4
    call fn_01e2bfc4
    r1 = 8216
    r10 = r6 + 76
    r12 = r6 + 172
    if (r0 == r1) goto .L_01e31252
    r1 += -1
    if (r0 != r1) goto .L_01e316ac
    r1 = 0
    [r5 + 52] = r1
    r2 = [r5 + 28]
    r0 = r4 + 6
    if (r2 == 0) goto .L_01e312e8
    [r5 + 28] = r1
    r1 = sp + 65
    call fn_01e2f4be
    r0 = r5 + 36
    r2 = 3
    call rom_memcmp
    if (r0 == 0) goto .L_01e3136a
    r0 = [r5 + 24]
    r0 += 1
    [r5 + 24] = r0
    goto .L_01e316ac
.L_01e311b8:
    r1 = 3
    r0 = r4
    call fn_01e2bfc4
    call fn_01e2c00e
    r2 = r0 + 60
    r1 = 0
    if (r0 == 0) goto .L_01e311ce
    r1 = r2
.L_01e311ce:
    if (r0 == 0) goto .L_01e316ac
    r0 = [r1 + 12]
    if (r0 == 22) goto .L_01e3129e
    if (r0 != 55) goto .L_01e316ac
    [r1 + 12] = 52
    r0 = h[r1 + 0] (u)
    call fn_01e2ffae
    goto .L_01e316ac
.L_01e311e8:
    r1 = 3
    r0 = r4
    call fn_01e2bfc4
    r5 = r0
    call fn_01e2ffae
    r0 = r5
    call fn_01e2c00e
    r1 = r0 + 60
    r5 = 0
    if (r0 == 0) goto .L_01e31206
    r5 = r1
.L_01e31206:
    if (r0 == 0) goto .L_01e316ac
    r0 = [r5 + 52]
    if (r0 == 0) goto .L_01e31218
    r0 = r0.l (u)
    call fn_01e32590
    [r5 + 52] = 0
.L_01e31218:
    r0 = b[r5 + 2] (u)
    if (r0 == 0) goto .L_01e31286
    r0 = [r5 + 48]
    if (r0 == -1) goto .L_01e31296
.L_01e31222:
    call fn_01e2f874
    goto .L_01e31296
.L_01e31228:
    r1 = 3
    r0 = r4
    call fn_01e2bfc4
    call fn_01e2c00e
    r1 = r0 + 60
    r6 = 0
    if (r0 == 0) goto .L_01e3123e
    r6 = r1
.L_01e3123e:
    if (r0 == 0) goto .L_01e316ac
    r0 = [r6 + 12]
    if (r0 == 93) goto .L_01e31372
    if (r0 != 45) goto .L_01e31378
    [r6 + 12] = 20
    goto .L_01e316ac
.L_01e31252:
    r0 = [r5 + 12]
    r9 = r4 + 6
    if (r0 != 3) goto .L_01e312aa
    r0 = r5 + 16
    r2 = 6
    r4 = 6
    r1 = r9
    call rom_memcpy
    r0 = b[r5 + 16] (u)
    r0 = r0 & 63
    b[r5 + 16] = r0
    [r5 + 12] = r4
    goto .L_01e316ac
.L_01e31272:
    r2 = b[r4 + 2] (u)
    r0 = r2 + -5
    if (r0 >= 2) goto .L_01e3133a
    r0 = b[r5 + 4] (u)
    if (r0 == 0) goto .L_01e313c8
    r6 = r8 + 6
    goto .L_01e313d8
.L_01e31286:
    r0 = [r5 + 12]
    if (r0 != 55) goto .L_01e31296
    r0 = b[r4 + 2] (u)
    if (r0 != 5) goto .L_01e31296
    r0 = [r5 + 48]
    goto .L_01e31222
.L_01e31296:
    r0 = 0
    [r5 + 12] = r0
    h[r5 + 0] = r0
    goto .L_01e316ac
.L_01e3129e:
    r2 = b[r1 + 2] (u)
    r0 = 23
    if (r2 != 0) goto .L_01e312a6
    r0 = 34
.L_01e312a6:
    [r1 + 12] = r0
    goto .L_01e316ac
.L_01e312aa:
    r8 = [r5 + 60]
    if (r8 == 0) goto .L_01e316ac
    r0 = [r8 + 12]
    ifs (r0 <= 8) goto .L_01e31436
    if (r0 == 9) goto .L_01e3154a
    if (r0 == 24) goto .L_01e315a2
    if (r0 != 26) goto .L_01e316ac
    r1 = 0
    r0 = r9
    call fn_01e2f4d0
    h[r12 + 4] = r0
    [r8 + 12] = 27
    goto .L_01e316ac
.L_01e312d8:
    r0 = b[r8 + 2] (u)
    if (r0 == 0) goto .L_01e313b6
    r1 = b[r11 + 28] (u)
    r0 = 33
    if (r1 == 0) goto .L_01e313c4
    goto .L_01e316a8
.L_01e312e8:
    r1 = [r5 + 8]
    if (r1 == 4) goto .L_01e31496
    if (r1 != 2) goto .L_01e314a6
    r1 = r6 + 464
    call fn_01e2e9aa
    r0 = b[r5 + 5] (u)
    r2 = r0 & 240
    r2 |= 1
    b[r5 + 5] = r2
    if (r0 < 16) goto .L_01e3132e
    r4 = sp + 68
    r0 = r1
    r1 = r4
    call fn_01e2e9aa
    r5 = sp + 86
    r0 = r5
    call fn_01e3fc2e
    r0 = 21
    r1 = 2
    r2 = 0
    r3 = 3
    call fn_01e2c338
    r0 = r5
    call fn_01e420d2
    r6 = [r7 + 0]
.L_01e3132e:
    r0 = [r6 + 324]
    r0 += 1
    [r6 + 324] = r0
    goto .L_01e316ac
.L_01e3133a:
    if (r2 != 26) goto .L_01e316ac
    r0 = [r8 + 12]
    if (r0 != 55) goto .L_01e316ac
    [r8 + 12] = 52
    r0 = h[r8 + 0] (u)
    call fn_01e2ffae
    r2 = b[r4 + 2] (u)
    r1 = b[r8 + 5] (u)
    r0 = h[r8 ++= 6] (u)
    r3 = 5
    r3 <= insert(r2, p:8, l:8)
    r2 = r8
    call fn_01e2fd74
    goto .L_01e316ac
.L_01e3136a:
    r0 = 0
    call fn_01e2fc96
    goto .L_01e316ac
.L_01e31372:
    [r6 + 12] = 46
    goto .L_01e316ac
.L_01e31378:
    r0 = r4 + 5
    r5 = r6 + 38
    r1 = r5
    call fn_01e2ec28
    r1 = 13
    r0 = r4
    call fn_01e2bfc4
    h[r6 + 36] = r0
    if (r0 != 0) goto .L_01e313a4
    r0 = 0
.L_01e31392:
    r1 = b[r5+r0] (u)
    if (r1 != 0) goto .L_01e313a4
    r0 += 1
    ifs (r0 <= 7) goto .L_01e31392
    [r6 + 12] = 39
    goto .L_01e316ac
.L_01e313a4:
    r1 = b[r6 + 5] (u)
    r0 = h[r6 + 0] (u)
    r2 = r6 + 6
    r3 = 1
    call fn_01e2fd74
    [r6 + 12] = 37
    goto .L_01e316ac
.L_01e313b6:
    r0 = 0
    call fn_01e300ec
    if (r0 == 0) goto .L_01e31546
    r0 = r8
    call fn_01e30130
.L_01e313c4:
    r0 = 23
    goto .L_01e316a8
.L_01e313c8:
    r1 = b[r8 + 5] (u)
    r6 = r8 + 6
    r0 = r6
    call fn_01e2f446
    r2 = b[r4 + 2] (u)
.L_01e313d8:
    r1 = b[r8 + 5] (u)
    r0 = h[r8 + 0] (u)
    r3 = 5
    r3 <= insert(r2, p:8, l:8)
    r2 = r6
    call fn_01e2fd74
    r0 = b[r8 + 2] (u)
    if (r0 != 0) goto .L_01e316ac
    r0 = [r7 + 0]
    r0 = b[r0 + 315] (u)
    if ((r0 & 48) == 0) goto .L_01e315ee
    r0 = [r8 + 48]
    if (r0 == -1) goto .L_01e31410
    call fn_01e2f874
    [r8 + 48] = 4294967295
.L_01e31410:
    r0 = 0
    [r8 + 52] = r0
    b[r8 + 20] = r0
    [r8 + 32] = r0
    [r8 + 16] = 1
    [r8 + 12] = 52
    r0 = h[r8 + 0] (u)
    call fn_01e2ffae
    r0 = h[r8 + 0] (u)
    call fn_01e3104a
    goto .L_01e316ac
.L_01e31436:
    if (r0 == 5) goto .L_01e315d8
    if (r0 != 7) goto .L_01e316ac
    r0 = b[r9 + 2] (u)
    r1 = b[r9 + 6] (u)
    r2 = b[r4 + 6] (u)
    r3 = b[r9 + 1] (u)
    r4 = b[r9 + 7] (u)
    r5 = b[r9 + 5] (u)
    r6 = b[r9 + 4] (u)
    r7 = b[r9 + 3] (u)
    b[r10 + 10] = r4
    b[r10 + 8] = r5
    b[r10 + 7] = r6
    b[r10 + 6] = r7
    b[r10 + 4] = r3
    b[r10 + 3] = r2
    r1 <= insert(r4, p:8, l:8)
    r6 <= insert(r1, p:16, l:16)
    r1 = r6 >> 16
    b[r10 + 9] = r1
    r0 <= insert(r7, p:8, l:8)
    r2 <= insert(r0, p:16, l:16)
    r0 = r2 >> 16
    b[r10 + 5] = r0
    [r8 + 12] = 8
    goto .L_01e316ac
.L_01e31496:
    r1 = r6 + 448
    call fn_01e2e9aa
    r0 = [r5 + 8]
    r0 += 1
    [r5 + 8] = r0
    goto .L_01e316ac
.L_01e314a6:
    r1 = [r5 + 12]
    if (r1 != 5) goto .L_01e314ce
    r1 = r5 + 19
    call fn_01e2f4be
.L_01e314b2:
    r0 = [r5 + 12]
    r0 += 1
    goto .L_01e31608
.L_01e314b8:
    r0 = r5
    call fn_01e30ea4
    r1 = [r7 + 0]
    r2 = h[r1 + 314] (s)
    if (r0 == 0) goto .L_01e31600
    ifs (r2 <= -1) goto .L_01e3160c
    [r5 + 12] = 52
    goto .L_01e316ac
.L_01e314ce:
    r5 = [r5 + 56]
    if (r5 == 0) goto .L_01e316ac
    r1 = [r5 + 12]
    ifs (r1 > 27) goto .L_01e31626
    r1 += -11
    if (r1 > 10) goto .L_01e316ac
    r2 = r1 << 1
    tbh [r2]
.Ljtbl_01e314e2:
    .short (.L_01e314f8 - .Ljtbl_01e314e2) / 2
    .short (.L_01e316ac - .Ljtbl_01e314e2) / 2
    .short (.L_01e316e4 - .Ljtbl_01e314e2) / 2
    .short (.L_01e316ac - .Ljtbl_01e314e2) / 2
    .short (.L_01e314f8 - .Ljtbl_01e314e2) / 2
    .short (.L_01e316ac - .Ljtbl_01e314e2) / 2
    .short (.L_01e316f2 - .Ljtbl_01e314e2) / 2
    .short (.L_01e316ac - .Ljtbl_01e314e2) / 2
    .short (.L_01e316ac - .Ljtbl_01e314e2) / 2
    .short (.L_01e316ac - .Ljtbl_01e314e2) / 2
    .short (.L_01e31710 - .Ljtbl_01e314e2) / 2
.L_01e314f8:
    r4 = sp + 49
    r1 = r4
    call fn_01e2e9aa
    r6 = 0
    [sp+68] = r6
    r7 = sp + 68
    r0 = r7 + 4
    r1 = r11 + 125
    r2 = 6
    call rom_memcpy
    r0 = r7 + 10
    r1 = r10 + 75
    r2 = 6
    call rom_memcpy
    r0 = b[sp+49] (u)
    b[r11 + 29] = r0
    r0 = r7 | 1
    r1 = r4 + 1
    r2 = r11 + 30
.L_01e31530:
    r3 = b[r0+r6] (u)
    r4 = b[r1+r6] (u)
    r3 ^= r4
    b[r2+r6] = r3
    r6 += 1
    if (r6 != 15) goto .L_01e31530
    goto .L_01e314b2
.L_01e31546:
    r0 = 34
    goto .L_01e316a8
.L_01e3154a:
    r0 = b[r9 + 2] (u)
    r1 = b[r9 + 6] (u)
    r2 = b[r4 + 6] (u)
    r3 = b[r9 + 1] (u)
    r4 = b[r9 + 7] (u)
    r5 = b[r9 + 5] (u)
    r6 = b[r9 + 4] (u)
    r7 = b[r9 + 3] (u)
    b[r10 + 18] = r4
    b[r10 + 16] = r5
    b[r10 + 15] = r6
    b[r10 + 14] = r7
    b[r10 + 12] = r3
    b[r10 + 11] = r2
    r1 <= insert(r4, p:8, l:8)
    r6 <= insert(r1, p:16, l:16)
    r1 = r6 >> 16
    b[r10 + 17] = r1
    r0 <= insert(r7, p:8, l:8)
    r2 <= insert(r0, p:16, l:16)
    r0 = r2 >> 16
    b[r10 + 13] = r0
    [r8 + 12] = 10
    goto .L_01e316ac
.L_01e315a2:
    r1 = r10 + 104
    r0 = r9
    call fn_01e2ec28
    r0 = b[r12 + 15] (u)
    r1 = b[r8 + 21] (u)
    r0 = r0 & 4294967280
    r0 += r1
    r0 += -1
    b[r12 + 15] = r0
    r1 = b[r8 + 20] (u)
    r0 = r0 & 239
    r1 = r1 & 240
    r0 += r1
    b[r12 + 15] = r0
    [r8 + 12] = 25
    goto .L_01e316ac
.L_01e315d8:
    r0 = r11 + 12
    r1 = 0
    r2 = 16
    call rom_memset
    r1 = [r5 + 0]
    if (r1 == -1) goto .L_01e31658
    [sp+92] = r1
    goto .L_01e3168e
.L_01e315ee:
    r1 = b[r8 + 5] (u)
    r0 = h[r8 + 0] (u)
    r3 = 2
    r2 = r6
    call fn_01e2fd74
    goto .L_01e316ac
.L_01e31600:
    r0 = r2 & 16384
    r0 = r0 >> 12
    r0 += 52
.L_01e31608:
    [r5 + 12] = r0
    goto .L_01e316ac
.L_01e3160c:
    r2 = h[r1 + 412] (u)
    if (r2 == 0) goto .L_01e316ca
    [r5 + 12] = 52
    r0 = h[r5 + 0] (u)
    r1 = fn_01e31b28
    call fn_01e32592
    [r5 + 52] = r0
    goto .L_01e316ac
.L_01e31626:
    ifs (r1 <= 31) goto .L_01e316b4
    if (r1 == 32) goto .L_01e31736
    if (r1 == 48) goto .L_01e3174a
    if (r1 != 50) goto .L_01e316ac
    r4 = r10 + 81
    r1 = r4
    call fn_01e2e9aa
    r0 = b[r5 + 21] (u)
    if (r0 > 15) goto .L_01e31652
    r2 = 16 - r0
    r1 = 0
    r0 = r4
    call rom_memset
.L_01e31652:
    [r5 + 12] = 51
    goto .L_01e316ac
.L_01e31658:
    r1 = 0
    r0 = r9
    call fn_01e2ca9c
    r1 = 1048575
    r0 &= r1
    r1 = 4293967297
    r1 += r0
    r2 = 999998
    if (r0 > r2) goto .L_01e3167c
    r1 = r0
.L_01e3167c:
    [sp+92] = r1
    r2 = [r5 + 92]
    if (r2 == 0) goto .L_01e3168e
    r1 = h[r8 + 0] (u)
    r0 = sp + 92
    call r2
    r6 = [r7 + 0]
    r1 = [sp+92]
.L_01e3168e:
    r0 = r6 + 32
    call fn_01e2c5b6
    r1 = b[r8 + 2] (u)
    r0 = 42
    if (r1 != 0) goto .L_01e316a8
    r0 = [r7 + 0]
    r1 = b[r0 + 48] (u)
    r0 = 63
    if (r1 == 0) goto .L_01e316d0
.L_01e316a8:
    [r8 + 12] = r0
.globl L_code_01e316ac
L_code_01e316ac:
.L_01e316ac:
    call fn_01e30344
.L_01e316b0:
    sp += 96
    {pc, r12-r4} = [sp++]
.L_01e316b4:
    if (r1 == 28) goto .L_01e3176e
    if (r1 != 30) goto .L_01e316ac
    r1 = r10 + 81
    call fn_01e2e9aa
    [r5 + 12] = 31
    goto .L_01e316ac
.L_01e316ca:
    [r5 + 12] = 53
    goto .L_01e316ac
.L_01e316d0:
    [r8 + 12] = 3
    r0 = r8
    call fn_01e3000a
    r0 = [r7 + 0]
    r0 = b[r0 + 21] (u)
    if (r0 != 0) goto .L_01e316ac
    r0 = 6
    goto .L_01e316a8
.L_01e316e4:
    r1 = r11 + 75
    call fn_01e2e9aa
    [r5 + 12] = 18
    goto .L_01e316ac
.L_01e316f2:
    r1 = sp + 33
    call fn_01e2e9aa
    r0 = r11 + 107
    r2 = 16
    call rom_memcmp
    if (r0 == 0) goto .L_01e31792
    r0 = 4
    b[r11 + 0] = r0
    [r5 + 12] = 1
    goto .L_01e316ac
.L_01e31710:
    r4 = r10 + 81
    r1 = r4
    call fn_01e2e9aa
    r0 = b[r5 + 21] (u)
    if (r0 > 15) goto .L_01e3172c
    r2 = 16 - r0
    r1 = 0
    r0 = r4
    call rom_memset
.L_01e3172c:
    r1 = b[r5 + 2] (u)
    r0 = 46
    if (r1 != 0) goto .L_01e31608
    r0 = 61
    goto .L_01e31608
.L_01e31736:
    r1 = r12 + 32
    call fn_01e2e9aa
    r0 = b[r11 + 3] (u)
    if (r0 == 0) goto fn_01e3179c
    [r5 + 12] = 33
    goto .L_01e316ac
.L_01e3174a:
    r4 = sp + 1
    r1 = r4
    call fn_01e2e9aa
    r1 = 14
    r0 = r4
    call fn_01e2f4d0
    h[r12 + 2] = r0
.globl L_code_01e3175e
L_code_01e3175e:
    r1 = h[r12 + 6] (u)
    r0 ^= r1
    h[r12 + 4] = r0
    [r5 + 12] = 49
    goto .L_01e316ac
.L_01e3176e:
    r4 = sp + 17
    r1 = r4
    call fn_01e2e9aa
    r1 = 14
    r0 = r4
    call fn_01e2f4d0
    h[r12 + 2] = r0
    r1 = h[r12 + 4] (u)
    r0 ^= r1
    h[r12 + 6] = r0
    [r5 + 12] = 29
    goto .L_01e316ac
.L_01e31792:
    r1 = b[r5 + 2] (u)
    r0 = 19
    if (r1 != 0) goto .L_01e31608
    r0 = 20
    goto .L_01e31608
#endif /* REPLACE_fn_01e31084 */
#ifndef REPLACE_fn_01e3179c

/* sub_01e3179c (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e3179c */
.globl fn_01e3179c
.type fn_01e3179c, @function
fn_01e3179c:
    r0 = b[r5 + 2] (u)
    if (r0 == 0) goto fn_01e317a6
    [r5 + 12] = 34
    goto L_code_01e316ac
#endif /* REPLACE_fn_01e3179c */
#ifndef REPLACE_fn_01e317a6

/* sub_01e317a6 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e317a6 */
.globl fn_01e317a6
.type fn_01e317a6, @function
fn_01e317a6:
    r0 = b[r11 + 28] (u)
    if (r0 == 0) goto .L_01e317b4
    r0 = b[r11 + 5] (u)
    if ((r0 & 8) != 0) goto fn_01e317c0
.L_01e317b4:
    [r5 + 12] = 52
    r0 = h[r5 + 0] (u)
    call fn_01e2ffae
    goto L_code_01e316ac
#endif /* REPLACE_fn_01e317a6 */
#ifndef REPLACE_fn_01e317c0

/* sub_01e317c0 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e317c0 */
.globl fn_01e317c0
.type fn_01e317c0, @function
fn_01e317c0:
    [r5 + 12] = 94
    goto L_code_01e316ac
#endif /* REPLACE_fn_01e317c0 */
#ifndef REPLACE_fn_01e317c6

/* sub_01e317c6 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e317c6 */
.globl fn_01e317c6
.type fn_01e317c6, @function
fn_01e317c6:
    [--sp] = {rets, r7-r4}
    sp += -96
    r5 = r2
    r6 = r1
    if (r0 == 9) goto .L_01e317de
    if (r0 != 4) goto .L_01e3185a
    r0 = b[r5 + 0] (u)
    if (r0 != 120) goto .L_01e3185a
    goto .L_01e3187c
.L_01e317de:
    if (r3 == 0) goto .L_01e3185a
    r7 = b[r5 + 0] (u)
    if (r7 > 14) goto .L_01e3185a
    r0 = emb_01e2f8ec
    r0 = b[r7+r0] (u)
    if (r0 != r3) goto .L_01e3185a
    r0 = r6
    call fn_01e2c00e
    r1 = r0 + 60
    r4 = 0
    if (r0 == 0) goto .L_01e31804
    r4 = r1
.L_01e31804:
    if (r0 == 0) goto .L_01e3185a
    if (r7 == 14) goto .L_01e31838
    if (r7 != 5) goto .L_01e3185e
    r1 = b[r4 + 2] (u)
    r0 = 35
    if (r1 != 0) goto .L_01e31816
    r0 = 52
.L_01e31816:
    [r4 + 12] = r0
    r0 = h[r4 + 0] (u)
    call fn_01e2ffae
    r2 = b[r5 + 1] (u)
    r1 = b[r4 + 5] (u)
    r0 = h[r4 ++= 6] (u)
    r3 = 65539
    r3 <= insert(r2, p:8, l:8)
    r2 = r4
    call fn_01e2fd74
    goto .L_01e3185a
.L_01e31838:
    r0 = 221
    b[sp+31] = r0
    r0 = 3
    b[sp+32] = r0
    r0 = sp + 31
    r1 = 2
    r2 = r6
    call fn_01e2c5c6
    r1 = b[r5 + 1] (u)
    b[sp+35] = r1
    r1 = 5
    call fn_01e2fbce
.L_01e3185a:
    sp += 96
    {pc, r7-r4} = [sp++]
.L_01e3185e:
    r0 = [r4 + 12]
    r1 = r0 + -34
    r6 = g_ram_1104
    if (r1 > 10) goto .L_01e318ac
    tbb [r1]
.Ljtbl_01e31870:
    .byte (.L_01e318fc - .Ljtbl_01e31870) / 2
    .byte (.L_01e31882 - .Ljtbl_01e31870) / 2
    .byte (.L_01e31882 - .Ljtbl_01e31870) / 2
    .byte (.L_01e3187c - .Ljtbl_01e31870) / 2
    .byte (.L_01e3187c - .Ljtbl_01e31870) / 2
    .byte (.L_01e3187c - .Ljtbl_01e31870) / 2
    .byte (.L_01e31882 - .Ljtbl_01e31870) / 2
    .byte (.L_01e3187c - .Ljtbl_01e31870) / 2
    .byte (.L_01e3187c - .Ljtbl_01e31870) / 2
    .byte (.L_01e3191c - .Ljtbl_01e31870) / 2
    .byte (.L_01e318e2 - .Ljtbl_01e31870) / 2
    .byte 0x00 /* tbb align pad */
.L_01e3187c:
    call fn_01e30344
    goto .L_01e3185a
.L_01e31882:
    if (r7 != 1) goto .L_01e31970
    r0 = b[r4 + 2] (u)
    if (r0 == 0) goto .L_01e3189c
    r0 = [r6 + 0]
    r0 = b[r0 + 320] (u)
    if (r0 != 0) goto .L_01e3189c
    r1 = b[r4 + 5] (u)
    r0 = r4 + 6
    call fn_01e2f4dc
    if (r0 == 0) goto .L_01e31a38
.L_01e3189c:
    r0 = r4 + 22
    r2 = 7
    r1 = r5
    call rom_memcpy
    [r4 + 12] = 41
    goto .L_01e3187c
.L_01e318ac:
    r1 = r0 + -52
    if (r1 > 8) goto .L_01e318f6
    tbb [r1]
.Ljtbl_01e318b6:
    .byte (.L_01e318c2 - .Ljtbl_01e318b6) / 2
    .byte (.L_01e318c0 - .Ljtbl_01e318b6) / 2
    .byte (.L_01e318c0 - .Ljtbl_01e318b6) / 2
    .byte (.L_01e318c0 - .Ljtbl_01e318b6) / 2
    .byte (.L_01e318c0 - .Ljtbl_01e318b6) / 2
    .byte (.L_01e318c0 - .Ljtbl_01e318b6) / 2
    .byte (.L_01e31952 - .Ljtbl_01e318b6) / 2
    .byte (.L_01e3195c - .Ljtbl_01e318b6) / 2
    .byte (.L_01e318e2 - .Ljtbl_01e318b6) / 2
    .byte 0x00 /* tbb align pad */
.L_01e318c0:
    goto .L_01e3187c
.L_01e318c2:
    if (r7 != 11) goto .L_01e31970
    r0 = b[r4 + 2] (u)
    if (r0 != 0) goto .L_01e31970
    r0 = [r6 + 0]
    r0 = b[r0 + 320] (u)
    if (r0 == 0) goto .L_01e31a92
.L_01e318d2:
    r0 = [r4 + 16]
    if (r0 == 3) goto .L_01e31abc
    if (r0 != 4) goto .L_01e31ae2
    [r4 + 12] = 56
    goto .L_01e3187c
.L_01e318e2:
    if (r7 != 4) goto .L_01e31970
    r1 = [r6 + 0]
    r0 = r5 + 1
    r1 += 111
    call fn_01e2e9aa
    [r4 + 12] = 14
    goto .L_01e3187c
.L_01e318f6:
    if (r0 == 2) goto .L_01e3185a
    goto .L_01e3187c
.L_01e318fc:
    r0 = r7 + -6
    if (r0 > 4) goto .L_01e319f6
    tbb [r0]
.Ljtbl_01e31906:
    .byte (.L_01e3190c - .Ljtbl_01e31906) / 2
    .byte (.L_01e3199a - .Ljtbl_01e31906) / 2
    .byte (.L_01e319ba - .Ljtbl_01e31906) / 2
    .byte (.L_01e319ca - .Ljtbl_01e31906) / 2
    .byte (.L_01e319e4 - .Ljtbl_01e31906) / 2
    .byte 0x00 /* tbb align pad */
.L_01e3190c:
    r1 = [r6 + 0]
    r0 = b[r1 + 25] (u)
    r0 |= 1
    b[r1 + 25] = r0
    r0 = r5 + 1
    r1 = r1 + 250
    goto .L_01e319f2
.L_01e3191c:
    if (r7 != 3) goto .L_01e31970
    r7 = [r6 + 0]
    r0 = r5 + 1
    r1 = r7 + 127
    call fn_01e2e9aa
    r0 = [r7 + 28]
    if (r0 != 2) goto .L_01e31942
    r2 = b[r4 + 5] (u)
    r3 = r4
    r1 = h[r3 ++= 6] (u)
    r0 = 211
    call fn_01e2fc0a
    r7 = [r6 + 0]
.L_01e31942:
    r0 = b[r7 + 21] (u)
    if (r0 == 1) goto .L_01e31a32
    if (r0 != 4) goto .L_01e31ab6
    r0 = 1
    b[r7 + 20] = r0
    goto .L_01e31a2e
.L_01e31952:
    if (r7 == 2) goto .L_01e3197c
    if (r7 == 11) goto .L_01e3187c
    goto .L_01e31970
.L_01e3195c:
    if (r7 != 3) goto .L_01e31970
    r1 = [r6 + 0]
    r0 = r5 + 1
    r1 += 127
    call fn_01e2e9aa
    [r4 + 12] = 19
    goto .L_01e3187c
.L_01e31970:
    r0 = [r6 + 0]
    r1 = 8
    b[r0 + 20] = r1
    [r4 + 12] = 1
    goto .L_01e3187c
.L_01e3197c:
    r0 = [r6 + 0]
    r0 += 72
    r2 = 7
    r1 = r5
    call rom_memcpy
    r0 = r4
    call fn_01e2fe70
    if (r0 == 0) goto .L_01e31a84
    r1 = [r6 + 0]
    b[r1 + 20] = r0
    [r4 + 12] = 1
    goto .L_01e3187c
.L_01e3199a:
    r2 = [r6 + 0]
    r0 = b[r2 + 25] (u)
    r0 |= 2
    b[r2 + 25] = r0
    r1 = 1
    r0 = r5
    call fn_01e2bfc4
    h[r2 + 240] = r0
    r0 = r5 + 3
    r1 = r2 + 242
    call fn_01e2ec28
    goto .L_01e319f6
.L_01e319ba:
    r1 = [r6 + 0]
    r0 = b[r1 + 25] (u)
    r0 |= 4
    b[r1 + 25] = r0
    r0 = r5 + 1
    r1 = r1 + 266
    goto .L_01e319f2
.L_01e319ca:
    r1 = [r6 + 0]
    r0 = b[r1 + 25] (u)
    r0 |= 8
    b[r1 + 25] = r0
    r0 = b[r5 + 1] (u)
    b[r1 + 298] = r0
    r0 = r5 + 2
    r1 = r1 + 299
    call fn_01e2e9bc
    goto .L_01e319f6
.L_01e319e4:
    r1 = [r6 + 0]
    r0 = b[r1 + 25] (u)
    r0 |= 16
    b[r1 + 25] = r0
    r0 = r5 + 1
    r1 = r1 + 282
.L_01e319f2:
    call fn_01e2e9aa
.L_01e319f6:
    r0 = b[r4 + 2] (u)
    call fn_01e300ec
    if (r0 == 0) goto .L_01e3187c
    r0 = r4
    call fn_01e30130
    r0 = [r6 + 0]
    r2 = b[r4 + 2] (u)
    r1 = b[r0 + 48] (u)
    if (r2 == 0) goto .L_01e31a28
    if (r1 == 0) goto .L_01e31a16
    r0 = b[r0 + 25] (u)
    if ((r0 & 8) != 0) goto .L_01e31a7e
.L_01e31a16:
    r0 = r4
    call fn_01e30266
    [r4 + 12] = 35
    r0 = h[r4 + 0] (u)
    call fn_01e2ffae
    goto .L_01e3187c
.L_01e31a28:
    r0 = 33
    if (r1 != 0) goto .L_01e31a2e
    r0 = 23
.globl L_code_01e31a2e
L_code_01e31a2e:
.L_01e31a2e:
    [r4 + 12] = r0
    goto .L_01e3187c
.L_01e31a32:
    [r4 + 12] = 3
    goto .L_01e3187c
.L_01e31a38:
    r0 = [r6 + 0]
    r1 = 8
    b[r0 + 20] = r1
    [r4 + 12] = 1
    r4 = h[r4 + 0] (u)
    r0 = r4
    call fn_01e2c00e
    r1 = r0 + 60
    r5 = 0
    if (r0 == 0) goto .L_01e31a54
    r5 = r1
.L_01e31a54:
    if (r0 == 0) goto .L_01e3187c
    r0 = [r5 + 52]
    if (r0 == 0) goto .L_01e31a64
    r0 = r0.l (u)
    call fn_01e32590
    [r5 + 52] = 0
.L_01e31a64:
    r0 = 3
    b[r5 + 46] = r0
    r1 = fn_01e31aec
    r2 = 300
    r0 = r4
    call fn_01e32592
    [r5 + 52] = r0
    goto .L_01e3187c
.L_01e31a7e:
    [r4 + 12] = 94
    goto .L_01e3187c
.L_01e31a84:
    r0 = [r6 + 0]
    r0 = [r0 + 28]
    if (r0 != 1) goto .L_01e31aa4
    [r4 + 12] = 4
    goto .L_01e3187c
.L_01e31a92:
    r1 = b[r4 + 5] (u)
    r0 = r4 + 6
    r3 = sp + 36
    r2 = 0
    call fn_01e2efc0
    if (r0 != 0) goto .L_01e3187c
    goto .L_01e318d2
.L_01e31aa4:
    [r4 + 12] = 3
    r0 = r4
    call fn_01e3000a
    r0 = [r6 + 0]
    r0 = b[r0 + 21] (u)
    if (r0 != 0) goto .L_01e3187c
.L_01e31ab6:
    [r4 + 12] = 6
    goto .L_01e3187c
.L_01e31abc:
    r0 = [r4 + 48]
    r5 = 0
    [sp+8] = r5
    [sp+4] = r5
    r3 = sp + 15
    r1 = 0
    r2 = 0
    [sp] = r5
    call fn_01e2f742
.L_01e31ad0:
    r0 = sp + 15
    r0 = b[r0+r5] (u)
    if (r0 != 0) goto fn_01e31ae8
    r5 += 1
    ifs (r5 <= 15) goto .L_01e31ad0
    r0 = 56
    goto .L_01e31a2e
.L_01e31ae2:
    r0 = 1
    b[r4 + 3] = r0
    goto .L_01e3187c
#endif /* REPLACE_fn_01e317c6 */
#ifndef REPLACE_fn_01e31ae8

/* sub_01e31ae8 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e31ae8 */
.globl fn_01e31ae8
.type fn_01e31ae8, @function
fn_01e31ae8:
    r0 = 53
    goto L_code_01e31a2e
#endif /* REPLACE_fn_01e31ae8 */
#ifndef REPLACE_fn_01e31aec

/* sub_01e31aec (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e31aec */
.globl fn_01e31aec
.type fn_01e31aec, @function
fn_01e31aec:
    [--sp] = {rets, r5, r4}
    r5 = r0.l (u)
    r0 = r5
    call fn_01e2ffae
    r0 = r5
    call fn_01e2c00e
    r1 = r0 + 60
    r4 = 0
    if (r0 == 0) goto .L_01e31b06
    r4 = r1
.L_01e31b06:
    if (r0 == 0) goto .L_01e31b26
    r1 = 19
    r0 = r5
    call fn_01e41d70
    r2 = b[r4 + 46] (u)
    r1 = b[r4 + 5] (u)
    r0 = h[r4 ++= 6] (u)
    r3 = 15
    r3 <= insert(r2, p:8, l:8)
    r2 = r4
    call fn_01e2fd74
.L_01e31b26:
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e31aec */
#ifndef REPLACE_fn_01e31b28

/* sub_01e31b28 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e31b28 */
.globl fn_01e31b28
.type fn_01e31b28, @function
fn_01e31b28:
    r0 = r0.l (u)
    goto fn_01e3104a
#endif /* REPLACE_fn_01e31b28 */
#ifndef REPLACE_fn_01e31b2e

/* embedded BLE/GATT descriptor table @ 0x01e31b2e..0x01e31b3a */
.globl fn_01e31b2e
fn_01e31b2e:
    .byte 0x06, 0x01, 0x00, 0xff, 0xff, 0x00, 0x28, 0xd0, 0x00, 0x2d, 0x12, 0x1e
#endif /* REPLACE_fn_01e31b2e */
#ifndef REPLACE_fn_01e31b3a

/* embedded BLE/GATT descriptor tail @ 0x01e31b3a..0x01e31b46 */
.globl fn_01e31b3a
fn_01e31b3a:
    .byte 0x4b, 0x0f, 0xa4, 0x99, 0x4e, 0xce, 0xb5, 0x31, 0xf4, 0x05, 0x79, 0x00
.globl L_code_01e31b46
L_code_01e31b46:
    r0 = g_ram_248c
    r1 = ro_01e38268
    [r0 + 16] = r1
    rts
#endif /* REPLACE_fn_01e31b3a */
#ifndef REPLACE_fn_01e31b56

/* tk5_algo_call_2c00e (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e31b56 */
.globl fn_01e31b56
.type fn_01e31b56, @function
fn_01e31b56:
.globl tk5_algo_call_2c00e
.set tk5_algo_call_2c00e, fn_01e31b56
    [--sp] = rets
    call fn_01e2c00e
    r1 = r0
    r2 = r1 + 120
    r0 = 0
    if (r1 == 0) goto .L_01e31b68
    r0 = r2
.L_01e31b68:
    pc = [sp++]
#endif /* REPLACE_fn_01e31b56 */
#ifndef REPLACE_fn_01e31b6a

/* sub_01e31b6a (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e31b6a */
.globl fn_01e31b6a
.type fn_01e31b6a, @function
fn_01e31b6a:
    r0 = g_ram_248c
    r1 = b[r0 + 8] (u)
    r1 |= 2
    b[r0 + 8] = r1
    r0 = 4
    goto fn_01e2ca72
#endif /* REPLACE_fn_01e31b6a */
#ifndef REPLACE_fn_01e31b7c

/* sub_01e31b7c (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e31b7c */
.globl fn_01e31b7c
.type fn_01e31b7c, @function
fn_01e31b7c:
    [--sp] = rets
    if (r0 == 0) goto .L_01e31b90
    call fn_01e31b56
    if (r0 == 0) goto .L_01e31b90
    r1 = b[r0 + 579] (u)
    r1 |= 2
    b[r0 + 579] = r1
    call fn_01e31b6a
.L_01e31b90:
    pc = [sp++]
#endif /* REPLACE_fn_01e31b7c */
#ifndef REPLACE_fn_01e31b92

/* sub_01e31b92 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e31b92 */
.globl fn_01e31b92
.type fn_01e31b92, @function
fn_01e31b92:
    r0 = g_ram_248c
    r1 = 0
    r2 = 64
    goto rom_memset
#endif /* REPLACE_fn_01e31b92 */
#ifndef REPLACE_fn_01e31ba0

/* tk5_delay_slot_cb_31ba0 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e31ba0 */
.globl fn_01e31ba0
.type fn_01e31ba0, @function
fn_01e31ba0:
    r0 = g_ram_248c
    r1 = fn_01e0109c
    [r0 + 52] = r1
    rts
#endif /* REPLACE_fn_01e31ba0 */
#ifndef REPLACE_fn_01e31bb0

/* sub_01e31bb0 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e31bb0 */
.globl fn_01e31bb0
.type fn_01e31bb0, @function
fn_01e31bb0:
    [--sp] = {rets, r6-r4}
    r3 = r1
    r4 = r0
    r5 = g_ram_248c
    r6 = fn_01e31dbe
    [r5 + 40] = r6
    r0 = r5 + 36
    call fn_01e2cad8
    [r5 + 48] = r6
    r0 = r5 + 44
    call fn_01e2fb36
    r0 = fn_01e31fcc
    [r5 + 4] = r0
    r0 = fn_01e31d08
    r1 = 4
    call fn_01e2cce4
    r0 = ro_01e3810e
    [r5 + 16] = r0
    [r5 + 20] = r4
    [r5 + 24] = r3
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e31bb0 */
#ifndef REPLACE_fn_01e31bf8

/* sub_01e31bf8 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e31bf8 */
.globl fn_01e31bf8
.type fn_01e31bf8, @function
fn_01e31bf8:
    goto fn_01e31b6a
#endif /* REPLACE_fn_01e31bf8 */
#ifndef REPLACE_fn_01e31bfa

/* sub_01e31bfa (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e31bfa */
.globl fn_01e31bfa
.type fn_01e31bfa, @function
fn_01e31bfa:
    [--sp] = {rets, r4}
    r4 = 0
    if (r0 == 0) goto .L_01e31c12
    call fn_01e31b56
    if (r0 == 0) goto .L_01e31c12
    r0 = b[r0 + 579] (u)
    r4 = uextra(r0, p:2, l:3)
    if (r4 < 3) goto .L_01e31c12
    r4 = 0
.L_01e31c12:
    r0 = r4.b0 (u)
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e31bfa */
#ifndef REPLACE_fn_01e31c16

/* sub_01e31c16 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e31c16 */
.globl fn_01e31c16
.type fn_01e31c16, @function
fn_01e31c16:
    goto fn_01e2e9d8
#endif /* REPLACE_fn_01e31c16 */
#ifndef REPLACE_fn_01e31c1a

/* sub_01e31c1a (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e31c1a */
.globl fn_01e31c1a
.type fn_01e31c1a, @function
fn_01e31c1a:
    [--sp] = {rets, r8-r4}
    r6 = r3
    r8 = r2
    r7 = r1
    r4 = r0
    call fn_01e31b56
    r5 = r0
    if (r5 == 0) goto .L_01e31c6c
    r0 = r4
    call fn_01e31c16
    if (r0 == 0) goto fn_01e31c70
    call fn_01e2efcc
    r3 = g_ram_1fc0
    r0 = 27
    b[r3 + 16] = r0
    r0 = r3 + 16
    r1 = 1
    r2 = r7
    call fn_01e2c5c6
    r0 = h[r5 + 46] (u)
    r4 = r0 + -3
    ifs (r6 > r4) goto .L_01e31c54
    r4 = r6
.L_01e31c54:
    r2 = r4.l (u)
    r0 = r3 + 19
    r1 = r8
    call rom_memcpy
    r0 = h[r5 + 44] (u)
    r1 = r4 + 3
    r2 = r1.l (u)
    r1 = 4
    {rets, r8-r4} = [sp++]
    goto fn_01e2e9dc
.L_01e31c6c:
    r0 = 2
    {pc, r8-r4} = [sp++]
#endif /* REPLACE_fn_01e31c1a */
#ifndef REPLACE_fn_01e31c70

/* sub_01e31c70 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e31c70 */
.globl fn_01e31c70
.type fn_01e31c70, @function
fn_01e31c70:
    r0 = 87
    {pc, r8-r4} = [sp++]
#endif /* REPLACE_fn_01e31c70 */
#ifndef REPLACE_fn_01e31c74

/* sub_01e31c74 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e31c74 */
.globl fn_01e31c74
.type fn_01e31c74, @function
fn_01e31c74:
    [--sp] = {rets, r9-r4}
    r9 = r3
    r8 = r2
    r4 = r1
    r7 = r0
    call fn_01e31b56
    r5 = r0
    if (r5 == 0) goto .L_01e31cec
    r0 = [r5 + 20]
    r6 = 144
    if (r0 != 0) goto .L_01e31cee
    r0 = r7
    call fn_01e31c16
    if (r0 == 0) goto fn_01e31cf2
    [r5 + 20] = r4
    r6 = 0
    [r5 + 28] = r6
    [r5 + 24] = r6
    r0 = 30000
    [r5 + 32] = r0
    r0 = fn_01e32226
    [r5 + 36] = r0
    [r5 + 40] = r5
    r0 = r5 + 24
    r1 = 130
    call fn_01e2eab4
    call fn_01e2efcc
    r3 = g_ram_1fc0
    r0 = 29
    b[r3 + 16] = r0
    r0 = r3 + 16
    r1 = 1
    r2 = r4
    call fn_01e2c5c6
    r0 = h[r5 + 46] (u)
    r4 = r0 + -3
    ifs (r9 > r4) goto .L_01e31cd4
    r4 = r9
.L_01e31cd4:
    r2 = r4.l (u)
    r0 = r3 + 19
    r1 = r8
    call rom_memcpy
    r0 = h[r5 + 44] (u)
    r1 = r4 + 3
    r2 = r1.l (u)
    r1 = 4
    call fn_01e2e9dc
    goto .L_01e31cee
.L_01e31cec:
    r6 = 2
.globl L_code_01e31cee
L_code_01e31cee:
.L_01e31cee:
    r0 = r6
    {pc, r9-r4} = [sp++]
#endif /* REPLACE_fn_01e31c74 */
#ifndef REPLACE_fn_01e31cf2

/* sub_01e31cf2 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e31cf2 */
.globl fn_01e31cf2
.type fn_01e31cf2, @function
fn_01e31cf2:
    r6 = 87
    goto L_code_01e31cee
#endif /* REPLACE_fn_01e31cf2 */
#ifndef REPLACE_fn_01e31cf6

/* sub_01e31cf6 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e31cf6 */
.globl fn_01e31cf6
.type fn_01e31cf6, @function
fn_01e31cf6:
    r0 = g_ram_248c
    r1 = b[r0 + 60] (u)
    r1 |= 1
    b[r0 + 60] = r1
    goto fn_01e31b6a
#endif /* REPLACE_fn_01e31cf6 */
#ifndef REPLACE_fn_01e31d08

/* sub_01e31d08 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e31d08 */
.globl fn_01e31d08
.type fn_01e31d08, @function
fn_01e31d08:
    [--sp] = {rets, r9-r4}
    r4 = r3
    r5 = r2
    r6 = r1
    r9 = g_ram_248c
    if (r0 == 4) goto .L_01e31d32
    if (r0 != 8) goto fn_01e31dac
    r0 = b[r5 + 0] (u)
    if ((r0 & 1) != 0) goto .L_01e31d9a
    r7 = [r9 + 4]
    if (r7 != 0) goto .L_01e31da6
    r7 = [r9 + 0]
    if (r7 != 0) goto .L_01e31da6
    {pc, r9-r4} = [sp++]
.L_01e31d32:
    r0 = b[r5 + 0] (u)
    if (r0 != 120) goto fn_01e31dac
    r7 = b[r9 + 8] (u)
    if ((r7 & 4) != 0) goto fn_01e31dac
    call fn_01e2c9f0
    if (r0 == 0) goto fn_01e31dac
    r0 = r7 | 4
    b[r9 + 8] = r0
    if ((r7 & 2) == 0) goto .L_01e31d6e
    r7 = [r9 + 4]
    if (r7 == 0) goto .L_01e31d6e
    r0 &= 4294967293
    b[r9 + 8] = r0
    r0 = 4
    r1 = r6
    r2 = r5
    r3 = r4
    call r7
    call fn_01e2c9f0
    if (r0 == 0) goto .L_01e31d8e
.L_01e31d6e:
    r8 = [r9 + 0]
    if (r8 == 0) goto .L_01e31d8e
    r0 = b[r9 + 8] (u)
    if ((r0 & 1) == 0) goto .L_01e31d8e
    r0 &= 4294967294
    b[r9 + 8] = r0
    r0 = 4
    r1 = r6
    r2 = r5
    r3 = r4
    call r8
.L_01e31d8e:
    r0 = b[r9 + 8] (u)
    r0 &= 4294967291
    b[r9 + 8] = r0
    {pc, r9-r4} = [sp++]
.L_01e31d9a:
    r7 = [r9 + 0]
    if (r7 != 0) goto .L_01e31da6
    r7 = [r9 + 4]
    if (r7 == 0) goto fn_01e31dac
.L_01e31da6:
    r0 = 8
    call r7
    {pc, r9-r4} = [sp++]
#endif /* REPLACE_fn_01e31d08 */
#ifndef REPLACE_fn_01e31dac

/* sub_01e31dac (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e31dac */
.globl fn_01e31dac
.type fn_01e31dac, @function
fn_01e31dac:
    {pc, r9-r4} = [sp++]
#endif /* REPLACE_fn_01e31dac */
#ifndef REPLACE_fn_01e31dae

/* sub_01e31dae (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e31dae */
.globl fn_01e31dae
.type fn_01e31dae, @function
fn_01e31dae:
    [--sp] = rets
    r1 = [r0 + 0]
    if (r1 != 1) goto .L_01e31dbc
    [r0 + 0] = 3
    call fn_01e31b6a
.L_01e31dbc:
    pc = [sp++]
#endif /* REPLACE_fn_01e31dae */
#ifndef REPLACE_fn_01e31dbe

/* sub_01e31dbe (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e31dbe */
.globl fn_01e31dbe
.type fn_01e31dbe, @function
fn_01e31dbe:
    [--sp] = {rets, r6-r4}
    sp += -4
    r4 = r2
    if (r0 != 4) goto .L_01e31f1a
    r0 = b[r4 + 0] (u)
    ifs (r0 > 61) goto .L_01e31e00
    if (r0 == 5) goto .L_01e31e22
    if (r0 == 8) goto .L_01e31dda
    if (r0 != 48) goto .L_01e31f1a
.L_01e31dda:
    r1 = 3
    r0 = r4
    call fn_01e2bfc4
    r4 = r0
    call fn_01e31b56
    r5 = r0
    if (r5 == 0) goto .L_01e31f1a
    r0 = r4
    call fn_01e30fe8
    b[r5 + 50] = r0
    r0 = r4
    call fn_01e3100a
    b[r5 + 51] = r0
    goto .L_01e31f1a
.L_01e31e00:
    r1 = r0 + -216
    if (r1 > 4) goto .L_01e31e44
    tbb [r1]
.Ljtbl_01e31e0a:
    .byte (.L_01e31e10 - .Ljtbl_01e31e0a) / 2
    .byte (.L_01e31ecc - .Ljtbl_01e31e0a) / 2
    .byte (.L_01e31ee4 - .Ljtbl_01e31e0a) / 2
    .byte (.L_01e31f1a - .Ljtbl_01e31e0a) / 2
    .byte (.L_01e31f06 - .Ljtbl_01e31e0a) / 2
    .byte 0x00 /* tbb align pad */
.L_01e31e10:
    r1 = 2
    r0 = r4
    call fn_01e2bfc4
    call fn_01e31b56
    if (r0 == 0) goto .L_01e31f1a
    [r0 + 16] = 1
    goto .L_01e31f1a
.L_01e31e22:
    r1 = 3
    r0 = r4
    call fn_01e2bfc4
    call fn_01e31b56
    r4 = r0
    if (r4 == 0) goto .L_01e31f1a
    r0 = [r4 + 20]
    if (r0 == 0) goto .L_01e31e3a
    r0 = [r4 + 28]
    call fn_01e2e50c
.L_01e31e3a:
    r0 = 0
    h[r4 + 44] = r0
    [r4 + 20] = r0
    [r4 + 0] = r0
    goto .L_01e31f1a
.L_01e31e44:
    if (r0 != 62) goto .L_01e31f1a
    r0 = b[r4 + 2] (u)
    if (r0 != 1) goto .L_01e31f1a
    r1 = 4
    r0 = r4
    call fn_01e2bfc4
    r6 = r0
    call fn_01e31b56
    r5 = r0
    if (r5 == 0) goto .L_01e31f1a
    r0 = b[r4 + 7] (u)
    b[r5 + 4] = r0
    r0 = r4 + 8
    r1 = r5 + 5
    call fn_01e2e9bc
    h[r5 + 44] = r6
    r0 = g_ram_248c
    r0 = [r0 + 16]
    [r5 + 56] = r0
    r2 = 0
    [r5 + 0] = r2
    r0 = 23
    h[r5 + 46] = r0
    call fn_01e2f40e
    if (r0 < 517) goto .L_01e31e8c
    r0 = 517
.L_01e31e8c:
    h[r5 + 48] = r0
    r0 = r5 + 48
    b[r0 + 2] = r2
    b[r0 + 3] = r2
    b[r0 + 4] = r2
    [r5 + 12] = 4294967295
    r4 = r5 + 576
    r0 = b[r4 + 3] (u)
    r0 &= 4294967294
    b[r4 + 3] = r0
    b[sp+3] = r2
    r3 = b[r5 + 4] (u)
    r2 = sp + 3
    r0 = r1
    r1 = r3
    call fn_01e2f418
    r0 = b[r4 + 3] (u)
    r1 = b[sp+3] (u)
    r0 = r0 & 227
    r1 = r1 << 2
    r1 = r1 & 28
    r0 |= r1
    b[r4 + 3] = r0
    goto .L_01e31f1a
.L_01e31ecc:
    r1 = 2
    r0 = r4
    call fn_01e2bfc4
    call fn_01e31b56
    if (r0 == 0) goto .L_01e31f1a
    [r0 + 16] = 0
    [r0 + 12] = 4294967295
    call fn_01e31dae
    goto .L_01e31f1a
.L_01e31ee4:
    r1 = 2
    r0 = r4
    call fn_01e2bfc4
    call fn_01e31b56
    r2 = r0
    if (r2 == 0) goto .L_01e31f1a
    [r2 + 16] = 0
    r1 = 18
    r0 = r4
    call fn_01e2bfc4
    [r2 + 12] = r0
    r0 = r2
    call fn_01e31dae
    goto .L_01e31f1a
.L_01e31f06:
    r1 = 2
    r0 = r4
    call fn_01e2bfc4
    call fn_01e31b56
    if (r0 == 0) goto .L_01e31f1a
    r1 = b[r4 + 11] (u)
    b[r0 + 52] = r1
    call fn_01e31b6a
.L_01e31f1a:
    sp += 4
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e31dbe */
#ifndef REPLACE_fn_01e31f1e

/* sub_01e31f1e (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e31f1e */
.globl fn_01e31f1e
.type fn_01e31f1e, @function
fn_01e31f1e:
    [--sp] = {rets, r5, r4}
    sp += -8
    r5 = g_ram_248c
    r4 = [r5 + 52]
    r3 = r1
    r2 = r0
    if (r4 == 0) goto .L_01e31f5a
    r0 = 181
    b[sp+2] = r0
    r0 = 4
    b[sp+3] = r0
    r4 = sp + 2
    r1 = 2
    r0 = r4
    call fn_01e2c5c6
    r1 = 4
    r2 = r3
    call fn_01e2c5c6
    r5 = [r5 + 52]
    r0 = 4
    r1 = 0
    r3 = 6
    r2 = r4
    call r5
.L_01e31f5a:
    sp += 8
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e31f1e */
#ifndef REPLACE_fn_01e31f5e

/* sub_01e31f5e (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e31f5e */
.globl fn_01e31f5e
.type fn_01e31f5e, @function
fn_01e31f5e:
    [--sp] = {rets, r5, r4}
    sp += -8
    r5 = g_ram_248c
    r4 = [r5 + 52]
    r3 = r2
    r2 = r1
    if (r4 == 0) goto .L_01e31f9e
    r1 = 182
    b[sp+1] = r1
    r1 = 5
    b[sp+2] = r1
    b[sp+3] = r0
    r4 = sp + 1
    r1 = 3
    r0 = r4
    call fn_01e2c5c6
    r1 = 5
    r2 = r3
    call fn_01e2c5c6
    r5 = [r5 + 52]
    r0 = 4
    r1 = 0
    r3 = 7
    r2 = r4
    call r5
.L_01e31f9e:
    sp += 8
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e31f5e */
#ifndef REPLACE_fn_01e31fa2

/* sub_01e31fa2 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e31fa2 */
.globl fn_01e31fa2
.type fn_01e31fa2, @function
fn_01e31fa2:
    [--sp] = {rets, r4}
    r4 = r1
    if (r0 == 0) goto .L_01e31fca
    call fn_01e31b56
    if (r0 == 0) goto .L_01e31fca
    r1 = r0 + 576
    r2 = b[r1 + 3] (u)
    r3 = r4 << 2
    r3 = r3 & 28
    r2 = r2 & 195
    r2 |= r3
    b[r1 + 3] = r2
    r2 = [r1 + 4]
    if (r2 == 0) goto .L_01e31fca
    r0 = h[r0 + 44] (u)
    r1 = r4
    call r2
.L_01e31fca:
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e31fa2 */
#ifndef REPLACE_fn_01e31fcc

/* sub_01e31fcc (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e31fcc */
.globl fn_01e31fcc
.type fn_01e31fcc, @function
fn_01e31fcc:
    [--sp] = {rets, r12-r4}
    sp += -16
    r5 = r3
    r4 = r2
    r7 = g_ram_248c
    if (r0 == 8) goto .L_01e32006
    if (r0 != 4) goto .L_01e32222
    r0 = b[r4 + 0] (u)
    if (r0 != 120) goto .L_01e32222
    r0 = sp + 0
    call fn_01e2d420
    call fn_01e2bfd2
    if (r0 == 0) goto .L_01e321aa
    r11 = g_ram_1fc0
    r10 = 0
    r8 = fn_01e31b2e
    r9 = 2
    goto .L_01e3206e
.L_01e32006:
    r0 = r1
    call fn_01e31b56
    r6 = r0
    if (r6 == 0) goto .L_01e32222
    r0 = [r6 + 56]
    [r7 + 12] = r0
    r0 = b[r4 + 0] (u)
    if (r0 == 82) goto .L_01e32058
    if (r0 != 30) goto .L_01e32034
    r1 = [r6 + 20]
    if (r1 == 0) goto .L_01e32034
    r0 = [r6 + 28]
    call fn_01e2e50c
    r2 = h[r6 + 20] (u)
    r0 = 0
    [r6 + 20] = r0
    r1 = h[r6 + 44] (u)
    call fn_01e31f5e
    goto .L_01e32222
.L_01e32034:
    if (r5 > 517) goto .L_01e32222
    r1 = [r6 + 0]
    if (r1 != 0) goto .L_01e32222
    r1 = b[r6 + 579] (u)
    r1 = r1 & 28
    if (r1 != 24) goto .L_01e32204
    if (r0 == 1) goto .L_01e3221c
    if (r0 != 7) goto .L_01e32204
    r0 = h[r6 + 44] (u)
    r1 = 2
    goto .L_01e32220
.L_01e32058:
    r0 = r6 + 44
    r3 = 0
    r1 = r4
    r2 = r5
    call fn_01e1497c
    goto .L_01e32222
.L_01e32068:
    call fn_01e2f438
    goto .L_01e321a2
.L_01e3206e:
    r0 = sp + 0
    call fn_01e2bfee
    r4 = r0 + 120
    r1 = [r4 + 56]
    [r7 + 12] = r1
    r1 = b[r0 + 699] (u)
    if ((r1 & 1) != 0) goto .L_01e321a2
    r2 = [r4 + 0]
    r3 = r0 + 164
    r12 = r4 + 578
    if (r2 != 3) goto .L_01e320de
    r5 = r4 + 44
    call fn_01e2efcc
    r2 = h[r3 + 16] (u)
    r6 = r4 + 46
    r1 = r6 + 16
    r3 = r11 + 16
    r0 = r5
    call fn_01e1497c
    r5 = r0
    if (r5 < 4) goto .L_01e3211a
    r0 = b[r11 + 16] (u)
    if (r0 != 1) goto .L_01e3213c
    r0 = b[r11 + 20] (u)
    if (r0 != 8) goto .L_01e3213c
    r0 = b[r6 + 5] (u)
    if (r0 == 0) goto .L_01e3213c
    r0 = h[r4 + 44] (u)
    call fn_01e31024
    if (r0 == 1) goto .L_01e32068
    if (r0 != 0) goto .L_01e3213c
    call fn_01e2f438
    r0 = h[r4 + 44] (u)
    call fn_01e3104a
    goto .L_01e321a2
.L_01e320de:
    if ((r1 & 32) != 0) goto .L_01e321a2
    if ((r1 & 2) != 0) goto .L_01e3216a
    r0 = r1 & 28
    if (r0 != 20) goto .L_01e321a2
    call fn_01e2efcc
    if (r0 == 0) goto .L_01e321a0
    r0 = r11 + 16
    r2 = 23
    r1 = r8
    call rom_memcpy
    r0 = h[r4 + 44] (u)
    r1 = 4
    r2 = 23
    call fn_01e2e9dc
    if (r0 != 0) goto .L_01e3218c
    r0 = b[r12 + 1] (u)
    r0 = r0 & 195
    r0 = r0 | 56
    goto .L_01e3219c
.L_01e3211a:
    [r4 + 0] = r10
    if (r5 != 0) goto .L_01e32140
    call fn_01e2f438
    r0 = b[r6 + 16] (u)
    if (r0 != 3) goto .L_01e321a2
    r0 = b[r12 + 1] (u)
    r0 &= 4294967263
    b[r12 + 1] = r0
    r1 = h[r6 + 0] (u)
    r0 = h[r4 + 44] (u)
    call fn_01e31f1e
    goto .L_01e321a2
.L_01e3213c:
    [r4 + 0] = r10
.L_01e32140:
    r0 = h[r4 + 44] (u)
    r1 = 4
    r2 = r5
    call fn_01e2e9dc
    r0 = b[r11 + 16] (u)
    if (r0 != 3) goto .L_01e32158
    r1 = h[r6 + 0] (u)
    r0 = h[r4 + 44] (u)
    call fn_01e31f1e
.L_01e32158:
    r0 = b[r7 + 60] (u)
    if ((r0 & 1) != 0) goto .L_01e321dc
    r0 = [r7 + 56]
    call fn_01e2e9ce
    if (r0 != 0) goto .L_01e321a2
    goto .L_01e321dc
.L_01e3216a:
    call fn_01e2efcc
    if (r0 == 0) goto .L_01e321a0
    b[r11 + 16] = r9
    r2 = h[r3 + 4] (u)
    r0 = r11 + 16
    r1 = 1
    call fn_01e2c5c6
    r0 = h[r3 + 0] (u)
    r1 = 4
    r2 = 3
    call fn_01e2e9dc
    if (r0 == 0) goto .L_01e32192
.L_01e3218c:
    call fn_01e2f438
    goto .L_01e321a0
.L_01e32192:
    r0 = b[r12 + 1] (u)
    r0 = r0 & 221
    r0 |= 32
.L_01e3219c:
    b[r12 + 1] = r0
.L_01e321a0:
    call fn_01e31b6a
.L_01e321a2:
    r0 = sp + 0
    call fn_01e2bfd2
    if (r0 != 0) goto .L_01e3206e
.L_01e321aa:
    r3 = [r7 + 56]
    r0 = r3
    call fn_01e2e9ce
    if (r0 != 0) goto .L_01e321e0
    r4 = h[r3 + 8] (u)
    r0 = r7 + 56
    r1 = r3
    call fn_01e2c2ec
    r0 = [r3 + 8]
    r1 = [r3 + 4]
    call r1
    r0 = r4
    call fn_01e31c16
    if (r0 != 0) goto .L_01e321aa
    r0 = [r7 + 56]
    call fn_01e2e9ce
    if (r0 == 0) goto .L_01e321dc
    r0 = b[r7 + 60] (u)
    if ((r0 & 1) == 0) goto .L_01e32222
.L_01e321dc:
    call fn_01e31b6a
    goto .L_01e32222
.L_01e321e0:
    r0 = b[r7 + 60] (u)
    if ((r0 & 1) == 0) goto .L_01e32222
    r0 &= 4294967294
    b[r7 + 60] = r0
    r4 = [r7 + 52]
    if (r4 == 0) goto .L_01e32222
    r0 = 183
    h[sp+14] = r0
    r2 = sp + 14
    r0 = 4
    r1 = 0
    r3 = 2
    call r4
    goto .L_01e32222
.L_01e32204:
    [r6 + 0] = 1
    h[r6 + 60] = r5
    r0 = r6 + 62
    r1 = r4
    r2 = r5
    call rom_memcpy
    r0 = r6
    call fn_01e31dae
    goto .L_01e32222
.L_01e3221c:
    r0 = h[r6 + 44] (u)
    r1 = 1
.L_01e32220:
    call fn_01e31fa2
.L_01e32222:
    sp += 16
    {pc, r12-r4} = [sp++]
#endif /* REPLACE_fn_01e31fcc */
#ifndef REPLACE_fn_01e32226

/* sub_01e32226 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e32226 */
.globl fn_01e32226
.type fn_01e32226, @function
fn_01e32226:
    [--sp] = rets
    r0 = [r0 + 16]
    if (r0 == 0) goto .L_01e32234
    r1 = h[r0 + 44] (u)
    r2 = h[r0 + 20] (u)
    r0 = 145
    call fn_01e31f5e
.L_01e32234:
    pc = [sp++]
#endif /* REPLACE_fn_01e32226 */
    .byte 0x00, 0x00
/* embedded_rodata: rodata_sensor_ops_ptrs (0x01e32238..0x01e3225c) */
.globl emb_01e32238
emb_01e32238:
    .long ro_01e37783
    .long ro_01e38020
    .long g_ram_0a08
.globl emb_01e32244
emb_01e32244:
    .long fn_01e080c0
    .long fn_01e0927e
.globl emb_01e3224c
emb_01e3224c:
    .long fn_01e090bc
    .long fn_01e0c47c
    .long fn_01e0c7c4
    .long fn_01e0c994
#ifndef REPLACE_fn_01e3225c

/* sub_01e3225c (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e3225c */
.globl fn_01e3225c
.type fn_01e3225c, @function
fn_01e3225c:
    [--sp] = {rets, r5, r4}
    r4 = r0
    call fn_02005860
    r0 = 0
    r1 = g_ram_3cb0
.L_01e3226c:
    r2 = r0 << 3
    r3 = r2 + r1
    r2 = [r3 + 164]
    r3 = r3 + 164
    if (r2 == r3) goto .L_01e3228e
.L_01e3227c:
    r5 = h[r2 + 28] (u)
    if (r5 == r4) goto .L_01e3228a
    r2 = [r2 + 0]
    if (r2 != r3) goto .L_01e3227c
    goto .L_01e3228e
.L_01e3228a:
    [r2 + 24] |= 16777216
.L_01e3228e:
    r0 += 1
    if (r0 != 2) goto .L_01e3226c
    {rets, r5, r4} = [sp++]
    goto fn_02005864
#endif /* REPLACE_fn_01e3225c */
#ifndef REPLACE_fn_01e3229a

/* sub_01e3229a (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e3229a */
.globl fn_01e3229a
.type fn_01e3229a, @function
fn_01e3229a:
    [--sp] = {rets, r9-r4}
    r4 = 1000
    r9 = 0
    r8 = g_ram_3cb0
.L_01e322a8:
    r0 = r9 << 3
    r0 += r8
    r7 = [r0 + 164]
    r6 = r0 + 164
    if (r7 == r6) goto .L_01e322dc
.L_01e322ba:
    r0 = b[r7 + 27] (u)
    if ((r0 & 1) != 0) goto .L_01e322d6
    r5 = [r7 + 20]
    call fn_020056a0
    r0 = r5 - r0
    ifs (r0 > 1) goto .L_01e322ce
    r0 = 1
.L_01e322ce:
    if (r4 > r0) goto .L_01e322d4
    r0 = r4
.L_01e322d4:
    r4 = r0
.L_01e322d6:
    r7 = [r7 + 0]
    if (r7 != r6) goto .L_01e322ba
.L_01e322dc:
    r9 += 1
    if (r9 != 2) goto .L_01e322a8
    r5 = g_ram_0a78
    r6 = [r5 + 0]
    if (r6 == r5) goto .L_01e32310
.L_01e322ee:
    r0 = b[r6 + 27] (u)
    if ((r0 & 1) != 0) goto .L_01e3230a
    r7 = [r6 + 20]
    call fn_020056a0
    r0 = r7 - r0
    ifs (r0 > 1) goto .L_01e32302
    r0 = 1
.L_01e32302:
    if (r4 > r0) goto .L_01e32308
    r0 = r4
.L_01e32308:
    r4 = r0
.L_01e3230a:
    r6 = [r6 + 0]
    if (r6 != r5) goto .L_01e322ee
.L_01e32310:
    r0 = r4
    {pc, r9-r4} = [sp++]
#endif /* REPLACE_fn_01e3229a */
#ifndef REPLACE_fn_01e32314

/* tk5_settime_list_insert_key24 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e32314 */
.globl fn_01e32314
.type fn_01e32314, @function
fn_01e32314:
.globl tk5_settime_list_insert_key24
.set tk5_settime_list_insert_key24, fn_01e32314
    [--sp] = {rets, r4}
    r2 = [r1 + 0]
    if (r2 == r1) goto .L_01e32332
    r3 = [r0 + 24]
    r3 = r3 & 16777215
.L_01e32322:
    r4 = [r2 + 24]
    r4 = r4 & 16777215
    if (r3 < r4) goto .L_01e32338
    r2 = [r2 + 0]
    if (r2 != r1) goto .L_01e32322
.L_01e32332:
    r3 = [r1 + 4]
    [r1 + 4] = r0
    goto .L_01e3233e
.L_01e32338:
    r3 = [r2 + 4]
    [r2 + 4] = r0
    r1 = r2
.L_01e3233e:
    [r0 + 0] = r1
    [r0 + 4] = r3
    [r3 + 0] = r0
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e32314 */
#ifndef REPLACE_fn_01e32346

/* sub_01e32346 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e32346 */
.globl fn_01e32346
.type fn_01e32346, @function
fn_01e32346:
    [--sp] = {rets, r9-r4}
    r8 = r3
    r5 = r2
    r9 = r1
    r4 = r0
    call fn_02005860
    r0 = 0
    r6 = g_ram_33c4
.L_01e3235c:
    r1 = b[r6 + 31] (u)
    if (r1 == 0) goto .L_01e3237a
    r0 += 1
    r6 += 32
    if (r0 < 10) goto .L_01e3235c
    call fn_02005864
    r0 = 32
    call fn_01e32b3a
    r6 = r0
    if (r6 != 0) goto .L_01e32382
    r7 = 0
    goto .L_01e3242c
.L_01e3237a:
    r0 = 1
    b[r6 + 31] = r0
    call fn_02005864
.L_01e32382:
    r7 = 0
    [r6 + 12] = r7
    [r6 + 8] = r4
    r0 = [r6 + 24]
    b[r6 + 30] = r7
    r1 = r9 & 16777215
    r2 = r5 << 25
    r2 = r2 & 33554432
    r1 |= r2
    r0 = r0 & 4227858432
    r0 |= r1
    [r6 + 24] = r0
    call fn_020056a0
    r0 += r9
    [r6 + 20] = r0
    r0 = g_ram_38b0
    r1 = h[r0 + 82] (u)
    r1 += 1
    h[r0 + 82] = r1
    r2 = r1.l (u)
    h[r6 + 28] = r1
    if (r2 == 0) goto .L_01e323c2
    if (r6 != 0) goto .L_01e323ca
    goto .L_01e3242c
.L_01e323c2:
    r1 = 1
    h[r6 + 28] = r1
    h[r0 + 82] = r1
.L_01e323ca:
    call fn_02005860
    r1 = h[r6 + 28] (u)
    r0 = g_ram_3cb0
.L_01e323d6:
    r2 = 0
.L_01e323d8:
    r3 = r2 << 3
    r4 = r3 + r0
    r3 = [r4 + 164]
    r4 = r4 + 164
    if (r3 == r4) goto .L_01e323f6
.L_01e323e8:
    r5 = h[r3 + 28] (u)
    r7 = r1.l (u)
    if (r7 == r5) goto .L_01e32404
    r3 = [r3 + 0]
    if (r3 != r4) goto .L_01e323e8
.L_01e323f6:
    r7 = r1.l (u)
    r2 += 1
    if (r7 == 0) goto .L_01e32402
    ifs (r2 <= 1) goto .L_01e323d8
    goto .L_01e3240a
.L_01e32402:
    r1 = 0
.L_01e32404:
    r1 += 1
    h[r6 + 28] = r1
    goto .L_01e323d6
.L_01e3240a:
    r1 = r8 << 3
    r0 += r1
    r4 = r0 + 164
    call fn_01e3229a
    r5 = r0
    r0 = r6
    r1 = r4
    call fn_01e32314
    if (r5 <= r9) goto .L_01e32428
    r0 = r9
    call fn_01e00950
.L_01e32428:
    call fn_02005864
.L_01e3242c:
    r0 = r7
    {pc, r9-r4} = [sp++]
#endif /* REPLACE_fn_01e32346 */
#ifndef REPLACE_fn_01e32430

/* tk5_obj_setup_path_b (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e32430 */
.globl fn_01e32430
.type fn_01e32430, @function
fn_01e32430:
.globl tk5_obj_setup_path_b
.set tk5_obj_setup_path_b, fn_01e32430
    [--sp] = rets
    r3 = r2
    r2 = rets
    r2 = 0
    call fn_01e32346
    r0 = r0.l (u)
    pc = [sp++]
#endif /* REPLACE_fn_01e32430 */
#ifndef REPLACE_fn_01e32440

/* sub_01e32440 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e32440 */
.globl fn_01e32440
.type fn_01e32440, @function
fn_01e32440:
    goto fn_01e3225c
#endif /* REPLACE_fn_01e32440 */
#ifndef REPLACE_fn_01e32442

/* sub_01e32442 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e32442 */
.globl fn_01e32442
.type fn_01e32442, @function
fn_01e32442:
    [--sp] = {rets, r8-r4}
    r6 = r3
    r8 = r2
    r7 = r1
    r4 = r0
    call fn_02005860
    r0 = 0
    r5 = g_ram_33c4
.L_01e32458:
    r1 = b[r5 + 31] (u)
    if (r1 == 0) goto .L_01e32476
    r0 += 1
    r5 += 32
    if (r0 < 10) goto .L_01e32458
    call fn_02005864
    r0 = 32
    call fn_01e32b3a
    r5 = r0
    if (r5 != 0) goto .L_01e3247e
    r4 = 0
    goto .L_01e32538
.L_01e32476:
    r0 = 1
    b[r5 + 31] = r0
    call fn_02005864
.L_01e3247e:
    [r5 + 12] = r4
    [r5 + 8] = r7
    r0 = [r5 + 24]
    r1 = 0
    b[r5 + 30] = r1
    r1 = r8 & 16777215
    r2 = r6 << 25
    r2 = r2 & 33554432
    r1 |= r2
    r0 = r0 & 4227858432
    r0 |= r1
    [r5 + 24] = r0
    call fn_020056a0
    r0 += r8
    [r5 + 20] = r0
    call fn_020056a8
    [r5 + 16] = r0
    if (r0 == 0) goto .L_01e324be
    r0 = icfg
    if ((r0 & 255) != 0) goto .L_01e324be
    r0 = [r5 + 16]
    call fn_01e32ca8
    if (r0 == 0) goto .L_01e324c6
.L_01e324be:
    r0 = ro_01e378a8
    [r5 + 16] = r0
.L_01e324c6:
    r0 = g_ram_38b0
    r1 = h[r0 + 82] (u)
    r1 += 1
    h[r0 + 82] = r1
    r2 = r1.l (u)
    h[r5 + 28] = r1
    if (r2 != 0) goto .L_01e324e4
    r1 = 1
    h[r5 + 28] = r1
    h[r0 + 82] = r1
.L_01e324e4:
    call fn_02005860
    call fn_01e3229a
    r4 = h[r5 + 28] (u)
    r1 = g_ram_0a78
    r2 = [r1 + 0]
    goto .L_01e324fc
.L_01e324f6:
    r3 = r4
.L_01e324f8:
    r4 = r3 + 1
    h[r5 + 28] = r4
.L_01e324fc:
    if (r2 == r1) goto .L_01e32510
    r3 = r2
.L_01e32502:
    r6 = h[r3 + 28] (u)
    r7 = r4.l (u)
    if (r7 == r6) goto .L_01e324f6
    r3 = [r3 + 0]
    if (r3 != r1) goto .L_01e32502
.L_01e32510:
    r6 = r4.l (u)
    r3 = 0
    if (r6 == 0) goto .L_01e324f8
    r2 = [r1 + 4]
    [r1 + 4] = r5
    [r5 + 0] = r1
    [r5 + 4] = r2
    [r2 + 0] = r5
    if (r0 <= r8) goto .L_01e3252a
    r0 = r8
    call fn_01e00950
.L_01e3252a:
    call fn_02005864
    r0 = g_ram_4240
    call rom_os_sem_post
.L_01e32538:
    r0 = r4.l (u)
    {pc, r8-r4} = [sp++]
#endif /* REPLACE_fn_01e32442 */
#ifndef REPLACE_fn_01e3253c

/* tk5_fatfs_call_3253c (jieli_sdk_ble, jieli_sdk) @ 0x01e3253c */
.globl fn_01e3253c
.type fn_01e3253c, @function
fn_01e3253c:
.globl tk5_fatfs_call_3253c
.set tk5_fatfs_call_3253c, fn_01e3253c
    r3 = rets
    r3 = 0
    goto fn_01e32442
#endif /* REPLACE_fn_01e3253c */
#ifndef REPLACE_fn_01e32544

/* sub_01e32544 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e32544 */
.globl fn_01e32544
.type fn_01e32544, @function
fn_01e32544:
    [--sp] = {rets, r4}
    r4 = r0
    call fn_02005860
    r1 = g_ram_0a78
    r0 = [r1 + 0]
    if (r0 == r1) goto .L_01e3256a
.L_01e32558:
    r2 = h[r0 + 28] (u)
    if (r2 == r4) goto .L_01e32566
    r0 = [r0 + 0]
    if (r0 != r1) goto .L_01e32558
    goto .L_01e3256a
.L_01e32566:
    [r0 + 24] |= 16777216
.L_01e3256a:
    if (r0 == r1) goto .L_01e3258a
    r0 = [r0 + 16]
    if (r0 != 0) goto .L_01e32578
    r0 = ro_01e378a8
.L_01e32578:
    r1 = r4 | 3145728
    call rom_os_taskq_del_type
    r0 = g_ram_4240
    call rom_os_sem_post
.L_01e3258a:
    {rets, r4} = [sp++]
    goto fn_02005864
#endif /* REPLACE_fn_01e32544 */
#ifndef REPLACE_fn_01e32590

/* tk5_settime_half_flag_pre (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e32590 */
.globl fn_01e32590
.type fn_01e32590, @function
fn_01e32590:
.globl tk5_settime_half_flag_pre
.set tk5_settime_half_flag_pre, fn_01e32590
    goto fn_01e32544
#endif /* REPLACE_fn_01e32590 */
#ifndef REPLACE_fn_01e32592

/* sub_01e32592 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e32592 */
.globl fn_01e32592
.type fn_01e32592, @function
fn_01e32592:
    if (r2 > 3) goto .L_01e32598
    r2 = 3
.L_01e32598:
    r3 = rets
    r3 = 1
    goto fn_01e32442
#endif /* REPLACE_fn_01e32592 */
#ifndef REPLACE_fn_01e325a0

/* sub_01e325a0 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e325a0 */
.globl fn_01e325a0
.type fn_01e325a0, @function
fn_01e325a0:
    goto fn_01e32544
#endif /* REPLACE_fn_01e325a0 */
#ifndef REPLACE_fn_01e325a2

/* tk5_obj_setup_if_flag (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e325a2 */
.globl fn_01e325a2
.type fn_01e325a2, @function
fn_01e325a2:
.globl tk5_obj_setup_if_flag
.set tk5_obj_setup_if_flag, fn_01e325a2
    [--sp] = rets
    r3 = r2
    r2 = rets
    r2 = 1
    call fn_01e32346
    r0 = r0.l (u)
    pc = [sp++]
#endif /* REPLACE_fn_01e325a2 */
#ifndef REPLACE_fn_01e325b2

/* sub_01e325b2 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e325b2 */
.globl fn_01e325b2
.type fn_01e325b2, @function
fn_01e325b2:
    [--sp] = {rets, r11-r4}
    r10 = r1
    r5 = r0
    call fn_02005860
    r9 = r10 & 16777215
    r4 = 0
    call fn_01e3229a
    r8 = r0
    r11 = g_ram_3cb0
.L_01e325cc:
    r0 = r4 << 3
    r0 += r11
    r6 = [r0 + 164]
    r7 = r0 + 164
    if (r6 == r7) goto .L_01e3260c
.L_01e325dc:
    r0 = h[r6 + 28] (u)
    if (r0 == r5) goto .L_01e325ea
    r6 = [r6 + 0]
    if (r6 != r7) goto .L_01e325dc
    goto .L_01e3260c
.L_01e325ea:
    r0 = [r6 + 24]
    r0 = r0 & 4278190080
    r0 = r0 | r9
    [r6 + 24] = r0
    call fn_020056a0
    r0 += r10
    [r6 + 20] = r0
    r0 = [r6 + 0]
    r1 = [r6 + 4]
    [r0 + 4] = r1
    [r1 + 0] = r0
    r0 = r6
    r1 = r7
    call fn_01e32314
.L_01e3260c:
    r4 += 1
    if (r4 != 2) goto .L_01e325cc
    if (r8 <= r10) goto .L_01e3261c
    r0 = r10
    call fn_01e00950
.L_01e3261c:
    {rets, r11-r4} = [sp++]
    goto fn_02005864
#endif /* REPLACE_fn_01e325b2 */
#ifndef REPLACE_fn_01e32622

/* sub_01e32622 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e32622 */
.globl fn_01e32622
.type fn_01e32622, @function
fn_01e32622:
    [--sp] = {rets, r7-r4}
    r4 = r1
    r6 = r0
    call fn_02005860
    call fn_01e3229a
    r1 = g_ram_0a78
    r7 = [r1 + 0]
    r5 = r0
    if (r7 == r1) goto .L_01e3265c
.L_01e3263c:
    r0 = h[r7 + 28] (u)
    if (r0 == r6) goto .L_01e3264a
    r7 = [r7 + 0]
    if (r7 != r1) goto .L_01e3263c
    goto .L_01e3265c
.L_01e3264a:
    r0 = b[r7 + 27] (u)
    r1 = r4
    r1 <= insert(r0, p:24, l:8)
    [r7 + 24] = r1
    call fn_020056a0
    r0 += r4
    [r7 + 20] = r0
.L_01e3265c:
    if (r5 <= r4) goto .L_01e32666
    r0 = r4
    call fn_01e00950
.L_01e32666:
    call fn_02005864
    r0 = g_ram_4240
    {rets, r7-r4} = [sp++]
    goto rom_os_sem_post
#endif /* REPLACE_fn_01e32622 */
#ifndef REPLACE_fn_01e32676

/* sub_01e32676 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e32676 */
.globl fn_01e32676
.type fn_01e32676, @function
fn_01e32676:
    r0 = g_ram_0a74
    r0 = [r0 + 0]
    r0 = r0 * 10
    rts
#endif /* REPLACE_fn_01e32676 */
#ifndef REPLACE_fn_01e32684

/* sub_01e32684 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e32684 */
.globl fn_01e32684
.type fn_01e32684, @function
fn_01e32684:
    [--sp] = {rets, r4}
    r4 = r0
    call fn_02005860
    r1 = [r4 + 0]
    r2 = [r4 + 4]
    [r1 + 4] = r2
    r0 = g_ram_33c4
    [r2 + 0] = r1
    if (r4 < r0) goto fn_01e326b0
    r0 = r0 + 320
    if (r4 >= r0) goto fn_01e326b0
    r0 = 0
    b[r4 + 31] = r0
    {rets, r4} = [sp++]
    goto fn_02005864
#endif /* REPLACE_fn_01e32684 */
#ifndef REPLACE_fn_01e326b0

/* sub_01e326b0 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e326b0 */
.globl fn_01e326b0
.type fn_01e326b0, @function
fn_01e326b0:
    call fn_02005864
    r0 = r4
    {rets, r4} = [sp++]
    goto fn_01e32b90
#endif /* REPLACE_fn_01e326b0 */
#ifndef REPLACE_fn_01e326bc

/* sub_01e326bc (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e326bc */
.globl fn_01e326bc
.type fn_01e326bc, @function
fn_01e326bc:
    [--sp] = {rets, r11-r4}
    call fn_02005860
    r5 = 0
    r8 = g_ram_3cb0
    r11 = 1073741825
    r9 = 2952790026
    r10 = 1342177270
.L_01e326dc:
    r0 = r5 << 3
    r0 += r8
    r7 = [r0 + 164]
    r6 = r0 + 164
    if (r7 == r6) goto .L_01e3275a
.L_01e326ec:
    r4 = r7
    r0 = b[r4 + 27] (u)
    r7 = [r4 + 0]
    if ((r0 & 1) != 0) goto .L_01e3274a
    call fn_02005640
    r1 = [r4 + 20]
    r0 += 1
    r0 = r0 >> 1
    if (r1 <= r0) goto .L_01e32716
    r2 = r1 - r0
    if (r2 < r11) goto .L_01e32716
    r2 = r1 + r9
    if (r1 > r10) goto .L_01e32714
    r2 = r0
.L_01e32714:
    [r4 + 20] = r2
.L_01e32716:
    call fn_02005640
    r1 = [r4 + 20]
    r0 += 1
    r0 = r0 >> 1
    ifs (r0 < r1) goto .L_01e32756
    call fn_02005864
    r1 = [r4 + 8]
    if (r1 == 0) goto .L_01e32730
    r0 = [r4 + 12]
    call r1
.L_01e32730:
    call fn_02005860
    r0 = b[r4 + 27] (u)
    if ((r0 & 2) != 0) goto .L_01e3274a
    call fn_020056a0
    r1 = [r4 + 24]
    r1 = r1 & 16777215
    r0 += r1
    [r4 + 20] = r0
    goto .L_01e32756
.L_01e3274a:
    call fn_02005864
    r0 = r4
    call fn_01e32684
    call fn_02005860
.L_01e32756:
    if (r7 != r6) goto .L_01e326ec
.L_01e3275a:
    r5 += 1
    if (r5 != 2) goto .L_01e326dc
    call fn_01e3229a
    call fn_01e00950
    call fn_02005864
    r0 = g_ram_4240
    {rets, r11-r4} = [sp++]
    goto rom_os_sem_post
#endif /* REPLACE_fn_01e326bc */
#ifndef REPLACE_fn_01e32776

/* sub_01e32776 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e32776 */
.globl fn_01e32776
.type fn_01e32776, @function
fn_01e32776:
    [--sp] = rets
    r0 = g_ram_4240
    r1 = 0
    call rom_os_sem_create
    r0 = fn_01e327e8
    r2 = ro_01e37847
    r1 = 0
    call fn_01e34224
    r0 = g_ram_3d54
    [r0 + 0] = r0
    [r0 + 4] = r0
    r1 = r0 + 8
    [r0 + 8] = r1
    [r0 + 12] = r1
    {rets} = [sp++]
    goto fn_01e131d0
#endif /* REPLACE_fn_01e32776 */
#ifndef REPLACE_fn_01e327ac

/* sub_01e327ac (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e327ac */
.globl fn_01e327ac
.type fn_01e327ac, @function
fn_01e327ac:
    r0 = g_ram_3cb0
    r1 = [r0 + 172]
    r2 = r0 + 172
    r0 = 1
    if (r1 == r2) goto .L_01e327c2
    r0 = 0
.L_01e327c2:
    rts
#endif /* REPLACE_fn_01e327ac */
#ifndef REPLACE_fn_01e327c4

/* sub_01e327c4 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e327c4 */
.globl fn_01e327c4
.type fn_01e327c4, @function
fn_01e327c4:
    r2 = [r0 + 0]
    r3 = [r0 + 4]
    [r2 + 4] = r3
    r1 = g_ram_33c4
    [r3 + 0] = r2
    if (r0 < r1) goto fn_01e327e4
    r1 = r1 + 320
    if (r0 >= r1) goto fn_01e327e4
    r1 = 0
    b[r0 + 31] = r1
    rts
#endif /* REPLACE_fn_01e327c4 */
#ifndef REPLACE_fn_01e327e4

/* sub_01e327e4 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e327e4 */
.globl fn_01e327e4
.type fn_01e327e4, @function
fn_01e327e4:
    goto fn_01e32b90
#endif /* REPLACE_fn_01e327e4 */
#ifndef REPLACE_fn_01e327e8

/* sub_01e327e8 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e327e8 */
.globl fn_01e327e8
.type fn_01e327e8, @function
fn_01e327e8:
    sp += -16
    r7 = g_ram_0a78
    r8 = g_ram_4240
    r14 = 0
    r9 = 10
    r13 = 1073741825
    r11 = r9 + 2952790016
    r12 = 1342177270
    r15 = 1
    r10 = ro_01e378a8
    r4 = g_ram_33c4
.L_01e32818:
    call fn_02005860
    r6 = [r7 + 0]
    if (r6 == r7) goto .L_01e328d8
.L_01e32822:
    r5 = r6
    r0 = b[r5 + 27] (u)
    r6 = [r5 + 0]
    if ((r0 & 1) != 0) goto .L_01e328ae
    call fn_02005640
    r1 = [r5 + 20]
    r0 += 1
    r0 = r0 >> 1
    r2 = r1 - r0
    if (r1 <= r0) goto .L_01e3284e
    if (r2 < r13) goto .L_01e3284e
    r2 = r1 + r11
    if (r1 > r12) goto .L_01e3284a
    r2 = r0
.L_01e3284a:
    [r5 + 20] = r2
    r1 = r2
.L_01e3284e:
    ifs (r0 < r1) goto .L_01e328d2
    b[r5 + 30] = r15
    r0 = [r5 + 8]
    [sp] = r0
    [sp+4] = r15
    r0 = [r5 + 12]
    [sp+8] = r0
    r0 = [r5 + 16]
    r1 = h[r5 + 28] (u)
    r1 = r1 | 3145728
    r3 = sp + 0
    r2 = 3
    call rom_os_taskq_post_type
    b[r5 + 30] = r14
    if (r0 == 14) goto .L_01e3287e
    if (r0 != 4) goto .L_01e32892
.L_01e3287e:
    [r5 + 16] = r10
    r0 = h[r5 + 28] (u)
    r1 = r0 | 3145728
    r3 = sp + 0
    r2 = 3
    r0 = r10
    call rom_os_taskq_post_type
.L_01e32892:
    if (r0 == 21) goto .L_01e328d2
    if (r0 != 0) goto .L_01e328ce
    r0 = b[r5 + 27] (u)
    if ((r0 & 2) != 0) goto .L_01e328ce
    call fn_020056a0
    r1 = [r5 + 24]
    r1 = r1 & 16777215
    r0 += r1
    [r5 + 20] = r0
    goto .L_01e328d2
.L_01e328ae:
    r0 = [r5 + 4]
    [r6 + 4] = r0
    [r0 + 0] = r6
    if (r5 < r4) goto .L_01e328c6
    r0 = r4 + 320
    if (r5 >= r0) goto .L_01e328c6
    b[r5 + 31] = r14
    goto .L_01e328d2
.L_01e328c6:
    r0 = r5
    call fn_01e32b90
    goto .L_01e328d2
.L_01e328ce:
    r0 = r5
    call fn_01e327c4
.L_01e328d2:
    if (r6 != r7) goto .L_01e32822
    r6 = [r7 + 0]
.L_01e328d8:
    if (r6 == r7) goto .L_01e328f0
    r0 = -1
.L_01e328de:
    r5 = [r6 + 20]
    if (r0 > r5) goto .L_01e328e6
    r5 = r0
.L_01e328e6:
    r6 = [r6 + 0]
    r0 = r5
    if (r6 != r7) goto .L_01e328de
    goto .L_01e328f2
.L_01e328f0:
    r5 = -1
.L_01e328f2:
    call fn_01e3229a
    call fn_01e00950
    call fn_02005864
    if (r5 == -1) goto .L_01e32910
    call fn_020056a0
    r0 = r5 - r0
    if (r0 < 10) goto .L_01e32914
    r1 = r0 / r9 (u)
    goto .L_01e32916
.L_01e32910:
    r1 = 0
    goto .L_01e32916
.L_01e32914:
    r1 = 2
.L_01e32916:
    r0 = r8
    call rom_os_sem_pend
    goto .L_01e32818
#endif /* REPLACE_fn_01e327e8 */
#ifndef REPLACE_fn_01e3291e

/* tk5_settime_rom_unlock (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e3291e */
.globl fn_01e3291e
.type fn_01e3291e, @function
fn_01e3291e:
.globl tk5_settime_rom_unlock
.set tk5_settime_rom_unlock, fn_01e3291e
    [--sp] = {rets, r5, r4}
    r4 = r1
    r5 = r0
    call fn_02005860
    r0 = g_ram_0a78
    r1 = [r0 + 0]
    if (r1 == r0) goto .L_01e32942
.L_01e32934:
    r2 = h[r1 + 28] (u)
    if (r2 != r5) goto .L_01e3293c
    [r1 + 12] = r4
.L_01e3293c:
    r1 = [r1 + 0]
    if (r1 != r0) goto .L_01e32934
.L_01e32942:
    {rets, r5, r4} = [sp++]
    goto fn_02005864
#endif /* REPLACE_fn_01e3291e */
#ifndef REPLACE_fn_01e32948

/* sub_01e32948 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e32948 */
.globl fn_01e32948
.type fn_01e32948, @function
fn_01e32948:
    [--sp] = {rets, r5, r4}
    r4 = r0
    call fn_02005860
    r0 = g_ram_0a78
    r5 = [r0 + 0]
    if (r5 == r0) goto .L_01e32978
.L_01e3295c:
    r1 = h[r5 + 28] (u)
    if (r1 == r4) goto .L_01e3296a
    r5 = [r5 + 0]
    if (r5 != r0) goto .L_01e3295c
    goto .L_01e32978
.L_01e3296a:
    call fn_020056a0
    r1 = [r5 + 24]
    r1 = r1 & 16777215
    r0 += r1
    [r5 + 20] = r0
.L_01e32978:
    call fn_02005864
    r0 = g_ram_4240
    {rets, r5, r4} = [sp++]
    goto rom_os_sem_post
#endif /* REPLACE_fn_01e32948 */
