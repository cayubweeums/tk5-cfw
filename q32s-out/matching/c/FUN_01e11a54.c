/* MATCHING — twin of 11a40; b[r9+9/10] → h[r10+168/170]; r4=1; stock rel goto */
__asm__(
".globl FUN_01e11a54\n"
".type FUN_01e11a54, @function\n"
"FUN_01e11a54:\n"
"\tr0 = b[r9 + 9] (u)\n"
"\th[r10 + 168] = r0\n"
"\tr0 = b[r9 + 10] (u)\n"
"\th[r10 + 170] = r0\n"
"\tr4 = 1\n"
".byte 0x14, 0x1d\n" /* stock rel goto -1496 */
);
