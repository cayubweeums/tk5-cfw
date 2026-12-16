/* MATCHING — stock TK5 1.20 FUN_01e043a6 @ 0x1e043a6 size=14
 * LE u24 store
 */
void FUN_01e043a6(unsigned v, unsigned char *p)
{
  p[0] = (unsigned char)v;
  p[1] = (unsigned char)(v >> 8);
  p[2] = (unsigned char)(v >> 16);
}
