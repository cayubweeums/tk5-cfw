/* MATCHING — r0=1; b[r4+236]=r0; sp+=8; {pc,r5,r4}=[sp++] */
__asm__(
".globl FUN_01e0e48a\n"
".type FUN_01e0e48a, @function\n"
"FUN_01e0e48a:\n"
"\tr0 = 1\n"
"\tb[r4 + 236] = r0\n"
"\tsp += 8\n"
"\t{pc, r5, r4} = [sp++]\n"
);
