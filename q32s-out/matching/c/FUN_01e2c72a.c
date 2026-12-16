/* MATCHING — push; call FUN_01e2c62a (stock rel); if0 ret0; else r0=h[r0+8]; pop */
__asm__(
".globl FUN_01e2c72a\n"
".type FUN_01e2c72a, @function\n"
"FUN_01e2c72a:\n"
"\t[--sp] = rets\n"
".byte 0x7e, 0x17\n"
"\tif (r0 == 0) goto 1f\n"
"\tr0 = h[r0 + 8] (u)\n"
"\tpc = [sp++]\n"
"1:\tr0 = 0\n"
"\tpc = [sp++]\n"
);
