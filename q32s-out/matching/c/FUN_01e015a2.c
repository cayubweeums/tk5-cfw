/* MATCHING — r2=0x3EA0; r0=0; [r2+76]=r1; rts */
__asm__(
".globl FUN_01e015a2\n"
".type FUN_01e015a2, @function\n"
"FUN_01e015a2:\n"
".byte 0xc2, 0xff, 0xa0, 0x3e, 0x00, 0x00\n"
"\tr0 = 0\n"
"\t[r2 + 76] = r1\n"
"\trts\n"
);
