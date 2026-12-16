/* MATCHING — r0=0xB10; r1=b[r0+1]; if r1>=5 then (r1-5)/10; ret byte */
__asm__(
".globl FUN_01e0779a\n"
".type FUN_01e0779a, @function\n"
"FUN_01e0779a:\n"
".byte 0xc0, 0xff, 0x10, 0x0b, 0x00, 0x00\n"
"\tr1 = b[r0 + 1] (u)\n"
"\tr0 = 0\n"
"\tif (r1 < 5) goto 1f\n"
"\tr0 = r1 + -5\n"
"\tr1 = 10\n"
"\tr0 = r0 / r1 (s)\n"
"1:\tr0 = r0.b0 (u)\n"
"\trts\n"
);
