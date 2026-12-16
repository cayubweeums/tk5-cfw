/* MATCHING — byte→half: b[r9+9]/b[r9+10] → h[r10+164]/h[r10+166]; r4=1; stock goto */
__asm__(
".globl FUN_01e11a40\n"
".type FUN_01e11a40, @function\n"
"FUN_01e11a40:\n"
"\tr0 = b[r9 + 9] (u)\n"
"\th[r10 + 164] = r0\n"
"\tr0 = b[r9 + 10] (u)\n"
"\th[r10 + 166] = r0\n"
"\tr4 = 1\n"
".byte 0x1e, 0x1d\n"
);
