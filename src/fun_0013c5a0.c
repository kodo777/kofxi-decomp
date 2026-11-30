#include "symbols.h"

extern char *side_getPointActor(int);
extern int com_isMemberAttackInRange(char *, int);

/* com_rechooseBlockResponse 0x13C5A0, 208 bytes */
/* desc: While blocking a projectile, picks a weighted response that sets or clears the keep-guarding flag. */
int com_rechooseBlockResponse(char *p)
{
    char *q = side_getPointActor(*(int *)(p + 220));
    int r;
    unsigned int v;
    if (q == 0) {
        return 0;
    }
    v = (*(unsigned int *)(q + 220) & 0xc) >> 2;
    if (*(int *)(p + 572) & 0x800) {
        return 0;
    }
    if (com_isMemberAttackInRange(p, v) == 0) {
        return 0;
    }
    r = com_pickWeightedChoice(2, 3);
    switch (r) {
    default:
        break;
    case 0:
        *(int *)(p + 572) &= ~0x400;
        break;
    case 1:
        *(int *)(p + 572) |= 0x400;
        break;
    case 2:
        *(int *)(p + 572) &= ~0x400;
        return 0;
    }
    return 1;
}
