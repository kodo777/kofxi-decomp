#include "symbols.h"

/* side_getPointTaskByIndex 0x189FB0, 48 bytes */
/* desc: Returns the first current-member task pointer of the side with the given index. */
int side_getPointTaskByIndex(int i)
{
    return g_sides[i].w64[0];
}
