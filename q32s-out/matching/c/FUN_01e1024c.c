/* MATCHING — stock TK5 1.20 FUN_01e1024c @ 0x1e1024c size=24
 * LE u32 load via byte loads + insert
 */
unsigned FUN_01e1024c(unsigned char *p)
{
  return (unsigned)p[0] | ((unsigned)p[1] << 8)
       | ((unsigned)p[2] << 16) | ((unsigned)p[3] << 24);
}
