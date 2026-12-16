/* MATCHING — push; r2=1; r4=1; call; if0 skip; r4=0; r0=r4; pop */
__asm__(
".globl FUN_01e20e1a\n"
".type FUN_01e20e1a, @function\n"
"FUN_01e20e1a:\n"
"\t[--sp] = {rets, r4}\n"
"\tr2 = 1\n"
"\tr4 = 1\n"
".byte 0xdd, 0x17\n"
"\tif (r0 == 0) goto 1f\n"
"\tr4 = 0\n"
"1:\tr0 = r4\n"
"\t{pc, r4} = [sp++]\n"
);
