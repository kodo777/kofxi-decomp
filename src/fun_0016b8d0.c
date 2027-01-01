#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "actor.h"

extern int actor_getOpponentSide(int);
extern void actor_resetBranchContactState(void *, int);
extern void actor_beginStateEntry(Actor *);

/* actor_enterState20000002 0x16B8D0, 160 bytes */
/* desc: State entry handler that masks the actor state word and sets state bits 0x20000002. */
void actor_enterState20000002(int *arg)
{
    Actor *o = (Actor *)arg[4];
    int i;
    actor_beginStateEntry(o);
    o->state &= 0xA0800002;
    o->state |= 0x20000002;
    o->flags270 &= 0x600;
    i = actor_getOpponentSide(o->id) & 0xff;
    g_sides[i].b07 = 0;
    actor_resetBranchContactState(o, i);
    actor_resetScriptState(o);
}
