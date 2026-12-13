#include "symbols.h"

extern int side_getOpponentIndex(int);

/* actor_getOpponentSide 0x189E50, 16 bytes */
int actor_getOpponentSide(unsigned a)
{
    return side_getOpponentIndex((a & 0xc) >> 2);
}
