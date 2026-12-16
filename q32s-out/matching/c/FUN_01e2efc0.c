/* MATCHING — push; shuffle r2/r3/r4; pop; goto relative (stock bc 1f) */
__asm__(
".globl FUN_01e2efc0\n"
".type FUN_01e2efc0, @function\n"
"FUN_01e2efc0:\n"
"\t[--sp] = {rets, r4}\n"
"\tr4 = r2\n"
"\tr2 = r3\n"
"\tr3 = r4\n"
"\t{rets, r4} = [sp++]\n"
".byte 0xbc, 0x1f\n"
);
