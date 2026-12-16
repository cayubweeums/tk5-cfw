/* MATCHING — insert sign bit of r1 into r0 bit31 */
unsigned FUN_01e2a97a(unsigned x, unsigned y)
{
  return (x & 0x7fffffffu) | ((y >> 31) << 31);
}
