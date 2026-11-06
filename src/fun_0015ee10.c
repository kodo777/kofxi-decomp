#include "symbols.h"
#include "callq.h"

/* FUN_0015ee10 0x15EE10, 128 bytes */
int FUN_0015ee10(void)
{
    int i;
    char *p;

    i = 0;
    if (g_callQueueB.n > 0) {
        p = (char *)&g_callQueueB.n;
        do {
            FUN_0015c870(*(unsigned short *)(p + 8), *(int **)(p + 4), *(short *)(p + 12), *(short *)(p + 14));
            i++;
            p += 12;
        } while (i < g_callQueueB.n);
    }
    g_callQueueB.n = 0;
    return 0;
}
