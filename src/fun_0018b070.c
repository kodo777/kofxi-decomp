#include "symbols.h"

extern short (*g_364080[])(int);
extern unsigned char g_9bbb60;

/* actor_runPartnerChecks 0x18B070, 128 bytes */
/* desc: Runs a four-entry table of partner state checks and returns the first result that is not -1. */
int actor_runPartnerChecks(int a)
{
    int i;
    for (i = 0; i < 4; i++) {
        short r;
        g_9bbb60 = i;
        r = g_364080[i](a);
        if (r != -1)
            return r;
    }
    return -1;
}
