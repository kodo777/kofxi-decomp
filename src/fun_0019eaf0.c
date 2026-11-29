#include "symbols.h"

extern unsigned char g_9bdb10;

/* side_activateBoth 0x19EAF0, 64 bytes */
/* desc: marks both sides active, sets both bits of the active-side mask and clears their b50 */
void side_activateBoth(void)
{
    g_sides[0].b0a = 1;
    g_sides[1].b0a = 1;
    g_9bdb10 |= 3;
    g_sides[0].b50 = 0;
    g_sides[1].b50 = 0;
}
