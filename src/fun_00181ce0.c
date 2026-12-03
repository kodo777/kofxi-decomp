#include "symbols.h"

extern int actor_isAnimEnd(unsigned short *p);

/* actor_branchCondAnimEnd 0x181CE0, 48 bytes */
/* desc: Branch condition on the end flag of the actor's own animation. */
short actor_branchCondAnimEnd(char *p)
{
    return actor_isAnimEnd((unsigned short *)(p + 0x268));
}
