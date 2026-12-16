/* MATCHING — r1=r0; r2=[r1+116]; r0=0; if r2!=0 skip; r0=1; [r1+116]=r0; rts */
unsigned FUN_01e3fd84(unsigned *o)
{
  if (o[29])
    return 0;
  o[29] = 1;
  return 1;
}
