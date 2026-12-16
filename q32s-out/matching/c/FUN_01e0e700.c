/* MATCHING — push psr; r1=1000; call; sp+=16; {pc,r4}=[sp++] */
__asm__(
".globl FUN_01e0e700\n"
".type FUN_01e0e700, @function\n"
"FUN_01e0e700:\n"
"\t[--sp] = {psr}\n"
"\tr1 = 1000\n"
".byte 0x73, 0x17\n"
"\tsp += 16\n"
"\t{pc, r4} = [sp++]\n"
);
