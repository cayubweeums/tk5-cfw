/* MATCHING — push; r0=0x4240; r0=[r0+80]; if0 skip call; call; pop pc */
__asm__(
".globl FUN_01e00e34\n"
".type FUN_01e00e34, @function\n"
"FUN_01e00e34:\n"
"\t[--sp] = rets\n"
".byte 0xc0, 0xff, 0x40, 0x42, 0x00, 0x00\n"
"\tr0 = [r0 + 80]\n"
"\tif (r0 == 0) goto 1f\n"
".byte 0xe4, 0x17\n"
"1:\tpc = [sp++]\n"
);
