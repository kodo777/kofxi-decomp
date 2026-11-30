#include "symbols.h"
extern void FUN_001775a0(int);

extern int g_9bad78;
extern int g_9ba380[];
extern short FUN_00177350(int);
extern void heap_getArenaFreeStats(int *, int *, unsigned *);

/* FUN_00177420 0x177420, 192 bytes */
void FUN_00177420(void)
{
    int a;
    unsigned b;
    int idx;
    int s0;

    if (g_9baf68 == 0) return;
    s0 = *(short *)(g_9baf68 + 4);
    while (1) {
        idx = (short)FUN_00177350(s0);
        if (idx < 0) break;
        g_9ba380[idx] = file_getPackEntry(0, idx + 1);
        heap_getArenaFreeStats(&g_9bad78, &a, &b);
        if (**(unsigned **)&g_9ba380[idx] > b) {
            g_9ba380[idx] = 0;
            break;
        }
        FUN_001775a0(idx);
    }
}
