/* MATCHING — clz64-style: if r1!=0 clz(r1); else clz(r0)|32; rts */
__asm__(
".globl FUN_01e2acfc\n"
".type FUN_01e2acfc, @function\n"
"FUN_01e2acfc:\n"
"\tif (r1 == 0) goto 1f\n"
"\tr0 = clz(r1)\n"
"\trts\n"
"1:\tr0 = clz(r0)\n"
"\tr0 |= 32\n"
"\trts\n"
);
