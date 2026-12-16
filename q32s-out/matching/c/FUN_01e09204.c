/* MATCHING — abs fill loop @0x253C: r1=[r0+552]; r2=0; while(r2!=80){[r0+r2+560]=r1; r2+=4}; rts
 * stock c0ff3c25000001f628020270041803b411f63032428002e5fa1f2000 — abs-lit module __asm__
 */
__asm__(
".globl FUN_01e09204\n"
".type FUN_01e09204, @function\n"
"FUN_01e09204:\n"
".byte 0xc0, 0xff, 0x3c, 0x25, 0x00, 0x00\n" /* r0 = 0x253C (stock 6B) */
"\tr1 = [r0 + 552]\n"
"\tr2 = 0\n"
"\tgoto 2f\n"
"1:\tr3 = r2 + r0\n"
"\t[r3 + 560] = r1\n"
"\tr2 += 4\n"
"2:\tif (r2 != 80) goto 1b\n"
"\trts\n"
);
