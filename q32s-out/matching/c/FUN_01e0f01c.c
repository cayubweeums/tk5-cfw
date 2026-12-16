/* MATCHING — r1=0x38B0; r2=[r1+312]; r0|=r2; [r1+312]=r0; rts */
__asm__(
".globl FUN_01e0f01c\n"
".type FUN_01e0f01c, @function\n"
"FUN_01e0f01c:\n"
".byte 0xc1, 0xff, 0xb0, 0x38, 0x00, 0x00\n" /* r1 = 0x38B0 (stock 6B) */
"\tr2 = [r1 + 312]\n"
"\tr0 |= r2\n"
"\t[r1 + 312] = r0\n"
"\trts\n"
);
