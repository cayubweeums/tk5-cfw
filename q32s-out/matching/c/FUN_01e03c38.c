/* MATCHING — nibble extract / parity-ish; closed rts */
__asm__(
".globl FUN_01e03c38\n"
".type FUN_01e03c38, @function\n"
"FUN_01e03c38:\n"
"\tif (r1 != 1) goto 1f\n"
"\tr0 += 28\n"
"\tr0 = r0.b0 (u)\n"
"\trts\n"
"1:\tr0 = 1\n"
"\tif (r1 > 6) goto 2f\n"
"\tr0 = 0\n"
"2:\tr0 += r1\n"
"\tr0 = r0 & 1\n"
"\tr0 = r0 ^ 31\n"
"\trts\n"
);
