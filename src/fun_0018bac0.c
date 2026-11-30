#include "symbols.h"

extern unsigned char g_3641e0[];

/* result_getTeamClearVariant 0x18BAC0, 352 bytes */
/* desc: Picks the clear-demo variant from the first team table row that matches the side's three members, falling back to the
 * side's b04. */
unsigned char result_getTeamClearVariant(void)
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
    r = result_matchClearTeam(side, p);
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
