/* MATCHING — r2=15; loop: r3=b[r0++]; b[r1+r2]=r3; r2+=-1; while r2!=-1; rts */
__asm__(
".globl FUN_01e2e9aa\n"
".type FUN_01e2e9aa, @function\n"
"FUN_01e2e9aa:\n"
"\tr2 = 15\n"
"1:\tr3 = b[r0 ++= 1] (u)\n"
"\tb[r1+r2] = r3\n"
"\tr2 += -1\n"
"\tif (r2 != -1) goto 1b\n"
"\trts\n"
);
