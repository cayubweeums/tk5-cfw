/* MATCHING — r0=b[r4+15]; b[r6+308]=r0; goto relative (stock cb 1f) */
__asm__(
".globl FUN_01e089ae\n"
".type FUN_01e089ae, @function\n"
"FUN_01e089ae:\n"
"\tr0 = b[r4 + 15] (u)\n"
"\tb[r6 + 308] = r0\n"
".byte 0xcb, 0x1f\n"
);
