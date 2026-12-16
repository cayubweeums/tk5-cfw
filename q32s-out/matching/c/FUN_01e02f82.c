/* MATCHING abs byte load */
__asm__(
".globl FUN_01e02f82\n"
".type FUN_01e02f82, @function\n"
"FUN_01e02f82:\n"
".byte 0xc0, 0xff, 0xb0, 0x38, 0x00, 0x00\n"
"\tr0 = b[r0 + 136] (u)\n"
"\trts\n"
);
