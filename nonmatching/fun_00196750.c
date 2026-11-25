/* NON-MATCHING best attempt: best 96.3%: #pragma opt_dead_assignments off (push/pop) + original form gives 96.3% (from 96.2). Left: t1 addiu scheduled before slti (target after, with lbu into a0) and tbl loads / slt operands swapped. Tried this run: mirrored compare tbl[t0]<tbl[t1] (fixes slt/load order but swaps a0/a1 for t0&0xF/t1&0xF), t1 assigned after the t0>8 check (longer), t1 declared first (96.2), int t1 with (unsigned short) casts (longer), param copies to locals (no change), unsigned char * params (no change). Target's t1 gets andi 0xffff twice (delay slot + again): maybe an inline helper taking unsigned short, untried. Good permuter candidate (register-only). */
#include "symbols.h"

extern int g_9bd170;
extern int g_9bd0f0;
extern char *g_9bd188;
extern unsigned char g_366078[];

/* FUN_00196750 0x196750, 272 bytes */
#pragma push
#pragma opt_dead_assignments off
int FUN_00196750(unsigned char *a0, unsigned char *a1)
{
  unsigned short t0 = a0[4] - 15;
  unsigned short t1 = a1[4] - 15;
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
#pragma pop
