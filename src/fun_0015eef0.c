#include "symbols.h"

extern void FUN_0014e3f0(int, int);

/* fun_0015eef0 0x15EEF0, 112 bytes */
int FUN_0015eef0(void)
{
    int *e;
    int i;
    i = 0;
    if (g_9b44a0 > 0) {
        e = (int *)&g_9b44a0;
        do {
            FUN_0014e3f0(e[2], ((int *)e[1])[4]);
            i++;
            e += 2;
        } while (i < g_9b44a0);
    }
    g_9b44a0 = 0;
    return 0;
}
