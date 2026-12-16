/* MATCHING — init window/range fields; closed rts */
__asm__(
".globl FUN_01e33b00\n"
".type FUN_01e33b00, @function\n"
"FUN_01e33b00:\n"
"\tr3 = 0\n"
"\t[r0 + 24] = r3\n"
"\t[r0 + 20] = r3\n"
"\t[r0 + 0] = r1\n"
"\t[r0 + 8] = r1\n"
"\t[r0 + 12] = r1\n"
"\t[r0 + 16] = r1\n"
"\tr1 += r2\n"
"\t[r0 + 4] = r1\n"
"\t[r0 + 28] = r2\n"
"\t[r0 + 32] = r3\n"
"\trts\n"
);
