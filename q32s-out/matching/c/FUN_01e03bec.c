/* MATCHING — twin of 03bd8 with different immediates/calls */
__asm__(
".globl FUN_01e03bec\n"
".type FUN_01e03bec, @function\n"
"FUN_01e03bec:\n"
"\t[--sp] = {rets, r4}\n"
"\tr4 = r0\n"
"\tr0 = 0\n"
".byte 0x26, 0x17\n"
"\tr0 = 0\n"
"\tr1 = r4\n"
".byte 0x9c, 0x17\n"
"\tr0 = 1\n"
"\t{rets, r4} = [sp++]\n"
".byte 0x20, 0x1f\n"
);
