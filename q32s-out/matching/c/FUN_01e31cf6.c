/* MATCHING — r0=0x248C; r1=b[r0+60](u); r1|=1; b[r0+60]=r1; goto relative (stock 31 1f) */
__asm__(
".globl FUN_01e31cf6\n"
".type FUN_01e31cf6, @function\n"
"FUN_01e31cf6:\n"
".byte 0xc0, 0xff, 0x8c, 0x24, 0x00, 0x00\n"
"\tr1 = b[r0 + 60] (u)\n"
"\tr1 |= 1\n"
"\tb[r0 + 60] = r1\n"
".byte 0x31, 0x1f\n"
);
