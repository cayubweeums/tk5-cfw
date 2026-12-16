/* MATCHING — push; r1=0x3EA0; r1=[r1+264]; ifnz call [r1+8]; pop */
__asm__(
".globl FUN_01e16384\n"
".type FUN_01e16384, @function\n"
"FUN_01e16384:\n"
"\t[--sp] = rets\n"
".byte 0xc1, 0xff, 0xa0, 0x3e, 0x00, 0x00\n"
"\tr1 = [r1 + 264]\n"
"\tif (r1 == 0) goto 1f\n"
"\tr1 = [r1 + 8]\n"
"\tcall r1\n"
"1:\tpc = [sp++]\n"
);
