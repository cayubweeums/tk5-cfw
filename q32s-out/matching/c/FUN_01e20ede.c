/* MATCHING — stack byte out; call; ret ok flag; stock .byte call */
__asm__(
".globl FUN_01e20ede\n"
".type FUN_01e20ede, @function\n"
"FUN_01e20ede:\n"
"\t[--sp] = {rets, r4}\n"
"\tsp += -4\n"
"\tb[sp+3] = r1\n"
"\tr1 = sp + 3\n"
"\tr2 = 1\n"
"\tr4 = 1\n"
".byte 0xda, 0x17\n"
"\tif (r0 == 0) goto 1f\n"
"\tr4 = 0\n"
"1:\tr0 = r4\n"
"\tsp += 4\n"
"\t{pc, r4} = [sp++]\n"
);
