#include "symbols.h"
extern int actor_getAttackParam9(int, int, int);

/* actor_calcAttackParam9Loss 0x18C4D0, 304 bytes */
/* desc: Scales attack parameter 9 by damage table values and returns it negated (at least 1 in magnitude when the parameter is
 * nonzero). */
int actor_calcAttackParam9Loss(int a0, unsigned short a1, int a2, int a3, int t0, int t1, int t2)
{
  int r = 0;
  int s0 = (short) actor_getDamageTableValue(a0, a1, 2);
  int s1 = (short) actor_getAttackParam9(t0, t2, 0);
  if (s1 != 0)
  {
    int v;
    float f = ((float) s0) / 100.0f;
    float d = (float) ((0, (short) ((((short) s1) * ((short) ((short) actor_getDamageTableValue(a3, (unsigned short) t0, 1)))) / 100)));
    int x = (short) ((int) (f * d));
    if (x <= 0)
    {
      x = 1;
    }
    r = (short) (-((short) x));
  }
  return r;
}
