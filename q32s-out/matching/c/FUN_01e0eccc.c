/* MATCHING — r0=10; r1=1; call; call; goto */
__asm__(
".globl FUN_01e0eccc\n"
".type FUN_01e0eccc, @function\n"
"FUN_01e0eccc:\n"
"\tr0 = 10\n"
"\tr1 = 1\n"
".byte 0x36, 0x16\n"
".byte 0x1c, 0x15\n"
".byte 0x09, 0x18\n"
);
