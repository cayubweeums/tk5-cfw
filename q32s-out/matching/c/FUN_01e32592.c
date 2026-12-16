/* MATCHING — clamp r2 floor=3; r3=rets; r3=1; goto relative (stock 51 1f) */
__asm__(
".globl FUN_01e32592\n"
".type FUN_01e32592, @function\n"
"FUN_01e32592:\n"
"\tif (r2 > 3) goto 1f\n"
"\tr2 = 3\n"
"1:\n"
"\tr3 = rets\n"
"\tr3 = 1\n"
".byte 0x51, 0x1f\n"
);
