/* NON-MATCHING best attempt: best 99.6%: only v0/v1 swap of the two lbu at entry left (target lbu a0[4]->v0, a1[4]->v1; colorsolve: lbu a1[4] must be created before lbu a0[4] while t stays computed first). Got 99.0->99.6: assign t = a0[4]-15 BEFORE u = a1[4]-24 (now t=a2,u=a1 like target) and write the compare as g_366078[t] > u (la node created before u zext). Tried without effect: decl order t/u, unsigned char copy of a1[4]/a0[4] first (copy-propagated); u=a1[4]; t=a0[4]; t-=15; u-=24 -> 94%. Next: permuter, other ways to load a1[4] first */
#include "symbols.h"
#include "challenge.h"

extern int g_9bd0f0;
extern int g_9bd178;
extern unsigned char g_366078[];

#pragma opt_dead_assignments off
/* desc: Clash check that returns 0 when the second box's level reaches the first box's threshold, and sets a challenge flag if the
 * checked actor is one of the other side's slot objects. */
int actor_clashCompareThreshold(unsigned char *a0, unsigned char *a1)
{
  unsigned short t;
  unsigned short u;
  unsigned char i;
  unsigned char c0, c1;
  c0 = a0[4];
  c1 = a1[4];
  t = c0 - 15;
  u = c1 - 24;
  if (t > 3)
  {
    return -1;
  }
  if (g_9bd0f0 & 0x108300)
  {
    return -1;
  }
  if (g_366078[t] > u)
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

