/* MATCHING — r1=0x1FC0; r2=b[r1+533]; r0=0; if r2!=0 skip; r0=1; b[r1+533]=r0; rts */
__asm__(
".globl FUN_01e2d10a\n"
".type FUN_01e2d10a, @function\n"
"FUN_01e2d10a:\n"
".byte 0xc1, 0xff, 0xc0, 0x1f, 0x00, 0x00\n"
"\tr2 = b[r1 + 533] (u)\n"
"\tr0 = 0\n"
"\tif (r2 != 0) goto 1f\n"
"\tr0 = 1\n"
"\tb[r1 + 533] = r0\n"
"1:\trts\n"
);
