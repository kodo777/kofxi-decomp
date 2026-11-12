#include "symbols.h"

extern short g_92f10c;
extern short g_92f10e;
extern short *FUN_00142270(char *obj);
extern void FUN_00143850(char *obj, unsigned short a);
extern void FUN_003046e0(float a, int col, int z, float *v, int n, float b);

int FUN_00147040(unsigned short *p, char *obj)
{
  unsigned short a = p[0];
  short d = (short) (p[1] * (*((float *) (obj + 0x90))));
  short *new_var;
  short *q = FUN_00142270(obj);
  int new_var2;
  short x;
  new_var = (short *) obj;
  if ((*((unsigned char *) (obj + 0x8c))) & 2)
  {
    x = *((short *) obj);
    d = x + d;
  }
  else
  {
    x = *new_var;
    d = x - d;
  }
  if (d < x)
  {
    if ((d <= (*q)) && (x >= (*q)))
    {
      FUN_00143850(obj, a);
    }
  }
  else
    if ((x <= (*q)) && (d >= (*q)))
  {
    FUN_00143850(obj, a);
  }
  if (g_9ba208 & 0x800)
  {
    float v[10];
    v[0] = *new_var;
    v[2] = *new_var;
    v[8] = *new_var;
    v[4] = d;
    v[6] = d;
    v[1] = g_92f10c;
    v[7] = g_92f10c;
    v[9] = g_92f10c;
    v[3] = g_92f10e;
    v[5] = g_92f10e;
    FUN_003046e0(1.0f, 0xffff00, 0, v, 5, *((float *) (obj + (new_var2 = 4))));
  }
  return 2;
}
