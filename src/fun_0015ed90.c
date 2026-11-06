#include "symbols.h"
#include "callq.h"

/* callQueueB_push 0x15ED90, 112 bytes: push one record to g_callQueueB */
int callQueueB_push(int a, int b, short c, short d)
{
    unsigned char i = g_callQueueB.n;
    g_callQueueB.rec[i].a = a;
    g_callQueueB.rec[i].b = b;
    g_callQueueB.rec[i].c = c;
    g_callQueueB.rec[i].d = d;
    g_callQueueB.n++;
    return 0;
}
