#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "actor.h"
#include "scene.h"

extern void actor_beginStateEntry(Actor *);
extern int actor_getOpponentSide(int);
extern void actor_resetBranchContactState(void *);

/* actor_enterState12000GroundRefillClear8c 0x16FAC0, 304 bytes */
/* desc: State entry like the 0x12000 ground refill but clearing bits 0x3C of byte 0x8C instead of setting them. */
void actor_enterState12000GroundRefillClear8c(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    actor_beginStateEntry(obj);
    obj->state = obj->state & 0x80812001;
    obj->state |= 0x12000;
    obj->flipFlags &= 0xC3;
    *(short *)((char *)obj + 2) = 0x2A0;
    obj->flags270 &= 0x600;
    g_sides[actor_getOpponentSide(obj->id) & 0xff].b07 = 0;
    g_sides[((obj->id & 0xC) >> 2)].h2e = 1200;
    g_sides[(obj->id & 0xC) >> 2].h30[(obj->id & 0x30) >> 4] = 1200;
    obj->s4d4 = 0;
    actor_resetBranchContactState(obj);
    actor_resetScriptState(obj);
}
