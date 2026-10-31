/* NON-MATCHING best attempt: 52.9%: same ops but CW loads g_1d50990 first (into a0) and stride last; ours loads stride first, pointer after mult. Tried local ptr, local stride, operand order, int params w/ masks, !=-1 vs ~!=0 (6 attempts) */
#include "symbols.h"

/* FUN_00312100 0x312100, 64 bytes */
int FUN_00312100(unsigned char a, unsigned char b)
{
    int *p = g_1d50990;
    int v = p[b + g_1d4d920 * a];
    return ~v != 0;
}
