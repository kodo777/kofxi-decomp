#include "symbols.h"

extern float rand_unitFloat(void);

/* rand_gameUnitFloat 0x19F230, 64 bytes */
/* desc: Draws a random float, from the precomputed table in game mode 13 and from rand_unitFloat otherwise. */
void rand_gameUnitFloat(void)
{
    if (g_gameMode != GM_NETWORK_13) {
        rand_unitFloat();
    } else {
        rand_nextTableFloat();
    }
}
