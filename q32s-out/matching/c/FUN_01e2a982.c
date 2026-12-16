/* MATCHING abs32 */
int FUN_01e2a982(int x)
{
  int s = x >> 31;
  return (x + s) ^ s;
}
