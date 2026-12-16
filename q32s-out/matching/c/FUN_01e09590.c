/* MATCHING — stock TK5 1.20 FUN_01e09590 @ 0x1e09590 size=14
 * r0 = 0x1A1818; r0 = b[r0+0] (u); r0 = uextra(r0, p:3, l:1); rts
 * → c0 ff 19 18 1a 00 00 60 81 fd 18 00 20 00
 * Charge flag: (b[0x1A1818] >> 3) & 1. Assembler short-imm ≠ stock 6B abs.
 */
__asm__(
".globl FUN_01e09590\n"
".type FUN_01e09590, @function\n"
"FUN_01e09590:\n"
".byte 0xc0, 0xff, 0x19, 0x18, 0x1a, 0x00\n" /* r0 = 0x1A1818 (stock 6B) */
"\tr0 = b[r0 + 0] (u)\n"
"\tr0 = uextra(r0, p:3, l:1)\n"
"\trts\n"
);
