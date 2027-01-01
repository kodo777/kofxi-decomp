#include "symbols.h"
#include "callq.h"

/* callQueueB_flush 0x15EE10, 128 bytes */
int callQueueB_flush(void)
{
    int i;
    char *p;

    i = 0;
    if (g_callQueueB.n > 0) {
        p = (char *)&g_callQueueB.n;
        do {
            fx_runCommand(*(unsigned short *)(p + 8), *(int **)(p + 4), *(short *)(p + 12), *(short *)(p + 14));
            i++;
            p += 12;
        } while (i < g_callQueueB.n);
    }
    g_callQueueB.n = 0;
    return 0;
}
