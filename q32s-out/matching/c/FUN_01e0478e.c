/* MATCHING — push; call; ifnz abs+tail-call (no pop; size18) */
__asm__(
".globl FUN_01e0478e\n"
".type FUN_01e0478e, @function\n"
"FUN_01e0478e:\n"
"\t[--sp] = rets\n"
".byte 0x8e, 0x14\n"
".byte 0x06, 0x20\n"
".byte 0xc1, 0xff, 0xfc, 0x2e, 0x00, 0x00\n"
"\tr0 = 32\n"
"\tr2 = 20\n"
".byte 0xe2, 0x14\n"
);
