/* MATCHING — r1=0xC90; r1=[r1+0]; r2=0; [r1+168]=r2; [r1+164]=r0; rts */
__asm__(
".globl FUN_01e2a98a\n"
".type FUN_01e2a98a, @function\n"
"FUN_01e2a98a:\n"
".byte 0xc1, 0xff, 0x90, 0x0c, 0x00, 0x00\n" /* r1 = 0xC90 (stock 6B) */
"\tr1 = [r1 + 0]\n"
"\tr2 = 0\n"
"\t[r1 + 168] = r2\n"
"\t[r1 + 164] = r0\n"
"\trts\n"
);
