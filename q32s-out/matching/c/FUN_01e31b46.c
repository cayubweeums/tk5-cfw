/* MATCHING — r0=0x248C; r1=0x01E38268; [r0+16]=r1; rts */
__asm__(
".globl FUN_01e31b46\n"
".type FUN_01e31b46, @function\n"
"FUN_01e31b46:\n"
".byte 0xc0, 0xff, 0x8c, 0x24, 0x00, 0x00\n" /* r0 = 0x248C (stock 6B) */
".byte 0xc1, 0xff, 0x68, 0x82, 0xe3, 0x01\n" /* r1 = 0x01E38268 (stock 6B) */
"\t[r0 + 16] = r1\n"
"\trts\n"
);
