#include "symbols.h"

extern unsigned short pad_readButtons(int, int, int);
extern unsigned char menu_moveCursorByTable(void *, int, int);
extern void FUN_0014e3f0(int, int);
extern void net_startScreenExit(void *);
extern void net_setPendingScene(void *, void *);
extern void FUN_002099d0(void *);
extern char D_3d6f10[];
extern char net_listNameConfirmInit[];
extern char net_listSelectRestoreCursor[];
extern char net_nameEntryInit[];
extern char net_listMenuReturnInit[];
extern char net_listEditLoop[];
extern int g_1dfbe88;
extern int g_1dfbe80;

/* net_listSelectLoop 0x349A30, 368 bytes */
/* desc: Selects a slot in a registered name list, opening name entry for an empty slot or the edit popup for a used one. */
/* permclean: removed the new_var (0) and new_var2 (byte view of e, now e[].b[0x20]) aliases and the redundant & 0xFFFF and & 0xFF on the call results; kept: buttons, the 16-bit copy of pad (without it the second andi 0xffff is gone, 93.4%) */
void net_listSelectLoop(void)
{
  struct Ent34 *e;
  int pad;
  unsigned short buttons;  /* 16-bit copy of pad: forces the second andi 0xffff, into a1 */
  if (g_1dfbe88 == 1)
  {
    e = g_9bef90;
  }
  else
  {
    e = g_9bece0;
  }
  pad = pad_readButtons(3, 2, 0);
  g_1de4378 = menu_moveCursorByTable(D_3d6f10, (unsigned char) g_1de4378, pad);
  buttons = pad;
  if (buttons & 0x2000)
  {
    if (*(unsigned short *)&e[g_1de4378] == 0xFFFF)
    {
      FUN_0014e3f0(0x126, 0);
      net_setPendingScene(net_listNameConfirmInit, net_listSelectRestoreCursor);
      g_1dfbe80 = g_1de4378;
      net_startScreenExit(net_nameEntryInit);
      return;
    }
    FUN_0014e3f0(0x126, 0);
    if (e[g_1de4378].b[0x20] == 0)
    {
      g_1de4378 = g_1de4378 + 0x14;
    }
    else
    {
      g_1de4378 = g_1de4378 + 0x28;
    }
    FUN_002099d0(net_listEditLoop);
  }
  else if (buttons & 0x4000)
  {
    FUN_0014e3f0(0x13E, 0);
    net_startScreenExit(net_listMenuReturnInit);
  }
}
