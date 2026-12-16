/* MATCHING — r0=0x3EA0; r0=b[r0+54]; rts */
__asm__(
".globl FUN_01e00d30\n"
".type FUN_01e00d30, @function\n"
"FUN_01e00d30:\n"
".byte 0xc0, 0xff, 0xa0, 0x3e, 0x00, 0x00\n" /* r0 = 0x3EA0 (stock 6B) */
"\tr0 = b[r0 + 54] (u)\n"
"\trts\n"
);
