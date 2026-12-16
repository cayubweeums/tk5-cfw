/* MATCHING — r5=r0; [r1+4]=r0; copy b[r9+6]/b[r9+7] into [r1+8]/[r1+12] */
__asm__(
".globl FUN_01e11190\n"
".type FUN_01e11190, @function\n"
"FUN_01e11190:\n"
"\tr5 = r0 + 0\n"
"\t[r1 + 4] = r0\n"
"\tr0 = b[r9 + 6] (u)\n"
"\t[r1 + 8] = r0\n"
"\tr0 = b[r9 + 7] (u)\n"
"\t[r1 + 12] = r0\n"
);
