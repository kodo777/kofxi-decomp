#include "symbols.h"

extern void side_getOpponentIndex(int);

/* actor_getSide 0x189E50, 16 bytes */
void actor_getSide(unsigned a)
{
    side_getOpponentIndex((a & 0xc) >> 2);
}
