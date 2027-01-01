#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "actor.h"

extern void actor_beginStateEntry(Actor *);
extern int actor_getOpponentSide(int);
extern void actor_resetBranchContactState(void *, int);

/* actor_enterState10000 0x1705A0, 176 bytes */
/* desc: State entry that sets state bit 0x10000 and resets branch and contact state. */
void actor_enterState10000(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int i;
    unsigned int t;
    actor_beginStateEntry(obj);
    actor_clearStateEntryFlags(obj);
    t = obj->state & 0x80800001;
    obj->state = t;
    obj->state = t | 0x10000;
    obj->flipFlags |= 0x3c;
    obj->flags270 &= 0x600;
    i = actor_getOpponentSide(obj->id) & 0xff;
    g_sides[i].b07 = 0;
    actor_resetBranchContactState(obj, i);
    actor_resetScriptState(obj);
}
