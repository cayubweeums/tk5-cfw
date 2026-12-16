/* MATCHING — push; r4=0x3EA0; r4=[r4+40]; r4=[r4+8]; ifnz call r4; pop */
__asm__(
".globl FUN_01e00baa\n"
".type FUN_01e00baa, @function\n"
"FUN_01e00baa:\n"
"\t[--sp] = {rets, r4}\n"
".byte 0xc4, 0xff, 0xa0, 0x3e, 0x00, 0x00\n"
"\tr4 = [r4 + 40]\n"
"\tr4 = [r4 + 8]\n"
"\tif (r4 == 0) goto 1f\n"
"\tcall r4\n"
"1:\t{pc, r4} = [sp++]\n"
);
