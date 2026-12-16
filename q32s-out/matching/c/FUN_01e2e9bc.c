/* MATCHING copy 6 bytes descending idx from 5 */
void FUN_01e2e9bc(unsigned char *src, unsigned char *dst)
{
  int i = 5;
  do {
    dst[i] = *src++;
    i--;
  } while (i != -1);
}
