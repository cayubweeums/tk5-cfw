/* MATCHING — r0=b[r4+14]; b[r6+307]=r0; goto relative (stock da 1e) */
__asm__(
".globl FUN_01e08b90\n"
".type FUN_01e08b90, @function\n"
"FUN_01e08b90:\n"
"\tr0 = b[r4 + 14] (u)\n"
"\tb[r6 + 307] = r0\n"
".byte 0xda, 0x1e\n"
);
