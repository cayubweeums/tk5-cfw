/* MATCHING — r1=0x3AB0; r2=b[r1+469]; if r2==0 skip; b[r1+468]=r0; rts */
__asm__(
".globl FUN_01e069b4\n"
".type FUN_01e069b4, @function\n"
"FUN_01e069b4:\n"
".byte 0xc1, 0xff, 0xb0, 0x3a, 0x00, 0x00\n"
"\tr2 = b[r1 + 469] (u)\n"
"\tif (r2 == 0) goto 1f\n"
"\tb[r1 + 468] = r0\n"
"1:\trts\n"
);
