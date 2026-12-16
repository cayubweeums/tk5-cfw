/* MATCHING — pack bytes from r4 into r6+280 slots; stock tail-goto */
__asm__(
".globl FUN_01e08d70\n"
".type FUN_01e08d70, @function\n"
"FUN_01e08d70:\n"
"\tr0 = b[r4 + 10] (u)\n"
"\tr1 = r6 + 280\n"
"\tb[r1 + 0] = r0\n"
"\tb[r1 + 13] = r0\n"
"\tr0 = b[r4 + 11] (u)\n"
"\tb[r1 + 15] = r0\n"
"\tb[r1 + 17] = r0\n"
"\tr0 = b[r4 + 12] (u)\n"
"\tb[r1 + 16] = r0\n"
"\tb[r1 + 18] = r0\n"
".byte 0xe2, 0x1d\n"
);
