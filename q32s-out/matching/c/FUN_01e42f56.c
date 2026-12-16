/* MATCHING — abs 0x3AB0; ifnz call [slot+20] */
__asm__(
".globl FUN_01e42f56\n"
".type FUN_01e42f56, @function\n"
"FUN_01e42f56:\n"
"\t[--sp] = rets\n"
".byte 0xc2, 0xff, 0xb0, 0x3a, 0x00, 0x00\n"
"\tr2 = [r2 + 160]\n"
"\tif (r2 == 0) goto 1f\n"
"\tr2 = [r2 + 20]\n"
"\tif (r2 == 0) goto 1f\n"
"\tcall r2\n"
"1:\tpc = [sp++]\n"
);
