/* MATCHING — push; stock call; if !=-1 load b[r0+0x38B0+3]; else 0; pop */
__asm__(
".globl FUN_01e014cc\n"
".type FUN_01e014cc, @function\n"
"FUN_01e014cc:\n"
"\t[--sp] = rets\n"
".byte 0xa8, 0x15\n"
".byte 0xf0, 0xef, 0x06, 0x00\n"
".byte 0xc1, 0xff, 0xb0, 0x38, 0x00, 0x00\n"
"\tr0 += r1\n"
"\tr0 = b[r0 + 3] (u)\n"
"\tpc = [sp++]\n"
"\tr0 = 0\n"
"\tpc = [sp++]\n"
);
