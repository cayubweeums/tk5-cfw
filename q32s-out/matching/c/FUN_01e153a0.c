/* MATCHING — reverse byte copy: ifs(r2<1) skip; loop b[r0++]→b[r1+r2] */
__asm__(
".globl FUN_01e153a0\n"
".type FUN_01e153a0, @function\n"
"FUN_01e153a0:\n"
"\tifs (r2 < 1) goto 2f\n"
"\tr2 += -1\n"
"1:\tr3 = b[r0 ++= 1] (u)\n"
"\tb[r1+r2] = r3\n"
"\tr2 += -1\n"
"\tif (r2 != -1) goto 1b\n"
"2:\trts\n"
);
