/* MATCHING — stock TK5 1.20 FUN_01e2f40e @ 0x1E2F40E size=10
 * r0 = 0x10CC; r0 = h[r0+0] (u); rts  →  c0 ff cc 10 00 00 00 50 20 00
 * Assembler `r0 = 0x10CC` picks short imm, not stock 6B.
 */
__asm__(
".globl FUN_01e2f40e\n"
".type FUN_01e2f40e, @function\n"
"FUN_01e2f40e:\n"
".byte 0xc0, 0xff, 0xcc, 0x10, 0x00, 0x00\n" /* r0 = 0x10CC (stock 6B) */
"\tr0 = h[r0 + 0] (u)\n"
"\trts\n"
);
