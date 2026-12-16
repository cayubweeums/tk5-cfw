/* MATCHING — ifs r0<0 skip; abs table[r0] byte=255; rts */
__asm__(
".globl FUN_01e2f874\n"
".type FUN_01e2f874, @function\n"
"FUN_01e2f874:\n"
"\tifs (r0 < 0) goto 1f\n"
".byte 0xc1, 0xff, 0x6c, 0x24, 0x00, 0x00\n"
"\tr0 = [r1+r0<<2]\n"
"\t[r0 + 0] = 255\n"
"1:\trts\n"
);
