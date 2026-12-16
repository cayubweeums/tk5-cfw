/* MATCHING — call; load half from abs; call; ret; stock .byte */
__asm__(
".globl FUN_01e08916\n"
".type FUN_01e08916, @function\n"
"FUN_01e08916:\n"
"\t[--sp] = {rets, r4}\n"
".byte 0xea, 0x17\n"
".byte 0xc0, 0xff, 0xb0, 0x3a, 0x00, 0x00\n"
"\tr0 = [r0 + 300]\n"
"\tif (r0 == 0) goto 1f\n"
"\tr4 = h[r0 + 196] (u)\n"
"\tgoto 2f\n"
"1:\tr4 = 0\n"
"2:\n"
".byte 0xe9, 0x17\n"
"\tr0 = r4\n"
"\t{pc, r4} = [sp++]\n"
);
