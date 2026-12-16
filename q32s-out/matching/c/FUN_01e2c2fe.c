/* MATCHING — r1=r0; r0=0x10C8; goto relative (stock f2 1f) */
__asm__(
".globl FUN_01e2c2fe\n"
".type FUN_01e2c2fe, @function\n"
"FUN_01e2c2fe:\n"
"\tr1 = r0\n"
".byte 0xc0, 0xff, 0xc8, 0x10, 0x00, 0x00\n"
".byte 0xf2, 0x1f\n"
);
