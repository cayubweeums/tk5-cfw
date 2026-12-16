/* MATCHING — low-nibble insert into half @ [head+314]; sibling of 2fb18 */
__asm__(
".globl FUN_01e2f992\n"
".type FUN_01e2f992, @function\n"
"FUN_01e2f992:\n"
".byte 0xc1, 0xff, 0x04, 0x11, 0x00, 0x00\n"
"\tr1 = [r1 + 0]\n"
"\tr2 = h[r1 + 314] (u)\n"
"\tr3 = r0 & 15\n"
"\tr2 = r2 & 65280\n"
"\tr2 |= r3\n"
"\tr0 = r0 << 4\n"
"\tr0 = r0.b0 (u)\n"
"\tr0 |= r2\n"
"\th[r1 + 314] = r0\n"
"\trts\n"
);
