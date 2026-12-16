/* MATCHING — r0=0x1608; r0=h[r0+0](u); rts */
__asm__(
".globl FUN_01e410ba\n"
".type FUN_01e410ba, @function\n"
"FUN_01e410ba:\n"
".byte 0xc0, 0xff, 0x08, 0x16, 0x00, 0x00\n" /* r0 = 0x1608 (stock 6B) */
"\tr0 = h[r0 + 0] (u)\n"
"\trts\n"
);
