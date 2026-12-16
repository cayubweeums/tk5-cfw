/* MATCHING — call then store LE u16 at buf+len-2; stock .byte call */
__asm__(
".globl FUN_01e09324\n"
".type FUN_01e09324, @function\n"
"FUN_01e09324:\n"
"\t[--sp] = {rets, r6-r4}\n"
"\tr4 = r1\n"
"\tr5 = r0\n"
"\tr6 = r4 + -2\n"
"\tr2 = 0\n"
"\tr1 = r6\n"
".byte 0xde, 0x17\n"
"\tb[r5+r6] = r0\n"
"\tr0 = r0 >> 8\n"
"\tr1 = r5 + r4\n"
"\tb[r1 + -1] = r0\n"
"\t{pc, r6-r4} = [sp++]\n"
);
