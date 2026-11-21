#include "symbols.h"

extern void task_setOrCreate(void *, int);
extern void FUN_00343460(void *);
extern void clearBuf_1de4380(void);
extern char g_1dedddc0[];
extern char *g_3d4068;
extern int g_1de42c4, g_1de42c8, g_1de42cc, g_1de42d0, g_1de42d4;
extern void FUN_003433f0(void);
extern void FUN_0034b230(void);
extern void FUN_00348960(void);

/* FUN_00348830 0x348830, 304 bytes */
void FUN_00348830(void)
{
    int i;
    int n;
    int *p;
    int idx;

    p = (int *)g_1dedddc0;
    task_setOrCreate(FUN_003433f0, 0);
    task_setOrCreate(FUN_0034b230, 1);
    clearBuf_1de4380();
    g_1de42c0[0] = -1;
    i = 0;
    n = p[1];
    g_1de42c4 = -1;
    g_1de42c8 = -1;
    g_1de42cc = -1;
    g_1de42d0 = -1;
    g_1de42d4 = -1;
    for (; i < n; i++) {
        idx = *(signed char *)(p + 3) - 0x31;
        *(int *)(g_3d4068 + idx * 0x28) = 1;
        g_1de42c0[idx] = p[0x10];
        *(int *)(g_3d4068 + idx * 0x28 + 4) = p[2];
        FUN_00129f70(g_3d4068 + idx * 0x28 + 8, p + 3);
        p += 0x61;
    }
    FUN_00343460(FUN_00348960);
}
