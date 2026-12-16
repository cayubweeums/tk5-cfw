/* MATCHING — r0=0x1FC0; r1=0; b[r0+533]=r1; rts */
__asm__(
".globl FUN_01e2f438\n"
".type FUN_01e2f438, @function\n"
"FUN_01e2f438:\n"
".byte 0xc0, 0xff, 0xc0, 0x1f, 0x00, 0x00\n"
"\tr1 = 0\n"
"\tb[r0 + 533] = r1\n"
"\trts\n"
);
