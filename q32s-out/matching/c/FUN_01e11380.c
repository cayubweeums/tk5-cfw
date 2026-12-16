/* MATCHING — pack stack bytes then stock far goto */
__asm__(
".globl FUN_01e11380\n"
".type FUN_01e11380, @function\n"
"FUN_01e11380:\n"
"\tr1 = r1 | 96\n"
"\tb[sp+166] = r1\n"
"\tb[sp+156] = r0\n"
"\tr0 = r0 >> 8\n"
"\tb[sp+157] = r0\n"
"\tr0 = sp + 12\n"
"\tr2 = 60\n"
".byte 0xcf, 0x1a\n"
);
