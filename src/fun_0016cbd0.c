#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "actor.h"

extern void actor_beginStateEntry(Actor *);
extern int actor_getOpponentSide(int);
extern void actor_resetBranchContactState(void *, int);
extern void actor_loadJumpVelocity(int, int, int, Actor *);

/* actor_enterState20000800 0x16CBD0, 176 bytes */
/* desc: State entry handler (g_3631c0 slot 95) that sets state bits 0x20000800. */
void actor_enterState20000800(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int i;
    unsigned int t;
    actor_beginStateEntry(obj);
    obj->state &= 0x80800801;
    obj->state |= 0x800;
    obj->state |= 0x20000000;
    actor_loadJumpVelocity(obj->charId, 1, 4, obj);
    obj->flags270 &= 0x600;
    i = actor_getOpponentSide(obj->id) & 0xff;
    g_sides[i].b07 = 0;
    actor_resetBranchContactState(obj, i);
    actor_resetScriptState(obj);
}
