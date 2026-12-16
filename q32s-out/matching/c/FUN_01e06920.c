/* MATCHING — r4=r2; [r6]=r4; if r1!=r4 far */
__asm__(
".globl FUN_01e06920\n"
".type FUN_01e06920, @function\n"
"FUN_01e06920:\n"
"\tr4 = r2\n"
"\t[r6 + 0] = r4\n"
".byte 0x41, 0xf2, 0x20, 0x10\n"
);
