/* MATCHING — abs counter; ifnz call then dec; stock .byte */
__asm__(
".globl FUN_01e17ef0\n"
".type FUN_01e17ef0, @function\n"
"FUN_01e17ef0:\n"
"\t[--sp] = {rets, r4}\n"
".byte 0xc1, 0xff, 0xb0, 0x3a, 0x00, 0x00\n"
"\tr1 = [r1 + 184]\n"
"\tr4 = r1 + 190\n"
"\tr1 = b[r4 + 0] (u)\n"
"\tif (r1 == 0) goto 1f\n"
".byte 0xcf, 0x17\n"
"\tif (r0 == 0) goto 1f\n"
"\tr0 = b[r4 + 0] (u)\n"
"\tr0 += -1\n"
"\tb[r4 + 0] = r0\n"
"1:\t{pc, r4} = [sp++]\n"
);
