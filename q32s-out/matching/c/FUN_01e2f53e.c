/* MATCHING — if [r4+116] and [obj+20] call then clear slot */
__asm__(
".globl FUN_01e2f53e\n"
".type FUN_01e2f53e, @function\n"
"FUN_01e2f53e:\n"
"\t[--sp] = {rets, r4}\n"
"\tr4 = r0\n"
"\tr0 = [r4 + 116]\n"
"\tif (r0 == 0) goto 1f\n"
"\tr1 = [r0 + 20]\n"
"\tif (r1 == 0) goto 2f\n"
"\tr0 = r4\n"
"\tcall r1\n"
"2:\t[r4 + 116] = 0\n"
"1:\t{pc, r4} = [sp++]\n"
);
