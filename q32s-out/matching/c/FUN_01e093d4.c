/* MATCHING — abs store triple if flag; stock .byte call+imm */
__asm__(
".globl FUN_01e093d4\n"
".type FUN_01e093d4, @function\n"
"FUN_01e093d4:\n"
"\t[--sp] = rets\n"
".byte 0xc2, 0xff, 0xb0, 0x3a, 0x00, 0x00\n"
"\tr3 = b[r2 + 476] (u)\n"
"\tif (r3 == 0) goto 1f\n"
"\tr2 = r2 + 480\n"
"\t[r2 + 0] = r0\n"
"\th[r2 + 4] = r1\n"
"\tr0 = 0\n"
"\th[r2 + 6] = r0\n"
".byte 0xa9, 0x17\n"
"1:\tpc = [sp++]\n"
);
