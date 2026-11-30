#include "symbols.h"

/* actor_applyRecoverableHealthDelta 0x1877A0, 272 bytes */
/* desc: Applies the pending delta at 0x4b0 to the member's second health value s0a, keeping it at or above health. */
void actor_applyRecoverableHealthDelta(char *p)
{
  unsigned char new_var;
  short *m;
  char *side;
  unsigned t;
  unsigned v;
  short lim;
  unsigned sid;
  short d;
  v = *((unsigned *) (p + 0xdc));
  t = (v & 0x30) >> 4;
  side = ((char *) g_sides) + (((v & 0xc) >> 2) * 0x248);
  m = (short *) ((side + (t * 0x20)) + 0x14c);
  sid = (new_var = *((unsigned char *) (side + 3)));
  d = *((short *) (p + 0x4b0));
  *((short *) (p + 0x4b0)) = 0;
  lim = m[4];
  if (lim < 0)
  {
    m[5] = -1;
    return;
  }
  if ((*((unsigned char *) (p + 0x4f0))) & 0x80)
  {
    m[5] = lim;
    return;
  }
  if (g_1d4d918 & 0x10100)
  {
    m[5] = lim;
    return;
  }
  if ((sid == t) && (d != 0))
  {
    m[5] += d;
    lim = m[4];
    if (!(m[5] > lim))
    {
      m[5] = lim;
    }
    if (m[5] > 0x70)
    {
      m[5] = 0x70;
    }
    if (m[5] < 0)
    {
      m[5] = -1;
    }
  }
}
