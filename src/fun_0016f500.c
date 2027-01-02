#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "actor.h"
#include "scene.h"

extern void actor_beginStateEntry(Actor *);
extern int actor_getOpponentSide(int);
extern void actor_resetBranchContactState(void *);

/* actor_enterState12000GroundRefill 0x16F500, 304 bytes */
/* desc: State entry that sets state bits 0x12000, puts the actor at height 0x2A0 and refills the side and member values to 1200. */
void actor_enterState12000GroundRefill(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    actor_beginStateEntry(obj);
    obj->state = obj->state & 0x80812001;
    obj->state |= 0x12000;
    obj->flipFlags |= 0x3C;
    *(short *)((char *)obj + 2) = 0x2A0;
    obj->flags270 &= 0x600;
    g_sides[actor_getOpponentSide(obj->id) & 0xff].b07 = 0;
    g_sides[(unsigned char)((obj->id & 0xC) >> 2)].h2e = 1200;
    g_sides[(obj->id & 0xC) >> 2].h30[(obj->id & 0x30) >> 4] = 1200;
    obj->s4d4 = 0;
    actor_resetBranchContactState(obj);
    actor_resetScriptState(obj);
}
