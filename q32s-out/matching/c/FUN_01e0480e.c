/* MATCHING — twin of 0478e; push; call; ifnz abs+tail-call */
__asm__(
".globl FUN_01e0480e\n"
".type FUN_01e0480e, @function\n"
"FUN_01e0480e:\n"
"\t[--sp] = rets\n"
".byte 0x4e, 0x14\n"
".byte 0x06, 0x20\n"
".byte 0xc1, 0xff, 0x10, 0x2f, 0x00, 0x00\n"
"\tr0 = 35\n"
"\tr2 = 20\n"
".byte 0xa2, 0x14\n"
);
