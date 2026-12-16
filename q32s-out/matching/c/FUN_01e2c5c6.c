/* MATCHING — LE u16 indexed store */
void FUN_01e2c5c6(unsigned char *base, unsigned idx, unsigned v)
{
  base[idx] = (unsigned char)v;
  base[(unsigned short)(idx + 1)] = (unsigned char)(v >> 8);
}
