/* MATCHING — abs 0x2350; walk 8 halfs >>6; ret first nonzero nibble or 0 */
__asm__(
".globl FUN_01e2c208\n"
".type FUN_01e2c208, @function\n"
"FUN_01e2c208:\n"
".byte 0xc0, 0xff, 0x50, 0x23, 0x00, 0x00\n"
"\tr0 = [r0 + 0]\n"
"\tif (r0 == 0) goto 2f\n"
"\tr0 += 96\n"
"\tr1 = 0\n"
"1:\tr2 = h[r0 ++= 4] (u)\n"
"\tr2 = r2 >> 6\n"
"\tif (r2 != 0) goto 3f\n"
"\tr1 += 1\n"
"\tifs (r1 <= 7) goto 1b\n"
"2:\tr2 = 0\n"
"3:\tr0 = r2.l (u)\n"
"\trts\n"
);
