#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "actor.h"

extern void actor_beginStateEntry(Actor *);
extern int actor_getOpponentSide(int);
extern void actor_resetBranchContactState(void *, int);
extern void actor_loadJumpVelocity(int, int, int, Actor *);

/* actor_enterState20000080 0x16BF00, 192 bytes */
/* desc: State entry handler that sets state bits 0x20000080 and loads motion parameters (mode 1, scale 0). */
void actor_enterState20000080(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int i;
    unsigned int t;
    actor_beginStateEntry(obj);
    t = obj->state & 0xA0800080;
    obj->state = t;
    obj->state = t | 0x20000080;
    actor_loadJumpVelocity(obj->charId, 1, 0, obj);
    obj->flags270 &= 0x600;
    i = actor_getOpponentSide(obj->id) & 0xff;
    g_sides[i].b07 = 0;
    obj->flags270 |= 0x4000;
    actor_resetBranchContactState(obj, i);
    actor_resetScriptState(obj);
}
