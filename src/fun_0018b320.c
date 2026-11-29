#include "symbols.h"

extern short (*g_364100[])(int);
extern unsigned char g_9bbb60;

/* actor_runBasicStateChecks_3 0x18B320, 128 bytes */
/* desc: identical body to actor_runBasicStateChecks apart from the table (g_364100, same entries). */
int actor_runBasicStateChecks_3(int a)
{
    int i;
    for (i = 0; i < 4; i++) {
        short r;
        g_9bbb60 = i;
        r = g_364100[i](a);
        if (r != -1)
            return r;
    }
    return -1;
}
