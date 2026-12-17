/* Phase 1 relocatable text1 TU 06 */
.section .text1.tu_06, "ax", @progbits
#ifndef REPLACE_fn_01e2b662

/* sub_01e2b662 (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2b662 */
.globl fn_01e2b662
.type fn_01e2b662, @function
fn_01e2b662:
    if ((r2 & 32) != 0) goto .L_01e2b67a
    if (r2 == 0) goto .L_01e2b688
    r0 >>= r2
    r3 = 32 - r2
    r3 = r1 << r3
    r0 |= r3
    r1 >>= r2
    r2 = 0
    goto .L_01e2b686
.L_01e2b67a:
    r0 = r2 + -32
    r0 = r1 >> r0
    r2 = 0
    r1 = 0
.L_01e2b686:
    r0 |= r2
.L_01e2b688:
    rts
#endif /* REPLACE_fn_01e2b662 */
