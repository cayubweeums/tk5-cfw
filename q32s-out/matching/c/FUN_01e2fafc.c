/* MATCHING — abs half RMW: head=*0x1104; insert bit14 into h[head+314]
 * stock c1ff04110000014202f73a1180c320fd400a72b750b410f73a112000
 * abs-lit module __asm__, stock 6B imm as .byte
 */
__asm__(
".globl FUN_01e2fafc\n"
".type FUN_01e2fafc, @function\n"
"FUN_01e2fafc:\n"
".byte 0xc1, 0xff, 0x04, 0x11, 0x00, 0x00\n" /* r1 = 0x1104 (stock 6B) */
"\tr1 = [r1 + 0]\n"
"\tr2 = h[r1 + 314] (u)\n"
"\tr0 = r0 << 14\n"
"\tr0 = r0 & 16384\n"
"\tr2 &= 4294950911\n"
"\tr0 |= r2\n"
"\th[r1 + 314] = r0\n"
"\trts\n"
);
