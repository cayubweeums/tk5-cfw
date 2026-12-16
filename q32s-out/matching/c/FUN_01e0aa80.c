/* MATCHING — frame stores [r5+12/8/4/0]; r1=18; r2=0; r0=r4 (no rts) */
__asm__(
".globl FUN_01e0aa80\n"
".type FUN_01e0aa80, @function\n"
"FUN_01e0aa80:\n"
"\t[r5 + 12] = r11\n"
"\t[r5 + 8] = r7\n"
"\t[r5 + 4] = r11\n"
"\t[r5 + 0] = r10\n"
"\tr1 = 18\n"
"\tr2 = 0\n"
"\tr0 = r4\n"
);
