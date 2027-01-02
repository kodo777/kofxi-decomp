#include "symbols.h"
extern int actor_getAttackBaseStun(int, int, int);

/* actor_calcStunDamage 0x18C600 */
/* desc: Computes the negative stun gauge change of a hit from the attack's stun parameter and both characters' damage table rates
 * (at least 1 in magnitude unless the parameter is 0). */
int actor_calcStunDamage(int a0, unsigned short a1, int a2, int a3, int t0, int t1, int t2, int t3)
{
  int r = 0;
  int s0 = (short) actor_getDamageTableValue(a0, a1, 5);
  int s1 = (short) actor_getAttackBaseStun(t0, t2, t3);
  if (s1 != 0)
  {
    float f = ((float) s0) / 100.0f;
    float d = (float) ((0, (short) ((((short) s1) * ((short) ((short) actor_getDamageTableValue(a3, (unsigned short) t0, 1)))) / 100)));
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
