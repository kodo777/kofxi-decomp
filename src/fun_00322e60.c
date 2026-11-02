#include "symbols.h"

extern unsigned short FUN_00322ae0(int i);

/* FUN_00322e60 0x322E60, 80 bytes */
float FUN_00322e60(int a, int b)
{
    int k = FUN_00322ae0(b);
    return g_1dc9420[k + a].f;
}
