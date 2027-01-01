#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "actor.h"

extern void actor_beginStateEntry(Actor *);
extern int actor_getOpponentSide(int);
extern void actor_resetBranchContactState(void *, int);

/* actor_enterState20000SideRefill 0x170150, 224 bytes */
/* desc: State entry that sets state bit 0x20000 and refills only the side value h2e. */
void actor_enterState20000SideRefill(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int i;
    int j;
    unsigned int t;
    actor_beginStateEntry(obj);
    actor_clearStateEntryFlags(obj);
    t = obj->state & 0x80800001;
    obj->state = t;
    obj->state = t | 0x20000;
    obj->flipFlags |= 0x3c;
    obj->flags270 &= 0x600;
    i = actor_getOpponentSide(obj->id) & 0xff;
    g_sides[i].b07 = 0;
    t = (obj->id & 0xc) >> 2;
    j = (unsigned char)t;
    g_sides[j].h2e = 1200;
    actor_resetBranchContactState(obj, j);
    actor_resetScriptState(obj);
}
