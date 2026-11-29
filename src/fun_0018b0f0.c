#include "symbols.h"

extern short (*g_364090[])(int);
extern unsigned char g_9bbb60;

/* actor_runBasicStateChecks 0x18B0F0, 128 bytes */
/* desc: Runs the four checks in table g_364090 in order and returns the first state id that is not -1. */
int actor_runBasicStateChecks(int a)
{
    int i;
    for (i = 0; i < 4; i++) {
        short r;
        g_9bbb60 = i;
        r = g_364090[i](a);
        if (r != -1)
            return r;
    }
    return -1;
}
