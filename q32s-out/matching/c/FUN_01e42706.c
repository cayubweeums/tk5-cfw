/* MATCHING — r0=0x16DC; r0=[r0+0]; rts */
__asm__(
".globl FUN_01e42706\n"
".type FUN_01e42706, @function\n"
"FUN_01e42706:\n"
".byte 0xc0, 0xff, 0xdc, 0x16, 0x00, 0x00\n" /* r0 = 0x16DC (stock 6B) */
"\tr0 = [r0 + 0]\n"
"\trts\n"
);
