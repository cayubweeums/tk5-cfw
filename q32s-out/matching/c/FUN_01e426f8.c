/* MATCHING — r0=0x16DC; r1=[r0+0]; r1&=~2; [r0+0]=r1; rts */
__asm__(
".globl FUN_01e426f8\n"
".type FUN_01e426f8, @function\n"
"FUN_01e426f8:\n"
".byte 0xc0, 0xff, 0xdc, 0x16, 0x00, 0x00\n" /* r0 = 0x16DC (stock 6B) */
"\tr1 = [r0 + 0]\n"
"\tr1 &= 4294967293\n"
"\t[r0 + 0] = r1\n"
"\trts\n"
);
