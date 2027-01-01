#include "symbols.h"

/* actor_getGuardResult 0x17FDD0, 96 bytes */
/* desc: Returns how a guard contact of kind 28 to 30 resolves against the attack's height: 0 hit, 1 standing, 2 crouching, 3 air. */
unsigned char actor_getGuardResult(unsigned char *p, unsigned char k)
{
    switch ((unsigned char)(k - 28)) {
    case 0:
        return !(p[640] & 0x80);
    case 1:
        if (p[640] & 0x40)
            return 0;
        return 2;
    case 2:
        return 3;
    default:
        return 0;
    }
}
