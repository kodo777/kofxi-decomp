/* NON-MATCHING best attempt: best 85.0% (saved); phase-2 retry modelled on matched sibling challenge_judgeWinUnlock0400 (switch on g_challenge.step, opt_propagation off pragma, case 1 'if (i == side_judgeMatchWinner()) return 1; return 2;' then 'if (0x40000) return 2; break;'): case 1 tail and the bnel now match exactly, only case 0 differs. 83.9%: w18=13 then {f=flags; f|=0x800000; flags=f|0x80000000} unfolds both ORs (lui 0x80 / lui 0x8000) but sw w18 before lw flags and both ORs into one reg (target: or v0,t0,a3 then or a1,v0,a2, new temp). 82.2% (same size 388): f=flags loaded before w18=13 gets lw first but scheduling of h3a/perSide moves. 80.8%: flags=f|A|B folds to 0x8080 even with propagation off. Next: two temps (g = f|0x800000; flags = g|0x80000000) with w18 before/after the load */
#include "symbols.h"
#include "challenge.h"

extern int side_judgeMatchWinner(void);

/* FUN_00356460 0x356460, 400 bytes */
#pragma push
#pragma opt_propagation off
int FUN_00356460(void)
{
  int i;
  switch (g_challenge.step)
  {
    case 0:
    {
      unsigned int f = g_challenge.flags;
      g_challenge.w18 = 13;
      g_challenge.flags = f | 0x800000 | 0x80000000;
    }
      g_challenge.h3a = 5;
      g_challenge.b44 = 15;
      g_challenge.perSide[g_9e9720 ^ 1] = 37;
      g_challenge.perSide[g_9e9720] = 56;
      g_challenge.step++;
      break;

    case 1:
      i = g_9e9720;
      g_sides[i].i38 = 560;
      g_sides[i].i3c = 224;
      g_sides[i ^ 1].i38 = 560;
      g_sides[i ^ 1].i3c = 224;
      if (g_1d4d918 & 0x80)
    {
      if (i == side_judgeMatchWinner())
      {
        return 1;
      }
      return 2;
    }
      if (g_1d4d918 & 0x40000)
    {
      return 2;
    }
      break;

  }

  return 0;
}
#pragma pop
