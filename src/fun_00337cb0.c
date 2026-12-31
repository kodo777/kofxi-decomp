#include "symbols.h"
extern void pad_feedSlotCommand(int a, int b, int c, int d);

/* practice_updateDummyJump 0x337CB0, 448 bytes */
/* desc: Drives the practice dummy's repeated jump inputs for the chosen jump type. */
/* permclean: removed the new_var alias of p, register on st and the st copy of the 0x214 timer (now read in the condition); kept: nothing */
void practice_updateDummyJump(int x, char *p)
{
  int slot = actor_getPadSlot(*((int *) (p + 0xdc)));
  int jumpType = x / 3;
  if ((*((int *) (p + 0x214)) == 1) && (!((*((int *) (p + 0x490))) & 0x2000)))
  {
    switch (jumpType)
    {
      case 0:
      case 1:
        pad_feedSlotCommand(slot, 0, 0, 1);
        pad_feedSlotCommand(slot, 3, 0, 1);
        *((int *) (p + 0x238)) = 0;
        *((int *) (p + 0x214)) = 0;
        break;

      case 2:
        pad_feedSlotCommand(slot, 0, 0, 1);
        pad_feedSlotCommand(slot, 0x30, 0, 1);
        pad_feedSlotCommand(slot, 3, 0, 1);
        *((int *) (p + 0x214)) = 0;
        break;

      case 3:
        pad_feedSlotCommand(slot, 0, 0, 1);
        pad_feedSlotCommand(slot, 0x30, 0, 1);
        pad_feedSlotCommand(slot, 3, 0, 1);
        *((int *) (p + 0x214)) = 20;
        break;

      default:
        break;
    }

    *((short *) (p + 0x20c)) = 6;
    *((int *) (p + 0x220)) = 0;
    *((short *) (p + 0x22a)) = *((short *) (p + 0x228));
    *((short *) (p + 0x228)) = 0;
    return;
  }
  if ((jumpType == 3) && (((*((int *) (p + 0x214))) != 0) || ((*((int *) (p + 0x490))) & 0x2000)))
  {
    if ((*((int *) (p + 0x214))) > 0)
    {
      *((int *) (p + 0x214)) -= 1;
    }
    pad_feedSlotCommand(slot, 3, 0, 1);
  }
}
