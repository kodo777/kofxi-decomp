#include "symbols.h"
#include "challenge.h"

extern int side_judgeMatchWinner(void);

/* challenge_judgeWinUnlock0400 0x357DC0, 256 bytes */
#pragma push
#pragma opt_propagation off
/* desc: Challenge step handler with player per-side value 56 that requires a win and grants unlock mask 0x400. */
int challenge_judgeWinUnlock0400(void)
{
  switch (g_challenge.step)
  {
    case 0:
    {
      unsigned int f = g_challenge.flags;
      f = f | 0x800;
      g_challenge.flags = f;
      g_challenge.flags = g_challenge.flags | 0x08000000;
    }
 do { } while (0);
      g_challenge.w18 = 12;
      g_challenge.perSide[g_9e9720] = 56;
      g_challenge.step++;
      break;

    case 1:
      if (g_1d4d918 & 0x80)
    {
      if (g_9e9720 == side_judgeMatchWinner())
      {
        *((short *) (&g_challenge.h32)) = 0x400;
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
