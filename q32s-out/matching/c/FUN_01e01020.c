/* MATCHING — abs half-table find; ret index or 255 */
__asm__(
".globl FUN_01e01020\n"
".type FUN_01e01020, @function\n"
"FUN_01e01020:\n"
".byte 0xc2, 0xff, 0xea, 0x38, 0x00, 0x00\n"
"\tr1 = 0\n"
"\tgoto 2f\n"
"1:\tr3 = h[r2 ++= 2] (u)\n"
"\tif (r3 == r0) goto 3f\n"
"\tr1 += 1\n"
"2:\tr3 = r1.b0 (s)\n"
"\tifs (r3 <= 0) goto 1b\n"
"\tr1 = 255\n"
"3:\tr0 = r1.b0 (s)\n"
"\trts\n"
);
