/* MATCHING — stock TK5 1.20 FUN_01e2f984 @ 0x1E2F984 size=14
 * r1 = 0x1104; r1 = [r1]; b[r1+320] = r0; rts
 * →  c1 ff 04 11 00 00 01 42 10 f9 40 11 20 00
 * Assembler `r1 = 0x1104` picks short imm, not stock 6B c1ff.
 * Keep stock long-imm bytes + mnemonics for load / store / rts.
 */
__asm__(
".globl FUN_01e2f984\n"
".type FUN_01e2f984, @function\n"
"FUN_01e2f984:\n"
".byte 0xc1, 0xff, 0x04, 0x11, 0x00, 0x00\n" /* r1 = 0x1104 (stock 6B) */
"\tr1 = [r1 + 0]\n"
"\tb[r1 + 320] = r0\n"
"\trts\n"
);
