/* MATCHING — stock TK5 1.20 FUN_01e10da0 @ 0x1E10DA0 size=10
 * r0 = 0x80B7E0E0; r1 = r0 << 1; tbh [r1]
 *   →  c0 ff e0 e0 b7 80 41 c0 b1 00
 * Assembler short-imm for wide abs lit ≠ stock 6B; keep .byte imm + mnemonics.
 */
__asm__(
".globl FUN_01e10da0\n"
".type FUN_01e10da0, @function\n"
"FUN_01e10da0:\n"
".byte 0xc0, 0xff, 0xe0, 0xe0, 0xb7, 0x80\n" /* r0 = 0x80B7E0E0 (stock 6B) */
"\tr1 = r0 << 1\n"
"\ttbh [r1]\n"
);
