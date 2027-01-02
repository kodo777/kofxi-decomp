#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "actor.h"
#include "scene.h"

extern void actor_beginStateEntry(Actor *);
extern int actor_getOpponentSide(int);
extern void actor_resetBranchContactState(void *);
extern void fx_clearSideScreenDim(Actor *);

/* actor_enterState44000ClearMember 0x16F630, 464 bytes */
/* desc: State entry that sets state bits 0x44000, zeroes the member's side-slot values and moves the 1200 into the actor. */
void actor_enterState44000ClearMember(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int o;
    actor_beginStateEntry(obj);
    obj->state = obj->state & 0x80844001;
    obj->state |= 0x44000;
    obj->flipFlags |= 0x3C;
    obj->collisionFlags |= 0x80;
    obj->flags270 &= 0x600;
    g_sides[actor_getOpponentSide(obj->id) & 0xff].b07 = 0;
    o = (unsigned char)((obj->id & 0xC) >> 2) * 0x248;
    *(short *)((char *)&g_sides[0].h2e + o) = 1200;
    actor_resetBranchContactState(obj);
    obj->flipFlags |= 0x3C;
    stage_setSideFlag((obj->id & 0xC) >> 2, 0);
    *((char *)&g_sides[0].member[0].m18 + ((obj->id & 0xC) >> 2) * 0x248 + (((obj->id & 0x30) >> 4) << 5)) = 0;
    *((char *)&g_sides[0].member[0].m19 + ((obj->id & 0xC) >> 2) * 0x248 + (((obj->id & 0x30) >> 4) << 5)) = 0;
    *(short *)((char *)&g_sides[0].h30 + o + ((obj->id & 0x30) >> 4) * 2) = 0;
    obj->s4d4 = 1200;
    fx_clearSideScreenDim(obj);
    actor_resetScriptState(obj);
}
