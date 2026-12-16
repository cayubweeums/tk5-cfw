/* MATCHING — r0=0x1548; r1=0x01E033E6; [r0+0]=r1; rts */
__asm__(
".globl FUN_01e3ca18\n"
".type FUN_01e3ca18, @function\n"
"FUN_01e3ca18:\n"
".byte 0xc0, 0xff, 0x48, 0x15, 0x00, 0x00\n" /* r0 = 0x1548 (stock 6B) */
".byte 0xc1, 0xff, 0xe6, 0x33, 0xe0, 0x01\n" /* r1 = 0x01E033E6 (stock 6B) */
"\t[r0 + 0] = r1\n"
"\trts\n"
);
