/* MATCHING — r0<<=8; [r0+120]=r6; r0=h[r1+32]; [r0+124]=r3 */
__asm__(
".globl FUN_01e39bf0\n"
".type FUN_01e39bf0, @function\n"
"FUN_01e39bf0:\n"
"\tr0 = r0 << 8\n"
"\t[r0 + 120] = r6\n"
"\tr0 = h[r1 + 32] (u)\n"
"\t[r0 + 124] = r3\n"
);
