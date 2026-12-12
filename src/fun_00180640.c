#include "symbols.h"
extern int actor_pickHitReactionMove(void *a, void *b);

/* actor_getContactReactionMove 0x180640, 128 bytes */
/* desc: Reaction move for a contact: guard contacts (types 27..31) go to actor_resolveGuardContact; unless a guard held (+0x530 bit 0x400/0x800), the hit reaction from actor_pickHitReactionMove. */
short actor_getContactReactionMove(char *a, char *b)
{
    short r = -1;
    int t = *(unsigned char *)(b + 12);
    if (t >= 27 && t < 32) {
        r = actor_resolveGuardContact(a, b);
    }
    if (!(*(int *)(a + 1328) & 0xc00)) {
        r = actor_pickHitReactionMove(a, b);
    }
    return r;
}
