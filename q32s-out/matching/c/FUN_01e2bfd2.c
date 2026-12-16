/* MATCHING — compare nested ptr vs slot+8; ret nonzero; closed rts */
__asm__(
".globl FUN_01e2bfd2\n"
".type FUN_01e2bfd2, @function\n"
"FUN_01e2bfd2:\n"
"\tr1 = [r0 + 0]\n"
"\tif (r1 == 0) goto 1f\n"
"\tr1 = [r0 + 4]\n"
"\tr1 = [r1 + 0]\n"
"\tr0 = [r0 + 8]\n"
"\tif (r1 != r0) goto 2f\n"
"\tgoto 3f\n"
"1:\tr1 = r0 + 8\n"
"3:\tr1 = [r1 + 0]\n"
"2:\tr0 = 1\n"
"\tif (r1 != 0) goto 4f\n"
"\tr0 = 0\n"
"4:\trts\n"
);
