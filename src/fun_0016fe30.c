#include "symbols.h"
extern void actor_resetScriptState(void *);
#include "actor.h"
extern int actor_getOpponentSide(int);
extern void actor_resetBranchContactState(void *, int);

/* actor_enterStateClearFlags270 0x16FE30, 112 bytes */
/* desc: State entry that clears the entry flags and all of flags270, then resets branch and contact state. */
void actor_enterStateClearFlags270(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int i;
    actor_clearStateEntryFlags(obj);
    obj->flags270 = 0;
    i = actor_getOpponentSide(obj->id) & 0xff;
    g_sides[i].b07 = 0;
    actor_resetBranchContactState(obj, i);
    actor_resetScriptState(obj);
}
