/* MATCHING — twin of FUN_01e325a2: push; r3=r2; r2=rets; r2=0; stock call (85 17); r0=r0.l; pop */
__asm__(
".globl FUN_01e32430\n"
".type FUN_01e32430, @function\n"
"FUN_01e32430:\n"
"\t[--sp] = rets\n"
"\tr3 = r2\n"
"\tr2 = rets\n"
"\tr2 = 0\n"
".byte 0x85, 0x17\n"
"\tr0 = r0.l (u)\n"
"\tpc = [sp++]\n"
);
