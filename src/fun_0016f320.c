#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "actor.h"

extern void actor_beginStateEntry(Actor *);
extern void actor_resetBranchContactState(void *);

/* actor_enterStateC000 0x16F320, 176 bytes */
/* desc: State entry that sets state bits 0xC000, flip and collision flags, the side's 600-frame h36 timer and flags270 = 4. */
void actor_enterStateC000(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    unsigned char i;
    actor_beginStateEntry(obj);
    obj->state &= 0x8080c001;
    i = (obj->id & 0xc) >> 2;
    obj->state |= 0xc000;
    obj->flipFlags |= 0x3c;
    obj->collisionFlags |= 0x80;
    g_sides[i].h36 = 600;
    obj->flags270 = 4;
    actor_resetBranchContactState(obj);
    actor_resetScriptState(obj);
}
