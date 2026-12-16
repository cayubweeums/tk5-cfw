/* MATCHING — r2=0x1104; r2=[r2+0]; b[r2+311]=r0; b[r2+310]=r1; rts */
__asm__(
".globl FUN_01e2faea\n"
".type FUN_01e2faea, @function\n"
"FUN_01e2faea:\n"
".byte 0xc2, 0xff, 0x04, 0x11, 0x00, 0x00\n" /* r2 = 0x1104 (stock 6B) */
"\tr2 = [r2 + 0]\n"
"\tb[r2 + 311] = r0\n"
"\tb[r2 + 310] = r1\n"
"\trts\n"
);
