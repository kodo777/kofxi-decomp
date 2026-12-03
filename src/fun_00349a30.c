#include "symbols.h"

extern unsigned short FUN_001a3420(int, int, int);
extern unsigned char menu_moveCursorByTable(void *, int, int);
extern void FUN_0014e3f0(int, int);
extern void net_startScreenExit(void *);
extern void net_setPendingScene(void *, void *);
extern void FUN_002099d0(void *);
extern char D_3d6f10[];
extern char net_listNameConfirmInit[];
extern char FUN_0034a090[];
extern char FUN_00347a30[];
extern char FUN_00349240[];
extern char net_listEditLoop[];
extern int g_1dfbe88;
extern int g_1dfbe80;

/* net_listSelectLoop 0x349A30, 368 bytes */
/* desc: Selects a slot in a registered name list, opening name entry for an empty slot or the edit popup for a used one. */
void net_listSelectLoop(void)
{
  int new_var;
  struct Ent34 *e;
  int pad;
  unsigned char *new_var2;
  unsigned short a1;
  if (g_1dfbe88 == 1)
  {
    e = g_9bef90;
  }
  else
  {
    e = g_9bece0;
  }
  pad = FUN_001a3420(3, 2, 0) & 0xFFFF;
  g_1de4378 = menu_moveCursorByTable(D_3d6f10, (unsigned char) g_1de4378, pad) & 0xFF;
  a1 = pad;
  if (a1 & 0x2000)
  {
    if ((*((unsigned short *) (&e[g_1de4378]))) == 0xFFFF)
    {
      FUN_0014e3f0(0x126, 0);
      net_setPendingScene(net_listNameConfirmInit, FUN_0034a090);
      g_1dfbe80 = g_1de4378;
      net_startScreenExit(FUN_00347a30);
      return;
    }
    new_var2 = (unsigned char *) e;
    new_var = 0;
    FUN_0014e3f0(0x126, 0);
    if (new_var2[(g_1de4378 * 34) + 0x20] == new_var)
    {
      g_1de4378 = g_1de4378 + 0x14;
    }
    else
    {
      g_1de4378 = g_1de4378 + 0x28;
    }
    FUN_002099d0(net_listEditLoop);
  }
  else
    if (a1 & 0x4000)
  {
    FUN_0014e3f0(0x13E, 0);
    net_startScreenExit(FUN_00349240);
  }
}
