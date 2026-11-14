#include "symbols.h"

extern unsigned char g_3641e0[];
unsigned char sides_getB06Mask(void);
int FUN_0018ba10(int arg0, unsigned char *arg1);

/* FUN_0018bac0 0x18BAC0, 352 bytes */
unsigned char FUN_0018bac0(void)
{
  int side = 0;
  unsigned char cur;
  int i;
  unsigned char *p;
  unsigned char r;
  if (sides_getB06Mask() & 2)
  {
    side = 1;
  }
  if (g_sides[side].b05 == 1)
  {
    return g_sides[side].b04;
  }
  if (g_settings.playStyle == 0)
  {
    cur = (&g_sides[side].member[0].m01)[(g_sides[side].b01 & 0xf) * 0x20];
  }
  else
  {
    cur = g_sides[side].member[0].m01;
  }
  for (i = 0, p = g_3641e0; i < 14; i++)
  {
    r = FUN_0018ba10(side, p);
    if (r == 0x1c && cur != 7)
    {
      r = 0xff;
    }
    if (r != 0xff)
    {
      return r;
    }
    p += 10;
  }
  return g_sides[side].b04;
}
