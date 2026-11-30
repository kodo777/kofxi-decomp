#include "symbols.h"
extern void pad_feedSlotCommand();
extern unsigned char s_3dc770[];

/* com_inputGuardByHeight 0x13CE20, 192 bytes */
/* desc: Issues the guard direction input matching the attacker's attack height class. */
void com_inputGuardByHeight(int *a, unsigned char *b)
{
    int r;
    a[143] |= 0x80;
    r = actor_getPadSlot(a[55]);
    switch (s_3dc770[b[516]]) {
    case 1:
    case 2:
    case 3:
        pad_feedSlotCommand(r, 8, 0, 1);
        break;
    case 4:
        pad_feedSlotCommand(r, 7, 0, 1);
        break;
    default:
        pad_feedSlotCommand(r, 8, 0, 1);
        break;
    }
}
