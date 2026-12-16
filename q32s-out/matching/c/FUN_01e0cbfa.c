/* MATCHING — r0=0x4A70; r1=1; b[r0+33]=r1; b[r0+113]=r1; rts */
__asm__(
".globl FUN_01e0cbfa\n"
".type FUN_01e0cbfa, @function\n"
"FUN_01e0cbfa:\n"
".byte 0xc0, 0xff, 0x70, 0x4a, 0x00, 0x00\n"
"\tr1 = 1\n"
"\tb[r0 + 33] = r1\n"
"\tb[r0 + 113] = r1\n"
"\trts\n"
);
