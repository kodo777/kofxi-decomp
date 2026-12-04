#include "symbols.h"

extern unsigned short *file_getGamePlayPack5Entry5(void);
extern int pad_appendInputScript(PadSlot *p, unsigned short *q, int flag);

/* desc: Feeds a simulated motion plus buttons into a pad slot, using an input script from the gameplay file for ids from 0x23. */
int pad_feedSlotCommand(int a0, int a1, unsigned short a2, int a3)
{
  unsigned short *t;
  unsigned short *p;
  int i;
  if (a1 < 0x23)
  {
    pad_feedSlotStep(a0, a1, a2 & 0x3f00, a3);
    return 0;
  }
  t = file_getGamePlayPack5Entry5();
  i = a1;
  i = i - 0x23;
  if ((*t) <= i)
  {
    return 0;
  }
  p = t + ((unsigned short) (((unsigned) t[i + 1]) >> 1));
  pad_appendInputScript(&g_padSlots[a0], p, 0);
  pad_feedSlotStep(a0, 0, a2 & 0x3f00, a3);
  return 0;
}
