/* MATCHING — if r0!=0 rel; r0=0; b[r3+264]=r0; call; goto */
__asm__(
".globl FUN_01e0e900\n"
".type FUN_01e0e900, @function\n"
"FUN_01e0e900:\n"
".byte 0x2c, 0x31\n"
"\tr0 = 0\n"
"\tb[r3 + 264] = r0\n"
".byte 0x9d, 0x16\n"
".byte 0x15, 0x18\n"
);
