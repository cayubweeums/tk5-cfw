/* MATCHING — clear bit at [r0+116] if set */
__asm__(
".globl FUN_01e40b34\n"
".type FUN_01e40b34, @function\n"
"FUN_01e40b34:\n"
"\tr2 = [r0 + 116]\n"
"\tr3 = 1\n"
"\tr1 = r3 << r1\n"
"\tif ((r2 & r1) == 0) goto 1f\n"
"\tr1 = r2 & ~r1\n"
"\t[r0 + 116] = r1\n"
"1:\trts\n"
);
