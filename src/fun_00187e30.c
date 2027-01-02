/* Body below: 98.8% (2026-12-13): i, s, p, m order with the real versus_clampedDiff(i) argument; only a1/a2 colouring of g_sides base vs a->id differs.
   2026-12-14: invariant at 98.8% under an id local, a Side *sides = g_sides local, (char *)g_sides + i*sizeof(Side), s = g_sides; s += i;
   opt_common_subs off is worse (reloads g_1d4d918). */
#include "symbols.h"
#include "scene.h"
#include "actor.h"

extern int versus_clampedDiff(int a);

/* actor_regenSkillGauge 0x187E30, 336 bytes */
/* desc: On a timer, refills the side's skill gauge up to two stocks (0xE0) while the actor is its active member, at half the step
 * once one stock is full. */
void actor_regenSkillGauge(Actor *a)
{
  short *p;
  Side *s;
  int v;
  short d;
  unsigned int i;
  unsigned int m;
  unsigned int b;
  i = (a->id & 0xc) >> 2;
  m = (a->id & 0x30) >> 4;
  s = &g_sides[i];
  p = (short *) (((char *) a) + 0x4a6);
  b = s->b03;
  if (((((!(a->koDizzyCrushBits & 0x80)) && (g_1d4d918 & 4)) && (!(g_1d4d918 & 0x10100))) && (b == m)) && ((g_gameMode != 13) || (3 > versus_clampedDiff(i))))
  {
    v = s->i3c;
    if (v >= 0x70)
    {
      d = p[0x16] / 2;
    }
    else
    {
      d = p[0x16];
    }
    if (v < 0xe0)
    {
      if ((--p[0x14]) < 0)
      {
        p[0x14] = p[0x15];
        s->i3c += d;
        if (s->i3c > 0xe0)
        {
          s->i3c = 0xe0;
        }
      }
    }
  }
}
