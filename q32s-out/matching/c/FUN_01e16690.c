/* MATCHING — (a.b0<<16) | (b.b0<<8) | c.b0 */
unsigned FUN_01e16690(unsigned a, unsigned b, unsigned c)
{
  register unsigned r0 __asm__("r0") = a;
  register unsigned r1 __asm__("r1") = b;
  register unsigned r2 __asm__("r2") = c;
  __asm__ volatile(
    "r1 = r1.b0 (u)\n\t"
    "r0 = r0.b0 (u)\n\t"
    "r0 = r0 << 16\n\t"
    "r0 <= insert(r1, p:8, l:8)\n\t"
    "r1 = r2.b0 (u)\n\t"
    "r0 |= r1"
    : "+r"(r0), "+r"(r1), "+r"(r2)
  );
  return r0;
}
