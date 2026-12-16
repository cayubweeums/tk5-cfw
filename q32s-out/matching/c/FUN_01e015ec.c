/* MATCHING — abs 0x3EA0; ifnz call vtable+12 with 0; pop */
__asm__(
".globl FUN_01e015ec\n"
".type FUN_01e015ec, @function\n"
"FUN_01e015ec:\n"
"\t[--sp] = rets\n"
".byte 0xc0, 0xff, 0xa0, 0x3e, 0x00, 0x00\n"
"\tr0 = [r0 + 416]\n"
"\tif (r0 == 0) goto 1f\n"
"\tr3 = [r0 + 12]\n"
"\tr0 = 0\n"
"\tcall r3\n"
"\tpc = [sp++]\n"
"1:\tr0 = 0\n"
"\tpc = [sp++]\n"
);
