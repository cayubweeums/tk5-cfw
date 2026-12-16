/* MATCHING — scale half@0x1148+10 into [obj+292] */
__asm__(
".globl FUN_01e3e840\n"
".type FUN_01e3e840, @function\n"
"FUN_01e3e840:\n"
".byte 0xc1, 0xff, 0x48, 0x11, 0x00, 0x00\n"
"\tr1 = h[r1 + 10] (u)\n"
"\tr1 = 0 - r1\n"
"\tr0 = [r0 + 0]\n"
"\tr1 = r1 << 20\n"
"\tr2 = 24000\n"
"\tr1 = r1 / r2 (s)\n"
"\t[r0 + 292] = r1\n"
"\trts\n"
);
