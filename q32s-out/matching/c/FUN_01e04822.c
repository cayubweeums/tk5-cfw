/* MATCHING — twin pack wrapper: push; call; ifnz abs+call; pop */
__asm__(
".globl FUN_01e04822\n"
".type FUN_01e04822, @function\n"
"FUN_01e04822:\n"
"\t[--sp] = rets\n"
".byte 0x44, 0x14\n"
"\tif (r0 == 0) goto 1f\n"
".byte 0xc1, 0xff, 0x54, 0x30, 0x00, 0x00\n"
"\tr0 = 38\n"
"\tr2 = 20\n"
".byte 0x98, 0x14\n"
"1:\tpc = [sp++]\n"
);
