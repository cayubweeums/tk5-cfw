/* MATCHING abs byte load */
__asm__(
".globl FUN_01e05d82\n"
".type FUN_01e05d82, @function\n"
"FUN_01e05d82:\n"
".byte 0xc0, 0xff, 0x00, 0x44, 0x00, 0x00\n"
"\tr0 = b[r0 + 335] (u)\n"
"\trts\n"
);
