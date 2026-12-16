/* MATCHING abs byte load */
__asm__(
".globl FUN_01e069a8\n"
".type FUN_01e069a8, @function\n"
"FUN_01e069a8:\n"
".byte 0xc0, 0xff, 0xb0, 0x3a, 0x00, 0x00\n"
"\tr0 = b[r0 + 468] (u)\n"
"\trts\n"
);
