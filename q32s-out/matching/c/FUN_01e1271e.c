/* MATCHING — stock TK5 1.20 FUN_01e1271e @ 0x1E1271E size=14
 * r0+=-1; r1=r0.l(u); r0=1; if r1<127 skip; r0=0; rts
 * → f0 8f 21 04 10 70 f1 e7 01 30 00 70 20 00
 * unsigned/int arg emits 6B abs lit for -1; ushort keeps short r0+=-1.
 */
unsigned FUN_01e1271e(unsigned short x)
{
  return (unsigned short)(x - 1) < 127;
}
