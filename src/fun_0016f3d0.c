#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "actor.h"
#include "scene.h"

extern void actor_beginStateEntry(Actor *);
extern int actor_getOpponentSide(int);
extern void actor_loadVelAccel(int, int, int, int, int);
extern void actor_resetBranchContactState(void *);
extern void fx_createToolBackTask(void *);

/* actor_enterState12000ToolBack 0x16F3D0, 304 bytes */
/* desc: State entry that sets state bits 0x12000, arms the side timers and creates the tool-back effect task. */
void actor_enterState12000ToolBack(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    unsigned char j;
    actor_beginStateEntry(obj);
    obj->state = obj->state & 0x80812001;
    obj->state |= 0x12000;
    j = (obj->id & 0xC) >> 2;
    actor_loadVelAccel(0xC00, 0, 0xC00, 0xF0A8, (int)obj);
    g_sides[j].h36 = 600;
    obj->flags270 &= 0x600;
    g_sides[actor_getOpponentSide(obj->id) & 0xff].b07 = 0;
    g_sides[j].h2e = 1200;
    obj->flags270 |= 0x4000;
    obj->flipFlags |= 0x3C;
    actor_resetBranchContactState(obj);
    fx_createToolBackTask(obj);
    actor_resetScriptState(obj);
}
