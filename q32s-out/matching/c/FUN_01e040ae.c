/* MATCHING abs byte load */
__asm__(
".globl FUN_01e040ae\n"
".type FUN_01e040ae, @function\n"
"FUN_01e040ae:\n"
".byte 0xc0, 0xff, 0xb0, 0x3c, 0x00, 0x00\n"
"\tr0 = b[r0 + 144] (u)\n"
"\trts\n"
);
