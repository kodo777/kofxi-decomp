#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "actor.h"

extern void actor_beginStateEntry(Actor *);
extern int actor_getOpponentSide(int);
extern void actor_resetBranchContactState(void *, int);

/* actor_enterState40000 0x170780, 272 bytes */
/* desc: State entry that sets state bit 0x40000, arms the side timer, zeroes the member value and sets s4d4 to 1200. */
void actor_enterState40000(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int i;
    unsigned int t;
    unsigned int s;
    actor_beginStateEntry(obj);
    t = obj->state & 0x80802001;
    obj->state = t;
    obj->state = t | 0x40000;
    s = (unsigned char)((obj->id & 0xc) >> 2);
    g_sides[s].h36 = 600;
    g_sides[s].h30[(obj->id & 0x30) >> 4] = 0;
    obj->s4d4 = 1200;
    obj->flags270 &= 0x600;
    i = actor_getOpponentSide(obj->id) & 0xff;
    g_sides[i].b07 = 0;
    obj->flipFlags |= 0x3c;
    actor_resetBranchContactState(obj, i);
    actor_resetScriptState(obj);
}
