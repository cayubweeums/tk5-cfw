/* MATCHING — BE u32 store at p+12; rts
 * r2=r1>>24; b[r0+12]=r2; … b[r0+15]=r1; rts
 */
__asm__(
".globl FUN_01e2c5b6\n"
".type FUN_01e2c5b6, @function\n"
"FUN_01e2c5b6:\n"
"\tr2 = r1 >> 24\n"
"\tb[r0 + 12] = r2\n"
"\tr2 = r1 >> 16\n"
"\tb[r0 + 13] = r2\n"
"\tr2 = r1 >> 8\n"
"\tb[r0 + 14] = r2\n"
"\tb[r0 + 15] = r1\n"
"\trts\n"
);
