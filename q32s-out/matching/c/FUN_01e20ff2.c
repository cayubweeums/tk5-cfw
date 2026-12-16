/* MATCHING — push; r1=r0; r0=49; stock call; ret (r0!=0)?1:0 */
__asm__(
".globl FUN_01e20ff2\n"
".type FUN_01e20ff2, @function\n"
"FUN_01e20ff2:\n"
"\t[--sp] = rets\n"
"\tr1 = r0\n"
"\tr0 = 49\n"
".byte 0x10, 0x17\n"
"\tr1 = r0\n"
"\tr0 = 1\n"
"\tif (r1 != 0) goto 1f\n"
"\tr0 = 0\n"
"1:\tpc = [sp++]\n"
);
