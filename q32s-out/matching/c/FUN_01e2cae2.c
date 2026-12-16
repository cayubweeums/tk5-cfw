/* MATCHING — r0=0x23B4; r1=b[r0+181]; r1&=248; b[r0+181]=r1; rts */
__asm__(
".globl FUN_01e2cae2\n"
".type FUN_01e2cae2, @function\n"
"FUN_01e2cae2:\n"
".byte 0xc0, 0xff, 0xb4, 0x23, 0x00, 0x00\n" /* r0 = 0x23B4 (stock 6B) */
"\tr1 = b[r0 + 181] (u)\n"
"\tr1 = r1 & 248\n"
"\tb[r0 + 181] = r1\n"
"\trts\n"
);
