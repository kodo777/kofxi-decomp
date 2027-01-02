#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "actor.h"

extern void actor_beginStateEntry(Actor *);
extern void actor_loadState2000VelAccel(Actor *);
extern unsigned int actor_getOpponentSide(int a);
extern void actor_resetBranchContactState(void *);

/* actor_enterState2000Slot52 0x16E1C0, 400 bytes */
/* desc: State entry handler (g_3631c0 slots 52 and 56) that sets state bit 0x2000, starts the side's h36 timer and sets side flag
 * 0x20. */
void actor_enterState2000Slot52(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    unsigned int t;
    unsigned char i;
    unsigned int side;
    actor_beginStateEntry(obj);
    t = obj->state & 0x80802001;
    obj->state = t;
    obj->state = t | 0x2000;
    i = (obj->id & 0xc) >> 2;
    actor_loadState2000VelAccel(obj);
    g_sides[i].h36 = 600;
    obj->flags270 &= 0x600;
    side = actor_getOpponentSide(obj->id) & 0xFF;
    g_sides[side].b07 = 0;
    obj->flags270 |= 0x4000;
    obj->flipFlags |= 0x3c;
    actor_resetBranchContactState(obj);
    if (g_sides[(obj->id & 0xc) >> 2].h30[(obj->id & 0x30) >> 4] != 0) {
        obj->s4d4 = 0;
    } else {
        obj->s4d4 /= 2;
    }
    actor_resetScriptState(obj);
    g_sides[(obj->id & 0xc) >> 2].flags0c |= 0x20;
}
