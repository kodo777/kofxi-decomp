#include "symbols.h"

/* desc: Returns the second current-member task pointer of a side by index. */
int side_getSlot1TaskByIndex(int i)
{
    return g_sides[i].w64[1];
}
