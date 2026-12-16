/* MATCHING — r0=0x161C; r0=b[r0+64]; rts */
__asm__(
".globl FUN_01e41abe\n"
".type FUN_01e41abe, @function\n"
"FUN_01e41abe:\n"
".byte 0xc0, 0xff, 0x1c, 0x16, 0x00, 0x00\n"
"\tr0 = b[r0 + 64] (u)\n"
"\trts\n"
);
