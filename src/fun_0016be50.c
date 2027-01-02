#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "actor.h"

extern void actor_beginStateEntry(Actor *);
extern int actor_getOpponentSide(int);
extern void actor_resetBranchContactState(void *, int);
extern void actor_loadJumpVelocity(int, int, int, Actor *);

/* actor_enterState80 0x16BE50, 176 bytes */
/* desc: State entry handler that sets state bit 0x80 and loads motion parameters (mode 0, scale 0). */
void actor_enterState80(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int i;
    unsigned int t;
    actor_beginStateEntry(obj);
    t = obj->state & 0x80800080;
    obj->state = t;
    obj->state = t | 0x80;
    actor_loadJumpVelocity(obj->charId, 0, 0, obj);
    obj->flags270 &= 0x600;
    i = actor_getOpponentSide(obj->id) & 0xff;
    g_sides[i].b07 = 0;
    obj->flags270 |= 0x4000;
    actor_resetBranchContactState(obj, i);
    actor_resetScriptState(obj);
}
