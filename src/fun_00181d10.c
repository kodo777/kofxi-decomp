#include "symbols.h"

extern int actor_isAnimEnd(char *p);

/* actor_branchCondLinkAnimEnd 0x181D10, 48 bytes */
/* desc: Branch condition on the end flag of the linked actor's animation, true when there is no linked actor. */
short actor_branchCondLinkAnimEnd(char *p)
{
    char *q = *(char **)(p + 0x51c);
    if (q != 0) {
        return actor_isAnimEnd(q + 0x268);
    }
    return 1;
}
