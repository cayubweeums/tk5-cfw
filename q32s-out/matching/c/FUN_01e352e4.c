/* MATCHING — push rets; sp-=4; [sp]=r0; r1+=r0; r0=sp; call; sp+=4; pop pc */
__asm__(
".globl FUN_01e352e4\n"
".type FUN_01e352e4, @function\n"
"FUN_01e352e4:\n"
"\t[--sp] = rets\n"
"\tsp += -4\n"
"\t[sp] = r0\n"
"\tr1 += r0\n"
"\tr0 = sp + 0\n"
".byte 0xca, 0x16\n"
"\tsp += 4\n"
"\tpc = [sp++]\n"
);
