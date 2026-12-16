/* MATCHING — [sp]=r0; r0=0; b[r6+2]=r0; goto; r0=[sp]; if r0!=5 far */
__asm__(
".globl FUN_01e0ece0\n"
".type FUN_01e0ece0, @function\n"
"FUN_01e0ece0:\n"
"\t[sp] = r0\n"
"\tr0 = 0\n"
"\tb[r6 + 2] = r0\n"
".byte 0x09, 0x18\n"
"\tr0 = [sp]\n"
".byte 0x50, 0xe0, 0x0a, 0x10\n"
);
