/* MATCHING — r0=0x3CB0; r1=[r0+48]; r2=[r0+52]; (fallthrough, no rts) */
__asm__(
".globl FUN_01e09cf6\n"
".type FUN_01e09cf6, @function\n"
"FUN_01e09cf6:\n"
".byte 0xc0, 0xff, 0xb0, 0x3c, 0x00, 0x00\n"
"\tr1 = [r0 + 48]\n"
"\tr2 = [r0 + 52]\n"
);
