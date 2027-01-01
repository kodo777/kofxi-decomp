#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "actor.h"

extern int actor_getOpponentSide(int);
extern void actor_resetBranchContactState(void *, int);
extern void actor_beginStateEntry(Actor *);

/* actor_enterState04000000 0x16BA10, 160 bytes */
/* desc: State entry handler that sets state bit 0x04000000 and starts a 60-count timer. */
void actor_enterState04000000(int *arg)
{
    Actor *o = (Actor *)arg[4];
    int i;
    actor_beginStateEntry(o);
    o->state &= 0x84800000;
    o->state |= 0x04000000;
    o->timer = 60;
    o->flags270 &= 0x600;
    i = actor_getOpponentSide(o->id) & 0xff;
    g_sides[i].b07 = 0;
    actor_resetBranchContactState(o, i);
    actor_resetScriptState(o);
}
