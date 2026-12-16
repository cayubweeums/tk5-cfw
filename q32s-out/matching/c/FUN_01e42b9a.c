/* MATCHING — push {rets,r4}; sp-=4; r4=r3; r3=6; [sp]=r4; call; sp+=4; pop */
__asm__(
".globl FUN_01e42b9a\n"
".type FUN_01e42b9a, @function\n"
"FUN_01e42b9a:\n"
"\t[--sp] = {rets, r4}\n"
"\tsp += -4\n"
"\tr4 = r3\n"
"\tr3 = 6\n"
"\t[sp] = r4\n"
".byte 0x58, 0x17\n"
"\tsp += 4\n"
"\t{pc, r4} = [sp++]\n"
);
