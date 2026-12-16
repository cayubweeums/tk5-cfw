/* MATCHING — prologue + h[sp]=4; r1=0x504F5700; [sp+4]=r1; truncated d0f5 */
__asm__(
".globl FUN_01e05d2c\n"
".type FUN_01e05d2c, @function\n"
"FUN_01e05d2c:\n"
"\t[--sp] = rets\n"
"\tsp += -24\n"
"\tr1 = 4\n"
"\th[sp] = r1\n"
".byte 0xc1, 0xff, 0x00, 0x57, 0x4f, 0x50\n" /* r1 = 0x504F5700 (stock 6B) */
"\t[sp+4] = r1\n"
".byte 0xd0, 0xf5\n" /* unit ends mid b[sp+imm]=r0 */
);
