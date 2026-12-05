#include "symbols.h"

extern void actor_stepMoveVector(void *p, void *q, unsigned char mode);

/* actor_updatePosition 0x1614A0, 208 bytes */
/* desc: Saves the previous position, steps the movement vector unless frozen, and records the new position copies. */
void actor_updatePosition(Actor *a, char *b, unsigned char mode)
{
    a->prevPosX = a->posX;
    a->prevPosY = a->posY;
    if (!(*(int *)(b + 8) & 0x92400)) {
        actor_stepMoveVector(((short *)a), b, mode);
    }
    a->movedPosX = a->posX;
    a->movedPosY = a->posY;
    if (a->moveFlagsX & 3) {
        a->activePosX = a->posX;
    }
    if (a->moveFlagsY & 3) {
        a->activePosY = a->posY;
    }
    if ((*(unsigned char *)(b + 0x1f) & 0x80) == 0) {
        a->anchorPosX = a->posX;
    }
    if ((*(unsigned char *)(b + 0x1f) & 0x40) == 0) {
        a->anchorPosY = a->posY;
    }
}
