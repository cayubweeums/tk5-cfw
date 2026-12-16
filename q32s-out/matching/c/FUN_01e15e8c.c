/* MATCHING — r0=0x3AB0; r0=[r0+300]; if0 → r0=0; else r1=b[r0+228]; r0=1; if r1!=0 skip; r0=0; rts */
__asm__(
".globl FUN_01e15e8c\n"
".type FUN_01e15e8c, @function\n"
"FUN_01e15e8c:\n"
".byte 0xc0, 0xff, 0xb0, 0x3a, 0x00, 0x00\n"
"\tr0 = [r0 + 300]\n"
"\tif (r0 == 0) goto 1f\n"
"\tr1 = b[r0 + 228] (u)\n"
"\tr0 = 1\n"
"\tif (r1 != 0) goto 2f\n"
"1:\tr0 = 0\n"
"2:\trts\n"
);
