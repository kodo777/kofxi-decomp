/* NON-MATCHING best attempt: best 96.6%: pragma opt_dead_assignments off + int i,j locals assigned AFTER the g_9bd188 &= statement (i=t0&0xF, j=t1&0xF; compare g[i] < g[j]) fixes tbl load/slt order and the a1/a0 colours of i/j (96.3->96.6). Left only the top block: t1's addiu is scheduled before slti (target after) and the a0[4] chain gets v1 instead of v0 (a1[4] load should land in a0); explain says n44/n47/n48 (t0 chain) must be coloured before n50 (a1[4] load). Tried: t1 assigned before t0 (96.5, load order ok but colours swap), i/j assigned before the &= (96.2-ish, i/j get a4/a3), no pragma (96.5), j declared before i (no change). Untried: inline helper taking unsigned short, t1 via separate unsigned char local, permuter on this form. */
#include "symbols.h"

extern int g_9bd170;
extern int g_9bd0f0;
extern char *g_9bd188;
extern unsigned char g_366078[];

/* actor_clashCompareRanks 0x196750, 272 bytes */
#pragma push
#pragma opt_dead_assignments off
/* desc: Clash check for two boxes that returns -1 when the first box has the lower rank or both are the top kind, otherwise 0 if
 * either actor has state bits 0x600C00. */
int actor_clashCompareRanks(unsigned char *a0, unsigned char *a1)
{
  unsigned short t0;
  unsigned short t1;
  int j;
  int i;
  unsigned char c0, c1;
  c0 = a0[4];
  c1 = a1[4];
  t0 = c0 - 15;
  t1 = c1 - 15;
  if (t0 > 8)
  {
    return -1;
  }
  *(int *) (g_9bd188 + 0x494) &= 0xFDFFFFFF;
  i = t0 & 0xF;
  j = t1 & 0xF;
  if (g_366078[i] < g_366078[j])
  {
    return -1;
  }
  if (i == 8 && j == 8)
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
#pragma pop
