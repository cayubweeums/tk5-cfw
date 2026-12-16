/* MATCHING — r0=b[r9+4]; if r0>=2 far; b[r4+106]=r0; goto rel */
__asm__(
".globl FUN_01e111a2\n"
".type FUN_01e111a2, @function\n"
"FUN_01e111a2:\n"
"\tr0 = b[r9 + 4] (u)\n"
".byte 0x20, 0xe0, 0x20, 0x20\n"
"\tb[r4 + 106] = r0\n"
".byte 0xd8, 0x1b\n"
);
