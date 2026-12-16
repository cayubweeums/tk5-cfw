/* MATCHING — LE pack 4 bytes @ r0+r1 via insert; closed rts */
__asm__(
".globl FUN_01e2ca9c\n"
".type FUN_01e2ca9c, @function\n"
"FUN_01e2ca9c:\n"
"\tr1 += r0\n"
"\tr2 = b[r1 + 1] (u)\n"
"\tr0 = b[r1 + 0] (u)\n"
"\tr3 = b[r1 + 2] (u)\n"
"\tr1 = b[r1 + 3] (u)\n"
"\tr0 <= insert(r2, p:8, l:8)\n"
"\tr0 <= insert(r3, p:16, l:8)\n"
"\tr0 <= insert(r1, p:24, l:8)\n"
"\trts\n"
);
