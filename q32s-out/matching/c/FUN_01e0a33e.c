/* MATCHING — move arg; bounds check; store at abs table[r2]; ret 0; rts */
__asm__(
".globl FUN_01e0a33e\n"
".type FUN_01e0a33e, @function\n"
"FUN_01e0a33e:\n"
"\tr2 = r0\n"
"\tr0 = 7\n"
"\tif (r2 > 7) goto 1f\n"
"\tr0 = r2 << 2\n"
".byte 0xc2, 0xff, 0xb0, 0x3c, 0x00, 0x00\n"
"\tr0 += r2\n"
"\t[r0 + 288] = r1\n"
"\tr0 = 0\n"
"1:\trts\n"
);
