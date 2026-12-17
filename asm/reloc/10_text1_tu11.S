/* Phase 1 relocatable text1 TU 11 */
.section .text1.tu_11, "ax", @progbits
#ifndef REPLACE_fn_01e2bcb6

/* sub_01e2bcb6 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2bcb6 */
.globl fn_01e2bcb6
.type fn_01e2bcb6, @function
fn_01e2bcb6:
    [--sp] = {rets, r4}
    sp += -12
    r4 = sp + 4
    [sp] = r4
    call fn_01e2babe
    r1 = [sp+8]
    r0 = [sp+4]
    sp += 12
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e2bcb6 */
#ifndef REPLACE_fn_01e2bcca

/* sub_01e2bcca (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2bcca */
.globl fn_01e2bcca
.type fn_01e2bcca, @function
fn_01e2bcca:
    [--sp] = {rets, r5, r4}
    r3 = r0 & 2147483647
    r1 = r3 - 8388608
    r1 = r1 >> 24
    r4 = r0 & 2147483648
    if (r1 > 126) goto .L_01e2bce8
    r0 = r3 << 29
    r1 = r3 >> 3
    r1 = r1 + 939524096
    goto .L_01e2bd1e
.L_01e2bce8:
    if (r3 < 2139095040) goto .L_01e2bcfc
    r1 = r0 >> 3
    r2 = 2146435072
    r1 |= r2
    r0 = r0 << 29
    goto .L_01e2bd1e
.L_01e2bcfc:
    if (r3 == 0) goto .L_01e2bd1a
    r5 = clz(r3)
    r2 = r5 + 21
    r1 = 0
    r0 = r3
    call fn_01e2ae76
    r1 ^= 1048576
    r2 = 905
    r2 = r2 - r5
    r2 = r2 << 20
    r1 |= r2
    goto .L_01e2bd1e
.L_01e2bd1a:
    r0 = 0
    r1 = 0
.L_01e2bd1e:
    r1 |= r4
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e2bcca */
#ifndef REPLACE_fn_01e2bd22

/* sub_01e2bd22 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2bd22 */
.globl fn_01e2bd22
.type fn_01e2bd22, @function
fn_01e2bd22:
    r1 = r0
    r0 = 0
    ifs (r1 < 0) goto .L_01e2bd56
    r2 = uextra(r1, p:23, l:8)
    if (r2 < 127) goto .L_01e2bd56
    r3 = r2 + -127
    r0 = -1
    if (r3 > 31) goto .L_01e2bd56
    r0 = r0 + 8388608
    r0 &= r1
    r0 |= 8388608
    ifs (r3 > 22) goto .L_01e2bd50
    r1 = 150 - r2
    r0 >>= r1
    rts
.L_01e2bd50:
    r1 = r2 + -150
    r0 <<= r1
.L_01e2bd56:
    rts
#endif /* REPLACE_fn_01e2bd22 */
#ifndef REPLACE_fn_01e2bd58

/* sub_01e2bd58 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2bd58 */
.globl fn_01e2bd58
.type fn_01e2bd58, @function
fn_01e2bd58:
    [--sp] = {rets, r4}
    if (r0 == 0) goto fn_01e2bd7e
    r1 = clz(r0)
    r4 = r1 ^ 31
    r2 = 52 - r4
    r1 = 0
    call fn_01e2ae76
    r1 ^= 1048576
    r2 = r4 << 20
    .short 0xb281 /* exact-enc: r1 = r1 + r2 */
    r2 = 1072693248
    .short 0xb281 /* exact-enc: r1 = r1 + r2 */
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e2bd58 */
#ifndef REPLACE_fn_01e2bd7e

/* sub_01e2bd7e (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2bd7e */
.globl fn_01e2bd7e
.type fn_01e2bd7e, @function
fn_01e2bd7e:
    r0 = 0
    r1 = 0
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e2bd7e */
#ifndef REPLACE_fn_01e2bd84

/* tk5_algo_f60_prep (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2bd84 */
.globl fn_01e2bd84
.type fn_01e2bd84, @function
fn_01e2bd84:
.globl tk5_algo_f60_prep
.set tk5_algo_f60_prep, fn_01e2bd84
    [--sp] = {rets, r4}
    if (r0 == 0) goto .L_01e2bd9e
    r1 = clz(r0)
    r1 = r1 ^ 31
    if (r1 > 23) goto .L_01e2bda2
    r2 = 23 - r1
    r0 <<= r2
    r0 ^= 8388608
    goto .L_01e2bdce
.L_01e2bd9e:
    r0 = 0
    {pc, r4} = [sp++]
.L_01e2bda2:
    r2 = 55 - r1
    r3 = r0 << r2
    r2 = 1
    if (r3 > 2147483648) goto .L_01e2bdb4
    r2 = 0
.L_01e2bdb4:
    r4 = r1 + -23
    r0 >>= r4
    r4 = r2 + r0
    r4 = r4 & 1
    if (r3 == 2147483648) goto .L_01e2bdc8
    r4 = 0
.L_01e2bdc8:
    r0 ^= 8388608
    .short 0xb080 /* exact-enc: r0 = r0 + r2 */
    .short 0xb100 /* exact-enc: r0 = r0 + r4 */
.L_01e2bdce:
    r1 = r1 << 23
    .short 0xb040 /* exact-enc: r0 = r0 + r1 */
    r0 = r0 + 1065353216
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e2bd84 */
#ifndef REPLACE_fn_01e2bdd8

/* sub_01e2bdd8 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2bdd8 */
.globl fn_01e2bdd8
.type fn_01e2bdd8, @function
fn_01e2bdd8:
    [--sp] = {rets, r9-r4}
    r4 = r1
    r1 = r4 & 2147483647
    r2 = 3088056320
    .short 0xb442 /* exact-enc: r2 = r2 + r1 */
    r3 = 3354394624
    .short 0xb643 /* exact-enc: r3 = r3 + r1 */
    r5 = r0
    if (r3 >= r2) goto .L_01e2be12
    r0 = r5 >> 29
    r1 = r5 & 536870911
    r2 = 268435457
    r0 <= insert(r4, p:3, l:29)
    if (r1 < r2) goto .L_01e2be4c
    r1 = r2 + 805306368
    r6 = r0 + r1
    goto .L_01e2bebe
.L_01e2be12:
    r3 = 1
    r2 = 1
    if (r5 == 0) goto .L_01e2be1a
    r2 = 0
.L_01e2be1a:
    r0 = r1 >> 20
    if (r0 < 2047) goto .L_01e2be24
    r3 = 0
.L_01e2be24:
    r6 = 2146435072
    if (r1 == r6) goto .L_01e2be30
    r2 = r3
.L_01e2be30:
    if (r2 != 0) goto .L_01e2be5c
    r0 = r5 >> 29
    r0 <= insert(r4, p:3, l:29)
    r1 = 4194303
    r0 &= r1
    r1 = 2143289344
    r6 = r0 | r1
    goto .L_01e2bebe
.L_01e2be4c:
    r1 ^= 268435456
    r6 = r0 + 1073741824
    if (r1 != 0) goto .L_01e2bebe
.L_01e2be54:
    r0 = r6 & 1
    .short 0xbc06 /* exact-enc: r6 = r6 + r0 */
    goto .L_01e2bebe
.L_01e2be5c:
    r6 = 2139095040
    if (r0 > 1150) goto .L_01e2bebe
    r1 = 896
    r7 = r1 - r0
    r6 = 0
    ifs (r7 > 51) goto .L_01e2bebe
    r0 = 1048575
    r0 &= r4
    r9 = r0 | 1048576
    r2 = r7 + 1
    r0 = r5
    r1 = r9
    call fn_01e2b662
    r8 = r0
    r6 = r0 >> 29
    r6 <= insert(r1, p:3, l:29)
    r2 = 63 - r7
    r0 = r5
    r1 = r9
    call fn_01e2ae76
    r1 |= r0
    r0 = 1
    if (r1 != 0) goto .L_01e2bea4
    r0 = 0
.L_01e2bea4:
    r0 = r0 | r8
    r0 = r0 & 536870911
    r1 = 268435457
    if (r0 < r1) goto .L_01e2beba
    .short 0x9c16 /* exact-enc: r6 = r6 + 1 */
    goto .L_01e2bebe
.L_01e2beba:
    r0 ^= 268435456
    if (r0 == 0) goto .L_01e2be54
.L_01e2bebe:
    r0 = r4 & 2147483648
    r0 |= r6
    {pc, r9-r4} = [sp++]
#endif /* REPLACE_fn_01e2bdd8 */
    .byte 0x00, 0x00
/* embedded_rodata: rodata_bt_and_crc16_tbl (0x01e2bec8..0x01e2bfc4) */
.globl emb_01e2bec8
emb_01e2bec8:
    .byte 0x01, 0x00, 0x00, 0x00
    .long fn_01e2f554
    .long fn_01e2f570
    .long fn_01e2f572
    .byte 0x00, 0x00, 0x00, 0x00
    .long fn_01e2f5f6
    .byte 0x00, 0x00, 0x00, 0x00
.globl emb_01e2bee4
emb_01e2bee4:
    .long fn_01e2e4e0
    .long fn_01e2e4f6
    .long fn_01e2e512
    .long fn_01e2f532
    .long fn_01e2f536
    .long fn_01e2f53a
    .long fn_01e2f5f8
    .long fn_01e2f5fc
    .long fn_01e2f600
    .long fn_01e2f606
    .long fn_01e2f60a
    .long fn_01e2f60e
    .long fn_01e2f612
    .long fn_01e2f616
    .long fn_01e2f61a
    .long fn_01e2f61e
    .long fn_01e2f622
    .long fn_01e2f626
    .long fn_01e2f62a
    .long fn_01e2f62e
    .long fn_01e2f632
    .long fn_01e2f636
    .long fn_01e2f63a
    .long fn_01e2f63e
.globl emb_01e2bf44
emb_01e2bf44:
    .byte 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
.globl emb_01e2bf4c
emb_01e2bf4c:
    .long ro_01e3789f
    .long ro_01e37902
    .long ro_01e378a3
    .long ro_01e3789e
    .long ro_01e3789d
    .long ro_01e37902
    .long ro_01e37902
    .long ro_01e378a0
    .long ro_01e378a0
    .long ro_01e37959
    .long ro_01e3789e
    .byte 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    .byte 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    .long ro_01e378a3
    .long ro_01e37959
    .long ro_01e378a2
    .long ro_01e378a2
    .long ro_01e37902
.globl emb_01e2bfa4
emb_01e2bfa4:
    .byte 0x00, 0x00, 0x21, 0x10, 0x42, 0x20, 0x63, 0x30, 0x84, 0x40, 0xa5, 0x50, 0xc6, 0x60, 0xe7, 0x70
    .byte 0x08, 0x81, 0x29, 0x91, 0x4a, 0xa1, 0x6b, 0xb1, 0x8c, 0xc1, 0xad, 0xd1, 0xce, 0xe1, 0xef, 0xf1
#ifndef REPLACE_fn_01e2bfc4

/* sub_01e2bfc4 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2bfc4 */
.globl fn_01e2bfc4
.type fn_01e2bfc4, @function
fn_01e2bfc4:
    r0 += r1
    r1 = b[r0 + 1] (u)
    r0 = b[r0 + 0] (u)
    r0 <= insert(r1, p:8, l:24)
    r0 = r0.l (u)
    rts
#endif /* REPLACE_fn_01e2bfc4 */
#ifndef REPLACE_fn_01e2bfd2

/* tk5_fatfs_half_probe (jieli_sdk_ble, jieli_sdk) @ 0x01e2bfd2 */
.globl fn_01e2bfd2
.type fn_01e2bfd2, @function
fn_01e2bfd2:
.globl tk5_fatfs_half_probe
.set tk5_fatfs_half_probe, fn_01e2bfd2
    r1 = [r0 + 0]
    if (r1 == 0) goto .L_01e2bfe2
    r1 = [r0 + 4]
    r1 = [r1 + 0]
    r0 = [r0 + 8]
    if (r1 != r0) goto .L_01e2bfe6
    goto .L_01e2bfe4
.L_01e2bfe2:
    r1 = r0 + 8
.L_01e2bfe4:
    r1 = [r1 + 0]
.L_01e2bfe6:
    r0 = 1
    if (r1 != 0) goto .L_01e2bfec
    r0 = 0
.L_01e2bfec:
    rts
#endif /* REPLACE_fn_01e2bfd2 */
#ifndef REPLACE_fn_01e2bfee

/* sub_01e2bfee (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2bfee */
.globl fn_01e2bfee
.type fn_01e2bfee, @function
fn_01e2bfee:
    r1 = [r0 + 0]
    if (r1 == 0) goto .L_01e2c004
    r1 = [r0 + 4]
    r1 = [r1 + 0]
    r2 = [r0 + 8]
    if (r1 != r2) goto .L_01e2c000
    [r0 + 4] = r1
    r1 = [r1 + 0]
.L_01e2c000:
    [r0 + 8] = r1
    goto .L_01e2c00a
.L_01e2c004:
    [r0 + 0] = 1
    r1 = [r0 + 8]
.L_01e2c00a:
    r0 = r1
    rts
#endif /* REPLACE_fn_01e2bfee */
#ifndef REPLACE_fn_01e2c00e

/* tk5_algo_obj_gate20 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2c00e */
.globl fn_01e2c00e
.type fn_01e2c00e, @function
fn_01e2c00e:
.globl tk5_algo_obj_gate20
.set tk5_algo_obj_gate20, fn_01e2c00e
    [--sp] = rets
    sp += -12
    r3 = r0
    r0 = g_ram_1fc0
    r1 = [r0 + 0]
    r2 = 0
    [sp] = r2
    [sp+4] = r0
    [sp+8] = r1
.L_01e2c024:
    r0 = sp + 0
    call fn_01e2bfd2
    if (r0 == 0) goto .L_01e2c036
    r0 = sp + 0
    call fn_01e2bfee
    r1 = h[r0 + 4] (u)
    if (r1 != r3) goto .L_01e2c024
    goto .L_01e2c038
.L_01e2c036:
    r0 = 0
.L_01e2c038:
    sp += 12
    pc = [sp++]
#endif /* REPLACE_fn_01e2c00e */
#ifndef REPLACE_fn_01e2c03c

/* tk5_fatfs_slot_nibble_half_match (jieli_sdk_ble, jieli_sdk) @ 0x01e2c03c */
.globl fn_01e2c03c
.type fn_01e2c03c, @function
fn_01e2c03c:
.globl tk5_fatfs_slot_nibble_half_match
.set tk5_fatfs_slot_nibble_half_match, fn_01e2c03c
    [--sp] = {rets, r5, r4}
    r2 = g_ram_2350
    r2 = [r2 + 0]
    if (r2 == 0) goto .L_01e2c064
    r2 += 2
    r3 = 0
.L_01e2c04c:
    r4 = h[r2 + 0] (u)
    r5 = r4 >> 4
    if (r5 != r0) goto .L_01e2c05c
    r5 = h[r2 + -2] (u)
    if (r5 == r1) goto .L_01e2c068
.L_01e2c05c:
    r3 += 1
    r2 += 4
    ifs (r3 < 24) goto .L_01e2c04c
.L_01e2c064:
    r0 = 0
    goto .L_01e2c06c
.L_01e2c068:
    r0 = r4 & 15
.L_01e2c06c:
    r0 = r0.l (u)
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e2c03c */
#ifndef REPLACE_fn_01e2c070

/* sub_01e2c070 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2c070 */
.globl fn_01e2c070
.type fn_01e2c070, @function
fn_01e2c070:
    [--sp] = {rets, r6-r4}
    r3 = g_ram_2350
    r3 = [r3 + 0]
    r4 = r1
    if (r3 == 0) goto .L_01e2c0ac
    r5 = r3 + 128
    if (r2 == 0) goto .L_01e2c08c
    r1 = g_ram_2354
    r5 = [r1 + 0]
.L_01e2c08c:
    r1 = r3 + 98
    r2 = 0
    r3 = 0
.L_01e2c094:
    r6 = h[r1 + -2] (u)
    r6 = r6 >> 6
    if (r6 == r0) goto .L_01e2c0b0
    r2 += 1
    r3 += 1
    r1 += 4
    ifs (r3 < 8) goto .L_01e2c094
    r6 = 20
    goto .L_01e2c0ba
.L_01e2c0ac:
    r5 = 0
    goto .L_01e2c0fa
.L_01e2c0b0:
    r0 = r2.b0 (u)
    r6 = 20
    if (r0 > 7) goto .L_01e2c0ba
    r6 = h[r1 + 0] (u)
.L_01e2c0ba:
    call fn_02005860
    r1 = [r5 + 28]
    r0 = [r5 + 24]
    call fn_01e33b7e
    r1 = r1 - r0
    r5 = 0
    r0 = 0
    if (r1 < 7) goto .L_01e2c0f0
    r0 = r6 + 6
    r0 = r0.l (u)
    if (r1 >= r0) goto .L_01e2c0de
    r0 = r1 + -6
    goto .L_01e2c0f0
.L_01e2c0de:
    r2 = r1 % r0 (u)
    r0 = r1 / r0 (u)
    r0 = r0 * r6
    if (r2 < 7) goto .L_01e2c0f0
    r0 += r2
    r0 += -6
.L_01e2c0f0:
    if (r0 < r4) goto .L_01e2c0f6
    r5 = r0
.L_01e2c0f6:
    call fn_02005864
.L_01e2c0fa:
    r0 = r5
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e2c070 */
#ifndef REPLACE_fn_01e2c0fe

/* sub_01e2c0fe (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2c0fe */
.globl fn_01e2c0fe
.type fn_01e2c0fe, @function
fn_01e2c0fe:
    [--sp] = {rets, r12-r4}
    sp += -8
    r4 = g_ram_2350
    r6 = [r4 + 0]
    r12 = r3
    r10 = r2
    r7 = r0
    if (r6 == 0) goto .L_01e2c13e
    r8 = [sp+52]
    r0 = g_ram_2354
    r0 = [r0 + 0]
    h[sp] = r7
    r9 = r6 + 128
    h[sp+2] = r1
    if (r8 == 0) goto .L_01e2c130
    r9 = r0
.L_01e2c130:
    if (r3 == 0) goto .L_01e2c144
    r0 = [sp+48]
    if (r0 == 0) goto .L_01e2c14a
    r5 = r0 << 12
    h[sp+4] = r5
    goto .L_01e2c15e
.L_01e2c13e:
    r4 = -98
    goto .L_01e2c202
.L_01e2c144:
    r4 = -95
    goto .L_01e2c202
.L_01e2c14a:
    r0 = r1 + 1
    r1 = r0.l (u)
    r0 = r7
    call fn_01e2c03c
    r5 = r0 << 12
    h[sp+4] = r5
    if ((r0 & 15) == 0) goto .L_01e2c1fe
.L_01e2c15e:
    r0 = r6 + 98
    r1 = 0
    r2 = 0
.L_01e2c166:
    r3 = h[r0 + -2] (u)
    r3 = r3 >> 6
    if (r3 == r7) goto .L_01e2c17e
    r1 += 1
    r2 += 1
    r0 += 4
    ifs (r2 < 8) goto .L_01e2c166
    r11 = 20
    goto .L_01e2c18a
.L_01e2c17e:
    r1 = r1.b0 (u)
    r11 = 20
    if (r1 > 7) goto .L_01e2c18a
    r11 = h[r0 + 0] (u)
.L_01e2c18a:
    call fn_02005860
    r0 = r7
    r1 = r12
    r2 = r8
    call fn_01e2c070
    if (r0 == 0) goto .L_01e2c1ea
    r8 = 4095
.L_01e2c19c:
    r0 = r12.l (u)
    r4 = r11
    if (r0 > r4) goto .L_01e2c1a8
    r4 = r12
.L_01e2c1a8:
    r0 = r5 >> 12
    r5 = r4
    r5 <= insert(r0, p:12, l:20)
    h[sp+4] = r5
    r1 = sp + 0
    r2 = 6
    r0 = r9
    call fn_01e33b18
    r7 = r0
    r6 = r4 & r8
    r0 = r9
    r1 = r10
    r2 = r6
    call fn_01e33b18
    r0 += r7
    r0 = r0.l (u)
    r1 = r6 + 6
    if (r1 != r0) goto .L_01e2c1f4
    r0 = r4.l (u)
    r12 = r12 - r4
    r1 = r12.l (u)
    r10 += r0
    if (r1 != 0) goto .L_01e2c19c
    r4 = 0
    goto .L_01e2c1ee
.L_01e2c1ea:
    r4 = -97
.L_01e2c1ee:
    call fn_02005864
    goto .L_01e2c202
.L_01e2c1f4:
    call fn_02005864
    r4 = -97
    goto .L_01e2c202
.L_01e2c1fe:
    r4 = -93
.L_01e2c202:
    r0 = r4
    sp += 8
    {pc, r12-r4} = [sp++]
#endif /* REPLACE_fn_01e2c0fe */
#ifndef REPLACE_fn_01e2c208

/* sub_01e2c208 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2c208 */
.globl fn_01e2c208
.type fn_01e2c208, @function
fn_01e2c208:
    r0 = g_ram_2350
    r0 = [r0 + 0]
    if (r0 == 0) goto .L_01e2c224
    r0 += 96
    r1 = 0
.L_01e2c216:
    r2 = h[r0 ++= 4] (u)
    r2 = r2 >> 6
    if (r2 != 0) goto .L_01e2c226
    r1 += 1
    ifs (r1 <= 7) goto .L_01e2c216
.L_01e2c224:
    r2 = 0
.L_01e2c226:
    r0 = r2.l (u)
    rts
#endif /* REPLACE_fn_01e2c208 */
#ifndef REPLACE_fn_01e2c22a

/* sub_01e2c22a (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2c22a */
.globl fn_01e2c22a
.type fn_01e2c22a, @function
fn_01e2c22a:
    [--sp] = {rets, r11-r4}
    r9 = g_ram_2350
    [r9 + 0] = 0
    r5 = r3
    r11 = r2
    r7 = r1
    r4 = r0
    if (r4 == 0) goto .L_01e2c2da
    if (r7 == 0) goto .L_01e2c2da
    r0 = r5 + 195
    if (r2 < r0) goto .L_01e2c24e
    if (r5 > 19) goto .L_01e2c254
.L_01e2c24e:
    {rets, r11-r4} = [sp++]
    goto fn_0200587e
.L_01e2c254:
    call fn_02005860
    [r9 + 0] = r7
    r1 = 0
    r2 = 188
    r6 = 0
    r0 = r7
    call rom_memset
    r8 = r7 + 128
    r10 = r8 + 60
    [r8 + 44] = r10
    h[r8 + 48] = r5
    r0 = 20
.L_01e2c27a:
    r1 = r7 + r6
    r1 += 96
    h[r1 + 2] = r0
    r2 = h[r1 + 0] (u)
    r2 = r2 | 60
    r6 += 4
    h[r1 + 0] = r2
    if (r6 != 32) goto .L_01e2c27a
    r1 = 0
    r2 = 96
    r6 = 0
    r0 = r7
    call rom_memset
    b[r7 + 178] = r6
    r1 = r10 + r5
    r0 = r11 + -188
    r0 = r0 - r5
    r2 = r0.l (u)
    r0 = r8
    call fn_01e33b00
    r0 = r4 + -1
    r0 = r0.l (u)
    r1 = g_ram_effe
    if (r0 > r1) goto .L_01e2c2d6
    r0 = [r9 + 0]
    if (r0 == 0) goto .L_01e2c2d6
    r1 = h[r0 + 96] (u)
    r1 = r1 & 63
    r1 <= insert(r4, p:6, l:16)
    h[r0 + 96] = r1
.L_01e2c2d6:
    call fn_02005864
.L_01e2c2da:
    {pc, r11-r4} = [sp++]
#endif /* REPLACE_fn_01e2c22a */
#ifndef REPLACE_fn_01e2c2dc

/* tk5_fatfs_rom_yield1 (jieli_sdk_ble, jieli_sdk) @ 0x01e2c2dc */
.globl fn_01e2c2dc
.type fn_01e2c2dc, @function
fn_01e2c2dc:
.globl tk5_fatfs_rom_yield1
.set tk5_fatfs_rom_yield1, fn_01e2c2dc
    r0 = ro_01e37895
    r1 = 255
    r2 = 0
    r3 = 0
    goto rom_os_taskq_post_type
#endif /* REPLACE_fn_01e2c2dc */
#ifndef REPLACE_fn_01e2c2ec

/* sub_01e2c2ec (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2c2ec */
.globl fn_01e2c2ec
.type fn_01e2c2ec, @function
fn_01e2c2ec:
    if (r1 == 0) goto .L_01e2c2fc
.L_01e2c2ee:
    r2 = r0
    if (r2 == 0) goto .L_01e2c2fc
    r0 = [r2 + 0]
    if (r0 != r1) goto .L_01e2c2ee
    r0 = [r1 + 0]
    [r2 + 0] = r0
.L_01e2c2fc:
    rts
#endif /* REPLACE_fn_01e2c2ec */
#ifndef REPLACE_fn_01e2c2fe

/* tk5_fatfs_flag_or160_wait (jieli_sdk_ble, jieli_sdk) @ 0x01e2c2fe */
.globl fn_01e2c2fe
.type fn_01e2c2fe, @function
fn_01e2c2fe:
.globl tk5_fatfs_flag_or160_wait
.set tk5_fatfs_flag_or160_wait, fn_01e2c2fe
    r1 = r0
    r0 = g_ram_10c8
    goto fn_01e2c2ec
#endif /* REPLACE_fn_01e2c2fe */
#ifndef REPLACE_fn_01e2c308

/* tk5_fatfs_flag_prep_c2dc (jieli_sdk_ble, jieli_sdk) @ 0x01e2c308 */
.globl fn_01e2c308
.type fn_01e2c308, @function
fn_01e2c308:
.globl tk5_fatfs_flag_prep_c2dc
.set tk5_fatfs_flag_prep_c2dc, fn_01e2c308
    [--sp] = {rets, r4}
    r4 = g_ram_23b4
    r1 = b[r4 + 180] (u)
    if (r1 == 0) goto .L_01e2c336
    r0 = r0 & 15
    r0 = r0 | 160
    b[r4 + 180] = r0
    call fn_01e2c2dc
    goto .L_01e2c32c
.L_01e2c326:
    r0 = 1
    call rom_os_time_dly
.L_01e2c32c:
    r0 = b[r4 + 180] (u)
    if (r0 != 0) goto .L_01e2c326
    r0 = r4
    call fn_01e2c2fe
.L_01e2c336:
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e2c308 */
#ifndef REPLACE_fn_01e2c338

/* sub_01e2c338 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2c338 */
.globl fn_01e2c338
.type fn_01e2c338, @function
fn_01e2c338:
    [--sp] = {r3, r2}
    [--sp] = {rets, r9-r4}
    sp += -36
    r6 = r1
    r4 = r0
    r7 = g_ram_23b4
    r0 = b[r7 + 180] (u)
    if (r0 == 0) goto .L_01e2c37a
    r5 = -99
    ifs (r6 > 5) goto .L_01e2c37e
    r0 = r6 << 16
    r0 |= r4
    [sp+12] = r0
    call fn_02005860
    r1 = [r7 + 40]
    r0 = [r7 + 36]
    call fn_01e33b7e
    r0 = r1 - r0
    r0 = r0 >> 2
    r1 = r6 + 1
    if (r1 <= r0) goto fn_01e2c388
    call fn_02005864
    r5 += -1
    goto .L_01e2c37e
.L_01e2c37a:
    r5 = -94
.globl L_code_01e2c37e
L_code_01e2c37e:
.L_01e2c37e:
    r0 = r5
    sp += 36
    {rets, r9-r4} = [sp++]
    sp += 8
    rts
#endif /* REPLACE_fn_01e2c338 */
#ifndef REPLACE_fn_01e2c388

/* sub_01e2c388 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2c388 */
.globl fn_01e2c388
.type fn_01e2c388, @function
fn_01e2c388:
    r0 = sp + 64
    [sp+8] = r0
    ifs (r1 < 2) goto .L_01e2c3a4
    r0 = sp + 12
    r0 += 4
.L_01e2c394:
    r2 = [sp+8]
    r3 = r2 + 4
    [sp+8] = r3
    r2 = [r2 + 0]
    [r0 ++= 4] = r2
    if (--r6 != 0) goto .L_01e2c394
.L_01e2c3a4:
    r0 = r4 + -3
    if (r0 > 32) goto .L_01e2c3e6
    r5 = 0
    r8 = g_ram_2350
    r6 = g_ram_2354
    tbb [r0]
.Ljtbl_01e2c3bc:
    .byte (.L_01e2c3de - .Ljtbl_01e2c3bc) / 2
    .byte (.L_01e2c3de - .Ljtbl_01e2c3bc) / 2
    .byte (.L_01e2c3e6 - .Ljtbl_01e2c3bc) / 2
    .byte (.L_01e2c3e6 - .Ljtbl_01e2c3bc) / 2
    .byte (.L_01e2c3f8 - .Ljtbl_01e2c3bc) / 2
    .byte (.L_01e2c3e6 - .Ljtbl_01e2c3bc) / 2
    .byte (.L_01e2c40a - .Ljtbl_01e2c3bc) / 2
    .byte (.L_01e2c416 - .Ljtbl_01e2c3bc) / 2
    .byte (.L_01e2c3e6 - .Ljtbl_01e2c3bc) / 2
    .byte (.L_01e2c3e6 - .Ljtbl_01e2c3bc) / 2
    .byte (.L_01e2c3e6 - .Ljtbl_01e2c3bc) / 2
    .byte (.L_01e2c516 - .Ljtbl_01e2c3bc) / 2
    .byte (.L_01e2c3e6 - .Ljtbl_01e2c3bc) / 2
    .byte (.L_01e2c3e6 - .Ljtbl_01e2c3bc) / 2
    .byte (.L_01e2c3e6 - .Ljtbl_01e2c3bc) / 2
    .byte (.L_01e2c3e6 - .Ljtbl_01e2c3bc) / 2
    .byte (.L_01e2c3e6 - .Ljtbl_01e2c3bc) / 2
    .byte (.L_01e2c3e6 - .Ljtbl_01e2c3bc) / 2
    .byte (.L_01e2c3e6 - .Ljtbl_01e2c3bc) / 2
    .byte (.L_01e2c3e6 - .Ljtbl_01e2c3bc) / 2
    .byte (.L_01e2c3e6 - .Ljtbl_01e2c3bc) / 2
    .byte (.L_01e2c428 - .Ljtbl_01e2c3bc) / 2
    .byte (.L_01e2c43c - .Ljtbl_01e2c3bc) / 2
    .byte (.L_01e2c492 - .Ljtbl_01e2c3bc) / 2
    .byte (.L_01e2c3e6 - .Ljtbl_01e2c3bc) / 2
    .byte (.L_01e2c4a8 - .Ljtbl_01e2c3bc) / 2
    .byte (.L_01e2c3e6 - .Ljtbl_01e2c3bc) / 2
    .byte (.L_01e2c3e6 - .Ljtbl_01e2c3bc) / 2
    .byte (.L_01e2c3e6 - .Ljtbl_01e2c3bc) / 2
    .byte (.L_01e2c4b2 - .Ljtbl_01e2c3bc) / 2
    .byte (.L_01e2c4c8 - .Ljtbl_01e2c3bc) / 2
    .byte (.L_01e2c4ea - .Ljtbl_01e2c3bc) / 2
    .byte (.L_01e2c508 - .Ljtbl_01e2c3bc) / 2
    .byte 0x00 /* tbb align pad */
.L_01e2c3de:
    r0 = [sp+16]
    r5 += -95
    ifs (r0 > 31) goto .L_01e2c516
.L_01e2c3e6:
    r0 = r7 + 12
    r2 = r1 << 2
    r1 = sp + 12
    call fn_01e33b18
    call fn_02005864
    r5 = 0
    goto .L_01e2c51a
.L_01e2c3f8:
    r3 = h[sp+28] (u)
    r2 = h[sp+24] (u)
    r1 = [sp+20]
    r0 = h[sp+16] (u)
    call fn_01e2c22a
    goto .L_01e2c516
.L_01e2c40a:
    call fn_01e2c208
    r1 = 0
    r2 = 0
    call fn_01e2c070
    r1 = [sp+16]
    goto .L_01e2c514
.L_01e2c416:
    call fn_01e2c208
    r3 = h[sp+24] (u)
    r2 = [sp+20]
    r1 = h[sp+16] (u)
    r5 = b[sp+28] (u)
    goto .L_01e2c4a4
.L_01e2c428:
    r3 = h[sp+24] (u)
    r2 = h[sp+20] (u)
    r1 = [sp+16]
    r0 = 65520
    call fn_01e2c22a
    goto .L_01e2c516
.L_01e2c43c:
    r0 = [r8 + 0]
    if (r0 == 0) goto .L_01e2c516
    r6 = [sp+24]
    r7 = [sp+20]
    r9 = [sp+16]
    call fn_02005860
    r0 = [r8 + 0]
    r1 = r0 + 96
    r2 = 0
.L_01e2c458:
    r3 = h[r1 + 0] (u)
    r5 = r3 & 3
    if (r5 != r6) goto .L_01e2c46a
    r5 = uextra(r3, p:2, l:4)
    if (r5 == r7) goto .L_01e2c542
.L_01e2c46a:
    r2 += 1
    r1 += 4
    ifs (r2 < 8) goto .L_01e2c458
    r1 = r9.l (u)
    if (r1 == 0) goto .L_01e2c580
    r1 = r0 + 96
    r2 = 0
.L_01e2c47e:
    r3 = h[r1 + 0] (u)
    r3 = r3 & 60
    if (r3 == 60) goto .L_01e2c566
    r2 += 1
    r1 += 4
    ifs (r2 < 8) goto .L_01e2c47e
    goto .L_01e2c580
.L_01e2c492:
    r3 = h[sp+28] (u)
    r2 = [sp+24]
    r1 = h[sp+20] (u)
    r0 = h[sp+16] (u)
    r5 = b[sp+32] (u)
.L_01e2c4a4:
    r6 = 0
    goto .L_01e2c4fe
.L_01e2c4a8:
    r0 = h[sp+16] (u)
    r1 = 0
    r2 = 0
    goto .L_01e2c510
.L_01e2c4b2:
    r0 = [r8 + 0]
    if (r0 == 0) goto .L_01e2c516
    r7 = [sp+12]
    call fn_02005860
    if (r7 != 2) goto .L_01e2c52a
    r0 = [r6 + 0]
    if (r0 != 0) goto .L_01e2c538
    goto .L_01e2c53c
.L_01e2c4c8:
    r0 = [sp+16]
    if (r0 == 0) goto .L_01e2c526
    r2 = h[sp+20] (u)
    if (r2 == 0) goto .L_01e2c526
    r1 = [r8 + 0]
    if (r1 == 0) goto .L_01e2c58c
    if (r2 < 37) goto .L_01e2c588
    [r6 + 0] = r0
    r1 = r0 + 36
    r2 += -36
    call fn_01e33b00
    goto .L_01e2c516
.L_01e2c4ea:
    r3 = h[sp+28] (u)
    r2 = [sp+24]
    r1 = h[sp+20] (u)
    r0 = h[sp+16] (u)
    r5 = b[sp+32] (u)
    r6 = 1
.L_01e2c4fe:
    [sp+4] = r6
    [sp] = r5
    call fn_01e2c0fe
    r5 = r0
    goto .L_01e2c516
.L_01e2c508:
    r0 = h[sp+16] (u)
    r1 = 0
    r2 = 1
.L_01e2c510:
    call fn_01e2c070
    r1 = [sp+20]
.L_01e2c514:
    [r1 + 0] = r0
.L_01e2c516:
    call fn_02005864
.L_01e2c51a:
    call fn_01e2c2dc
    if (r4 != 14) goto L_code_01e2c37e
    r0 = [sp+16]
    call fn_01e2c308
    goto L_code_01e2c37e
.L_01e2c526:
    [r6 + 0] = r5
    goto .L_01e2c516
.L_01e2c52a:
    r0 = [r8 + 0]
    r1 = 0
    b[r0 + 178] = r1
    r0 = r0 + 128
.L_01e2c538:
    call fn_01e33b80
.L_01e2c53c:
    call fn_02005864
    goto .L_01e2c516
.L_01e2c542:
    r2 = r3 & 63
    r2 <= insert(r9, p:6, l:26)
    h[r1 + 0] = r2
    r2 = r7 << 2
    r0 += r2
    r2 = 20
    r3 = r9.l (u)
    h[r0 + 98] = r2
    if (r3 != 0) goto .L_01e2c580
    r0 = r9 << 6
    r0 = r0 | 60
    goto .L_01e2c57e
.L_01e2c566:
    r2 = r7 << 2
    r0 += r2
    r3 = 20
    h[r0 + 98] = r3
    r0 = r2 & 60
    r0 <= insert(r9, p:6, l:26)
    r2 = r6 & 3
    r0 |= r2
.L_01e2c57e:
    h[r1 + 0] = r0
.L_01e2c580:
    call fn_02005864
    r5 = 0
    goto .L_01e2c516
.L_01e2c588:
    [r6 + 0] = 0
.L_01e2c58c:
    r5 += -98
    goto .L_01e2c516
#endif /* REPLACE_fn_01e2c388 */
#ifndef REPLACE_fn_01e2c590

/* tk5_fatfs_pkt_tail_fbce (jieli_sdk_ble, jieli_sdk) @ 0x01e2c590 */
.globl fn_01e2c590
.type fn_01e2c590, @function
fn_01e2c590:
.globl tk5_fatfs_pkt_tail_fbce
.set tk5_fatfs_pkt_tail_fbce, fn_01e2c590
    [--sp] = {rets, r4}
    b[r0+r1] = r2
    r3 = r2 >> 8
    r4 = r1 + 1
    r4 = r4.l (u)
    b[r0+r4] = r3
    r3 = r2 >> 16
    r4 = r1 + 2
    r4 = r4.l (u)
    b[r0+r4] = r3
    r2 = r2 >> 24
    r1 += 3
    r1 = r1.l (u)
    b[r0+r1] = r2
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e2c590 */
#ifndef REPLACE_fn_01e2c5b6

/* sub_01e2c5b6 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2c5b6 */
.globl fn_01e2c5b6
.type fn_01e2c5b6, @function
fn_01e2c5b6:
    r2 = r1 >> 24
    b[r0 + 12] = r2
    r2 = r1 >> 16
    b[r0 + 13] = r2
    r2 = r1 >> 8
    b[r0 + 14] = r2
    b[r0 + 15] = r1
    rts
#endif /* REPLACE_fn_01e2c5b6 */
#ifndef REPLACE_fn_01e2c5c6

/* tk5_fatfs_half_fill_c5c6 (jieli_sdk_ble, jieli_sdk) @ 0x01e2c5c6 */
.globl fn_01e2c5c6
.type fn_01e2c5c6, @function
fn_01e2c5c6:
    b[r0+r1] = r2
    r2 = r2 >> 8
    r1 += 1
    r1 = r1.l (u)
    b[r0+r1] = r2
    rts
#endif /* REPLACE_fn_01e2c5c6 */
#ifndef REPLACE_fn_01e2c5d6

/* sub_01e2c5d6 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2c5d6 */
.globl fn_01e2c5d6
.type fn_01e2c5d6, @function
fn_01e2c5d6:
    [--sp] = {rets, r5, r4}
    r1 = g_ram_2350
    r1 = [r1 + 0]
    if (r1 == 0) goto .L_01e2c5fc
    r2 = 0
    r3 = 0
.L_01e2c5e6:
    r4 = r1 + r3
    r5 = h[r4 + 2] (u)
    r5 = r5 >> 4
    if (r5 != r0) goto .L_01e2c5f6
    h[r1+r3] = r2
    h[r4 + 2] = r2
.L_01e2c5f6:
    r3 += 4
    if (r3 != 96) goto .L_01e2c5e6
.L_01e2c5fc:
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e2c5d6 */
#ifndef REPLACE_fn_01e2c5fe

/* sub_01e2c5fe (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2c5fe */
.globl fn_01e2c5fe
.type fn_01e2c5fe, @function
fn_01e2c5fe:
    [--sp] = {rets, r6-r4}
    r6 = g_ram_22a8
    r5 = r0
    r4 = r6
.L_01e2c60a:
    r2 = 6
    r0 = r5
    r1 = r4
    call rom_memcmp
    if (r0 != 0) goto .L_01e2c61c
    r0 = [r4 + 12]
    if ((r0 & 536870912) != 0) goto .L_01e2c626
.L_01e2c61c:
    r4 += 24
    r0 = r6 + 24
    if (r4 < r0) goto .L_01e2c60a
    r4 = 0
.L_01e2c626:
    r0 = r4
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e2c5fe */
#ifndef REPLACE_fn_01e2c62a

/* sub_01e2c62a (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2c62a */
.globl fn_01e2c62a
.type fn_01e2c62a, @function
fn_01e2c62a:
    [--sp] = {rets, r5, r4}
    r1 = g_ram_22a8
    r0 = 0
    r3 = r1
    r2 = 0
.L_01e2c638:
    r4 = [r3 + 12]
    if ((r4 & 536870912) == 0) goto .L_01e2c65c
    r4 = h[r3 + 6] (u)
    if (r4 == 0) goto .L_01e2c65c
    r5 = h[r3 + 8] (u)
    r4 = r3
    if ((r5 & 8320) == 0) goto .L_01e2c64e
    r4 = r0
.L_01e2c64e:
    r0 = 1
    if ((r5 & 8320) == 0) goto .L_01e2c658
    r0 = 0
.L_01e2c658:
    r2 += r0
    r0 = r4
.L_01e2c65c:
    r3 += 24
    r4 = r1 + 24
    if (r3 < r4) goto .L_01e2c638
    if (r2 == 0) goto fn_01e2c672
    if (r2 == 1) goto .L_01e2c670
    r0 = r1 + 64
    call fn_01e2c5fe
.L_01e2c670:
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e2c62a */
#ifndef REPLACE_fn_01e2c672

/* sub_01e2c672 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2c672 */
.globl fn_01e2c672
.type fn_01e2c672, @function
fn_01e2c672:
    r0 = 0
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e2c672 */
#ifndef REPLACE_fn_01e2c676

/* sub_01e2c676 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2c676 */
.globl fn_01e2c676
.type fn_01e2c676, @function
fn_01e2c676:
    [--sp] = rets
    call fn_01e2c62a
    if (r0 == 0) goto fn_01e2c680
    r0 = b[r0 + 11] (u)
    pc = [sp++]
#endif /* REPLACE_fn_01e2c676 */
#ifndef REPLACE_fn_01e2c680

/* sub_01e2c680 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2c680 */
.globl fn_01e2c680
.type fn_01e2c680, @function
fn_01e2c680:
    r0 = 43
    pc = [sp++]
#endif /* REPLACE_fn_01e2c680 */
#ifndef REPLACE_fn_01e2c684

/* sub_01e2c684 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2c684 */
.globl fn_01e2c684
.type fn_01e2c684, @function
fn_01e2c684:
    [--sp] = {rets, r6-r4}
    if (r1 == 0) goto .L_01e2c6ba
    r3 = emb_01e2bfa4
.L_01e2c68e:
    r4 = b[r0 ++= 1] (u)
    r5 = uextra(r2, p:12, l:4)
    r6 = r4 >> 4
    r5 ^= r6
    r5 = h[r3+r5<<1] (u)
    r2 = r2 << 4
    r2 ^= r5
    r5 = uextra(r2, p:12, l:4)
    r4 = r4 & 15
    r4 ^= r5
    r4 = h[r3+r4<<1] (u)
    r2 = r2 << 4
    r1 += -1
    r5 = r1.l (u)
    r2 ^= r4
    if (r5 != 0) goto .L_01e2c68e
.L_01e2c6ba:
    r0 = r2.l (u)
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e2c684 */
#ifndef REPLACE_fn_01e2c6be

/* sub_01e2c6be (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2c6be */
.globl fn_01e2c6be
.type fn_01e2c6be, @function
fn_01e2c6be:
    [--sp] = {rets, r5, r4}
    sp += -4
    r4 = r0
    r0 = r4 + 3
    r5 = g_ram_0c3c
    r1 = r5 + 3
    r2 = 3
    call rom_memcpy
    r1 = 6
    r2 = 0
    r0 = r5
    call fn_01e2c684
    r2 = r0
    [sp] = r2
    r0 = r2 >> 8
    b[r4 + 1] = r0
    b[r4 + 0] = r2
    r5 = b[r5 + 2] (u)
    r0 = sp + 0
    r1 = 2
    call fn_01e2c684
    r0 += r5
    b[r4 + 2] = r0
    sp += 4
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e2c6be */
#ifndef REPLACE_fn_01e2c6f6

/* tk5_fatfs_slot_hi6_probe (jieli_sdk_ble, jieli_sdk) @ 0x01e2c6f6 */
.globl fn_01e2c6f6
.type fn_01e2c6f6, @function
fn_01e2c6f6:
.globl tk5_fatfs_slot_hi6_probe
.set tk5_fatfs_slot_hi6_probe, fn_01e2c6f6
    [--sp] = rets
    r0 = g_ram_2350
    r0 = [r0 + 0]
    r0 += 96
    r1 = 0
.L_01e2c704:
    r2 = h[r0 ++= 4] (u)
    r2 = r2 >> 6
    if (r2 != 0) goto .L_01e2c714
    r1 += 1
    ifs (r1 <= 7) goto .L_01e2c704
    goto fn_01e2c726
.L_01e2c714:
    r0 = r2.l (u)
    call fn_01e2c00e
    if (r0 == 0) goto fn_01e2c726
    r1 = b[r0 + 1238] (u)
    r0 = 1
    if (r1 == 0) goto .L_01e2c724
    r0 = 0
.L_01e2c724:
    pc = [sp++]
#endif /* REPLACE_fn_01e2c6f6 */
#ifndef REPLACE_fn_01e2c726

/* sub_01e2c726 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2c726 */
.globl fn_01e2c726
.type fn_01e2c726, @function
fn_01e2c726:
    r0 = 1
    pc = [sp++]
#endif /* REPLACE_fn_01e2c726 */
#ifndef REPLACE_fn_01e2c72a

/* sub_01e2c72a (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2c72a */
.globl fn_01e2c72a
.type fn_01e2c72a, @function
fn_01e2c72a:
    [--sp] = rets
    call fn_01e2c62a
    if (r0 == 0) goto fn_01e2c734
    r0 = h[r0 + 8] (u)
    pc = [sp++]
#endif /* REPLACE_fn_01e2c72a */
#ifndef REPLACE_fn_01e2c734

/* sub_01e2c734 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2c734 */
.globl fn_01e2c734
.type fn_01e2c734, @function
fn_01e2c734:
    r0 = 0
    pc = [sp++]
#endif /* REPLACE_fn_01e2c734 */
#ifndef REPLACE_fn_01e2c738

/* sub_01e2c738 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2c738 */
.globl fn_01e2c738
.type fn_01e2c738, @function
fn_01e2c738:
    r1 = 16
    h[r0 + 0] = r1
    rts
#endif /* REPLACE_fn_01e2c738 */
#ifndef REPLACE_fn_01e2c73e

/* sub_01e2c73e (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2c73e */
.globl fn_01e2c73e
.type fn_01e2c73e, @function
fn_01e2c73e:
    [--sp] = rets
    r0 = g_ram_2350
    r1 = [r0 + 0]
    r0 = 1
    if (r1 == 0) goto .L_01e2c76c
    r1 += 96
    r2 = 0
.L_01e2c750:
    r3 = h[r1 ++= 4] (u)
    r3 = r3 >> 6
    if (r3 != 0) goto .L_01e2c760
    r2 += 1
    ifs (r2 <= 7) goto .L_01e2c750
    pc = [sp++]
.L_01e2c760:
    r0 = r3.l (u)
    call fn_01e2c00e
    r1 = r0
    r0 = 1
    if (r1 == 0) goto .L_01e2c76c
    r0 = 0
.L_01e2c76c:
    pc = [sp++]
#endif /* REPLACE_fn_01e2c73e */
#ifndef REPLACE_fn_01e2c76e

/* sub_01e2c76e (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2c76e */
.globl fn_01e2c76e
.type fn_01e2c76e, @function
fn_01e2c76e:
    [--sp] = rets
    r0 = g_ram_10c0
    r1 = 1
    b[r0 + 0] = r1
    r0 = g_ram_10c4
    b[r0 + 0] = r1
    call fn_01e3ca28
    goto .L_01e2c78e
.L_01e2c788:
    r0 = 2
    call rom_os_time_dly
.L_01e2c78e:
    call fn_01e3ca48
    if (r0 == 0) goto .L_01e2c788
    r0 = fn_01e2e008
    r2 = ro_01e37895
    r1 = 0
    {rets} = [sp++]
    goto fn_01e34224
#endif /* REPLACE_fn_01e2c76e */
#ifndef REPLACE_fn_01e2c7a8

/* sub_01e2c7a8 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2c7a8 */
.globl fn_01e2c7a8
.type fn_01e2c7a8, @function
fn_01e2c7a8:
    [--sp] = {rets, r6-r4}
    sp += -24
    r4 = r3
    r5 = r2
    r6 = r1
    r1 = r0
    r0 = 16
    h[sp] = r0
    r0 = sp + 0
    if (r1 == 0) goto .L_01e2c7c8
    r0 += 8
    r0 += 1
    r2 = 6
    call rom_memcpy
.L_01e2c7c8:
    [sp+4] = r6
    b[sp+8] = r5
    [sp+16] = r4
    r0 = sp + 0
    call fn_01e33cc6
    sp += 24
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e2c7a8 */
#ifndef REPLACE_fn_01e2c7da

/* sub_01e2c7da (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2c7da */
.globl fn_01e2c7da
.type fn_01e2c7da, @function
fn_01e2c7da:
    [--sp] = {rets, r9-r4}
    r8 = r2
    r4 = r1
    r5 = r0
    r6 = 170
    r9 = g_ram_2220
    if (r5 == 0) goto .L_01e2c826
    call fn_01e2c5fe
    r7 = r0
    if (r7 == 0) goto .L_01e2c826
    if (r4 == 14) goto .L_01e2c7fe
    if (r4 == 11) goto .L_01e2c7fe
    r0 = h[r7 + 6] (u)
    if (r0 == 0) goto .L_01e2c80a
.L_01e2c7fe:
    r0 = r9 + 200
    r2 = 6
    r1 = r5
    call rom_memcpy
.L_01e2c80a:
    r0 = b[r7 + 16] (u)
    if (r8 == 0) goto .L_01e2c822
    r1 = [r7 + 12]
    r1 = r1 & 15
    r1 = r1 ^ 5
    if (r1 == 0) goto .L_01e2c81e
    r8 = 46
.L_01e2c81e:
    b[r7 + 11] = r8
.L_01e2c822:
    r6 = uextra(r0, p:6, l:1)
.L_01e2c826:
    if (r4 == 0) goto .L_01e2c83a
    b[r9 + 272] = r4
    r1 = 1129270784
    r0 = r5
    r2 = r4
    r3 = r6
    call fn_01e2c7a8
.L_01e2c83a:
    {pc, r9-r4} = [sp++]
#endif /* REPLACE_fn_01e2c7da */
#ifndef REPLACE_fn_01e2c83c

/* sub_01e2c83c (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2c83c */
.globl fn_01e2c83c
.type fn_01e2c83c, @function
fn_01e2c83c:
    [--sp] = {rets, r10-r4}
    sp += -4
    r8 = g_ram_10c4
    r0 = b[r8 + 0] (u)
    if (r0 == 0) goto .L_01e2c8d8
    r0 = 80
    call fn_01e32b3a
    r9 = r0
    [sp] = r0
    if (r0 != 0) goto .L_01e2c85c
    call fn_0200587e
.L_01e2c85c:
    r0 = 0
    r6 = 0
    call fn_01e2c308
    call fn_01e3ca9c
    r7 = emb_01e2bf44
    r10 = emb_01e2bee4
.L_01e2c872:
    if (r10 >= r7) goto .L_01e2c898
    r4 = 0
    r5 = r10
.L_01e2c87a:
    r0 = [r5 + 8]
    call r0
    r0 += r4
    r5 += 12
    r4 = r0.b0 (u)
    if (r5 < r7) goto .L_01e2c87a
    if (r4 == 0) goto .L_01e2c898
    r0 = 20
    call rom_os_time_dly
    r6 += 1
    r0 = r6.b0 (u)
    if (r0 < 16) goto .L_01e2c872
.L_01e2c898:
    r0 = 0
    r1 = 4
    r2 = 0
    r5 = 0
    call fn_01e2c7da
    r1 = 0
    r0 = r9
    call rom_os_sem_create
    r4 = ro_01e37895
    r1 = 4194308
    r3 = sp + 0
    r2 = 1
    r0 = r4
    call rom_os_taskq_post_type
    r0 = [sp]
    r1 = 0
    call rom_os_sem_pend
    r0 = [sp]
    call fn_01e32b90
    r0 = r4
    call fn_01e3426a
    b[r8 + 0] = r5
.L_01e2c8d8:
    sp += 4
    {pc, r10-r4} = [sp++]
#endif /* REPLACE_fn_01e2c83c */
#ifndef REPLACE_fn_01e2c8dc

/* tk5_settime_half_clamp_store_c8dc (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2c8dc */
.globl fn_01e2c8dc
.type fn_01e2c8dc, @function
fn_01e2c8dc:
.globl tk5_settime_half_clamp_store_c8dc
.set tk5_settime_half_clamp_store_c8dc, fn_01e2c8dc
    r2 = r0
    if (r0 > 23) goto .L_01e2c8e4
    r2 = 23
.L_01e2c8e4:
    r1 = 517
    if (r0 > 517) goto .L_01e2c8f0
    r1 = r2
.L_01e2c8f0:
    r0 = g_ram_10cc
    h[r0 + 0] = r1
    r0 = r1
    rts
#endif /* REPLACE_fn_01e2c8dc */
#ifndef REPLACE_fn_01e2c8fc

/* sub_01e2c8fc (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2c8fc */
.globl fn_01e2c8fc
.type fn_01e2c8fc, @function
fn_01e2c8fc:
    [--sp] = {rets, r6-r4}
    r1 = g_ram_10d0
    r4 = b[r1 + 20] (u)
    r5 = b[r1 + 19] (u)
    r6 = b[r1 + 18] (u)
    r3 = b[r1 + 17] (u)
    r2 = b[r1 + 21] (u)
    r5 <= insert(r4, p:8, l:8)
    r3 <= insert(r6, p:8, l:8)
    r3 <= insert(r5, p:16, l:16)
    if (r0 == 0) goto .L_01e2c92a
    r4 = r0 & 1
    r0 = r3 & 4294705151
    r0 <= insert(r4, p:18, l:1)
    goto .L_01e2c92e
.L_01e2c92a:
    r0 = r3 & 4294705151
.L_01e2c92e:
    b[r1 + 17] = r0
    r3 = r0 >> 24
    b[r1 + 20] = r3
    r3 = r0 >> 16
    b[r1 + 19] = r3
    r0 = r0 >> 8
    b[r1 + 18] = r0
    b[r1 + 21] = r2
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e2c8fc */
#ifndef REPLACE_fn_01e2c940

/* sub_01e2c940 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2c940 */
.globl fn_01e2c940
.type fn_01e2c940, @function
fn_01e2c940:
    [--sp] = {rets, r7-r4}
    r3 = g_ram_2350
    r4 = [r3 + 0]
    if (r4 == 0) goto .L_01e2c97c
    r3 = r4 + 2
    r5 = 0
.L_01e2c950:
    r6 = h[r3 + 0] (u)
    r7 = r6 >> 4
    if (r7 != r0) goto .L_01e2c960
    r7 = h[r3 + -2] (u)
    if (r7 == r1) goto .L_01e2c97e
.L_01e2c960:
    r5 += 1
    r3 += 4
    ifs (r5 < 24) goto .L_01e2c950
    if (r2 == 0) goto .L_01e2c97c
    r3 = r4 + 2
    r4 = 0
.L_01e2c96e:
    r5 = h[r3 + 0] (u)
    if (r5 <= 15) goto .L_01e2c98c
    r4 += 1
    r3 += 4
    ifs (r4 < 24) goto .L_01e2c96e
.L_01e2c97c:
    {pc, r7-r4} = [sp++]
.L_01e2c97e:
    if (r2 == 0) goto .L_01e2c99c
    r0 = r2 & 15
    r1 = r6 & 4294967280
    r0 |= r1
    goto .L_01e2c9a2
.L_01e2c98c:
    h[r3 + -2] = r1
    r1 = r2 & 15
    r1 <= insert(r0, p:4, l:16)
    h[r3 + 0] = r1
    {pc, r7-r4} = [sp++]
.L_01e2c99c:
    r0 = 0
    h[r3 + -2] = r0
.L_01e2c9a2:
    h[r3 + 0] = r0
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e2c940 */
#ifndef REPLACE_fn_01e2c9a6

/* tk5_fatfs_slot_walk_c9a6 (jieli_sdk_ble, jieli_sdk) @ 0x01e2c9a6 */
.globl fn_01e2c9a6
.type fn_01e2c9a6, @function
fn_01e2c9a6:
.globl tk5_fatfs_slot_walk_c9a6
.set tk5_fatfs_slot_walk_c9a6, fn_01e2c9a6
    [--sp] = {rets, r5, r4}
    r2 = g_ram_1fc0
    r4 = [r2 + 0]
    r1 = 0
    r3 = 0
    if (r4 == 0) goto .L_01e2c9c8
.L_01e2c9b6:
    r5 = [r4 + 12]
    if (r5 == 255) goto .L_01e2c9c4
    r5 = b[r4 + 1238] (u)
    r3 += r5
.L_01e2c9c4:
    r4 = [r4 + 0]
    if (r4 != 0) goto .L_01e2c9b6
.L_01e2c9c8:
    r2 = b[r2 + 538] (u)
    if (r2 == 0) goto .L_01e2c9d4
    r1 = r2 - r3
    ifs (r1 < 0) goto .L_01e2c9e4
.L_01e2c9d4:
    if (r0 == 254) goto .L_01e2c9e4
    if (r0 != 255) goto fn_01e2c9e8
    r0 = 1
    {pc, r5, r4} = [sp++]
.L_01e2c9e4:
    r0 = 0
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e2c9a6 */
#ifndef REPLACE_fn_01e2c9e8

/* sub_01e2c9e8 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2c9e8 */
.globl fn_01e2c9e8
.type fn_01e2c9e8, @function
fn_01e2c9e8:
    r0 = 1
    if (r2 == 0) goto .L_01e2c9ee
    r0 = r1
.L_01e2c9ee:
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e2c9e8 */
#ifndef REPLACE_fn_01e2c9f0

/* sub_01e2c9f0 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2c9f0 */
.globl fn_01e2c9f0
.type fn_01e2c9f0, @function
fn_01e2c9f0:
    [--sp] = rets
    r0 = g_ram_1fc0
    r1 = b[r0 + 533] (u)
    r0 = 0
    if (r1 != 0) goto .L_01e2ca0c
    call fn_01e2c9a6
    r1 = r0
    r0 = 1
    ifs (r1 > 0) goto .L_01e2ca0c
    r0 = 0
.L_01e2ca0c:
    pc = [sp++]
#endif /* REPLACE_fn_01e2c9f0 */
#ifndef REPLACE_fn_01e2ca0e

/* tk5_fatfs_u64_shr (jieli_sdk_ble, jieli_sdk) @ 0x01e2ca0e */
.globl fn_01e2ca0e
.type fn_01e2ca0e, @function
fn_01e2ca0e:
.globl tk5_fatfs_u64_shr
.set tk5_fatfs_u64_shr, fn_01e2ca0e
    [--sp] = {rets, r9-r4}
    sp += -4
    r4 = g_ram_220c
    r5 = 0
    r8 = 120
    r9 = 2
    r6 = 0
.L_01e2ca20:
    r7 = [r4 + -4]
    if (r7 == 0) goto .L_01e2ca66
    r0 = b[r4 + 0] (u)
    if (r0 == 0) goto .L_01e2ca66
    if (r6 == 2) goto .L_01e2ca6e
    call fn_01e2c9f0
    if (r0 == 0) goto .L_01e2ca66
    b[r4 + 0] = r5
    if (r6 == 0) goto .L_01e2ca42
    if (r6 == 2) goto .L_01e2ca46
    if (r6 != 1) goto .L_01e2ca4a
    r0 = 6
    goto .L_01e2ca4c
.L_01e2ca42:
    r0 = 4
    goto .L_01e2ca4c
.L_01e2ca46:
    r0 = 2
    goto .L_01e2ca4c
.L_01e2ca4a:
    r0 = 0
.L_01e2ca4c:
    b[sp] = r8
    b[sp+1] = r9
    b[sp+2] = r0
    b[sp+3] = r5
    r1 = r0.l (u)
    r2 = sp + 0
    r0 = 4
    r3 = 4
    call r7
.L_01e2ca66:
    r6 += 1
    r4 += 8
    if (r6 != 3) goto .L_01e2ca20
.L_01e2ca6e:
    sp += 4
    {pc, r9-r4} = [sp++]
#endif /* REPLACE_fn_01e2ca0e */
#ifndef REPLACE_fn_01e2ca72

/* tk5_fatfs_mode_tail (jieli_sdk_ble, jieli_sdk) @ 0x01e2ca72 */
.globl fn_01e2ca72
.type fn_01e2ca72, @function
fn_01e2ca72:
.globl tk5_fatfs_mode_tail
.set tk5_fatfs_mode_tail, fn_01e2ca72
    [--sp] = rets
    if (r0 == 2) goto .L_01e2ca84
    if (r0 == 4) goto .L_01e2ca88
    if (r0 != 6) goto .L_01e2ca9a
    r0 = 1
    goto .L_01e2ca8a
.L_01e2ca84:
    r0 = 2
    goto .L_01e2ca8a
.L_01e2ca88:
    r0 = 0
.L_01e2ca8a:
    r0 = r0 << 3
    r1 = g_ram_2208
    r0 += r1
    r1 = 1
    b[r0 + 4] = r1
    call fn_01e2ca0e
.L_01e2ca9a:
    pc = [sp++]
#endif /* REPLACE_fn_01e2ca72 */
#ifndef REPLACE_fn_01e2ca9c

/* sub_01e2ca9c (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2ca9c */
.globl fn_01e2ca9c
.type fn_01e2ca9c, @function
fn_01e2ca9c:
    r1 += r0
    r2 = b[r1 + 1] (u)
    r0 = b[r1 + 0] (u)
    r3 = b[r1 + 2] (u)
    r1 = b[r1 + 3] (u)
    r0 <= insert(r2, p:8, l:8)
    r0 <= insert(r3, p:16, l:8)
    r0 <= insert(r1, p:24, l:8)
    rts
#endif /* REPLACE_fn_01e2ca9c */
#ifndef REPLACE_fn_01e2cab4

/* sub_01e2cab4 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2cab4 */
.globl fn_01e2cab4
.type fn_01e2cab4, @function
fn_01e2cab4:
    r0 = g_ram_10c0
    r0 = b[r0 + 0] (u)
    r1 = 1
    r0 = r1 & ~r0
    rts
#endif /* REPLACE_fn_01e2cab4 */
#ifndef REPLACE_fn_01e2cac4

/* sub_01e2cac4 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2cac4 */
.globl fn_01e2cac4
.type fn_01e2cac4, @function
fn_01e2cac4:
    r2 = [r0 + 0]
    if (r2 == 0) goto fn_01e2cad0
    r0 = r2
    if (r2 != r1) goto fn_01e2cac4
    rts
#endif /* REPLACE_fn_01e2cac4 */
#ifndef REPLACE_fn_01e2cad0

/* sub_01e2cad0 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2cad0 */
.globl fn_01e2cad0
.type fn_01e2cad0, @function
fn_01e2cad0:
    [r1 + 0] = 0
    [r0 + 0] = r1
    rts
#endif /* REPLACE_fn_01e2cad0 */
#ifndef REPLACE_fn_01e2cad8

/* sub_01e2cad8 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2cad8 */
.globl fn_01e2cad8
.type fn_01e2cad8, @function
fn_01e2cad8:
    r1 = r0
    r0 = g_ram_1fc4
    goto fn_01e2cac4
#endif /* REPLACE_fn_01e2cad8 */
#ifndef REPLACE_fn_01e2cae2

/* tk5_fatfs_flag_and_cae2 (jieli_sdk_ble, jieli_sdk) @ 0x01e2cae2 */
.globl fn_01e2cae2
.type fn_01e2cae2, @function
fn_01e2cae2:
.globl tk5_fatfs_flag_and_cae2
.set tk5_fatfs_flag_and_cae2, fn_01e2cae2
    r0 = g_ram_23b4
    r1 = b[r0 + 181] (u)
    r1 = r1 & 248
    b[r0 + 181] = r1
    rts
#endif /* REPLACE_fn_01e2cae2 */
#ifndef REPLACE_fn_01e2caf6

/* tk5_fatfs_nibble_mode_probe (jieli_sdk_ble, jieli_sdk) @ 0x01e2caf6 */
.globl fn_01e2caf6
.type fn_01e2caf6, @function
fn_01e2caf6:
.globl tk5_fatfs_nibble_mode_probe
.set tk5_fatfs_nibble_mode_probe, fn_01e2caf6
    [--sp] = {rets, r4}
    r2 = g_ram_10f6
    r2 = b[r2 + 1] (u)
    r4 = r0
    r2 = r2 & 15
    r0 = 0
    if (r2 <= r1) goto .L_01e2cb2e
    r0 = r1 + 118
    r2 = 59
    r1 = r4
    call fn_01e353b8
    if (r0 != 59) goto .L_01e2cb2c
    r0 = b[r4 + 38] (u)
    r1 = r0 & 240
    r0 = 1
    if (r1 == 160) goto .L_01e2cb2e
.L_01e2cb2c:
    r0 = 0
.L_01e2cb2e:
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e2caf6 */
#ifndef REPLACE_fn_01e2cb30

/* sub_01e2cb30 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2cb30 */
.globl fn_01e2cb30
.type fn_01e2cb30, @function
fn_01e2cb30:
    [--sp] = {rets, r10-r4}
    sp += -120
    r4 = g_ram_10f6
    r0 = 117
    r2 = 14
    r1 = r4
    call fn_01e353b8
    if (r0 != 14) goto .L_01e2cbba
    r0 = b[r4 + 0] (u)
    if (r0 != 8) goto .L_01e2cbba
    r0 = b[r4 + 2] (u)
    if (r0 > 10) goto .L_01e2cbba
    r0 = b[r4 + 1] (u)
    if ((r0 & 15) == 0) goto .L_01e2cc2a
    r7 = 0
    r8 = 255
    r9 = 0
    r6 = 0
    r10 = 0
.L_01e2cb66:
    r1 = r6.b0 (u)
    r0 = sp + 0
    call fn_01e2caf6
    r1 = r7 + r4
    r2 = b[r1 + 4] (u)
    if (r0 != 1) goto .L_01e2cb82
    r0 = b[r4 + 1] (u)
    r0 = r0 & 15
    if (r2 >= r0) goto .L_01e2cb8a
    r9 += 1
    goto .L_01e2cbaa
.L_01e2cb82:
    if (r2 == 255) goto .L_01e2cbaa
    goto .L_01e2cc30
.L_01e2cb8a:
    b[r1 + 4] = r8
    r5 = sp + 0
    r1 = 255
    r2 = 59
    r0 = r5
    call rom_memset
    r0 = r7 + 118
    r0 = r0.l (u)
    r2 = 59
    r1 = r5
    call fn_01e35320
    r10 |= 1
.L_01e2cbaa:
    r0 = b[r4 + 1] (u)
    r6 += 1
    r7 = r6.b0 (u)
    r0 = r0 & 15
    if (r7 < r0) goto .L_01e2cb66
    goto .L_01e2cc36
.L_01e2cbba:
    r7 = 0
    b[r4 + 3] = r7
    b[r4 + 2] = r7
    r0 = 26
    b[r4 + 1] = r0
    r0 = 8
    b[r4 + 0] = r0
    r8 = r4 + 4
    r1 = 255
    r2 = 10
    r0 = r8
    call rom_memset
    r0 = 117
    r2 = 14
    r1 = r4
    call fn_01e35320
    r0 = b[r4 + 1] (u)
    if ((r0 & 15) == 0) goto .L_01e2cc18
    r5 = 0
.L_01e2cbe8:
    r1 = r7.b0 (u)
    r0 = sp + 60
    call fn_01e2caf6
    if (r0 == 0) goto .L_01e2cc0a
    r6 = sp + 60
    r1 = 255
    r2 = 59
    r0 = r6
    call rom_memset
    r0 = r5 + 118
    r0 = r0.l (u)
    r2 = 59
    r1 = r6
    call fn_01e35320
.L_01e2cc0a:
    r0 = b[r4 + 1] (u)
    r7 += 1
    r5 = r7.b0 (u)
    r0 = r0 & 15
    if (r5 < r0) goto .L_01e2cbe8
.L_01e2cc18:
    r0 = 0
    b[r4 + 2] = r0
    b[r4 + 3] = r0
    r1 = 255
    r2 = 10
    r0 = r8
    call rom_memset
    goto .L_01e2ccc4
.L_01e2cc2a:
    r9 = 0
    r10 = 0
    goto .L_01e2cc36
.L_01e2cc30:
    r0 = 255
    b[r1 + 4] = r0
    r10 |= 2
.L_01e2cc36:
    r2 = b[r4 + 2] (u)
    r0 = r10 | 128
    r1 = r9.b0 (u)
    if (r1 == r2) goto .L_01e2cc46
    r10 = r0
.L_01e2cc46:
    if ((r10 & 255) == 0) goto .L_01e2ccce
    b[r4 + 2] = r9
    r0 = b[r4 + 1] (u)
    r0 = r0 & 15
    if ((r9 & 255) == 0) goto .L_01e2cc94
    r2 = 0
.L_01e2cc5e:
    if (r0 == 0) goto .L_01e2cc8c
    r5 = 0
.L_01e2cc62:
    r3 = r5 + r4
    r6 = b[r3 + 4] (u)
    r3 = r2.b0 (u)
    if (r6 == r3) goto .L_01e2cc8c
    r5 += 1
    if (r5 < r0) goto .L_01e2cc62
    r5 = r4 + 4
    r6 = r0
.L_01e2cc76:
    r7 = b[r5 + 0] (u)
    if (r7 == 255) goto .L_01e2cc86
    if (r7 <= r3) goto .L_01e2cc86
    r7 += -1
    b[r5 + 0] = r7
.L_01e2cc86:
    r5 += 1
    if (--r6 != 0) goto .L_01e2cc76
.L_01e2cc8c:
    r2 += 1
    r3 = r2.b0 (u)
    if (r3 != r1) goto .L_01e2cc5e
.L_01e2cc94:
    if (r0 == 0) goto .L_01e2ccbc
    r1 = r4 + 4
    r2 = 0
    r5 = 0
.L_01e2cc9c:
    r6 = b[r1 ++= 1] (u)
    r7 = r5.b0 (u)
    r3 = r2
    if (r6 > r7) goto .L_01e2ccaa
    r3 = r5
.L_01e2ccaa:
    if (r6 != 255) goto .L_01e2ccb2
    r3 = r5
.L_01e2ccb2:
    r2 += 1
    r5 = r3
    if (--r0 != 0) goto .L_01e2cc9c
    goto .L_01e2ccbe
.L_01e2ccbc:
    r3 = 0
.L_01e2ccbe:
    b[r4 + 2] = r9
    b[r4 + 3] = r3
.L_01e2ccc4:
    r0 = 117
    r2 = 14
    r1 = r4
    call fn_01e35320
.L_01e2ccce:
    r0 = b[r4 + 1] (u)
    if ((r0 & 15) == 0) goto .L_01e2ccda
    r0 = 0
    goto .L_01e2ccdc
.L_01e2ccda:
    r0 = 1
.L_01e2ccdc:
    call fn_01e2f984
    sp += 120
    {pc, r10-r4} = [sp++]
#endif /* REPLACE_fn_01e2cb30 */
#ifndef REPLACE_fn_01e2cce4

/* sub_01e2cce4 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2cce4 */
.globl fn_01e2cce4
.type fn_01e2cce4, @function
fn_01e2cce4:
    if (r1 == 2) goto .L_01e2ccf4
    if (r1 == 4) goto .L_01e2ccf8
    if (r1 != 6) goto .L_01e2cd06
    r1 = 1
    goto .L_01e2ccfa
.L_01e2ccf4:
    r1 = 2
    goto .L_01e2ccfa
.L_01e2ccf8:
    r1 = 0
.L_01e2ccfa:
    r1 = r1 << 3
    r2 = g_ram_2208
    [r2+r1] = r0
.L_01e2cd06:
    rts
#endif /* REPLACE_fn_01e2cce4 */
#ifndef REPLACE_fn_01e2cd08

/* sub_01e2cd08 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2cd08 */
.globl fn_01e2cd08
.type fn_01e2cd08, @function
fn_01e2cd08:
    r1 = g_ram_21ec
    r0 = fn_01e0109c
    [r1 + 4] = r0
    r0 = g_ram_1fc4
    goto fn_01e2cac4
#endif /* REPLACE_fn_01e2cd08 */
#ifndef REPLACE_fn_01e2cd1e

/* tk5_delay_slot_store_cd1e (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2cd1e */
.globl fn_01e2cd1e
.type fn_01e2cd1e, @function
fn_01e2cd1e:
.globl tk5_delay_slot_store_cd1e
.set tk5_delay_slot_store_cd1e, fn_01e2cd1e
    r0 = g_ram_21fc
    r1 = fn_01e0109c
    [r0 + 0] = r1
    rts
#endif /* REPLACE_fn_01e2cd1e */
#ifndef REPLACE_fn_01e2cd2e

/* sub_01e2cd2e (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2cd2e */
.globl fn_01e2cd2e
.type fn_01e2cd2e, @function
fn_01e2cd2e:
    [--sp] = rets
    r0 = g_ram_2350
    r0 = [r0 + 0]
    if (r0 == 0) goto .L_01e2cd42
    r1 = 0
    r2 = 96
    call rom_memset
.L_01e2cd42:
    pc = [sp++]
#endif /* REPLACE_fn_01e2cd2e */
#ifndef REPLACE_fn_01e2cd44

/* sub_01e2cd44 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2cd44 */
.globl fn_01e2cd44
.type fn_01e2cd44, @function
fn_01e2cd44:
    [--sp] = {rets, r6-r4}
    r4 = g_ram_1fc0
    r1 = 0
    r2 = 556
    r5 = 0
    r0 = r4
    call rom_memset
    call fn_01e41a9a
    r0 = g_ram_1564
    r1 = 16383
    h[r0 + 6] = r1
    r1 = r1 + 49152
    h[r0 + 4] = r1
    h[r0 + 2] = r1
    h[r0 + 0] = r1
    call fn_01e41ab2
    r1 = r4 + 538
    h[r1 + 2] = r0
    call fn_01e41abe
    b[r1 + 0] = r0
    r0 = 6
    h[r1 + 4] = r0
    r0 = 3200
    h[r1 + 6] = r0
    h[r1 + 8] = r5
    r2 = 500
    h[r1 + 10] = r2
    r2 = 10
    h[r1 + 12] = r2
    h[r1 + 14] = r0
    r4 = g_ram_2390
    r0 = g_ram_2358
    [r4 + 8] = r0
    r0 = g_ram_23a4
    [r4 + 4] = r0
    [r0 + 12] = r5
    [r0 + 8] = r5
    [r0 + 4] = r5
    [r0 + 0] = r5
    r6 = g_ram_21f4
    [r6 + 0] = r0
    r0 = 1240
    call fn_01e32b3a
    r3 = r0
    if (r3 != 0) goto .L_01e2cdd2
    call fn_0200587e
.L_01e2cdd2:
    r6 = [r6 + 0]
    [r6 + 8] = r3
    r1 = 0
    r2 = 1240
    r0 = r3
    call rom_memset
    r0 = [r6 + 8]
    [r0 + 0] = r5
    [r6 + 0] = r0
    r4 = [r4 + 8]
    r0 = r4 + 12
    r1 = 0
    r2 = 44
    call rom_memset
    r0 = g_ram_21f8
    [r0 + 0] = r4
    r0 = 255
    b[r4 + 52] = r0
    r0 = 64
    h[r4 + 54] = r0
    [r4 + 36] = r5
    [r4 + 8] = r5
    [r4 + 4] = r5
    r0 = fn_01e2e6aa
    [r4 + 0] = r0
    [r4 + 40] = r5
    r0 = g_ram_21fc
    [r0 + 0] = r5
    r0 = g_ram_2200
    r1 = fn_01e2e4c4
    [r0 + 4] = r1
    call fn_01e2cad8
    r4 = g_ram_23b4
    r1 = 0
    r2 = 184
    r0 = r4
    call rom_memset
    r0 = r4 + 12
    r1 = r4 + 48
    r2 = 128
    call fn_01e33b00
    r0 = fn_01e2f0f0
    [r4 + 4] = r0
    [r4 + 8] = r5
    r0 = g_ram_10c8
    r1 = r4
    call fn_01e2cac4
    r0 = 1
    b[r4 + 180] = r0
    call fn_01e31b92
    call fn_01e144a2
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e2cd44 */
#ifndef REPLACE_fn_01e2ce6e

/* sub_01e2ce6e (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2ce6e */
.globl fn_01e2ce6e
.type fn_01e2ce6e, @function
fn_01e2ce6e:
    [--sp] = {rets, r7-r4}
    sp += -12
    r4 = r1
    r5 = r0
    r0 = 0
    r1 = g_ram_1fc0
    r2 = [r1 + 4]
    [sp] = r0
    r0 = r1 + 4
    [sp+4] = r0
    [sp+8] = r2
    r0 = sp + 0
    goto .L_01e2cea2
.L_01e2ce8c:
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
.L_01e2cea2:
    call fn_01e2bfd2
    if (r0 != 0) goto .L_01e2ce8c
    sp += 12
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e2ce6e */
#ifndef REPLACE_fn_01e2ceac

/* sub_01e2ceac (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2ceac */
.globl fn_01e2ceac
.type fn_01e2ceac, @function
fn_01e2ceac:
    r1 = g_ram_21f4
    r1 = [r1 + 0]
    if (r1 == 0) goto .L_01e2cecc
    r2 = [r1 + 8]
    if (r2 == 0) goto .L_01e2cecc
    r2 = [r1 + 0]
    if (r2 == 0) goto .L_01e2cec8
    r3 = r2
.L_01e2cec0:
    if (r3 == r0) goto .L_01e2cecc
    r3 = [r3 + 0]
    if (r3 != 0) goto .L_01e2cec0
.L_01e2cec8:
    [r0 + 0] = r2
    [r1 + 0] = r0
.L_01e2cecc:
    rts
#endif /* REPLACE_fn_01e2ceac */
#ifndef REPLACE_fn_01e2cece

/* sub_01e2cece (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2cece */
.globl fn_01e2cece
.type fn_01e2cece, @function
fn_01e2cece:
    [--sp] = {rets, r9-r4}
    sp += -20
    r5 = r1
    r6 = r0
    r0 = g_ram_1fc0
    r1 = [r0 + 0]
    r9 = 0
    [sp+8] = r9
    [sp+12] = r0
    [sp+16] = r1
    r0 = sp + 2
    call fn_01e41a8a
    r0 = sp + 8
    call fn_01e2bfd2
    if (r0 == 0) goto .L_01e2cf3e
    r8 = emb_01e2bf44
.L_01e2cefc:
    r0 = sp + 8
    call fn_01e2bfee
    r7 = r0
    r0 = [r7 + 12]
    if (r0 != r5) goto .L_01e2cf32
    r1 = r7 + 16
    r2 = 6
    r0 = r6
    call rom_memcmp
    if (r0 != 0) goto .L_01e2cf32
    r4 = r7 + 34
    r2 = 6
    r0 = r8
    r1 = r4
    call rom_memcmp
    if (r0 == 0) goto .L_01e2cf3c
    r0 = sp + 2
    r2 = 6
    r1 = r4
    call rom_memcmp
    if (r0 == 0) goto .L_01e2cf3c
.L_01e2cf32:
    r0 = sp + 8
    call fn_01e2bfd2
    if (r0 != 0) goto .L_01e2cefc
    goto .L_01e2cf3e
.L_01e2cf3c:
    r9 = r7
.L_01e2cf3e:
    r0 = r9
    sp += 20
    {pc, r9-r4} = [sp++]
#endif /* REPLACE_fn_01e2cece */
#ifndef REPLACE_fn_01e2cf44

/* sub_01e2cf44 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2cf44 */
.globl fn_01e2cf44
.type fn_01e2cf44, @function
fn_01e2cf44:
    r2 = [r0 + 0]
    if (r2 == 0) goto .L_01e2cf52
    r3 = r2
.L_01e2cf4a:
    if (r3 == r1) goto .L_01e2cf56
    r3 = [r3 + 0]
    if (r3 != 0) goto .L_01e2cf4a
.L_01e2cf52:
    [r1 + 0] = r2
    [r0 + 0] = r1
.L_01e2cf56:
    rts
#endif /* REPLACE_fn_01e2cf44 */
#ifndef REPLACE_fn_01e2cf58

/* sub_01e2cf58 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2cf58 */
.globl fn_01e2cf58
.type fn_01e2cf58, @function
fn_01e2cf58:
    [--sp] = {rets, r7-r4}
    r2 = g_ram_21f4
    r2 = [r2 + 0]
    r5 = r1
    r6 = r0
    r0 = 0
    if (r2 == 0) goto .L_01e2cfb0
    r1 = [r2 + 8]
    if (r1 == 0) goto .L_01e2cfb0
    r4 = [r2 + 0]
    if (r4 == 0) goto .L_01e2cfb0
    r0 = [r4 + 0]
    [r2 + 0] = r0
    r1 = 0
    r2 = 1240
    r7 = 0
    r0 = r4
    call rom_memset
    r0 = r4 + 16
    r2 = 6
    r1 = r6
    call rom_memcpy
    [r4 + 12] = r5
    r0 = 65535
    h[r4 + 4] = r0
    [r4 + 44] = r7
    r0 = r4 + 1232
    b[r0 + 6] = r7
    h[r0 + 4] = r7
    h[r0 + 2] = r7
    r0 = g_ram_1fc0
    r1 = r4
    call fn_01e2cf44
    r0 = r4
.L_01e2cfb0:
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e2cf58 */
#ifndef REPLACE_fn_01e2cfb2

/* sub_01e2cfb2 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2cfb2 */
.globl fn_01e2cfb2
.type fn_01e2cfb2, @function
fn_01e2cfb2:
    b[r0+r1] = r2
    r2 = r2 >> 8
    r1 += 1
    r1 = r1.l (u)
    b[r0+r1] = r2
    rts
#endif /* REPLACE_fn_01e2cfb2 */
#ifndef REPLACE_fn_01e2cfc2

/* tk5_fatfs_xfer_d1c8 (jieli_sdk_ble, jieli_sdk) @ 0x01e2cfc2 */
.globl fn_01e2cfc2
.type fn_01e2cfc2, @function
fn_01e2cfc2:
    [--sp] = {rets, r7-r4}
    sp += -4
    r6 = [sp+28]
    r5 = r2
    r4 = r0
    [sp] = r6
    r2 = r1 | 8192
    r1 = 0
    call fn_01e2cfb2
    r1 = 6
    r2 = r5
    call fn_01e2cfb2
    r0 = [sp+24]
    r1 = r3 << 2
    r2 = emb_01e2bf4c
    r1 += r2
    r6 = [r1 + -4]
    b[r4 + 8] = r3
    b[r4 + 9] = r0
    r0 = b[r6 ++= 1] (u)
    if (r0 == 0) goto .L_01e2d052
    r3 = 12
.L_01e2cff8:
    r0 = r0.b0 (s)
    r1 = r0 + -49
    if (r1 >= 2) goto .L_01e2d026
    r0 = [sp]
    r1 = r0 + 4
    [sp] = r1
    r0 = [r0 + 0]
    r1 = r3.l (u)
    b[r4+r1] = r0
    r2 = b[r6 + -1] (u)
    r1 = r3 + 1
    if (r2 != 50) goto .L_01e2d048
    r1 = r1.l (u)
    r0 = r0 >> 8
    b[r4+r1] = r0
    r3 += 2
    goto .L_01e2d04a
.L_01e2d026:
    if (r0 != 68) goto .L_01e2d04a
    r0 = [sp]
    r1 = r0 + 4
    [sp] = r1
    r1 = [sp]
    r5 = [r0 + 0]
    r0 = r1 + 4
    [sp] = r0
    r1 = [r1 + 0]
    r7 = r3.l (u)
    r0 = r4 + r7
    r2 = r5
    call rom_memcpy
    r3 = r5 + r7
    goto .L_01e2d04a
.L_01e2d048:
    r3 = r1
.L_01e2d04a:
    r0 = b[r6 ++= 1] (u)
    if (r0 != 0) goto .L_01e2cff8
    goto .L_01e2d054
.L_01e2d052:
    r3 = 12
.L_01e2d054:
    r0 = r3 + -4
    r2 = r0.l (u)
    r1 = 2
    r0 = r4
    call fn_01e2cfb2
    r0 = r3 + -8
    r2 = r0.l (u)
    r1 = 4
    r0 = r4
    call fn_01e2cfb2
    r0 = r3 + -12
    r2 = r0.l (u)
    r1 = 10
    r0 = r4
    call fn_01e2cfb2
    r0 = r3.l (u)
    sp += 4
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e2cfc2 */
#ifndef REPLACE_fn_01e2d07e

/* sub_01e2d07e (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2d07e */
.globl fn_01e2d07e
.type fn_01e2d07e, @function
fn_01e2d07e:
    [--sp] = {r3}
    [--sp] = {rets, r5, r4}
    sp += -16
    r5 = r1
    r4 = r0
    r0 = r5 << 2
    r1 = emb_01e2bf4c
    r0 += r1
    r0 = [r0 + -4]
    r1 = sp + 28
    [sp+8] = r1
.L_01e2d09a:
    [sp+12] = r1
.L_01e2d09c:
    r1 = b[r0 ++= 1] (u)
    if (r1 == 0) goto fn_01e2d0b6
    r1 = r1.b0 (s)
    r3 = r1 + -49
    if (r3 < 2) goto .L_01e2d0b0
    if (r1 != 68) goto .L_01e2d09c
.L_01e2d0b0:
    r1 = [sp+12]
    r1 += 4
    goto .L_01e2d09a
#endif /* REPLACE_fn_01e2d07e */
#ifndef REPLACE_fn_01e2d0b6

/* sub_01e2d0b6 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2d0b6 */
.globl fn_01e2d0b6
.type fn_01e2d0b6, @function
fn_01e2d0b6:
    call fn_0200587e
    r0 = sp + 28
    [sp+8] = r0
    [sp+4] = r0
    r1 = r2.b0 (u)
    r0 = 0
    r2 = 1
    [sp] = r1
    r1 = r4
    r3 = r5
    call fn_01e2cfc2
    sp += 16
    {rets, r5, r4} = [sp++]
    sp += 4
    rts
#endif /* REPLACE_fn_01e2d0b6 */
#ifndef REPLACE_fn_01e2d0d6

/* tk5_fatfs_half_fill_c5c6 (jieli_sdk_ble, jieli_sdk) @ 0x01e2d0d6 */
.globl fn_01e2d0d6
.type fn_01e2d0d6, @function
fn_01e2d0d6:
    [--sp] = rets
    call fn_01e2c00e
    if (r0 == 0) goto fn_01e2d0e4
    r0 = [r0 + 12]
    {rets} = [sp++]
    goto fn_01e2c9a6
#endif /* REPLACE_fn_01e2d0d6 */
#ifndef REPLACE_fn_01e2d0e4

/* sub_01e2d0e4 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2d0e4 */
.globl fn_01e2d0e4
.type fn_01e2d0e4, @function
fn_01e2d0e4:
    r0 = 0
    pc = [sp++]
#endif /* REPLACE_fn_01e2d0e4 */
#ifndef REPLACE_fn_01e2d0e8

/* tk5_fatfs_xfer_mid_d10a (jieli_sdk_ble, jieli_sdk) @ 0x01e2d0e8 */
.globl fn_01e2d0e8
.type fn_01e2d0e8, @function
fn_01e2d0e8:
    [--sp] = rets
    r1 = g_ram_1fc0
    r2 = b[r1 + 533] (u)
    r1 = r0
    r0 = 0
    if (r2 != 0) goto .L_01e2d108
    r0 = r1
    call fn_01e2d0d6
    r1 = r0
    r0 = 1
    ifs (r1 > 0) goto .L_01e2d108
    r0 = 0
.L_01e2d108:
    pc = [sp++]
#endif /* REPLACE_fn_01e2d0e8 */
#ifndef REPLACE_fn_01e2d10a

/* tk5_fatfs_rom_copy (jieli_sdk_ble, jieli_sdk) @ 0x01e2d10a */
.globl fn_01e2d10a
.type fn_01e2d10a, @function
fn_01e2d10a:
    r1 = g_ram_1fc0
    r2 = b[r1 + 533] (u)
    r0 = 0
    if (r2 != 0) goto .L_01e2d11e
    r0 = 1
    b[r1 + 533] = r0
.L_01e2d11e:
    rts
#endif /* REPLACE_fn_01e2d10a */
#ifndef REPLACE_fn_01e2d120

/* tk5_fatfs_xfer_d1c8 (jieli_sdk_ble, jieli_sdk) @ 0x01e2d120 */
.globl fn_01e2d120
.type fn_01e2d120, @function
fn_01e2d120:
    [--sp] = {rets, r11-r4}
    r11 = g_ram_1fc0
    r4 = h[r11 + 540] (u)
    r10 = r0
    r9 = 0
    r8 = g_ram_dfff
.L_01e2d136:
    r5 = h[r11 + 534] (u)
    r0 = h[r11 + 536] (u)
    r7 = r0 - r5
    r6 = r4
    ifs (r7 > r4) goto .L_01e2d148
    r6 = r7
.L_01e2d148:
    r0 = r5 + -4
    r3 = r0.l (u)
    if (r3 == 0) goto .L_01e2d16c
    r0 = b[r11 + 9] (u)
    r1 = b[r11 + 8] (u)
    r1 <= insert(r0, p:8, l:24)
    r0 = r1 | 4096
    r2 = r0 & r8
    r0 = r11 + 8
    r1 = r3
    call fn_01e2cfb2
.L_01e2d16c:
    r0 = r11 + 8
    r2 = r6.l (u)
    r1 = r5 + -2
    r1 = r1.l (u)
    call fn_01e2cfb2
    r0 = b[r10 + 1238] (u)
    r0 += 1
    b[r10 + 1238] = r0
    ifs (r7 <= r4) goto .L_01e2d194
    r0 = h[r11 + 534] (u)
    r0 += r6
    h[r11 + 534] = r0
    goto .L_01e2d19c
.L_01e2d194:
    h[r11 + 534] = r9
    h[r11 + 536] = r9
.L_01e2d19c:
    r0 = r3 + r11
    r0 += 8
    r1 = r6 + 4
    r1 = r1.l (u)
    call fn_01e3cae6
    ifs (r7 <= r4) goto fn_01e2d1ba
    r0 = h[r10 + 4] (u)
    call fn_01e2d0d6
    ifs (r0 > 0) goto .L_01e2d136
    {pc, r11-r4} = [sp++]
#endif /* REPLACE_fn_01e2d120 */
#ifndef REPLACE_fn_01e2d1ba

/* sub_01e2d1ba (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2d1ba */
.globl fn_01e2d1ba
.type fn_01e2d1ba, @function
fn_01e2d1ba:
    r0 = r11 + 533
    r1 = 0
    r2 = 5
    call rom_memset
    {pc, r11-r4} = [sp++]
#endif /* REPLACE_fn_01e2d1ba */
#ifndef REPLACE_fn_01e2d1c8

/* sub_01e2d1c8 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2d1c8 */
.globl fn_01e2d1c8
.type fn_01e2d1c8, @function
fn_01e2d1c8:
    [--sp] = {rets, r7-r4}
    r7 = g_ram_1fc0
    r1 = b[r7 + 533] (u)
    r5 = r0
    r4 = 87
    if (r1 == 0) goto .L_01e2d216
    r0 = b[r7 + 9] (u)
    r1 = b[r7 + 8] (u)
    r0 = r0 << 8
    r0 = r0 & 3840
    r6 = r0 | r1
    r0 = r6
    call fn_01e2d0d6
    ifs (r0 <= 0) goto .L_01e2d208
    r0 = r6.l (u)
    call fn_01e2c00e
    if (r0 == 0) goto .L_01e2d210
    h[r7 + 536] = r5
    r1 = 4
    h[r7 + 534] = r1
    call fn_01e2d120
    r4 = 0
    goto .L_01e2d216
.L_01e2d208:
    r0 = 0
    b[r7 + 533] = r0
    goto .L_01e2d216
.L_01e2d210:
    r4 = 0
    b[r7 + 533] = r4
.L_01e2d216:
    r0 = r4
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e2d1c8 */
#ifndef REPLACE_fn_01e2d21a

/* sub_01e2d21a (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2d21a */
.globl fn_01e2d21a
.type fn_01e2d21a, @function
fn_01e2d21a:
    [--sp] = {r3}
    [--sp] = {rets, r6-r4}
    sp += -12
    r6 = r2
    r4 = r1
    r5 = r0
    call fn_01e2d0e8
    if (r0 == 0) goto .L_01e2d246
    call fn_01e2d10a
    r0 = sp + 28
    [sp+8] = r0
    [sp+4] = r0
    r1 = r6.b0 (u)
    r0 = g_ram_1fc8
    r2 = 5
    [sp] = r1
    r1 = r5
    r3 = r4
    call fn_01e2cfc2
    call fn_01e2d1c8
.L_01e2d246:
    sp += 12
    {rets, r6-r4} = [sp++]
    sp += 4
    rts
#endif /* REPLACE_fn_01e2d21a */
#ifndef REPLACE_fn_01e2d24e

/* sub_01e2d24e (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2d24e */
.globl fn_01e2d24e
.type fn_01e2d24e, @function
fn_01e2d24e:
    r1 = 4
    r2 = [r1 + 0]
    if (r2 == 0) goto .L_01e2d25e
    r3 = r2
.L_01e2d256:
    if (r3 == r0) goto .L_01e2d262
    r3 = [r3 + 0]
    if (r3 != 0) goto .L_01e2d256
.L_01e2d25e:
    [r0 + 0] = r2
    [r1 + 0] = r0
.L_01e2d262:
    rts
#endif /* REPLACE_fn_01e2d24e */
#ifndef REPLACE_fn_01e2d264

/* sub_01e2d264 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2d264 */
.globl fn_01e2d264
.type fn_01e2d264, @function
fn_01e2d264:
    [--sp] = {rets, r8-r4}
    r3 = g_ram_21f8
    r3 = [r3 + 0]
    r8 = r2
    r6 = r1
    r7 = r0
    r4 = r3 + 44
    r2 = 6
    r1 = r4
    call rom_memcmp
    if (r0 != 0) goto .L_01e2d2a0
    r0 = b[r4 + 6] (u)
    r1 = r0 & 15
    if (r1 != 10) goto .L_01e2d2a0
    r1 = r6 + -36
    if (r1 > 3) goto .L_01e2d2fa
    tbb [r1]
.Ljtbl_01e2d296:
    .byte (.L_01e2d29a - .Ljtbl_01e2d296) / 2
    .byte (.L_01e2d2e4 - .Ljtbl_01e2d296) / 2
    .byte (.L_01e2d2f2 - .Ljtbl_01e2d296) / 2
    .byte (fn_01e2d2fe - .Ljtbl_01e2d296) / 2
.L_01e2d29a:
    b[r4 + 7] = r8
    goto .L_01e2d2fa
.L_01e2d2a0:
    r1 = r6 | 2
    r0 = 32
    if (r1 != 38) goto .L_01e2d2e2
    r5 = b[r4 + 6] (u)
    r1 = r5 & 15
    if (r1 == 10) goto .L_01e2d2e2
    r2 = 6
    r0 = r4
    r1 = r7
    call rom_memcpy
    r0 = r5 & 240
    r0 = r0 | 10
    b[r4 + 6] = r0
    if (r6 != 36) goto .L_01e2d2d4
    b[r4 + 7] = r8
    r0 = 10
    goto .L_01e2d2de
.L_01e2d2d4:
    r0 = 32
    b[r4 + 7] = r0
    r0 = 10
    r0 <= insert(r8, p:4, l:8)
.L_01e2d2de:
    b[r4 + 6] = r0
    r0 = r8
.L_01e2d2e2:
    {pc, r8-r4} = [sp++]
.L_01e2d2e4:
    r0 = 0
    b[r4 + 6] = r0
    h[r4 + 4] = r0
    [r4 + 0] = r0
    r0 = 32
    b[r4 + 7] = r0
    goto .L_01e2d2fa
.L_01e2d2f2:
    r0 = 10
    r0 <= insert(r8, p:4, l:8)
    b[r4 + 6] = r0
.L_01e2d2fa:
    r0 = b[r4 + 7] (u)
    {pc, r8-r4} = [sp++]
#endif /* REPLACE_fn_01e2d264 */
#ifndef REPLACE_fn_01e2d2fe

/* sub_01e2d2fe (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2d2fe */
.globl fn_01e2d2fe
.type fn_01e2d2fe, @function
fn_01e2d2fe:
    r0 = r0 >> 4
    {pc, r8-r4} = [sp++]
#endif /* REPLACE_fn_01e2d2fe */
#ifndef REPLACE_fn_01e2d302

/* sub_01e2d302 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2d302 */
.globl fn_01e2d302
.type fn_01e2d302, @function
fn_01e2d302:
    [--sp] = {rets, r6-r4}
    sp += -4
    r6 = [r0 + 12]
    r4 = h[r0 + 30] (u)
    r5 = r2
    if (r6 == 0) goto .L_01e2d314
    r0 = r1
    r1 = r4
    goto .L_01e2d326
.L_01e2d314:
    r2 = g_ram_21f8
    r2 = [r2 + 0]
    r0 = [r0 + 8]
    r6 = [r2 + 0]
    [sp] = r3
    r2 = r4
    r3 = r5
.L_01e2d326:
    call r6
    sp += 4
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e2d302 */
#ifndef REPLACE_fn_01e2d32c

/* sub_01e2d32c (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2d32c */
.globl fn_01e2d32c
.type fn_01e2d32c, @function
fn_01e2d32c:
    [--sp] = {rets, r5, r4}
    sp += -24
    r4 = r0
    r0 = 112
    b[sp+3] = r0
    r0 = 19
    b[sp+4] = r0
    b[sp+5] = r1
    r5 = sp + 3
    r0 = r5 + 3
    r1 = r4 + 22
    r2 = 6
    call rom_memcpy
    r0 = h[r4 + 4] (u)
    b[sp+12] = r0
    r0 = r0 >> 8
    b[sp+13] = r0
    r0 = h[r4 + 28] (u)
    b[sp+14] = r0
    r0 = r0 >> 8
    b[sp+15] = r0
    r0 = h[r4 + 30] (u)
    b[sp+16] = r0
    r0 = r0 >> 8
    b[sp+17] = r0
    r0 = h[r4 + 32] (u)
    b[sp+18] = r0
    r0 = r0 >> 8
    b[sp+19] = r0
    r0 = h[r4 + 34] (u)
    b[sp+20] = r0
    r0 = r0 >> 8
    b[sp+21] = r0
    r0 = h[r4 + 36] (u)
    b[sp+22] = r0
    r0 = r0 >> 8
    b[sp+23] = r0
    r1 = 4
    r3 = 21
    r0 = r4
    r2 = r5
    call fn_01e2d302
    sp += 24
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e2d32c */
#ifndef REPLACE_fn_01e2d3a4

/* sub_01e2d3a4 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2d3a4 */
.globl fn_01e2d3a4
.type fn_01e2d3a4, @function
fn_01e2d3a4:
    [--sp] = rets
    sp += -8
    r2 = 116
    b[sp+3] = r2
    r2 = 3
    b[sp+4] = r2
    r2 = h[r0 + 30] (u)
    b[sp+5] = r2
    r2 = r2 >> 8
    b[sp+6] = r2
    b[sp+7] = r1
    r2 = sp + 3
    r1 = 4
    r3 = 5
    call fn_01e2d302
    sp += 8
    pc = [sp++]
#endif /* REPLACE_fn_01e2d3a4 */
#ifndef REPLACE_fn_01e2d3d0

/* sub_01e2d3d0 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2d3d0 */
.globl fn_01e2d3d0
.type fn_01e2d3d0, @function
fn_01e2d3d0:
    [--sp] = {rets, r4}
    sp += -4
    r4 = r0
    r0 = 1
    b[r4 + 18] = r0
    r0 = 113
    b[sp] = r0
    r0 = 2
    b[sp+1] = r0
    r0 = h[r4 + 30] (u)
    b[sp+2] = r0
    r0 = r0 >> 8
    b[sp+3] = r0
    r2 = sp + 0
    r1 = 4
    r3 = 4
    r0 = r4
    call fn_01e2d302
    r0 = g_ram_21f8
    r0 = [r0 + 0]
    r0 += 8
    r1 = r4
    call fn_01e2c2ec
    r0 = r4
    call fn_01e2d24e
    sp += 4
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e2d3d0 */
#ifndef REPLACE_fn_01e2d414

/* tk5_obj_half_probe_arm (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2d414 */
.globl fn_01e2d414
.type fn_01e2d414, @function
fn_01e2d414:
.globl tk5_obj_half_probe_arm
.set tk5_obj_half_probe_arm, fn_01e2d414
    [r0 + 0] = 0
    [r0 + 4] = r1
    r1 = [r1 + 0]
    [r0 + 8] = r1
    rts
#endif /* REPLACE_fn_01e2d414 */
#ifndef REPLACE_fn_01e2d420

/* sub_01e2d420 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2d420 */
.globl fn_01e2d420
.type fn_01e2d420, @function
fn_01e2d420:
    r1 = g_ram_1fc0
    goto fn_01e2d414
#endif /* REPLACE_fn_01e2d420 */
#ifndef REPLACE_fn_01e2d428

/* sub_01e2d428 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2d428 */
.globl fn_01e2d428
.type fn_01e2d428, @function
fn_01e2d428:
    [--sp] = {rets, r15-r4}
    sp += -52
    r11 = g_ram_21f8
    r0 = [r11 + 0]
    r1 = [r0 + 36]
    if (r1 == 0) goto .L_01e2d51a
    r8 = 1
    r10 = 0
    r9 = 4
    r7 = 1
.L_01e2d442:
    r1 = b[r0 + 15] (u)
    r6 = h[r0 + 18] (u)
    r4 = b[r0 + 14] (u)
    r5 = h[r0 + 12] (u)
    ifs (r1 <= 9) goto .L_01e2d472
    if (r1 == 10) goto .L_01e2d48e
    if (r1 == 20) goto .L_01e2d4a6
    if (r1 != 31) goto .L_01e2d4e0
    r0 = r5
    call fn_01e2d0e8
    if (r0 == 0) goto .L_01e2d510
    [sp+4] = r10
    r1 = 1
    [sp] = r10
    r0 = r5
    r2 = r4
    r3 = r6
    goto .L_01e2d4c2
.L_01e2d472:
    if (r1 == 1) goto .L_01e2d4c6
    if (r1 != 2) goto .L_01e2d4e0
    [sp+8] = r8
    [sp+4] = r6
    r1 = 3
    r3 = 0
    [sp] = r10
    r0 = r5
    r2 = r4
    goto .L_01e2d4de
.L_01e2d48e:
    if (r6 != 2) goto .L_01e2d4ca
    r0 = [r0 + 40]
    [sp+28] = r0
    r0 = sp + 28
    [sp+8] = r0
    [sp+4] = r9
    r1 = 11
    [sp] = r10
    goto .L_01e2d4d8
.L_01e2d4a6:
    r0 = r5
    call fn_01e2d0e8
    if (r0 == 0) goto .L_01e2d510
    [sp+12] = r6
    [sp+8] = r10
    [sp+4] = r10
    r1 = 21
    r3 = 0
    [sp] = r10
    r0 = r5
    r2 = r4
.L_01e2d4c2:
    call fn_01e2d21a
    goto .L_01e2d4e0
.L_01e2d4c6:
    r1 = 1
    goto .L_01e2d4d8
.L_01e2d4ca:
    [sp+8] = r10
    [sp+4] = r10
    r1 = 11
    [sp] = r8
.L_01e2d4d8:
    r0 = r5
    r2 = r4
    r3 = r6
.L_01e2d4de:
    call fn_01e2d07e
.L_01e2d4e0:
    r0 = [r11 + 0]
    r1 = [r0 + 36]
    if ((r7 & 1) == 0) goto .L_01e2d50c
    r1 += -1
    [r0 + 36] = r1
    ifs (r1 < 1) goto .L_01e2d50c
    r2 = r0 + 20
    r3 = 0
.L_01e2d4f6:
    r1 = [r2 + 4]
    r4 = [r2 + 0]
    [r2 + -4] = r1
    [r2 + -8] = r4
    r1 = [r0 + 36]
    r3 += 1
    r2 += 8
    ifs (r3 < r1) goto .L_01e2d4f6
.L_01e2d50c:
    if (r1 != 0) goto .L_01e2d442
    goto .L_01e2d51a
.L_01e2d510:
    r0 = [r11 + 0]
    r1 = [r0 + 36]
    r7 = 0
    if (r1 != 0) goto .L_01e2d442
.L_01e2d51a:
    r5 = [r0 + 8]
    if (r5 == 0) goto .L_01e2d7ee
    r9 = g_ram_10d0
    r8 = 3
    r6 = 225
    r13 = 13062
    r10 = 1
    r14 = 0
    r15 = 7
    r12 = 9
.L_01e2d536:
    r4 = r5
    r0 = b[r4 + 18] (u)
    r5 = [r4 + 0]
    r0 += -2
    if (r0 > 12) goto .L_01e2d7ea
    r1 = r0 << 1
    r7 = r4 + 16
    tbh [r1]
.Ljtbl_01e2d548:
    .short (.L_01e2d562 - .Ljtbl_01e2d548) / 2
    .short (.L_01e2d7ea - .Ljtbl_01e2d548) / 2
    .short (.L_01e2d7ea - .Ljtbl_01e2d548) / 2
    .short (.L_01e2d7ea - .Ljtbl_01e2d548) / 2
    .short (.L_01e2d7ea - .Ljtbl_01e2d548) / 2
    .short (.L_01e2d5d8 - .Ljtbl_01e2d548) / 2
    .short (.L_01e2d7ea - .Ljtbl_01e2d548) / 2
    .short (.L_01e2d7ea - .Ljtbl_01e2d548) / 2
    .short (.L_01e2d63a - .Ljtbl_01e2d548) / 2
    .short (.L_01e2d67c - .Ljtbl_01e2d548) / 2
    .short (.L_01e2d69e - .Ljtbl_01e2d548) / 2
    .short (.L_01e2d6bc - .Ljtbl_01e2d548) / 2
    .short (.L_01e2d6ea - .Ljtbl_01e2d548) / 2
.L_01e2d562:
    b[r7 + 2] = r8
    r0 = b[r7 + 11] (u)
    r1 = b[r7 + 10] (u)
    r1 <= insert(r0, p:8, l:24)
    h[sp+48] = r1
    r0 = b[r7 + 9] (u)
    r1 = b[r7 + 8] (u)
    r2 = b[r7 + 7] (u)
    r3 = b[r7 + 6] (u)
    r1 <= insert(r0, p:8, l:8)
    r3 <= insert(r2, p:8, l:8)
    r3 <= insert(r1, p:16, l:16)
    [sp+44] = r3
    r1 = 0
    r0 = 0
.L_01e2d58c:
    if (r1 == 13) goto .L_01e2d5a0
    r2 = r6 >> r1
    if ((r2 & 1) != 0) goto .L_01e2d5a0
    r2 = r10 << r1
    r0 = r0.l (u)
    r0 |= r2
.L_01e2d5a0:
    r1 += 1
    if (r1 != 16) goto .L_01e2d58c
    r1 = b[r9 + 20] (u)
    r2 = b[r9 + 19] (u)
    r3 = b[r9 + 18] (u)
    r4 = b[r9 + 17] (u)
    r2 <= insert(r1, p:8, l:8)
    r4 <= insert(r3, p:8, l:8)
    r4 <= insert(r2, p:16, l:16)
    r1 = sextra(r4, p:20, l:1)
    r2 = r1 & 170
    r0 = r0 ^ r13
    r1 = r0.l (u)
    r0 = sp + 44
    call fn_01e42668
    goto .L_01e2d7ea
.L_01e2d5d8:
    r0 = h[r4 + 16] (u)
    if ((r0 & 8) != 0) goto .L_01e2d6fe
    if ((r0 & 4) == 0) goto .L_01e2d7d2
    r0 = r0 & 4294967275
    r0 |= 16
    h[r4 + 16] = r0
    r1 = [r11 + 0]
    r2 = r1 + 40
    r7 = b[r2 + 12] (u)
    r3 = r7 + 1
    r1 = 1
    if (r7 == 255) goto .L_01e2d600
    r1 = r3
.L_01e2d600:
    b[r2 + 12] = r1
    b[r4 + 20] = r1
    r2 = b[r2 + 0] (u)
    if ((r2 & 16) != 0) goto .L_01e2d7d2
    b[sp+32] = r10
    r0 = 2
    b[sp+33] = r0
    r0 = h[r4 + 34] (u)
    b[sp+34] = r0
    r0 = r0 >> 8
    b[sp+35] = r0
    r3 = h[r4 + 32] (u)
    r0 = h[r4 + 4] (u)
    r2 = sp + 32
    [sp+8] = r2
    r2 = 4
    [sp+4] = r2
    r2 = r1.b0 (u)
    r1 = 4
    [sp] = r14
    call fn_01e2d07e
    r0 = h[r4 + 16] (u)
    goto .L_01e2d7d2
.L_01e2d63a:
    r0 = r7 + 6
    r1 = 35
    r2 = 0
    call fn_01e2d264
    if (r0 != 33) goto .L_01e2d64c
    r0 = h[r9 + 8] (u)
    if (r0 == 0) goto .L_01e2d7ea
.L_01e2d64c:
    r0 = b[r7 + 2] (u)
    if (r0 == 5) goto .L_01e2d85a
    r0 = [r11 + 0]
    r3 = b[r0 + 52] (u)
    r2 = r3 + 1
    r1 = 1
    if (r3 == 255) goto .L_01e2d666
    r1 = r2
.L_01e2d666:
    b[r0 + 52] = r1
    b[r4 + 20] = r1
    r0 = 5
    b[r4 + 18] = r0
    r0 = h[r4 + 4] (u)
    r2 = r1.b0 (u)
    r1 = 10
    r3 = 2
    call fn_01e2d07e
    goto .L_01e2d7ea
.L_01e2d67c:
    r2 = b[r4 + 19] (u)
    r0 = h[r4 + 4] (u)
    r1 = b[r4 + 21] (u)
    [sp+8] = r14
    [sp+4] = r1
    r1 = 3
    r3 = 0
    [sp] = r14
    call fn_01e2d07e
    r0 = b[r4 + 21] (u)
    if (r0 != 1) goto .L_01e2d73e
    r0 = 15
    b[r7 + 2] = r0
    goto .L_01e2d7ea
.L_01e2d69e:
    b[r4 + 18] = r15
    r0 = h[r4 + 16] (u)
    r0 |= 4
    h[r4 + 16] = r0
    r3 = h[r4 + 30] (u)
    r2 = b[r4 + 19] (u)
    r0 = h[r4 + 4] (u)
    r4 = h[r4 + 32] (u)
    [sp+8] = r14
    [sp+4] = r14
    r1 = 3
    goto .L_01e2d6e4
.L_01e2d6bc:
    r0 = [r11 + 0]
    r3 = b[r0 + 52] (u)
    r2 = r3 + 1
    r1 = 1
    if (r3 == 255) goto .L_01e2d6d0
    r1 = r2
.L_01e2d6d0:
    b[r0 + 52] = r1
    b[r4 + 20] = r1
    b[r4 + 18] = r12
    r3 = h[r4 + 32] (u)
    r0 = h[r4 + 4] (u)
    r4 = h[r4 + 30] (u)
    r2 = r1.b0 (u)
    r1 = 6
.L_01e2d6e4:
    [sp] = r4
    call fn_01e2d07e
    goto .L_01e2d7ea
.L_01e2d6ea:
    r3 = h[r4 + 30] (u)
    r2 = b[r4 + 19] (u)
    r0 = h[r4 + 4] (u)
    r7 = h[r4 + 32] (u)
    r1 = 7
    [sp] = r7
    call fn_01e2d07e
    r0 = r4
    call fn_01e2d3d0
    goto .L_01e2d7ea
.L_01e2d6fe:
    r1 = r0 & 4294967287
    r2 = r0 & 256
    r3 = r2 >> 3
    r3 ^= 32
    r1 |= r3
    h[r4 + 16] = r1
    r13 = r2 >> 8
    if ((r1 & 512) != 0) goto .L_01e2d750
    if ((r1 & 64) != 0) goto .L_01e2d78c
    r0 = r0.b0 (s)
    ifs (r0 < 0) goto .L_01e2d7c4
    r3 = h[r4 + 32] (u)
    r2 = b[r4 + 19] (u)
    r0 = h[r4 + 4] (u)
    [sp+12] = r14
    [sp+8] = r14
    [sp+4] = r14
    r1 = 5
    [sp] = r13
    call fn_01e2d07e
    r1 = h[r4 + 16] (u)
    goto .L_01e2d7c4
.L_01e2d73e:
    r0 = [r11 + 0]
    r0 += 8
    r1 = r4
    call fn_01e2c2ec
    r0 = r4
    call fn_01e2d24e
    goto .L_01e2d7ea
.L_01e2d750:
    r0 = b[r4 + 47] (u)
    b[sp+32] = r0
    r0 = 2
    b[sp+33] = r0
    r0 = h[r4 + 52] (u)
    b[sp+34] = r0
    r0 = r0 >> 8
    b[sp+35] = r0
    r3 = h[r4 + 32] (u)
    r2 = b[r4 + 19] (u)
    r0 = h[r4 + 4] (u)
    r1 = sp + 32
    [sp+12] = r1
    r1 = 4
    [sp+8] = r1
    [sp+4] = r8
    r1 = 5
    [sp] = r13
    call fn_01e2d07e
    r0 = h[r4 + 16] (u)
    r1 = r0 & 4294967263
    goto .L_01e2d7c2
.L_01e2d78c:
    b[sp+32] = r10
    r0 = 2
    b[sp+33] = r0
    r0 = h[r4 + 36] (u)
    b[sp+34] = r0
    r0 = r0 >> 8
    b[sp+35] = r0
    r3 = h[r4 + 32] (u)
    r2 = b[r4 + 19] (u)
    r0 = h[r4 + 4] (u)
    r1 = sp + 32
    [sp+12] = r1
    r1 = 4
    [sp+8] = r1
    [sp+4] = r14
    r1 = 5
    [sp] = r13
    call fn_01e2d07e
    r0 = h[r4 + 16] (u)
    r1 = r0 & 4294967231
.L_01e2d7c2:
    h[r4 + 16] = r1
.L_01e2d7c4:
    r13 = 13062
    r0 = 65279
    r0 &= r1
    h[r4 + 16] = r0
.L_01e2d7d2:
    r0 = r0 & 34
    if (r0 != 34) goto .L_01e2d7ea
    r0 = 8
    b[r4 + 18] = r0
    r1 = 0
    r0 = r4
    call fn_01e2d32c
    r1 = 1
    r0 = r4
    call fn_01e2d3a4
.L_01e2d7ea:
    if (r5 != 0) goto .L_01e2d536
.L_01e2d7ee:
    r0 = sp + 16
    call fn_01e2d420
    call fn_01e2bfd2
    if (r0 == 0) goto .L_01e2d85a
    r5 = 0
.L_01e2d7fa:
    r0 = sp + 16
    call fn_01e2bfee
    r4 = r0
    r0 = [r4 + 12]
    if (r0 > 1) goto .L_01e2d852
    r0 = h[r4 + 4] (u)
    call fn_01e2d0e8
    if (r0 == 0) goto .L_01e2d852
    r1 = [r4 + 44]
    r0 = r4 + 48
    if (r1 == 4) goto .L_01e2d838
    if (r1 == 2) goto .L_01e2d844
    if (r1 != 1) goto .L_01e2d852
    [r4 + 44] = r5
    r3 = h[r4 + 50] (u)
    r2 = b[r0 + 0] (u)
    r0 = h[r4 + 4] (u)
    r6 = h[r4 + 52] (u)
    r1 = h[r4 + 54] (u)
    r4 = h[r4 + 56] (u)
    [sp+8] = r4
    [sp+4] = r1
    r1 = 18
    [sp] = r6
    goto .L_01e2d850
.L_01e2d838:
    [r4 + 44] = r5
    r2 = b[r0 + 0] (u)
    r0 = h[r4 + 4] (u)
    r1 = 19
    r3 = 1
    goto .L_01e2d850
.L_01e2d844:
    [r4 + 44] = 3
    r2 = b[r0 + 0] (u)
    r0 = h[r4 + 4] (u)
    r1 = 19
    r3 = 0
.L_01e2d850:
    call fn_01e2d21a
.L_01e2d852:
    r0 = sp + 16
    call fn_01e2bfd2
    if (r0 != 0) goto .L_01e2d7fa
.L_01e2d85a:
    sp += 52
    {pc, r15-r4} = [sp++]
#endif /* REPLACE_fn_01e2d428 */
#ifndef REPLACE_fn_01e2d85e

/* sub_01e2d85e (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2d85e */
.globl fn_01e2d85e
.type fn_01e2d85e, @function
fn_01e2d85e:
    [--sp] = {rets, r6-r4}
    r4 = g_ram_21f8
    r4 = [r4 + 0]
    r5 = [r4 + 36]
    ifs (r5 > 2) goto .L_01e2d898
    r5 = r5 << 3
    r6 = r4 + 12
    h[r6+r5] = r0
    r0 = [r4 + 36]
    r0 = r0 << 3
    r0 += r6
    b[r0 + 3] = r1
    r0 = [r4 + 36]
    r0 = r0 << 3
    r0 += r6
    b[r0 + 2] = r2
    r0 = [r4 + 36]
    r1 = [sp+16]
    r2 = r0 << 3
    r2 += r6
    h[r2 + 4] = r3
    h[r2 + 6] = r1
    r0 += 1
    [r4 + 36] = r0
    call fn_01e2d428
.L_01e2d898:
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e2d85e */
#ifndef REPLACE_fn_01e2d89a

/* sub_01e2d89a (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2d89a */
.globl fn_01e2d89a
.type fn_01e2d89a, @function
fn_01e2d89a:
    r1 = 4
    r0 = [r1 + 0]
    if (r0 == 0) goto fn_01e2d8a6
    r2 = [r0 + 0]
    [r1 + 0] = r2
    rts
#endif /* REPLACE_fn_01e2d89a */
#ifndef REPLACE_fn_01e2d8a6

/* sub_01e2d8a6 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2d8a6 */
.globl fn_01e2d8a6
.type fn_01e2d8a6, @function
fn_01e2d8a6:
    r0 = 0
    rts
#endif /* REPLACE_fn_01e2d8a6 */
#ifndef REPLACE_fn_01e2d8aa

/* sub_01e2d8aa (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2d8aa */
.globl fn_01e2d8aa
.type fn_01e2d8aa, @function
fn_01e2d8aa:
    [--sp] = {rets, r10-r4}
    sp += -4
    r4 = r0
    r0 = b[r1 + 0] (u)
    r2 = b[r4 + 18] (u)
    if (r0 != 6) goto fn_01e2d8d4
    if (r2 > 13) goto .L_01e2d8d0
    r0 = 1
    r0 <<= r2
    if ((r0 & 9088) == 0) goto .L_01e2d8d0
    r0 = b[r1 + 1] (u)
    b[r4 + 19] = r0
    r0 = 14
    b[r4 + 18] = r0
    call fn_01e2d428
.globl L_code_01e2d8d0
L_code_01e2d8d0:
.L_01e2d8d0:
    sp += 4
    {pc, r10-r4} = [sp++]
#endif /* REPLACE_fn_01e2d8aa */
#ifndef REPLACE_fn_01e2d8d4

/* sub_01e2d8d4 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2d8d4 */
.globl fn_01e2d8d4
.type fn_01e2d8d4, @function
fn_01e2d8d4:
    r2 += -5
    if (r2 > 4) goto L_code_01e2d8d0
    r3 = r2 << 1
    r5 = g_ram_21f8
    r8 = r4 + 36
    tbh [r3]
.Ljtbl_01e2d8e8:
    .short (.L_01e2d8f4 - .Ljtbl_01e2d8e8) / 2
    .short (.L_01e2d94a - .Ljtbl_01e2d8e8) / 2
    .short (.L_01e2d976 - .Ljtbl_01e2d8e8) / 2
    .short (.L_01e2d8f2 - .Ljtbl_01e2d8e8) / 2
    .short (.L_01e2da24 - .Ljtbl_01e2d8e8) / 2
.L_01e2d8f2:
    goto L_code_01e2d8d0
.L_01e2d8f4:
    if (r0 != 11) goto L_code_01e2d8d0
    r0 = 6
    b[r4 + 18] = r0
    r0 = b[r1 + 3] (u)
    r2 = b[r1 + 2] (u)
    r2 <= insert(r0, p:8, l:24)
    r0 = r2 + 4
    r2 = r0.l (u)
    if (r2 < 5) goto .L_01e2d938
    r0 = 4
    r3 = 4
.L_01e2d910:
    r5 = r3 + 2
    r5 = r5.l (u)
    r6 = r1 + r5
    r7 = b[r6 + 1] (u)
    r6 = b[r6 + 0] (u)
    r6 <= insert(r7, p:8, l:8)
    if (r6 != 0) goto .L_01e2d92e
    r0 += r1
    r6 = b[r0 + 1] (u)
    r0 = b[r0 + 0] (u)
    r0 <= insert(r6, p:8, l:8)
    if (r0 == 2) goto .L_01e2da72
.L_01e2d92e:
    r0 = r3 + 4
    r3 = r5 + 2
    r0 = r0.l (u)
    if (r0 < r2) goto .L_01e2d910
.L_01e2d938:
    r3 = h[r4 + 28] (u)
    r2 = b[r4 + 20] (u)
    r0 = h[r4 + 4] (u)
    r4 = h[r4 + 30] (u)
    r1 = 2
    [sp] = r4
    call fn_01e2d07e
    goto L_code_01e2d8d0
.L_01e2d94a:
    if (r0 != 3) goto L_code_01e2d8d0
    r0 = b[r1 + 8] (u)
    r2 = b[r1 + 9] (u)
    r3 = r0
    r3 <= insert(r2, p:8, l:24)
    r2 = r3.l (u)
    if (r2 == 1) goto L_code_01e2d8d0
    if (r2 != 0) goto .L_01e2da44
    r0 = b[r1 + 5] (u)
    r1 = b[r1 + 4] (u)
    r1 <= insert(r0, p:8, l:24)
    h[r4 + 32] = r1
    r0 = 7
    b[r4 + 18] = r0
    r0 = h[r4 + 16] (u)
    r0 |= 4
    h[r4 + 16] = r0
    goto L_code_01e2d8d0
.L_01e2d976:
    if (r0 == 5) goto .L_01e2da2e
    if (r0 != 4) goto .L_01e2dab0
    r0 = h[r4 + 16] (u)
    r10 = r0 | 8
    h[r4 + 16] = r10
    r3 = b[r1 + 6] (u)
    r5 = b[r1 + 1] (u)
    b[r4 + 19] = r5
    if ((r3 & 1) == 0) goto .L_01e2d99e
    r2 = 264
    r10 = r0 | r2
    h[r4 + 16] = r10
.L_01e2d99e:
    r0 = b[r1 + 3] (u)
    r3 = b[r1 + 2] (u)
    r3 <= insert(r0, p:8, l:24)
    r0 = r3 + 4
    r9 = r0.l (u)
    if (r9 < 9) goto .L_01e2da1a
    r0 = 8
    r6 = 8
.L_01e2d9b2:
    r0 = b[r1+r0] (u)
    r3 = r6 + 1
    r3 = r3.l (u)
    r5 = b[r1+r3] (u)
    r7 = r0 & 4294967167
    r0 = r0.b0 (s)
    r6 += 2
    if (r7 != 1) goto .L_01e2d9e2
    if (r5 != 2) goto .L_01e2d9e2
    r3 = r6.l (u)
    r3 += r1
    r2 = b[r3 + 1] (u)
    r3 = b[r3 + 0] (u)
    r3 <= insert(r2, p:8, l:24)
    h[r4 + 36] = r3
    r10 |= 64
    h[r4 + 16] = r10
.L_01e2d9e2:
    r3 = r7 + -1
    ifs (r0 < 0) goto .L_01e2da06
    r0 = r3.b0 (u)
    if (r0 < 6) goto .L_01e2da12
    b[r8 + 11] = r7
    r0 = r6.l (u)
    r0 += r1
    r2 = b[r0 + 1] (u)
    r0 = b[r0 + 0] (u)
    r0 <= insert(r2, p:8, l:24)
    h[r4 + 52] = r0
    r10 |= 512
    goto .L_01e2da0e
.L_01e2da06:
    r0 = r3.b0 (u)
    if (r0 < 6) goto .L_01e2da12
    r10 |= 256
.L_01e2da0e:
    h[r4 + 16] = r10
.L_01e2da12:
    r6 += r5
    r0 = r6.l (u)
    if (r0 < r9) goto .L_01e2d9b2
.L_01e2da1a:
    if ((r10 & 256) != 0) goto .L_01e2dab0
    r0 = r10 | 1
    goto .L_01e2daae
.L_01e2da24:
    if (r0 != 7) goto L_code_01e2d8d0
    r0 = r4
    call fn_01e2d3d0
    goto L_code_01e2d8d0
.L_01e2da2e:
    r0 = b[r1 + 9] (u)
    r1 = b[r1 + 8] (u)
    r1 <= insert(r0, p:8, l:24)
    r0 = r1.l (u)
    if (r0 == 1) goto .L_01e2da62
    if (r0 != 0) goto .L_01e2da6c
    r0 = h[r4 + 16] (u)
    r0 |= 2
    goto .L_01e2daae
.L_01e2da44:
    r1 = 1
    b[r4 + 18] = r1
    r0 += 99
    r1 = r0.b0 (u)
    r0 = r4
    call fn_01e2d32c
    r0 = [r5 + 0]
    r0 += 8
    r1 = r4
    call fn_01e2c2ec
    r0 = r4
    call fn_01e2d24e
    goto L_code_01e2d8d0
.L_01e2da62:
    r0 = [r5 + 0]
    r0 = b[r0 + 40] (u)
    if ((r0 & 16) != 0) goto .L_01e2da9c
.L_01e2da6c:
    r0 = 13
    b[r4 + 18] = r0
    goto .L_01e2dab0
.L_01e2da72:
    r0 = r3 + 4
    r0 = r0.l (u)
    r0 += r1
    r1 = b[r0 + 0] (u)
    r2 = b[r0 + 1] (u)
    r3 = b[r0 + 2] (u)
    r0 = b[r0 + 3] (u)
    r5 = r1
    r5 <= insert(r2, p:8, l:8)
    r5 <= insert(r3, p:16, l:8)
    r5 <= insert(r0, p:24, l:8)
    [r4 + 40] = r5
    if ((r1 & 16) != 0) goto .L_01e2d938
    r0 = 0
    b[r8 + 2] = r0
    goto .L_01e2d938
.L_01e2da9c:
    r0 = h[r4 + 16] (u)
    r1 = 0
    b[r8 + 2] = r1
    r1 = 7
    b[r4 + 18] = r1
    r0 = r0 & 4294967275
    r0 |= 4
.L_01e2daae:
    h[r4 + 16] = r0
.L_01e2dab0:
    r0 = h[r4 + 16] (u)
    r0 = r0 & 34
    if (r0 != 34) goto L_code_01e2d8d0
    r0 = 8
    b[r4 + 18] = r0
    r1 = 0
    r0 = r4
    call fn_01e2d32c
    r1 = 1
    r0 = r4
    call fn_01e2d3a4
    goto L_code_01e2d8d0
#endif /* REPLACE_fn_01e2d8d4 */
#ifndef REPLACE_fn_01e2dacc

/* sub_01e2dacc (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2dacc */
.globl fn_01e2dacc
.type fn_01e2dacc, @function
fn_01e2dacc:
    [--sp] = {rets, r5, r4}
    r5 = r0
    call fn_02005860
    r0 = g_ram_21f8
    r0 = [r0 + 0]
    r4 = [r0 + 8]
    if (r4 == 0) goto .L_01e2daea
.L_01e2dae0:
    r0 = h[r4 + 30] (u)
    if (r0 == r5) goto .L_01e2daf2
    r4 = [r4 + 0]
    if (r4 != 0) goto .L_01e2dae0
.L_01e2daea:
    call fn_02005864
    r4 = 0
    goto .L_01e2daf6
.L_01e2daf2:
    call fn_02005864
.L_01e2daf6:
    r0 = r4
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e2dacc */
#ifndef REPLACE_fn_01e2dafa

/* sub_01e2dafa (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2dafa */
.globl fn_01e2dafa
.type fn_01e2dafa, @function
fn_01e2dafa:
    [--sp] = {rets, r15-r4}
    sp += -56
    r9 = r2
    r4 = r1
    r12 = g_ram_21f8
    if (r0 == 2) goto .L_01e2db3e
    if (r0 != 4) goto .L_01e2de60
    r0 = b[r4 + 0] (u)
    r1 = r0 + -6
    if (r1 > 9) goto .L_01e2dd7a
    tbb [r1]
.Ljtbl_01e2db1c:
    .byte (.L_01e2db26 - .Ljtbl_01e2db1c) / 2
    .byte (.L_01e2db28 - .Ljtbl_01e2db1c) / 2
    .byte (.L_01e2db26 - .Ljtbl_01e2db1c) / 2
    .byte (.L_01e2db28 - .Ljtbl_01e2db1c) / 2
    .byte (.L_01e2db28 - .Ljtbl_01e2db1c) / 2
    .byte (.L_01e2db28 - .Ljtbl_01e2db1c) / 2
    .byte (.L_01e2db28 - .Ljtbl_01e2db1c) / 2
    .byte (.L_01e2db28 - .Ljtbl_01e2db1c) / 2
    .byte (.L_01e2db26 - .Ljtbl_01e2db1c) / 2
    .byte (.L_01e2db26 - .Ljtbl_01e2db1c) / 2
.L_01e2db26:
    call fn_01e2d428
.L_01e2db28:
    r0 = [r12 + 0]
    r5 = [r0 + 0]
    r0 = 0
    r1 = 4
    r2 = 0
    [sp] = r9
    r3 = r4
    call r5
    goto .L_01e2de60
.L_01e2db3e:
    r0 = b[r4 + 7] (u)
    r1 = b[r4 + 6] (u)
    r1 <= insert(r0, p:8, l:24)
    r0 = r1.l (u)
    r1 = r0 + -1
    if (r1 > 5) goto .L_01e2dd92
    r3 = b[r4 + 1] (u)
    r2 = b[r4 + 0] (u)
    r3 = r3 << 8
    r3 = r3 & 3840
    r10 = r3 | r2
    r6 = r1 << 1
    r5 = g_ram_2208
    tbh [r6]
.Ljtbl_01e2db68:
    .short (.L_01e2db74 - .Ljtbl_01e2db68) / 2
    .short (.L_01e2dd92 - .Ljtbl_01e2db68) / 2
    .short (.L_01e2dd92 - .Ljtbl_01e2db68) / 2
    .short (.L_01e2dda6 - .Ljtbl_01e2db68) / 2
    .short (.L_01e2ddbc - .Ljtbl_01e2db68) / 2
    .short (.L_01e2de10 - .Ljtbl_01e2db68) / 2
.L_01e2db74:
    if (r9 < 9) goto .L_01e2de5c
    r0 = sp + 40
    r0 += 2
    [sp+12] = r0
    r15 = r10.l (u)
    r7 = 8
    r14 = 0
    r8 = g_ram_22a8
    [sp+16] = r10
    goto .L_01e2dd48
.L_01e2db92:
    if (r1 == 10) goto .L_01e2dbee
    if (r1 != 2) goto .L_01e2dc00
    r0 = b[r6 + 6] (u)
    r1 = b[r6 + 7] (u)
    r2 = b[r6 + 5] (u)
    r10 = b[r6 + 4] (u)
    r3 = r1 << 8
    r13 = r2 << 8
    r1 = r8
.L_01e2dbac:
    r2 = [r1 + 12]
    if ((r2 & 536870912) == 0) goto .L_01e2dbb6
    b[r1 + 17] = r14
.L_01e2dbb6:
    r1 += 24
    r2 = r8 + 24
    if (r1 < r2) goto .L_01e2dbac
    r2 = [r12 + 0]
    r11 = [r2 + 4]
    r3 |= r0
    if (r11 == 0) goto .L_01e2dbe6
    r13 = r13 | r10
.L_01e2dbd2:
    r0 = h[r11 + 4] (u)
    r1 = r13.l (u)
    if (r0 == r1) goto .L_01e2dc2e
    r11 = [r11 + 0]
    if (r11 != 0) goto .L_01e2dbd2
.L_01e2dbe6:
    r3 = r3.l (u)
    r1 = 2
    r0 = 2
    goto .L_01e2dbfc
.L_01e2dbee:
    r0 = b[r6 + 5] (u)
    r1 = b[r6 + 4] (u)
    r1 <= insert(r0, p:8, l:24)
    r0 = r1.l (u)
    r1 = 10
    r3 = 0
.L_01e2dbfc:
    [sp] = r0
    goto .L_01e2dd60
.L_01e2dc00:
    r0 = [r12 + 0]
    r0 = [r0 + 8]
    if (r0 == 0) goto .L_01e2dd66
    r3 = b[r6 + 5] (u)
    r2 = b[r6 + 4] (u)
    r2 <= insert(r3, p:8, l:8)
.L_01e2dc10:
    r3 = h[r0 + 4] (u)
    if (r3 != r15) goto .L_01e2dc28
    if ((r1 & 1) != 0) goto .L_01e2dc22
    r3 = h[r0 + 30] (u)
    if (r3 != r2) goto .L_01e2dc28
    goto .L_01e2dd38
.L_01e2dc22:
    r3 = b[r0 + 20] (u)
    if (r3 == r5) goto .L_01e2dd38
.L_01e2dc28:
    r0 = [r0 + 0]
    if (r0 != 0) goto .L_01e2dc10
    goto .L_01e2dd66
.L_01e2dc2e:
    [sp+8] = r3
    [sp+20] = r2
    r0 = r15
    call fn_01e426aa
    r3 = r0
    if (r3 == 0) goto .L_01e2dd66
    call fn_01e2d89a
    r10 = r0
    if (r0 == 0) goto .L_01e2dd3e
    r0 += 22
    r2 = 6
    [sp+4] = r0
    r1 = r3
    call rom_memcpy
    h[r10 + 28] = r13
    r0 = [sp+16]
    h[r10 + 4] = r0
    r0 = [r11 + 8]
    [r10 + 8] = r0
    r0 = [r11 + 12]
    [r10 + 12] = r0
    r2 = [sp+20]
    r0 = h[r2 + 54] (u)
    r1 = r0 + 1
    h[r2 + 54] = r1
    h[r10 + 30] = r0
    r0 = [sp+8]
    h[r10 + 32] = r0
    r0 = h[r11 + 6] (u)
    h[r10 + 34] = r0
    r1 = g_ram_10d0
    r3 = b[r1 + 21] (u)
    r1 = 672
    r2 = r1
    if ((r3 & 1) == 0) goto .L_01e2dc98
    r2 = 1006
.L_01e2dc98:
    h[r10 + 36] = r2
    b[r10 + 19] = r5
    r2 = [sp+20]
    r2 = b[r2 + 40] (u)
    r2 = r2 >> 2
    r2 = r2 & 4
    b[r10 + 38] = r2
    r2 = g_ram_10d0
    r2 = b[r2 + 21] (u)
    if ((r2 & 1) == 0) goto .L_01e2dcc0
    r1 = 1006
.L_01e2dcc0:
    if (r0 <= r1) goto .L_01e2dcc8
    h[r10 + 34] = r1
.L_01e2dcc8:
    r0 = 4
    b[r10 + 18] = r0
    h[r10 + 16] = r14
    r0 = [sp+20]
    r0 += 8
    r1 = r10
    call fn_01e2cf44
    r0 = 114
    b[sp+40] = r0
    r0 = 14
    b[sp+41] = r0
    r2 = 6
    r0 = [sp+12]
    r1 = [sp+4]
    call rom_memcpy
    r0 = h[r10 + 4] (u)
    b[sp+48] = r0
    r0 = r0 >> 8
    b[sp+49] = r0
    r0 = h[r10 + 28] (u)
    b[sp+50] = r0
    r0 = r0 >> 8
    b[sp+51] = r0
    r0 = h[r10 + 30] (u)
    b[sp+52] = r0
    r0 = r0 >> 8
    b[sp+53] = r0
    r0 = h[r10 + 32] (u)
    b[sp+54] = r0
    r0 = r0 >> 8
    b[sp+55] = r0
    r2 = sp + 40
    r1 = 4
    r3 = 16
    r0 = r10
    call fn_01e2d302
    goto .L_01e2dd66
.L_01e2dd38:
    r1 = r6
    call fn_01e2d8aa
    goto .L_01e2dd66
.L_01e2dd3e:
    r0 = [sp+8]
    r3 = r0.l (u)
    r1 = 2
    r0 = 4
    goto .L_01e2dbfc
.L_01e2dd48:
    r6 = r4 + r7
    r1 = b[r6 + 0] (u)
    r5 = b[r6 + 1] (u)
    if (r1 == 0) goto .L_01e2dd58
    if (r1 == 9) goto .L_01e2dd58
    if (r1 < 12) goto .L_01e2db92
.L_01e2dd58:
    r1 = 1
    r3 = 0
    [sp] = r14
.L_01e2dd60:
    r0 = r15
    r2 = r5
    call fn_01e2d85e
.L_01e2dd66:
    r0 = b[r6 + 3] (u)
    r1 = b[r6 + 2] (u)
    r1 <= insert(r0, p:8, l:24)
    r0 = r7 + r1
    r0 += 4
    r7 = r0.l (u)
    if (r7 < r9) goto .L_01e2dd48
    goto .L_01e2de5c
.L_01e2dd7a:
    if (r0 == 19) goto .L_01e2de26
    if (r0 != 115) goto .L_01e2db28
    r0 = [r12 + 0]
    r0 = [r0 + 8]
    if (r0 == 0) goto .L_01e2db28
.L_01e2dd8c:
    r0 = [r0 + 0]
    if (r0 != 0) goto .L_01e2dd8c
    goto .L_01e2db28
.L_01e2dd92:
    call fn_01e2dacc
    if (r0 == 0) goto .L_01e2de5c
    r2 = r4 + 8
    r1 = r9 + -8
    r3 = r1.l (u)
    r1 = 6
    call fn_01e2d302
    goto .L_01e2de5c
.L_01e2dda6:
    r5 = [r5 + 0]
    if (r5 == 0) goto .L_01e2de5c
    r1 = r10.l (u)
    r2 = r4 + 8
    r0 = r9 + -8
    r3 = r0.l (u)
    r0 = 8
    call r5
    goto .L_01e2de5c
.L_01e2ddbc:
    r0 = b[r4 + 11] (u)
    r1 = b[r4 + 10] (u)
    r1 <= insert(r0, p:8, l:8)
    r0 = r1 + 12
    if (r0 > r9) goto .L_01e2de5c
    r5 = b[r4 + 9] (u)
    r6 = b[r4 + 8] (u)
    r7 = r4 + 8
    r1 = 2
    r0 = r7
    call fn_01e2bfc4
    if (r6 == 7) goto .L_01e2de5c
    r12 = g_ram_21fc
    if (r6 == 19) goto .L_01e2de48
    if (r6 != 18) goto .L_01e2de4c
    if (r0 < 8) goto .L_01e2de4c
    r6 = r10.l (u)
    r0 = r6
    call fn_01e2c00e
    r11 = r0
    if (r0 == 0) goto .L_01e2df0a
    r0 = b[r0 + 40] (u)
    if (r0 == 0) goto .L_01e2dea0
    r2 = b[r4 + 17] (u)
    r0 = 0
    r1 = 31
    r3 = 0
    [sp] = r0
    r0 = r6
    goto .L_01e2de5a
.L_01e2de10:
    r5 = [r5 + 8]
    if (r5 == 0) goto .L_01e2de5c
    r1 = r10.l (u)
    r2 = r4 + 8
    r0 = r9 + -8
    r3 = r0.l (u)
    r0 = 9
    call r5
    goto .L_01e2de5c
.L_01e2de26:
    call fn_01e2d428
    r0 = [r12 + 0]
    r5 = [r0 + 8]
    if (r5 == 0) goto .L_01e2db28
.L_01e2de34:
    r0 = b[r5 + 18] (u)
    if (r0 != 8) goto .L_01e2de42
    r1 = 1
    r0 = r5
    call fn_01e2d3a4
.L_01e2de42:
    r5 = [r5 + 0]
    if (r5 != 0) goto .L_01e2de34
    goto .L_01e2db28
.L_01e2de48:
    if (r0 >= 2) goto .L_01e2de64
.L_01e2de4c:
    r2 = 0
    r0 = r10.l (u)
    r1 = 31
    r3 = 0
    [sp] = r2
    r2 = r5
.L_01e2de5a:
    call fn_01e2d85e
.L_01e2de5c:
    call fn_01e2d428
.L_01e2de60:
    sp += 56
    {pc, r15-r4} = [sp++]
.L_01e2de64:
    r1 = 4
    r4 = 4
    r0 = r7
    call fn_01e2bfc4
    r1 = 119
    b[sp+34] = r1
    b[sp+35] = r4
    b[sp+36] = r2
    r1 = r3 >> 8
    r2 = [r12 + 0]
    b[sp+37] = r1
    b[sp+38] = r0
    r0 = r0 >> 8
    b[sp+39] = r0
    if (r2 == 0) goto .L_01e2de5c
    r2 = sp + 34
    r0 = 4
    r1 = 0
    r3 = 6
    call fn_01e0109c
    goto .L_01e2de5c
.L_01e2dea0:
    r0 = g_ram_21de
    r14 = h[r0 + 10] (u)
    r15 = h[r0 + 8] (u)
    r6 = h[r0 + 6] (u)
    r2 = h[r0 + 4] (u)
    r3 = h[r0 + 2] (u)
    r13 = h[r0 + 0] (u)
    r1 = 4
    r0 = r7
    call fn_01e2bfc4
    r8 = r0
    r1 = 6
    r0 = r7
    call fn_01e2bfc4
    r9 = r0
    r1 = 8
    r0 = r7
    call fn_01e2bfc4
    r10 = r0
    r1 = 10
    r0 = r7
    call fn_01e2bfc4
    r7 = r0
    if (r8 < r13) goto .L_01e2df00
    if (r9 > r3) goto .L_01e2df00
    if (r10 < r2) goto .L_01e2df00
    if (r10 > r6) goto .L_01e2df00
    if (r7 < r15) goto .L_01e2df00
    if (r7 > r14) goto .L_01e2df00
    r0 = r4 + 12
    call fn_01e14580
    if (r0 == 0) goto fn_01e2df6e
.L_01e2df00:
    r0 = 4
    [r11 + 44] = r0
.globl L_code_01e2df06
L_code_01e2df06:
    b[r11 + 48] = r5
.L_01e2df0a:
    r0 = [r12 + 0]
    if (r0 == 0) goto .L_01e2de5c
    r0 = 118
    b[sp+24] = r0
    r0 = 8
    b[sp+25] = r0
    r0 = b[r4 + 14] (u)
    r1 = b[r4 + 18] (u)
    r2 = b[r4 + 12] (u)
    r3 = b[r4 + 13] (u)
    r5 = b[r4 + 19] (u)
    r6 = b[r4 + 17] (u)
    r7 = b[r4 + 16] (u)
    r4 = b[r4 + 15] (u)
    b[sp+33] = r5
    b[sp+31] = r6
    b[sp+30] = r7
    b[sp+29] = r4
    b[sp+27] = r3
    b[sp+26] = r2
    r1 <= insert(r5, p:8, l:8)
    r7 <= insert(r1, p:16, l:16)
    r1 = r7 >> 16
    b[sp+32] = r1
    r0 <= insert(r4, p:8, l:8)
    r2 <= insert(r0, p:16, l:16)
    r0 = r2 >> 16
    b[sp+28] = r0
    r2 = sp + 24
    r0 = 4
    r1 = 0
    r3 = 10
    call fn_01e0109c
    goto .L_01e2de5c
#endif /* REPLACE_fn_01e2dafa */
#ifndef REPLACE_fn_01e2df6e

/* sub_01e2df6e (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2df6e */
.globl fn_01e2df6e
.type fn_01e2df6e, @function
fn_01e2df6e:
    [r11 + 44] = 2
    h[r11 + 50] = r8
    h[r11 + 52] = r9
    h[r11 + 54] = r10
    h[r11 + 56] = r7
    goto L_code_01e2df06
#endif /* REPLACE_fn_01e2df6e */
#ifndef REPLACE_fn_01e2df84

/* sub_01e2df84 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2df84 */
.globl fn_01e2df84
.type fn_01e2df84, @function
fn_01e2df84:
    [--sp] = {rets, r6-r4}
    sp += -12
    r6 = g_ram_1fc0
    r0 = h[r6 + 536] (u)
    if (r0 == 0) goto .L_01e2dfd6
    r0 = b[r6 + 9] (u)
    r1 = b[r6 + 8] (u)
    r0 = r0 << 8
    r0 = r0 & 3840
    r4 = r0 | r1
    r0 = r4
    call fn_01e2d0d6
    ifs (r0 < 1) goto .L_01e2dfd6
    r5 = r4.l (u)
    r0 = r5
    call fn_01e2c00e
    r4 = r0
    if (r4 == 0) goto .L_01e2dfca
    r0 = r5
    call fn_01e2d0d6
    ifs (r0 <= 0) goto .L_01e2dfd6
    r0 = r4
    call fn_01e2d120
    goto .L_01e2e004
.L_01e2dfca:
    r0 = r6 + 533
    r1 = 0
    r2 = 5
    call rom_memset
.L_01e2dfd6:
    r4 = [r6 + 0]
    if (r4 == 0) goto .L_01e2e004
    r5 = 0
    r6 = 65535
.L_01e2dfe2:
    r0 = [r4 + 44]
    if (r0 != 3) goto .L_01e2e000
    [r4 + 44] = r5
    h[r4 + 50] = r5
    r3 = h[r4 + 54] (u)
    r1 = h[r4 + 52] (u)
    r0 = h[r4 + 4] (u)
    r2 = h[r4 + 56] (u)
    [sp+8] = r6
    [sp+4] = r5
    [sp] = r2
    r2 = r1
    call fn_01e41af6
.L_01e2e000:
    r4 = [r4 + 0]
    if (r4 != 0) goto .L_01e2dfe2
.L_01e2e004:
    sp += 12
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e2df84 */
#ifndef REPLACE_fn_01e2e008

/* sub_01e2e008 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2e008 */
.globl fn_01e2e008
.type fn_01e2e008, @function
fn_01e2e008:
    sp += -200
    call fn_01e2cd44
    r0 = 0
    r1 = 3
    r2 = 43
    r4 = 0
    call fn_01e2c7da
    r0 = g_ram_10c0
    b[r0 + 0] = r4
    r0 = sp + 16
    r1 = r0 + 12
    [sp] = r1
    r1 = sp + 157
    r1 += 12
    [sp+4] = r1
    r14 = r0 + 4
    r8 = 4290772991
    r10 = g_ram_10c8
    r12 = __weak_undef_0
    r13 = g_ram_1fc0
    r15 = g_ram_21f8
.L_01e2e04e:
    r1 = sp + 16
    r0 = 0
    r2 = 32
    call rom_os_taskq_pend
    if (r0 != 13) goto .L_01e2e04e
    r0 = [sp+16]
    r0 += r8
    if (r0 > 5) goto .L_01e2e454
    r1 = r0 << 1
    tbh [r1]
.Ljtbl_01e2e068:
    .short (.L_01e2e074 - .Ljtbl_01e2e068) / 2
    .short (.L_01e2e08a - .Ljtbl_01e2e068) / 2
    .short (.L_01e2e454 - .Ljtbl_01e2e068) / 2
    .short (.L_01e2e0da - .Ljtbl_01e2e068) / 2
    .short (.L_01e2e454 - .Ljtbl_01e2e068) / 2
    .short (.L_01e2e0e8 - .Ljtbl_01e2e068) / 2
.L_01e2e074:
    r0 = b[sp+20] (u)
    ifs (r0 > 18) goto .L_01e2e106
    if (r0 == 5) goto .L_01e2e120
    if (r0 == 8) goto .L_01e2e112
    if (r0 != 14) goto .L_01e2e1f0
    goto .L_01e2e22e
.L_01e2e08a:
    r4 = [sp+20]
    r0 = b[r4 + 1] (u)
    r1 = b[r4 + 0] (u)
    r0 = r0 << 8
    r0 = r0 & 3840
    r0 |= r1
    if (r0 < 80) goto .L_01e2e454
    r0 = r0.l (u)
    call fn_01e2c00e
    r1 = b[r4 + 3] (u)
    r5 = b[r4 + 2] (u)
    r7 = r0
    if (r7 == 0) goto .L_01e2e2ae
    r0 = b[r4 + 1] (u)
    r5 <= insert(r1, p:8, l:24)
    r0 = uextra(r0, p:4, l:2)
    r11 = r7 + 1234
    if (r0 == 2) goto .L_01e2e28a
    if (r0 != 1) goto .L_01e2e2ae
    r0 = h[r11 + 0] (u)
    if (r0 == 0) goto .L_01e2e2ae
    r2 = r5.l (u)
    r1 = r0 + r2
    if (r1 < 530) goto .L_01e2e2c2
    r0 = 0
    h[r11 + 0] = r0
    goto .L_01e2e2ae
.L_01e2e0da:
    r0 = [sp+20]
    call rom_os_sem_post
    r0 = 20
    call rom_os_time_dly
    goto .L_01e2e454
.L_01e2e0e8:
    r0 = [r15 + 0]
    r4 = [r0 + 8]
    if (r4 == 0) goto .L_01e2e454
.L_01e2e0f2:
    r0 = b[r4 + 18] (u)
    if (r0 != 8) goto .L_01e2e100
    r1 = 0
    r0 = r4
    call fn_01e2d3a4
.L_01e2e100:
    r4 = [r4 + 0]
    if (r4 != 0) goto .L_01e2e0f2
    goto .L_01e2e454
.L_01e2e106:
    if (r0 == 19) goto .L_01e2e1a2
    if (r0 == 62) goto .L_01e2e20c
    if (r0 != 20) goto .L_01e2e1f0
.L_01e2e112:
    r0 = b[sp+24] (u)
    r4 = b[sp+23] (u)
    r4 <= insert(r0, p:8, l:24)
    goto .L_01e2e1ea
.L_01e2e120:
    r0 = b[sp+24] (u)
    r1 = b[sp+23] (u)
    r1 <= insert(r0, p:8, l:24)
    r4 = r1.l (u)
    if (r4 < 80) goto .L_01e2e1f0
    r0 = b[sp+22] (u)
    if (r0 != 0) goto .L_01e2e1fe
    r0 = h[r13 + 536] (u)
    if (r0 == 0) goto .L_01e2e15e
    r0 = b[r13 + 9] (u)
    r1 = b[r13 + 8] (u)
    r0 = r0 << 8
    r0 = r0 & 3840
    r0 |= r1
    if (r4 != r0) goto .L_01e2e15e
    r0 = r13 + 533
    r1 = 0
    r2 = 5
    call rom_memset
.L_01e2e15e:
    r0 = b[sp+21] (u)
    r1 = r0 + 1
    r0 = r14
    call fn_01e2ce6e
    r0 = [r13 + 0]
    r1 = 0
    [sp+144] = r1
    [sp+148] = r13
    [sp+152] = r0
    goto .L_01e2e198
.L_01e2e17e:
    r0 = sp + 144
    call fn_01e2bfee
    r1 = r0
    r0 = h[r1 + 4] (u)
    if (r0 != r4) goto .L_01e2e198
    r0 = r13
    call fn_01e2c2ec
    r0 = r1
    call fn_01e2ceac
.L_01e2e198:
    r0 = sp + 144
    call fn_01e2bfd2
    if (r0 != 0) goto .L_01e2e17e
    goto .L_01e2e454
.L_01e2e1a2:
    r0 = b[sp+22] (u)
    if (r0 == 0) goto .L_01e2e1f0
    r7 = 3
    r6 = 0
.L_01e2e1ac:
    r0 = r14
    r1 = r7
    call fn_01e2bfc4
    r4 = r0
    if (r4 < 80) goto .L_01e2e1e0
    r1 = r7 + 2
    r0 = r14
    call fn_01e2bfc4
    r5 = r0
    r7 += 4
    r0 = r4
    call fn_01e2c00e
    if (r0 == 0) goto .L_01e2e1e0
    r3 = b[r0 + 1238] (u)
    r2 = r3 - r5
    r1 = 0
    if (r3 < r5) goto .L_01e2e1dc
    r1 = r2
.L_01e2e1dc:
    b[r0 + 1238] = r1
.L_01e2e1e0:
    r0 = b[sp+22] (u)
    r6 += 1
    ifs (r6 < r0) goto .L_01e2e1ac
.L_01e2e1ea:
    r0 = r4.l (u)
    if (r0 > 79) goto .L_01e2e1fe
.L_01e2e1f0:
    r0 = b[sp+21] (u)
    r2 = r0 + 1
    r0 = 4
    r1 = r14
    call fn_01e2dafa
    goto .L_01e2e454
.L_01e2e1fe:
    r0 = b[sp+21] (u)
    r1 = r0 + 1
    r0 = r14
    call fn_01e2ce6e
    goto .L_01e2e452
.L_01e2e20c:
    r0 = b[sp+22] (u)
    r0 += -1
    if (r0 > 9) goto .L_01e2e22e
    r1 = r0 << 1
    tbh [r1]
.Ljtbl_01e2e21a:
    .short (.L_01e2e23c - .Ljtbl_01e2e21a) / 2
    .short (.L_01e2e2f8 - .Ljtbl_01e2e21a) / 2
    .short (.L_01e2e3ce - .Ljtbl_01e2e21a) / 2
    .short (.L_01e2e22e - .Ljtbl_01e2e21a) / 2
    .short (.L_01e2e22e - .Ljtbl_01e2e21a) / 2
    .short (.L_01e2e22e - .Ljtbl_01e2e21a) / 2
    .short (.L_01e2e22e - .Ljtbl_01e2e21a) / 2
    .short (.L_01e2e22e - .Ljtbl_01e2e21a) / 2
    .short (.L_01e2e22e - .Ljtbl_01e2e21a) / 2
    .short (.L_01e2e400 - .Ljtbl_01e2e21a) / 2
.L_01e2e22e:
    r0 = b[sp+21] (u)
    r1 = r0 + 1
    r0 = r14
    call fn_01e2ce6e
    goto .L_01e2e454
.L_01e2e23c:
    r4 = b[sp+27] (u)
    r0 = [sp]
    r1 = r4
    call fn_01e2cece
    r1 = b[sp+23] (u)
    r7 = r0
    if (r1 != 0) goto .L_01e2e414
    if (r7 != 0) goto .L_01e2e25e
    r0 = [sp]
    r1 = r4
    call fn_01e2cf58
    r7 = r0
    if (r7 == 0) goto .L_01e2e1f0
.L_01e2e25e:
    r0 = b[sp+26] (u)
    b[r7 + 40] = r0
    r1 = 4
    r0 = r14
    call fn_01e2bfc4
    r4 = r0
    h[r7 + 4] = r4
    r1 = 14
    r0 = r14
    call fn_01e2bfc4
    h[r7 + 6] = r0
    r1 = 16
    r0 = r14
    call fn_01e2bfc4
    h[r7 + 8] = r0
    r1 = 17
    goto .L_01e2e4aa
.L_01e2e28a:
    r0 = h[r11 + 0] (u)
    if (r0 == 0) goto .L_01e2e296
    r0 = 0
    h[r11 + 0] = r0
.L_01e2e296:
    r0 = b[r4 + 5] (u)
    r6 = b[r4 + 4] (u)
    r6 <= insert(r0, p:8, l:24)
    r0 = r6.l (u)
    r9 = r0 + 4
    r0 = r5.l (u)
    if (r0 >= r9) goto .L_01e2e2b6
    if (r0 < 526) goto .L_01e2e428
.L_01e2e2ae:
    r0 = r4
    call fn_01e41b26
    goto .L_01e2e454
.L_01e2e2b6:
    r0 = r5 + 4
    r2 = r0.l (u)
    r0 = 2
    r1 = r4
    call fn_01e2dafa
    goto .L_01e2e44c
.L_01e2e2c2:
    r0 += r7
    r0 = r0 + 704
    r1 = r4 + 4
    call rom_memcpy
    r0 = h[r11 + 0] (u)
    r0 += r5
    h[r11 + 0] = r0
    r1 = h[r11 + 2] (u)
    r2 = r0.l (u)
    r0 = r1 + 8
    if (r2 < r0) goto .L_01e2e44c
    r1 = r7 + 704
    r0 = 2
    call fn_01e2dafa
    r0 = 0
    h[r11 + 2] = r0
    h[r11 + 0] = r0
    goto .L_01e2e44c
.L_01e2e2f8:
    r1 = b[sp+23] (u)
    r0 = b[sp+21] (u)
    r0 += 2
    [sp+12] = r0
    [sp+8] = r1
    if (r1 == 0) goto .L_01e2e1f0
    r0 = [sp+12]
    r0 = r0.l (u)
    if (r0 < 5) goto .L_01e2e1f0
    r9 = 4
    r7 = 1
.L_01e2e314:
    r5 = r12
    r11 = r10
    r15 = r8
    r1 = r14 + r9
    r0 = b[r1 + 8] (u)
    r2 = 226
    b[sp+157] = r2
    r4 = r0
    if (r0 < 31) goto .L_01e2e32e
    r4 = 31
.L_01e2e32e:
    r2 = r4 + 10
    b[sp+158] = r2
    r2 = b[r1 + 2] (u)
    r3 = b[r1 + 6] (u)
    r6 = b[r1 + 0] (u)
    r10 = b[r1 + 1] (u)
    r8 = b[r1 + 7] (u)
    r12 = b[r1 + 5] (u)
    r13 = b[r1 + 4] (u)
    r1 = b[r1 + 3] (u)
    b[sp+166] = r8
    b[sp+164] = r12
    b[sp+163] = r13
    b[sp+162] = r1
    b[sp+160] = r10
    b[sp+159] = r6
    r3 <= insert(r8, p:8, l:8)
    r13 <= insert(r3, p:16, l:16)
    r3 = r13 >> 16
    b[sp+165] = r3
    r2 <= insert(r1, p:8, l:8)
    r1 = r9 + 9
    r3 = r4 + r1
    r3 = b[r14+r3] (u)
    r6 <= insert(r2, p:16, l:16)
    r2 = r6 >> 16
    b[sp+161] = r2
    b[sp+167] = r3
    b[sp+168] = r0
    r1 += r14
    r0 = [sp+4]
    r2 = r4
    call rom_memcpy
    r1 = r4 + 12
    r0 = sp + 157
    call fn_01e2ce6e
    r0 = r9 + r4
    r9 = r0 + 10
    r8 = r15
    r10 = r11
    r12 = r5
    r13 = g_ram_1fc0
    r15 = g_ram_21f8
    r0 = [sp+8]
    ifs (r7 >= r0) goto .L_01e2e1f0
    r7 += 1
    r0 = [sp+12]
    ifs (r9 < r0) goto .L_01e2e314
    goto .L_01e2e1f0
.L_01e2e3ce:
    r1 = 4
    r0 = r14
    call fn_01e2bfc4
    r4 = r0
    call fn_01e2c00e
    r2 = r0
    if (r2 == 0) goto .L_01e2e1ea
    r1 = 6
    r0 = r14
    call fn_01e2bfc4
    h[r2 + 6] = r0
    r1 = 8
    r0 = r14
    call fn_01e2bfc4
    h[r2 + 8] = r0
    r1 = 10
    r0 = r14
    call fn_01e2bfc4
    h[r2 + 10] = r0
    goto .L_01e2e1ea
.L_01e2e400:
    r4 = b[sp+27] (u)
    r0 = [sp]
    r1 = r4
    call fn_01e2cece
    r1 = b[sp+23] (u)
    r7 = r0
    if (r1 == 0) goto .L_01e2e470
.L_01e2e414:
    if (r7 == 0) goto .L_01e2e41a
    call fn_01e2ceac
.L_01e2e41a:
    r0 = b[sp+21] (u)
    r1 = r0 + 1
    r0 = r14
    call fn_01e2ce6e
    goto .L_01e2e1f0
.L_01e2e428:
    r5 = r7 + 704
    r7 = r0 + 4
    r0 = r5
    r1 = r4
    r2 = r7
    call rom_memcpy
    h[r11 + 0] = r7
    h[r11 + 2] = r6
    r2 = r9.l (u)
    r1 = 2
    r0 = r5
    call fn_01e2cfb2
.L_01e2e44c:
    r0 = r4
    call fn_01e41b26
.L_01e2e452:
    call fn_01e2df84
.L_01e2e454:
    r4 = [r10 + 0]
    if (r4 == 0) goto .L_01e2e466
.L_01e2e45a:
    r1 = [r4 + 4]
    if (r1 == 0) goto .L_01e2e462
    r0 = r4
    call r1
.L_01e2e462:
    r4 = [r4 + 0]
    if (r4 != 0) goto .L_01e2e45a
.L_01e2e466:
    if (r12 == 0) goto .L_01e2e04e
    call __weak_undef_call_02000000
    goto .L_01e2e04e
.L_01e2e470:
    if (r7 != 0) goto .L_01e2e480
    r0 = [sp]
    r1 = r4
    call fn_01e2cf58
    r7 = r0
    if (r7 == 0) goto .L_01e2e1f0
.L_01e2e480:
    r0 = b[sp+26] (u)
    b[r7 + 40] = r0
    r1 = 4
    r0 = r14
    call fn_01e2bfc4
    r4 = r0
    h[r7 + 4] = r4
    r1 = 26
    r0 = r14
    call fn_01e2bfc4
    h[r7 + 6] = r0
    r1 = 28
    r0 = r14
    call fn_01e2bfc4
    h[r7 + 8] = r0
    r1 = 30
.L_01e2e4aa:
    r0 = r14
    call fn_01e2bfc4
    h[r7 + 10] = r0
    r0 = r7 + 24
    r1 = r7 + 28
    call fn_01e41aca
    r0 = r7 + 34
    call fn_01e41a8a
    goto .L_01e2e1ea
#endif /* REPLACE_fn_01e2e008 */
#ifndef REPLACE_fn_01e2e4c4

/* sub_01e2e4c4 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2e4c4 */
.globl fn_01e2e4c4
.type fn_01e2e4c4, @function
fn_01e2e4c4:
    [--sp] = rets
    r0 = b[r2 + 0] (u)
    if (r0 == 15) goto .L_01e2e4da
    if (r0 != 19) goto .L_01e2e4de
    call fn_01e2d428
    {rets} = [sp++]
    goto fn_01e2ca0e
.L_01e2e4da:
    call fn_01e2d428
.L_01e2e4de:
    pc = [sp++]
#endif /* REPLACE_fn_01e2e4c4 */
#ifndef REPLACE_fn_01e2e4e0

/* sub_01e2e4e0 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2e4e0 */
.globl fn_01e2e4e0
.type fn_01e2e4e0, @function
fn_01e2e4e0:
    r1 = g_ram_2220
    r0 = h[r1 + 274] (u)
    r2 = r0 | 256
    r0 = 0
    h[r1 + 274] = r2
    rts
#endif /* REPLACE_fn_01e2e4e0 */
#ifndef REPLACE_fn_01e2e4f6

/* sub_01e2e4f6 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2e4f6 */
.globl fn_01e2e4f6
.type fn_01e2e4f6, @function
fn_01e2e4f6:
    r1 = g_ram_2220
    r0 = h[r1 + 274] (u)
    r2 = r0 & 4294967039
    r0 = 0
    h[r1 + 274] = r2
    rts
#endif /* REPLACE_fn_01e2e4f6 */
#ifndef REPLACE_fn_01e2e50c

/* tk5_fatfs_slot_arm_prep (jieli_sdk_ble, jieli_sdk) @ 0x01e2e50c */
.globl fn_01e2e50c
.type fn_01e2e50c, @function
fn_01e2e50c:
.globl tk5_fatfs_slot_arm_prep
.set tk5_fatfs_slot_arm_prep, fn_01e2e50c
    r0 = r0.l (u)
    goto fn_01e32590
#endif /* REPLACE_fn_01e2e50c */
#ifndef REPLACE_fn_01e2e512

/* sub_01e2e512 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2e512 */
.globl fn_01e2e512
.type fn_01e2e512, @function
fn_01e2e512:
    [--sp] = {rets, r5, r4}
    r5 = g_ram_2220
    r0 = b[r5 + 274] (u)
    r4 = 0
    if ((r0 & 64) != 0) goto .L_01e2e560
    r0 = r5 + 136
.L_01e2e528:
    r1 = [r0 + 12]
    if ((r1 & 536870912) == 0) goto .L_01e2e532
    r1 = h[r0 + 6] (u)
    if (r1 != 0) goto .L_01e2e55e
.L_01e2e532:
    r0 += 24
    r1 = r5 + 160
    if (r0 < r1) goto .L_01e2e528
    r0 = r5 + 124
    call fn_01e2c2fe
    r0 = [r5 + 184]
    call fn_01e2e50c
    r0 = h[r5 + 274] (u)
    r1 = 65215
    r0 &= r1
    r0 |= 64
    h[r5 + 274] = r0
    goto .L_01e2e560
.L_01e2e55e:
    r4 = 1
.L_01e2e560:
    r0 = r4
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e2e512 */
#ifndef REPLACE_fn_01e2e564

/* sub_01e2e564 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2e564 */
.globl fn_01e2e564
.type fn_01e2e564, @function
fn_01e2e564:
    r1 = g_ram_2334
    [r1 + 8] = 0
    r3 = r0
    r0 = 6
    b[r1 + 6] = r0
    r2 = 6
    r0 = r1
    r1 = r3
    goto rom_memcpy
#endif /* REPLACE_fn_01e2e564 */
#ifndef REPLACE_fn_01e2e57e

/* sub_01e2e57e (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2e57e */
.globl fn_01e2e57e
.type fn_01e2e57e, @function
fn_01e2e57e:
    [--sp] = {rets, r8-r4}
    r6 = g_ram_10d0
    r3 = b[r6 + 20] (u)
    r4 = b[r6 + 19] (u)
    r5 = b[r6 + 18] (u)
    r7 = b[r6 + 17] (u)
    r4 <= insert(r3, p:8, l:8)
    r7 <= insert(r5, p:8, l:8)
    r3 = b[r6 + 21] (u)
    r7 <= insert(r4, p:16, l:16)
    r5 = r7.l (s)
    r3 = r2
    r8 = r1
    r4 = r0
    ifs (r5 < 0) goto .L_01e2e60a
    if ((r7 & 16384) != 0) goto .L_01e2e5f4
    r0 = b[r6 + 18] (u)
    r1 = b[r6 + 19] (u)
    r2 = b[r6 + 21] (u)
    r5 = b[r6 + 17] (u)
    r7 = b[r6 + 20] (u)
    b[r6 + 20] = r7
    b[r6 + 17] = r5
    b[r6 + 21] = r2
    r1 <= insert(r7, p:8, l:8)
    r5 <= insert(r0, p:8, l:8)
    r5 <= insert(r1, p:16, l:16)
    r0 = r5 >> 16
    b[r6 + 19] = r0
    r0 = r5 | 32768
    r0 = r0 >> 8
    b[r6 + 18] = r0
    r0 = r6 + 26
    r2 = 6
    r1 = r3
    call rom_memcpy
    r4 <= insert(r8, p:16, l:16)
    r1 = 1129270784
    r0 = 0
    r2 = 25
    r3 = r4
    {rets, r8-r4} = [sp++]
    goto fn_01e2c7a8
.L_01e2e5f4:
    r1 = fn_01e2f51c
    r0 = 0
    r2 = 100
    call fn_01e32592
    r1 = g_ram_10f4
    h[r1 + 0] = r0
.L_01e2e60a:
    {pc, r8-r4} = [sp++]
#endif /* REPLACE_fn_01e2e57e */
#ifndef REPLACE_fn_01e2e60c

/* sub_01e2e60c (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2e60c */
.globl fn_01e2e60c
.type fn_01e2e60c, @function
fn_01e2e60c:
    [--sp] = {rets, r7-r4}
    r6 = r1
    r5 = r0
    call fn_01e2c5fe
    r4 = r0
    r7 = g_ram_2220
    if (r6 == 0) goto .L_01e2e63a
    if (r4 == 0) goto .L_01e2e63a
    r0 = b[r4 + 16] (u)
    if ((r0 & 64) != 0) goto .L_01e2e62e
    r0 = r7 + 161
    goto .L_01e2e632
.L_01e2e62e:
    r0 = r7 + 266
.L_01e2e632:
    r2 = 6
    r1 = r5
    call rom_memcpy
.L_01e2e63a:
    if (r4 == 0) goto .L_01e2e666
    r0 = b[r4 + 16] (u)
    r1 = [r4 + 12]
    b[r4 + 16] = r0
    r0 = r1 & 3758096383
    [r4 + 12] = r0
    r0 = h[r7 + 274] (u)
    r1 = r0 & 4294967288
    r0 += 7
    r0 = r0 & 7
    r0 |= r1
    h[r7 + 274] = r0
    r1 = 0
    r2 = 24
    r0 = r4
    call rom_memset
.L_01e2e666:
    r0 = r7 + 136
.L_01e2e66a:
    r1 = [r0 + 12]
    if ((r1 & 536870912) != 0) goto fn_01e2e67c
    r0 += 24
    r1 = r7 + 160
    if (r0 < r1) goto .L_01e2e66a
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e2e60c */
#ifndef REPLACE_fn_01e2e67c

/* sub_01e2e67c (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2e67c */
.globl fn_01e2e67c
.type fn_01e2e67c, @function
fn_01e2e67c:
    r1 = h[r0 + 4] (u)
    h[r7 + 204] = r1
    r0 = [r0 + 0]
    [r7 + 200] = r0
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e2e67c */
#ifndef REPLACE_fn_01e2e68a

/* sub_01e2e68a (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2e68a */
.globl fn_01e2e68a
.type fn_01e2e68a, @function
fn_01e2e68a:
    r0 = g_ram_10d0
    r1 = b[r0 + 20] (u)
    r2 = b[r0 + 19] (u)
    r3 = b[r0 + 18] (u)
    r0 = b[r0 + 17] (u)
    r2 <= insert(r1, p:8, l:8)
    r0 <= insert(r3, p:8, l:8)
    r0 <= insert(r2, p:16, l:16)
    r0 = uextra(r0, p:18, l:1)
    rts
#endif /* REPLACE_fn_01e2e68a */
#ifndef REPLACE_fn_01e2e6aa

/* sub_01e2e6aa (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2e6aa */
.globl fn_01e2e6aa
.type fn_01e2e6aa, @function
fn_01e2e6aa:
    [--sp] = {rets, r9-r4}
    sp += -8
    r4 = r3
    if (r1 != 4) goto .L_01e2e948
    r0 = b[r4 + 0] (u)
    ifs (r0 <= 108) goto .L_01e2e6e8
    r1 = r0 + -245
    if (r1 > 9) goto .L_01e2e7a8
    r0 = r1 << 1
    tbh [r0]
.Ljtbl_01e2e6c6:
    .short (.L_01e2e6da - .Ljtbl_01e2e6c6) / 2
    .short (.L_01e2e7e2 - .Ljtbl_01e2e6c6) / 2
    .short (.L_01e2e7e8 - .Ljtbl_01e2e6c6) / 2
    .short (.L_01e2e948 - .Ljtbl_01e2e6c6) / 2
    .short (.L_01e2e7ee - .Ljtbl_01e2e6c6) / 2
    .short (.L_01e2e948 - .Ljtbl_01e2e6c6) / 2
    .short (.L_01e2e948 - .Ljtbl_01e2e6c6) / 2
    .short (.L_01e2e948 - .Ljtbl_01e2e6c6) / 2
    .short (.L_01e2e948 - .Ljtbl_01e2e6c6) / 2
    .short (.L_01e2e7fa - .Ljtbl_01e2e6c6) / 2
.L_01e2e6da:
    r3 = b[r4 + 2] (u)
    r0 = r4 + 3
    r1 = 1212369152
    r2 = 245
    goto .L_01e2e944
.L_01e2e6e8:
    r6 = g_ram_10d0
    if (r0 == 3) goto .L_01e2e72e
    if (r0 == 5) goto .L_01e2e764
    if (r0 != 44) goto .L_01e2e948
    r0 = b[r4 + 10] (u)
    r1 = b[r4 + 9] (u)
    r1 <= insert(r0, p:8, l:24)
    h[sp+4] = r1
    r0 = b[r4 + 8] (u)
    r1 = b[r4 + 7] (u)
    r2 = b[r4 + 6] (u)
    r3 = b[r4 + 5] (u)
    r1 <= insert(r0, p:8, l:8)
    r3 <= insert(r2, p:8, l:8)
    r3 <= insert(r1, p:16, l:16)
    [sp] = r3
    r1 = b[r4 + 17] (u)
    r2 = b[r4 + 16] (u)
    r0 = b[r4 + 18] (u)
    r2 <= insert(r1, p:8, l:24)
    r1 = r2.l (u)
    r2 = sp + 0
    call fn_01e2e57e
    goto .L_01e2e948
.L_01e2e72e:
    r0 = b[r4 + 10] (u)
    r1 = b[r4 + 9] (u)
    r1 <= insert(r0, p:8, l:24)
    h[sp+4] = r1
    r0 = b[r4 + 8] (u)
    r1 = b[r4 + 7] (u)
    r2 = b[r4 + 6] (u)
    r3 = b[r4 + 5] (u)
    r1 <= insert(r0, p:8, l:8)
    r3 <= insert(r2, p:8, l:8)
    r3 <= insert(r1, p:16, l:16)
    [sp] = r3
    r1 = b[r4 + 2] (u)
    r0 = b[r4 + 11] (u)
    if (r1 == 0) goto .L_01e2e810
    if (r0 != 1) goto .L_01e2e948
    r5 = sp + 0
    r1 = 0
    r0 = r5
    call fn_01e2e60c
    goto .L_01e2e938
.L_01e2e764:
    r0 = b[r4 + 12] (u)
    r1 = b[r4 + 11] (u)
    r1 <= insert(r0, p:8, l:24)
    h[sp+4] = r1
    r0 = b[r4 + 10] (u)
    r1 = b[r4 + 9] (u)
    r2 = b[r4 + 8] (u)
    r3 = b[r4 + 7] (u)
    r1 <= insert(r0, p:8, l:8)
    r5 = [sp+36]
    r3 <= insert(r2, p:8, l:8)
    r3 <= insert(r1, p:16, l:16)
    [sp] = r3
    r0 = sp + 0
    call fn_01e2e564
    if (r5 < 7) goto .L_01e2e948
    r0 = b[r4 + 6] (u)
    if (r0 == 0) goto .L_01e2e828
    if (r0 == 2) goto .L_01e2e828
    if (r0 != 1) goto .L_01e2e948
    r5 = sp + 0
    r1 = 1
    r0 = r5
    call fn_01e2e60c
    r3 = b[r4 + 5] (u)
    goto .L_01e2e93a
.L_01e2e7a8:
    if (r0 != 109) goto .L_01e2e948
    r0 = b[r4 + 9] (u)
    r1 = b[r4 + 8] (u)
    r1 <= insert(r0, p:8, l:24)
    h[sp+4] = r1
    r0 = b[r4 + 7] (u)
    r1 = b[r4 + 6] (u)
    r2 = b[r4 + 5] (u)
    r3 = b[r4 + 4] (u)
    r1 <= insert(r0, p:8, l:8)
    r3 <= insert(r2, p:8, l:8)
    r3 <= insert(r1, p:16, l:16)
    [sp] = r3
    r0 = b[r4 + 3] (u)
    if (r0 != 1) goto .L_01e2e948
    r3 = b[r4 + 2] (u)
    r0 = sp + 0
    r1 = 1212369152
    r2 = 109
    goto .L_01e2e944
.L_01e2e7e2:
    r0 = 0
    r1 = 51
    goto .L_01e2e7f2
.L_01e2e7e8:
    r0 = 0
    r1 = 8
    goto .L_01e2e7f2
.L_01e2e7ee:
    r0 = r4 + 2
    r1 = 5
.L_01e2e7f2:
    r2 = 0
    call fn_01e2c7da
    goto .L_01e2e948
.L_01e2e7fa:
    r0 = b[r4 + 2] (u)
    if (r0 == 0) goto .L_01e2e888
    call fn_01e2c8fc
    r3 = b[r4 + 2] (u)
    r2 = b[r4 + 0] (u)
    r0 = sp + 0
    r1 = 1212369152
    goto .L_01e2e944
.L_01e2e810:
    if (r0 != 1) goto .L_01e2e89a
    r0 = b[r4 + 4] (u)
    r7 = b[r4 + 3] (u)
    r7 <= insert(r0, p:8, l:24)
    r0 = sp + 0
    call fn_01e2c5fe
    if (r0 == 0) goto .L_01e2e8aa
    h[r0 + 6] = r7
    goto .L_01e2e932
.L_01e2e828:
    r0 = b[r6 + 21] (u)
    r0 = b[r6 + 20] (u)
    r1 = b[r6 + 19] (u)
    r2 = b[r6 + 18] (u)
    r3 = b[r6 + 17] (u)
    r1 <= insert(r0, p:8, l:8)
    r3 <= insert(r2, p:8, l:8)
    r3 <= insert(r1, p:16, l:16)
    r0 = r3.l (s)
    ifs (r0 > -1) goto .L_01e2e948
    r1 = 1129270784
    r0 = 0
    r2 = 25
    r3 = 255
    r4 = 0
    call fn_01e2c7a8
    r0 = b[r6 + 18] (u)
    r1 = b[r6 + 17] (u)
    r2 = b[r6 + 20] (u)
    r3 = b[r6 + 19] (u)
    r5 = b[r6 + 21] (u)
    b[r6 + 21] = r5
    r3 <= insert(r2, p:8, l:8)
    r1 <= insert(r0, p:8, l:8)
    r1 <= insert(r3, p:16, l:16)
    r0 = r1 & 4294934527
    b[r6 + 17] = r0
    r1 = r0 >> 24
    b[r6 + 20] = r1
    r1 = r0 >> 16
    b[r6 + 19] = r1
    r0 = r0 >> 8
    b[r6 + 18] = r0
    h[r6 + 30] = r4
    h[r6 + 28] = r4
    h[r6 + 26] = r4
    goto .L_01e2e948
.L_01e2e888:
    call fn_01e2e68a
    if (r0 == 0) goto .L_01e2e948
    r0 = sp + 0
    r1 = 1212369152
    r2 = 254
    r3 = 0
    goto .L_01e2e944
.L_01e2e89a:
    r0 |= 2
    if (r0 != 2) goto .L_01e2e948
    r2 = sp + 0
    r0 = 2
    r1 = 30
    call fn_01e2e57e
    goto .L_01e2e948
.L_01e2e8aa:
    r0 = g_ram_2220
    r5 = r0 + 136
.L_01e2e8b4:
    r1 = [r5 + 12]
    if ((r1 & 536870912) == 0) goto .L_01e2e8c6
    r5 += 24
    r1 = r0 + 160
    if (r5 < r1) goto .L_01e2e8b4
    goto .L_01e2e932
.L_01e2e8c6:
    r2 = b[r5 + 16] (u)
    b[r5 + 16] = r2
    r1 |= 536870912
    [r5 + 12] = r1
    r1 = h[r0 + 274] (u)
    r2 = r1 & 4294967288
    r1 += 1
    r1 = r1 & 7
    r1 |= r2
    h[r0 + 274] = r1
    r8 = [r5 + 12]
    r9 = b[r5 + 16] (u)
    r1 = sp + 0
    r2 = 6
    r0 = r5
    call rom_memcpy
    r0 = 0
    b[r5 + 10] = r0
    h[r5 + 6] = r7
    r0 = r9 & 135
    b[r5 + 16] = r0
    r0 = 4293922800
    r0 = r0 & r8
    r0 = r0 | 5
    [r5 + 12] = r0
    r0 = b[r6 + 19] (u)
    r1 = b[r6 + 20] (u)
    r2 = b[r6 + 18] (u)
    r3 = b[r6 + 17] (u)
    r5 = b[r6 + 21] (u)
    b[r6 + 20] = r1
    b[r6 + 18] = r2
    b[r6 + 17] = r3
    b[r6 + 21] = r5
    r0 <= insert(r1, p:8, l:8)
    r3 <= insert(r0, p:16, l:16)
    r0 = r3 | 4194304
    r0 = r0 >> 16
    b[r6 + 19] = r0
.L_01e2e932:
    r5 = sp + 0
    r0 = r5
    call fn_01e2e564
.L_01e2e938:
    r3 = b[r4 + 2] (u)
.L_01e2e93a:
    r2 = b[r4 + 0] (u)
    r1 = 1212369152
    r0 = r5
.L_01e2e944:
    call fn_01e2c7a8
.L_01e2e948:
    sp += 8
    {pc, r9-r4} = [sp++]
#endif /* REPLACE_fn_01e2e6aa */
#ifndef REPLACE_fn_01e2e94c

/* sub_01e2e94c (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2e94c */
.globl fn_01e2e94c
.type fn_01e2e94c, @function
fn_01e2e94c:
    [--sp] = {rets, r7-r4}
    r5 = g_ram_2350
    r2 = [r5 + 0]
    r4 = r1
    if (r2 == 0) goto .L_01e2e998
    r2 += 96
    r1 = 0
    r6 = 0
    r3 = 0
.L_01e2e962:
    r7 = h[r2+r6] (u)
    r7 = r7 >> 6
    if (r7 == r0) goto .L_01e2e978
    r1 += 1
    r3 += 1
    r6 += 4
    ifs (r3 < 8) goto .L_01e2e962
    {pc, r7-r4} = [sp++]
.L_01e2e978:
    r0 = r1.b0 (u)
    if (r0 > 8) goto .L_01e2e998
    call fn_02005860
    r0 = [r5 + 0]
    r1 = h[r0 + 176] (u)
    r0 += r6
    if (r1 > r4) goto .L_01e2e990
    r4 = r1
.L_01e2e990:
    h[r0 + 98] = r4
    call fn_02005864
.L_01e2e998:
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e2e94c */
#ifndef REPLACE_fn_01e2e99a

/* tk5_fatfs_be_store16_e99a (jieli_sdk_ble, jieli_sdk) @ 0x01e2e99a */
.globl fn_01e2e99a
.type fn_01e2e99a, @function
fn_01e2e99a:
.globl tk5_fatfs_be_store16_e99a
.set tk5_fatfs_be_store16_e99a, fn_01e2e99a
    r3 = r2 >> 8
    b[r0+r1] = r3
    r1 += 1
    r1 = r1.l (u)
    b[r0+r1] = r2
    rts
#endif /* REPLACE_fn_01e2e99a */
#ifndef REPLACE_fn_01e2e9aa

/* tk5_fatfs_obj_pack_e9aa (jieli_sdk_ble, jieli_sdk) @ 0x01e2e9aa */
.globl fn_01e2e9aa
.type fn_01e2e9aa, @function
fn_01e2e9aa:
    r2 = 15
.L_01e2e9ac:
    r3 = b[r0 ++= 1] (u)
    b[r1+r2] = r3
    r2 += -1
    if (r2 != -1) goto .L_01e2e9ac
    rts
#endif /* REPLACE_fn_01e2e9aa */
#ifndef REPLACE_fn_01e2e9bc

/* tk5_fatfs_obj_pack_e9aa (jieli_sdk_ble, jieli_sdk) @ 0x01e2e9bc */
.globl fn_01e2e9bc
.type fn_01e2e9bc, @function
fn_01e2e9bc:
    r2 = 5
.L_01e2e9be:
    r3 = b[r0 ++= 1] (u)
    b[r1+r2] = r3
    r2 += -1
    if (r2 != -1) goto .L_01e2e9be
    rts
#endif /* REPLACE_fn_01e2e9bc */
#ifndef REPLACE_fn_01e2e9ce

/* sub_01e2e9ce (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2e9ce */
.globl fn_01e2e9ce
.type fn_01e2e9ce, @function
fn_01e2e9ce:
    r1 = r0
    r0 = 1
    if (r1 == 0) goto .L_01e2e9d6
    r0 = 0
.L_01e2e9d6:
    rts
#endif /* REPLACE_fn_01e2e9ce */
#ifndef REPLACE_fn_01e2e9d8

/* sub_01e2e9d8 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2e9d8 */
.globl fn_01e2e9d8
.type fn_01e2e9d8, @function
fn_01e2e9d8:
    goto fn_01e2d0e8
#endif /* REPLACE_fn_01e2e9d8 */
#ifndef REPLACE_fn_01e2e9dc

/* tk5_fatfs_rom_copy (jieli_sdk_ble, jieli_sdk) @ 0x01e2e9dc */
.globl fn_01e2e9dc
.type fn_01e2e9dc, @function
fn_01e2e9dc:
    [--sp] = {rets, r8-r4}
    r5 = g_ram_1fc0
    r3 = b[r5 + 533] (u)
    r4 = r2
    r8 = r1
    r6 = r0
    r7 = 87
    if (r3 == 0) goto .L_01e2ea26
    call fn_01e2d0d6
    ifs (r0 < 1) goto .L_01e2ea26
    r0 = r5 + 8
    r1 = 0
    r2 = r6
    call fn_01e2c5c6
    r1 = r4 + 4
    r2 = r1.l (u)
    r1 = 2
    call fn_01e2c5c6
    r1 = 4
    r2 = r4
    call fn_01e2c5c6
    r1 = 6
    r2 = r8
    call fn_01e2c5c6
    r0 = r4 + 8
    call fn_01e2d1c8
    r7 = r0
.L_01e2ea26:
    r0 = r7
    {pc, r8-r4} = [sp++]
#endif /* REPLACE_fn_01e2e9dc */
#ifndef REPLACE_fn_01e2ea2a

/* tk5_fatfs_xfer_mid_d10a (jieli_sdk_ble, jieli_sdk) @ 0x01e2ea2a */
.globl fn_01e2ea2a
.type fn_01e2ea2a, @function
fn_01e2ea2a:
    [--sp] = {rets, r6-r4}
    r4 = r2
    r6 = r1
    r5 = r0
    call fn_01e2d0e8
    if (r0 == 0) goto .L_01e2ea52
    call fn_01e2d10a
    r0 = g_ram_1fd0
    r1 = r6
    r2 = r4
    call rom_memcpy
    r1 = 6
    r0 = r5
    r2 = r4
    call fn_01e2e9dc
.L_01e2ea52:
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e2ea2a */
#ifndef REPLACE_fn_01e2ea54

/* sub_01e2ea54 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2ea54 */
.globl fn_01e2ea54
.type fn_01e2ea54, @function
fn_01e2ea54:
    r2 = 5
.L_01e2ea56:
    r3 = b[r0 ++= 1] (u)
    b[r1+r2] = r3
    r2 += -1
    if (r2 != -1) goto .L_01e2ea56
    rts
#endif /* REPLACE_fn_01e2ea54 */
#ifndef REPLACE_fn_01e2ea66

/* sub_01e2ea66 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2ea66 */
.globl fn_01e2ea66
.type fn_01e2ea66, @function
fn_01e2ea66:
    [--sp] = {rets, r5, r4}
    sp += -8
    r4 = r2
    r5 = r1
    call fn_01e2c00e
    if (r0 == 0) goto .L_01e2eaa0
    r1 = [r0 + 24]
    b[r5 + 0] = r1
    r1 = b[r0 + 33] (u)
    r2 = b[r0 + 32] (u)
    r2 <= insert(r1, p:8, l:24)
    h[sp+4] = r2
    r1 = b[r0 + 31] (u)
    r2 = b[r0 + 30] (u)
    r3 = b[r0 + 29] (u)
    r0 = b[r0 + 28] (u)
    r2 <= insert(r1, p:8, l:8)
    r0 <= insert(r3, p:8, l:8)
    r0 <= insert(r2, p:16, l:16)
    [sp] = r0
    goto .L_01e2eaaa
.L_01e2eaa0:
    r0 = 0
    b[r5 + 0] = r0
    r0 = sp + 0
    call fn_01e41a8a
.L_01e2eaaa:
    r0 = sp + 0
    r1 = r4
    call fn_01e2ea54
    sp += 8
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e2ea66 */
#ifndef REPLACE_fn_01e2eab4

/* sub_01e2eab4 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2eab4 */
.globl fn_01e2eab4
.type fn_01e2eab4, @function
fn_01e2eab4:
    [--sp] = {rets, r4}
    r4 = r0
    r2 = [r4 + 8]
    r0 = r1 & 15
    r1 = r2 & 4293984255
    r1 <= insert(r0, p:16, l:4)
    [r4 + 8] = r1
    r2 = r2.l (u)
    if (r0 == 3) goto .L_01e2eada
    if (r0 == 2) goto .L_01e2eae4
    if (r0 != 1) goto .L_01e2eae2
    r2 = 10
    goto .L_01e2eae4
.L_01e2eada:
    r0 = 1000
    r2 = r2 * r0
    goto .L_01e2eae4
.L_01e2eae2:
    r2 = 0
.L_01e2eae4:
    r1 = [r4 + 12]
    r0 = r4
    call fn_01e3253c
    [r4 + 4] = r0
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e2eab4 */
#ifndef REPLACE_fn_01e2eaf0

/* sub_01e2eaf0 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2eaf0 */
.globl fn_01e2eaf0
.type fn_01e2eaf0, @function
fn_01e2eaf0:
    r1 += r0
    r2 = b[r1 + 2] (u)
    r0 = b[r1 + 3] (u)
    r3 = b[r1 + 1] (u)
    r1 = b[r1 + 0] (u)
    r0 <= insert(r2, p:8, l:8)
    r0 <= insert(r3, p:16, l:8)
    r0 <= insert(r1, p:24, l:8)
    rts
#endif /* REPLACE_fn_01e2eaf0 */
#ifndef REPLACE_fn_01e2eb08

/* sub_01e2eb08 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2eb08 */
.globl fn_01e2eb08
.type fn_01e2eb08, @function
fn_01e2eb08:
    r2 = 6
.L_01e2eb0a:
    r3 = b[r0 ++= 1] (u)
    b[r1+r2] = r3
    r2 += -1
    if (r2 != -1) goto .L_01e2eb0a
    rts
#endif /* REPLACE_fn_01e2eb08 */
#ifndef REPLACE_fn_01e2eb1a

/* sub_01e2eb1a (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2eb1a */
.globl fn_01e2eb1a
.type fn_01e2eb1a, @function
fn_01e2eb1a:
    [--sp] = {rets, r5, r4}
    sp += -28
    r3 = b[r0 + 0] (u)
    r5 = r3 & 192
    r3 = r2
    r4 = r1
    if (r5 != 64) goto .L_01e2eb58
    r1 = sp + 3
    call fn_01e2ea54
    r0 = 15
.L_01e2eb32:
    r1 = b[r4 ++= 1] (u)
    r2 = sp + 9
    b[r2+r0] = r1
    r0 += -1
    if (r0 != -1) goto .L_01e2eb32
    r4 = sp + 3
    r1 = r4 + 3
    r0 = sp + 9
    r5 = sp + 25
    r2 = r5
    call fn_01e3fbec
    r2 = 3
    r0 = r5
    r1 = r4
    goto .L_01e2eb5c
.L_01e2eb58:
    r2 = 6
    r1 = r3
.L_01e2eb5c:
    call rom_memcmp
    r1 = 1
    if (r0 == 0) goto .L_01e2eb66
    r1 = 0
.L_01e2eb66:
    r0 = r1
    sp += 28
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e2eb1a */
#ifndef REPLACE_fn_01e2eb6c

/* sub_01e2eb6c (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2eb6c */
.globl fn_01e2eb6c
.type fn_01e2eb6c, @function
fn_01e2eb6c:
    [--sp] = {rets, r14-r4}
    sp += -60
    r5 = g_ram_10f6
    r4 = b[r5 + 2] (u)
    r11 = r3
    r12 = r2
    r6 = r1
    r14 = r0
    r13 = 0
    if (r4 == 0) goto .L_01e2ec20
    r1 = b[r5 + 1] (u)
    r0 = sp + 0
    if ((r1 & 15) == 0) goto .L_01e2ec20
    r8 = [sp+108]
    r9 = r0 + 16
    r0 = sp + 0
    r10 = r0 + 32
    r4 = r0 + 53
    r7 = 0
.L_01e2eba0:
    r1 = r7.b0 (u)
    r0 = sp + 0
    call fn_01e2caf6
    if (r0 == 0) goto .L_01e2ebbe
    r0 = b[sp+52] (u)
    if (r0 != r6) goto .L_01e2ebbe
    r2 = 6
    r0 = r14
    r1 = r4
    call rom_memcmp
    if (r0 == 0) goto .L_01e2ebce
.L_01e2ebbe:
    r0 = b[r5 + 1] (u)
    r0 = r0 & 15
    r7 += 1
    r1 = r7.b0 (u)
    if (r1 < r0) goto .L_01e2eba0
    goto .L_01e2ec20
.L_01e2ebce:
    if (r11 == 0) goto .L_01e2ec06
    r1 = sp + 0
    r0 = r12
    r2 = r10
    call fn_01e2eb1a
    if (r0 != 1) goto .L_01e2ebea
    r2 = 16
    r0 = r9
    r1 = r8
    call rom_memcmp
    if (r0 == 0) goto .L_01e2ec1e
.L_01e2ebea:
    r0 = b[sp+39] (u)
    if ((r0 & 4) != 0) goto .L_01e2ebbe
    r2 = 16
    r0 = r9
    r1 = r8
    call rom_memcmp
    r1 = 1
    if (r0 == 0) goto .L_01e2ec02
    r1 = r13
.L_01e2ec02:
    r13 = r1
    goto .L_01e2ebbe
.L_01e2ec06:
    r2 = 6
    r0 = r10
    r1 = r12
    call rom_memcmp
    if (r0 != 0) goto .L_01e2ebbe
    r2 = 16
    r0 = r9
    r1 = r8
    call rom_memcmp
    if (r0 != 0) goto .L_01e2ebbe
.L_01e2ec1e:
    r13 = 1
.L_01e2ec20:
    r0 = r13.b0 (u)
    sp += 60
    {pc, r14-r4} = [sp++]
#endif /* REPLACE_fn_01e2eb6c */
#ifndef REPLACE_fn_01e2ec28

/* sub_01e2ec28 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2ec28 */
.globl fn_01e2ec28
.type fn_01e2ec28, @function
fn_01e2ec28:
    r2 = 7
.L_01e2ec2a:
    r3 = b[r0 ++= 1] (u)
    b[r1+r2] = r3
    r2 += -1
    if (r2 != -1) goto .L_01e2ec2a
    rts
#endif /* REPLACE_fn_01e2ec28 */
#ifndef REPLACE_fn_01e2ec3a

/* sub_01e2ec3a (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2ec3a */
.globl fn_01e2ec3a
.type fn_01e2ec3a, @function
fn_01e2ec3a:
    [--sp] = rets
    call fn_01e2c00e
    r1 = 0
    if (r0 == 0) goto .L_01e2ec60
    r2 = [r0 + 24]
    if (r2 == 0) goto .L_01e2ec60
    r1 = b[r0 + 33] (u)
    r0 = 1
    if (r1 > 191) goto .L_01e2ec54
    r0 = 2
.L_01e2ec54:
    r2 = r1 & 192
    r1 = 3
    if (r2 == 64) goto .L_01e2ec60
    r1 = r0
.L_01e2ec60:
    r0 = r1.b0 (u)
    pc = [sp++]
#endif /* REPLACE_fn_01e2ec3a */
#ifndef REPLACE_fn_01e2ec64

/* tk5_fatfs_half_scratch (jieli_sdk_ble, jieli_sdk) @ 0x01e2ec64 */
.globl fn_01e2ec64
.type fn_01e2ec64, @function
fn_01e2ec64:
.globl tk5_fatfs_half_scratch
.set tk5_fatfs_half_scratch, fn_01e2ec64
    [--sp] = {rets, r5, r4}
    sp += -8
    r4 = r2
    r5 = r1
    call fn_01e2c00e
    r1 = 0
    b[r5 + 0] = r1
    if (r0 == 0) goto .L_01e2ec86
    r5 = sp + 2
    r0 = r5
    call fn_01e41a8a
    r0 = r5
    r1 = r4
    call fn_01e2ea54
    goto .L_01e2ec8e
.L_01e2ec86:
    r2 = 6
    r0 = r4
    call rom_memset
.L_01e2ec8e:
    sp += 8
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e2ec64 */
#ifndef REPLACE_fn_01e2ec92

/* sub_01e2ec92 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2ec92 */
.globl fn_01e2ec92
.type fn_01e2ec92, @function
fn_01e2ec92:
    [--sp] = {rets, r6-r4}
    sp += -60
    r5 = r0
    if (r5 > 9) goto .L_01e2ed00
    r4 = sp + 1
    r1 = 255
    r2 = 59
    r6 = 255
    r0 = r4
    call rom_memset
    r0 = r5 + 118
    r2 = 59
    r1 = r4
    call fn_01e35320
    r4 = g_ram_10f6
    r5 += r4
    call fn_02005860
    r0 = b[r5 + 4] (u)
    b[r5 + 4] = r6
    r1 = b[r4 + 1] (u)
    if ((r1 & 15) == 0) goto .L_01e2ecea
    r1 = r1 & 15
    r2 = r4 + 4
.L_01e2ecd4:
    r3 = b[r2 + 0] (u)
    if (r3 == 255) goto .L_01e2ece4
    if (r3 <= r0) goto .L_01e2ece4
    r3 += -1
    b[r2 + 0] = r3
.L_01e2ece4:
    r2 += 1
    if (--r1 != 0) goto .L_01e2ecd4
.L_01e2ecea:
    r0 = b[r4 + 2] (u)
    if (r0 == 0) goto .L_01e2ecf2
    r0 += -1
    b[r4 + 2] = r0
.L_01e2ecf2:
    call fn_02005864
    r0 = 117
    r2 = 14
    r1 = r4
    call fn_01e35320
.L_01e2ed00:
    sp += 60
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e2ec92 */
#ifndef REPLACE_fn_01e2ed04

/* sub_01e2ed04 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2ed04 */
.globl fn_01e2ed04
.type fn_01e2ed04, @function
fn_01e2ed04:
    [--sp] = {rets, r15-r4}
    sp += -128
    r7 = [sp+184]
    r14 = b[r7 + 1] (u)
    [sp+4] = r3
    r12 = r2
    r11 = r1
    r5 = r0
    if (r5 == 0) goto .L_01e2ed28
    r0 = b[r7 + 0] (u)
    r1 = r14 & 12
    r0 = r0 & 3
    r14 = r1 | r0
.L_01e2ed28:
    r4 = sp + 8
    r1 = 255
    r2 = 52
    r0 = r4
    call rom_memset
    r6 = b[r7 + 16] (u)
    b[sp+60] = r6
    r4 += 53
    r1 = r7 + 17
    r2 = 6
    r0 = r4
    call rom_memcpy
    r13 = g_ram_10f6
    r1 = b[r13 + 2] (u)
    r0 = 254
    if (r1 == 0) goto .L_01e2ede6
    r1 = b[r13 + 1] (u)
    if ((r1 & 15) == 0) goto .L_01e2ede6
    [sp] = r5
    r0 = sp + 68
    r10 = r0 + 32
    r15 = r0 + 53
    r8 = 0
    r9 = 0
    goto .L_01e2edac
.L_01e2ed70:
    if (r12 == 0) goto .L_01e2ed80
    if ((r14 & 4) != 0) goto .L_01e2ed8e
    r0 = b[sp+107] (u)
    if ((r0 & 4) != 0) goto .L_01e2ed8e
.L_01e2ed80:
    r2 = 6
    r0 = r10
    r1 = r11
    call rom_memcmp
    if (r0 != 0) goto .L_01e2edce
    goto .L_01e2eda6
.L_01e2ed8e:
    r1 = sp + 68
    r2 = 16
    r0 = [sp+4]
    call rom_memcmp
    if (r0 != 0) goto .L_01e2edce
    r0 = r11
    r1 = [sp+4]
    r2 = r10
    call fn_01e2eb1a
    if (r0 != 1) goto .L_01e2edce
.L_01e2eda6:
    r0 = r5
    call fn_01e2ec92
    goto .L_01e2edce
.L_01e2edac:
    r5 = r8.b0 (u)
    r0 = sp + 68
    r1 = r5
    call fn_01e2caf6
    if (r0 == 0) goto .L_01e2edce
    r0 = b[sp+120] (u)
    if (r0 != r6) goto .L_01e2edce
    r2 = 6
    r0 = r4
    r1 = r15
    call rom_memcmp
    if (r0 == 0) goto .L_01e2ed70
.L_01e2edce:
    r0 = b[r13 + 1] (u)
    r9 += 1
    r0 = r0 & 15
    r8 += 1
    if (r9 < r0) goto .L_01e2edac
    r0 = b[sp+46] (u)
    r0 &= 4294967294
    r5 = [sp]
.L_01e2ede6:
    r4 = r12 & 1
    r0 |= r4
    b[sp+46] = r0
    if ((r14 & 8) != 0) goto .L_01e2ee12
    if (r12 == 0) goto .L_01e2ee20
    r0 = b[r11 + 0] (u)
    r0 = r0 & 192
    if (r0 != 64) goto .L_01e2ee20
    r0 = sp + 8
    r0 += 32
    r1 = 255
    r2 = 6
    call rom_memset
    goto .L_01e2ee2e
.L_01e2ee12:
    r0 = sp + 8
    r0 += 32
    r2 = 6
    r1 = r11
    call rom_memcpy
    goto .L_01e2ee2e
.L_01e2ee20:
    r0 = sp + 8
    r0 += 32
    r2 = 6
    r1 = r11
    call rom_memcpy
    r14 |= 8
.L_01e2ee2e:
    if ((r14 & 4) != 0) goto .L_01e2ee3e
    r0 = -1
    [sp+20] = r0
    [sp+16] = r0
    [sp+12] = r0
    [sp+8] = r0
    goto .L_01e2ee48
.L_01e2ee3e:
    r0 = sp + 8
    r2 = 16
    r1 = [sp+4]
    call rom_memcpy
.L_01e2ee48:
    r0 = sp + 8
    r0 += 16
    if ((r14 & 1) != 0) goto .L_01e2ee5a
    r1 = 255
    r2 = 16
    call rom_memset
    goto .L_01e2ee64
.L_01e2ee5a:
    r1 = [sp+180]
    r2 = 16
    call rom_memcpy
.L_01e2ee64:
    b[sp+47] = r14
    r0 = b[r7 + 2] (u)
    r1 = r5 << 1
    r1 = r1 & 2
    r1 |= r4
    r0 = r0 << 2
    r0 = r0 & 12
    r0 |= r1
    r0 = r0 | 160
    b[sp+46] = r0
    r0 = b[r7 + 3] (u)
    b[sp+58] = r0
    r0 = b[r7 + 4] (u)
    r1 = b[r7 + 5] (u)
    r0 = r0 & 15
    r0 <= insert(r1, p:4, l:28)
    b[sp+59] = r0
    r0 = b[r7 + 7] (u)
    r1 = b[r7 + 6] (u)
    r1 <= insert(r0, p:8, l:24)
    h[sp+56] = r1
    r0 = b[r7 + 15] (u)
    r1 = b[r7 + 14] (u)
    r2 = b[r7 + 13] (u)
    r3 = b[r7 + 12] (u)
    r1 <= insert(r0, p:8, l:8)
    r3 <= insert(r2, p:8, l:8)
    r0 = b[r7 + 9] (u)
    r2 = b[r7 + 11] (u)
    r4 = b[r7 + 10] (u)
    r5 = b[r7 + 8] (u)
    r3 <= insert(r1, p:16, l:16)
    [sp+52] = r3
    r4 <= insert(r2, p:8, l:8)
    r5 <= insert(r0, p:8, l:8)
    r2 = b[r13 + 1] (u)
    r3 = b[r13 + 2] (u)
    r5 <= insert(r4, p:16, l:16)
    [sp+48] = r5
    r1 = r2 & 15
    r0 = 255
    if (r3 < r1) goto .L_01e2eeec
    r0 = 0
    if ((r2 & 48) == 0) goto .L_01e2ef40
    if (r1 == 0) goto .L_01e2ef40
.L_01e2eeec:
    r4 = 0
    r5 = 118
    r2 = 0
.L_01e2eef2:
    r6 = r2 + r13
    r3 = b[r6 + 4] (u)
    if (r3 == r0) goto .L_01e2ef08
    r4 += 1
    r2 += 1
    r5 += 1
    ifs (r2 < r1) goto .L_01e2eef2
    goto .L_01e2ef3e
.L_01e2ef08:
    if (r0 == 255) goto .L_01e2ef12
    r0 = r4.b0 (u)
    call fn_01e2ec92
.L_01e2ef12:
    r0 = r5.l (u)
    r1 = sp + 8
    r2 = 59
    call fn_01e35320
    ifs (r0 < 1) goto .L_01e2ef3e
    b[r13 + 3] = r4
    r0 = b[r13 + 2] (u)
    b[r6 + 4] = r0
    r0 += 1
    b[r13 + 2] = r0
    r0 = 117
    r2 = 14
    r1 = r13
    call fn_01e35320
    r0 = 1
    goto .L_01e2ef40
.L_01e2ef3e:
    r0 = 0
.L_01e2ef40:
    sp += 128
    {pc, r15-r4} = [sp++]
#endif /* REPLACE_fn_01e2ed04 */
#ifndef REPLACE_fn_01e2ef44

/* sub_01e2ef44 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2ef44 */
.globl fn_01e2ef44
.type fn_01e2ef44, @function
fn_01e2ef44:
    [--sp] = {rets, r11-r4}
    r11 = g_ram_10f6
    r6 = b[r11 + 2] (u)
    r4 = r3
    r5 = r2
    r9 = r1
    r10 = r0
    r0 = 0
    if (r6 == 0) goto .L_01e2efba
    r1 = b[r11 + 1] (u)
    if ((r1 & 15) == 0) goto .L_01e2efba
    r8 = r5 + 32
    r7 = 0
    r6 = 0
.L_01e2ef6e:
    r1 = r7.b0 (u)
    r0 = r5
    call fn_01e2caf6
    if (r0 == 0) goto .L_01e2efa8
    if (r4 == 255) goto .L_01e2ef8a
    r0 = b[r5 + 38] (u)
    r0 = uextra(r0, p:1, l:1)
    if (r0 != r4) goto .L_01e2efa8
.L_01e2ef8a:
    if (r9 == 0) goto .L_01e2ef9c
    r0 = r10
    r1 = r5
    r2 = r8
    call fn_01e2eb1a
    if (r0 != 1) goto .L_01e2efa8
    goto fn_01e2efbc
.L_01e2ef9c:
    r2 = 6
    r0 = r8
    r1 = r10
    call rom_memcmp
    if (r0 == 0) goto fn_01e2efbc
.L_01e2efa8:
    r0 = b[r11 + 1] (u)
    r6 += 1
    r0 = r0 & 15
    r7 += 1
    if (r6 < r0) goto .L_01e2ef6e
    r0 = 0
.L_01e2efba:
    {pc, r11-r4} = [sp++]
#endif /* REPLACE_fn_01e2ef44 */
#ifndef REPLACE_fn_01e2efbc

/* sub_01e2efbc (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2efbc */
.globl fn_01e2efbc
.type fn_01e2efbc, @function
fn_01e2efbc:
    r0 = 1
    {pc, r11-r4} = [sp++]
#endif /* REPLACE_fn_01e2efbc */
#ifndef REPLACE_fn_01e2efc0

/* sub_01e2efc0 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2efc0 */
.globl fn_01e2efc0
.type fn_01e2efc0, @function
fn_01e2efc0:
    [--sp] = {rets, r4}
    r4 = r2
    r2 = r3
    r3 = r4
    {rets, r4} = [sp++]
    goto fn_01e2ef44
#endif /* REPLACE_fn_01e2efc0 */
#ifndef REPLACE_fn_01e2efcc

/* sub_01e2efcc (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2efcc */
.globl fn_01e2efcc
.type fn_01e2efcc, @function
fn_01e2efcc:
    goto fn_01e2d10a
#endif /* REPLACE_fn_01e2efcc */
#ifndef REPLACE_fn_01e2efd0

/* sub_01e2efd0 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2efd0 */
.globl fn_01e2efd0
.type fn_01e2efd0, @function
fn_01e2efd0:
    [--sp] = {rets, r10-r4}
    r8 = g_ram_2350
    r10 = [r8 + 0]
    r9 = [sp+32]
    r6 = 0
    r5 = 96
    r4 = 0
.L_01e2efe6:
    r7 = h[r10+r5] (u)
    r7 = r7 >> 6
    if (r7 == r0) goto .L_01e2effe
    r5 += 4
    r4 += 1
    r6 += 1
    ifs (r4 < 8) goto .L_01e2efe6
.globl L_code_01e2effa
L_code_01e2effa:
    r6 = 0
    goto .L_01e2f006
.L_01e2effe:
    r4 = r6.b0 (u)
    r6 = 0
    if (r4 <= 8) goto .L_01e2f00a
.L_01e2f006:
    r0 = 0
    goto .L_01e2f01a
.L_01e2f00a:
    r4 = r1 + -3
    if (r4 >= 4) goto fn_01e2f020
.globl L_code_01e2f012
L_code_01e2f012:
    r6 = 0
.globl L_code_01e2f014
L_code_01e2f014:
    r0 = 0
.globl L_code_01e2f016
L_code_01e2f016:
    r10 = [r8 + 0]
.L_01e2f01a:
    b[r10 + 178] = r6
    {pc, r10-r4} = [sp++]
#endif /* REPLACE_fn_01e2efd0 */
#ifndef REPLACE_fn_01e2f020

/* sub_01e2f020 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f020 */
.globl fn_01e2f020
.type fn_01e2f020, @function
fn_01e2f020:
    if (r1 == 1) goto .L_01e2f034
    if (r1 != 2) goto L_code_01e2effa
    r1 = r2
    r2 = r3
    r3 = r9
    call fn_01e31c74
    goto .L_01e2f03e
.L_01e2f034:
    r1 = r2
    r2 = r3
    r3 = r9
    call fn_01e31c1a
.L_01e2f03e:
    r1 = r0
    r0 = 87
    r6 = 1
    ifs (r1 > 143) goto .L_01e2f056
    ifs (r1 > 85) goto fn_01e2f06c
    if (r1 == 0) goto L_code_01e2f012
    if (r1 == 84) goto L_code_01e2f012
    goto L_code_01e2f014
.L_01e2f056:
    r2 = r1 + -148
    if (r2 < 2) goto L_code_01e2f016
    if (r1 == 144) goto L_code_01e2f016
    if (r1 == 151) goto L_code_01e2f012
    goto L_code_01e2f014
#endif /* REPLACE_fn_01e2f020 */
#ifndef REPLACE_fn_01e2f06c

/* sub_01e2f06c (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f06c */
.globl fn_01e2f06c
.type fn_01e2f06c, @function
fn_01e2f06c:
    if (r1 == 86) goto L_code_01e2f012
    if (r1 == 87) goto L_code_01e2f016
    goto L_code_01e2f014
#endif /* REPLACE_fn_01e2f06c */
#ifndef REPLACE_fn_01e2f076

/* sub_01e2f076 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f076 */
.globl fn_01e2f076
.type fn_01e2f076, @function
fn_01e2f076:
    [--sp] = {rets, r8-r4}
    sp += -12
    r4 = r0
    r6 = g_ram_2350
    r8 = 4095
.L_01e2f086:
    r0 = [r6 + 0]
    r0 = b[r0 + 178] (u)
    if (r0 != 0) goto .L_01e2f0e0
    r0 = [r4 + 24]
    call fn_01e33b7e
    if (r0 == 0) goto .L_01e2f0e0
    r1 = sp + 4
    r2 = 6
    r0 = r4
    call fn_01e33c2c
    r7 = h[sp+8] (u)
    r5 = r7 & 4294905855
    if ((r7 & r8) == 0) goto .L_01e2f0ba
    r0 = [r6 + 0]
    r1 = [r0 + 172]
    r0 = r4
    r2 = r5
    call fn_01e33c2c
.L_01e2f0ba:
    r0 = [r6 + 0]
    r3 = [r0 + 172]
    r2 = h[sp+6] (u)
    r0 = h[sp+4] (u)
    r1 = r7 >> 12
    [sp] = r5
    call fn_01e2efd0
    if (r0 != 87) goto .L_01e2f086
    r0 = [r6 + 0]
    r0 = r0 + 164
    r1 = sp + 4
    r2 = 6
    call rom_memcpy
.L_01e2f0e0:
    sp += 12
    {pc, r8-r4} = [sp++]
#endif /* REPLACE_fn_01e2f076 */
#ifndef REPLACE_fn_01e2f0e4

/* sub_01e2f0e4 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f0e4 */
.globl fn_01e2f0e4
.type fn_01e2f0e4, @function
fn_01e2f0e4:
    r1 = r0
    r0 = g_ram_1fc4
    goto fn_01e2c2ec
#endif /* REPLACE_fn_01e2f0e4 */
#ifndef REPLACE_fn_01e2f0f0

/* sub_01e2f0f0 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f0f0 */
.globl fn_01e2f0f0
.type fn_01e2f0f0, @function
fn_01e2f0f0:
    [--sp] = {rets, r13-r4}
    sp += -44
    r5 = g_ram_23b4
    r0 = [r5 + 36]
    call fn_01e33b7e
    if (r0 == 0) goto .L_01e2f320
    r12 = 1
    r11 = 0
    r8 = 19
    r9 = g_ram_10ce
    r10 = g_ram_16c8
.L_01e2f116:
    r4 = r5 + 12
    r1 = sp + 32
    r2 = 4
    r0 = r4
    call fn_01e33c2c
    r0 = h[sp+34] (u)
    if (r0 == 0) goto .L_01e2f132
    r2 = r0 << 2
    r1 = sp + 12
    r0 = r4
    call fn_01e33c2c
.L_01e2f132:
    r0 = h[sp+32] (u)
    r1 = r0 + -1
    if (r1 > 30) goto .L_01e2f18a
    r0 = r1 << 1
    tbh [r0]
.Ljtbl_01e2f142:
    .short (.L_01e2f180 - .Ljtbl_01e2f142) / 2
    .short (.L_01e2f1ae - .Ljtbl_01e2f142) / 2
    .short (.L_01e2f1ca - .Ljtbl_01e2f142) / 2
    .short (.L_01e2f1d6 - .Ljtbl_01e2f142) / 2
    .short (.L_01e2f1e2 - .Ljtbl_01e2f142) / 2
    .short (.L_01e2f1f6 - .Ljtbl_01e2f142) / 2
    .short (.L_01e2f316 - .Ljtbl_01e2f142) / 2
    .short (.L_01e2f1fe - .Ljtbl_01e2f142) / 2
    .short (.L_01e2f316 - .Ljtbl_01e2f142) / 2
    .short (.L_01e2f316 - .Ljtbl_01e2f142) / 2
    .short (.L_01e2f20c - .Ljtbl_01e2f142) / 2
    .short (.L_01e2f248 - .Ljtbl_01e2f142) / 2
    .short (.L_01e2f316 - .Ljtbl_01e2f142) / 2
    .short (.L_01e2f316 - .Ljtbl_01e2f142) / 2
    .short (.L_01e2f24e - .Ljtbl_01e2f142) / 2
    .short (.L_01e2f258 - .Ljtbl_01e2f142) / 2
    .short (.L_01e2f25e - .Ljtbl_01e2f142) / 2
    .short (.L_01e2f27c - .Ljtbl_01e2f142) / 2
    .short (.L_01e2f28a - .Ljtbl_01e2f142) / 2
    .short (.L_01e2f316 - .Ljtbl_01e2f142) / 2
    .short (.L_01e2f298 - .Ljtbl_01e2f142) / 2
    .short (.L_01e2f2b4 - .Ljtbl_01e2f142) / 2
    .short (.L_01e2f2c2 - .Ljtbl_01e2f142) / 2
    .short (.L_01e2f316 - .Ljtbl_01e2f142) / 2
    .short (.L_01e2f316 - .Ljtbl_01e2f142) / 2
    .short (.L_01e2f316 - .Ljtbl_01e2f142) / 2
    .short (.L_01e2f2c8 - .Ljtbl_01e2f142) / 2
    .short (.L_01e2f316 - .Ljtbl_01e2f142) / 2
    .short (.L_01e2f2d6 - .Ljtbl_01e2f142) / 2
    .short (.L_01e2f2de - .Ljtbl_01e2f142) / 2
    .short (.L_01e2f1e6 - .Ljtbl_01e2f142) / 2
.L_01e2f180:
    r0 = b[sp+12] (u)
    call fn_01e41b2c
    goto .L_01e2f316
.L_01e2f18a:
    if (r0 != 130) goto .L_01e2f316
    r0 = [sp+16]
    r3 = h[r0 + 4] (u)
    r2 = h[r0 + 2] (u)
    r1 = h[r0 + 0] (u)
    r4 = h[r0 + 6] (u)
    r0 = h[sp+12] (u)
    [sp+8] = r12
    [sp+4] = r12
    [sp] = r4
    call fn_01e41af6
    goto .L_01e2f316
.L_01e2f1ae:
    r2 = b[sp+16] (u)
    r0 = h[sp+12] (u)
    r1 = b[sp+20] (u)
    h[sp+40] = r11
    [sp+36] = r11
    [sp+4] = r1
    r1 = sp + 36
    r3 = 0
    goto .L_01e2f272
.L_01e2f1ca:
    r1 = [sp+16]
    r0 = b[sp+12] (u)
    call fn_01e41bae
    goto .L_01e2f316
.L_01e2f1d6:
    r1 = [sp+16]
    r0 = b[sp+12] (u)
    call fn_01e41c04
    goto .L_01e2f316
.L_01e2f1e2:
    [sp+16] = r8
.L_01e2f1e6:
    r0 = [sp+12]
    if (r0 == 0) goto .L_01e2f316
    r1 = b[sp+16] (u)
    r0 = r0.l (u)
    call fn_01e41d70
    goto .L_01e2f316
.L_01e2f1f6:
    r0 = [sp+12]
    [r5 + 176] = r0
    goto .L_01e2f316
.L_01e2f1fe:
    call fn_01e2c208
    r1 = h[sp+12] (u)
    call fn_01e2e94c
    goto .L_01e2f316
.L_01e2f20c:
    r0 = [sp+16]
    r13 = h[r0 + 6] (u)
    r7 = h[r0 + 4] (u)
    r6 = h[r0 + 2] (u)
    r4 = h[r0 + 0] (u)
    r0 = h[sp+12] (u)
    call fn_01e2c00e
    if (r0 == 0) goto .L_01e2f316
    h[r0 + 50] = r4
    h[r0 + 52] = r6
    h[r0 + 54] = r7
    h[r0 + 56] = r13
    [r0 + 44] = r12
    r1 = b[r9 + 0] (u)
    b[r0 + 48] = r1
    call fn_01e2d428
    r0 = b[r9 + 0] (u)
    r0 += 1
    b[r9 + 0] = r0
    goto .L_01e2f316
.L_01e2f248:
    r1 = 1
    [sp+16] = r1
    goto .L_01e2f2b6
.L_01e2f24e:
    r0 = [sp+12]
    r1 = r0 + 6
    call fn_01e41d90
    goto .L_01e2f316
.L_01e2f258:
    call fn_01e41e72
    goto .L_01e2f316
.L_01e2f25e:
    r1 = [sp+24]
    r3 = b[r1 ++= 1] (u)
    r2 = b[sp+16] (u)
    r0 = h[sp+12] (u)
    r4 = b[sp+20] (u)
    [sp+4] = r4
.L_01e2f272:
    [sp] = r1
    r1 = r0
    call fn_01e41b3e
    goto .L_01e2f316
.L_01e2f27c:
    r1 = b[sp+16] (u)
    r0 = h[sp+12] (u)
    call fn_01e41e82
    goto .L_01e2f316
.L_01e2f28a:
    r1 = h[sp+16] (u)
    r0 = h[sp+12] (u)
    call fn_01e41ea2
    goto .L_01e2f316
.L_01e2f298:
    r0 = [sp+12]
    if (r0 > 3) goto .L_01e2f316
    r1 = [sp+16]
    tbb [r0]
.Ljtbl_01e2f2a2:
    .byte (.L_01e2f2a6 - .Ljtbl_01e2f2a2) / 2
    .byte (.L_01e2f2e6 - .Ljtbl_01e2f2a2) / 2
    .byte (.L_01e2f2f6 - .Ljtbl_01e2f2a2) / 2
    .byte (.L_01e2f306 - .Ljtbl_01e2f2a2) / 2
.L_01e2f2a6:
    r0 = b[r10 + 0] (u)
    r1 = r1 & 3
    r0 = r0 & 4294967292
    goto .L_01e2f310
.L_01e2f2b4:
    r1 = [sp+16]
.L_01e2f2b6:
    r0 = b[sp+12] (u)
    r1 = r1.b0 (u)
    call fn_01e41d50
    goto .L_01e2f316
.L_01e2f2c2:
    call fn_01e31bf8
    goto .L_01e2f316
.L_01e2f2c8:
    r1 = h[sp+16] (u)
    r0 = h[sp+12] (u)
    call fn_01e2e94c
    goto .L_01e2f316
.L_01e2f2d6:
    r0 = sp + 12
    call fn_01e30f28
    goto .L_01e2f316
.L_01e2f2de:
    r0 = [sp+12]
    call fn_01e41e4c
    goto .L_01e2f316
.L_01e2f2e6:
    r0 = b[r10 + 0] (u)
    r0 = r0 & 4294967283
    r1 = r1 << 2
    r1 = r1 & 12
    goto .L_01e2f310
.L_01e2f2f6:
    r0 = b[r10 + 0] (u)
    r0 = r0 & 4294967247
    r1 = r1 << 4
    r1 = r1 & 48
    goto .L_01e2f310
.L_01e2f306:
    r0 = b[r10 + 0] (u)
    r1 = r1 << 6
    r0 = r0 & 63
.L_01e2f310:
    r0 |= r1
    b[r10 + 0] = r0
.L_01e2f316:
    r0 = [r5 + 36]
    call fn_01e33b7e
    if (r0 != 0) goto .L_01e2f116
.L_01e2f320:
    r4 = g_ram_2350
    r0 = [r4 + 0]
    if (r0 == 0) goto .L_01e2f3a4
    r1 = r0 + 164
    r0 = b[r1 + 14] (u)
    if (r0 == 0) goto .L_01e2f348
    r3 = [r1 + 8]
    r2 = h[r1 + 2] (u)
    r0 = h[r1 + 0] (u)
    r1 = h[r1 + 4] (u)
    r6 = r1 & 4294905855
    r1 = r1 >> 12
    [sp] = r6
    call fn_01e2efd0
    r2 = 1
    goto .L_01e2f34a
.L_01e2f348:
    r2 = 0
.L_01e2f34a:
    r0 = g_ram_2354
    r1 = [r0 + 0]
    if (r1 == 0) goto .L_01e2f362
    r0 = [r1 + 24]
    call fn_01e33b7e
    if (r0 == 0) goto .L_01e2f362
    r0 = r1
    call fn_01e2f076
    r2 = 1
.L_01e2f362:
    r1 = [r4 + 0]
    r0 = [r1 + 152]
    call fn_01e33b7e
    if (r0 == 0) goto .L_01e2f378
    r0 = r1 + 128
    call fn_01e2f076
    r1 = [r4 + 0]
    goto .L_01e2f37a
.L_01e2f378:
    if (r2 == 0) goto .L_01e2f3a4
.L_01e2f37a:
    if (r1 == 0) goto .L_01e2f3a4
    r0 = r1 + 96
    r1 = 0
.L_01e2f382:
    r2 = h[r0 ++= 4] (u)
    if (r2 >= 64) goto .L_01e2f392
    r1 += 1
    ifs (r1 <= 7) goto .L_01e2f382
    goto .L_01e2f3a4
.L_01e2f392:
    r0 = b[r5 + 181] (u)
    r0 = r0 & 7
    if (r0 == 2) goto .L_01e2f3a0
    if (r0 != 0) goto .L_01e2f3a4
.L_01e2f3a0:
    call fn_01e31cf6
.L_01e2f3a4:
    r0 = [r5 + 176]
    if (r0 == 0) goto .L_01e2f3ac
    call r0
.L_01e2f3ac:
    r0 = b[r5 + 180] (u)
    r0 = r0 & 240
    if (r0 != 160) goto .L_01e2f40a
    r0 = g_ram_1fc0
    r0 = [r0 + 0]
    if (r0 != 0) goto .L_01e2f40a
    r0 = g_ram_2390
    r0 = [r0 + 4]
    r4 = g_ram_21f4
    [r4 + 0] = r0
    call fn_01e30fc4
    r1 = [r4 + 0]
    r0 = [r1 + 8]
    if (r0 == 0) goto .L_01e2f3e8
    call fn_01e32b90
    r1 = [r4 + 0]
    [r1 + 8] = 0
.L_01e2f3e8:
    r0 = [r1 + 12]
    if (r0 == 0) goto .L_01e2f3f6
    call fn_01e32b90
    r0 = [r4 + 0]
    [r0 + 12] = 0
.L_01e2f3f6:
    r0 = b[r5 + 180] (u)
    if ((r0 & 15) == 0) goto .L_01e2f404
    call fn_01e41a96
.L_01e2f404:
    r0 = 0
    b[r5 + 180] = r0
.L_01e2f40a:
    sp += 44
    {pc, r13-r4} = [sp++]
#endif /* REPLACE_fn_01e2f0f0 */
#ifndef REPLACE_fn_01e2f40e

/* sub_01e2f40e (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f40e */
.globl fn_01e2f40e
.type fn_01e2f40e, @function
fn_01e2f40e:
    r0 = g_ram_10cc
    r0 = h[r0 + 0] (u)
    rts
#endif /* REPLACE_fn_01e2f40e */
#ifndef REPLACE_fn_01e2f418

/* sub_01e2f418 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f418 */
.globl fn_01e2f418
.type fn_01e2f418, @function
fn_01e2f418:
    [--sp] = {rets, r4}
    sp += -60
    r4 = r2
    r2 = sp + 0
    r3 = 255
    call fn_01e2ef44
    if (r0 == 0) goto .L_01e2f430
    r0 = b[sp+38] (u)
    r0 = uextra(r0, p:2, l:2)
    goto .L_01e2f432
.L_01e2f430:
    r0 = 0
.L_01e2f432:
    b[r4 + 0] = r0
    sp += 60
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e2f418 */
#ifndef REPLACE_fn_01e2f438

/* sub_01e2f438 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f438 */
.globl fn_01e2f438
.type fn_01e2f438, @function
fn_01e2f438:
    r0 = g_ram_1fc0
    r1 = 0
    b[r0 + 533] = r1
    rts
#endif /* REPLACE_fn_01e2f438 */
#ifndef REPLACE_fn_01e2f446

/* sub_01e2f446 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f446 */
.globl fn_01e2f446
.type fn_01e2f446, @function
fn_01e2f446:
    [--sp] = {rets, r10-r4}
    sp += -60
    r6 = g_ram_10f6
    r2 = b[r6 + 2] (u)
    r9 = r1
    r10 = r0
    if (r2 == 0) goto .L_01e2f4ba
    r0 = b[r6 + 1] (u)
    if ((r0 & 15) == 0) goto .L_01e2f4ba
    r0 = sp + 0
    r8 = r0 + 32
    r4 = 0
    r5 = 0
.L_01e2f46a:
    r7 = r4.b0 (u)
    r0 = sp + 0
    r1 = r7
    call fn_01e2caf6
    if (r0 == 0) goto .L_01e2f4a4
    r0 = b[sp+38] (u)
    r0 = r0 & 240
    if (r0 != 160) goto .L_01e2f4a4
    if (r9 == 0) goto .L_01e2f498
    r1 = sp + 0
    r0 = r10
    r2 = r8
    call fn_01e2eb1a
    if (r0 != 1) goto .L_01e2f4a4
    goto .L_01e2f4b4
.L_01e2f498:
    r2 = 6
    r0 = r10
    r1 = r8
    call rom_memcmp
    if (r0 == 0) goto .L_01e2f4b4
.L_01e2f4a4:
    r0 = b[r6 + 1] (u)
    r5 += 1
    r0 = r0 & 15
    r4 += 1
    if (r5 < r0) goto .L_01e2f46a
    goto .L_01e2f4ba
.L_01e2f4b4:
    r0 = r7
    call fn_01e2ec92
.L_01e2f4ba:
    sp += 60
    {pc, r10-r4} = [sp++]
#endif /* REPLACE_fn_01e2f446 */
#ifndef REPLACE_fn_01e2f4be

/* sub_01e2f4be (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f4be */
.globl fn_01e2f4be
.type fn_01e2f4be, @function
fn_01e2f4be:
    r2 = 2
.L_01e2f4c0:
    r3 = b[r0 ++= 1] (u)
    b[r1+r2] = r3
    r2 += -1
    if (r2 != -1) goto .L_01e2f4c0
    rts
#endif /* REPLACE_fn_01e2f4be */
#ifndef REPLACE_fn_01e2f4d0

/* sub_01e2f4d0 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f4d0 */
.globl fn_01e2f4d0
.type fn_01e2f4d0, @function
fn_01e2f4d0:
    r0 += r1
    r1 = b[r0 + 0] (u)
    r0 = b[r0 + 1] (u)
    r0 <= insert(r1, p:8, l:8)
    rts
#endif /* REPLACE_fn_01e2f4d0 */
#ifndef REPLACE_fn_01e2f4dc

/* sub_01e2f4dc (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f4dc */
.globl fn_01e2f4dc
.type fn_01e2f4dc, @function
fn_01e2f4dc:
    [--sp] = {rets, r4}
    sp += -60
    r2 = g_ram_10f6
    r3 = b[r2 + 1] (u)
    r4 = r0
    r0 = 0
    if ((r3 & 15) == 0) goto .L_01e2f518
    if ((r3 & 64) != 0) goto .L_01e2f518
    r0 = 1
    if ((r3 & 48) != 0) goto .L_01e2f518
    r2 = b[r2 + 2] (u)
    r3 = r3 & 15
    if (r2 < r3) goto .L_01e2f518
    r2 = sp + 0
    r3 = 255
    r0 = r4
    call fn_01e2ef44
    r1 = r0
    r0 = 1
    if (r1 != 0) goto .L_01e2f518
    r0 = 0
.L_01e2f518:
    sp += 60
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e2f4dc */
#ifndef REPLACE_fn_01e2f51c

/* sub_01e2f51c (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f51c */
.globl fn_01e2f51c
.type fn_01e2f51c, @function
fn_01e2f51c:
    [--sp] = {rets, r4}
    r4 = g_ram_10f4
    r0 = h[r4 + 0] (u)
    if (r0 == 0) goto .L_01e2f530
    call fn_01e325a0
    r0 = 0
    h[r4 + 0] = r0
.L_01e2f530:
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e2f51c */
#ifndef REPLACE_fn_01e2f532

/* sub_01e2f532 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f532 */
.globl fn_01e2f532
.type fn_01e2f532, @function
fn_01e2f532:
    r0 = 0
    rts
#endif /* REPLACE_fn_01e2f532 */
#ifndef REPLACE_fn_01e2f536

/* sub_01e2f536 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f536 */
.globl fn_01e2f536
.type fn_01e2f536, @function
fn_01e2f536:
    r0 = 0
    rts
#endif /* REPLACE_fn_01e2f536 */
#ifndef REPLACE_fn_01e2f53a

/* sub_01e2f53a (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f53a */
.globl fn_01e2f53a
.type fn_01e2f53a, @function
fn_01e2f53a:
    r0 = 0
    rts
#endif /* REPLACE_fn_01e2f53a */
#ifndef REPLACE_fn_01e2f53e

/* sub_01e2f53e (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f53e */
.globl fn_01e2f53e
.type fn_01e2f53e, @function
fn_01e2f53e:
    [--sp] = {rets, r4}
    r4 = r0
    r0 = [r4 + 116]
    if (r0 == 0) goto .L_01e2f552
    r1 = [r0 + 20]
    if (r1 == 0) goto .L_01e2f54e
    r0 = r4
    call r1
.L_01e2f54e:
    [r4 + 116] = 0
.L_01e2f552:
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e2f53e */
#ifndef REPLACE_fn_01e2f554

/* sub_01e2f554 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f554 */
.globl fn_01e2f554
.type fn_01e2f554, @function
fn_01e2f554:
    [--sp] = {rets, r5, r4}
    r5 = r1
    r4 = r0
    if (r5 == 0) goto .L_01e2f56c
    call fn_01e2f53e
    if (r5 != 2) goto .L_01e2f56c
    r1 = h[r4 + 104] (u)
    r0 = r4
    call fn_01e426dc
.L_01e2f56c:
    r0 = 0
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e2f554 */
#ifndef REPLACE_fn_01e2f570

/* sub_01e2f570 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f570 */
.globl fn_01e2f570
.type fn_01e2f570, @function
fn_01e2f570:
    rts
#endif /* REPLACE_fn_01e2f570 */
#ifndef REPLACE_fn_01e2f572

/* sub_01e2f572 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f572 */
.globl fn_01e2f572
.type fn_01e2f572, @function
fn_01e2f572:
    [--sp] = {rets, r8-r4}
    r4 = r2
    r5 = r1
    r6 = r0
    if (r4 < 12) goto .L_01e2f5e2
    r1 = h[r6 + 106] (u)
    r0 = 1
    if (r1 != 0) goto .L_01e2f588
    r0 = 0
.L_01e2f588:
    r1 = b[r5 + 1] (u)
    r2 = b[r5 + 0] (u)
    r2 <= insert(r1, p:8, l:24)
    r1 = r2 << 2
    r1 = r1 & 60
    r1 += 12
    r1 |= 1
    r8 = r1 + r0
    if (r4 < r8) goto .L_01e2f5e2
    r0 = [r6 + 116]
    if (r0 == 0) goto .L_01e2f5b4
.globl L_code_01e2f5a4
L_code_01e2f5a4:
    r2 = [r0 + 12]
    r0 = r5 + r8
    r1 = r4 - r8
    r1 = r1.l (u)
    {rets, r8-r4} = [sp++]
    goto r2
.L_01e2f5b4:
    r0 = emb_01e2bec8
    r7 = emb_01e2bec8
    if (r7 >= r0) goto .L_01e2f5de
    r1 = b[r6 + 125] (u)
.L_01e2f5c8:
    r2 = [r7 + 0]
    if (r2 == r1) goto .L_01e2f5d6
    r7 += 24
    if (r7 < r0) goto .L_01e2f5c8
    goto .L_01e2f5de
.L_01e2f5d6:
    r1 = [r7 + 4]
    r0 = 0
    call r1
    if (r0 == 0) goto fn_01e2f5e4
.L_01e2f5de:
    [r6 + 116] = 0
.L_01e2f5e2:
    {pc, r8-r4} = [sp++]
#endif /* REPLACE_fn_01e2f572 */
#ifndef REPLACE_fn_01e2f5e4

/* sub_01e2f5e4 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f5e4 */
.globl fn_01e2f5e4
.type fn_01e2f5e4, @function
fn_01e2f5e4:
    r1 = [r7 + 4]
    r0 = 1
    call r1
    [r6 + 116] = r7
    r1 = [r7 + 8]
    r0 = r6
    call r1
    r0 = [r6 + 116]
    goto L_code_01e2f5a4
#endif /* REPLACE_fn_01e2f5e4 */
#ifndef REPLACE_fn_01e2f5f6

/* sub_01e2f5f6 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f5f6 */
.globl fn_01e2f5f6
.type fn_01e2f5f6, @function
fn_01e2f5f6:
    goto fn_01e2f53e
#endif /* REPLACE_fn_01e2f5f6 */
#ifndef REPLACE_fn_01e2f5f8

/* sub_01e2f5f8 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f5f8 */
.globl fn_01e2f5f8
.type fn_01e2f5f8, @function
fn_01e2f5f8:
    r0 = 0
    rts
#endif /* REPLACE_fn_01e2f5f8 */
#ifndef REPLACE_fn_01e2f5fc

/* sub_01e2f5fc (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f5fc */
.globl fn_01e2f5fc
.type fn_01e2f5fc, @function
fn_01e2f5fc:
    r0 = 0
    rts
#endif /* REPLACE_fn_01e2f5fc */
#ifndef REPLACE_fn_01e2f600

/* sub_01e2f600 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f600 */
.globl fn_01e2f600
.type fn_01e2f600, @function
fn_01e2f600:
    r0 = 0
    rts
#endif /* REPLACE_fn_01e2f600 */
#ifndef REPLACE_fn_01e2f604

/* sub_01e2f604 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f604 */
.globl fn_01e2f604
.type fn_01e2f604, @function
fn_01e2f604:
    rts
#endif /* REPLACE_fn_01e2f604 */
#ifndef REPLACE_fn_01e2f606

/* sub_01e2f606 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f606 */
.globl fn_01e2f606
.type fn_01e2f606, @function
fn_01e2f606:
    r0 = 0
    rts
#endif /* REPLACE_fn_01e2f606 */
#ifndef REPLACE_fn_01e2f60a

/* sub_01e2f60a (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f60a */
.globl fn_01e2f60a
.type fn_01e2f60a, @function
fn_01e2f60a:
    r0 = 0
    rts
#endif /* REPLACE_fn_01e2f60a */
#ifndef REPLACE_fn_01e2f60e

/* sub_01e2f60e (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f60e */
.globl fn_01e2f60e
.type fn_01e2f60e, @function
fn_01e2f60e:
    r0 = 0
    rts
#endif /* REPLACE_fn_01e2f60e */
#ifndef REPLACE_fn_01e2f612

/* sub_01e2f612 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f612 */
.globl fn_01e2f612
.type fn_01e2f612, @function
fn_01e2f612:
    r0 = 0
    rts
#endif /* REPLACE_fn_01e2f612 */
#ifndef REPLACE_fn_01e2f616

/* sub_01e2f616 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f616 */
.globl fn_01e2f616
.type fn_01e2f616, @function
fn_01e2f616:
    r0 = 0
    rts
#endif /* REPLACE_fn_01e2f616 */
#ifndef REPLACE_fn_01e2f61a

/* sub_01e2f61a (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f61a */
.globl fn_01e2f61a
.type fn_01e2f61a, @function
fn_01e2f61a:
    r0 = 0
    rts
#endif /* REPLACE_fn_01e2f61a */
#ifndef REPLACE_fn_01e2f61e

/* sub_01e2f61e (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f61e */
.globl fn_01e2f61e
.type fn_01e2f61e, @function
fn_01e2f61e:
    r0 = 0
    rts
#endif /* REPLACE_fn_01e2f61e */
#ifndef REPLACE_fn_01e2f622

/* sub_01e2f622 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f622 */
.globl fn_01e2f622
.type fn_01e2f622, @function
fn_01e2f622:
    r0 = 0
    rts
#endif /* REPLACE_fn_01e2f622 */
#ifndef REPLACE_fn_01e2f626

/* sub_01e2f626 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f626 */
.globl fn_01e2f626
.type fn_01e2f626, @function
fn_01e2f626:
    r0 = 0
    rts
#endif /* REPLACE_fn_01e2f626 */
#ifndef REPLACE_fn_01e2f62a

/* sub_01e2f62a (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f62a */
.globl fn_01e2f62a
.type fn_01e2f62a, @function
fn_01e2f62a:
    r0 = 0
    rts
#endif /* REPLACE_fn_01e2f62a */
#ifndef REPLACE_fn_01e2f62e

/* sub_01e2f62e (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f62e */
.globl fn_01e2f62e
.type fn_01e2f62e, @function
fn_01e2f62e:
    r0 = 0
    rts
#endif /* REPLACE_fn_01e2f62e */
#ifndef REPLACE_fn_01e2f632

/* sub_01e2f632 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f632 */
.globl fn_01e2f632
.type fn_01e2f632, @function
fn_01e2f632:
    r0 = 0
    rts
#endif /* REPLACE_fn_01e2f632 */
#ifndef REPLACE_fn_01e2f636

/* sub_01e2f636 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f636 */
.globl fn_01e2f636
.type fn_01e2f636, @function
fn_01e2f636:
    r0 = 0
    rts
#endif /* REPLACE_fn_01e2f636 */
#ifndef REPLACE_fn_01e2f63a

/* sub_01e2f63a (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f63a */
.globl fn_01e2f63a
.type fn_01e2f63a, @function
fn_01e2f63a:
    r0 = 0
    rts
#endif /* REPLACE_fn_01e2f63a */
#ifndef REPLACE_fn_01e2f63e

/* sub_01e2f63e (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f63e */
.globl fn_01e2f63e
.type fn_01e2f63e, @function
fn_01e2f63e:
    r0 = 0
    rts
#endif /* REPLACE_fn_01e2f63e */
#ifndef REPLACE_fn_01e2f642

/* sub_01e2f642 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f642 */
.globl fn_01e2f642
.type fn_01e2f642, @function
fn_01e2f642:
    [--sp] = {rets, r10-r4}
    sp += -8
    r4 = r2
    r5 = r1
    r6 = r0
    r0 = r4 + 3
    r8 = r0 >> 2
    r7 = ro_01e37895
    r9 = 4194306
    r10 = r9 + -1
    goto .L_01e2f6a2
.L_01e2f664:
    r0 = r7
    r1 = r10
    r2 = r8
    r3 = r5
    goto .L_01e2f67a
.L_01e2f66e:
    [sp] = r5
    [sp+4] = r4
    r3 = sp + 0
    r2 = 2
    r0 = r7
    r1 = r9
.L_01e2f67a:
    call rom_os_taskq_post_type
    if (r0 != 21) goto .L_01e2f6aa
    r0 = icfg
    r0 = icfg
    if ((r0 & 255) != 0) goto .L_01e2f6aa
    call fn_020056a8
    r1 = r7
    call rom_strcmp
    if (r0 == 0) goto .L_01e2f6aa
    r0 = 2
    call rom_os_time_dly
.L_01e2f6a2:
    if (r6 == 2) goto .L_01e2f66e
    if (r6 == 4) goto .L_01e2f664
.L_01e2f6aa:
    sp += 8
    {pc, r10-r4} = [sp++]
#endif /* REPLACE_fn_01e2f642 */
#ifndef REPLACE_fn_01e2f6ae

/* sub_01e2f6ae (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f6ae */
.globl fn_01e2f6ae
.type fn_01e2f6ae, @function
fn_01e2f6ae:
    [--sp] = rets
    r0 = 56
    call fn_01e32b3a
    r2 = r0
    if (r2 != 0) goto .L_01e2f6be
    call fn_0200587e
.L_01e2f6be:
    r0 = g_ram_246c
    [r0 + 0] = r2
    [r2 + 0] = 255
    pc = [sp++]
#endif /* REPLACE_fn_01e2f6ae */
#ifndef REPLACE_fn_01e2f6cc

/* sub_01e2f6cc (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f6cc */
.globl fn_01e2f6cc
.type fn_01e2f6cc, @function
fn_01e2f6cc:
    r0 = g_ram_246c
    r0 = [r0 + 0]
    r1 = [r0 + 0]
    r0 = 1
    if (r1 != 255) goto .L_01e2f6e0
    r0 = 0
.L_01e2f6e0:
    rts
#endif /* REPLACE_fn_01e2f6cc */
#ifndef REPLACE_fn_01e2f6e2

/* sub_01e2f6e2 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f6e2 */
.globl fn_01e2f6e2
.type fn_01e2f6e2, @function
fn_01e2f6e2:
    [--sp] = {rets, r6-r4}
    r4 = r3
    r3 = r2
    r5 = r0
    ifs (r5 <= -1) goto .L_01e2f720
    r6 = g_ram_246c
    if (r1 == 0) goto .L_01e2f6fe
    r0 = [r6+r5<<2]
    r0 = [r0 + 0]
    [r1 + 0] = r0
.L_01e2f6fe:
    if (r3 == 0) goto .L_01e2f70e
    r0 = [r6+r5<<2]
    r1 = r0 + 4
    r2 = 6
    r0 = r3
    call rom_memcpy
.L_01e2f70e:
    if (r4 == 0) goto fn_01e2f740
    r0 = [r6+r5<<2]
    r1 = r0 + 10
    r2 = 16
    r0 = r4
    call rom_memcpy
    {pc, r6-r4} = [sp++]
.L_01e2f720:
    if (r1 == 0) goto .L_01e2f726
    [r1 + 0] = 255
.L_01e2f726:
    if (r3 == 0) goto .L_01e2f732
    r1 = 0
    r2 = 6
    r0 = r3
    call rom_memset
.L_01e2f732:
    if (r4 == 0) goto fn_01e2f740
    r1 = 0
    r2 = 16
    r0 = r4
    {rets, r6-r4} = [sp++]
    goto rom_memset
#endif /* REPLACE_fn_01e2f6e2 */
#ifndef REPLACE_fn_01e2f740

/* sub_01e2f740 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f740 */
.globl fn_01e2f740
.type fn_01e2f740, @function
fn_01e2f740:
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e2f740 */
#ifndef REPLACE_fn_01e2f742

/* sub_01e2f742 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f742 */
.globl fn_01e2f742
.type fn_01e2f742, @function
fn_01e2f742:
    [--sp] = {rets, r10-r4}
    ifs (r0 < 0) goto .L_01e2f7c0
    r4 = g_ram_246c
    r0 = [r4+r0<<2]
    r4 = r0 + 26
    if (r1 == 0) goto .L_01e2f75a
    r0 = h[r4 + 16] (u)
    h[r1 + 0] = r0
.L_01e2f75a:
    if (r2 == 0) goto .L_01e2f79c
    r0 = b[r4 + 20] (u)
    r1 = b[r4 + 24] (u)
    r5 = b[r4 + 18] (u)
    r8 = b[r4 + 19] (u)
    r7 = b[r4 + 25] (u)
    r9 = b[r4 + 23] (u)
    r6 = b[r4 + 22] (u)
    r10 = b[r4 + 21] (u)
    b[r2 + 7] = r7
    b[r2 + 5] = r9
    b[r2 + 4] = r6
    b[r2 + 3] = r10
    b[r2 + 1] = r8
    b[r2 + 0] = r5
    r1 <= insert(r7, p:8, l:8)
    r6 <= insert(r1, p:16, l:16)
    r1 = r6 >> 16
    b[r2 + 6] = r1
    r0 <= insert(r10, p:8, l:8)
    r5 <= insert(r0, p:16, l:16)
    r0 = r5 >> 16
    b[r2 + 2] = r0
.L_01e2f79c:
    r5 = [sp+32]
    if (r3 == 0) goto .L_01e2f7aa
    r2 = 16
    r0 = r3
    r1 = r4
    call rom_memcpy
.L_01e2f7aa:
    r0 = [sp+36]
    if (r5 == 0) goto .L_01e2f7b2
    r1 = b[r4 + 26] (u)
    [r5 + 0] = r1
.L_01e2f7b2:
    r1 = [sp+40]
    if (r0 == 0) goto .L_01e2f7ba
    r2 = b[r4 + 27] (u)
    [r0 + 0] = r2
.L_01e2f7ba:
    if (r1 == 0) goto .L_01e2f7c0
    r0 = b[r4 + 28] (u)
    [r1 + 0] = r0
.L_01e2f7c0:
    {pc, r10-r4} = [sp++]
#endif /* REPLACE_fn_01e2f742 */
#ifndef REPLACE_fn_01e2f7c2

/* sub_01e2f7c2 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f7c2 */
.globl fn_01e2f7c2
.type fn_01e2f7c2, @function
fn_01e2f7c2:
    [--sp] = {rets, r5, r4}
    r3 = g_ram_246c
    r5 = [r3 + 0]
    r3 = [r5 + 0]
    r4 = r2
    r2 = r0
    r0 = -1
    if (r3 != 255) goto .L_01e2f7f0
    [r5 + 0] = r2
    r0 = r5 + 4
    r2 = 6
    call rom_memcpy
    r0 = r5 + 10
    r2 = 16
    r1 = r4
    call rom_memcpy
    r0 = 0
.L_01e2f7f0:
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e2f7c2 */
#ifndef REPLACE_fn_01e2f7f2

/* sub_01e2f7f2 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f7f2 */
.globl fn_01e2f7f2
.type fn_01e2f7f2, @function
fn_01e2f7f2:
    [--sp] = {rets, r9-r4}
    ifs (r0 < 0) goto .L_01e2f85c
    r4 = g_ram_246c
    r0 = [r4+r0<<2]
    r4 = r0 + 26
    h[r4 + 16] = r1
    if (r2 == 0) goto .L_01e2f844
    r0 = b[r2 + 2] (u)
    r1 = b[r2 + 6] (u)
    r5 = b[r2 + 0] (u)
    r8 = b[r2 + 1] (u)
    r7 = b[r2 + 7] (u)
    r9 = b[r2 + 5] (u)
    r6 = b[r2 + 4] (u)
    r2 = b[r2 + 3] (u)
    b[r4 + 25] = r7
    b[r4 + 23] = r9
    b[r4 + 22] = r6
    b[r4 + 21] = r2
    b[r4 + 19] = r8
    b[r4 + 18] = r5
    r1 <= insert(r7, p:8, l:8)
    r6 <= insert(r1, p:16, l:16)
    r1 = r6 >> 16
    b[r4 + 24] = r1
    r0 <= insert(r2, p:8, l:8)
    r5 <= insert(r0, p:16, l:16)
    r0 = r5 >> 16
    b[r4 + 20] = r0
.L_01e2f844:
    r5 = [sp+36]
    r6 = [sp+32]
    r7 = [sp+28]
    if (r3 == 0) goto .L_01e2f856
    r2 = 16
    r0 = r4
    r1 = r3
    call rom_memcpy
.L_01e2f856:
    b[r4 + 26] = r7
    b[r4 + 27] = r6
    b[r4 + 28] = r5
.L_01e2f85c:
    {pc, r9-r4} = [sp++]
#endif /* REPLACE_fn_01e2f7f2 */
#ifndef REPLACE_fn_01e2f85e

/* sub_01e2f85e (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f85e */
.globl fn_01e2f85e
.type fn_01e2f85e, @function
fn_01e2f85e:
    [--sp] = {rets, r4}
    r4 = g_ram_246c
    r0 = [r4 + 0]
    if (r0 == 0) goto .L_01e2f872
    call fn_01e32b90
    [r4 + 0] = 0
.L_01e2f872:
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e2f85e */
#ifndef REPLACE_fn_01e2f874

/* sub_01e2f874 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f874 */
.globl fn_01e2f874
.type fn_01e2f874, @function
fn_01e2f874:
    ifs (r0 < 0) goto .L_01e2f886
    r1 = g_ram_246c
    r0 = [r1+r0<<2]
    [r0 + 0] = 255
.L_01e2f886:
    rts
#endif /* REPLACE_fn_01e2f874 */
/* embedded_rodata: rodata_ble_lut (0x01e2f888..0x01e2f8fc) */
.globl emb_01e2f888
emb_01e2f888:
    .byte 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    .byte 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00
    .byte 0x00, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00
    .byte 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    .byte 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    .byte 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    .byte 0x01, 0x00, 0x00, 0x00
.globl emb_01e2f8ec
emb_01e2f8ec:
    .byte 0x00, 0x07, 0x07, 0x11, 0x11, 0x02, 0x11, 0x0b, 0x11, 0x08, 0x11, 0x02, 0x41, 0x11, 0x02, 0x00
#ifndef REPLACE_fn_01e2f8fc

/* sub_01e2f8fc (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f8fc */
.globl fn_01e2f8fc
.type fn_01e2f8fc, @function
fn_01e2f8fc:
    [--sp] = {rets, r4}
    call fn_01e2c00e
    r4 = r0
    if (r4 == 0) goto .L_01e2f936
    call fn_02005860
    r0 = g_ram_1104
    r0 = [r0 + 0]
    r1 = 2
    b[r0 + 21] = r1
    r1 = [r4 + 72]
    if (r1 != 3) goto .L_01e2f928
    r1 = b[r0 + 48] (u)
    r0 = 63
    if (r1 != 0) goto .L_01e2f926
    r0 = 6
.L_01e2f926:
    [r4 + 72] = r0
.L_01e2f928:
    call fn_02005864
    r0 = 29
    r1 = 1
    r2 = 2
    call fn_01e2c338
.L_01e2f936:
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e2f8fc */
#ifndef REPLACE_fn_01e2f938

/* sub_01e2f938 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f938 */
.globl fn_01e2f938
.type fn_01e2f938, @function
fn_01e2f938:
    [--sp] = {rets, r7-r4}
    r5 = r1
    call fn_01e2c00e
    r4 = r0
    if (r4 == 0) goto .L_01e2f982
    call fn_02005860
    r0 = g_ram_1104
    r7 = [r0 + 0]
    r6 = r7 + 32
    r1 = 0
    r2 = 16
    r0 = r6
    call rom_memset
    r0 = r6
    r1 = r5
    call fn_01e2c5b6
    r0 = 3
    b[r7 + 21] = r0
    r0 = [r4 + 72]
    if (r0 != 3) goto .L_01e2f974
    [r4 + 72] = 6
.L_01e2f974:
    call fn_02005864
    r0 = 29
    r1 = 1
    r2 = 2
    call fn_01e2c338
.L_01e2f982:
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e2f938 */
#ifndef REPLACE_fn_01e2f984

/* sub_01e2f984 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f984 */
.globl fn_01e2f984
.type fn_01e2f984, @function
fn_01e2f984:
    r1 = g_ram_1104
    r1 = [r1 + 0]
    b[r1 + 320] = r0
    rts
#endif /* REPLACE_fn_01e2f984 */
#ifndef REPLACE_fn_01e2f992

/* sub_01e2f992 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f992 */
.globl fn_01e2f992
.type fn_01e2f992, @function
fn_01e2f992:
    r1 = g_ram_1104
    r1 = [r1 + 0]
    r2 = h[r1 + 314] (u)
    r3 = r0 & 15
    r2 = r2 & 65280
    r2 |= r3
    r0 = r0 << 4
    r0 = r0.b0 (u)
    r0 |= r2
    h[r1 + 314] = r0
    rts
#endif /* REPLACE_fn_01e2f992 */
#ifndef REPLACE_fn_01e2f9b4

/* sub_01e2f9b4 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2f9b4 */
.globl fn_01e2f9b4
.type fn_01e2f9b4, @function
fn_01e2f9b4:
    [--sp] = {rets, r9-r4}
    sp += -36
    r9 = g_ram_1104
    r0 = [r9 + 0]
    if (r0 == 0) goto .L_01e2f9c8
    call fn_0200587e
.L_01e2f9c8:
    r0 = 480
    call fn_01e32b3a
    if (r0 != 0) goto .L_01e2f9d8
    call fn_0200587e
    r0 = 0
.L_01e2f9d8:
    [r9 + 0] = r0
    call fn_01e2cb30
    r4 = [r9 + 0]
    r1 = 0
    r2 = 480
    r7 = 0
    r0 = r4
    call rom_memset
    r8 = 65535
    h[r4 + 400] = r8
    r0 = 3
    call fn_01e2f992
    r1 = sp + 0
    r0 = 109
    r2 = 34
    call fn_01e353b8
    if (r0 != 34) goto .L_01e2fa1a
    r0 = h[sp] (u)
    r1 = 21921
    if (r0 == r1) goto .L_01e2fa44
.L_01e2fa1a:
    r0 = 21921
    h[sp] = r0
    r0 = 1981184
.L_01e2fa28:
    r1 = [r0 + 0]
    r2 = sp + 0
    r2 += r7
    b[r2 + 2] = r1
    r1 = r1 >> 8
    r7 += 1
    b[r2 + 18] = r1
    if (r7 != 16) goto .L_01e2fa28
    r1 = sp + 0
    r0 = 109
    r2 = 34
    call fn_01e35320
.L_01e2fa44:
    r7 = [r9 + 0]
    r6 = sp + 0
    r1 = r6 | 2
    r4 = r7 + 308
    r0 = r4 + 108
    r2 = 16
    r5 = 16
    call rom_memcpy
    r1 = r6 + 18
    r0 = r4 + 124
    r2 = 16
    call rom_memcpy
    r0 = h[r4 + 6] (u)
    r0 |= 32768
    h[r4 + 6] = r0
    r0 = 15
    b[r4 + 1] = r0
    b[r4 + 2] = r5
    r0 = 7
    b[r4 + 3] = r0
    r0 = -1
    [r4 + 8] = r0
    r1 = 0
    b[r4 + 12] = r1
    [r4 + 16] = r1
    [r4 + 20] = r1
    [r4 + 60] = r1
    [r4 + 32] = r0
    [r4 + 36] = r1
    [r4 + 52] = r1
    [r4 + 56] = r1
    h[r7 + 400] = r8
    b[r4 + 0] = r1
    r0 = fn_01e31084
    [r4 + 76] = r0
    r0 = r4 + 72
    call fn_01e2cad8
    r0 = fn_01e317c6
    r1 = 6
    call fn_01e2cce4
    r0 = [r9 + 0]
    r1 = 100
    h[r0 + 412] = r1
    r0 = r0 + 320
    r3 = b[r0 + 1] (u)
    r1 = 1
    r2 = 3
    if ((r3 & 15) != 0) goto .L_01e2face
    r2 = 1
.L_01e2face:
    [r0 + 4] = r2
    [r0 + 8] = r1
    sp += 36
    {pc, r9-r4} = [sp++]
#endif /* REPLACE_fn_01e2f9b4 */
#ifndef REPLACE_fn_01e2fad6

/* tk5_fatfs_head1104_byte_clear_fad6 (jieli_sdk_ble, jieli_sdk) @ 0x01e2fad6 */
.globl fn_01e2fad6
.type fn_01e2fad6, @function
fn_01e2fad6:
.globl tk5_fatfs_head1104_byte_clear_fad6
.set tk5_fatfs_head1104_byte_clear_fad6, fn_01e2fad6
    r1 = g_ram_1104
    r1 = [r1 + 0]
    r0 &= 4294967287
    b[r1 + 312] = r0
    b[r1 + 313] = r0
    rts
#endif /* REPLACE_fn_01e2fad6 */
#ifndef REPLACE_fn_01e2faea

/* tk5_fatfs_head1104_byte_pair_faea (jieli_sdk_ble, jieli_sdk) @ 0x01e2faea */
.globl fn_01e2faea
.type fn_01e2faea, @function
fn_01e2faea:
.globl tk5_fatfs_head1104_byte_pair_faea
.set tk5_fatfs_head1104_byte_pair_faea, fn_01e2faea
    r2 = g_ram_1104
    r2 = [r2 + 0]
    b[r2 + 311] = r0
    b[r2 + 310] = r1
    rts
#endif /* REPLACE_fn_01e2faea */
#ifndef REPLACE_fn_01e2fafc

/* tk5_fatfs_head1104_half_rmw (jieli_sdk_ble, jieli_sdk) @ 0x01e2fafc */
.globl fn_01e2fafc
.type fn_01e2fafc, @function
fn_01e2fafc:
.globl tk5_fatfs_head1104_half_rmw
.set tk5_fatfs_head1104_half_rmw, fn_01e2fafc
    r1 = g_ram_1104
    r1 = [r1 + 0]
    r2 = h[r1 + 314] (u)
    r0 = r0 << 14
    r0 = r0 & 16384
    r2 &= 4294950911
    r0 |= r2
    h[r1 + 314] = r0
    rts
#endif /* REPLACE_fn_01e2fafc */
#ifndef REPLACE_fn_01e2fb18

/* sub_01e2fb18 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2fb18 */
.globl fn_01e2fb18
.type fn_01e2fb18, @function
fn_01e2fb18:
    r1 = g_ram_1104
    r1 = [r1 + 0]
    r2 = h[r1 + 314] (u)
    r0 = r0 << 8
    r0 = r0 & 3840
    r2 = r2 & 4294963455
    r0 |= r2
    h[r1 + 314] = r0
    rts
#endif /* REPLACE_fn_01e2fb18 */
#ifndef REPLACE_fn_01e2fb36

/* sub_01e2fb36 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2fb36 */
.globl fn_01e2fb36
.type fn_01e2fb36, @function
fn_01e2fb36:
    r1 = g_ram_1104
    r2 = [r1 + 0]
    r1 = r0
    r0 = r2 + 396
    goto fn_01e2cac4
#endif /* REPLACE_fn_01e2fb36 */
#ifndef REPLACE_fn_01e2fb48

/* sub_01e2fb48 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2fb48 */
.globl fn_01e2fb48
.type fn_01e2fb48, @function
fn_01e2fb48:
    r0 = g_ram_1104
    r0 = [r0 + 0]
    r1 = fn_01e00be6
    [r0 + 392] = r1
    r0 = r0 + 388
    goto fn_01e2fb36
#endif /* REPLACE_fn_01e2fb48 */
#ifndef REPLACE_fn_01e2fb60

/* sub_01e2fb60 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2fb60 */
.globl fn_01e2fb60
.type fn_01e2fb60, @function
fn_01e2fb60:
    r0 = g_ram_1104
    r0 = [r0 + 0]
    if (r0 == 0) goto .L_01e2fb74
    r1 = fn_01e00c8c
    [r0 + 408] = r1
.L_01e2fb74:
    rts
#endif /* REPLACE_fn_01e2fb60 */
#ifndef REPLACE_fn_01e2fb76

/* sub_01e2fb76 (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2fb76 */
.globl fn_01e2fb76
.type fn_01e2fb76, @function
fn_01e2fb76:
    [--sp] = {rets, r6-r4}
    r4 = r2
    r5 = r1
    r6 = r0
    r1 = 0
    r2 = 16
    r0 = r4
    call rom_memset
    r1 = 12
    r0 = r4
    r2 = r5
    call fn_01e2e99a
    r1 = 14
    r2 = r6
    {rets, r6-r4} = [sp++]
    goto fn_01e2e99a
#endif /* REPLACE_fn_01e2fb76 */
#ifndef REPLACE_fn_01e2fb9c

/* sub_01e2fb9c (jieli_sdk_btstack_fatfs, jieli_sdk) @ 0x01e2fb9c */
.globl fn_01e2fb9c
.type fn_01e2fb9c, @function
fn_01e2fb9c:
    [--sp] = {rets, r5, r4}
    sp += -32
    r3 = g_ram_1104
    r3 = [r3 + 0]
    r4 = r1
    r1 = 1
    [r3 + 368] = r1
    [r3 + 372] = r2
    r5 = sp + 16
    r1 = r5
    call fn_01e2e9aa
    r1 = sp + 0
    r0 = r4
    call fn_01e2e9aa
    r0 = r5
    call fn_01e41ec2
    sp += 32
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e2fb9c */
