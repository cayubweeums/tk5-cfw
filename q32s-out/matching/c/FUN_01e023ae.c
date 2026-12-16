/* MATCHING — stock TK5 1.20 FUN_01e023ae @ 0x1E023AE size=14
 * r0 = 0x1A1F88; r1 = b[r0]; r1 |= 64; b[r0] = r1; rts
 *   →  c0 ff 88 1f 1a 00 01 60 11 b3 09 60 20 00
 * Assembler `r0 = 0x1A1F88` picks short imm, not stock 6B.
 * Keep stock long-imm bytes + mnemonics for load/or/store/rts.
 */
__asm__(
".globl FUN_01e023ae\n"
".type FUN_01e023ae, @function\n"
"FUN_01e023ae:\n"
".byte 0xc0, 0xff, 0x88, 0x1f, 0x1a, 0x00\n" /* r0 = 0x1A1F88 (stock 6B) */
"\tr1 = b[r0 + 0] (u)\n"
"\tr1 |= 64\n"
"\tb[r0 + 0] = r1\n"
"\trts\n"
);
