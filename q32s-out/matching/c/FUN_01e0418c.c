/* MATCHING — push; stock call; ifnz abs+call; pop */
__asm__(
".globl FUN_01e0418c\n"
".type FUN_01e0418c, @function\n"
"FUN_01e0418c:\n"
"\t[--sp] = rets\n"
".byte 0x8f, 0x17\n"
"\tif (r0 == 0) goto 1f\n"
".byte 0xc1, 0xff, 0x24, 0x2b, 0x00, 0x00\n"
"\tr0 = 34\n"
"\tr2 = 8\n"
".byte 0xe3, 0x17\n"
"1:\tpc = [sp++]\n"
);
