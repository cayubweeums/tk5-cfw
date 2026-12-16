/* MATCHING — find set-bit index in r0; closed rts */
__asm__(
".globl FUN_01e068be\n"
".type FUN_01e068be, @function\n"
"FUN_01e068be:\n"
"\tr1 = 0\n"
"\tr2 = 1\n"
"\tr3 = 0\n"
"\tgoto 2f\n"
"1:\tif (r2 == r0) goto 3f\n"
"\tr1 += 1\n"
"\tr3 += 1\n"
"\tr2 = r2 << 1\n"
"2:\tifs (r3 <= 10) goto 1b\n"
"\tr1 = 2048\n"
"3:\tr0 = r1.l (u)\n"
"\trts\n"
);
