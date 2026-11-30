#include "symbols.h"

extern int *side_getSlot1TaskByIndex(int i);

/* side_getSlot1Actor 0x189EF0, 48 bytes */
/* desc: Returns the actor work of the side's second current-member pointer, or 0. */
int side_getSlot1Actor(int i)
{
    int *p = side_getSlot1TaskByIndex(i);
    if (p == 0) {
        return 0;
    }
    return p[4];
}
