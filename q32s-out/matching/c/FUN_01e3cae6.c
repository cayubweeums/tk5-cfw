/* MATCHING — r2=0x4E74; r3=[r2+0]; r2=r1; r1=r0; r0=2; goto r3 */
__asm__(
".globl FUN_01e3cae6\n"
".type FUN_01e3cae6, @function\n"
"FUN_01e3cae6:\n"
".byte 0xc2, 0xff, 0x74, 0x4e, 0x00, 0x00\n" /* r2 = 0x4E74 (stock 6B) */
"\tr3 = [r2 + 0]\n"
"\tr2 = r1\n"
"\tr1 = r0\n"
"\tr0 = 2\n"
"\tgoto r3\n"
);
