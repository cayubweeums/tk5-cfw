/* MATCHING — r0=0x3AB0; r0=[r0+300]; if r0==0 → r0=0 rts; else r0=[r0+184]; rts */
__asm__(
".globl FUN_01e21bbc\n"
".type FUN_01e21bbc, @function\n"
"FUN_01e21bbc:\n"
".byte 0xc0, 0xff, 0xb0, 0x3a, 0x00, 0x00\n"
"\tr0 = [r0 + 300]\n"
"\tif (r0 == 0) goto 1f\n"
"\tr0 = [r0 + 184]\n"
"\trts\n"
"1:\tr0 = 0\n"
"\trts\n"
);
