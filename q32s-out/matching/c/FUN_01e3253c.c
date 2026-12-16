/* MATCHING — r3=rets; r3=0; goto relative (stock 7f 1f) */
__asm__(
".globl FUN_01e3253c\n"
".type FUN_01e3253c, @function\n"
"FUN_01e3253c:\n"
"\tr3 = rets\n"
"\tr3 = 0\n"
".byte 0x7f, 0x1f\n"
);
