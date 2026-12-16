/* MATCHING — r2=0x3EA0; r0=0; [r2+72]=r1; rts */
__asm__(
".globl FUN_01e015ae\n"
".type FUN_01e015ae, @function\n"
"FUN_01e015ae:\n"
".byte 0xc2, 0xff, 0xa0, 0x3e, 0x00, 0x00\n"
"\tr0 = 0\n"
"\t[r2 + 72] = r1\n"
"\trts\n"
);
