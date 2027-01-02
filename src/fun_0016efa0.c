#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "actor.h"
#include "scene.h"

extern void actor_beginStateEntry(Actor *);
extern int actor_getOpponentSide(int);
extern void actor_loadVelAccel(int, int, int, int, int);
extern void actor_resetBranchContactState(void *, int);

/* actor_enterState4000Slot63 0x16EFA0, 288 bytes */
/* desc: State entry handler (g_3631c0 slot 63) that sets state bit 0x4000 and sets the side's h2e and h36 timers. */
void actor_enterState4000Slot63(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int i, k;
    actor_beginStateEntry(obj);
    obj->state = obj->state & 0x80804001;
    k = (obj->id & 0xC) >> 2;
    g_sides[k].h2e = 1200;
    obj->state |= 0x4000;
    actor_loadVelAccel(0xF300, 0, 0xC00, 0xF600, (int)obj);
    obj->flipFlags |= 0x3C;
    obj->collisionFlags |= 0x80;
    g_sides[k].h36 = 600;
    obj->flags270 &= 0x600;
    i = actor_getOpponentSide(obj->id) & 0xff;
    g_sides[i].b07 = 0;
    obj->flags270 |= 0x4000;
    actor_resetBranchContactState(obj, i);
    actor_resetScriptState(obj);
}
