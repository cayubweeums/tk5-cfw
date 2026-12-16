/* MATCHING — clear b[0x1148+15]; store r0/1e6 and 10 into table bytes */
__asm__(
".globl FUN_01e3a5f8\n"
".type FUN_01e3a5f8, @function\n"
"FUN_01e3a5f8:\n"
".byte 0xc1, 0xff, 0x48, 0x11, 0x00, 0x00\n"
"\tr2 = 0\n"
"\tb[r1 + 15] = r2\n"
".byte 0xc2, 0xff, 0x40, 0x42, 0x0f, 0x00\n"
"\tr0 = r0 / r2 (u)\n"
"\tb[r1 + 6] = r0\n"
"\tr0 = 10\n"
"\tb[r1 + 7] = r0\n"
"\trts\n"
);
