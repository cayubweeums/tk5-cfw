/* MATCHING — abs 0x3EA0; if nibble nonzero call1; pop */
__asm__(
".globl FUN_01e00df2\n"
".type FUN_01e00df2, @function\n"
"FUN_01e00df2:\n"
"\t[--sp] = rets\n"
".byte 0xc0, 0xff, 0xa0, 0x3e, 0x00, 0x00\n"
"\tr0 = [r0 + 44]\n"
"\tr0 = b[r0 + 12] (u)\n"
".byte 0x60, 0xff, 0x0f, 0x09, 0x02, 0x00\n"
"\tr0 = 1\n"
".byte 0x9a, 0x17\n"
"\tpc = [sp++]\n"
);
