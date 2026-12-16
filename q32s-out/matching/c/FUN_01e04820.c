/* MATCHING — stock TK5 1.20 FUN_01e04820 @ 0x1e04820 size=2
 * Empty epilogue: pc = [sp++] (bytes 30 00).
 * Clang return/rts emits 20 00 — keep this q32s mnemonic form.
 */
__asm__(
".globl FUN_01e04820\n"
".type FUN_01e04820, @function\n"
"FUN_01e04820:\n"
"\tpc = [sp++]\n"
);
