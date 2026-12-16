/* MATCHING — [r0+8]=r7; [r0+4]=20; r1=r11+20; [r0]=r1; goto; r7=r0 */
__asm__(
".globl FUN_01e0ac00\n"
".type FUN_01e0ac00, @function\n"
"FUN_01e0ac00:\n"
"\t[r0 + 8] = r7\n"
"\t[r0 + 4] = 20\n"
"\tr1 = r11 + 20\n"
"\t[r0 + 0] = r1\n"
".byte 0x01, 0x18\n"
"\tr7 = r0\n"
);
