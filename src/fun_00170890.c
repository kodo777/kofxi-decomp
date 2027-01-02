#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "actor.h"

extern void actor_beginStateEntry(Actor *);
extern int actor_getOpponentSide(int);
extern void actor_resetBranchContactState(void *, int);

/* actor_enterStateFlag10000000 0x170890, 224 bytes */
/* desc: State entry that sets flags498 bit 0x10000000 and arms the 600 side timer. */
void actor_enterStateFlag10000000(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int i;
    actor_beginStateEntry(obj);
    actor_clearStateEntryFlags(obj);
    obj->state &= 0x80800001;
    obj->flags498 |= 0x10000000;
    i = (obj->id & 0xc) >> 2;
    g_sides[i & 0xff].h36 = 600;
    obj->flags270 &= 0x600;
    i = actor_getOpponentSide(obj->id) & 0xff;
    g_sides[i].b07 = 0;
    actor_resetBranchContactState(obj, i);
    actor_resetScriptState(obj);
}
