/* MATCHING — if (o) { o[4]=0; h[o+40]=0; o[8]=0; o[7]=0; o[6]=0; } */
void FUN_01e182dc(unsigned *o)
{
  if (o) {
    o[4] = 0;
    *(unsigned short *)((char *)o + 40) = 0;
    o[8] = 0;
    o[7] = 0;
    o[6] = 0;
  }
}
