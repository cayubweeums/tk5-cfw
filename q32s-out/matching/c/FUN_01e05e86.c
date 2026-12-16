/* MATCHING — closed rts: init 5-word struct if r0!=0; stock .byte for +0xffffffff */
__asm__(
".globl FUN_01e05e86\n"
".type FUN_01e05e86, @function\n"
"FUN_01e05e86:\n"
"\tif (r0 == 0) goto 1f\n"
"\tr1 = 2147483648\n"
"\t[r0 + 0] = r1\n"
".byte 0x42, 0xfb, 0xff, 0x1f\n"
"\t[r0 + 4] = r2\n"
"\t[r0 + 8] = r1\n"
"\t[r0 + 12] = r2\n"
"\t[r0 + 16] = 10\n"
"1:\trts\n"
);
