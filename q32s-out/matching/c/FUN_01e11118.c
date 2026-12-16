/* MATCHING — r0=b[r9+4]; if r0>5 far; r1=r0<<1; tbh [r1]
 * stock far-branch 50 e0 b4 81 (assembler short-imm ≠ stock)
 */
__asm__(
".globl FUN_01e11118\n"
".type FUN_01e11118, @function\n"
"FUN_01e11118:\n"
"\tr0 = b[r9 + 4] (u)\n"
".byte 0x50, 0xe0, 0xb4, 0x81\n"
"\tr1 = r0 << 1\n"
"\ttbh [r1]\n"
);
