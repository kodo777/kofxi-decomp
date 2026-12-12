#include "symbols.h"

extern int pad_readButtons(int, int, int);
extern void FUN_0014e3f0(int, int);
extern void net_startScreenExit(void *);
extern int menu_stepIndexLeftRight(int, int, int);
extern void FUN_002099d0(void *, int);
extern volatile unsigned char g_1de42f8;
extern int g_1de42e0[];

/* net_netcnfSelectLoop 0x345420, 336 bytes */
/* desc: Moves between the valid network-config combinations with left/right and checks the chosen one on confirm, or leaves on
 * cancel. */
void net_netcnfSelectLoop(void)
{
  int s0 = g_1de4378;
  int s1 = pad_readButtons(3, 2, 0) & 0xffff;
  int a1;
  if (s1 & 0x2000)
  {
    FUN_0014e3f0(0x126, 0);
    net_startScreenExit(net_netcnfCheckSelected);
    return;
  }
  if (s1 & 0x4000)
  {
    FUN_0014e3f0(0x13e, 0);
    net_startScreenExit(net_bootMenuReturnInit);
    return;
  }
  a1 = menu_stepIndexLeftRight(g_1de42f8, (unsigned char) g_1de4378, s1) & 0xff;
  g_1de4378 = a1;
  while (g_1de42e0[a1] != 0)
  {
    if (s0 == a1)
    {
      if (!(a1 = g_1de4378))
      {
      }
      a1 = (int) ((long) a1);
      a1 = a1 + 1;
      g_1de4378 = a1;
    }
    a1 = menu_stepIndexLeftRight(g_1de42f8, (unsigned char) g_1de4378, s1) & 0xff;
    g_1de4378 = a1;
  }

  if (a1 != s0)
  {
    FUN_002099d0(net_netcnfSelectRefresh, a1);
  }
}
