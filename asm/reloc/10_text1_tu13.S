/* Phase 1 relocatable text1 TU 13 */
.section .text1.tu_13, "ax", @progbits
#ifndef REPLACE_fn_01e32988

/* sub_01e32988 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e32988 */
.globl fn_01e32988
.type fn_01e32988, @function
fn_01e32988:
    call fn_02005860
.L_01e3298c:
    goto .L_01e3298c
#endif /* REPLACE_fn_01e32988 */
#ifndef REPLACE_fn_01e3298e

/* sub_01e3298e (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e3298e */
.globl fn_01e3298e
.type fn_01e3298e, @function
fn_01e3298e:
    [--sp] = {rets, r10-r4}
    r4 = r0
    if (r4 == 0) goto fn_01e32b36
    call fn_02005860
    csync
    r6 = g_ram_3ab0
    r0 = [r6 + 56]
    r7 = g_ram_3cb0
    if (r0 != 0) goto .L_01e329ee
    call rom_vmem_start
    r1 = 128
    call rom_vmalloc_
    r5 = r0
    call rom_vmem_end
    r0 += -128
    r1 = 128
    call rom_vmalloc_
    [r7 + 12] = r5
    r1 = 0
    [r7 + 8] = r1
    r2 = 127 - r5
    r0 += r2
    r0 = r0 + 128
    r0 = r0 & 4294967168
    r0 += r5
    r0 += -8
    r0 = r0 & 4294967292
    [r6 + 56] = r0
    [r0 + 0] = r1
    [r0 + 4] = r1
    r1 = r0 - r5
    [r5 + 0] = r1
    [r5 + 4] = r0
    [r6 + 60] = r1
    [r6 + 64] = r1
.L_01e329ee:
    r8 = 1768423424
    if ((r4 & r8) != 0) goto .L_01e32a94
    r1 = r4 + 4
    r2 = r1 & 3
    r2 = 4 - r2
    r5 = r2 + r1
    if ((r5 & 3) != 0) goto fn_01e32b36
    if (r5 >= 65536) goto fn_01e32b36
    r1 = [r6 + 64]
    r2 = r5 + -1
    if (r2 >= r1) goto .L_01e32a94
    r3 = [r7 + 12]
    r2 = r7 + 8
.L_01e32a1e:
    r7 = r3
    r1 = [r7 + 0]
    r4 = r2
    if (r1 >= r5) goto .L_01e32a2e
    r3 = [r7 + 4]
    r2 = r7
    if (r3 != 0) goto .L_01e32a1e
.L_01e32a2e:
    if (r7 == r0) goto .L_01e32a94
    r9 = [r4 + 4]
    r0 = r9 + r5
    r2 = r0 & 127
    r3 = 128 - r2
    r2 = r9 + 128
    if (r3 > 7) goto .L_01e32a50
    r5 += r3
    r0 = r5 + r9
.L_01e32a50:
    r2 = r2 & 4294967168
    if ((r0 & 127) == 0) goto .L_01e32a72
    r1 += r7
    r3 = r1 & 4294967168
    r1 = r0 & 4294967168
    r0 += 127
    r0 = r0 & 4294967168
    if (r1 == r3) goto .L_01e32a70
    r1 = r0
.L_01e32a70:
    r0 = r1
.L_01e32a72:
    r10 = r0 - r2
    ifs (r10 < 1) goto .L_01e32aaa
    if ((r10 & 127) == 0) goto .L_01e32a82
    call fn_0200587e
.L_01e32a82:
    ifs (r2 <= 0) goto .L_01e32aa4
.L_01e32a86:
    r0 = r2
    r1 = r10
    call rom_vmalloc_
    if (r0 != -1) goto .L_01e32aaa
    goto .L_01e32aa6
.L_01e32a94:
    call fn_02005864
    r4 = 0
.L_01e32a9a:
    if ((r4 & 3) != 0) goto fn_01e32b36
    r0 = r4
    {pc, r10-r4} = [sp++]
.L_01e32aa4:
    if (r2 == 0) goto .L_01e32adc
.L_01e32aa6:
    call fn_0200587e
.L_01e32aaa:
    r0 = [r7 + 4]
    [r4 + 4] = r0
    r0 = [r7 + 0]
    r1 = r0 - r5
    if (r1 < 8) goto .L_01e32b16
    r10 = r7 + r5
    if ((r10 & 3) != 0) goto fn_01e32b36
    if ((r10 & 127) != 0) goto .L_01e32b00
    r0 += r7
    r0 = r0 & 4294967168
    if (r10 == r0) goto .L_01e32b00
    ifs (r10 < 1) goto .L_01e32ae4
    r1 = 128
    r0 = r10
    call rom_vmalloc_
    goto .L_01e32af8
.L_01e32adc:
    call rom_vmem_start
    r2 = r0
    goto .L_01e32a86
.L_01e32ae4:
    if (r10 != -1) goto .L_01e32afc
    call rom_vmem_end
    r0 += -128
    r1 = 128
    call rom_vmalloc_
    r0 = r0 + 128
.L_01e32af8:
    if (r0 != -1) goto .L_01e32b00
.L_01e32afc:
    call fn_0200587e
.L_01e32b00:
    r0 = [r7 + 0]
    r0 = r0 - r5
    [r7+r5] = r0
    [r7 + 0] = r5
    r0 = [r4 + 4]
    [r10 + 4] = r0
    [r4 + 4] = r10
    r0 = [r7 + 0]
.L_01e32b16:
    r1 = [r6 + 64]
    r0 = r1 - r0
    [r6 + 64] = r0
    r1 = [r6 + 60]
    r4 = r9 + 4
    if (r0 >= r1) goto .L_01e32b28
    [r6 + 60] = r0
.L_01e32b28:
    r0 = [r7 + 0]
    r0 = r0 | r8
    [r7 + 0] = r0
    call fn_02005864
    goto .L_01e32a9a
#endif /* REPLACE_fn_01e3298e */
#ifndef REPLACE_fn_01e32b36

/* sub_01e32b36 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e32b36 */
.globl fn_01e32b36
.type fn_01e32b36, @function
fn_01e32b36:
    call fn_01e32988
.L_01e32b38:
    goto .L_01e32b38
#endif /* REPLACE_fn_01e32b36 */
#ifndef REPLACE_fn_01e32b3a

/* tk5_algo_slot_alloc124 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e32b3a */
.globl fn_01e32b3a
.type fn_01e32b3a, @function
fn_01e32b3a:
.globl tk5_algo_slot_alloc124
.set tk5_algo_slot_alloc124, fn_01e32b3a
    [--sp] = rets
    r1 = rets
    call fn_01e3298e
    pc = [sp++]
#endif /* REPLACE_fn_01e32b3a */
#ifndef REPLACE_fn_01e32b44

/* sub_01e32b44 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e32b44 */
.globl fn_01e32b44
.type fn_01e32b44, @function
fn_01e32b44:
    [--sp] = {rets, r5, r4}
    r4 = r0
    r0 = rets
    r0 = r4
    call fn_01e3298e
    r5 = r0
    if (r5 == 0) goto .L_01e32b5c
    r1 = 0
    r2 = r4
    call rom_memset
.L_01e32b5c:
    r0 = r5
    {pc, r5, r4} = [sp++]
#endif /* REPLACE_fn_01e32b44 */
#ifndef REPLACE_fn_01e32b60

/* tk5_settime_rom_unlock_5864 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e32b60 */
.globl fn_01e32b60
.type fn_01e32b60, @function
fn_01e32b60:
.globl tk5_settime_rom_unlock_5864
.set tk5_settime_rom_unlock_5864, fn_01e32b60
    [--sp] = {rets, r7-r4}
    sp += -8
    r4 = r3
    r5 = r2
    r6 = r1
    r7 = r0
    call fn_02005860
    r0 = [sp+32]
    r1 = [sp+28]
    [sp+4] = r0
    [sp] = r1
    r0 = r7
    r1 = r6
    r2 = r5
    r3 = r4
    call rom_os_task_create
    r4 = r0
    call fn_02005864
    r0 = r4
    sp += 8
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e32b60 */
#ifndef REPLACE_fn_01e32b90

/* tk5_meas_call_09e5c (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e32b90 */
.globl fn_01e32b90
.type fn_01e32b90, @function
fn_01e32b90:
.globl tk5_meas_call_09e5c
.set tk5_meas_call_09e5c, fn_01e32b90
    [--sp] = {rets, r8-r4}
    if (r0 == 0) goto .L_01e32c8e
    r5 = r0 + -4
    r0 = [r5 + 0]
    r1 = 1768423424
    r2 = r0 & r1
    if (r2 != r1) goto fn_01e32ca4
    r4 = r5
    r1 = 2526543871
    r0 &= r1
    [r5 + 0] = r0
    call fn_02005860
    csync
    r2 = [r5 + 0]
    r8 = g_ram_3ab0
    r0 = [r8 + 64]
    r0 += r2
    [r8 + 64] = r0
    r0 = g_ram_3cb8
.L_01e32bd2:
    r6 = r0
    r0 = [r6 + 4]
    if (r0 < r4) goto .L_01e32bd2
    r3 = [r6 + 0]
    r1 = r6 + r3
    if (r1 == r4) goto .L_01e32bf2
    r1 = r5 + 128
    r1 = r1 & 4294967168
    r7 = r4
    r3 = r2
    r4 = r1
    goto .L_01e32c06
.L_01e32bf2:
    r3 += r2
    r1 = r6 & 4294967168
    r7 = r5 & 4294967168
    [r6 + 0] = r3
    if (r7 == r1) goto .L_01e32c04
    r4 = r7
.L_01e32c04:
    r7 = r6
.L_01e32c06:
    r2 += r5
    r5 = r7 + r3
    r1 = r4 + 127
    r1 = r1 & 4294967168
    if ((r4 & 127) == 0) goto .L_01e32c1a
    r4 = r1
.L_01e32c1a:
    r1 = [r8 + 56]
    if (r0 == r1) goto .L_01e32c42
    if (r5 != r0) goto .L_01e32c42
    r1 = [r0 + 0]
    r3 += r1
    [r7 + 0] = r3
    r3 = [r0 + 4]
    r1 += r0
    r1 ^= r0
    r0 = r0 + 128
    [r7 + 4] = r3
    if (r1 > 127) goto .L_01e32c3e
    r0 = r2
.L_01e32c3e:
    r2 = r0
    goto .L_01e32c44
.L_01e32c42:
    [r7 + 4] = r0
.L_01e32c44:
    r0 = r2 & 4294967168
    r2 = r0 - r4
    ifs (r2 < 1) goto .L_01e32c84
    r5 = 0 - r2
    if ((r5 & 127) == 0) goto .L_01e32c5c
    call fn_0200587e
.L_01e32c5c:
    if (r4 == -1) goto .L_01e32c6a
    if ((r4 & 127) == 0) goto .L_01e32c6a
    call fn_0200587e
.L_01e32c6a:
    ifs (r5 < 1) goto .L_01e32c7c
    ifs (r4 < 1) goto .L_01e32c90
    r0 = r4
.L_01e32c74:
    r1 = r5
    call rom_vmalloc_
    goto .L_01e32c84
.L_01e32c7c:
    r0 = r4
    r1 = r2
    call rom_vfree_
.L_01e32c84:
    if (r6 == r7) goto .L_01e32c8a
    [r6 + 4] = r7
.L_01e32c8a:
    call fn_02005864
.L_01e32c8e:
    {pc, r8-r4} = [sp++]
.L_01e32c90:
    if (r4 == 0) goto .L_01e32c9e
    if (r4 != -1) goto .L_01e32c84
    call rom_vmem_end
    r0 += -128
    goto .L_01e32c74
.L_01e32c9e:
    call rom_vmem_start
    goto .L_01e32c74
#endif /* REPLACE_fn_01e32b90 */
#ifndef REPLACE_fn_01e32ca4

/* sub_01e32ca4 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e32ca4 */
.globl fn_01e32ca4
.type fn_01e32ca4, @function
fn_01e32ca4:
    call fn_01e32988
.L_01e32ca6:
    goto .L_01e32ca6
#endif /* REPLACE_fn_01e32ca4 */
#ifndef REPLACE_fn_01e32ca8

/* tk5_boot_magic_hdle_32ca8 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e32ca8 */
.globl fn_01e32ca8
.type fn_01e32ca8, @function
fn_01e32ca8:
.globl tk5_boot_magic_hdle_32ca8
.set tk5_boot_magic_hdle_32ca8, fn_01e32ca8
    [--sp] = {rets, r4}
    r1 = b[r0 + 3] (u)
    r2 = b[r0 + 2] (u)
    r3 = b[r0 + 1] (u)
    r4 = b[r0 + 0] (u)
    r2 <= insert(r1, p:8, l:8)
    r4 <= insert(r3, p:8, l:8)
    r4 <= insert(r2, p:16, l:16)
    r1 = 1162626121
    r0 = 1
    if (r4 == r1) goto .L_01e32ccc
    r0 = 0
.L_01e32ccc:
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e32ca8 */
#ifndef REPLACE_fn_01e32cce

/* sub_01e32cce (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e32cce */
.globl fn_01e32cce
.type fn_01e32cce, @function
fn_01e32cce:
    [--sp] = {rets, r9-r4}
    r4 = 0
    r8 = 1
    r9 = 1827072
    r7 = 0
.L_01e32cdc:
    r0 = r4 & 28
    r5 = r8 << r0
    r0 = uextra(r7, p:3, l:5)
    r6 = r9
    r6 <= insert(r0, p:2, l:5)
    call fn_02005860
    r0 = [r6 + 0]
    r0 = r0 & ~r5
    [r6 + 0] = r0
    call fn_02005864
    r7 += 1
    r4 += 4
    if (r7 != 64) goto .L_01e32cdc
    {pc, r9-r4} = [sp++]
#endif /* REPLACE_fn_01e32cce */
#ifndef REPLACE_fn_01e32d08

/* sub_01e32d08 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e32d08 */
.globl fn_01e32d08
.type fn_01e32d08, @function
fn_01e32d08:
    goto rom_pmalloc_get_unused_pages
#endif /* REPLACE_fn_01e32d08 */
#ifndef REPLACE_fn_01e32d0c

/* sub_01e32d0c (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e32d0c */
.globl fn_01e32d0c
.type fn_01e32d0c, @function
fn_01e32d0c:
    [--sp] = {rets, r7-r4}
    r4 = r1
    .byte 0xc1, 0xff, 0x00, 0xff, 0x00, 0x00 /* exact-enc: r1 = 65280 */
    [r1+r0<<2] = r2
    r1 = r0 << 2
    r5 = r1 & 28
    r1 = 15
    r0 = r0 >> 3
    r6 = 1827072
    r6 <= insert(r0, p:2, l:5)
    r7 = r1 << r5
    call fn_02005860
    r0 = [r6 + 0]
    r0 = r0 & ~r7
    if (r4 < 2) goto .L_01e32d42
    r4 = 2
.L_01e32d42:
    r1 = r4 << 1
    r1 = r1 & 14
    r1 |= 1
    r1 <<= r5
    r0 |= r1
    [r6 + 0] = r0
    call fn_02005864
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e32d0c */
#ifndef REPLACE_fn_01e32d56

/* sub_01e32d56 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e32d56 */
.globl fn_01e32d56
.type fn_01e32d56, @function
fn_01e32d56:
    goto fn_0200587e
#endif /* REPLACE_fn_01e32d56 */
#ifndef REPLACE_fn_01e32d5a

/* sub_01e32d5a (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e32d5a */
.globl fn_01e32d5a
.type fn_01e32d5a, @function
fn_01e32d5a:
    r0 = 0
    rts
#endif /* REPLACE_fn_01e32d5a */
#ifndef REPLACE_fn_01e32d5e

/* sub_01e32d5e (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e32d5e */
.globl fn_01e32d5e
.type fn_01e32d5e, @function
fn_01e32d5e:
    [--sp] = rets
    r2 = (fn_0200582a - 0x02000000)
    r0 = 3
    r1 = 1
    call fn_01e32d0c
    r2 = (fn_0200578c - 0x02000000)
    r0 = 63
    r1 = 0
    call fn_01e32d0c
    r0 = 0
    pc = [sp++]
#endif /* REPLACE_fn_01e32d5e */
#ifndef REPLACE_fn_01e32d7c

/* sub_01e32d7c (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e32d7c */
.globl fn_01e32d7c
.type fn_01e32d7c, @function
fn_01e32d7c:
    r0 = 1827052
    [r0 + 0] = 0
    rts
#endif /* REPLACE_fn_01e32d7c */
#ifndef REPLACE_fn_01e32d88

/* sub_01e32d88 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e32d88 */
.globl fn_01e32d88
.type fn_01e32d88, @function
fn_01e32d88:
    r0 = 1827052
    [r0 + 4] = 0
    r1 = g_ram_560c
    r1 = [r1 + 0]
    r2 = 100
    r1 = r1 / r2 (s)
    [r0 + 8] = r1
    [r0 + 0] = 1
    rts
#endif /* REPLACE_fn_01e32d88 */
#ifndef REPLACE_fn_01e32da8

/* sub_01e32da8 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e32da8 */
.globl fn_01e32da8
.type fn_01e32da8, @function
fn_01e32da8:
    [--sp] = {rets, r4}
    r1 = r0
    call fn_02005784
    r1 = [r1 + 0]
    r4 = r0 + 128
    r0 = r1 & 4294967168
    r1 = r0 - r4
    r0 = r4
    call rom_vmalloc_
    r0 = 90
    b[r4 + 3] = r0
    b[r4 + 2] = r0
    b[r4 + 1] = r0
    b[r4 + 0] = r0
    r0 = ro_01e377f6
    {rets, r4} = [sp++]
    goto rom_xTaskGetHandle
#endif /* REPLACE_fn_01e32da8 */
#ifndef REPLACE_fn_01e32dd8

/* sub_01e32dd8 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e32dd8 */
.globl fn_01e32dd8
.type fn_01e32dd8, @function
fn_01e32dd8:
    [--sp] = {rets, r4}
    sp += -24
    r0 = fn_01e00b90
    [sp+20] = r0
    r0 = fn_01e00b8e
    [sp+16] = r0
    r0 = fn_01e337f2
    [sp+12] = r0
    r0 = 0
    [sp+8] = r0
    r0 = (fn_020057fc - 0x02000000)
    [sp+4] = r0
    r4 = fn_01e32e64
    r0 = fn_01e32b90
    r1 = fn_01e32b3a
    r2 = fn_01e33a20
    r3 = fn_01e33924
    [sp] = r4
    call rom_mask_init
    r0 = g_ram_17a0
    r1 = 1515870810
    [r0 + 12] = r1
    [r0 + 8] = r1
    [r0 + 4] = r1
    [r0 + 0] = r1
    r0 = g_ram_1fb0
    [r0 + 12] = r1
    [r0 + 8] = r1
    [r0 + 4] = r1
    [r0 + 0] = r1
    r0 = g_ram_562c
    r1 = g_ram_33a4
    call rom_os_get_curr_tcb_var
    r2 = (fn_0200578c - 0x02000000)
    r0 = 63
    r1 = 0
    call fn_01e32d0c
    sp += 24
    {pc, r4} = [sp++]
#endif /* REPLACE_fn_01e32dd8 */
#ifndef REPLACE_fn_01e32e64

/* sub_01e32e64 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e32e64 */
.globl fn_01e32e64
.type fn_01e32e64, @function
fn_01e32e64:
    [--sp] = {rets, r15-r4}
    sp += -12
    call fn_02005860
    csync
    r8 = g_ram_38b0
    r0 = b[r8 + 35] (u)
    if (r0 != 0) goto .L_01e337ea
    r9 = g_ram_7020
    r0 = b[r9 + 51] (u)
    if (r0 == 0) goto .L_01e337ea
    r0 = b[r9 + 71] (u)
    r13 = g_ram_3ab0
    if (r0 != 0) goto .L_01e32eac
    r1 = b[r13 + 28] (u)
    r0 = 20
    if (r1 != 0) goto .L_01e32ea0
    r0 = 0
.L_01e32ea0:
    r1 = g_ram_3348
    r1 = b[r1 + 0] (u)
    if (r1 < r0) goto .L_01e337ea
.L_01e32eac:
    call fn_02005860
    csync
    r0 = b[r9 + 71] (u)
    r1 = 1710103
    if (r0 != 1) goto .L_01e32ee2
    r0 = b[r1 + 0] (u)
    r0 |= 1
    b[r1 + 0] = r0
    r0 = b[r9 + 71] (u)
    r1 = b[r9 + 72] (u)
    if (r1 == r0) goto .L_01e32f00
    r0 = [r9 + 804]
    [r9 + 800] = r0
    call fn_01e12c80
    r0 = b[r9 + 71] (u)
.L_01e32ee2:
    if (r0 != 0) goto .L_01e32efc
    call fn_02006c06
    [r9 + 800] = r0
    r0 = b[r9 + 72] (u)
    if (r0 == 0) goto .L_01e32ff2
    r0 = 1
    call fn_01e12d38
    r0 = b[r9 + 71] (u)
.L_01e32efc:
    b[r9 + 72] = r0
.L_01e32f00:
    r0 = r9
    call fn_01e12e3a
    r6 = r0
    r4 = r9 + 12
    r0 = r4
    call fn_01e12e3a
    if (r6 < r0) goto .L_01e32f18
    r6 = r0
.L_01e32f18:
    if (r6 == 0) goto .L_01e337e6
    r0 = 1712008
    r2 = b[r0 + 0] (u)
    r1 = 0
    if ((r2 & 16) == 0) goto .L_01e32f40
    r1 = b[r0 + 0] (u)
    r1 |= 64
    b[r0 + 0] = r1
    r0 = b[r0 + 0] (u)
    r0 = r0 & 15
    r1 = ro_01e38d00
    r1 = [r1+r0<<2]
.L_01e32f40:
    r0 = 1000
    r0 = r1 * r0
    r0 = r0 >> 1
    r2 = r0
    if (r6 > r0) goto .L_01e32f50
    r2 = r6
.L_01e32f50:
    if (r0 != 0) goto .L_01e32f54
    r2 = r6
.L_01e32f54:
    call fn_01e12e78
    if (r0 == 0) goto .L_01e32f62
    call fn_01e12e86
    call fn_0200587e
.L_01e32f62:
    r0 = [r9 + 0]
    r5 = 1712081
    if (r0 == r9) goto .L_01e32f94
    r0 = b[r5 + 1] (u)
    if ((r0 & 32) == 0) goto .L_01e32f7a
    call fn_01e12e86
.L_01e32f7a:
    r0 = r2
    call fn_01e12e9c
    if (r0 == 0) goto .L_01e337e6
    r0 = b[r5 + 1] (u)
    if ((r0 & 32) == 0) goto .L_01e32f8e
    call fn_01e12e86
.L_01e32f8e:
    call fn_01e12f1a
    goto .L_01e32fb2
.L_01e32f94:
    r0 = r2
    call fn_01e12e9c
    if (r0 == 0) goto .L_01e337e6
    call fn_01e12f1a
    r15 = -2
    if (r0 == -2) goto .L_01e32fb4
    r1 = 1981952
    [r1 + 0] |= 32
.L_01e32fb2:
    r15 = r0
.L_01e32fb4:
    r0 = r9
    r1 = r15
    call fn_01e12f36
    r0 = r4
    r1 = r15
    call fn_01e12f36
    r6 = ro_01e35f40
    r7 = ro_01e35ebc
    r5 = 0
    if (r7 >= r6) goto .L_01e32ffc
.L_01e32fd6:
    r0 = [r7 + 4]
    if (r0 == 0) goto .L_01e32fea
    call r0
    if (r0 == 0) goto .L_01e32fea
    r0 = [r7 + 4]
    call r0
    if (r0 == 1) goto .L_01e32ffa
    r0 = [r7 + 4]
    call r0
.L_01e32fea:
    r7 += 12
    if (r7 < r6) goto .L_01e32fd6
    goto .L_01e32ffc
.L_01e32ff2:
    r0 = 0
    call fn_01e12d38
    goto .L_01e32f00
.L_01e32ffa:
    r5 = 1
.L_01e32ffc:
    [r9 + 28] = r5
    r0 = 0
    call fn_01e12b6c
    r0 = b[r9 + 71] (u)
    r5 = 1966088
    [sp+8] = r4
    if (r0 != 0) goto .L_01e3327c
    r0 = g_ram_55d4
    r0 = b[r0 + 0] (u)
    if (r0 == 0) goto .L_01e3327c
    r0 = r5 + 6424
    r1 = r0
    r8 = [r1 + 0]
    r0 = [r1 + 0]
    r0 = r0 & 4294967267
    r0 |= 8
    [r1 + 0] = r0
    r0 = [r5 + 12]
    r0 = r0 & 536870911
    .short 0xfd00, 0x0c80 /* exact-enc: r0 = r0 | 2147483648 */
    [r5 + 12] = r0
    [r1 + 4] |= 2048
    [r1 + 0] |= 1073741824
    r0 = [r1 + 4]
    r0 = r0 & 4294967288
    r0 = r0 | 3
    [r1 + 4] = r0
    r0 = g_ram_55dc
    r0 = b[r0 + 0] (u)
    r10 = r0 << 12
    r2 = 15
    r5 = 0
    r4 = 3
    r0 = 24
    r7 = r10 / r0 (u)
    r13 = 0
    r14 = 0
    r11 = 0
    r12 = 0
.L_01e33076:
    r0 = 1972512
    r1 = r0
    r0 = [r1 + 4]
    r6 = r2.b0 (u)
    r0 <= insert(r6, p:4, l:5)
    [r1 + 4] = r0
    call fn_01e12f70
    r0 = 1970436
    r0 = [r0 + 0]
    r1 = 3 - r5
    if ((r1 & 255) == 0) goto .L_01e330ae
    r1 = 1
    r3 = r4
.L_01e330a2:
    r3 += -1
    r1 = r1 << 1
    if ((r3 & 255) != 0) goto .L_01e330a2
    goto .L_01e330b0
.L_01e330ae:
    r1 = 1
.L_01e330b0:
    if (r0 <= r7) goto .L_01e330bc
    r1 += r6
    r12 = r0
    r14 = r2
    goto .L_01e330c2
.L_01e330bc:
    r1 = r6 - r1
    r11 = r0
    r13 = r2
.L_01e330c2:
    r5 += 1
    r4 += -1
    r2 = r1
    if (r5 != 5) goto .L_01e33076
    r0 = r12 - r7
    r1 = r7 - r11
    if (r1 < r0) goto .L_01e330da
    r13 = r14
.L_01e330da:
    r0 = 1972512
    r1 = r0
    r0 = [r1 + 4]
    r0 <= insert(r13, p:4, l:5)
    [r1 + 4] = r0
    r5 = 3
    r2 = 0
    r3 = 1
.L_01e330f0:
    r0 = 1972512
    r4 = r0
    r0 = [r4 + 4]
    r0 = r0 >> 3
    r1 = r5
    r1 <= insert(r0, p:3, l:29)
    [r4 + 4] = r1
    call fn_01e12f70
    r0 = 1970436
    r0 = [r0 + 0]
    r4 = 1 - r2
    r1 = 1
    if ((r4 & 255) == 0) goto .L_01e33128
    r4 = r3
.L_01e3311e:
    r4 += -1
    r1 = r1 << 1
    if ((r4 & 255) != 0) goto .L_01e3311e
.L_01e33128:
    r4 = r5.b0 (u)
    r5 = 0 - r1
    if (r0 > r7) goto .L_01e33134
    r5 = r1
.L_01e33134:
    r5 += r4
    r2 += 1
    r3 += -1
    if (r2 != 3) goto .L_01e330f0
    r0 = 1972512
    r2 = r0
    r0 = [r2 + 4]
    r0 &= 4294965247
    [r2 + 4] = r0
    r0 = [r2 + 0]
    r0 &= 3221225471
    [r2 + 0] = r0
    r0 = [r2 + 0]
    r1 = r8 >> 2
    r0 <= insert(r1, p:2, l:3)
    [r2 + 0] = r0
    r0 = [r2 + 0]
    [sp+4] = r0
    r0 = [r2 + 0]
    r0 = r0 & 4294967267
    r0 |= 8
    [r2 + 0] = r0
    r0 = [r2 + 4]
    r0 = [r2 + 4]
    r1 = 1966088
    r3 = r1
    r1 = [r3 + 12]
    r1 = r1 & 536870911
    .short 0xfd01, 0x1c80 /* exact-enc: r1 = r1 | 2147483648 */
    [r3 + 12] = r1
    [r2 + 4] |= 2048
    [r2 + 0] |= 1073741824
    r0 = r0 & 7
    r1 = r0
    if (r0 > 2) goto .L_01e33198
    r1 = 2
.L_01e33198:
    r7 = 5
    if (r0 > 5) goto .L_01e331a0
    r7 = r1
.L_01e331a0:
    r0 = 24
    r5 = r10 / r0 (u)
    r2 = r5 + -5
    r3 = r5 + 5
    r4 = -1
    r11 = 255
    r8 = 0
    r10 = ro_01e38ca2
    r12 = 0
    r13 = 255
.L_01e331bc:
    r0 = b[r12+r10] (u)
    r1 = 1972512
    r6 = r1
    r1 = [r6 + 4]
    r0 += r7
    r1 <= insert(r0, p:0, l:3)
    [r6 + 4] = r1
    call fn_01e12f70
    r0 = 1970436
    r0 = [r0 + 0]
    r1 = r0 - r5
    r6 = r1 >>> 31
    r1 += r6
    r1 ^= r6
    r1 = r1.b0 (u)
    if (r4 <= r1) goto .L_01e331f4
    r4 = b[r12+r10] (u)
    r14 = r4 + r7
    r4 = r1
.L_01e331f4:
    if (r0 >= r3) goto .L_01e3320e
    if (r0 <= r2) goto .L_01e3320e
    r1 = r13.b0 (u)
    r0 = r8
    if (r1 == 255) goto .L_01e3320a
    r0 = r13
.L_01e3320a:
    r13 = r0
    r11 = r8
.L_01e3320e:
    r12 += 1
    r8 += 1
    if (r12 != 5) goto .L_01e331bc
    r5 = 1966088
    if (r4 >= 5) goto .L_01e3323a
    r0 = r13.b0 (u)
    r1 = r11.b0 (u)
    r1 = r1 - r0
    r2 = 2
    r1 = r1 / r2 (s)
    r0 += r1
    r0 = r0.b0 (u)
    r0 = b[r0+r10] (u)
    r14 = r0 + r7
.L_01e3323a:
    r0 = r5 + 6424
    r2 = r0
    r0 = [r2 + 4]
    r0 = r0 >> 3
    r14 <= insert(r0, p:3, l:29)
    [r2 + 4] = r14
    call fn_01e12f70
    r0 = r5 + 4348
    r0 = [r0 + 0]
    r0 = [r2 + 4]
    r0 &= 4294965247
    [r2 + 4] = r0
    r0 = [r2 + 0]
    r0 &= 3221225471
    [r2 + 0] = r0
    r0 = [r2 + 0]
    r1 = [sp+4]
    r1 = r1 >> 2
    r0 <= insert(r1, p:2, l:3)
    [r2 + 0] = r0
    r4 = g_ram_38b0
    r8 = r4
    r13 = g_ram_3ab0
.L_01e3327c:
    r1 = [r9 + 816]
    if (r1 == 0) goto .L_01e33286
    r0 = 1
    call r1
.L_01e33286:
    r0 = 0
    r14 = 493120
    r1 = 0
.L_01e33290:
    r2 = [r1+r14<<2]
    r3 = r1 + r9
    [r3 + 80] = r2
    [r1+r14<<2] = r0
    r1 += 4
    if (r1 != 32) goto .L_01e33290
    r0 = r5 + 6424
    r1 = r0
    r0 = [r1 + 0]
    [r9 + 112] = r0
    r0 = [r1 + 4]
    [r9 + 116] = r0
    r0 = 0
    r11 = r14 + 10
    r1 = 0
.L_01e332be:
    r2 = [r1+r11<<2]
    r3 = r1 + r9
    [r3 + 120] = r2
    [r1+r11<<2] = r0
    r1 += 4
    if (r1 != 80) goto .L_01e332be
    r10 = r11 + 3958
    r1 = 0
.L_01e332d8:
    r2 = [r1+r10<<2]
    r3 = r1 + r9
    [r3 + 200] = r2
    [r1+r10<<2] = r0
    r1 += 4
    if (r1 != 228) goto .L_01e332d8
    r12 = r10 + -64
    r1 = 0
.L_01e332f6:
    r2 = [r1+r12<<2]
    r3 = r1 + r9
    [r3 + 428] = r2
    [r1+r12<<2] = r0
    r1 += 4
    if (r1 != 120) goto .L_01e332f6
    r2 = r5 + 20480
    r1 = [r2 + 0]
    r0 = r9 + 548
    [r0 + 0] = r1
    r1 = [r2 + 4]
    [r0 + 4] = r1
    r1 = [r2 + 24]
    [r0 + 8] = r1
    r1 = [r2 + 8]
    [r0 + 12] = r1
    r1 = [r2 + 12]
    [r0 + 16] = r1
    r2 = r2 + 256
    r1 = [r2 + 0]
    [r0 + 20] = r1
    r1 = [r2 + 4]
    [r0 + 24] = r1
    r1 = [r2 + 24]
    [r0 + 28] = r1
    r1 = [r2 + 8]
    [r0 + 32] = r1
    r1 = [r2 + 12]
    [r0 + 36] = r1
    r2 = r2 + 760
    r1 = [r2 + 0]
    [r0 + 40] = r1
    r3 = r2 + -15360
    r1 = [r3 + 0]
    [r0 + 44] = r1
    r1 = [r3 + 4]
    [r0 + 48] = r1
    r1 = [r2 + 36]
    [r0 + 52] = r1
    r2 = r2 + 1536
    r1 = [r2 + 0]
    [r0 + 56] = r1
    r1 = [r2 + 4]
    [r0 + 60] = r1
    r2 = r2 + -10496
    r1 = [r2 + 0]
    [r0 + 64] = r1
    r6 = 0
    [r2 + 0] = r6
    r4 = 1710229
    r1 = b[r4 + 5] (u)
    r1 = uextra(r1, p:4, l:1)
    [r0 + 68] = r1
    r1 = b[r4 + 5] (u)
    r1 &= 4294967279
    b[r4 + 5] = r1
    r1 = b[r4 + 2] (u)
    r1 = r1 & 1
    [r0 + 72] = r1
    r0 = b[r4 + 2] (u)
    r0 |= 1
    b[r4 + 2] = r0
    r1 = [r9 + 816]
    if (r1 == 0) goto .L_01e3339c
    r0 = 2
    call r1
.L_01e3339c:
    r0 = [r9 + 28]
    if (r0 != 1) goto .L_01e333ac
    r0 = b[r9 + 56] (u)
    r6 = r0 & 1
.L_01e333ac:
    [r5 + 4] |= 1
    r0 = [r5 + 8]
    r0 = r0 & 4294965503
    r0 = r0 | 768
    [r5 + 8] = r0
    csync
    r0 = [r5 + 0]
    [r13 + 0] = r0
    r0 = 0
    [r5 + 0] = r0
    r0 = [r9 + 28]
    r2 = b[r9 + 71] (u)
    if (r0 == 1) goto .L_01e333d8
    if (r2 != 1) goto .L_01e33482
.L_01e333d8:
    [sp] = r2
    [sp+4] = r6
    r1 = 1
    if (r0 == 1) goto .L_01e333e4
    r1 = 0
.L_01e333e4:
    r0 = r5 + 6424
    r2 = r0
    r0 = [r2 + 0]
    r3 = [r2 + 0]
    r4 = [r2 + 0]
    r1 = r1 << 25
    r2 = uextra(r0, p:6, l:5)
    r3 = uextra(r3, p:11, l:4)
    r5 = uextra(r4, p:15, l:4)
    r13 = 1984
    r7 = 419954689
.L_01e33408:
    r4 = 1
    r0 = 1
    if (r2 > 3) goto .L_01e33412
    r0 = 0
.L_01e33412:
    r2 = r2 - r0
    r0 = r2 << 6
    r0 = r0 & r13
    r0 |= r1
    r8 = 1
    if (r3 > 3) goto .L_01e33424
    r8 = 0
.L_01e33424:
    r3 = r3 - r8
    r6 = r3 << 11
    r6 = r6 & 30720
    r0 |= r6
    if (r5 > 3) goto .L_01e33436
    r4 = 0
.L_01e33436:
    r5 = r5 - r4
    r4 = r5 << 15
    r4 = r4 & 491520
    r0 |= r4
    r0 |= r7
    r4 = 1972512
    [r4 + 0] = r0
    if (r2 != 3) goto .L_01e33408
    if (r3 != 3) goto .L_01e33408
    if (r5 != 3) goto .L_01e33408
    r0 = 1
    r4 = g_ram_38b0
    r8 = r4
    r6 = [sp+4]
    r2 = [sp]
    if (r2 == 1) goto .L_01e3346a
    r0 = 0
.L_01e3346a:
    r1 = 169203
    r1 <= insert(r0, p:14, l:1)
    r0 = 1972512
    [r0 + 4] = r1
    r4 = 1710229
.L_01e33482:
    if (r6 != 0) goto .L_01e334a2
    r0 = 1984256
    r1 = [r0 + 0]
    r1 = r1 & 4294967292
    [r0 + 0] = r1
    if (r2 == 1) goto .L_01e334a2
    r0 = r0 + -11744
    r1 = r0
    r0 = [r1 + 0]
    r0 &= 4294967294
    [r1 + 0] = r0
.L_01e334a2:
    r0 = b[r4 + 0] (u)
    r1 = b[r9 + 812] (u)
    r0 = r0 & 199
    r1 = r1 << 3
    r1 = r1 & 56
    r0 |= r1
    b[r4 + 0] = r0
    r1 = r4 + -2280
    r0 = b[r1 + 0] (u)
    b[r8 + 26] = r0
    call fn_01e12fb6
    if (r0 == 0) goto .L_01e334cc
    r0 = b[r1 + 0] (u)
    r0 += 4
    b[r1 + 0] = r0
.L_01e334cc:
    call fn_02006d02
    r2 = [r9 + 80]
    r0 = 0
.L_01e334d6:
    [r0+r14<<2] = r2
    r1 = r0 + r9
    r2 = [r1 + 84]
    r0 += 4
    if (r0 != 32) goto .L_01e334d6
    r14 = uextra(r2, p:15, l:4)
    r1 = uextra(r2, p:11, l:4)
    r0 = 1972512
    r3 = r0
    r0 = [r3 + 0]
    r4 = [r3 + 0]
    r6 = [r3 + 0]
    r3 = uextra(r2, p:6, l:5)
    r7 = uextra(r0, p:6, l:5)
    r5 = uextra(r4, p:11, l:4)
    r6 = uextra(r6, p:15, l:4)
    r8 = 1984
    r13 = 4294443071
.L_01e33516:
    r4 = 1
    r0 = 1
    if (r3 > r7) goto .L_01e33520
    r0 = 0
.L_01e33520:
    r7 += r0
    r0 = r7 << 6
    r0 = r0 & r8
    r2 = r2 & r13
    r2 |= r0
    r0 = 1
    if (r1 > r5) goto .L_01e33536
    r0 = 0
.L_01e33536:
    r5 += r0
    r0 = r5 << 11
    r0 = r0 & 30720
    r2 |= r0
    if (r14 > r6) goto .L_01e33546
    r4 = 0
.L_01e33546:
    r6 += r4
    r0 = r6 << 15
    r0 = r0 & 491520
    r2 |= r0
    r0 = 1972512
    [r0 + 0] = r2
    if (r7 != r3) goto .L_01e33516
    if (r5 != r1) goto .L_01e33516
    if (r6 != r14) goto .L_01e33516
    r0 = [r9 + 116]
    r1 = 1972512
    [r1 + 4] = r0
    r0 = 0
.L_01e33572:
    r1 = r0 + r9
    r1 = [r1 + 120]
    [r0+r11<<2] = r1
    r0 += 4
    if (r0 != 80) goto .L_01e33572
    r0 = 0
    r7 = 1710103
    r3 = r7 + 126
.L_01e3358e:
    r1 = r0 + r9
    r1 = [r1 + 200]
    [r0+r10<<2] = r1
    r0 += 4
    if (r0 != 228) goto .L_01e3358e
    r0 = [r9 + 428]
    r1 = 0
.L_01e335a8:
    [r1+r12<<2] = r0
    r0 = r1 + r9
    r0 = [r0 + 432]
    r1 += 4
    if (r1 != 120) goto .L_01e335a8
    r1 = 1986568
    r2 = r1
    [r2 + 0] = r0
    r0 = r9 + 552
    r1 = [r0 + 0]
    [r2 + 4] = r1
    r1 = [r0 + 4]
    [r2 + 24] = r1
    r1 = [r0 + 8]
    [r2 + 8] = r1
    r1 = [r0 + 12]
    [r2 + 12] = r1
    r1 = [r0 + 16]
    r2 = 1986824
    [r2 + 0] = r1
    r1 = [r0 + 20]
    [r2 + 4] = r1
    r1 = [r0 + 24]
    [r2 + 24] = r1
    r1 = [r0 + 28]
    [r2 + 8] = r1
    r1 = [r0 + 32]
    [r2 + 12] = r1
    r1 = [r0 + 36]
    r2 = r2 + 760
    [r2 + 0] = r1
    r1 = [r0 + 40]
    r4 = r2 + -15360
    [r4 + 0] = r1
    r1 = [r0 + 44]
    [r4 + 4] = r1
    r1 = [r0 + 48]
    [r2 + 36] = r1
    r1 = [r0 + 52]
    r2 = r2 + 1536
    [r2 + 0] = r1
    r1 = [r0 + 56]
    [r2 + 4] = r1
    r1 = [r0 + 60]
    r2 = r2 + -10496
    [r2 + 0] = r1
    [r2 + 0] |= 64
    r1 = b[r3 + 5] (u)
    r2 = [r0 + 64]
    r1 &= 4294967279
    r2 = r2 << 4
    r2 = r2 & 16
    r1 |= r2
    b[r3 + 5] = r1
    r1 = b[r3 + 2] (u)
    r0 = [r0 + 68]
    r1 &= 4294967294
    r0 = r0 & 1
    r0 |= r1
    b[r3 + 2] = r0
    r1 = [r9 + 820]
    r8 = [sp+8]
    r5 = r3 + 1852
    if (r1 == 0) goto .L_01e33652
    r0 = r15
    call r1
.L_01e33652:
    r0 = 1
    call fn_01e12b6c
    r0 = b[r9 + 49] (u)
    if (r0 == 0) goto .L_01e3366c
    call fn_01e12e86
    r0 = b[r9 + 49] (u)
    if (r0 == 0) goto .L_01e3366c
    call fn_0200587e
.L_01e3366c:
    r1 = [r9 + 0]
    call fn_01e12e78
    if (r1 == r9) goto .L_01e33788
    if (r0 == 0) goto .L_01e33730
    r0 = b[r5 + 3] (u)
    r3 = b[r5 + 4] (u)
    r2 = b[r5 + 5] (u)
    r1 = b[r5 + 6] (u)
    r4 = b[r5 + 2] (u)
    r4 |= 64
    b[r5 + 2] = r4
    nop
    nop
.L_01e3368c:
    r4 = b[r7 + 1980] (s)
    ifs (r4 > -1) goto .L_01e3368c
    r0 <= insert(r3, p:8, l:8)
    r0 <= insert(r2, p:16, l:8)
    r2 = b[r5 + 11] (u)
    r3 = b[r5 + 12] (u)
    r4 = b[r5 + 13] (u)
    r6 = b[r5 + 14] (u)
    r0 <= insert(r1, p:24, l:8)
    r2 <= insert(r3, p:8, l:8)
    r2 <= insert(r4, p:16, l:8)
    r2 <= insert(r6, p:24, l:8)
    r0 = r0 - r2
    r2 = 1000000
    r1 = 0
    r3 = 0
    call fn_01e2b926
    r2 = [r9 + 800]
    r3 = 0
    call fn_01e2baae
    r1 = [r9 + 36]
    r1 = r1 + 300
    if (r1 >= r0) goto .L_01e33730
    call fn_01e12fba
    r0 = r0 + 600
    call fn_01e12fe8
    r6 = r0
    r0 = 300
    call fn_01e12fe8
    r0 = r6 - r0
    r1 = r0 >> 24
    b[r5 + 10] = r1
    r1 = r0 >> 16
    b[r5 + 9] = r1
    r1 = r0 >> 8
    b[r5 + 8] = r1
    b[r5 + 7] = r0
    r0 = r6 >> 24
    b[r5 + 6] = r0
    r0 = r6 >> 16
    b[r5 + 5] = r0
    r0 = r6 >> 8
    b[r5 + 4] = r0
    b[r5 + 3] = r6
    call fn_01e12f1a
    r1 = b[r5 + 1] (u)
    r2 = b[r5 + 1] (u)
    r15 = r0
    r0 = r1 & 32
    r1 = r2 & 4294967168
    r0 |= r1
    b[r9 + 49] = r0
    if ((r0 & 160) == 0) goto .L_01e33730
    call fn_01e12e86
.L_01e33730:
    r4 = 0
.L_01e33732:
    r0 = b[r5 + 1] (u)
    if ((r0 & 32) == 0) goto .L_01e3377e
    r0 = b[r5 + 1] (u)
    r0 |= 16
    b[r5 + 1] = r0
    b[r9 + 48] = r4
    r6 = [r9 + 0]
    if (r6 == r9) goto .L_01e33764
.L_01e3374a:
    r0 = r6
    r1 = [r0 + 12]
    r6 = [r0 + 0]
    if (r1 == 0) goto .L_01e3375c
    r2 = [r1 + 16]
    if (r2 == 0) goto .L_01e3375c
    r0 = [r0 + 8]
    r1 = r15
    call r2
.L_01e3375c:
    if (r6 != r9) goto .L_01e3374a
    r6 = [r9 + 0]
.L_01e33764:
    if (r6 == r9) goto .L_01e3377e
.L_01e33768:
    r0 = r6
    r1 = [r0 + 12]
    r6 = [r0 + 0]
    if (r1 == 0) goto .L_01e3377a
    r2 = [r1 + 20]
    if (r2 == 0) goto .L_01e3377a
    r0 = [r0 + 8]
    r1 = r15
    call r2
.L_01e3377a:
    if (r6 != r9) goto .L_01e33768
.L_01e3377e:
    r0 = b[r7 + 1979] (s)
    ifs (r0 >= 0) goto .L_01e33732
    goto .L_01e3379c
.L_01e33788:
    if (r0 == 0) goto .L_01e33790
    call fn_01e12fba
    r15 = r0
.L_01e33790:
    r0 = b[r5 + 0] (u)
    r0 &= 4294967294
    b[r5 + 0] = r0
    r0 = b[r5 + 1] (u)
    r0 |= 16
    b[r5 + 1] = r0
.L_01e3379c:
    r0 = b[r5 + 1] (u)
    r0 |= 64
    b[r5 + 1] = r0
    r0 = 0
    b[r9 + 48] = r0
    r0 = [r9 + 12]
    if (r0 == r8) goto .L_01e337c4
.L_01e337b0:
    r1 = [r0 + 12]
    r4 = [r0 + 0]
    if (r1 == 0) goto .L_01e337be
    r0 = [r0 + 8]
    r2 = [r1 + 16]
    r1 = r15
    call r2
.L_01e337be:
    r0 = r4
    if (r4 != r8) goto .L_01e337b0
.L_01e337c4:
    r0 = b[r7 + 0] (u)
    r0 &= 4294967294
    b[r7 + 0] = r0
    r0 = r5 + 32
    goto .L_01e337d2
.L_01e337d0:
    idle
.L_01e337d2:
    r1 = b[r0 + 3] (u)
    if ((r1 & 8) == 0) goto .L_01e337d0
    r1 = 8
    b[r0 + 2] = r1
    r1 = g_ram_38b0
    r1 = b[r1 + 27] (u)
    b[r0 + 0] = r1
.L_01e337e6:
    call fn_02005864
.L_01e337ea:
    call fn_02005864
    sp += 12
    {pc, r15-r4} = [sp++]
#endif /* REPLACE_fn_01e32e64 */
#ifndef REPLACE_fn_01e337f2

/* sub_01e337f2 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e337f2 */
.globl fn_01e337f2
.type fn_01e337f2, @function
fn_01e337f2:
    [--sp] = rets
    call fn_01e1302e
    idle
    pc = [sp++]
#endif /* REPLACE_fn_01e337f2 */
#ifndef REPLACE_fn_01e337fc

/* sub_01e337fc (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e337fc */
.globl fn_01e337fc
.type fn_01e337fc, @function
fn_01e337fc:
    [--sp] = {rets, r6-r4}
    r4 = ro_01e35f40
    r5 = ro_01e35ebc
    if (r5 >= r4) goto .L_01e33828
    r6 = 1
.L_01e33810:
    r0 = [r5 + 8]
    if (r0 == 0) goto .L_01e3381c
    call r0
    r0 = [r5 + 8]
    call r0
    r6 &= r0
.L_01e3381c:
    r5 += 12
    if (r5 < r4) goto .L_01e33810
    if ((r6 & 255) == 0) goto fn_01e3387c
.L_01e33828:
    call rom_eTaskConfirmSleepModeStatus
    r4 = r0
    call rom_prvGetExpectedIdleTime
    if (r4 == 0) goto .L_01e33840
    if (r4 != 2) goto .L_01e33844
    call fn_01e1303c
    r4 = -2
    goto .L_01e3384a
.L_01e33840:
    r4 = 0
    goto .L_01e3384a
.L_01e33844:
    r1 = 10000
    r4 = r0 * r1
.L_01e3384a:
    r0 = 1827056
    r0 = [r0 + 0]
    r5 = g_ram_3ab0
    [r5 + 52] = r0
    r2 = 1000000
    r1 = 0
    r3 = 0
    call fn_01e2b926
    r2 = g_ram_560c
    r2 = [r2 + 0]
    r3 = 0
    call fn_01e2baae
    [r5 + 48] = r0
    r0 = r4 - r0
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e337fc */
#ifndef REPLACE_fn_01e3387c

/* sub_01e3387c (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e3387c */
.globl fn_01e3387c
.type fn_01e3387c, @function
fn_01e3387c:
    r0 = 0
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e3387c */
#ifndef REPLACE_fn_01e33880

/* sub_01e33880 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e33880 */
.globl fn_01e33880
.type fn_01e33880, @function
fn_01e33880:
    r0 = g_ram_38b0
    r1 = 1
    b[r0 + 35] = r1
    r0 = 1827052
    [r0 + 0] = 64
    rts
#endif /* REPLACE_fn_01e33880 */
#ifndef REPLACE_fn_01e33898

/* sub_01e33898 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e33898 */
.globl fn_01e33898
.type fn_01e33898, @function
fn_01e33898:
    [--sp] = {rets, r8-r4}
    r4 = r1
    r8 = g_ram_3ab0
    r7 = g_ram_560c
    if (r4 != -2) goto .L_01e338b4
    r0 = [r8 + 48]
    r4 = [r7 + 0]
    goto .L_01e338ee
.L_01e338b4:
    r6 = 10000
    r5 = r4 / r6 (u)
    r0 = r5
    call rom_vTaskStepTick
    r0 = g_ram_0a74
    r1 = [r0 + 0]
    r1 += r5
    [r0 + 0] = r1
    r2 = r4 % r6 (u)
    r4 = [r7 + 0]
    r1 = r4 >>> 31
    r3 = 0
    r0 = r4
    call fn_01e2b926
    r2 = 1000000
    r3 = 0
    call fn_01e2baae
    [r8 + 48] = r0
.L_01e338ee:
    r1 = [r8 + 52]
    r0 += r1
    r1 = 100
    r1 = r4 / r1 (s)
    r2 = r1 + -2
    r1 += -1
    if (r0 < r1) goto .L_01e33906
    r0 = r2
.L_01e33906:
    r2 = 1827052
    [r2 + 4] = r0
    [r2 + 8] = r1
    [r2 + 0] = 65
    r0 = g_ram_38b0
    r1 = 0
    b[r0 + 35] = r1
    {pc, r8-r4} = [sp++]
#endif /* REPLACE_fn_01e33898 */
#ifndef REPLACE_fn_01e33922

/* sub_01e33922 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e33922 */
.globl fn_01e33922
.type fn_01e33922, @function
fn_01e33922:
    rts
#endif /* REPLACE_fn_01e33922 */
#ifndef REPLACE_fn_01e33924

/* sub_01e33924 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e33924 */
.globl fn_01e33924
.type fn_01e33924, @function
fn_01e33924:
    [--sp] = {rets, r11-r4}
    r8 = r0
    call fn_02005860
    csync
    r9 = r8 >> 7
    r0 = r9.l (u)
    r10 = g_ram_46f0
    r5 = h[r10 + 274] (u)
    r1 = h[r10 + 272] (u)
    r4 = 0
    r11 = 1
    r7 = 65504
.L_01e3394e:
    r3 = r1.l (u)
    if (r3 >= r5) goto .L_01e3397c
    r3 = r1 & r7
    r3 = r3 >> 3
    r3 += r10
    r2 = [r3 + 200]
    r3 = r1 & 31
    r6 = r11 << r3
    r3 = r4 + 1
    r4 = 0
    if ((r2 & r6) == 0) goto .L_01e33972
    r4 = r3
.L_01e33972:
    r2 = r4.l (u)
    r1 += 1
    if (r2 < r0) goto .L_01e3394e
    goto .L_01e33982
.L_01e3397c:
    call fn_0200587e
    r1 = 0
.L_01e33982:
    r5 = r1.l (u)
    r9 = r5 - r9
    r6 = r9.l (u)
    if (r6 >= r5) goto .L_01e339be
    r4 = 1
.L_01e33992:
    r0 = uextra(r6, p:5, l:11)
    r0 = r0 << 2
    r0 += r10
    r7 = r0 + 200
    r0 = [r7 + 0]
    r1 = r6 & 31
    r3 = r4 << r1
    if ((r0 & r3) != 0) goto .L_01e339b2
    call fn_0200587e
    r0 = [r7 + 0]
.L_01e339b2:
    r0 = r0 & ~r3
    r6 += 1
    [r7 + 0] = r0
    if (r5 != r6) goto .L_01e33992
.L_01e339be:
    r0 = r10 + 280
    r1 = 0
.L_01e339c4:
    r2 = [r0 + 0]
    if (r2 == 0) goto .L_01e339e8
    r1 += 1
    r0 += 8
    if (r1 <= 14) goto .L_01e339c4
    r0 = r9 << 7
    r1 = 8388480
    r3 = r0 & r1
    call fn_0200587e
    r1 = [r10 + 260]
    goto .L_01e33a0a
.L_01e339e8:
    r1 = [r10 + 260]
    r2 = r9 << 7
    r3 = 8388480
    r3 &= r2
    r2 = r1 + r3
    [r0 + 0] = r2
    [r0 + 4] = r8
    r0 = b[r10 + 400] (u)
    r0 += 1
    b[r10 + 400] = r0
.L_01e33a0a:
    r5 = r1 + r3
    r0 = r5 + r8
    r0 += -128
    r1 = 128
    call rom_vmalloc_
    call fn_02005864
    r0 = r5
    {pc, r11-r4} = [sp++]
#endif /* REPLACE_fn_01e33924 */
#ifndef REPLACE_fn_01e33a20

/* sub_01e33a20 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e33a20 */
.globl fn_01e33a20
.type fn_01e33a20, @function
fn_01e33a20:
    [--sp] = {rets, r10-r4}
    r4 = r0
    call fn_02005860
    csync
    r0 = 0
    r2 = g_ram_46f0
    r1 = 0
    r3 = 0
.L_01e33a36:
    r5 = r1 + r2
    r6 = [r5 + 280]
    if (r6 != r4) goto .L_01e33a58
    r3 = [r5 + 284]
    [r5 + 280] = r0
    [r5 + 284] = r0
    r5 = b[r2 + 400] (u)
    r5 += -1
    b[r2 + 400] = r5
    r3 = r3 >> 7
.L_01e33a58:
    r1 += 8
    if (r1 != 120) goto .L_01e33a36
    r0 = [r2 + 260]
    r0 = r4 - r0
    r5 = uextra(r0, p:7, l:9)
    r8 = r3.l (u)
    r6 = r5 + r8
    if (r5 >= r6) goto .L_01e33aa8
    r9 = 1
    r10 = 65504
    r0 = r5
.L_01e33a7c:
    r1 = r5 & r10
    r1 = r1 >> 3
    r1 += r2
    r7 = r1 + 200
    r1 = [r7 + 0]
    r0 = r0 & 31
    r3 = r9 << r0
    if ((r1 & r3) == 0) goto .L_01e33a9c
    call fn_0200587e
    r1 = [r7 + 0]
.L_01e33a9c:
    r1 |= r3
    r5 += 1
    r0 = r5.l (u)
    [r7 + 0] = r1
    if (r0 < r6) goto .L_01e33a7c
.L_01e33aa8:
    r1 = r8 << 7
    r0 = r4
    call rom_vfree_
    {rets, r10-r4} = [sp++]
    goto fn_02005864
#endif /* REPLACE_fn_01e33a20 */
#ifndef REPLACE_fn_01e33ab8

/* sub_01e33ab8 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e33ab8 */
.globl fn_01e33ab8
.type fn_01e33ab8, @function
fn_01e33ab8:
    [--sp] = rets
    r2 = (fn_0200582a - 0x02000000)
    r0 = 3
    r1 = 1
    call fn_01e32d0c
    r0 = 1827052
    [r0 + 4] = 0
    r1 = g_ram_560c
    r1 = [r1 + 0]
    r2 = 100
    r1 = r1 / r2 (s)
    r1 += -1
    [r0 + 8] = r1
    [r0 + 0] = 65
    pc = [sp++]
#endif /* REPLACE_fn_01e33ab8 */
#ifndef REPLACE_fn_01e33aea

/* sub_01e33aea (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e33aea */
.globl fn_01e33aea
.type fn_01e33aea, @function
fn_01e33aea:
    [--sp] = rets
    r0 = ro_01e39128
    call fn_01e1351a
    r1 = g_ram_33a8
    [r1 + 0] = r0
    pc = [sp++]
#endif /* REPLACE_fn_01e33aea */
#ifndef REPLACE_fn_01e33b00

/* sub_01e33b00 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e33b00 */
.globl fn_01e33b00
.type fn_01e33b00, @function
fn_01e33b00:
    r3 = 0
    [r0 + 24] = r3
    [r0 + 20] = r3
    [r0 + 0] = r1
    [r0 + 8] = r1
    [r0 + 12] = r1
    [r0 + 16] = r1
    r1 += r2
    [r0 + 4] = r1
    [r0 + 28] = r2
    [r0 + 32] = r3
    rts
#endif /* REPLACE_fn_01e33b00 */
#ifndef REPLACE_fn_01e33b18

/* sub_01e33b18 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e33b18 */
.globl fn_01e33b18
.type fn_01e33b18, @function
fn_01e33b18:
    [--sp] = {rets, r7-r4}
    r4 = r2
    r6 = r1
    r5 = r0
    if (r5 == 0) goto .L_01e33b34
    call fn_02005860
    r0 = [r5 + 24]
    r1 = [r5 + 28]
    r0 = r1 - r0
    if (r0 >= r4) goto .L_01e33b38
    call fn_02005864
.L_01e33b34:
    r4 = 0
    goto .L_01e33b7a
.L_01e33b38:
    r0 = [r5 + 12]
    r1 = [r5 + 4]
    r7 = r1 - r0
    if (r7 >= r4) goto .L_01e33b5a
    r1 = r6
    r2 = r7
    call rom_memcpy
    r0 = [r5 + 0]
    r1 = r6 + r7
    r6 = r4 - r7
    r2 = r6
    call rom_memcpy
    r7 = r5
    goto .L_01e33b66
.L_01e33b5a:
    r7 = r5 + 12
    r1 = r6
    r2 = r4
    call rom_memcpy
    r6 = r4
.L_01e33b66:
    r0 = [r7 + 0]
    r0 += r6
    [r5 + 12] = r0
    r1 = [r5 + 24]
    r1 += r4
    [r5 + 24] = r1
    [r5 + 20] = r1
    [r5 + 16] = r0
    call fn_02005864
.L_01e33b7a:
    r0 = r4
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e33b18 */
#ifndef REPLACE_fn_01e33b7e

/* sub_01e33b7e (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e33b7e */
.globl fn_01e33b7e
.type fn_01e33b7e, @function
fn_01e33b7e:
    rts
#endif /* REPLACE_fn_01e33b7e */
#ifndef REPLACE_fn_01e33b80

/* sub_01e33b80 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e33b80 */
.globl fn_01e33b80
.type fn_01e33b80, @function
fn_01e33b80:
    [--sp] = {rets, r4}
    r4 = r0
    call fn_02005860
    r0 = [r4 + 0]
    [r4 + 8] = r0
    [r4 + 12] = r0
    [r4 + 16] = r0
    r0 = 0
    [r4 + 24] = r0
    [r4 + 20] = r0
    {rets, r4} = [sp++]
    goto fn_02005864
#endif /* REPLACE_fn_01e33b80 */
#ifndef REPLACE_fn_01e33b9c

/* tk5_algo_obj_span_ge_33b9c (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e33b9c */
.globl fn_01e33b9c
.type fn_01e33b9c, @function
fn_01e33b9c:
.globl tk5_algo_obj_span_ge_33b9c
.set tk5_algo_obj_span_ge_33b9c, fn_01e33b9c
    if (r0 == 0) goto fn_01e33bae
    r2 = [r0 + 24]
    r0 = [r0 + 28]
    r2 = r0 - r2
    r0 = 0
    if (r2 < r1) goto .L_01e33bac
    r0 = r2
.L_01e33bac:
    rts
#endif /* REPLACE_fn_01e33b9c */
#ifndef REPLACE_fn_01e33bae

/* sub_01e33bae (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e33bae */
.globl fn_01e33bae
.type fn_01e33bae, @function
fn_01e33bae:
    r0 = 0
    rts
#endif /* REPLACE_fn_01e33bae */
#ifndef REPLACE_fn_01e33bb2

/* sub_01e33bb2 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e33bb2 */
.globl fn_01e33bb2
.type fn_01e33bb2, @function
fn_01e33bb2:
    [--sp] = {rets, r7-r4}
    r4 = r2
    r5 = r1
    r6 = r0
    if (r6 == 0) goto .L_01e33bd6
    call fn_02005860
    r0 = [r6 + 4]
    r1 = [r6 + 8]
    if (r1 < r0) goto .L_01e33bcc
    r1 = [r6 + 0]
    [r6 + 8] = r1
.L_01e33bcc:
    r2 = [r6 + 24]
    if (r2 >= r4) goto .L_01e33bda
    call fn_02005864
.L_01e33bd6:
    r4 = 0
    goto .L_01e33bfc
.L_01e33bda:
    r0 = r0 - r1
    r7 = r4
    if (r0 > r4) goto .L_01e33be4
    r7 = r0
.L_01e33be4:
    r0 = r5
    r2 = r7
    call rom_memcpy
    r2 = r4 - r7
    if (r2 == 0) goto .L_01e33bf8
    r1 = [r6 + 0]
    r0 = r5 + r7
    call rom_memcpy
.L_01e33bf8:
    call fn_02005864
.L_01e33bfc:
    r0 = r4
    {pc, r7-r4} = [sp++]
#endif /* REPLACE_fn_01e33bb2 */
#ifndef REPLACE_fn_01e33c00

/* sub_01e33c00 (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e33c00 */
.globl fn_01e33c00
.type fn_01e33c00, @function
fn_01e33c00:
    [--sp] = {rets, r5, r4}
    r5 = r1
    r4 = r0
    call fn_02005860
    r0 = [r4 + 8]
    r0 += r5
    [r4 + 8] = r0
    r1 = [r4 + 4]
    if (r0 < r1) goto .L_01e33c1e
    r2 = [r4 + 0]
    r0 = r0 - r1
    r0 += r2
    [r4 + 8] = r0
.L_01e33c1e:
    r0 = [r4 + 24]
    r0 = r0 - r5
    [r4 + 24] = r0
    [r4 + 20] = r0
    {rets, r5, r4} = [sp++]
    goto fn_02005864
#endif /* REPLACE_fn_01e33c00 */
#ifndef REPLACE_fn_01e33c2c

/* sub_01e33c2c (jieli_sdk_system_vfs, jieli_sdk) @ 0x01e33c2c */
.globl fn_01e33c2c
.type fn_01e33c2c, @function
fn_01e33c2c:
    [--sp] = {rets, r9-r4}
    r4 = r2
    r8 = r1
    r5 = r0
    if (r5 == 0) goto .L_01e33c50
    r0 = [r5 + 4]
    r7 = [r5 + 8]
    r1 = [r5 + 24]
    if (r7 < r0) goto .L_01e33c44
    r7 = [r5 + 0]
    [r5 + 8] = r7
.L_01e33c44:
    if (r1 >= r4) goto .L_01e33c54
    r1 = 0
    r0 = r8
    call rom_memset
.L_01e33c50:
    r4 = 0
    goto .L_01e33c9a
.L_01e33c54:
    r0 = r0 - r7
    r6 = r4
    if (r0 > r4) goto .L_01e33c5e
    r6 = r0
.L_01e33c5e:
    r0 = r8
    r1 = r7
    r2 = r6
    call rom_memcpy
    r9 = r4 - r6
    if (r9 == 0) goto .L_01e33c82
    r1 = [r5 + 0]
    r0 = r8 + r6
    r2 = r9
    call rom_memcpy
    r0 = [r5 + 0]
    r6 = r0 + r9
    goto .L_01e33c84
.L_01e33c82:
    r6 += r7
.L_01e33c84:
    call fn_02005860
    r0 = [r5 + 24]
    r0 = r0 - r4
    [r5 + 24] = r0
    r0 = [r5 + 20]
    r0 = r0 - r4
    [r5 + 20] = r0
    [r5 + 8] = r6
    call fn_02005864
.L_01e33c9a:
    r0 = r4
    {pc, r9-r4} = [sp++]
#endif /* REPLACE_fn_01e33c2c */
