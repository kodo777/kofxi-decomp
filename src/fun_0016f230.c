#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "actor.h"
#include "scene.h"

extern void actor_beginStateEntry(Actor *);
extern int actor_getOpponentSide(int);
extern void actor_resetBranchContactState(void *, int, int);

/* actor_enterState2000Slot65 0x16F230, 240 bytes */
/* desc: State entry handler (g_3631c0 slot 65) that sets state bit 0x2000, sets the side's h2e timer and sets s39a/s39c to 4. */
void actor_enterState2000Slot65(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int i;
    actor_beginStateEntry(obj);
    obj->state = obj->state & 0x80802001;
    g_sides[(obj->id & 0xC) >> 2].h2e = 1200;
    obj->state |= 0x2000;
    obj->flipFlags &= 0xC3;
    *(short *)((char *)obj + 2) = 0x2A0;
    obj->flags270 &= 0x600;
    i = actor_getOpponentSide(obj->id) & 0xff;
    g_sides[i].b07 = 0;
    obj->hitCheckTimer = 4;
    obj->catchCheckTimer = 4;
    actor_resetBranchContactState(obj, i * 0x248, i);
    actor_resetScriptState(obj);
}
