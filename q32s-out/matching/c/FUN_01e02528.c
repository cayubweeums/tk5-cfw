/* MATCHING — push; r4=r2; r2=r1; r1=r4; call rel; r0=r4; {pc,r4}=[sp++] */
__asm__(
".globl FUN_01e02528\n"
".type FUN_01e02528, @function\n"
"FUN_01e02528:\n"
"\t[--sp] = {rets, r4}\n"
"\tr4 = r2\n"
"\tr2 = r1\n"
"\tr1 = r4\n"
".byte 0xb4, 0x14\n"
"\tr0 = r4\n"
"\t{pc, r4} = [sp++]\n"
);
