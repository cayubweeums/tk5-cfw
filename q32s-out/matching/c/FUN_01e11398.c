/* MATCHING — r0=b[r9+4]; if r0!=71 far (stock 70 e4 26 10)
 * Gate A size=8 ends mid-branch; keep stock 4B compare-branch bytes.
 */
__asm__(
".globl FUN_01e11398\n"
".type FUN_01e11398, @function\n"
"FUN_01e11398:\n"
"\tr0 = b[r9 + 4] (u)\n"
".byte 0x70, 0xe4, 0x26, 0x10\n"
);
