#include "symbols.h"

extern short *side_getPointActor(int);

/* actor_updateTurnFlag 0x18B4F0, 128 bytes */
/* desc: Sets flags498 bit 1 when the opponent is behind the actor, otherwise clears it. */
void actor_updateTurnFlag(Actor *obj)
{
    short *p = side_getPointActor(obj->id);
    short a, b;
    obj->flags498 &= ~1;
    b = *p;
    a = obj->posX;
    if (a != b) {
        if (obj->flipFlags & 2) {
            if (b > a) {
                return;
            }
        } else {
            if (a > b) {
                return;
            }
        }
        obj->flags498 |= 1;
    }
}
