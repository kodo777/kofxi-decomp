#include "symbols.h"

extern void FUN_0020a510(unsigned int mode, int a1, int a2, int *o1, int *o2, int *o3);
extern void FUN_0020b7d0(int a0, int a1, unsigned short a2,int a3, int a4, unsigned short *p);
extern void FUN_0020ba90(int a0, int a1, int a2, int a3, unsigned short *p);

static inline unsigned short *ent(char *base, unsigned short i)
{
    return (unsigned short *)(base + i * 12);
}

/* FUN_0020e990 0x20E990, 272 bytes */
#pragma push
#pragma opt_dead_assignments off
void FUN_0020e990(char *base, unsigned short *p, int flag, int x, int y)
{
  unsigned short new_var2;
  int n;
  int ox;
  unsigned short new_var;
  int oy;
  unsigned short idx;
  int a2;
  if (flag == 0)
  {
    idx = p[0];
    a2 = p[8];
  }
  else
  {
    idx = p[1];
    a2 = p[9];
  }
  new_var2 = (unsigned short) idx;
  if (new_var2 != 0xfffe)
  {
    FUN_0020a510(p[6], p[7], a2, &ox, &oy, &n);
    if (n != 0)
    {
      int px = ox + (p[2] + x);
      int py = oy + (p[3] + y);
      int w = p[4];
      if (w != 0)
      {
        new_var2 = w;
        FUN_0020b7d0(px, py, new_var2, n, p[5], ent(base, idx));
      }
      else
      {
        new_var = p[5];
        FUN_0020ba90(px, py, n, new_var, ent(base, idx));
      }
    }
  }
}
#pragma pop
