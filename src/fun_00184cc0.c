#include "symbols.h"
extern int side_getPointActorByIndex(int i);
extern void com_update(int o);

/* com_updateMemberControl 0x184CC0, 224 bytes */
/* desc: Runs the computer control update for a side's object when its member state allows it and the game flag permits. */
void com_updateMemberControl(char *a0)
{
    short *q = *(short **)(a0 + 16);
    unsigned char *p = (unsigned char *)side_getSlot1Actor(*q);
    char *o;
    if (p == 0) return;
    o = (char *)side_getPointActorByIndex(*q);
    if (o == 0) return;
    if ((*(int *)(o + 220) & 0x200) == 0) return;
    if (g_9ba208 & 0x8000) return;
    switch (p[4 + ((unsigned)(*(int *)(o + 220) & 0x30) >> 4)]) {
    case 0:
    case 2:
    case 3:
    case 4:
    case 10:
    case 11:
    case 12:
    case 13:
        if ((*(int *)(o + 0x49c) & 0x8000100) == 0) {
            com_update((int)o);
        }
        pad_updateSlotUnlessLocked(actor_getPadSlot(*(int *)(o + 220)));
        break;
    case 1:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    default:
        break;
    }
}
