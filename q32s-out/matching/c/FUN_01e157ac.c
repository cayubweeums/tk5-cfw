/* MATCHING — LE u16 load return unsigned short */
unsigned short FUN_01e157ac(unsigned char *p, unsigned off)
{
  return p[off] | ((unsigned)p[off + 1] << 8);
}
