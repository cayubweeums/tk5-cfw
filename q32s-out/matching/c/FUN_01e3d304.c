/* MATCHING — abs load; ifnz call10; stock .byte call; closed pc++ */
__asm__(
".globl FUN_01e3d304\n"
".type FUN_01e3d304, @function\n"
"FUN_01e3d304:\n"
"\t[--sp] = rets\n"
".byte 0xc0, 0xff, 0x04, 0x52, 0x00, 0x00\n"
"\tr0 = [r0 + 0]\n"
"\tr0 = [r0 + 20]\n"
"\tr1 = b[r0 + 620] (u)\n"
"\tif (r1 == 0) goto 1f\n"
"\tr1 = 10\n"
".byte 0xd3, 0x17\n"
"1:\tpc = [sp++]\n"
);
