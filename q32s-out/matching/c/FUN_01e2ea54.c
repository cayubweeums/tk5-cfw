/* MATCHING twin of 2e9bc */
void FUN_01e2ea54(unsigned char *src, unsigned char *dst)
{
  int i = 5;
  do {
    dst[i] = *src++;
    i--;
  } while (i != -1);
}
