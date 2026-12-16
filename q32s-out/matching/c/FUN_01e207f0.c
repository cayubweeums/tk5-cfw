/* MATCHING — r1=0x3AB0; load +204; two [r1+8]; r2=1000; r0*=r2; goto r1 */
__asm__(
".globl FUN_01e207f0\n"
".type FUN_01e207f0, @function\n"
"FUN_01e207f0:\n"
".byte 0xc1, 0xff, 0xb0, 0x3a, 0x00, 0x00\n" /* r1 = 0x3AB0 (stock 6B) */
"\tr1 = [r1 + 204]\n"
"\tr1 = [r1 + 8]\n"
"\tr1 = [r1 + 8]\n"
".byte 0x02, 0xfb, 0xe8, 0x03\n" /* r2 = 1000 (stock 4B) */
"\tr0 = r0 * r2\n"
"\tgoto r1\n"
);
