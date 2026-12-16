/* MATCHING — push; if [r0]!=1 skip store3+call; pop
 * stock far-branch 11 e0 03 10; rel call d7 16
 */
__asm__(
".globl FUN_01e31dae\n"
".type FUN_01e31dae, @function\n"
"FUN_01e31dae:\n"
"\t[--sp] = rets\n"
"\tr1 = [r0 + 0]\n"
".byte 0x11, 0xe0, 0x03, 0x10\n"
"\t[r0 + 0] = 3\n"
".byte 0xd7, 0x16\n"
"\tpc = [sp++]\n"
);
