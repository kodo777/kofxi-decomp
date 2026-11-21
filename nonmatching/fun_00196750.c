/* NON-MATCHING best attempt: best 96.2%: size now 268 = target; 'if (t0 > 8)' (not >= 9) gives the slti at form and fixes the length, using t0&0xF/t1&0xF inline (no i/j locals) fixes the a0/a1/a2/a3/t0 register set. Left: t1 (a1[4]-15) is scheduled before the t0 compare (target: after, with lbu a0 early) and the i/j registers or the slt operands stay swapped; tried i/j locals (95.4%), inline (92.0%), mirrored compare tbl[j] > tbl[i] (96.2%). Next: declaration order of t0/t1, and t1 as int with a cast at its use */
#include "symbols.h"

extern int g_9bd170;
extern int g_9bd0f0;
extern char *g_9bd188;
extern unsigned char g_366078[];

/* FUN_00196750 0x196750, 272 bytes */
int FUN_00196750(char *a0, char *a1)
{
  unsigned short t0 = (unsigned char) a0[4] - 15;
  unsigned short t1 = (unsigned char) a1[4] - 15;
  if (t0 > 8)
  {
    return -1;
  }
  *(int *) (g_9bd188 + 0x494) &= 0xFDFFFFFF;
  if (g_366078[t1 & 0xF] > g_366078[t0 & 0xF])
  {
    return -1;
  }
  if ((t0 & 0xF) == 8 && (t1 & 0xF) == 8)
  {
    return -1;
  }
  if (!(g_9bd170 & 0x600C00))
  {
    if (g_9bd0f0 & 0x600C00)
    {
      *(int *) (g_9bd188 + 0x494) |= 0x2000000;
    }
    if (!(g_9bd0f0 & 0x600C00))
    {
      return -1;
    }
  }
  return 0;
}
