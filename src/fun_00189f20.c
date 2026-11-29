#include "symbols.h"


/* side_getMemberTask 0x189F20, 64 bytes */
/* desc: Returns the member task pointer selected by the side and member bits of an actor id. */
int *side_getMemberTask(unsigned int a)
{
    return g_sides[(a & 0xc) >> 2].memberPtr[(a & 0x30) >> 4];
}
