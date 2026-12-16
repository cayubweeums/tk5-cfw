/* MATCHING — push; load fnptr; if0 skip; r1=16;r2=0; call r3; pc=[sp++] */
__asm__(
".globl FUN_01e34e34\n"
".type FUN_01e34e34, @function\n"
"FUN_01e34e34:\n"
"\t[--sp] = rets\n"
"\tr1 = [r0 + 8]\n"
"\tr3 = [r1 + 24]\n"
"\tif (r3 == 0) goto 1f\n"
"\tr1 = 16\n"
"\tr2 = 0\n"
"\tcall r3\n"
"1:\tpc = [sp++]\n"
);
