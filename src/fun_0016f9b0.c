#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "actor.h"
#include "scene.h"

extern void actor_beginStateEntry(Actor *);
extern int actor_getOpponentSide(int);
extern void actor_loadVelAccel(int, int, int, int, int);
extern void actor_resetBranchContactState(void *, int);

/* actor_enterState12000Timed 0x16F9B0, 272 bytes */
/* desc: State entry that sets state bits 0x12000 and arms the side timers without creating the tool-back effect. */
void actor_enterState12000Timed(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int i;
    unsigned char j;
    actor_beginStateEntry(obj);
    obj->state = obj->state & 0x80812001;
    obj->state |= 0x12000;
    j = (obj->id & 0xC) >> 2;
    actor_loadVelAccel(0xC00, 0, 0xC00, 0xF0A8, (int)obj);
    g_sides[j].h36 = 600;
    obj->flags270 &= 0x600;
    i = actor_getOpponentSide(obj->id) & 0xff;
    g_sides[i].b07 = 0;
    obj->flags270 |= 0x4000;
    obj->flipFlags |= 0x3C;
    actor_resetBranchContactState(obj, i);
    actor_resetScriptState(obj);
}
