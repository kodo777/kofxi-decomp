#include "symbols.h"
extern void com_applyGuardInput(int, void *);
extern void com_startComboOp(int a, void *o);

/* com_startProjectileResponse 0x13D420, 160 bytes */
/* desc: Picks by weight between guarding and two roll actions as the answer to a projectile. */
void com_startProjectileResponse(char *o)
{
    switch (com_pickWeightedChoice(3, 3)) {
    case 0:
        *(int *)(o + 0x23c) |= 0x400;
        com_applyGuardInput(2, o);
        *(int *)(o + 0x238) &= ~0x40;
        break;
    case 1:
        *(int *)(o + 0x214) = 1;
        com_startComboOp(3, o);
        break;
    case 2:
        *(int *)(o + 0x214) = 1;
        com_startComboOp(4, o);
        break;
    }
}
