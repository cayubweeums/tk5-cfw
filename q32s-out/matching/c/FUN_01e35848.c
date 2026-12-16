/* MATCHING — abs table walk: seek r0==102 half; ret 1/0 */
__asm__(
".globl FUN_01e35848\n"
".type FUN_01e35848, @function\n"
"FUN_01e35848:\n"
".byte 0xc1, 0xff, 0xba, 0x85, 0xe3, 0x01\n"
"\tr2 = 102\n"
"1:\tif (r2 == r0) goto 2f\n"
"\tr2 = h[r1 ++= 4] (u)\n"
"\tif (r2 != 0) goto 1b\n"
"\tr0 = 0\n"
"\trts\n"
"2:\tr0 = 1\n"
"\trts\n"
);
