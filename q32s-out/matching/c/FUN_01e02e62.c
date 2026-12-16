/* MATCHING — push; r1=0x4A70; r1=[r1+136]; ifnz call r1; pop */
__asm__(
".globl FUN_01e02e62\n"
".type FUN_01e02e62, @function\n"
"FUN_01e02e62:\n"
"\t[--sp] = rets\n"
".byte 0xc1, 0xff, 0x70, 0x4a, 0x00, 0x00\n"
"\tr1 = [r1 + 136]\n"
"\tif (r1 == 0) goto 1f\n"
"\tcall r1\n"
"1:\tpc = [sp++]\n"
);
