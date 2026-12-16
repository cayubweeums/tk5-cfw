/* MATCHING — r0=0x1564; r1=12; b[r0+8]=r1; b[r0+12]=r1; rts */
__asm__(
".globl FUN_01e3cb7a\n"
".type FUN_01e3cb7a, @function\n"
"FUN_01e3cb7a:\n"
".byte 0xc0, 0xff, 0x64, 0x15, 0x00, 0x00\n" /* r0 = 0x1564 (stock 6B) */
"\tr1 = 12\n"
"\tb[r0 + 8] = r1\n"
"\tb[r0 + 12] = r1\n"
"\trts\n"
);
