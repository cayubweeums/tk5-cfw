/* MATCHING — r0=0x1104; r0=[r0]; r1=0x1E00BE6; [r0+392]=r1; r0=r0+388; goto relative (stock eb 1f) */
__asm__(
".globl FUN_01e2fb48\n"
".type FUN_01e2fb48, @function\n"
"FUN_01e2fb48:\n"
".byte 0xc0, 0xff, 0x04, 0x11, 0x00, 0x00\n"
"\tr0 = [r0 + 0]\n"
".byte 0xc1, 0xff, 0xe6, 0x0b, 0xe0, 0x01\n"
"\t[r0 + 392] = r1\n"
"\tr0 = r0 + 388\n"
".byte 0xeb, 0x1f\n"
);
