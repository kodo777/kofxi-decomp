#include "symbols.h"
#include "challenge.h"

extern int side_judgeMatchWinner(void);

/* FUN_00356460 0x356460, 400 bytes */
int FUN_00356460(void)
{
  int i;
  switch (g_challenge.step)
  {
    case 0:
      g_challenge.flags |= 0x800000;
      g_challenge.flags |= 0x80000000;
      g_challenge.w18 = 13;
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
        if (i == side_judgeMatchWinner()) return 1;
        return 2;
      }
      if (g_1d4d918 & 0x40000) return 2;
      break;
  }
  return 0;
}
