/* MATCHING — r0=0x3CB0; r1=0x01E0801A; [r0+304]=r1; r0=0; call -222 */
__asm__(
".globl FUN_01e0e476\n"
".type FUN_01e0e476, @function\n"
"FUN_01e0e476:\n"
".byte 0xc0, 0xff, 0xb0, 0x3c, 0x00, 0x00\n" /* r0 = 0x3CB0 (stock 6B) */
".byte 0xc1, 0xff, 0x1a, 0x80, 0xe0, 0x01\n" /* r1 = 0x01E0801A (stock 6B) */
"\t[r0 + 304] = r1\n"
"\tr0 = 0\n"
"\tcall -222\n"
);
