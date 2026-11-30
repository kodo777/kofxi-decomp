#include "symbols.h"

/* actor_branchCondLinkFlag498Bit20 0x181D50, 64 bytes */
/* desc: Marks the link flag and tests bit 0x20 of the linked actor's flags at 0x498, true when there is no linked actor. */
int actor_branchCondLinkFlag498Bit20(char *obj)
{
    char *p;
    *(unsigned int *)(obj + 0x530) |= 0x20000;
    p = *(char **)(obj + 0x51c);
    if (p == 0) {
        return 1;
    }
    return (*(unsigned int *)(p + 0x498) & 0x20) != 0;
}
