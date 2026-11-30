#include "symbols.h"

extern void actor_stepMoveVector(void *p, void *q, unsigned char mode);

/* actor_updatePosition 0x1614A0, 208 bytes */
/* desc: Saves the previous position, steps the movement vector unless frozen, and records the new position copies. */
void actor_updatePosition(Actor *a, char *b, unsigned char mode)
{
    a->h00a = a->s000;
    a->h00c = a->s002;
    if (!(*(int *)(b + 8) & 0x92400)) {
        actor_stepMoveVector(((short *)a), b, mode);
    }
    a->h00e = a->s000;
    a->h010 = a->s002;
    if (a->b030 & 3) {
        a->h03c = a->s000;
    }
    if (a->b031 & 3) {
        a->h03e = a->s002;
    }
    if ((*(unsigned char *)(b + 0x1f) & 0x80) == 0) {
        a->h012 = a->s000;
    }
    if ((*(unsigned char *)(b + 0x1f) & 0x40) == 0) {
        a->h014 = a->s002;
    }
}
