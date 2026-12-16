/* MATCHING — twin of 2e9aa with r2=7 */
__asm__(
".globl FUN_01e2ec28\n"
".type FUN_01e2ec28, @function\n"
"FUN_01e2ec28:\n"
"\tr2 = 7\n"
"1:\tr3 = b[r0 ++= 1] (u)\n"
"\tb[r1+r2] = r3\n"
"\tr2 += -1\n"
"\tif (r2 != -1) goto 1b\n"
"\trts\n"
);
