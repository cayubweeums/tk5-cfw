/* MATCHING — twin of 2fafc: insert 8-bit field into half @ [head+314] */
__asm__(
".globl FUN_01e2fb18\n"
".type FUN_01e2fb18, @function\n"
"FUN_01e2fb18:\n"
".byte 0xc1, 0xff, 0x04, 0x11, 0x00, 0x00\n"
"\tr1 = [r1 + 0]\n"
"\tr2 = h[r1 + 314] (u)\n"
"\tr0 = r0 << 8\n"
"\tr0 = r0 & 3840\n"
"\tr2 = r2 & 4294963455\n"
"\tr0 |= r2\n"
"\th[r1 + 314] = r0\n"
"\trts\n"
);
