/* MATCHING — r0=0x7020; r1=b[r0+50]; if r1==0 skip; r1=1; b[r0+48]=r1; rts */
__asm__(
".globl FUN_01e158ce\n"
".type FUN_01e158ce, @function\n"
"FUN_01e158ce:\n"
".byte 0xc0, 0xff, 0x20, 0x70, 0x00, 0x00\n"
"\tr1 = b[r0 + 50] (u)\n"
"\tif (r1 == 0) goto 1f\n"
"\tr1 = 1\n"
"\tb[r0 + 48] = r1\n"
"1:\trts\n"
);
