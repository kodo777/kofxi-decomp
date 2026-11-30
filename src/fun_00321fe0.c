#include "symbols.h"

/* director_getSpriteSlot 0x321FE0, 80 bytes */
/* desc: Returns the sprite slot entry at bank base of b plus index a in g_1dcd810. */
T_1dcd810 *director_getSpriteSlot(int a, int b)
{
    unsigned short t = director_getBankBase(b);
    return &g_1dcd810[t + a];
}
