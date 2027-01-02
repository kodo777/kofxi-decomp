#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "actor.h"
#include "scene.h"
extern int actor_getOpponentSide(int);
extern void actor_resetBranchContactState(void *, int);

/* actor_enterState20000KeepStateRefill 0x170480, 272 bytes */
/* desc: State entry that adds state bit 0x20000 without beginning a new state entry, arms the side timer and refills the values. */
void actor_enterState20000KeepStateRefill(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int i;
    unsigned char j;
    actor_clearStateEntryFlags(obj);
    obj->state |= 0x20000;
    obj->flipFlags &= 0xC3;
    j = (obj->id & 0xC) >> 2;
    g_sides[j].h36 = 600;
    g_sides[j].h2e = 1200;
    g_sides[j].h30[(obj->id & 0x30) >> 4] = 1200;
    obj->s4d4 = 0;
    obj->flags270 &= 0x600;
    i = actor_getOpponentSide(obj->id) & 0xff;
    g_sides[i].b07 = 0;
    actor_resetBranchContactState(obj, i);
    actor_resetScriptState(obj);
}
