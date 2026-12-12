#include "symbols.h"

/* actor_guardHolds 0x180230, 112 bytes */
/* desc: Returns 1 if a guard of contact type 0x1C (standing) / 0x1D (crouching) / 0x1E holds against the attack: a low (attacker +0x280 bit 0x80) beats a standing guard, an overhead (0x40) a crouching one. */
short actor_guardHolds(void *a0, unsigned char *p, unsigned char c)
{
    short r = 0;
    switch ((unsigned char)(c - 28)) {
    case 0:
        if (!(p[640] & 0x80))
            r = 1;
        break;
    case 1:
        if (!(p[640] & 0x40))
            r = 1;
        break;
    case 2:
        r = 1;
        break;
    }
    return r;
}
