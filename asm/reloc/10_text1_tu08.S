/* Phase 1 relocatable text1 TU 08 */
.section .text1.tu_08, "ax", @progbits
#ifndef REPLACE_fn_01e2b926

/* tk5_fatfs_cross_mul_pack (libgcc_softfloat_dsp, jieli_sdk) @ 0x01e2b926 */
.globl fn_01e2b926
.type fn_01e2b926, @function
fn_01e2b926:
.globl tk5_fatfs_cross_mul_pack
.set tk5_fatfs_cross_mul_pack, fn_01e2b926
    [--sp] = {rets, r6-r4}
    r1 = r1 * r2
    r1 += r3 * r0
    r3 = r0 >> 16
    r4 = r2 >> 16
    r1 += r4 * r3
    r0 = r0.l (u)
    r2 = r2.l (u)
    r5 = r2 * r0
    r6 = r5 >> 16
    r6 += r2 * r3
    r2 = r6 >> 16
    .short 0xb281 /* exact-enc: r1 = r1 + r2 */
    r2 = r6.l (u)
    r2 += r4 * r0
    r2 = r2 >> 16
    .short 0xb281 /* exact-enc: r1 = r1 + r2 */
    r6 += r4 * r0
    r0 = r5.l (u)
    r0 <= insert(r6, p:16, l:16)
    {pc, r6-r4} = [sp++]
#endif /* REPLACE_fn_01e2b926 */
