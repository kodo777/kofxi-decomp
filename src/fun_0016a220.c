#include "symbols.h"

extern unsigned char D_9B48C0[];
extern unsigned short *file_getGamePlayPack5Entry5(void);
extern void FUN_0016a3d0(void *dst, void *src, int z);

int FUN_0016a220(int a0, int a1, unsigned short a2, int a3)
{
  unsigned short *t;
  unsigned short *p;
  int i;
  if (a1 < 0x23)
  {
    FUN_0016a310(a0, a1, a2 & 0x3f00, a3);
    return 0;
  }
  t = file_getGamePlayPack5Entry5();
  i = a1;
  i = i - 0x23;
  if ((*t) <= i)
  {
    return 0;
  }
  p = t + ((unsigned short) (((unsigned) t[i + 1]) >> 1));
  FUN_0016a3d0(D_9B48C0 + (a0 * 0x22e), p, 0);
  FUN_0016a310(a0, 0, a2 & 0x3f00, a3);
  return 0;
}
