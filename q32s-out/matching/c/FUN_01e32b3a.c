/* MATCHING — push rets; r1=rets; call relative (stock 26 17); pop pc */
__asm__(
".globl FUN_01e32b3a\n"
".type FUN_01e32b3a, @function\n"
"FUN_01e32b3a:\n"
"\t[--sp] = rets\n"
"\tr1 = rets\n"
".byte 0x26, 0x17\n"
"\tpc = [sp++]\n"
);
