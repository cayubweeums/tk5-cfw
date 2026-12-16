/* MATCHING — walk [r0] until match r1 or null; on null store0 at [r1] and link */
__asm__(
".globl FUN_01e2cac4\n"
".type FUN_01e2cac4, @function\n"
"FUN_01e2cac4:\n"
"\tr2 = [r0 + 0]\n"
"\tif (r2 == 0) goto 1f\n"
"\tr0 = r2\n"
"\tif (r2 != r1) goto FUN_01e2cac4\n"
"\trts\n"
"1:\t[r1 + 0] = 0\n"
"\t[r0 + 0] = r1\n"
"\trts\n"
);
