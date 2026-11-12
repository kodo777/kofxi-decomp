#include "symbols.h"

extern int FUN_0018bc80(int, int, int, int, int);
extern int FUN_0018ded0(int, int, int);
extern int FUN_0019fd20(int, int);
extern void FUN_001a3240(int, int);
extern float FUN_0018c120(unsigned int, int, int);
extern float FUN_0018c1f0(int);

/* FUN_0018c2d0 0x18C2D0, 512 bytes */
int FUN_0018c2d0(unsigned int a0, unsigned short a1, int a2, unsigned int a3, int t0, int t1, int t2, int t3)
{
  int r = 0;
  int s0 = (short) FUN_0018bc80(t0, t1, t2, t3, (unsigned char)((a3 & 0xc) >> 2));
  if (s0 != 0)
  {
    int s1;
    int s2;
    int v;
    float f;
    float g;
    FUN_001a3240(s0, (char)((a0 & 0xc) >> 2));
    v = (short) FUN_0019fd20((short)(((short) s0 * (short) FUN_0018ded0(a3, (unsigned short) t0, 1)) / 100), a0);
    s1 = v;
    s0 = (short) FUN_0018ded0(a0, (unsigned short) a1, 0);
    s2 = (short)((int)(9.0f * rand_unitFloat()) - 4);
    f = FUN_0018c120(a3, t0, t2);
    g = FUN_0018c1f0(a0);
    v = (short)(int)((float) s1 * (g * (f * ((float)((short) s0 + (short) s2) / 100.0f))));
    if (v <= 0)
    {
      v = 1;
    }
    r = (short)(-(short) v);
    if (a3 & 0x100000)
    {
      r = -1;
    }
  }
  return r;
}
