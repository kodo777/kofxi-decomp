#include "symbols.h"

extern int FUN_001601a0(unsigned short *p);

/* actor_branchCondAnimEnd 0x181CE0, 48 bytes */
/* desc: Branch condition on the end flag of the actor's own animation. */
short actor_branchCondAnimEnd(char *p)
{
    return FUN_001601a0((unsigned short *)(p + 0x268));
}
