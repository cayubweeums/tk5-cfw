/* MATCHING — push; if0 skip; r1=[r0]; r1=[r1+16]; call r1; pop pc */
__asm__(
".globl FUN_01e16d14\n"
".type FUN_01e16d14, @function\n"
"FUN_01e16d14:\n"
"\t[--sp] = rets\n"
"\tif (r0 == 0) goto 1f\n"
"\tr1 = [r0 + 0]\n"
"\tr1 = [r1 + 16]\n"
"\tcall r1\n"
"1:\tpc = [sp++]\n"
);
