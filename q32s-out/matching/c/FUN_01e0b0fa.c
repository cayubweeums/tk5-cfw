/* MATCHING — abs MMIO spin @0x1E3100; OR64; ret low-half of [base+4]
 * r0=0x1E3100; loop: r1=[r0]; r1=r1.b0(s); ifs(r1>-1) goto loop;
 * r1=[r0+4]; nop; [r0+0]|=64; r0=r1.l(u); rts
 */
__asm__(
".globl FUN_01e0b0fa\n"
".type FUN_01e0b0fa, @function\n"
"FUN_01e0b0fa:\n"
".byte 0xc0, 0xff, 0x00, 0x31, 0x1e, 0x00\n" /* r0 = 0x1E3100 (stock 6B) */
"1:\tr1 = [r0 + 0]\n"
"\tr1 = r1.b0 (s)\n"
"\tifs (r1 > -1) goto 1b\n"
"\tr1 = [r0 + 4]\n"
"\tnop\n"
"\t[r0 + 0] |= 64\n"
"\tr0 = r1.l (u)\n"
"\trts\n"
);
