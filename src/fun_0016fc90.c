#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "actor.h"
#include "scene.h"

extern void actor_beginStateEntry(Actor *);
extern int actor_getOpponentSide(int);
extern void actor_loadVelAccel(int, int, int, int, int);
extern void actor_resetBranchContactState(void *, int);

/* actor_enterState44000EmptyMember 0x16FC90, 288 bytes */
/* desc: State entry that sets state bits 0x44000, zeroes the member's side value and sets the actor's s4d4 to 1200. */
void actor_enterState44000EmptyMember(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int i, k;
    actor_beginStateEntry(obj);
    obj->state = obj->state & 0x80844001;
    obj->state |= 0x44000;
    actor_loadVelAccel(0xF300, 0, 0xC00, 0xF600, (int)obj);
    obj->flipFlags |= 0x3C;
    obj->collisionFlags |= 0x80;
    obj->flags270 &= 0x600;
    i = actor_getOpponentSide(obj->id) & 0xff;
    g_sides[i].b07 = 0;
    obj->flags270 |= 0x4000;
    actor_resetBranchContactState(obj, i);
    k = (obj->id & 0xC) >> 2;
    g_sides[k & 0xff].h30[(obj->id & 0x30) >> 4] = 0;
    obj->s4d4 = 1200;
    actor_resetScriptState(obj);
}
