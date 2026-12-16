/* MATCHING — r0=0x4400; r1=1; b[r0+341]=r1; r0=9; goto relative (stock ef 1f) */
__asm__(
".globl FUN_01e02e74\n"
".type FUN_01e02e74, @function\n"
"FUN_01e02e74:\n"
".byte 0xc0, 0xff, 0x00, 0x44, 0x00, 0x00\n"
"\tr1 = 1\n"
"\tb[r0 + 341] = r1\n"
"\tr0 = 9\n"
".byte 0xef, 0x1f\n"
);
