/* MATCHING — abs flag; if0 call then sign check; stock .byte */
__asm__(
".globl FUN_01e2c9f0\n"
".type FUN_01e2c9f0, @function\n"
"FUN_01e2c9f0:\n"
"\t[--sp] = rets\n"
".byte 0xc0, 0xff, 0xc0, 0x1f, 0x00, 0x00\n"
"\tr1 = b[r0 + 533] (u)\n"
"\tr0 = 0\n"
"\tif (r1 != 0) goto 1f\n"
".byte 0xd2, 0x17\n"
"\tr1 = r0\n"
"\tr0 = 1\n"
"\tifs (r1 > 0) goto 1f\n"
"\tr0 = 0\n"
"1:\tpc = [sp++]\n"
);
