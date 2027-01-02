#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "actor.h"
extern int actor_getOpponentSide(int);
extern void actor_resetBranchContactState(void *, int);

/* actor_enterStateSetFlag800 0x16FEA0, 128 bytes */
/* desc: State entry that clears the entry flags and sets bit 0x800 of flags270. */
void actor_enterStateSetFlag800(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int i;
    actor_clearStateEntryFlags(obj);
    obj->flags270 &= 0x600;
    obj->flags270 |= 0x800;
    i = actor_getOpponentSide(obj->id) & 0xff;
    g_sides[i].b07 = 0;
    actor_resetBranchContactState(obj, i);
    actor_resetScriptState(obj);
}
