/* MATCHING — r0=0x1E36BCD abs; [sp]=r5; call; r0=1; b[r4]=r0; sp+=4; pop
 * Note: Wave21 mine may also target this — promote only if still kind=asm.
 */
__asm__(
".globl FUN_01e047fc\n"
".type FUN_01e047fc, @function\n"
"FUN_01e047fc:\n"
".byte 0xc0, 0xff, 0xcd, 0x6b, 0xe3, 0x01\n"
"\t[sp] = r5\n"
".byte 0xcd, 0x14\n"
"\tr0 = 1\n"
"\tb[r4 + 0] = r0\n"
"\tsp += 4\n"
"\t{pc, r5, r4} = [sp++]\n"
);
