#include "symbols.h"

extern void FUN_00189e10(int);

/* actor_getSide 0x189E50, 16 bytes */
void actor_getSide(unsigned a)
{
    FUN_00189e10((a & 0xc) >> 2);
}
