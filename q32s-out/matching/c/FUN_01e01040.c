/* MATCHING — push; stock call; if!=-1 store b via abs 0x38B0; pop */
__asm__(
".globl FUN_01e01040\n"
".type FUN_01e01040, @function\n"
"FUN_01e01040:\n"
"\t[--sp] = {rets, r4}\n"
"\tr4 = r1\n"
".byte 0xed, 0x17\n"
".byte 0xf0, 0xef, 0x05, 0x00\n"
".byte 0xc1, 0xff, 0xb0, 0x38, 0x00, 0x00\n"
"\tr0 += r1\n"
"\tb[r0 + 3] = r4\n"
"\t{pc, r4} = [sp++]\n"
);
