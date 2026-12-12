#include "symbols.h"

extern void side_getOpponentIndex(int);

/* actor_getOpponentSide 0x189E50, 16 bytes */
void actor_getOpponentSide(unsigned a)
{
    side_getOpponentIndex((a & 0xc) >> 2);
}
