/* MATCHING — [r4+0]=r0; r0=b[r4+22](u); r0|=64; b[r4+22]=r0; r0=0x1E0B256
 * stock 0848606910b36869c0ff56b2e001 — abs-lit module __asm__, stock 6B imm as .byte
 */
__asm__(
".globl FUN_01e143e8\n"
".type FUN_01e143e8, @function\n"
"FUN_01e143e8:\n"
"\t[r4 + 0] = r0\n"
"\tr0 = b[r4 + 22] (u)\n"
"\tr0 |= 64\n"
"\tb[r4 + 22] = r0\n"
".byte 0xc0, 0xff, 0x56, 0xb2, 0xe0, 0x01\n" /* r0 = 0x1E0B256 (stock 6B) */
);
