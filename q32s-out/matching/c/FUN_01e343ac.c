/* MATCHING — r1=0x3CB0; r2=[r1+264]; r1=[r1+260]; r0=r0-r2; r0+=r1; rts */
__asm__(
".globl FUN_01e343ac\n"
".type FUN_01e343ac, @function\n"
"FUN_01e343ac:\n"
".byte 0xc1, 0xff, 0xb0, 0x3c, 0x00, 0x00\n"
"\tr2 = [r1 + 264]\n"
"\tr1 = [r1 + 260]\n"
"\tr0 = r0 - r2\n"
"\tr0 += r1\n"
"\trts\n"
);
