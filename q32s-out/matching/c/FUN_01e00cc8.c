/* MATCHING — half store into 0x38B0 table; r1==1 picks base else base+58 */
__asm__(
".globl FUN_01e00cc8\n"
".type FUN_01e00cc8, @function\n"
"FUN_01e00cc8:\n"
"\tr2 = r2 << 1\n"
".byte 0xc3, 0xff, 0xb0, 0x38, 0x00, 0x00\n"
"\tr2 += r3\n"
"\tr3 = r2 + 58\n"
"\tif (r1 == 1) goto 1f\n"
"\tr2 = r3\n"
"1:\th[r2 + 0] = r0\n"
"\trts\n"
);
