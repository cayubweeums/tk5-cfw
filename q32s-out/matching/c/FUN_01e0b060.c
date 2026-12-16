/* MATCHING — stock TK5 1.20 FUN_01e0b060 @ 0x1e0b060 size=2
 * Empty epilogue: pc = [sp++] (bytes 30 00).
 * Clang return/rts emits 20 00 — keep this q32s mnemonic form.
 */
__asm__(
".globl FUN_01e0b060\n"
".type FUN_01e0b060, @function\n"
"FUN_01e0b060:\n"
"\tpc = [sp++]\n"
);
