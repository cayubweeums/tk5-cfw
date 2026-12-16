/* MATCHING — LE u16 indexed store twin of 2c5c6 */
void FUN_01e2cfb2(unsigned char *base, unsigned idx, unsigned v)
{
  base[idx] = (unsigned char)v;
  base[(unsigned short)(idx + 1)] = (unsigned char)(v >> 8);
}
