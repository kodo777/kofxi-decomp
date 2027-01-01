#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "actor.h"
#include "scene.h"

extern void actor_beginStateEntry(Actor *);
extern void actor_loadState2000VelAccel(Actor *);
extern int actor_getOpponentSide(int);
extern void actor_resetBranchContactState(void *, int);

/* actor_enterState2000Slot60 0x16EC00, 304 bytes */
/* desc: State entry handler (g_3631c0 slot 60) that sets state bit 0x2000, starts the side's h36 timer and sets side flag 0x100. */
void actor_enterState2000Slot60(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int i;
    unsigned char k;
    unsigned int t;
    actor_beginStateEntry(obj);
    t = obj->state & 0x80802001;
    obj->state = t;
    obj->state = t | 0x2000;
    k = (obj->id & 0xC) >> 2;
    actor_loadState2000VelAccel(obj);
    g_sides[k].h36 = 600;
    obj->flags270 &= 0x600;
    i = actor_getOpponentSide(obj->id) & 0xff;
    g_sides[i].b07 = 0;
    obj->flags270 |= 0x4000;
    obj->flipFlags |= 0x3C;
    actor_resetBranchContactState(obj, i);
    actor_resetScriptState(obj);
    g_sides[(obj->id & 0xC) >> 2].flags0c |= 0x100;
}
