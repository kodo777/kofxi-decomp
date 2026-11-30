#include "symbols.h"

/* actor_tickTimer500 0x187030, 48 bytes */
/* desc: Counts the halfword timer at actor offset 0x500 down to zero. */
void actor_tickTimer500(short *p)
{
    if (p[640] > 0) {
        p[640] = p[640] - 1;
    }
    if (p[640] <= 0) {
        p[640] = 0;
    }
}
