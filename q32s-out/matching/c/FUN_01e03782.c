/* MATCHING — r0=0x38B0; r1=h[r0+152]; r2=0x5A02; r0=1; if r1==r2 skip; r0=0; rts */
__asm__(
".globl FUN_01e03782\n"
".type FUN_01e03782, @function\n"
"FUN_01e03782:\n"
".byte 0xc0, 0xff, 0xb0, 0x38, 0x00, 0x00\n"
"\tr1 = h[r0 + 152] (u)\n"
"\tr2 = 23042\n"
"\tr0 = 1\n"
"\tif (r1 == r2) goto 1f\n"
"\tr0 = 0\n"
"1:\trts\n"
);
