/* MATCHING — r0=0x32E8; r1=h[r0+0](u); r0=1; if r1!=0 skip; r0=0; rts */
__asm__(
".globl FUN_01e11dc8\n"
".type FUN_01e11dc8, @function\n"
"FUN_01e11dc8:\n"
".byte 0xc0, 0xff, 0xe8, 0x32, 0x00, 0x00\n"
"\tr1 = h[r0 + 0] (u)\n"
"\tr0 = 1\n"
"\tif (r1 != 0) goto 1f\n"
"\tr0 = 0\n"
"1:\trts\n"
);
