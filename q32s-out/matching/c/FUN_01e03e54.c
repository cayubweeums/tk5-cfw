/* MATCHING — push; stock call; store [0x38B0+268]; pop; stock tail-goto */
__asm__(
".globl FUN_01e03e54\n"
".type FUN_01e03e54, @function\n"
"FUN_01e03e54:\n"
"\t[--sp] = {rets, r4}\n"
"\tr4 = r0\n"
".byte 0x4e, 0x17\n"
"\tr1 = r0\n"
".byte 0xc0, 0xff, 0xb0, 0x38, 0x00, 0x00\n"
"\t[r0 + 268] = r1\n"
"\tr0 = r4\n"
"\t{rets, r4} = [sp++]\n"
".byte 0x6c, 0x1f\n"
);
