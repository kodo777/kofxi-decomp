#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "actor.h"

extern int actor_getOpponentSide(int);
extern void actor_resetBranchContactState(void *, int);
extern void actor_beginStateEntry(Actor *);

/* actor_enterState11000000 0x16E080, 160 bytes */
/* desc: State entry handler (g_3631c0 slot 50) that sets state bits 0x11000000. */
void actor_enterState11000000(int *arg)
{
    Actor *o = (Actor *)arg[4];
    int i;
    unsigned t;
    actor_beginStateEntry(o);
    t = o->state & 0x91800001;
    o->state = t;
    o->state = t | 0x11000000;
    o->flags270 &= 0x600;
    i = actor_getOpponentSide(o->id) & 0xff;
    g_sides[i].b07 = 0;
    actor_resetBranchContactState(o, i);
    actor_resetScriptState(o);
}
