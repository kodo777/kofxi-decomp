/* NON-MATCHING best attempt: best 93.3%: lbu/addiu hoist of a1 byte and redundant andi 0xffff missing (264 vs 268 bytes), regs a4/a3/a2 vs a1/a0/t0; tried t1 as short/int/early/late, x1 int temp, c1 uchar temp, nested tail */
#include "symbols.h"

extern int g_9bd170;
extern int g_9bd0f0;
extern char *g_9bd188;
extern unsigned char g_366078[];

/* FUN_00196750 0x196750, 272 bytes */
int FUN_00196750(char *a0, char *a1)
{
  unsigned short t0 = (unsigned char) a0[4] - 15;
  int x1 = (unsigned char) a1[4] - 15;
  int t1;
  int i, j;
  if (t0 >= 9)
  {
    return -1;
  }
  t1 = x1;
  i = t0 & 0xF;
  j = (unsigned short) t1 & 0xF;
  *(int *) (g_9bd188 + 0x494) &= 0xFDFFFFFF;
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
