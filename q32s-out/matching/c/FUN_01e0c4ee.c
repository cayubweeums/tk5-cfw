/* MATCHING — stock TK5 1.20 FUN_01e0c4ee @ 0x1e0c4ee size=10
 * Twin of FUN_01e075ea: r0=0xB10; r0=b[r0+1](u); rts
 * Same encoding constraints — see FUN_01e075ea.c.
 */
__asm__(
".globl FUN_01e0c4ee\n"
".type FUN_01e0c4ee, @function\n"
"FUN_01e0c4ee:\n"
".byte 0xc0, 0xff, 0x10, 0x0b, 0x00, 0x00\n" /* r0 = 0xB10 (stock 6B) */
"\tr0 = b[r0 + 1] (u)\n"
"\trts\n"
);
