#include "symbols.h"
#include "callq.h"

extern void FUN_0014e3f0(int, int);

/* fun_0015eef0 0x15EEF0, 112 bytes */
int callQueueA_flush(void)
{
    int *e;
    int i;
    i = 0;
    if (g_callQueueA.n > 0) {
        e = (int *)&g_callQueueA.n;
        do {
            FUN_0014e3f0(e[2], ((int *)e[1])[4]);
            i++;
            e += 2;
        } while (i < g_callQueueA.n);
    }
    g_callQueueA.n = 0;
    return 0;
}
