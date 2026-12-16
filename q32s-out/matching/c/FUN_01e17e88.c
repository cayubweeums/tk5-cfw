/* MATCHING — call; ifnz bump abs counter; stock .byte call+imm */
__asm__(
".globl FUN_01e17e88\n"
".type FUN_01e17e88, @function\n"
"FUN_01e17e88:\n"
"\t[--sp] = rets\n"
".byte 0xc3, 0x17\n"
"\tif (r0 == 0) goto 1f\n"
".byte 0xc1, 0xff, 0xb0, 0x3a, 0x00, 0x00\n"
"\tr1 = [r1 + 184]\n"
"\tr2 = b[r1 + 190] (u)\n"
"\tr2 += 1\n"
"\tb[r1 + 190] = r2\n"
"1:\tpc = [sp++]\n"
);
