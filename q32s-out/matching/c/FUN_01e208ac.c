/* MATCHING — push r4; call(17,132); then tail-goto with r0=0 r2=1 r1=saved */
__asm__(
".globl FUN_01e208ac\n"
".type FUN_01e208ac, @function\n"
"FUN_01e208ac:\n"
"\t[--sp] = {rets, r4}\n"
"\tr4 = r0\n"
"\tr0 = 17\n"
"\tr1 = 132\n"
".byte 0x7f, 0x17\n"
"\tr0 = 0\n"
"\tr2 = 1\n"
"\tr1 = r4\n"
"\t{rets, r4} = [sp++]\n"
".byte 0xa3, 0x1f\n"
);
