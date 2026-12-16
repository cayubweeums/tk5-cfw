/* MATCHING — stock TK5 1.20 FUN_01e0437e @ 0x1e0437e size=24
 * LE u32 load via byte loads + insert
 */
unsigned FUN_01e0437e(unsigned char *p)
{
  return (unsigned)p[0] | ((unsigned)p[1] << 8)
       | ((unsigned)p[2] << 16) | ((unsigned)p[3] << 24);
}
