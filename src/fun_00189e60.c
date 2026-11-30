#include "symbols.h"

/* side_getSlot1Task 0x189E60, 48 bytes */
/* desc: Returns the second current-member task pointer of the side encoded in an actor id. */
int side_getSlot1Task(unsigned int a)
{
    return g_sides[(a & 0xc) >> 2].w64[1];
}
