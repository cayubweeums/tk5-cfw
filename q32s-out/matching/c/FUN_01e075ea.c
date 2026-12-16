/* MATCHING — stock TK5 1.20 FUN_01e075ea @ 0x1e075ea size=10
 * r0 = 0xB10; r0 = b[r0+1] (u); rts  →  c0 ff 10 0b 00 00 10 60 20 00
 * Naive C *(u8*)0xB11 / p[1] emits short abs load (00 fb 11 0b …).
 * Assembler `r0 = 0xB10` also picks short imm (00 fb 10 0b), not stock 6B.
 * Keep stock long-imm bytes + mnemonics for indexed load / rts.
 */
__asm__(
".globl FUN_01e075ea\n"
".type FUN_01e075ea, @function\n"
"FUN_01e075ea:\n"
".byte 0xc0, 0xff, 0x10, 0x0b, 0x00, 0x00\n" /* r0 = 0xB10 (stock 6B) */
"\tr0 = b[r0 + 1] (u)\n"
"\trts\n"
);
