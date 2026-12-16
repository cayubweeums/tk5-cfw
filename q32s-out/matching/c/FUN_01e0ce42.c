/* MATCHING — r1=[r9+192]; if0 far; call r1; goto rel */
__asm__(
".globl FUN_01e0ce42\n"
".type FUN_01e0ce42, @function\n"
"FUN_01e0ce42:\n"
"\tr1 = [r9 + 192]\n"
".byte 0x01, 0xe0, 0xd9, 0x01\n"
"\tcall r1\n"
".byte 0xd8, 0x19\n"
);
