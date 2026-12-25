#include "symbols.h"

extern unsigned g_9ba7d8;
extern char g_9ba788;
extern int g_9ba7a8;
extern int g_9ba780;
extern char g_9bad78[];
extern int g_9bace0;
extern int g_9ba790;
extern short g_9bad70;
extern signed char g_3dd830[];
extern short g_3637d8;
extern short g_3637e0;
extern short g_3637e8;
#define P68 ((int *) g_9baf68)
extern void gfx_stopTextureLoadStub(void);
extern void result_freeHeapPtr(void *);
extern void heap_arenaClear(void *);
extern void pool_freeBlockCoalesce(void *);

/* result_clearTask 0x178170, 736 bytes */
/* desc: Task created as the demo clear task, which unloads the demo data over several frames and then destroys itself. */
void result_clearTask(int *arg)
{
    int a, b;
    unsigned lim;
    unsigned char *st;

    st = (unsigned char *) arg[4];
    lim = g_9ba7d8;

    switch (st[4]) {
    case 1:
        file_cancelUnpack();
        gfx_stopTextureLoadStub();
        if (g_9ba788) file_cancelAsyncLoad(&g_9bace0);
        if (g_3dd830[g_9bad70]) file_cancelAsyncLoad(&g_9ba790);
        st[4] = 2;
        g_9bace8 = 2;
        if (result_isTimeBudgetSpent(lim)) return;
    case 2:
        result_freeHeapPtr(&g_9ba7a8);
        if (P68) {
            int r = file_getLoadTarget();
            if (r == (int) P68 && FUN_00163de0() != 1) {
                file_resetAsyncLoad();
                result_freeHeapPtr(&g_9baf68);
                break;
            }
            if (P68[5]) {
                file_releaseMesData();
                g_9bd514 = 0;
            }
            *(unsigned short *) st = ((unsigned short *) P68)[2];
            result_freeHeapPtr(&g_9ba7b0);
            result_freeHeapPtr(&g_9baf68);
            st[4] = 3;
            g_9bace8 = 3;
            if (result_isTimeBudgetSpent(lim)) return;
    case 3:
            a = *(unsigned short *) st;
            for (b = *(unsigned short *) (st + 2); b < a; b++) {
                result_freeResEntry(b);
                if (result_isTimeBudgetSpent(lim)) {
                    *(unsigned short *) (st + 2) = b + 1;
                    return;
                }
            }
            st[4] = 4;
            g_9bace8 = 4;
        }
    }
    if (g_9ba780) {
        heap_arenaClear(g_9bad78);
        pool_freeBlockCoalesce((void *) g_9ba780);
        g_9ba780 = 0;
    }
    if (result_usesClearMesData(*(unsigned char *) &g_9bad70)) {
        g_9bd514 = 0;
        file_releaseMesData();
    }
    if (result_hasClearResGroup(*(unsigned char *) &g_9bad70))file_freeResGroup(3);
    g_3637d8 = -1;
    g_9ba788 = 0;
    g_3637e0 = -1;
    g_9bace0 = 0;
    g_3637e8 = -1;
    st[4] = 5;
    g_9bace8 = 5;
    task_destroy(arg);
    file_clearLoadHeap();
}
