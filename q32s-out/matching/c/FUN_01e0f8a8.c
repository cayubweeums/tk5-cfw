/* MATCHING — stock TK5 1.20 FUN_01e0f8a8 @ 0x1e0f8a8 size=8
 * LE u16 store: b[r1+0]=r0; r0>>=8; b[r1+1]=r0; rts
 */
void FUN_01e0f8a8(unsigned v, unsigned char *p)
{
  p[0] = (unsigned char)v;
  p[1] = (unsigned char)(v >> 8);
}
