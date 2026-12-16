/* MATCHING — stock TK5 1.20 FUN_01e043b2 @ 0x1e043b2 size=18
 * LE u32 store
 */
void FUN_01e043b2(unsigned v, unsigned char *p)
{
  p[0] = (unsigned char)v;
  p[1] = (unsigned char)(v >> 8);
  p[2] = (unsigned char)(v >> 16);
  p[3] = (unsigned char)(v >> 24);
}
