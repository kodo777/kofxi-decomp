#include "symbols.h"
extern void FUN_00141b90(void *p);
#include "actor.h"

extern void actor_beginStateEntry(Actor *p);
extern void actor_resetBranchContactState(unsigned char *p);

/* FUN_00170970 0x170970, 96 bytes */
void FUN_00170970(unsigned char *arg)
{
    unsigned char *p = *(unsigned char **)(arg + 0x10);
    actor_beginStateEntry((Actor *)p);
    ((Actor *)p)->state &= 0x80800000;
    ((Actor *)p)->timer = 0;
    ((Actor *)p)->t500 = 0;
    ((Actor *)p)->flags270 &= 0x600;
    actor_resetBranchContactState(p);
    FUN_00141b90(p);
}
