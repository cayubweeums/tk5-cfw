/* MATCHING — r1=0x1104; r1=[r1+0]; r0&=~8; b[r1+312]=r0; b[r1+313]=r0; rts */
__asm__(
".globl FUN_01e2fad6\n"
".type FUN_01e2fad6, @function\n"
"FUN_01e2fad6:\n"
".byte 0xc1, 0xff, 0x04, 0x11, 0x00, 0x00\n" /* r1 = 0x1104 (stock 6B) */
"\tr1 = [r1 + 0]\n"
"\tr0 &= 4294967287\n"
"\tb[r1 + 312] = r0\n"
"\tb[r1 + 313] = r0\n"
"\trts\n"
);
