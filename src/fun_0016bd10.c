#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "actor.h"

extern int actor_getOpponentSide(int);
extern void actor_resetBranchContactState(void *, int);
extern void actor_beginStateEntry(Actor *);

/* actor_enterState20000020 0x16BD10, 160 bytes */
/* desc: State entry handler that masks the actor state word and sets state bits 0x20000020. */
void actor_enterState20000020(int *arg)
{
    Actor *o = (Actor *)arg[4];
    int i;
    unsigned t;
    actor_beginStateEntry(o);
    t = o->state & 0xa0b80020;
    o->state = t;
    o->state = t | 0x20000020;
    o->flags270 &= 0x600;
    i = actor_getOpponentSide(o->id) & 0xff;
    g_sides[i].b07 = 0;
    actor_resetBranchContactState(o, i);
    actor_resetScriptState(o);
    o->jumpStartCount = 0;
}
