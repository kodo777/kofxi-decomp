#include "symbols.h"

extern short (*g_3640f0[])(int);
extern unsigned char g_9bbb60;

/* actor_runBasicStateChecks_2 0x18B2A0, 128 bytes */
/* desc: identical body to actor_runBasicStateChecks apart from the table (g_3640f0, same entries). */
int actor_runBasicStateChecks_2(int a)
{
    int i;
    for (i = 0; i < 4; i++) {
        short r;
        g_9bbb60 = i;
        r = g_3640f0[i](a);
        if (r != -1)
            return r;
    }
    return -1;
}
