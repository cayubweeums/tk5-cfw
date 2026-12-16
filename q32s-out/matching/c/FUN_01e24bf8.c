/* MATCHING — o[1]=0; o[2]=0; if (!(v>1)) v=0; o[0]=v; (signed ifs) */
void FUN_01e24bf8(int *o, int v)
{
  o[1] = 0;
  o[2] = 0;
  if (!(v > 1))
    v = 0;
  o[0] = v;
}
