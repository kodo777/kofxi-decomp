#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "actor.h"
#include "scene.h"

extern void actor_beginStateEntry(Actor *);
extern int actor_getOpponentSide(int);
extern void actor_resetBranchContactState(void *, int, int, int);
extern void actor_loadVelAccel(int, int, int, int, int);

/* actor_enterState44000StageFlag 0x16F800, 432 bytes */
/* desc: State entry that sets state bits 0x44000, calls actor_loadVelAccel, clears the stage side flag and two member bytes. */
void actor_enterState44000StageFlag(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int i;
    unsigned char j;
    unsigned int t;
    actor_beginStateEntry(obj);
    t = obj->state & 0x80844001;
    obj->state = t;
    obj->state = t | 0x44000;
    actor_loadVelAccel(0xF300, 0, 0xC00, 0xF600, (int)obj);
    obj->collisionFlags |= 0x80;
    obj->flags270 &= 0x600;
    i = actor_getOpponentSide(obj->id) & 0xff;
    g_sides[i].b07 = 0;
    j = ((obj->id & 0xC) >> 2) & 0xff;
    g_sides[j].h2e = 1200;
    obj->flags270 |= 0x4000;
    actor_resetBranchContactState(obj, j, 1200, i);
    obj->flipFlags |= 0x3C;
    obj->flipFlags |= 0x80;
    stage_setSideFlag((obj->id & 0xC) >> 2, 0);
    g_sides[(obj->id & 0xC) >> 2].member[(obj->id & 0x30) >> 4].m18 = 0;
    g_sides[(obj->id & 0xC) >> 2].member[(obj->id & 0x30) >> 4].m19 = 0;
    actor_resetScriptState(obj);
}
