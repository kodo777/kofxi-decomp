#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "actor.h"

extern int actor_getOpponentSide(int);
extern void actor_resetBranchContactState(void *, int);
extern void actor_beginStateEntry(Actor *);

/* actor_enterState10 0x16BBE0, 144 bytes */
/* desc: State entry handler that masks the actor state word and sets state bit 0x10. */
void actor_enterState10(int *arg)
{
    Actor *o = (Actor *)arg[4];
    int i;
    actor_beginStateEntry(o);
    o->state &= 0x80800010;
    o->state |= 0x10;
    o->flags270 &= 0x600;
    i = actor_getOpponentSide(o->id) & 0xff;
    g_sides[i].b07 = 0;
    actor_resetBranchContactState(o, i);
    actor_resetScriptState(o);
}
