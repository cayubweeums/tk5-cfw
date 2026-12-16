/* MATCHING — if b[0x840]!=r0 store + insert nibble into b[0x1A181A] */
__asm__(
".globl FUN_01e004c8\n"
".type FUN_01e004c8, @function\n"
"FUN_01e004c8:\n"
".byte 0xc1, 0xff, 0x40, 0x08, 0x00, 0x00\n"
"\tr2 = b[r1 + 0] (u)\n"
"\tif (r2 == r0) goto 1f\n"
"\tb[r1 + 0] = r0\n"
".byte 0xc1, 0xff, 0x1b, 0x18, 0x1a, 0x00\n"
"\tr2 = b[r1 + 0] (u)\n"
"\tr2 = r2 & 15\n"
"\tr2 <= insert(r0, p:4, l:8)\n"
"\tb[r1 + 0] = r2\n"
"1:\trts\n"
);
