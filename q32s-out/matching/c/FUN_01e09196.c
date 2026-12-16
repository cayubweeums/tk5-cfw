/* MATCHING — abs-lit r0; goto rel; then two loads (stock 16B) */
__asm__(
".globl FUN_01e09196\n"
".type FUN_01e09196, @function\n"
"FUN_01e09196:\n"
".byte 0xc0, 0xff, 0x04, 0x66, 0xe3, 0x01\n"
".byte 0x0d, 0x18\n"
"\tr0 = [r4 + 812]\n"
"\tr1 = [r4 + 552]\n"
);
