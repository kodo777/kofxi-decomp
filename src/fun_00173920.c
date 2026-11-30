#include "symbols.h"
extern void FUN_001a0560(void);

/* desc: Appends the actor to the 128-entry draw queue that actor_flushDrawQueue draws. */
void actor_addToDrawQueue(Actor *p)
{
    if (((int *)p) != 0) {
        if ((unsigned)g_9b6dc0 < 128) {
            if (actor_isUnknownDrawId(p->id) != 0) {
                FUN_001a0560();
            }
            g_9b6bc0[g_9b6dc0++] = (int)((int *)p);
        } else {
            FUN_001a0560();
        }
    } else {
        FUN_001a0560();
    }
}
