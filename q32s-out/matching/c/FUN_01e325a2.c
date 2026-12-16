/* MATCHING — push; r3=r2; r2=rets; r2=1; stock call (cc 16); r0=r0.l; pop */
__asm__(
".globl FUN_01e325a2\n"
".type FUN_01e325a2, @function\n"
"FUN_01e325a2:\n"
"\t[--sp] = rets\n"
"\tr3 = r2\n"
"\tr2 = rets\n"
"\tr2 = 1\n"
".byte 0xcc, 0x16\n"
"\tr0 = r0.l (u)\n"
"\tpc = [sp++]\n"
);
