#include "symbols.h"

/* actor_isUnknownDrawId 0x1737A0, 240 bytes */
/* desc: Returns 1 when the high bits of an actor id match none of the known category values. */
int actor_isUnknownDrawId(int a)
{
    int v = a & ~0xFF;
    if (v != 0x4000 && v != 0x40000 && v != 0x20000 && v != 0x10000 &&
        v != 0x100000 && v != 0x80000 && v != 0x1000000 && v != 0x800000 &&
        v != 0x400000 && v != 0x200000 && v != 0x8000 && v != 0x2000 &&
        v != 0x1000 && v != 0x800 && v != 0x400 && v != 0x200 && v != 0x100) {
        return 1;
    }
    return 0;
}
