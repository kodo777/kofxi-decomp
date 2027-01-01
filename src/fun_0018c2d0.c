#include "symbols.h"
extern void pad_startDamageVibration(int, int);
extern float actor_getHealthDamageScale(int);

/* actor_calcAttackDamage 0x18C2D0, 512 bytes */
/* desc: Computes the negative health change of a hit from base damage, rates, random variance and combo and health scaling. */
int actor_calcAttackDamage(unsigned int a0, unsigned short a1, int a2, unsigned int a3, int t0, int t1, int t2, int t3)
{
  int r = 0;
  int s0 = (short) actor_getAttackBaseDamage(t0, t1, t2, t3, (unsigned char)((a3 & 0xc) >> 2));
  if (s0 != 0)
  {
    int s1;
    int s2;
    int v;
    float f;
    float g;
    pad_startDamageVibration(s0, (char)((a0 & 0xc) >> 2));
    v = (short) actor_scaleChallengeDamage((short)(((short) s0 * (short) actor_getDamageTableValue(a3, (unsigned short) t0, 1)) / 100), a0);
    s1 = v;
    s0 = (short) actor_getDamageTableValue(a0, (unsigned short) a1, 0);
    s2 = (short)((int)(9.0f * rand_unitFloat()) - 4);
    f = actor_getComboDamageScale(a3, t0, t2);
    g = actor_getHealthDamageScale(a0);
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
