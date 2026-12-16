/* MATCHING — r0=0x5610; r0=[r0+0]; r1=0x24D0; [r1+0]=r0; rts */
__asm__(
".globl FUN_01e00abc\n"
".type FUN_01e00abc, @function\n"
"FUN_01e00abc:\n"
".byte 0xc0, 0xff, 0x10, 0x56, 0x00, 0x00\n"
"\tr0 = [r0 + 0]\n"
".byte 0xc1, 0xff, 0xd0, 0x24, 0x00, 0x00\n"
"\t[r1 + 0] = r0\n"
"\trts\n"
);
