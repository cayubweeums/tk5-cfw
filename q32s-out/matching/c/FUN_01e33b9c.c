/* MATCHING — if0 ret0; else len=[r0+28]-[r0+24]; ret (len<r1)?0:len */
__asm__(
".globl FUN_01e33b9c\n"
".type FUN_01e33b9c, @function\n"
"FUN_01e33b9c:\n"
"\tif (r0 == 0) goto 2f\n"
"\tr2 = [r0 + 24]\n"
"\tr0 = [r0 + 28]\n"
"\tr2 = r0 - r2\n"
"\tr0 = 0\n"
"\tif (r2 < r1) goto 1f\n"
"\tr0 = r2\n"
"1:\trts\n"
"2:\tr0 = 0\n"
"\trts\n"
);
