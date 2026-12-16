/* MATCHING — r0=0x1104; r0=[r0]; if r0==0 skip; r1=0x1E00C8C; [r0+408]=r1; rts */
__asm__(
".globl FUN_01e2fb60\n"
".type FUN_01e2fb60, @function\n"
"FUN_01e2fb60:\n"
".byte 0xc0, 0xff, 0x04, 0x11, 0x00, 0x00\n"
"\tr0 = [r0 + 0]\n"
"\tif (r0 == 0) goto 1f\n"
".byte 0xc1, 0xff, 0x8c, 0x0c, 0xe0, 0x01\n"
"\t[r0 + 408] = r1\n"
"1:\trts\n"
);
