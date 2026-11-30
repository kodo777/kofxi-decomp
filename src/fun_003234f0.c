#include "symbols.h"

/* director_getSlotDepth 0x3234F0, 32 bytes */
/* desc: Returns the depth value of an absolute director sprite slot. */
float director_getSlotDepth(int a0, int idx)
{
    return g_1dc9420[idx].f;
}
