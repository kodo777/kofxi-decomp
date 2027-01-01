#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "scene.h"
#include "actor.h"

extern void actor_beginStateEntry(Actor *);
extern int actor_getOpponentSide(int);
extern void actor_resetBranchContactState(void *);

/* actor_enterState20000TimedRefill 0x170230, 288 bytes */
/* desc: State entry that sets state bit 0x20000, arms the 600 side timer and refills the values. */
void actor_enterState20000TimedRefill(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    unsigned char i;
    actor_beginStateEntry(obj);
    actor_clearStateEntryFlags(obj);
    obj->state &= 0x80800001;
    obj->state |= 0x20000;
    obj->flipFlags &= 0xc3;
    i = (obj->id & 0xc) >> 2;
    *(short *)((char *)&g_sides[0].h36 + i * 0x248) = 600;
    *(short *)((char *)&g_sides[0].h2e + i * 0x248) = 1200;
    *(short *)((char *)&g_sides[0].h30 + i * 0x248 + ((obj->id & 0x30) >> 4) * 2) = 1200;
    obj->s4d4 = 0;
    obj->flags270 &= 0x600;
    *((unsigned char *)&g_sides[0].b07 + (actor_getOpponentSide(obj->id) & 0xff) * 0x248) = 0;
    actor_resetBranchContactState(obj);
    actor_resetScriptState(obj);
}
