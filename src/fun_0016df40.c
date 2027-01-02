#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "actor.h"

extern int actor_getOpponentSide(int);
extern void actor_resetBranchContactState(void *, int);
extern void actor_beginStateEntry(Actor *);

/* actor_enterState01000000 0x16DF40, 160 bytes */
/* desc: State entry handler (g_3631c0 slot 48) that sets state bit 0x01000000. */
void actor_enterState01000000(int *arg)
{
    Actor *o = (Actor *)arg[4];
    int i;
    unsigned t;
    actor_beginStateEntry(o);
    t = o->state & 0x81800001;
    o->state = t;
    o->state = t | 0x01000000;
    o->flags270 &= 0x600;
    i = actor_getOpponentSide(o->id) & 0xff;
    g_sides[i].b07 = 0;
    actor_resetBranchContactState(o, i);
    actor_resetScriptState(o);
}
