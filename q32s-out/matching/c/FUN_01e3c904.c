/* MATCHING — stock TK5 1.20 FUN_01e3c904 @ 0x1E3C904 size=18
 * r1 = 0x1148; r2 = b[r1+12](u); if r2!=0 skip; r2 = h[r1+10](u); r0 += r2; h[r1+10] = r0; rts
 * →  c1 ff 48 11 00 00 c2 62 03 34 52 52 20 09 58 52 20 00
 * Assembler `r1 = 0x1148` picks short imm, not stock 6B c1ff.
 * Keep stock long-imm bytes + mnemonics for load/branch/add/store/rts.
 */
__asm__(
".globl FUN_01e3c904\n"
".type FUN_01e3c904, @function\n"
"FUN_01e3c904:\n"
".byte 0xc1, 0xff, 0x48, 0x11, 0x00, 0x00\n" /* r1 = 0x1148 (stock 6B) */
"\tr2 = b[r1 + 12] (u)\n"
"\tif (r2 != 0) goto 1f\n"
"\tr2 = h[r1 + 10] (u)\n"
"\tr0 += r2\n"
"\th[r1 + 10] = r0\n"
"1:\trts\n"
);
