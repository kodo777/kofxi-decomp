#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "actor.h"

extern void actor_beginStateEntry(Actor *);
extern int actor_getOpponentSide(int);
extern void actor_resetBranchContactState(void *, int);

/* actor_enterState4000 0x16E4C0, 144 bytes */
/* desc: State entry handler (g_3631c0 slots 54 and 58) that sets state bit 0x4000. */
void actor_enterState4000(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int i;
    unsigned int t;
    actor_beginStateEntry(obj);
    t = obj->state & 0x80804001;
    obj->state = t;
    obj->state = t | 0x4000;
    obj->flags270 &= 0x600;
    i = actor_getOpponentSide(obj->id) & 0xff;
    g_sides[i].b07 = 0;
    actor_resetBranchContactState(obj, i);
    actor_resetScriptState(obj);
}
