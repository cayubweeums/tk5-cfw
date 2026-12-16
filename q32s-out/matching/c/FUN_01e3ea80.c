/* MATCHING — two helpers pack hi/lo; stock .byte calls */
__asm__(
".globl FUN_01e3ea80\n"
".type FUN_01e3ea80, @function\n"
"FUN_01e3ea80:\n"
"\t[--sp] = {rets, r5, r4}\n"
"\tr4 = r0\n"
"\tr1 = 0\n"
".byte 0xdd, 0x17\n"
"\tr5 = r0.l (u)\n"
"\tr1 = 14\n"
"\tr0 = r4\n"
".byte 0xd9, 0x17\n"
"\tr0 = r0 << 16\n"
"\tr0 = r0 & 16711680\n"
"\tr0 |= r5\n"
"\t{pc, r5, r4} = [sp++]\n"
);
