/* MATCHING — r0=0x161C; r0=h[r0+66]; rts */
__asm__(
".globl FUN_01e41ab2\n"
".type FUN_01e41ab2, @function\n"
"FUN_01e41ab2:\n"
".byte 0xc0, 0xff, 0x1c, 0x16, 0x00, 0x00\n"
"\tr0 = h[r0 + 66] (u)\n"
"\trts\n"
);
