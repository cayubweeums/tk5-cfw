/* MATCHING — clear bits in half@0x38B0+70; set flag byte if low16 cleared */
__asm__(
".globl FUN_01e0a578\n"
".type FUN_01e0a578, @function\n"
"FUN_01e0a578:\n"
".byte 0xc1, 0xff, 0xb0, 0x38, 0x00, 0x00\n"
"\tr2 = h[r1 + 70] (u)\n"
"\tr2 = r2 & ~r0\n"
"\th[r1 + 70] = r2\n"
".byte 0xc3, 0xff, 0xff, 0xff, 0x00, 0x00\n"
"\tr0 = 1\n"
"\tif ((r2 & r3) == 0) goto 1f\n"
"\tr0 = 0\n"
"1:\tb[r1 + 304] = r0\n"
"\trts\n"
);
