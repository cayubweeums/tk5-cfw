/* MATCHING — r0=0x16E0; r1=0x01E440FE; [r0+0]=r1; rts */
__asm__(
".globl FUN_01e42710\n"
".type FUN_01e42710, @function\n"
"FUN_01e42710:\n"
".byte 0xc0, 0xff, 0xe0, 0x16, 0x00, 0x00\n" /* r0 = 0x16E0 (stock 6B) */
".byte 0xc1, 0xff, 0xfe, 0x40, 0xe4, 0x01\n" /* r1 = 0x01E440FE (stock 6B) */
"\t[r0 + 0] = r1\n"
"\trts\n"
);
