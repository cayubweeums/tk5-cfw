/* MATCHING — rank table walk; store result byte @ 0x5604 */
__asm__(
".globl FUN_01e444b8\n"
".type FUN_01e444b8, @function\n"
"FUN_01e444b8:\n"
".byte 0xc2, 0xff, 0x10, 0x17, 0x00, 0x00\n"
"\tr1 = 0\n"
"1:\tr3 = [r2 ++= 20]\n"
"\tif (r3 >= r0) goto 2f\n"
"\tr1 += 1\n"
"\tifs (r1 < 6) goto 1b\n"
"2:\tr0 = 5\n"
"\tif (r1 == 6) goto 3f\n"
"\tr0 = r1\n"
"3:\n"
".byte 0xc1, 0xff, 0x04, 0x56, 0x00, 0x00\n"
"\tb[r1 + 0] = r0\n"
"\trts\n"
);
