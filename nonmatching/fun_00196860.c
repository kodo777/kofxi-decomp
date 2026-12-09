/* NON-MATCHING best attempt: best 98.9%: only t/u reg swap left (target t=(a0[4]-15) in a2, u=(a1[4]-24) in a1; ours swapped, so slti v0 vs at). Fix that got 89->98.9: both ushort locals, assign u = a1[4]-24 BEFORE t = a0[4]-15 (schedule then matches), no hand-hoisting of g_9bd178/opt0 (loop regs t0-t3 now match; objdiff a4-a7 names are same regs). Next: declaration order of t/u, permuter */
#include "symbols.h"
#include "challenge.h"

extern int g_9bd0f0;
extern int g_9bd178;
extern unsigned char g_366078[];

int FUN_00196860(unsigned char *a0, unsigned char *a1)
{
  unsigned short u;
  unsigned short t;
  unsigned char i;
  u = a1[4] - 24;
  t = a0[4] - 15;
  if (t >= 4)
  {
    return -1;
  }
  if (g_9bd0f0 & 0x108300)
  {
    return -1;
  }
  if (u < g_366078[t])
  {
    return -1;
  }
  if (g_gameMode == 7)
  {
    for (i = 0; i < (g_settings.arcadeMode == 1 ? 8 : 16); i++)
    {
      if (!g_sides[g_9e9720 ^ 1].wc0[i])
      {
        break;
      }
      if (g_9bd178 == *(int *) (g_sides[g_9e9720 ^ 1].w100[i] + 0x10))
      {
        g_challenge.w0c |= 0x10000;
      }
    }
  }
  return 0;
}
