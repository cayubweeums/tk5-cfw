/* MATCHING — BE u16 store at p[idx]; rts */
__asm__(
".globl FUN_01e2e99a\n"
".type FUN_01e2e99a, @function\n"
"FUN_01e2e99a:\n"
"\tr3 = r2 >> 8\n"
"\tb[r0+r1] = r3\n"
"\tr1 += 1\n"
"\tr1 = r1.l (u)\n"
"\tb[r0+r1] = r2\n"
"\trts\n"
);
