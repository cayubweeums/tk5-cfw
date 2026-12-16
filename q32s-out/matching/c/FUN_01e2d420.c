/* MATCHING — r1=0x1FC0; goto relative (stock f6 1f) */
__asm__(
".globl FUN_01e2d420\n"
".type FUN_01e2d420, @function\n"
"FUN_01e2d420:\n"
".byte 0xc1, 0xff, 0xc0, 0x1f, 0x00, 0x00\n"
".byte 0xf6, 0x1f\n"
);
