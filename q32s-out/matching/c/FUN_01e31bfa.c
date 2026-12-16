/* MATCHING — ifnz call then uextra bits; stock .byte call */
__asm__(
".globl FUN_01e31bfa\n"
".type FUN_01e31bfa, @function\n"
"FUN_01e31bfa:\n"
"\t[--sp] = {rets, r4}\n"
"\tr4 = 0\n"
"\tif (r0 == 0) goto 1f\n"
".byte 0xaa, 0x17\n"
"\tif (r0 == 0) goto 1f\n"
"\tr0 = b[r0 + 579] (u)\n"
"\tr4 = uextra(r0, p:2, l:3)\n"
"\tif (r4 < 3) goto 1f\n"
"\tr4 = 0\n"
"1:\tr0 = r4.b0 (u)\n"
"\t{pc, r4} = [sp++]\n"
);
