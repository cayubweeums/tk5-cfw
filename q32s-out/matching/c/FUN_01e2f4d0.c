/* MATCHING — BE u16 load at p+off */
unsigned FUN_01e2f4d0(unsigned char *p, unsigned off)
{
  return ((unsigned)p[off] << 8) | p[off + 1];
}
