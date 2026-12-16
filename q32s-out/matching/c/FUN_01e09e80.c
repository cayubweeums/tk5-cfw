/* MATCHING — store; abs load; far call; stock .byte */
__asm__(
".globl FUN_01e09e80\n"
".type FUN_01e09e80, @function\n"
"FUN_01e09e80:\n"
"\tr7 = r2 >>> 22\n"
"\t[r4 + 544] = r5\n"
".byte 0xc0, 0xff, 0xb0, 0x08, 0x00, 0x00\n"
"\tr0 = [r0 + 0]\n"
".byte 0x32, 0x15\n"
"\t{pc, r5, r4} = [sp++]\n"
);
