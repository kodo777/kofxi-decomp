#include "symbols.h"
extern void actor_resetScriptState(void *p);
#include "actor.h"

extern void actor_beginStateEntry(Actor *p);
extern void actor_resetBranchContactState(unsigned char *p);

/* actor_enterStateReset 0x170970, 96 bytes */
/* desc: State entry that keeps only state bits 0x80800000, zeroes the timers and resets the branch and contact state. */
void actor_enterStateReset(unsigned char *arg)
{
    unsigned char *p = *(unsigned char **)(arg + 0x10);
    actor_beginStateEntry((Actor *)p);
    ((Actor *)p)->state &= 0x80800000;
    ((Actor *)p)->timer = 0;
    ((Actor *)p)->t500 = 0;
    ((Actor *)p)->flags270 &= 0x600;
    actor_resetBranchContactState(p);
    actor_resetScriptState(p);
}
