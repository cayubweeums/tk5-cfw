/* MATCHING — count divisors loop; closed {pc,r4} */
__asm__(
".globl FUN_01e44612\n"
".type FUN_01e44612, @function\n"
"FUN_01e44612:\n"
"\t[--sp] = {rets, r4}\n"
"\tr3 = 0\n"
"1:\tr4 = r3.b0 (u)\n"
"\tr4 += 1\n"
"\tr4 = r0 / r4 (u)\n"
"\tif (r4 <= r1) goto 2f\n"
"\tr3 += 1\n"
"\tr4 = r3.b0 (u)\n"
"\tif (r4 <= r2) goto 1b\n"
"2:\tr0 = r3.b0 (u)\n"
"\t{pc, r4} = [sp++]\n"
);
