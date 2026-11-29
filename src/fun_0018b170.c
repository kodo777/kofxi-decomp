#include "symbols.h"

extern short (*g_3640a0[])(int);
extern unsigned char g_9bbb60;

/* actor_runCommandStateChecks 0x18B170, 128 bytes */
/* desc: Runs the six checks in table g_3640a0, which include extra command checks, and returns the first state id that is not -1. */
int actor_runCommandStateChecks(int a)
{
    int i;
    for (i = 0; i < 6; i++) {
        short r;
        g_9bbb60 = i;
        r = g_3640a0[i](a);
        if (r != -1)
            return r;
    }
    return -1;
}
