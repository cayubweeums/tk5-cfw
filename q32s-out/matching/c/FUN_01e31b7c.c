/* MATCHING — if0 skip; call; ifnz OR2 into b[+579]; call; pop */
__asm__(
".globl FUN_01e31b7c\n"
".type FUN_01e31b7c, @function\n"
"FUN_01e31b7c:\n"
"\t[--sp] = rets\n"
"\tif (r0 == 0) goto 1f\n"
".byte 0xea, 0x17\n"
"\tif (r0 == 0) goto 1f\n"
"\tr1 = b[r0 + 579] (u)\n"
"\tr1 |= 2\n"
"\tb[r0 + 579] = r1\n"
".byte 0xed, 0x17\n"
"1:\tpc = [sp++]\n"
);
