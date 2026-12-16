/* MATCHING — stock TK5 1.20 FUN_01e0f898 @ 0x1e0f898 size=16
 * LE u32 store via successive >>8 into b[r1+i]; rts
 */
void FUN_01e0f898(unsigned v, unsigned char *p)
{
  p[0] = (unsigned char)v;
  p[1] = (unsigned char)(v >> 8);
  p[2] = (unsigned char)(v >> 16);
  p[3] = (unsigned char)(v >> 24);
}
