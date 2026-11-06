#include "symbols.h"
#include "callq.h"

/* callQueueA_push 0x15EE90, 80 bytes: push one record to g_callQueueA */
int callQueueA_push(int a, int b)
{
    unsigned char i = g_callQueueA.n;
    g_callQueueA.rec[i].task = a;
    g_callQueueA.rec[i].arg = b;
    g_callQueueA.n++;
    return 0;
}
