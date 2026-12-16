/* MATCHING — r0=0x4E6C; r1=b[r0]; if r1==255 skip; r1+=1; b[r0]=r1; rts */
__asm__(
".globl FUN_01e3caf6\n"
".type FUN_01e3caf6, @function\n"
"FUN_01e3caf6:\n"
".byte 0xc0, 0xff, 0x6c, 0x4e, 0x00, 0x00\n"
"\tr1 = b[r0 + 0] (u)\n"
"\tif (r1 == 255) goto 1f\n"
"\tr1 += 1\n"
"\tb[r0 + 0] = r1\n"
"1:\trts\n"
);
