#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "actor.h"
#include "scene.h"

extern void actor_beginStateEntry(Actor *);
extern int actor_getOpponentSide(int);
extern void actor_resetBranchContactState(void *, int, int);

/* actor_enterState20000Refill 0x16FF20, 272 bytes */
/* desc: State entry that sets state bit 0x20000 and refills the side and member values to 1200. */
void actor_enterState20000Refill(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int i;
    unsigned char j;
    actor_beginStateEntry(obj);
    actor_clearStateEntryFlags(obj);
    obj->state = obj->state & 0x80800001;
    obj->state |= 0x20000;
    obj->flipFlags &= 0xC3;
    obj->flags270 &= 0x600;
    i = actor_getOpponentSide(obj->id) & 0xff;
    g_sides[i].b07 = 0;
    j = (obj->id & 0xC) >> 2;
    g_sides[j].h2e = 1200;
    g_sides[j].h30[(obj->id & 0x30) >> 4] = 1200;
    obj->s4d4 = 0;
    actor_resetBranchContactState(obj, 1200, j * 0x248);
    actor_resetScriptState(obj);
}
