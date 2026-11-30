#include "symbols.h"

/* actor_regenRecoverableHealth 0x1878B0, 240 bytes */
/* desc: On a timer, raises the member's second health value s0a, keeping it between health and 0x70. */
void actor_regenRecoverableHealth(unsigned char *p)
{
  short *new_var;
  unsigned int v;
  short *q;
  short *e;
  short inc;
  short cnt;
  if (((p[0x4F0] & 0x80) == 0) && ((g_1d4d918 & 0x10100) == 0))
  {
    v = *((unsigned int *) (p + 0xDC));
    new_var = (short *) (&g_sides[(v & 0xC) >> 2].member[(v & 0x30) >> 4]);
    q = (short *) (p + 0x4A6);
    cnt = (*((short *) (p + 0x4B2))) - 1;
    inc = *((short *) (p + 0x4B6));
    *((short *) (p + 0x4B2)) = cnt;
    e = new_var;
    if (cnt < 0)
    {
      q[6] = q[7];
      e[5] += inc;
      if (e[5] > e[4])
      {
      }
      else
      {
        e[5] = e[4];
      }
      if (e[5] > 0x70)
      {
        e[5] = 0x70;
      }
      if (e[5] < 0)
      {
        e[5] = -1;
      }
    }
  }
}
