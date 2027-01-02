#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "actor.h"

extern void actor_beginStateEntry(Actor *);
extern int actor_getOpponentSide(int);
extern void actor_resetBranchContactState(void *, int);

/* actor_enterState20200000 0x16CA20, 144 bytes */
/* desc: State entry handler (g_3631c0 slot 27) that sets state bits 0x20200000. */
void actor_enterState20200000(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int i;
    unsigned int t;
    actor_beginStateEntry(obj);
    t = obj->state & 0xA0A00000;
    obj->state = t;
    obj->state = t | 0x20200000;
    obj->flags270 &= 0x600;
    i = actor_getOpponentSide(obj->id) & 0xff;
    g_sides[i].b07 = 0;
    actor_resetBranchContactState(obj, i);
    actor_resetScriptState(obj);
}
