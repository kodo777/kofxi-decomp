#include "symbols.h"

/* FUN_002076f0 0x2076F0, 96 bytes */
#pragma push
#pragma opt_dead_assignments off
int FUN_002076f0(int a)
{
  int r;
  int s;
  if (a < 33)
  {
    return 1;
  }
  if (a == 255)
  {
    return 1;
  }
  if (a > (41 - 1))
  {
    a -= 1;
  }
  r = 1;
  s = r << (a - 33);
  if (s & (0x3fff & g_9bec80))
  {
    return r;
  }
  return 0;
}
#pragma pop
