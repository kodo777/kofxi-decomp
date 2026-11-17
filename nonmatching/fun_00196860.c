/* NON-MATCHING best attempt: best 89.0%: prologue reg order (target a0[4]->v0 first, u-24 in v0 then andi a1 in delay slot; ours swaps v0/v1, slti dest v0 vs at) and loop-hoist regs (target hoists g_9bd178->t4, opt0->t3); tried u as short/int/late, tt short copy of int t */
#include "symbols.h"
#include "challenge.h"

extern int g_9bd0f0;
extern int g_9bd178;
extern unsigned char g_366078[];

int FUN_00196860(char *a0, char *a1)
{
  int t = (unsigned char) a0[4] - 15;
  unsigned short tt = t;
  int u = (unsigned char) a1[4] - 24;
  unsigned char i;
  if (tt >= 4)
  {
    return -1;
  }
  if (g_9bd0f0 & 0x108300)
  {
    return -1;
  }
  if ((unsigned short) u < g_366078[tt])
  {
    return -1;
  }
  if (g_gameMode == 7)
  {
    int c = g_9bd178;
    unsigned char o = g_settings.opt0;
    for (i = 0; i < (o == 1 ? 8 : 16); i++)
    {
      if (!g_sides[g_9e9720 ^ 1].wc0[i])
      {
        break;
      }
      if (c == *(int *) (g_sides[g_9e9720 ^ 1].w100[i] + 0x10))
      {
        g_challenge.w0c |= 0x10000;
      }
    }
  }
  return 0;
}
