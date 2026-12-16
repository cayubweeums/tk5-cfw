/* MATCHING — push; r4=r2; r2=r1; r1=r4; call rel; r0=r4; {pc,r4}=[sp++] */
__asm__(
".globl FUN_01e0251a\n"
".type FUN_01e0251a, @function\n"
"FUN_01e0251a:\n"
"\t[--sp] = {rets, r4}\n"
"\tr4 = r2\n"
"\tr2 = r1\n"
"\tr1 = r4\n"
".byte 0xd6, 0x15\n"
"\tr0 = r4\n"
"\t{pc, r4} = [sp++]\n"
);
