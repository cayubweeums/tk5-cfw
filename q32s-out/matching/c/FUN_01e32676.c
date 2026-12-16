/* MATCHING — r0=0xA74; r0=[r0+0]; r0=r0*10; rts */
__asm__(
".globl FUN_01e32676\n"
".type FUN_01e32676, @function\n"
"FUN_01e32676:\n"
".byte 0xc0, 0xff, 0x74, 0x0a, 0x00, 0x00\n" /* r0 = 0xA74 (stock 6B) */
"\tr0 = [r0 + 0]\n"
"\tr0 = r0 * 10\n"
"\trts\n"
);
