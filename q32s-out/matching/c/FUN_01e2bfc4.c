/* MATCHING — LE u16 indexed load (twin of Local FUN_01e157ac) */
unsigned short FUN_01e2bfc4(unsigned char *p, int off)
{
  p += off;
  return (unsigned short)(p[0] | (p[1] << 8));
}
