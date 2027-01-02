#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "actor.h"
extern int actor_getOpponentSide(int);
extern void actor_resetBranchContactState(void *, int);

/* actor_enterStateKeepBits 0x16FDB0, 128 bytes */
/* desc: State entry that only clears the entry flags, keeps bits 0x600 of flags270 and resets branch and contact state. */
void actor_enterStateKeepBits(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int i;
    actor_clearStateEntryFlags(obj);
    obj->flags270 &= 0x600;
    i = actor_getOpponentSide(obj->id) & 0xff;
    g_sides[i].b07 = 0;
    actor_resetBranchContactState(obj, i);
    actor_resetScriptState(obj);
}
