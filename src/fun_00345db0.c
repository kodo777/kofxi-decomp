#include "symbols.h"

extern int g_1dfbe80;
extern int g_1dfbe84;
extern int g_1dfbe88;
extern short g_1dfbe92;
extern void FUN_002099d0(void (*fn)(void));

/* net_awaitStatusChangeFrom 0x345DB0, 64 bytes */
/* desc: Like net_awaitStatusChange but takes the reference status as an argument. */
void net_awaitStatusChangeFrom(int a, int b, short c, short d, long e)
{
    g_1dfbe84 = b;
    g_1dfbe80 = a;
    g_1dfbe90 = c;
    g_1dfbe92 = d;
    g_1dfbe88 = e;
    FUN_002099d0(net_awaitStatusChangeLoop);
}
