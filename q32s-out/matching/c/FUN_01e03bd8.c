/* MATCHING — dual stock call then tail-goto */
__asm__(
".globl FUN_01e03bd8\n"
".type FUN_01e03bd8, @function\n"
"FUN_01e03bd8:\n"
"\t[--sp] = {rets, r4}\n"
"\tr4 = r0\n"
"\tr0 = 0\n"
".byte 0x30, 0x17\n"
"\tr0 = 2\n"
"\tr1 = r4\n"
".byte 0xa6, 0x17\n"
"\tr0 = 1\n"
"\t{rets, r4} = [sp++]\n"
".byte 0x2a, 0x1f\n"
);
