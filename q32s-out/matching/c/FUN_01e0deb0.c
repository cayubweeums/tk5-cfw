/* MATCHING — if r0==0 far; r5=sp+400; goto rel */
__asm__(
".globl FUN_01e0deb0\n"
".type FUN_01e0deb0, @function\n"
"FUN_01e0deb0:\n"
".byte 0x00, 0xe0, 0x7c, 0x0c\n"
"\tr5 = sp + 400\n"
".byte 0x69, 0x1f\n"
);
