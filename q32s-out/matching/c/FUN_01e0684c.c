/* MATCHING — stock TK5 1.20 FUN_01e0684c @ 0x1e0684c size=14
 * LE u24 store
 */
void FUN_01e0684c(unsigned v, unsigned char *p)
{
  p[0] = (unsigned char)v;
  p[1] = (unsigned char)(v >> 8);
  p[2] = (unsigned char)(v >> 16);
}
