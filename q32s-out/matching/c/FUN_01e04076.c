/* MATCHING — push; stock call; store/load [0x38B0+268]; pop */
__asm__(
".globl FUN_01e04076\n"
".type FUN_01e04076, @function\n"
"FUN_01e04076:\n"
"\t[--sp] = rets\n"
".byte 0x3e, 0x16\n"
".byte 0xc1, 0xff, 0xb0, 0x38, 0x00, 0x00\n"
"\tif (r0 == 0) goto 1f\n"
"\t[r1 + 268] = r0\n"
"\tpc = [sp++]\n"
"1:\tr0 = [r1 + 268]\n"
"\tpc = [sp++]\n"
);
