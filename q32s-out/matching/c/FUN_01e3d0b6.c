/* MATCHING — if flag nibble!=2 set+call; stock .byte call; closed pc++ */
__asm__(
".globl FUN_01e3d0b6\n"
".type FUN_01e3d0b6, @function\n"
"FUN_01e3d0b6:\n"
"\t[--sp] = rets\n"
"\tr2 = [r0 + 0]\n"
"\tr3 = b[r2 + 344] (u)\n"
"\tr3 &= 4294967294\n"
"\tif (r3 == 2) goto 1f\n"
"\tr3 = 2\n"
"\tb[r2 + 344] = r3\n"
".byte 0xe2, 0x17\n"
"1:\tpc = [sp++]\n"
);
