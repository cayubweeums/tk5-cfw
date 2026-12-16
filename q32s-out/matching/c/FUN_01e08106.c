/* MATCHING — abs 0x4A70; gate b[+124]<5 AND uextra(b[+120],p6,l1) */
__asm__(
".globl FUN_01e08106\n"
".type FUN_01e08106, @function\n"
"FUN_01e08106:\n"
".byte 0xc0, 0xff, 0x70, 0x4a, 0x00, 0x00\n"
"\tr2 = b[r0 + 124] (u)\n"
"\tr1 = 1\n"
"\tif (r2 < 5) goto 1f\n"
"\tr1 = 0\n"
"1:\tr0 = b[r0 + 120] (u)\n"
"\tr0 = uextra(r0, p:6, l:1)\n"
"\tr0 &= r1\n"
"\trts\n"
);
