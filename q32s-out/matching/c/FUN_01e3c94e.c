/* MATCHING — r0=0x1148; r0=h[r0+10] (s); rts */
__asm__(
".globl FUN_01e3c94e\n"
".type FUN_01e3c94e, @function\n"
"FUN_01e3c94e:\n"
".byte 0xc0, 0xff, 0x48, 0x11, 0x00, 0x00\n"
"\tr0 = h[r0 + 10] (s)\n"
"\trts\n"
);
