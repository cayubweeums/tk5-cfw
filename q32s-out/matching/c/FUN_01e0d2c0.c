/* MATCHING — b[r14+248]=r15; r6=r13; goto relative (stock 6f 18) */
__asm__(
".globl FUN_01e0d2c0\n"
".type FUN_01e0d2c0, @function\n"
"FUN_01e0d2c0:\n"
"\tb[r14 + 248] = r15\n"
"\tr6 = r13\n"
".byte 0x6f, 0x18\n"
);
