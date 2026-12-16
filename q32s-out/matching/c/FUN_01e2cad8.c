/* MATCHING — r1=r0; r0=0x1FC4; goto relative (stock f1 1f) */
__asm__(
".globl FUN_01e2cad8\n"
".type FUN_01e2cad8, @function\n"
"FUN_01e2cad8:\n"
"\tr1 = r0\n"
".byte 0xc0, 0xff, 0xc4, 0x1f, 0x00, 0x00\n"
".byte 0xf1, 0x1f\n"
);
