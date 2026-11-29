#include "symbols.h"
extern int FUN_0018c090(int, int, int);

extern int FUN_0018ded0(int, int, int);

/* FUN_0018c600 0x18C600 */
int FUN_0018c600(int a0, unsigned short a1, int a2, int a3, int t0, int t1, int t2, int t3)
{
  int r = 0;
  int s0 = (short) FUN_0018ded0(a0, a1, 5);
  int s1 = (short) FUN_0018c090(t0, t2, t3);
  if (s1 != 0)
  {
    float f = ((float) s0) / 100.0f;
    float d = (float) ((0, (short) ((((short) s1) * ((short) ((short) FUN_0018ded0(a3, (unsigned short) t0, 1)))) / 100)));
    int x = (short) ((int) (f * d));
    if (x <= 0)
    {
      x = 1;
    }
    r = (short) (-((short) x));
  }
  if (t1 & 0x10)
  {
    r = 0;
  }
  return r;
}
