/* MATCHING abs byte load */
__asm__(
".globl FUN_01e0443a\n"
".type FUN_01e0443a, @function\n"
"FUN_01e0443a:\n"
".byte 0xc0, 0xff, 0x40, 0x42, 0x00, 0x00\n"
"\tr0 = b[r0 + 273] (u)\n"
"\trts\n"
);
