/* MATCHING — r0=sp+12; r1=sp+364; r2=2; goto relative (stock db 1d) */
__asm__(
".globl FUN_01e10f76\n"
".type FUN_01e10f76, @function\n"
"FUN_01e10f76:\n"
"\tr0 = sp + 12\n"
"\tr1 = sp + 364\n"
"\tr2 = 2\n"
".byte 0xdb, 0x1d\n"
);
