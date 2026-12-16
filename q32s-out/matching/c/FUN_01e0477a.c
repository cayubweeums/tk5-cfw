/* MATCHING — twin pack wrapper: push; call; ifnz abs+call; pop */
__asm__(
".globl FUN_01e0477a\n"
".type FUN_01e0477a, @function\n"
"FUN_01e0477a:\n"
"\t[--sp] = rets\n"
".byte 0x98, 0x14\n"
"\tif (r0 == 0) goto 1f\n"
".byte 0xc1, 0xff, 0xe8, 0x2e, 0x00, 0x00\n"
"\tr0 = 33\n"
"\tr2 = 20\n"
".byte 0xec, 0x14\n"
"1:\tpc = [sp++]\n"
);
