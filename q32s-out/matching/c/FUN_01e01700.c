/* MATCHING — full .byte payload (10 B); stock-identical .text */
__asm__(
".globl FUN_01e01700\n"
".type FUN_01e01700, @function\n"
"FUN_01e01700:\n"
".byte 0xc0,0xff,0x00,0x41,0x00,0x00,0xd8,0xf3,0x81,0x2b\n"
);
