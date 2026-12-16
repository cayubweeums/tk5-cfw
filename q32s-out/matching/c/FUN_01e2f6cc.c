/* MATCHING — r0=0x246C; r0=[r0]; r1=[r0]; r0=1; if r1!=255 skip; r0=0; rts */
__asm__(
".globl FUN_01e2f6cc\n"
".type FUN_01e2f6cc, @function\n"
"FUN_01e2f6cc:\n"
".byte 0xc0, 0xff, 0x6c, 0x24, 0x00, 0x00\n"
"\tr0 = [r0 + 0]\n"
"\tr1 = [r0 + 0]\n"
"\tr0 = 1\n"
"\tif (r1 != 255) goto 1f\n"
"\tr0 = 0\n"
"1:\trts\n"
);
